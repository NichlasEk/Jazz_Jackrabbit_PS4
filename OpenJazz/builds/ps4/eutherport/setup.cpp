#include <OrbisRecompProvisioner/Provisioner.h>
#include <fstream>
#include <iterator>

// Both the installer and SDL initialize the same process-wide audio service.
extern "C" int __real_sceAudioOutInit();
extern "C" int __wrap_sceAudioOutInit() {
    static bool ready = false;
    if (ready) return 0;
    int result = __real_sceAudioOutInit();
    ready = result == 0;
    return result;
}

bool setupJazzData() {
    using namespace orbis_provisioner;
    GameManifest game;
    game.title = "Jazz Jackrabbit";
    game.title_id = "JZEP01994";
    game.data_root = DATAPATH;
    game.presenter = "OpenJazz";
    game.display_hint = "Open the URL and select your Jazz folder or ZIP.";
    game.ingest_flags = IngestFlags::kExtractZip;
    for (const char *name : {"MENU.000", "LEVEL0.000", "BLOCKS.000", "SPRITES.000",
                             "MAINCHAR.000", "PANEL.000", "FONTS.000", "IMPORT.OK"})
        game.required_files.push_back({name, 0, "", false});
    std::ifstream page("/app0/installer.html");
    if (!page) return false;
    game.installer_html.assign(std::istreambuf_iterator<char>(page), {});
    return Provisioner_EnsureGameData(game);
}
