#include "level/level.h"
#include "game/game.h"
#include "io/controls.h"
#include "io/gfx/font.h"
#include "io/gfx/video.h"
#include "io/sound.h"
#include "loop.h"
#include "player/player.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <dirent.h>
#include <fcntl.h>
#include <orbis/libkernel.h>
#include <vector>

namespace {
struct Stage {
	char file[24];
	char label[72];
};

// The public PKG reads the player's own data directory. Enumerate once per
// menu visit so adding or replacing a game installation needs no index file.
void scanExternalStages(std::vector<Stage>& stages) {
	const int fd = sceKernelOpen(DATAPATH, O_RDONLY | O_DIRECTORY, 0);
	if (fd < 0) return;
	alignas(dirent) char buffer[8192];
	int bytes;
	while ((bytes = sceKernelGetdents(fd, buffer, sizeof(buffer))) > 0) {
		for (int pos = 0; pos + 8 <= bytes; ) {
			const auto *entry = reinterpret_cast<const dirent *>(buffer + pos);
			if (entry->d_reclen < 8 + entry->d_namlen || !entry->d_reclen ||
			    pos + entry->d_reclen > bytes) break;
			pos += entry->d_reclen;
			char name[16] = {};
			if (entry->d_namlen >= sizeof(name)) continue;
			for (int i = 0; i < entry->d_namlen; ++i)
				name[i] = std::toupper(static_cast<unsigned char>(entry->d_name[i]));
			const bool bonus = !std::strncmp(name, "BONUSMAP.", 9);
			const int prefix = bonus ? 9 : 7;
			if (!bonus && (std::strncmp(name, "LEVEL", 5) || !std::isdigit(name[5]) || name[6] != '.')) continue;
			if (std::strlen(name) != static_cast<size_t>(prefix + 3) ||
			    std::strspn(name + prefix, "0123456789") != 3) continue;
			Stage stage{};
			std::memcpy(stage.file, entry->d_name, entry->d_namlen);
			int world = std::atoi(name + prefix);
			if (bonus) {
				snprintf(stage.label, sizeof(stage.label), "bonus %d", world + 1);
			} else {
				char planet[40];
				snprintf(planet, sizeof(planet), "world %03d", world);
				char path[160];
				FILE *file = nullptr;
				for (const char *base : {"PLANET", "planet"}) {
					snprintf(path, sizeof(path), "%s/%s.%03d", DATAPATH, base, world);
					file = fopen(path, "rb");
					if (file) break;
				}
				if (file) {
					unsigned char header[3];
					if (fread(header, 1, 3, file) == 3 && header[2] && header[2] < sizeof(planet)) {
						char title[40] = {};
						if (fread(title, 1, header[2], file) == header[2] && title[0]) {
							for (int i = 0; title[i]; ++i) title[i] = std::tolower(static_cast<unsigned char>(title[i]));
							std::strcpy(planet, title);
						}
					}
					fclose(file);
				}
				snprintf(stage.label, sizeof(stage.label), "%s  %d", planet, name[5] - '0' + 1);
			}
			stages.push_back(stage);
		}
	}
	sceKernelClose(fd);
	std::sort(stages.begin(), stages.end(), [](const Stage& a, const Stage& b) {
		auto order = [](const char *name) {
			bool bonus = std::toupper(name[0]) == 'B';
			return (bonus ? 10000 : 0) + std::atoi(std::strchr(name, '.') + 1) * 10 +
			       (bonus ? 0 : name[5] - '0');
		};
		return order(a.file) < order(b.file);
	});
}

int selectStage(Game *game) {
	std::vector<Stage> stages;
	FILE *catalog = fopen("/app0/levels.txt", "r");
	if (catalog) {
		char line[100];
		Stage stage;
		while (fgets(line, sizeof(line), catalog)) {
			if (sscanf(line, "%23s %71[^\n]", stage.file, stage.label) == 2)
				stages.push_back(stage);
		}
		fclose(catalog);
	} else {
		scanExternalStages(stages);
	}

	const int count = static_cast<int>(stages.size());
	if (!count) return E_RETURN;

	const int rows = 7;
	int chosen = 0;
	for (;;) {
		if (loop(NORMAL_LOOP) == E_QUIT) return E_QUIT;
		if (controls.release(C_ESCAPE)) return E_RETURN;
		if (controls.openCheatMenu()) return E_NONE;
		if (controls.release(C_UP)) chosen = (chosen + count - 1) % count;
		if (controls.release(C_DOWN)) chosen = (chosen + 1) % count;
		if (controls.release(C_LEFT)) chosen = chosen < rows ? 0 : chosen - rows;
		if (controls.release(C_RIGHT)) chosen = chosen + rows < count ? chosen + rows : count - 1;
		if (controls.cheatConfirm()) {
			playConfirmSound();
			int ret = game->setLevel(stages[chosen].file);
			return ret == E_NONE ? LEVEL_SELECTED : ret;
		}

		video.clearScreen(0);
		int cx = canvasW / 2, cy = canvasH / 2;
		fontmn2->showString("level select", cx, cy - 90, alignX::Center);
		int first = chosen / rows * rows;
		for (int i = first; i < first + rows && i < count; ++i) {
			if (i == chosen) fontmn2->mapPalette(240, 8, 114, 16);
			fontmn2->showString(stages[i].label, cx, cy - 62 + 16 * (i - first), alignX::Center);
			if (i == chosen) fontmn2->restorePalette();
		}
		char position[48];
		snprintf(position, sizeof(position), "%d / %d    left-right: page", chosen + 1, count);
		fontbig->showString(position, cx, cy + 64, alignX::Center);
		fontbig->showString("cross: load   circle: back", cx, cy + 80, alignX::Center);
		SDL_Delay(16);
	}
}
}

int Level::cheatMenu() {
	int chosen = 0;
	video.setPalette(menuPalette);
	for (;;) {
		if (::loop(NORMAL_LOOP) == E_QUIT) return E_QUIT;
		if (controls.openCheatMenu() || controls.release(C_ESCAPE)) return E_NONE;
		if (controls.release(C_UP)) chosen = (chosen + 3) % 4;
		if (controls.release(C_DOWN)) chosen = (chosen + 1) % 4;
		if (controls.cheatConfirm()) {
			playConfirmSound();
			switch (chosen) {
				case 0: localPlayer->invincible = !localPlayer->invincible; break;
				case 1: localPlayer->addLife(); break;
				case 2: {
					int ret = selectStage(game);
					if (ret != E_RETURN) return ret;
					break;
				}
				case 3: return E_NONE;
			}
		}

		video.clearScreen(0);
		const int cx = canvasW / 2, cy = canvasH / 2;
		fontmn2->showString("cheat menu", cx, cy - 78, alignX::Center);
		char lives[32];
		snprintf(lives, sizeof(lives), "extra life   %d / 99", localPlayer->getLives());
		const char *options[] = {localPlayer->invincible ? "invincibility   on" : "invincibility   off",
		                         lives, "level select", "resume game"};
		for (int i = 0; i < 4; ++i) {
			if (i == chosen) fontmn2->mapPalette(240, 8, 114, 16);
			fontmn2->showString(options[i], cx, cy - 34 + i * 18, alignX::Center);
			if (i == chosen) fontmn2->restorePalette();
		}
		fontbig->showString("cross: select   circle: resume", cx, cy + 68, alignX::Center);
		SDL_Delay(16);
	}
}
