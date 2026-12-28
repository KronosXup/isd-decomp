#pragma once
#include <DxLib.h>
#include <math.h>
#include <direct.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PI 3.1415926535897932384626433832795

#define MENU_DIRECTION(key, pad, interval)                                                                   \
    (keyEdge[key] == 1 || padEdge[pad] == 1 ||                                                               \
     ((keyHold[key] > 10 || padHeld[pad] > 10) && frameCounter % (interval) == 0))
#define MENU_DOWN MENU_DIRECTION(KEY_INPUT_DOWN, 0, 3)
#define MENU_UP MENU_DIRECTION(KEY_INPUT_UP, 3, 3)
#define MENU_RIGHT MENU_DIRECTION(KEY_INPUT_RIGHT, 2, 3)
#define MENU_LEFT MENU_DIRECTION(KEY_INPUT_LEFT, 1, 3)
#define MENU_OK (keyEdge[KEY_INPUT_Z] == 1 || keyEdge[KEY_INPUT_RETURN] == 1 || padEdge[4] == 1)
#define MENU_CANCEL (keyEdge[KEY_INPUT_X] == 1 || keyEdge[KEY_INPUT_ESCAPE] == 1 || padEdge[5] == 1)
#define MENU_SLOW (keyEdge[KEY_INPUT_LSHIFT] == 1 || keyEdge[KEY_INPUT_RSHIFT] == 1 || padEdge[6] == 1)
