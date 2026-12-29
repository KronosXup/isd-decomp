#include "GV.h"

static inline bool directionPressed(int mask) {
    return (GetJoypadInputState(1) & mask) == mask;
}





void KeyboardEdges() {
    GetHitKeyStateAll(keyEdge);
    for (int i = 0; i < 256; ++i) {
        if (keyEdge[i] == 1)
            ++keyHold[i];
        else
            keyHold[i] = 0;
        keyEdge[i] = keyHold[i] == 1;
    }
}

void GamepadEdges() {
    int mask = 1;
    for (int i = 0; i < 4; ++i) {
        if (directionPressed(mask))
            ++padHeld[i];
        else
            padHeld[i] = 0;
        padEdge[i] = padHeld[i] == 1;
        mask *= 2;
    }
    padNow = GetJoypadInputState(1);
    for (int i = 0; i < 5; ++i) {
        if (padBindings[i] & padNow)
            ++padHeld[i + 4];
        else
            padHeld[i + 4] = 0;
        if (padHeld[i + 4] == 1)
            padEdge[i + 4] = 1;
        else
            padEdge[i + 4] = 0;
    }
}

void Shortcuts() {
    if (keyEdge[14] == 1 || padEdge[8] == 1) {
        stopSounds();
        startRun();
    } else if (keyEdge[125] == 1 || keyEdge[87] == 1) {
        returnTitle();
    }
    if (playbackState.watching) {
        if (CheckHitKey(KEY_INPUT_LCONTROL) || padHeld[6])
            stepsPerFrame = 4;
        else if (CheckHitKey(KEY_INPUT_RCONTROL))
            stepsPerFrame = 20;
        else
            stepsPerFrame = 1;
    } else if (stepsPerFrame != 1)
        stepsPerFrame = 1;
}
