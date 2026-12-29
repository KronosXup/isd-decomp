#include "GV.h"

static void stageBanner(int at) {
    if (stageFrame >= at && stageFrame <= at + 210 && display.transition != runData.stage)
        display.transition = runData.stage;
    else if ((stageFrame < at || stageFrame > at + 210) && display.transition)
        display.transition = 0;
}

void captureStage() {
    stageSnapshots[runData.stage - 1] = runData;
}

void endWave(int at) {
    if (stageFrame == at) {
        if (runData.stage >= 1 && runData.stage <= 4)
            scatterItems(1, 5, 224., 112., 0., 0.);
        stopMusic();
        if (practiceId > 0)
            endPractice = 1;
    }
    if (stageFrame >= at && stageFrame <= at + 210 && display.transition != 12) {
        display.transition = 12;
    } else if (stageFrame >= at + 211) {
        if (!playbackState.watching) {
            runData.segment = runFrame;
            captureStage();
        }
        if (practiceId > 0) {
            if (!playbackState.watching)
                saveRecord();
            ended = 1;
        } else {
            if (runData.difficulty != 3) {
                if (!bests[runData.ship + 2 * runData.difficulty][runData.stage - 1].reached)
                    bests[runData.ship + 2 * runData.difficulty][runData.stage - 1].reached = 1;
            }
            if ((runData.difficulty != 3 && runData.stage == 5) ||
                (runData.difficulty == 3 && runData.stage == 7))
                runData.stage = 10;
            else
                ++runData.stage;
            stageFrame = -1;
            display.transition = 0;
        }
    }
}

void stageOne() {
    spawnEnemy(100, 1, 1, 62, 0, 30, 1, 1);
    spawnEnemy(112, 1, 1, 92, 0, 30, 5, 3);
    spawnEnemy(124, 1, 1, 122, 0, 30, 1, 1);
    spawnEnemy(136, 1, 1, 152, 0, 30, 5, 3);
    spawnEnemy(148, 1, 1, 182, 0, 30, 1, 1);
    spawnEnemy(160, 1, 1, 212, 0, 30, 5, 3);
    spawnEnemy(172, 1, 1, 242, 0, 30, 1, 1);
    spawnEnemy(184, 1, 1, 272, 0, 30, 5, 3);
    spawnEnemy(196, 1, 1, 302, 0, 30, 1, 1);
    spawnEnemy(208, 1, 1, 332, 0, 30, 4, 4);
    spawnEnemy(260, 3, 2, 224, 0, 90, 7, 11);
    spawnEnemy(400, 2, 1, 386, 0, 30, 1, 1);
    spawnEnemy(412, 2, 1, 356, 0, 30, 5, 3);
    spawnEnemy(424, 2, 1, 326, 0, 30, 1, 1);
    spawnEnemy(436, 2, 1, 296, 0, 30, 5, 3);
    spawnEnemy(448, 2, 1, 266, 0, 30, 1, 1);
    spawnEnemy(460, 2, 1, 236, 0, 30, 5, 3);
    spawnEnemy(472, 2, 1, 206, 0, 30, 1, 1);
    spawnEnemy(484, 2, 1, 176, 0, 30, 5, 3);
    spawnEnemy(496, 2, 1, 146, 0, 30, 1, 1);
    spawnEnemy(508, 2, 1, 116, 0, 30, 4, 4);
    spawnEnemy(560, 3, 2, 224, 0, 90, 7, 11);
    spawnEnemy(700, 1, 1, 32, 0, 30, 1, 1);
    spawnEnemy(700, 2, 1, 416, 0, 30, 1, 1);
    spawnEnemy(712, 1, 1, 77, 0, 30, 5, 3);
    spawnEnemy(712, 2, 1, 371, 0, 30, 5, 3);
    spawnEnemy(724, 1, 1, 122, 0, 30, 1, 1);
    spawnEnemy(724, 2, 1, 326, 0, 30, 1, 1);
    spawnEnemy(736, 1, 1, 167, 0, 30, 5, 3);
    spawnEnemy(736, 2, 1, 281, 0, 30, 5, 3);
    spawnEnemy(748, 1, 1, 212, 0, 30, 4, 4);
    spawnEnemy(748, 2, 1, 236, 0, 30, 4, 4);
    spawnEnemy(840, 3, 2, 224, 0, 90, 7, 12);
    stageBanner(1000);
    int time1 = 1212;
    for (;;) {
        spawnEnemy(time1 - 12, 4, 3, 346, 0, 40, 1, 1);
        spawnEnemy(time1, 4, 3, 346, 0, 40, 5, 3);
        time1 += 24;
        if (time1 >= 1284) {
            break;
        }
    }
    spawnEnemy(1272, 4, 3, 346, 0, 40, 4, 4);
    int time2 = 1412;
    for (;;) {
        spawnEnemy(time2 - 12, 5, 3, 82, 0, 40, 1, 1);
        spawnEnemy(time2, 5, 3, 82, 0, 40, 5, 3);
        time2 += 24;
        if (time2 >= 1484) {
            break;
        }
    }
    spawnEnemy(1472, 5, 3, 82, 0, 40, 4, 4);
    spawnEnemy(1524, 1, 1, 62, 0, 60, 2, 2);
    spawnEnemy(1536, 1, 1, 92, 0, 60, 1, 1);
    spawnEnemy(1548, 1, 1, 122, 0, 60, 5, 3);
    spawnEnemy(1560, 1, 1, 152, 0, 60, 4, 4);
    int time3 = 1712;
    for (;;) {
        spawnEnemy(time3 - 12, 4, 3, 326, 0, 40, 1, 1);
        spawnEnemy(time3, 4, 3, 326, 0, 40, 5, 3);
        time3 += 24;
        if (time3 >= 1760) {
            break;
        }
    }
    spawnEnemy(1748, 4, 3, 326, 0, 40, 1, 1);
    spawnEnemy(1760, 4, 3, 326, 0, 40, 4, 4);
    spawnEnemy(1772, 4, 3, 326, 0, 40, 2, 2);
    int time4 = 1796;
    for (;;) {
        spawnEnemy(time4 - 12, 4, 3, 326, 0, 40, 5, 3);
        spawnEnemy(time4, 4, 3, 326, 0, 40, 1, 1);
        time4 += 24;
        if (time4 >= 1844) {
            break;
        }
    }
    spawnEnemy(1808, 4, 3, 326, 0, 40, 5, 3);
    spawnEnemy(1820, 4, 3, 326, 0, 40, 4, 4);
    int time5 = 1812;
    for (;;) {
        spawnEnemy(time5 - 12, 5, 3, 142, 0, 40, 1, 1);
        spawnEnemy(time5, 5, 3, 142, 0, 40, 5, 3);
        time5 += 24;
        if (time5 >= 1908) {
            break;
        }
    }
    spawnEnemy(1896, 5, 3, 142, 0, 40, 4, 4);
    spawnEnemy(2000, 1, 1, 77, 0, 60, 2, 2);
    spawnEnemy(2012, 1, 1, 107, 0, 60, 1, 1);
    spawnEnemy(2024, 1, 1, 137, 0, 60, 5, 3);
    spawnEnemy(2036, 1, 1, 167, 0, 60, 1, 1);
    spawnEnemy(2048, 1, 1, 197, 0, 60, 4, 4);
    int time6 = 2230;
    for (;;) {
        spawnEnemy(time6 - 10, 6, 4, 32, 88, 20, 3, 4);
        spawnEnemy(time6, 7, 4, 416, 88, 20, 3, 4);
        time6 += 20;
        if (time6 >= 2550) {
            break;
        }
    }
    int time7 = 2610;
    for (;;) {
        const int time14 = time7 - 10;
        spawnEnemy(time14, 7, 5, 416, 144, 20, 6, 13);
        spawnEnemy(time7, 6, 5, 32, 144, 20, 6, 13);
        time7 += 20;
        if (time7 >= 2770) {
            break;
        }
    }
    if (stageFrame == 2900)
        startBoss(1);
    int time8 = 3132, x1 = 344;
    for (;;) {
        spawnEnemy(time8 - 12, 2, 1, x1 + 36, 0, 80, 1, 1);
        spawnEnemy(time8, 2, 1, x1, 0, 80, 5, 3);
        x1 -= 72;
        time8 += 24;
        if (x1 <= 128) {
            break;
        }
    }
    spawnEnemy(3192, 2, 1, 164, 0, 80, 1, 1);
    spawnEnemy(3204, 2, 1, 128, 0, 80, 4, 4);
    spawnEnemy(3200, 3, 2, 380, 0, 200, 7, 11);
    int time9 = 3232;
    int x2 = 104;
    for (;;) {
        spawnEnemy(time9 - 12, 1, 1, x2 - 36, 0, 80, 1, 1);
        spawnEnemy(time9, 1, 1, x2, 0, 80, 5, 3);
        x2 += 72;
        time9 += 24;
        if (x2 >= 320) {
            break;
        }
    }
    spawnEnemy(3292, 1, 1, 284, 0, 80, 1, 1);
    spawnEnemy(3304, 1, 1, 320, 0, 80, 4, 4);
    spawnEnemy(3300, 3, 2, 68, 0, 200, 7, 11);
    int time10 = 3332;
    int x3 = 344;
    for (;;) {
        spawnEnemy(time10 - 12, 2, 1, x3 + 36, 0, 80, 1, 1);
        spawnEnemy(time10, 2, 1, x3, 0, 80, 5, 3);
        x3 -= 72;
        time10 += 24;
        if (x3 <= 128) {
            break;
        }
    }
    spawnEnemy(3392, 2, 1, 164, 0, 80, 1, 1);
    spawnEnemy(3404, 2, 1, 128, 0, 80, 4, 4);
    spawnEnemy(3400, 3, 2, 380, 0, 200, 7, 11);
    int time11 = 3592;
    for (;;) {
        spawnEnemy(time11 - 12, 4, 3, 306, 0, 120, 1, 1);
        spawnEnemy(time11, 4, 3, 306, 0, 120, 5, 3);
        time11 += 24;
        if (time11 >= 3640) {
            break;
        }
    }
    spawnEnemy(3628, 4, 3, 306, 0, 120, 1, 1);
    spawnEnemy(3640, 4, 3, 306, 0, 120, 4, 4);
    spawnEnemy(3652, 4, 3, 306, 0, 120, 2, 2);
    int time12 = 3676;
    for (;;) {
        spawnEnemy(time12 - 12, 4, 3, 306, 0, 120, 5, 3);
        spawnEnemy(time12, 4, 3, 306, 0, 120, 1, 1);
        time12 += 24;
        if (time12 >= 3724) {
            break;
        }
    }
    spawnEnemy(3712, 4, 3, 306, 0, 120, 5, 3);
    spawnEnemy(3724, 4, 3, 306, 0, 120, 4, 4);
    int time13 = 3632;
    for (;;) {
        const int time14 = time13 - 12;
        spawnEnemy(time14, 5, 3, 117, 0, 40, 1, 1);
        spawnEnemy(time13, 5, 3, 117, 0, 40, 5, 3);
        time13 += 24;
        if (time13 >= 3704) {
            break;
        }
    }
    spawnEnemy(3692, 5, 3, 117, 0, 40, 4, 4);
    spawnEnemy(3860, 3, 6, 224, 8, 160, 6, 14);
    spawnEnemy(3890, 3, 6, 248, 8, 160, 6, 14);
    spawnEnemy(3890, 3, 6, 200, 8, 160, 6, 14);
    spawnEnemy(3920, 3, 6, 272, 8, 160, 6, 14);
    spawnEnemy(3920, 3, 6, 224, 8, 160, 6, 14);
    spawnEnemy(3920, 3, 6, 176, 8, 160, 6, 14);
    spawnEnemy(3950, 3, 6, 296, 8, 160, 6, 14);
    spawnEnemy(3950, 3, 6, 248, 8, 160, 6, 14);
    spawnEnemy(3950, 3, 6, 200, 8, 160, 6, 14);
    spawnEnemy(3950, 3, 6, 152, 8, 160, 6, 14);
    spawnEnemy(3980, 3, 6, 320, 8, 160, 6, 14);
    spawnEnemy(3980, 3, 6, 272, 8, 160, 6, 14);
    spawnEnemy(3980, 3, 6, 224, 8, 160, 6, 14);
    spawnEnemy(3980, 3, 6, 176, 8, 160, 6, 14);
    spawnEnemy(3980, 3, 6, 128, 8, 160, 6, 14);
    spawnEnemy(4010, 3, 6, 344, 8, 160, 6, 14);
    spawnEnemy(4010, 3, 6, 296, 8, 160, 6, 14);
    spawnEnemy(4010, 3, 6, 248, 8, 160, 6, 14);
    spawnEnemy(4010, 3, 6, 200, 8, 160, 6, 14);
    spawnEnemy(4010, 3, 6, 152, 8, 160, 6, 14);
    spawnEnemy(4010, 3, 6, 104, 8, 160, 6, 14);
    if (stageFrame == 4310)
        startBoss(2);
    endWave(4411);
}

void stageTwo() {
    spawnEnemy(100, 8, 7, 42, 0, 200, 1, 21);
    spawnEnemy(112, 8, 7, 62, 0, 200, 5, 23);
    spawnEnemy(124, 8, 7, 82, 0, 200, 1, 21);
    spawnEnemy(136, 8, 7, 102, 0, 200, 5, 23);
    spawnEnemy(148, 8, 7, 122, 0, 200, 1, 21);
    spawnEnemy(160, 8, 7, 142, 0, 200, 5, 23);
    spawnEnemy(172, 8, 7, 122, 0, 200, 1, 21);
    spawnEnemy(184, 8, 7, 102, 0, 200, 5, 23);
    spawnEnemy(196, 8, 7, 122, 0, 200, 1, 21);
    spawnEnemy(208, 8, 7, 142, 0, 200, 4, 24);
    spawnEnemy(220, 8, 7, 162, 0, 200, 5, 23);
    spawnEnemy(234, 8, 7, 182, 0, 200, 4, 24);
    spawnEnemy(246, 8, 7, 202, 0, 200, 1, 21);
    spawnEnemy(258, 8, 7, 222, 0, 200, 4, 24);
    spawnEnemy(270, 8, 7, 182, 0, 200, 1, 21);
    spawnEnemy(282, 8, 7, 142, 0, 200, 4, 24);
    spawnEnemy(124, 9, 7, 346, 0, 200, 1, 21);
    spawnEnemy(136, 9, 7, 326, 0, 200, 5, 23);
    spawnEnemy(148, 9, 7, 306, 0, 200, 1, 21);
    spawnEnemy(160, 9, 7, 286, 0, 200, 5, 23);
    spawnEnemy(172, 9, 7, 266, 0, 200, 1, 21);
    spawnEnemy(184, 9, 7, 286, 0, 200, 5, 23);
    spawnEnemy(196, 9, 7, 306, 0, 200, 1, 21);
    spawnEnemy(208, 9, 7, 286, 0, 200, 5, 23);
    spawnEnemy(220, 9, 7, 266, 0, 200, 1, 21);
    spawnEnemy(234, 9, 7, 246, 0, 200, 4, 24);
    spawnEnemy(246, 9, 7, 226, 0, 200, 5, 23);
    spawnEnemy(258, 9, 7, 206, 0, 200, 4, 24);
    spawnEnemy(270, 9, 7, 186, 0, 200, 1, 21);
    spawnEnemy(282, 9, 7, 166, 0, 200, 4, 24);
    spawnEnemy(294, 9, 7, 206, 0, 200, 1, 21);
    spawnEnemy(306, 9, 7, 246, 0, 200, 4, 24);
    stageBanner(444);
    spawnEnemy(640, 10, 8, 224, 0, 240, 7, 15);
    spawnEnemy(760, 10, 8, 96, 0, 240, 7, 15);
    spawnEnemy(760, 10, 8, 352, 0, 240, 7, 15);
    spawnEnemy(880, 10, 8, 128, 0, 240, 7, 15);
    spawnEnemy(880, 10, 8, 320, 0, 240, 7, 15);
    spawnEnemy(880, 10, 8, 160, 0, 240, 7, 15);
    spawnEnemy(880, 10, 8, 288, 0, 240, 7, 15);
    spawnEnemy(1100, 8, 7, 87, 0, 200, 1, 21);
    spawnEnemy(1112, 8, 7, 167, 0, 200, 5, 23);
    spawnEnemy(1124, 8, 7, 137, 0, 200, 1, 21);
    spawnEnemy(1136, 8, 7, 217, 0, 200, 4, 24);
    spawnEnemy(1224, 9, 7, 361, 0, 200, 1, 21);
    spawnEnemy(1236, 9, 7, 281, 0, 200, 5, 23);
    spawnEnemy(1248, 9, 7, 311, 0, 200, 1, 21);
    spawnEnemy(1260, 9, 7, 231, 0, 200, 4, 24);
    spawnEnemy(1350, 10, 8, 112, 0, 240, 6, 16);
    spawnEnemy(1350, 10, 8, 336, 0, 240, 6, 16);
    spawnEnemy(1410, 10, 8, 152, 0, 240, 6, 16);
    spawnEnemy(1410, 10, 8, 296, 0, 240, 6, 16);
    spawnEnemy(1470, 10, 8, 192, 0, 240, 6, 16);
    spawnEnemy(1470, 10, 8, 256, 0, 240, 6, 16);
    spawnEnemy(1530, 10, 8, 232, 0, 240, 6, 16);
    spawnEnemy(1530, 10, 8, 216, 0, 240, 6, 16);
    spawnEnemy(1590, 10, 8, 272, 0, 240, 6, 16);
    spawnEnemy(1590, 10, 8, 176, 0, 240, 6, 16);
    spawnEnemy(1650, 10, 8, 312, 0, 240, 6, 16);
    spawnEnemy(1650, 10, 8, 136, 0, 240, 6, 16);
    int time1 = 1824;
    for (;;) {
        spawnEnemy(time1, 11, 9, 128, 0, 240, 3, 17);
        time1 += 12;
        if (time1 >= 1908) {
            break;
        }
    }
    int time2 = 1924;
    for (;;) {
        spawnEnemy(time2, 11, 9, 224, 0, 240, 2, 17);
        time2 += 12;
        if (time2 >= 2008) {
            break;
        }
    }
    int time3 = 2024;
    for (;;) {
        spawnEnemy(time3, 11, 9, 320, 0, 240, 3, 17);
        time3 += 12;
        if (time3 >= 2108) {
            break;
        }
    }
    int time4 = 2124;
    for (;;) {
        spawnEnemy(time4, 11, 9, 224, 0, 240, 2, 17);
        time4 += 12;
        if (time4 >= 2208) {
            break;
        }
    }
    int time5 = 2224;
    for (;;) {
        spawnEnemy(time5, 11, 9, 320, 0, 240, 3, 17);
        time5 += 12;
        if (time5 >= 2308) {
            break;
        }
    }
    int time6 = 2324;
    for (;;) {
        spawnEnemy(time6, 11, 9, 128, 0, 240, 2, 17);
        time6 += 12;
        if (time6 >= 2408) {
            break;
        }
    }
    int time7 = 2424;
    for (;;) {
        spawnEnemy(time7, 11, 9, 224, 0, 240, 2, 17);
        time7 += 12;
        if (time7 >= 2580) {
            break;
        }
    }
    spawnEnemy(2640, 10, 8, 224, 0, 240, 7, 15);
    spawnEnemy(2760, 10, 8, 96, 0, 240, 7, 15);
    spawnEnemy(2760, 10, 8, 352, 0, 240, 7, 15);
    spawnEnemy(2880, 10, 8, 128, 0, 240, 7, 15);
    spawnEnemy(2880, 10, 8, 320, 0, 240, 7, 15);
    spawnEnemy(2880, 10, 8, 160, 0, 240, 7, 15);
    spawnEnemy(2880, 10, 8, 288, 0, 240, 7, 15);
    spawnEnemy(3000, 10, 8, 224, 0, 240, 7, 15);
    spawnEnemy(3000, 10, 8, 96, 0, 240, 7, 15);
    spawnEnemy(3000, 10, 8, 352, 0, 240, 7, 15);
    if (stageFrame == 3333)
        startBoss(3);
    spawnEnemy(3512, 10, 8, 92, 0, 240, 4, 24);
    spawnEnemy(3524, 10, 8, 122, 0, 240, 5, 23);
    spawnEnemy(3536, 10, 8, 152, 0, 240, 1, 21);
    spawnEnemy(3548, 10, 8, 182, 0, 240, 5, 23);
    spawnEnemy(3560, 10, 8, 212, 0, 240, 4, 24);
    spawnEnemy(3572, 10, 8, 242, 0, 240, 5, 23);
    spawnEnemy(3584, 10, 8, 272, 0, 240, 1, 21);
    spawnEnemy(3596, 10, 8, 302, 0, 240, 5, 23);
    spawnEnemy(3608, 10, 8, 332, 0, 240, 4, 24);
    spawnEnemy(3650, 11, 10, 82, 0, 300, 6, 18);
    spawnEnemy(3650, 11, 10, 366, 0, 300, 6, 18);
    spawnEnemy(3712, 10, 8, 356, 0, 240, 4, 24);
    spawnEnemy(3724, 10, 8, 326, 0, 240, 5, 23);
    spawnEnemy(3736, 10, 8, 296, 0, 240, 1, 21);
    spawnEnemy(3748, 10, 8, 266, 0, 240, 5, 23);
    spawnEnemy(3760, 10, 8, 236, 0, 240, 4, 24);
    spawnEnemy(3772, 10, 8, 206, 0, 240, 5, 23);
    spawnEnemy(3784, 10, 8, 176, 0, 240, 1, 21);
    spawnEnemy(3796, 10, 8, 146, 0, 240, 5, 23);
    spawnEnemy(3808, 10, 8, 116, 0, 240, 4, 24);
    spawnEnemy(3912, 10, 8, 92, 0, 240, 4, 24);
    spawnEnemy(3924, 10, 8, 122, 0, 240, 5, 23);
    spawnEnemy(3936, 10, 8, 152, 0, 240, 1, 21);
    spawnEnemy(3948, 10, 8, 182, 0, 240, 5, 23);
    spawnEnemy(3960, 10, 8, 212, 0, 240, 4, 24);
    spawnEnemy(3972, 10, 8, 242, 0, 240, 5, 23);
    spawnEnemy(3984, 10, 8, 272, 0, 240, 1, 21);
    spawnEnemy(3996, 10, 8, 302, 0, 240, 5, 23);
    spawnEnemy(4008, 10, 8, 332, 0, 240, 4, 24);
    spawnEnemy(3940, 9, 7, 346, 0, 200, 2, 21);
    spawnEnemy(3960, 8, 7, 102, 0, 200, 5, 23);
    spawnEnemy(3980, 9, 7, 241, 0, 200, 2, 21);
    spawnEnemy(4000, 8, 7, 207, 0, 200, 4, 24);
    int time8 = 4200;
    for (;;) {
        spawnEnemy(time8, 11, 10, 107, 0, 300, 6, 18);
        spawnEnemy(time8, 11, 10, 341, 0, 300, 6, 18);
        time8 += 150;
        if (time8 >= 5250) {
            break;
        }
    }
    int time9 = 4220;
    for (;;) {
        spawnEnemy(time9, 11, 9, 128, 0, 160, 1, 17);
        time9 += 12;
        if (time9 >= 4304) {
            break;
        }
    }
    int time10 = 4370;
    for (;;) {
        spawnEnemy(time10, 11, 9, 224, 0, 160, 2, 17);
        time10 += 12;
        if (time10 >= 4454) {
            break;
        }
    }
    int time11 = 4520;
    for (;;) {
        spawnEnemy(time11, 12, 9, 16, 80, 160, 3, 17);
        time11 += 12;
        if (time11 >= 4604) {
            break;
        }
    }
    int time12 = 4670;
    for (;;) {
        spawnEnemy(time12, 11, 9, 320, 0, 160, 4, 17);
        time12 += 12;
        if (time12 >= 4754) {
            break;
        }
    }
    int time13 = 4820;
    for (;;) {
        spawnEnemy(time13, 13, 9, 432, 80, 160, 5, 17);
        time13 += 12;
        if (time13 >= 4904) {
            break;
        }
    }
    int time14 = 4970;
    for (;;) {
        spawnEnemy(time14, 11, 9, 224, 0, 160, 7, 17);
        time14 += 12;
        if (time14 >= 5126) {
            break;
        }
    }
    int time15 = 5200;
    for (;;) {
        spawnEnemy(time15, 11, 9, 224, 0, 160, 6, 17);
        time15 += 8;
        if (time15 >= 5304) {
            break;
        }
    }
    if (stageFrame == 5380)
        startBoss(4);
    endWave(5481);
}

void stageThree() {
    spawnEnemy(120, 2, 11, 160, 0, 720, 3, 19);
    spawnEnemy(120, 1, 11, 288, 0, 720, 3, 19);
    stageBanner(321);
    spawnEnemy(500, 16, 12, 96, 0, 240, 5, 25);
    spawnEnemy(550, 15, 12, 352, 0, 240, 5, 25);
    spawnEnemy(600, 16, 12, 64, 0, 240, 1, 26);
    spawnEnemy(650, 15, 12, 384, 0, 240, 1, 26);
    spawnEnemy(700, 16, 12, 48, 0, 240, 4, 18);
    spawnEnemy(750, 15, 12, 400, 0, 240, 4, 18);
    int time1 = 840;
    int y1 = 64;
    for (;;) {
        const int time8 = time1 - 20;
        spawnEnemy(time8, 12, 14, 16, y1, 320, 6, 19);
        spawnEnemy(time1, 13, 13, 432, y1, 320, 6, 19);
        time1 += 20;
        y1 += 12;
        if (time1 >= 940) {
            break;
        }
    }
    spawnEnemy(1090, 11, 12, 320, 0, 240, 5, 25);
    spawnEnemy(1150, 11, 12, 344, 0, 240, 1, 26);
    spawnEnemy(1210, 11, 12, 296, 0, 240, 4, 18);
    spawnEnemy(1270, 11, 12, 104, 0, 240, 5, 25);
    spawnEnemy(1330, 11, 12, 152, 0, 240, 1, 26);
    spawnEnemy(1390, 11, 12, 128, 0, 240, 4, 18);
    int time2 = 1440;
    int y2 = 48;
    for (;;) {
        spawnEnemy(time2 - 20, 12, 14, 16, y2, 320, 6, 19);
        spawnEnemy(time2, 13, 13, 432, y2, 320, 6, 19);
        y2 += 12;
        time2 += 20;
        if (y2 >= 132) {
            break;
        }
    }
    spawnEnemy(1710, 3, 15, 160, 0, 480, 2, 27);
    spawnEnemy(1790, 3, 15, 352, 0, 480, 2, 27);
    spawnEnemy(1870, 3, 15, 96, 0, 480, 2, 27);
    spawnEnemy(1950, 3, 15, 288, 0, 480, 2, 27);
    spawnEnemy(2030, 3, 15, 160, 0, 480, 2, 27);
    spawnEnemy(2110, 3, 15, 352, 0, 480, 2, 27);
    spawnEnemy(2330, 1, 11, 152, 0, 560, 3, 19);
    spawnEnemy(2330, 2, 11, 296, 0, 560, 3, 19);
    spawnEnemy(2480, 1, 11, 104, 0, 560, 3, 19);
    spawnEnemy(2480, 2, 11, 344, 0, 560, 3, 19);
    spawnEnemy(2630, 2, 11, 128, 0, 560, 3, 19);
    spawnEnemy(2630, 3, 11, 224, 0, 560, 3, 19);
    spawnEnemy(2630, 1, 11, 320, 0, 560, 3, 19);
    int time3 = 2900;
    int y3 = 48;
    for (;;) {
        spawnEnemy(time3, 12, 14, 16, y3, 160, 6, 19);
        spawnEnemy(time3, 13, 13, 432, y3, 160, 6, 19);
        y3 += 12;
        time3 += 20;
        if (y3 >= 180) {
            break;
        }
    }
    if (stageFrame == 3150)
        startBoss(5);
    int time4 = 3300, y4 = 48;
    for (;;) {
        spawnEnemy(time4, 12, 17, 16, y4, 240, 7, 19);
        spawnEnemy(time4, 13, 16, 432, y4, 240, 7, 19);
        y4 += 12;
        time4 += 20;
        if (y4 >= 132) {
            break;
        }
    }
    spawnEnemy(3600, 16, 18, 128, 0, 360, 5, 25);
    spawnEnemy(3625, 15, 18, 320, 0, 360, 5, 25);
    spawnEnemy(3650, 16, 18, 96, 0, 360, 1, 26);
    spawnEnemy(3675, 15, 18, 352, 0, 360, 1, 26);
    spawnEnemy(3700, 16, 18, 64, 0, 360, 4, 18);
    spawnEnemy(3725, 15, 18, 384, 0, 360, 4, 18);
    spawnEnemy(3750, 16, 18, 152, 0, 360, 1, 26);
    spawnEnemy(3775, 15, 18, 296, 0, 360, 1, 26);
    spawnEnemy(3800, 16, 18, 128, 0, 360, 5, 25);
    spawnEnemy(3825, 15, 18, 320, 0, 360, 5, 25);
    spawnEnemy(3850, 16, 18, 104, 0, 360, 3, 28);
    spawnEnemy(3875, 15, 18, 344, 0, 360, 3, 28);
    spawnEnemy(4110, 3, 15, 288, 0, 480, 2, 27);
    spawnEnemy(4210, 3, 15, 96, 0, 480, 2, 27);
    spawnEnemy(4310, 3, 15, 352, 0, 480, 2, 27);
    spawnEnemy(4360, 3, 15, 160, 0, 480, 2, 27);
    spawnEnemy(4460, 3, 15, 288, 0, 480, 2, 27);
    spawnEnemy(4510, 3, 15, 96, 0, 480, 2, 27);
    spawnEnemy(4560, 3, 15, 224, 0, 480, 2, 27);
    int kind1 = 1;
    int time5 = 4805;
    int y5 = 208;
    int index1 = kind1 + 6;
    for (;;) {
        spawnEnemy(time5 - 35, 17, 19, 432, y5, 320, kind1, 29);
        spawnEnemy(time5, 18, 19, 16, y5, 320, kind1, 29);
        kind1 += 1;
        y5 -= 12;
        time5 += 35;
        if (--index1 == 0) {
            break;
        }
    }
    int kind2 = index1 + 1;
    int y6 = index1 + 112;
    int time6 = 5110;
    int index2 = kind2 + 6;
    for (;;) {
        spawnEnemy(time6, 7, 20, 432, y6, 160, kind2, 27);
        spawnEnemy(time6, 6, 20, 16, y6, 160, kind2, 27);
        time6 += 35;
        kind2 += 1;
        y6 += 12;
        if (--index2 == 0) {
            break;
        }
    }
    int kind3 = index2 + 1;
    int time7 = 5485;
    int y7 = 240;
    int index3 = kind3 + 6;
    for (;;) {
        const int time8 = time7 - 35;
        spawnEnemy(time8, 18, 19, 16, y7, 240, kind3, 28);
        spawnEnemy(time7, 17, 19, 432, y7, 240, kind3, 28);
        kind3 += 1;
        y7 -= 12;
        time7 += 35;
        if (--index3 == 0) {
            break;
        }
    }
    if (stageFrame == 5940)
        startBoss(6);
    endWave(6041);
}

void stageFour() {
    int i, j;
    for (i = 0; i < 7; ++i) {
        for (j = 0; j < 3; ++j) {
            spawnEnemy(120 + 10 * i + 190 * j, 19, 21, 68, 480, 240, i + 1, 30);
            spawnEnemy(200 + 10 * i + 190 * j, 20, 21, 380, 480, 240, i + 1, 30);
        }
        for (j = 0; j < 4; ++j) {
            spawnEnemy(740 + (8 - j) * i + 56 * j, 19, 21, 68, 480, 160, i + 1, 30);
            spawnEnemy(740 + (8 - j) * i + 56 * j, 20, 21, 380, 480, 160, i + 1, 30);
        }
        for (j = 0; j < 2; ++j) {
            spawnEnemy(1240 + (10 - j) * i + 210 * j, 21, 22, 68 + j * 12, 0, 240, i + 1, 31);
            spawnEnemy(1340 + (10 - j) * i + 210 * j, 22, 22, 368 - j * 12, 0, 240, i + 1, 31);
        }
        spawnEnemy(1710 + 8 * i, 21, 22, 92, 0, 240, i + 1, 31);
        spawnEnemy(1630 + 8 * i, 22, 22, 344, 0, 240, i + 1, 31);
        spawnEnemy(1880 + 8 * i, 19, 21, 68, 480, 160, i + 1, 30);
        spawnEnemy(1860 + 8 * i, 20, 21, 380, 480, 160, i + 1, 30);
        for (j = 0; j < 3; ++j) {
            spawnEnemy(2020 + 45 * i + 220 * j, 51, 23, 212 - 24 * i, 0, 280, j % 2 == 0 ? 7 - i : i + 1, 31);
            spawnEnemy(2020 + 45 * i + 220 * j, 51, 23, 236 + 24 * i, 0, 280, j % 2 == 0 ? 7 - i : i + 1, 31);
        }
    }
    stageBanner(1100);
    for (i = 0; i < 5; ++i) {
        for (j = 0; j < 3; ++j) {
            spawnEnemy(2840 + 40 * i, 23, 24, 416 - 38 * j, 0, 240, i + j + 1, 32);
            spawnEnemy(3020 + 40 * i, 24, 24, 32 + 38 * j, 0, 240, i + j + 1, 32);
            spawnEnemy(3180 + 40 * i, 23, 24, 416 - 42 * j, 0, 240, i + j + 1, 32);
            spawnEnemy(3320 + 40 * i, 24, 24, 32 + 42 * j, 0, 240, i + j + 1, 32);
            spawnEnemy(3440 + 40 * i, 23, 24, 416 - 46 * j, 0, 240, i + j + 1, 32);
            spawnEnemy(3540 + 40 * i, 24, 24, 32 + 46 * j, 0, 240, i + j + 1, 32);
            spawnEnemy(3620 + 40 * i, 23, 24, 416 - 50 * j, 0, 240, i + j + 1, 32);
            spawnEnemy(3680 + 40 * i, 24, 24, 32 + 50 * j, 0, 240, i + j + 1, 32);
        }
    }
    for (j = 0; j < 2; ++j)
        spawnEnemy(2960 + 270 * j, 3, 2, 224, 0, 480, 7, 6);
    if (stageFrame == 4000)
        startBoss(7);

    for (i = 0; i < 7; ++i) {
        spawnEnemy(4150 + 16 * i, 25, 25, 16, 86, 240, i + 1, 33);
        spawnEnemy(4270 + 16 * i, 26, 25, 432, 86, 240, i + 1, 33);
        spawnEnemy(4390 + 16 * i, 25, 25, 16, 106, 240, i + 1, 33);
        spawnEnemy(4390 + 16 * i, 26, 25, 432, 106, 240, i + 1, 33);
        spawnEnemy(4580 + 8 * i, 19, 21, 68, 480, 160, i + 1, 31);
        spawnEnemy(4600 + 8 * i, 20, 21, 380, 480, 160, i + 1, 31);
        for (j = 0; j < 2; ++j) {
            spawnEnemy(4690 + (10 - 2 * j) * i + 120 * j, 25, 22, 16, 66, 120, i + 1, 33);
            spawnEnemy(4690 + (10 - 2 * j) * i + 120 * j, 26, 22, 432, 66, 120, i + 1, 33);
        }
        for (j = 0; j < 2; ++j) {
            spawnEnemy(4940 + 12 * i + 60 * j, 25, 25, 16, 76 + j * 20, 200, i + 1, 33);
            spawnEnemy(4940 + 12 * i + 60 * j, 26, 25, 432, 76 + j * 20, 200, i + 1, 33);
        }
        spawnEnemy(5150 + 12 * i, 26, 24, 432, 66, 160, i + 1, 34);
        spawnEnemy(5245 + 11 * i, 25, 24, 16, 86, 160, 7 - i, 34);
        spawnEnemy(5330 + 10 * i, 26, 24, 432, 76, 160, i + 1, 34);
        spawnEnemy(5405 + 9 * i, 25, 24, 16, 96, 160, 7 - i, 34);
        spawnEnemy(5470 + 8 * i, 26, 24, 432, 86, 160, i + 1, 34);
        spawnEnemy(5525 + 7 * i, 25, 24, 16, 106, 160, 7 - i, 34);
        spawnEnemy(5570 + 6 * i, 26, 24, 432, 96, 160, i + 1, 34);
        for (j = 0; j < 2; ++j) {
            spawnEnemy(5700 + 35 * i + 160 * j, 51, 23, 68 + 24 * i, 0, 280, j % 2 == 0 ? 7 - i : i + 1, 32);
            spawnEnemy(5700 + 35 * i + 160 * j, 51, 23, 380 - 24 * i, 0, 280, j % 2 == 0 ? 7 - i : i + 1, 32);
        }
        spawnEnemy(6220 + 8 * i, 19, 21, 68, 480, 160, i + 1, 31);
        spawnEnemy(6200 + 8 * i, 20, 21, 380, 480, 160, i + 1, 31);
        for (j = 0; j < 5; ++j) {
            spawnEnemy(6310 + (12 - j) * i + (120 - 5 * j) * j, 25, 22, 16, 66, 120, i + 1, 33);
            spawnEnemy(6310 + (12 - j) * i + (120 - 5 * j) * j, 26, 22, 432, 66, 120, i + 1, 33);
        }
        spawnEnemy(6940 + (80 - 4 * i) * i, 52, 35 + i % 2, 144 + 8 * i, 0, 160, i + 1, 32);
        spawnEnemy(6980 + (80 - 4 * i) * i, 52, 36 - i % 2, 304 - 8 * i, 0, 160, 7 - i, 32);
        spawnEnemy(7260 + (70 - 4 * i) * i, 52, 36 - i % 2, 176 - 8 * i, 0, 160, 7 - i, 32);
        spawnEnemy(7300 + (70 - 4 * i) * i, 52, 35 + i % 2, 272 + 8 * i, 0, 160, i + 1, 32);
        spawnEnemy(7540 + (60 - 4 * i) * i, 52, 35 + i % 2, 112 + 8 * i, 0, 160, i + 1, 32);
        spawnEnemy(7580 + (60 - 4 * i) * i, 52, 36 - i % 2, 336 - 8 * i, 0, 160, 7 - i, 32);
        spawnEnemy(7900 + (50 - 4 * i) * i, 19, 37, 50, 480, 160, 7 - i, 31);
        spawnEnemy(7900 + (50 - 4 * i) * i, 20, 37, 398, 480, 160, i + 1, 31);
    }
    spawnEnemy(8200, 27, 26, 224, 0, 18000, 1, 35);
    if (stageFrame == 9000)
        startBoss(8);
    endWave(9100);
}

void stageFive() {
    int i, j, k;
    for (i = 0; i < 2; i++) {
        spawnEnemy(100, 30 + i, 27, 160 + 128 * i, 0, 1000, 1, 36);
        spawnEnemy(320 + 20 * i, 30 + i, 27, 192 + 64 * i, 0, 1000, 4, 36);
        spawnEnemy(320 + 20 * i, 32 + i, 27, 352 - 256 * i, 0, 1000, 5, 36);
        spawnEnemy(680, 31 - i, 27, 288 - 128 * i, 0, 1000, 2, 36);
        spawnEnemy(680, 34, 28 + i, 224, 0, 1200, 3, 36);
        spawnEnemy(1000 + 20 * i, 33 - i, 27, 176 + 96 * i, 0, 1000, 1, 36);
        spawnEnemy(1120 + 20 * i, 31 - i, 27, 296 - 144 * i, 0, 1000, 6, 36);
        spawnEnemy(1240, 34, 27, 116 + 216 * i, 0, 1000, 7, 36);
    }
    stageBanner(1550);
    spawnEnemy(1760, 35, 30, 432, 56, 600, 2, 37);
    spawnEnemy(1760, 36, 30, 16, 56, 600, 5, 37);
    for (i = 0; i < 9; i++) {
        spawnEnemy(2000 + i * 20, 37, 31, 384, 0, 240, 3, 38);
        spawnEnemy(2000 + i * 20, 38, 31, 64, 0, 240, 3, 38);
        spawnEnemy(2200 + i * 20, 37, 31, 256, 0, 240, 4, 38);
        spawnEnemy(2200 + i * 20, 38, 31, 192, 0, 240, 4, 38);
        spawnEnemy(2400 + i * 20, 37, 31, 368, 0, 240, 7, 38);
        spawnEnemy(2400 + i * 20, 38, 31, 80, 0, 240, 7, 38);
    }
    spawnEnemy(2700, 34, 32, 344, 0, 900, 1, 39);
    spawnEnemy(2740, 34, 32, 224, 0, 900, 2, 39);
    spawnEnemy(2780, 34, 32, 144, 0, 900, 3, 39);
    spawnEnemy(2820, 34, 32, 264, 0, 900, 4, 39);
    spawnEnemy(2860, 34, 32, 104, 0, 900, 5, 39);
    spawnEnemy(2900, 34, 32, 184, 0, 900, 6, 39);
    spawnEnemy(2940, 34, 32, 304, 0, 900, 7, 39);
    spawnEnemy(2980, 34, 32, 244, 0, 900, 7, 39);
    spawnEnemy(3020, 34, 32, 124, 0, 900, 6, 39);
    spawnEnemy(3060, 34, 32, 284, 0, 900, 5, 39);
    spawnEnemy(3100, 34, 32, 164, 0, 900, 4, 39);
    spawnEnemy(3140, 34, 32, 224, 0, 900, 3, 39);
    spawnEnemy(3180, 34, 32, 204, 0, 900, 2, 39);
    spawnEnemy(3220, 34, 32, 274, 0, 900, 1, 39);
    spawnEnemy(3220, 34, 32, 174, 0, 900, 1, 39);
    for (i = 0; i < 2; i++) {
        spawnEnemy(3340, 30 + i, 27, 160 + 128 * i, 0, 1200, 7, 36);
        spawnEnemy(3500, 31 - i, 27, 288 - 128 * i, 0, 1200, 2, 36);
        spawnEnemy(3640, 30 + i, 27, 144 + 160 * i, 0, 1200, 7, 36);
        spawnEnemy(3760, 31 - i, 27, 304 - 160 * i, 0, 1200, 2, 36);
    }
    spawnEnemy(3380, 39, 33, 432, 24, runData.difficulty ? 2000 : 1000, 6, 39);
    spawnEnemy(3540, 40, 33, 16, 24, runData.difficulty ? 2000 : 1000, 3, 39);
    spawnEnemy(3680, 39, 33, 432, 24, runData.difficulty ? 2000 : 1000, 5, 39);
    spawnEnemy(3800, 40, 33, 16, 24, runData.difficulty ? 2000 : 1000, 4, 39);
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 6; j++) {
            spawnEnemy(4100 + 10 * i + (120 - 5 * i) * j, 30, 34, 384 - 32 * i, 0, 200, i + 1, 36);
            spawnEnemy(4260 + 10 * i + (120 - 5 * i) * j, 31, 34, 64 + 32 * i, 0, 200, 7 - i, 36);
        }
    }
    if (stageFrame == 5000)
        startBoss(9);
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 2; j++) {
            spawnEnemy(5140 + 20 * i, 41, 0, 224 + (j ? 1 : -1) * 50 * i, 0, 5000, 8 + (i % 2 == 0 ? 0 : 1),
                       0);
            spawnEnemy(5250 + 20 * i, 41, 0, 224 + (j ? 1 : -1) * 50 * (4 - i), 0, 5000,
                       9 - (i % 2 == 0 ? 0 : 1), 0);
        }
    }
    spawnEnemy(5220, 41, 38, 224, 0, 1000, 1, 36);
    spawnEnemy(5235, 41, 38, 174, 0, 500, 3, 36);
    spawnEnemy(5235, 41, 38, 274, 0, 500, 2, 36);
    spawnEnemy(5250, 41, 38, 224, 0, 1000, 4, 36);
    for (i = 0; i < 6; i++)
        for (j = 0; j < 2; j++)
            for (k = 0; k < 2; k++) {
                spawnEnemy(5430 + 10 * i + 50 * j + 200 * k, 41, 0,
                           runData.difficulty == 0 ? 32 + 50 * i : 416 - 50 * i, 0, 5000,
                           8 + (j % 2 == 0 ? 0 : 1), 0);
                spawnEnemy(5530 + 10 * i + 50 * j + 200 * k, 41, 0,
                           runData.difficulty == 0 ? 416 - 50 * i : 32 + 50 * i, 0, 5000,
                           8 + (j % 2 == 0 ? 0 : 1), 0);
            }
    for (i = 0; i < 2; i++) {
        spawnEnemy(5600 + 100 * i, 44, 38, 224, 0, 500, 5, 36);
        spawnEnemy(5800, 42 + i, 38, 160 + 128 * i, 0, 1000, 7 - i, 36);
    }
    for (i = 0; i < 7; i++) {
        spawnEnemy(6100 + i * 20, 37, 31, 384, 0, 240, i + 1, 38);
        spawnEnemy(6100 + i * 20, 38, 31, 64, 0, 240, i + 1, 38);
        spawnEnemy(6200 + i * 20, 37, 31, 352, 0, 240, i + 1, 38);
        spawnEnemy(6200 + i * 20, 38, 31, 96, 0, 240, i + 1, 38);
        spawnEnemy(6300 + i * 20, 37, 31, 256, 0, 240, i + 1, 38);
        spawnEnemy(6300 + i * 20, 38, 31, 192, 0, 240, i + 1, 38);
        spawnEnemy(6400 + i * 20, 37, 31, 320, 0, 240, i + 1, 38);
        spawnEnemy(6400 + i * 20, 38, 31, 128, 0, 240, i + 1, 38);
        spawnEnemy(6500 + i * 20, 37, 31, 368, 0, 240, i + 1, 38);
        spawnEnemy(6500 + i * 20, 38, 31, 80, 0, 240, i + 1, 38);
    }
    for (i = 0; i < runData.difficulty + 3; i++)
        for (j = 0; j < 3; j++) {
            spawnEnemy(6730 + 60 * i + 200 * j, 45, 0, 16, 60 * i, 5000, 8, 0);
            spawnEnemy(6770 + 60 * i + 200 * j, 45, 0, 16, 60 * i, 5000, 9, 0);
            spawnEnemy(6820 + 60 * i + 200 * j, 46, 0, 432, 60 * i, 5000, 8, 0);
            spawnEnemy(6860 + 60 * i + 200 * j, 46, 0, 432, 60 * i, 5000, 9, 0);
        }
    for (i = 0; i < 2; i++) {
        spawnEnemy(6850, 42 + i, 38, 128 + i * 192, 0, 500, 1 + i, 36);
        spawnEnemy(7190, 42 + i, 38, 164 + i * 120, 0, 500, 7 - i, 36);
    }
    spawnEnemy(7020, 44, 38, 224, 0, 500, 4, 36);
    for (i = 0; i < 4; i++)
        for (j = 0; j < (runData.difficulty + 3) * 2; j++) {
            spawnEnemy(7500 + 120 * i + 12 * j, 47, 0, 16, 48 + 120 * i, 5000, 8 + (j % 2 == 0), 0);
            spawnEnemy(7560 + 120 * i + 12 * j, 48, 0, 432, 108 + 120 * i, 5000, 8 + (j % 2 == 0), 0);
        }
    spawnEnemy(7740, 39, 33, 432, 24, runData.difficulty ? 2000 : 1000, 6, 39);
    spawnEnemy(7740, 40, 33, 16, 24, runData.difficulty ? 2000 : 1000, 3, 39);
    for (i = 0; i < 7; ++i)
        for (j = 0; j < 2; ++j)
            spawnEnemy(8060 + 20 * i, 34, 32, j == 0 ? 64 + 21 * i : 384 - 21 * i, 0, 320, i + 1, 39);
    for (i = 0; i < 32; ++i)
        for (j = 0; j < 2; ++j)
            spawnEnemy(8400 + 40 * i + 20 * j, 49, 0, 32 + GetRand(384), 0, 2000, 8 + j, 0);
    spawnEnemy(8500, 30, 39, 224, 0, 120, 7, 40);
    for (i = 0; i < 2; i++)
        spawnEnemy(8700 + i, 30, 39, 284 + 40 * i, 0, 120, 6 - i, 40);
    for (i = 0; i < 3; i++)
        spawnEnemy(8900 + i, 30, 39, 144 - 30 * i, 0, 120, 4 - i, 40);
    for (i = 0; i < 4; i++)
        spawnEnemy(9100 + i, 30, 39, 214 + 40 * i, 0, 120, i + 1, 40);
    for (i = 0; i < 5; i++)
        spawnEnemy(9300 + i, 30, 39, 124 + 50 * i, 0, 120, 7 - i, 40);
    for (i = 0; i < 6; i++)
        spawnEnemy(9450 + i, 30, 39, 99 + 50 * i, 0, 120, i + 1, 40);
    for (i = 0; i < 7; i++)
        spawnEnemy(9600 + i, 30, 39, 74 + 50 * i, 0, 120, 7 - i, 40);
    if (stageFrame == 9800)
        startBoss(10);
    if (stageFrame >= 9810 && stageFrame <= 10180 && stageFrame % 7 == 0) {
        PlaySoundMem(sounds[1], DX_PLAYTYPE_BACK);
        spawnEffect(1, 4, boss.x - 128. + randomFloat(256.), boss.y - 108. + randomFloat(216.));
    }
    if (stageFrame >= 10190 && stageFrame <= 10190 + 20 && stageFrame % 10 == 0) {
        PlaySoundMem(sounds[7], DX_PLAYTYPE_BACK);
        spawnEffect(11, 4, boss.x, boss.y);
    }
    endWave(10100);
}

void stageExtra() {
    int i, j, k;
    for (i = 0; i < 7; ++i) {
        spawnEnemy(60 + 24 * i, 4, 51, 344, 0, 260, 1, 51);
        spawnEnemy(72 + 24 * i, 4, 51, 364, 0, 260, 2, 52);
        spawnEnemy(290 + 24 * i, 5, 51, 134, 0, 260, 3, 51);
        spawnEnemy(302 + 24 * i, 5, 51, 114, 0, 260, 4, 52);
        spawnEnemy(510 + 24 * i, 61, 51, 304, 0, 260, 5, 51);
        spawnEnemy(522 + 24 * i, 61, 51, 324, 0, 260, 6, 52);
        spawnEnemy(720 + 24 * i, 62, 51, 94, 0, 260, 7, 51);
        spawnEnemy(732 + 24 * i, 62, 51, 74, 0, 260, 1, 52);
        for (j = 0; j < 3; ++j) {
            spawnEnemy(270 + 10 * i + 220 * j, 19, 21, 68, 480, 240, i + 1, 51 + i % 2);
            spawnEnemy(270 + 10 * i + 220 * j, 20, 21, 380, 480, 240, i + 1, 51 + i % 2);
            spawnEnemy(3330 + 10 * i + 800 * j, 19, 21, 68, 480, 240, i + 1, 51 + i % 2);
            spawnEnemy(3330 + 10 * i + 800 * j, 20, 21, 380, 480, 240, i + 1, 51 + i % 2);
        }
    }
    stageBanner(950);
    spawnEnemy(1160, 35, 52, 432, 56, 600, 2, 70);
    spawnEnemy(1160, 36, 52, 16, 56, 600, 6, 71);
    for (i = 0; i < 16; ++i)
        spawnEnemy(1400 + 3 * i, 44, 53, 224 + (i % 2 == 0 ? 10 : -10) * (i + 1), 0, 300, i % 7 + 1,
                   i % 2 + 51);
    for (i = 0; i < 15; ++i) {
        spawnEnemy(1480 + 6 * i, 35 + (i == 14 ? 30 : 0), 54, 432, 14 + 30 * i, 150, i % 7 + 1, i % 2 + 51);
        spawnEnemy(1483 + 6 * i, 36 + (i == 14 ? 30 : 0), 55, 16, 29 + 30 * i, 150, i % 7 + 1, i % 2 + 51);
    }
    for (i = 0; i < 23; ++i) {
        spawnEnemy(1800 + 6 * i, 44, 53, 392 - 15 * i, 0, 300, i % 7 + 1, i % 2 + 51);
        spawnEnemy(2030 + 6 * i, 44, 53, 56 + 15 * i, 0, 300, i % 7 + 1, i % 2 + 51);
        spawnEnemy(1803 + 6 * i, 35 + (i == 22 ? 30 : 0), 54, 432, 40 + 18 * i, 150, i % 7 + 1, i % 2 + 51);
        spawnEnemy(2033 + 6 * i, 36 + (i == 22 ? 30 : 0), 55, 16, 58 + 18 * i, 150, i % 7 + 1, i % 2 + 51);
    }
    for (i = 0; i < 29; ++i) {
        spawnEnemy(2480 + 6 * i, 44, 57, 224 + (i % 2 == 0 ? 6 : -6) * (i + 1), 0, 300, i % 7 + 1,
                   i % 2 + 51);
        spawnEnemy(2700 + 6 * i, 36, 57, 16, 422 - 12 * i, 150, i % 7 + 1, i % 2 + 51);
        spawnEnemy(2703 + 6 * i, 35, 57, 432, 434 - 12 * i, 150, i % 7 + 1, i % 2 + 51);
    }
    for (i = 0; i < 24; ++i)
        for (j = 0; j < 3; ++j) {
            spawnEnemy(3070 + 100 * i + 18 * j, 64, 58 + i / 4, 432, 34 + 36 * j,
                       200 + (runData.ship == 1 ? 280 : 0), 7 - j % 7, j % 2 + 54);
            spawnEnemy(3120 + 100 * i + 18 * j, 63, 58 + i / 4, 16, 106 - 36 * j,
                       200 + (runData.ship == 1 ? 280 : 0), 7 - j % 7, 55 - j % 2);
        }
    spawnEnemy(5550, 44, 52, 224, 0, 1600, 2, 53);
    if (stageFrame == 5760)
        startBoss(15);
    if (stageFrame >= 5770 && stageFrame <= 5870 && stageFrame % 7 == 0) {
        PlaySoundMem(sounds[1], DX_PLAYTYPE_BACK);
        spawnEffect(1, 4, boss.x - 128. + randomFloat(256.), boss.y - 108. + randomFloat(216.));
    }
    if (stageFrame >= 5880 && stageFrame <= 5880 + 20 && stageFrame % 10 == 0) {
        PlaySoundMem(sounds[7], DX_PLAYTYPE_BACK);
        spawnEffect(11, 4, boss.x, boss.y);
    }
    for (int idx = 0; idx < 5; ++idx) {
        for (i = 0; i < 5; ++i) {
            spawnEnemy(5920 + 5 * idx, 53, 0, 32 + 42 * i, 0, 5000, 8 + (runData.captures % 2 == 0), 0);
            spawnEnemy(5920 + 5 * idx, 53, 0, 416 - 42 * i, 0, 5000, 8 + (runData.captures % 2 != 0), 0);
            spawnEnemy(5965 + 5 * idx, 53, 0, 74 + 42 * (i + 2 * (i / 2)), 0, 5000,
                       8 + (runData.captures % 2 == 0), 0);
            spawnEnemy(5965 + 5 * idx, 53, 0, 374 - 42 * (i + 2 * (i / 2)), 0, 5000,
                       8 + (runData.captures % 2 != 0), 0);
            spawnEnemy(6010 + 5 * idx, 53, 0, 32 + 84 * i, 0, 5000, 8 + (runData.captures % 2 == 0), 0);
            spawnEnemy(6010 + 5 * idx, 53, 0, 416 - 84 * i, 0, 5000, 8 + (runData.captures % 2 != 0), 0);
            spawnEnemy(6055 + 5 * idx, 53, 0, 32 + 84 * i, 0, 5000, 8 + (runData.captures % 2 != 0), 0);
            spawnEnemy(6055 + 5 * idx, 53, 0, 416 - 84 * i, 0, 5000, 8 + (runData.captures % 2 == 0), 0);
        }
        for (j = 0; j < 2; ++j) {
            spawnEnemy(6100 + 5 * idx, 53, 0, 32 + 42 * j, 0, 5000, 8 + (runData.captures % 2 != 0), 0);
            spawnEnemy(6145 + 5 * idx, 53, 0, 416 - 42 * j, 0, 5000, 8 + (runData.captures % 2 != 0), 0);
            spawnEnemy(6190 + 5 * idx, 53, 0, 416 - 42 * j, 0, 5000, 8 + (runData.captures % 2 == 0), 0);
            spawnEnemy(6235 + 5 * idx, 53, 0, 32 + 42 * j, 0, 5000, 8 + (runData.captures % 2 == 0), 0);
            spawnEnemy(6100 + 5 * idx, 53, 0, 116 + 42 * j, 0, 5000, 8 + (runData.captures % 2 == 0), 0);
            spawnEnemy(6145 + 5 * idx, 53, 0, 332 - 42 * j, 0, 5000, 8 + (runData.captures % 2 == 0), 0);
            spawnEnemy(6190 + 5 * idx, 53, 0, 332 - 42 * j, 0, 5000, 8 + (runData.captures % 2 != 0), 0);
            spawnEnemy(6235 + 5 * idx, 53, 0, 116 + 42 * j, 0, 5000, 8 + (runData.captures % 2 != 0), 0);
        }
        for (j = 0; j < 6; ++j) {
            spawnEnemy(6100 + 5 * idx, 53, 0, 416 - 42 * j, 0, 5000,
                       8 + ((runData.captures % 2 != 0) + (idx == 0 && j == 5)) % 2, 0);
            spawnEnemy(6145 + 5 * idx, 53, 0, 32 + 42 * j, 0, 5000,
                       8 + ((runData.captures % 2 != 0) + (idx == 0 && j == 5)) % 2, 0);
            spawnEnemy(6190 + 5 * idx, 53, 0, 32 + 42 * j, 0, 5000,
                       8 + ((runData.captures % 2 == 0) + (idx == 0 && j == 5)) % 2, 0);
            spawnEnemy(6235 + 5 * idx, 53, 0, 416 - 42 * j, 0, 5000,
                       8 + ((runData.captures % 2 == 0) + (idx == 0 && j == 5)) % 2, 0);
        }
        for (j = 0; j < 10; ++j) {
            spawnEnemy(6280 + 30 * idx, 53, 0, 32 + 42 * j, 0, 2000, 8 + GetRand(1), 0);
            spawnEnemy(6445 + 20 * idx, 53, 0, 32 + 42 * j, 0, 1500, 8 + GetRand(1), 0);
            spawnEnemy(6570 + 10 * idx, 53, 0, 32 + 42 * j, 0, 1000, 8 + GetRand(1), 0);
            spawnEnemy(6655 + 5 * idx, 53, 0, 32 + 42 * j, 0, 500, 8 + GetRand(1), 0);
            spawnEnemy(6700 + 25 * idx, 11, 71, 32 + 40 * j + 4 * idx, 0, 200, 1 + GetRand(6), 56 + idx % 2);
            spawnEnemy(6825 + 20 * idx, 11, 72, 416 - 40 * j - 4 * idx, 0, 200, 1 + GetRand(6), 57 - idx % 2);
            spawnEnemy(6925 + 25 * idx, 11, 71, 32 + 40 * j - 6 * idx, 0, 200, 1 + GetRand(6), 56 + idx % 2);
            spawnEnemy(7050 + 20 * idx, 11, 72, 416 - 40 * j + 6 * idx, 0, 200, 1 + GetRand(6), 57 - idx % 2);
            spawnEnemy(7300 + 25 * idx, 12, 73, 16, 16 + 43 * j + 8 * idx, 100, 1 + GetRand(6), 56 + idx % 2);
            spawnEnemy(7425 + 20 * idx, 12, 72, 16, 26 + 43 * j + 8 * idx, 100, 1 + GetRand(6), 57 - idx % 2);
            spawnEnemy(7525 + 25 * idx, 13, 74, 432, 21 + 43 * j + 8 * idx, 100, 1 + GetRand(6),
                       56 + idx % 2);
            spawnEnemy(7650 + 20 * idx, 13, 72, 432, 31 + 43 * j + 8 * idx, 100, 1 + GetRand(6),
                       57 - idx % 2);
            for (k = 0; k < 3; k++) {
                spawnEnemy(7965 + 20 * idx + 300 * k, 52, 75 + idx % 2, 32 + 40 * j + 5 * idx, 0, 50,
                           1 + GetRand(6), 58 + idx % 2);
                spawnEnemy(7975 + 20 * idx + 300 * k, 52, 75 + idx % 2, 416 - 40 * j - 5 * idx, 0, 50,
                           1 + GetRand(6), 59 - idx % 2);
                spawnEnemy(8065 + 20 * idx + 300 * k, 52, 75 + idx % 2, 42 + 40 * j + 5 * idx, 0, 50,
                           1 + GetRand(6), 58 + idx % 2);
                spawnEnemy(8075 + 20 * idx + 300 * k, 52, 76 - idx % 2, 406 - 40 * j - 5 * idx, 0, 50,
                           1 + GetRand(6), 59 - idx % 2);
                spawnEnemy(8165 + 20 * idx + 300 * k, 52, 76 - idx % 2, 421 - 40 * j - 5 * idx, 0, 50,
                           1 + GetRand(6), 58 + idx % 2);
                spawnEnemy(8175 + 20 * idx + 300 * k, 52, 76 - idx % 2, 27 + 40 * j + 5 * idx, 0, 50,
                           1 + GetRand(6), 59 - idx % 2);
            }
        }
    }
    for (i = 0; i < 3; ++i) {
        spawnEnemy(8900 + 75 * i, 68, 77, 16, 24, 1000, i + 1, 60 + i % 2);
        spawnEnemy(8900 + 75 * i, 67, 77, 432, 24, 1000, 7 - i, 61 - i % 2);
    }
    for (i = 0; i < 208; ++i) {
        for (j = 0; j < 2; ++j) {
            spawnEnemy(9200 + 5 * i + 2715 * j, 53, 0, 68, 0, 5000, 8 + (runData.ship == 0), 0);
            spawnEnemy(9200 + 5 * i + 2715 * j, 53, 0, 380, 0, 5000, 8 + (runData.ship == 0), 0);
            spawnEnemy(10490 + 5 * i, 53, 0, 68 + 42 * j, 0, 5000, 8 + (runData.ship == 0), 0);
            spawnEnemy(10490 + 5 * i, 53, 0, 380 - 42 * j, 0, 5000, 8 + (runData.ship == 0), 0);
            spawnEnemy(11915 + 5 * i + 1040 * j, 53, 0, 110, 0, 5000, runData.ship + j == 1 ? 9 : 8, 0);
            spawnEnemy(11915 + 5 * i + 1040 * j, 53, 0, 338, 0, 5000, runData.ship + j == 1 ? 9 : 8, 0);
        }
        spawnEnemy(12955 + 5 * i, 53, 0, 68, 0, 5000, 8 + (runData.ship == 1), 0);
        spawnEnemy(12955 + 5 * i, 53, 0, 380, 0, 5000, 8 + (runData.ship == 1), 0);
    }
    for (i = 0; i < 12; ++i)
        for (j = 0; j < 3; ++j) {
            spawnEnemy(9230 + 80 * i + 16 * j, 64, 78 + i / 4, 432, 34 + 36 * j, 200, (5 - j) % 7,
                       j % 2 + 60);
            spawnEnemy(9270 + 80 * i + 16 * j, 63, 78 + i / 4, 16, 106 - 36 * j, 200, (j + 3) % 7,
                       61 - j % 2);
            spawnEnemy(10520 + 80 * i + 16 * j, 63, 81 + i / 4, 16, 106 - 36 * j, 200, (j + 2) % 7,
                       64 - j % 2);
            spawnEnemy(10560 + 80 * i + 16 * j, 64, 81 + i / 4, 432, 34 + 36 * j, 200, (6 - j) % 7,
                       63 + j % 2);
        }
    for (i = 0; i < 48; ++i)
        for (j = 0; j < 5; ++j) {
            spawnEnemy(11945 + 40 * i + 8 * j, 64, 84 + i / 6, 432, 34 + 24 * j, 50, (i + j) % 7 + 1,
                       j % 2 + 66);
            spawnEnemy(11985 + 40 * i + 8 * j, 63, 84 + i / 6, 16, 130 - 24 * j, 50, 7 - (i + j) % 7,
                       67 - j % 2);
        }
    for (i = 0; i < 18; ++i) {
        spawnEnemy(10240 + 5 * i, 53, 0, 74, 0, 5000, 8 + (runData.ship == 1), 0);
        spawnEnemy(10240 + 5 * i, 53, 0, 374, 0, 5000, 8 + (runData.ship == 1), 0);
    }
    for (i = 0; i < 8; ++i)
        for (j = 0; j < 6; ++j)
            spawnEnemy(10265 + 5 * i, 53, 0, 116 + 42 * j, 0, 5000, 8 + (runData.ship == 0), 0);
    spawnEnemy(10350, 69, 52, 224, 0, 1600, 6, 62);
    for (i = 0; i < 32; ++i) {
        spawnEnemy(10330 + 5 * i, 53, 0, 68, 0, 5000, 8 + (runData.ship == 0), 0);
        spawnEnemy(10330 + 5 * i, 53, 0, 380, 0, 5000, 8 + (runData.ship == 0), 0);
    }
    for (i = 0; i < 2; ++i) {
        for (j = 0; j < 4; ++j) {
            spawnEnemy(11530 + 5 * j, 53, 0, 74 + 42 * i, 0, 5000, 8 + (runData.ship == 1), 0);
            spawnEnemy(11530 + 5 * j, 53, 0, 374 - 42 * i, 0, 5000, 8 + (runData.ship == 1), 0);
        }
        for (j = 0; j < 24; ++j) {
            spawnEnemy(11550 + 5 * j, 53, 0, 74 + 42 * i, 0, 5000, (runData.ship + i) % 2 == 1 ? 9 : 8, 0);
            spawnEnemy(11550 + 5 * j, 53, 0, 374 - 42 * i, 0, 5000, (runData.ship + i) % 2 == 1 ? 9 : 8, 0);
        }
        for (j = 0; j < 8; ++j) {
            spawnEnemy(11670 + 5 * j, 53, 0, 74 + 42 * i, 0, 5000, 8 + (runData.ship == 1), 0);
            spawnEnemy(11670 + 5 * j, 53, 0, 374 - 42 * i, 0, 5000, 8 + (runData.ship == 1), 0);
        }
        for (j = 0; j < 16; ++j) {
            spawnEnemy(11710 + 5 * j, 53, 0, 74 + 42 * i, 0, 5000, (runData.ship + i) % 2 == 1 ? 9 : 8, 0);
            spawnEnemy(11710 + 5 * j, 53, 0, 374 - 42 * i, 0, 5000, (runData.ship + i) % 2 == 1 ? 9 : 8, 0);
        }
        for (j = 0; j < 6; ++j) {
            spawnEnemy(11790 + 5 * j, 53, 0, 74 + 42 * i, 0, 5000, 8 + (runData.ship == 1), 0);
            spawnEnemy(11790 + 5 * j, 53, 0, 374 - 42 * i, 0, 5000, 8 + (runData.ship == 1), 0);
        }
        for (j = 0; j < 16; ++j) {
            spawnEnemy(11820 + 5 * j, 53, 0, 74 + 42 * i, 0, 5000, 8 + (runData.ship == 0), 0);
            spawnEnemy(11820 + 5 * j, 53, 0, 374 - 42 * i, 0, 5000, 8 + (runData.ship == 0), 0);
        }
    }
    for (i = 0; i < 8; ++i)
        for (j = 0; j < 4; ++j) {
            for (k = 0; k < 2; ++k)
                spawnEnemy(11590 + i * 5 + 160 * k, 53, 0, 158 + j * 42, 0, 5000, 8 + (runData.ship == 0), 0);
            spawnEnemy(11860 + i * 5, 53, 0, 158 + j * 42, 0, 5000, 8 + (runData.ship == 0), 0);
        }
    spawnEnemy(11710, 69, 52, 224, 0, 200, 6, 65);
    for (i = 0; i < 3; ++i) {
        spawnEnemy(11900 + i * 5, 53, 0, 68, 0, 5000, 8 + (runData.ship == 1), 0);
        spawnEnemy(11900 + i * 5, 53, 0, 380, 0, 5000, 8 + (runData.ship == 1), 0);
    }
    for (i = 0; i < 7; ++i)
        for (j = 0; j < 8; ++j)
            spawnEnemy(13995 + i * 5, 53, 0, 74 + j * 42, 0, 5000,
                       (runData.ship + (j == 2 || j == 5)) % 2 == 0 ? 9 : 8, 0);
    for (i = 0; i < 2; ++i)
        for (j = 0; j < 2; ++j) {
            spawnEnemy(14030 + 5 * i, 53, 0, 68 + j * 42, 0, 5000, 8 + (runData.ship == 0), 0);
            spawnEnemy(14030 + 5 * i, 53, 0, 380 - j * 42, 0, 5000, 8 + (runData.ship == 0), 0);
        }
    for (i = 0; i < 4; ++i) {
        spawnEnemy(14040 + 5 * i, 53, 0, 92, 0, 5000, 8 + (runData.ship == 0), 0);
        spawnEnemy(14040 + 5 * i, 53, 0, 356, 0, 5000, 8 + (runData.ship == 0), 0);
    }
    spawnEnemy(14060, 69, 52, 224, 0, 1600, 6, 68);
    spawnEnemy(14461, 0, 92, 224, 160, 15000, 8 + (runData.ship == 0), 69);
    if (stageFrame == 15200)
        startBoss(16);
    if (stageFrame == 3040 || stageFrame == 7935)
        eraseBullets[0] = 1;
    if (stageFrame == 14391) {
        for (i = 0; i < 11; ++i)
            if (CheckSoundMem(musicBank[i]) == 1)
                StopSoundMem(musicBank[i]);
    }
    if (stageFrame >= 15210 && stageFrame <= 15580 && stageFrame % 7 == 0) {
        PlaySoundMem(sounds[1], DX_PLAYTYPE_BACK);
        spawnEffect(1, 4, boss.x - 128. + randomFloat(256.), boss.y - 108. + randomFloat(216.));
    }
    if (stageFrame >= 15590 && stageFrame <= 15590 + 20 && stageFrame % 10 == 0) {
        PlaySoundMem(sounds[7], DX_PLAYTYPE_BACK);
        spawnEffect(11, 4, boss.x, boss.y);
    }
    endWave(15500);
}

void practiceBoss() {
    if (stageFrame < 80)
        stageFrame = 80;
    if (stageFrame == 80)
        startBoss(practiceId);
    if (stageFrame == 90)
        endPractice = 1;
    endWave(90);

    if (keyEdge[32] == 1 && boss.active) {
        boss.hp = -1;
        if (boss.spell > 0 && boss.capture) {
            --boards[runData.ship + runData.difficulty * 2].spell[boss.spell].attempts;
            boss.capture = 0;
        }
        if (runData.continues < 9)
            ++runData.continues;
    }
    if (keyEdge[46] == 1 && boss.active) {
        ++boss.phase;
        boss.time = -1;
        boss.capture = 0;
        runData.lives = 2;
        runData.bombs = 3;
        runData.power = 512;
        runData.graze /= 10;
        runData.bonus /= 10;
        centerPlayer(runData);
        bombTimer = 0;
        immunity = -8;
        hitPending = 0;
        hitAge = 0;
        if (runData.continues < 9)
            ++runData.continues;
    }
}

void credits() {
    int i, j;
    if (stageFrame == 30) {
        endPractice = 1;
        result.active = 1;
        if (runData.continues > 0)
            result.rank = 0;
        else {
            int points = runData.lives;
            if (runData.misses == 0)
                points += 5;
            if (runData.used == 0)
                points += 5;
            if (runData.breaks == 0)
                points += 5;
            if (runData.captures >= 1) {
                if (runData.difficulty == 3)
                    points += runData.captures * 2;
                else
                    points += runData.captures / 3;
            }
            if (runData.graze >= 50000)
                ++points;
            if (runData.graze >= 100000)
                ++points;
            if (runData.graze >= 200000)
                ++points;
            if (runData.graze >= 300000)
                ++points;
            for (i = 0; i < 5; ++i)
                if (extends[i])
                    ++points;
            if (points >= 30)
                result.rank = 4;
            else if (points >= 18)
                result.rank = 3;
            else if (points >= 10)
                result.rank = 2;
            else
                result.rank = 1;
        }

        Points factor = Points(runData.captures + 1) * (result.rank + 1) * (runData.difficulty + 1);
        result.subtotal[0] = runData.lives * factor * 2500000000000000ui64;
        result.subtotal[1] = runData.bombs * factor * 625000000000000ui64;
        result.subtotal[2] =
            (runData.bonus + 100000000000000ui64) * (result.rank + 1) * (runData.difficulty + 1) * 512;
        for (i = 0; i < 3; ++i) {
            result.subtotal[i] /= 100;
            result.score[i] = Points(runData.difficulty + 1) * (runData.difficulty + 1) * result.subtotal[i];
        }
    } else if (result.active && stageFrame >= 50 && stageFrame < 150) {
        for (i = 0; i < 3; i++)
            for (j = 0; j < 10; j++)
                addScore(result.score[i]);
        if (runData.difficulty == 3)
            runData.high += runData.high / 100;
    }

    if (!playbackState.watching) {
        if (stageFrame >= 888 && stageFrame <= 2694) {
            if (CheckHitKey(KEY_INPUT_LCONTROL) || CheckHitKey(KEY_INPUT_RCONTROL))
                stepsPerFrame = 4;
            else if (stepsPerFrame != 1)
                stepsPerFrame = 1;
        }
        if (stageFrame >= 2700) {
            saveRecord();
            if (!runData.continues) {
                ++boards[runData.ship + 2 * runData.difficulty].clears;
                captureStage();
                saveReplay();
                char level = char((runData.difficulty + 1) * 10);
                unsigned char row = runData.difficulty == 3;
                for (i = 0; i < 10; i++) {
                    bool ok = false;
                    switch (i) {
                        case 0:
                            ok = true;
                            break;
                        case 1:
                            if (!(runData.stats.misses))
                                ok = true;
                            break;
                        case 2:
                            if (!(runData.flag))
                                ok = true;
                            break;
                        case 3:
                            if (!(runData.stats.breaks))
                                ok = true;
                            break;
                        case 4:
                            if (!(runData.stats.misses || runData.stats.used))
                                ok = true;
                            break;
                        case 5:
                            if (runData.stats.captures > 0 && runData.stats.captures == runData.stats.total)
                                ok = true;
                            break;
                        case 6:
                            if (!(result.rank < 2))
                                ok = true;
                            break;
                        case 7:
                            if (!(result.rank < 3))
                                ok = true;
                            break;
                        case 8:
                            if (!(result.rank < 4))
                                ok = true;
                            break;
                        case 9:
                            if (!(!denseMode))
                                ok = true;
                            break;
                        default:
                            break;
                    }
                    if (!ok)
                        continue;
                    char& mark = history.flags[row * 10 + i];
                    int ships = mark % 10;
                    if (mark - ships > level)
                        continue;
                    if (!ships || mark < level)
                        mark = level + runData.ship + 1;
                    else if (ships - 1 == 0 && runData.ship == 1)
                        mark = level + 3;
                    else if (ships - 1 == 1 && runData.ship == 0)
                        mark = level + 3;
                }
            }
            onTitle = 1;
            for (i = 0; i < 11; i++)
                if (CheckSoundMem(musicBank[i]) == 1)
                    StopSoundMem(musicBank[i]);
            for (i = 0; i < 19; i++)
                if (CheckSoundMem(sounds[i]) == 1)
                    StopSoundMem(sounds[i]);
            PlaySoundMem(musicBank[0], DX_PLAYTYPE_LOOP);
        }
    } else if (stageFrame >= 888)
        ended = 1;
}

void StageEvents() {
    if (stageFrame == 0)
        StageStart();
    switch (runData.stage) {
        case 1:
            stageOne();
            break;
        case 2:
            stageTwo();
            break;
        case 3:
            stageThree();
            break;
        case 4:
            stageFour();
            break;
        case 5:
            stageFive();
            break;
        case 7:
            stageExtra();
            break;
        case 9:
            practiceBoss();
            break;
        case 10:
            credits();
            break;
    }
}
