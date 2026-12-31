#include <gccore.h>
#include <wiiuse/wpad.h>
#include <stdlib.h>
#define BTN_D (held & WPAD_BUTTON_RIGHT)
#define BTN_A (held & WPAD_BUTTON_LEFT)
#define BTN_W (held & WPAD_BUTTON_UP)
#define BTN_S (held & WPAD_BUTTON_DOWN)
#define BTN_SPACE (held & (WPAD_BUTTON_A | WPAD_BUTTON_2))
u32* xfb = NULL;
GXRModeObj* rmode = NULL;
void drawRectWii(int x, int y, int w, int h, u32 yuy2) {
  for (int j = y; j < y + h; j++) {
    if (j < 0 || j >= rmode->xfbHeight) continue;
    for (int i = x / 2; i < (x + w) / 2; i++) {
      if (i < 0 || i >= rmode->fbWidth / 2) continue;
      xfb[j * (rmode->fbWidth / 2) + i] = yuy2;
    }
  }
}
int main(void) {
  VIDEO_Init();
  WPAD_Init();
  rmode = VIDEO_GetPreferredMode(NULL);
  xfb = MEM_K0_TO_K1(SYS_AllocateFramebuffer(rmode));
  VIDEO_Configure(rmode);
  VIDEO_SetNextFramebuffer(xfb);
  VIDEO_SetBlack(false);
  VIDEO_Flush();
  VIDEO_WaitVSync();
  if (rmode->viTVMode & VI_NON_INTERLACE) VIDEO_WaitVSync();
  float px = 300, py = 320, pz = 0;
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
    if (BTN_W) {
    py -= 40;
    }
    VIDEO_ClearFrameBuffer(rmode, xfb, COLOR_BLACK);
    drawRectWii(0, 380, 640, 100, 0x29F0296E);
    drawRectWii((int)px, (int)py, 48, 48, 0x515A51F0);
    VIDEO_WaitVSync();
  }
  return 0;
}
