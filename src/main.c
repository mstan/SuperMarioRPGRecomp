/* Game rendering and identity on the engine's desktop host. */
#include "desktop/host_main.h"
#include "desktop/widescreen_mod.h"
#include "snes/ppu.h"
#include "snesrecomp_rom_identity.h"
#include "smrpg_runtime.h"
#include "smrpg_renderer.h"
#include "mods/smrpg_widescreen_plugin.h"
#include "mods/smrpg_coverage_plugin.h"
#include <stdlib.h>
#include <string.h>

static void prepare_frame(int dw, int dh, int *width, int *height) {
  int enabled = smrpg_widescreen_enabled() && PpuSpanRendererEnabled();
  int aspect = smrpg_widescreen_aspect();
  *width = !enabled ? 256 : aspect == 1 ? SmrpgRendererFitWidth(16, 9) :
      aspect == 2 ? SmrpgRendererFitWidth(21, 9) :
      aspect == 3 ? SmrpgRendererFitWidth(32, 9) : SmrpgRendererFitWidth(dw, dh);
  *height = 224;
  SmrpgSetCustomRendererEnabled(enabled != 0);
}
static int draw_frame(uint8_t *out, size_t pitch, const uint8_t *field,
                      int width, int height, double alpha) {
  (void)field; (void)height; (void)alpha;
  if (!smrpg_widescreen_enabled() || !PpuSpanRendererEnabled()) return 0;
  SmrpgRendererDraw(out, pitch, width);
  return 1;
}
static int coverage_enabled(void) {
  const char *value = getenv("SNESRECOMP_COVERAGE_PROOF");
  return smrpg_coverage_proof_capture_enabled() ||
      (value && *value && strcmp(value, "0") && strcmp(value, "off") && strcmp(value, "false"));
}
int main(int argc, char **argv) {
  SnesDesktopHostGame game = {
      .display_name = "Super Mario RPG", .window_title = "Super Mario RPG",
      .launcher_title = "Super Mario RPG", .region = "USA",
      .rom_file = SNESRECOMP_ROM_FILE,
      .expected_sha256_hex = SNESRECOMP_ROM_EXPECTED_SHA256,
      .expected_crc32_hex = SNESRECOMP_ROM_EXPECTED_CRC32,
      .game_id = "super-mario-rpg-us", .build_version = SNESRECOMP_BUILD_VERSION,
      .game_info = SmrpgGameInfo(), .num_players = 1, .debug_port = 4386,
      .sram_path = "saves/smrpg.srm", .state_menu_hotkeys = 1,
      .rewind_settings = 1, .in_game_launcher = 1, .widescreen_supported = 1,
      .prepare_frame = prepare_frame, .draw_frame = draw_frame,
      .on_rom_loaded = SmrpgRendererSetRom, .on_reset = SmrpgRendererReset,
      .coverage_bundle_enabled = coverage_enabled,
  };
  return snesrecomp_desktop_main(&game, argc, argv);
}
