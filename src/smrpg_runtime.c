/* SA-1 actor observations and title renderer hooks; scheduling is shared. */
#include "smrpg_runtime.h"
#include "smrpg_renderer.h"
#include "beam_frame_driver.h"
#include "common_rtl.h"
#include "snes/cart.h"
#include "snes/sa1.h"
#include "snes/ppu.h"
#include "snes/snes.h"
#include <stdlib.h>
#include <stdio.h>

static bool s_custom_renderer_enabled;
static unsigned s_host_frames;
static void observe_field_drawing(void *context, const Sa1Observation *o) {
  (void)context;
  if (o->pc == 0xc0aaf3)
    SmrpgRendererLatchActor(o->bwram, o->bwram_size, o->iram, o->x);
  else if (o->pc == 0xc06e5f)
    SmrpgRendererSubmitActors(o->bwram, o->bwram_size);
}


static void run_one_frame(void) {
  Cart *cart = g_snes->cart;
  if (PpuPixelsRequested() && (s_custom_renderer_enabled ||
      getenv("SMRPG_RENDER_CAPTURE") || getenv("SMRPG_RENDER_CAPTURE_DIR"))) {
    SmrpgRendererSetRom(cart->rom, cart->romSize);
    static const uint32_t addresses[] = {0xc0aaf3, 0xc06e5f};
    sa1_set_observer(cart->sa1, addresses, 2, observe_field_drawing, NULL);
  } else sa1_set_observer(cart->sa1, NULL, 0, NULL, NULL);
  snes_beam_frame_driver_run_frame();
  s_host_frames++;
}
static void capture_line(const Ppu *ppu, unsigned line, void *context) {
  (void)context;
  SmrpgRendererCaptureLine(ppu, line - 1);
}
void SmrpgDrawPpuFrame(void) {
  if (!PpuPixelsRequested()) return;
  const char *capture_path = getenv("SMRPG_RENDER_CAPTURE");
  const char *capture_dir = getenv("SMRPG_RENDER_CAPTURE_DIR");
  bool capture = s_custom_renderer_enabled || (capture_path && *capture_path) ||
      (capture_dir && *capture_dir);
  if (capture) {
    Cart *cart = g_snes->cart;
    SmrpgRendererBeginFrame(g_ram, cart->ram, cart->ramSize,
        sa1_cpu_memory_ptr(cart->sa1, 0, 0x3000));
    SmrpgRendererSelectActors(g_ppu);
  }
  snes_beam_frame_driver_draw_ppu_frame_observed(capture ? capture_line : NULL, NULL);
  if (capture) {
    SmrpgRendererEndFrame((const uint32_t *)g_ppu->renderBuffer);
    const char *at = getenv("SMRPG_RENDER_CAPTURE_FRAME");
    if (capture_path && at && s_host_frames == (unsigned)strtoul(at, NULL, 0))
      SmrpgRendererSaveCapture(capture_path);
    const char *interval = getenv("SMRPG_RENDER_CAPTURE_INTERVAL");
    unsigned period = interval ? (unsigned)strtoul(interval, NULL, 0) : 600;
    if (capture_dir && *capture_dir && period && s_host_frames % period == 0) {
      char path[1024];
      snprintf(path, sizeof(path), "%s/frame-%06u.srpg", capture_dir, s_host_frames);
      if (!SmrpgRendererSaveCapture(path)) fprintf(stderr, "Unable to write renderer capture: %s\n", path);
    }
  }
}
void SmrpgSetCustomRendererEnabled(bool enabled) { s_custom_renderer_enabled = enabled; }
static void reset(void) {
  snes_beam_frame_driver_reset();
  SmrpgRendererReset();
  s_host_frames = 0;
}
static void state_loaded(uint32_t version) {
  snes_beam_frame_driver_state_loaded(version);
  SmrpgRendererReset();
}
const RtlGameInfo *SmrpgGameInfo(void) {
  static RtlGameInfo info;
  info = *snes_beam_frame_driver_game_info("super_mario_rpg", "smrpg");
  info.initialize = reset;
  info.session_reset = reset;
  info.run_frame = run_one_frame;
  info.draw_ppu_frame = SmrpgDrawPpuFrame;
  info.on_state_loaded = state_loaded;
  return &info;
}
