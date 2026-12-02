#include "level/level.h"
#include "game/game.h"
#include "io/controls.h"
#include "io/gfx/font.h"
#include "io/gfx/video.h"
#include "io/sound.h"
#include "loop.h"
#include "player/player.h"

#include <cstdio>
#include <vector>

namespace {
struct Stage {
	char file[24];
	char label[72];
};

int selectStage(Game *game) {
	std::vector<Stage> stages;
	FILE *catalog = fopen("/app0/levels.txt", "r");
	if (!catalog) return E_RETURN;
	char line[100];
	Stage stage;
	while (fgets(line, sizeof(line), catalog)) {
		if (sscanf(line, "%23s %71[^\n]", stage.file, stage.label) == 2)
			stages.push_back(stage);
	}
	fclose(catalog);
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
