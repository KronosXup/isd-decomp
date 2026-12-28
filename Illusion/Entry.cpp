#include "GV.h"



int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR commandLine, int show) {
    if (Setup() == -1)
        return -1;
    SetDrawScreen(DX_SCREEN_BACK);
    while (!CheckHitKey(KEY_INPUT_F12)) {
        if (stepFrame() == -1)
            break;
    }
    SaveScores();
    DxLib_End();
    return 0;
}
