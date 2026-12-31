#include <gccore.h>
#include <wiiuse/wpad.h>
#define BTN_D (held & WPAD_BUTTON_RIGHT)
#define BTN_A (held & WPAD_BUTTON_LEFT)
#define BTN_W (held & WPAD_BUTTON_UP)
#define BTN_S (held & WPAD_BUTTON_DOWN)
#define BTN_SPACE (held & WPAD_BUTTON_A)
int main(void) {
  VIDEO_Init();
  WPAD_Init();
  float px = 320, py = 240, pz = 0;
  while (1) {
    WPAD_ScanPads();
    u32 held = WPAD_ButtonsHeld(0);
    if (held & WPAD_BUTTON_HOME) break;
    if (BTN_D) {
    px += 6;
    }
    if (BTN_A) {
    px -= 6;
    }
    if (BTN_SPACE) {
    py -= 40;
    }
    VIDEO_WaitVSync();
  }
  return 0;
}
