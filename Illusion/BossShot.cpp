#include "GV.h"



void bossVolley() {
    int i, j, k, m;
    if (!boss.active)
        return;
    moveBossTo(0, 30, 224., 112.);
    switch (boss.id) {
        case 1:
            switch (boss.phase) {
                case 2:
                    bossRoam(120);
                    if (runData.difficulty == 0) {
                        for (int i = 0; i < 3; ++i) {
                            for (j = 0; 2 > j; ++j) {
                                shootFan(boss.frame, 100 + i * 10, 40, 1, 3 - i, 1, 1, frameCounter % 7,
                                         boss.x, boss.y,
                                         atan2(runData.y - boss.y, runData.x - boss.x) + j * PI,
                                         (3 - i - 1) * (.12 * PI), 4.4, 0.);
                            }
                        }
                    } else if (runData.difficulty == 1) {
                        for (int i = 0; i < 4; ++i) {
                            for (j = 0; 2 > j; ++j) {
                                shootFan(boss.frame, 100 + i * 8, 40, 1, 4 - i, 1, 1, frameCounter % 7,
                                         boss.x, boss.y,
                                         atan2(runData.y - boss.y, runData.x - boss.x) + j * PI,
                                         (4 - i - 1) * (.12 * PI), 4.8, 0.);
                            }
                        }
                    } else {
                        for (int i = 0; i < 6; ++i) {
                            for (j = 0; 2 > j; ++j) {
                                shootFan(boss.frame, 100 + i * 6, 42, 1, 6 - i, 1, 1, frameCounter % 7,
                                         boss.x, boss.y,
                                         atan2(runData.y - boss.y, runData.x - boss.x) + j * PI,
                                         (6 - i - 1) * (.12 * PI), 5.2, 0.);
                            }
                        }
                    }
                    break;
                case 1:
                    if (boss.frame == 0) {
                        boss.satellite[1] = 1;
                        boss.satellite[2] = 1;
                        boss.angle = 0.;
                    }
                    boss.angle += 2. * PI / 75.;
                    boss.satelliteX[0] = sin(boss.frame * PI / 40.) * 18.;
                    boss.satelliteY[0] = cos(boss.frame * PI / 40.) * 18.;
                    boss.satelliteX[1] = boss.x + boss.satelliteX[0];
                    boss.satelliteY[1] = boss.y + boss.satelliteY[0];
                    boss.satelliteX[2] = boss.x - boss.satelliteX[0];
                    boss.satelliteY[2] = boss.y - boss.satelliteY[0];
                    for (i = 0; 2 > i; ++i) {
                        if (runData.difficulty == 0) {
                            shootFan(boss.frame, 120, 4 + i, 1, 3, 1, 0, frameCounter % 7, boss.satelliteX[1],
                                     boss.satelliteY[1], boss.angle, 2 * PI, 2.4, 0.0);
                            shootFan(boss.frame, 120, 4 + i, 1, 2, 1, 0, frameCounter % 7, boss.satelliteX[2],
                                     boss.satelliteY[2], -boss.angle, 2 * PI, 1.6, 0.0);
                        } else if (runData.difficulty == 1) {
                            shootFan(boss.frame, 120, 3 + i, 1, 4, 1, 0, frameCounter % 7, boss.satelliteX[1],
                                     boss.satelliteY[1], boss.angle, 2 * PI, 2.4, 0.0);
                            shootFan(boss.frame, 120, 3 + i, 1, 3, 1, 0, frameCounter % 7, boss.satelliteX[2],
                                     boss.satelliteY[2], -boss.angle, 2 * PI, 1.6, 0.0);
                        } else {
                            shootFan(boss.frame, 120, 2 + i, 1, 6, 1, 0, frameCounter % 7, boss.satelliteX[1],
                                     boss.satelliteY[1], boss.angle, 2 * PI, 3.2, 0.0);
                            shootFan(boss.frame, 120, 2 + i, 1, 5, 1, 0, frameCounter % 7, boss.satelliteX[2],
                                     boss.satelliteY[2], -boss.angle, 2 * PI, 2.4, 0.0);
                        }
                    }
                    break;
            }
            break;
        case 2:
            switch (boss.phase) {
                case 4:
                    bossRoam(120);
                    if (boss.frame == 0)
                        boss.angle = randomFloat(2.) * PI;
                    if (runData.difficulty == 0) {
                        boss.angle += 2. * PI / 90.;
                        for (i = 0; 2 > i; ++i) {
                            shootFan(boss.frame, 100, 12, 1, 4, 2, 0, frameCounter % 7, boss.x, boss.y,
                                     i == 0 ? boss.angle : -boss.angle, .35 * PI, 1.8, 2.4);
                        }
                        shootFan(boss.frame, 130, 70, 1, 3, 2, 1, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 1.8, 2.7);
                    } else if (runData.difficulty == 1) {
                        boss.angle += 2. * PI / 75.;
                        for (i = 0; 2 > i; ++i) {
                            shootFan(boss.frame, 100, 8, 1, 4, 2, 0, frameCounter % 7, boss.x, boss.y,
                                     i == 0 ? boss.angle : -boss.angle, PI / 4, 2.2, 2.7);
                        }
                        shootFan(boss.frame, 130, 60, 1, 5, 3, 1, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 2.4, 3.6);
                    } else {
                        boss.angle += 2. * PI / 90.;
                        for (i = 0; 2 > i; ++i) {
                            shootFan(boss.frame, 100, 6, 1, 4, 2, 0, frameCounter % 7, boss.x, boss.y,
                                     i == 0 ? boss.angle : -boss.angle, PI / 4, 3.4, 4.2);
                        }
                        shootFan(boss.frame, 130, 50, 1, 7, 3, 1, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 3.2, 4.8);
                    }
                    break;
                case 3:
                    bossRoam(110);
                    if (boss.frame == 0)
                        boss.angle = randomFloat(2.) * PI;
                    if (runData.difficulty == 0) {
                        boss.angle -= 2. * PI / 75.;
                        shootFan(boss.frame, 100, 53, 1, 9, 2, 1, frameCounter % 7, boss.x, boss.y,
                                 boss.angle, 2 * PI, 2.0, 2.5);
                        for (i = 0; 3 > i; ++i) {
                            shootFan(boss.frame, 120 + i * 15, 64, 1, i + 38, 1, 0, frameCounter % 7, boss.x,
                                     boss.y, atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI,
                                     i * .3 + 1.6, 0.);
                        }
                    } else if (runData.difficulty == 1) {
                        boss.angle -= 2. * PI / 90.;
                        shootFan(boss.frame, 100, 39, 1, 10, 3, 1, frameCounter % 7, boss.x, boss.y,
                                 boss.angle, 2 * PI, 2.0, 3.1);
                        for (i = 0; 3 > i; ++i) {
                            shootFan(boss.frame, 120 + i * 10, 48, 1, i + 44, 1, 0, frameCounter % 7, boss.x,
                                     boss.y, atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI,
                                     i * .3 + 2.1, 0.);
                        }
                    } else {
                        boss.angle -= 2. * PI / 75.;
                        shootFan(boss.frame, 100, 25, 1, 11, 4, 1, frameCounter % 7, boss.x, boss.y,
                                 boss.angle, 2 * PI, 2.5, 3.7);
                        for (i = 0; 3 > i; ++i) {
                            shootFan(boss.frame, 120 + i * 5, 32, 1, i + 47, 1, 0, frameCounter % 7, boss.x,
                                     boss.y, atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI,
                                     i * .3 + 3.1, 0.);
                        }
                    }
                    break;
                case 2:
                    if ((boss.frame - 150) % 120 == 0)
                        boss.angle = atan2(runData.y - boss.y, runData.x - boss.x) + PI;
                    if (runData.difficulty == 0) {
                        for (i = 0; 64 > i; ++i) {
                            shootFan(boss.frame, 150 + i * 2, 120, 1, 9, 1, 0, frameCounter % 7, boss.x,
                                     boss.y, boss.angle, .05 * PI - i * .175 * PI, 2.4, 0.);
                        }
                    } else if (runData.difficulty == 1) {
                        for (i = 0; 64 > i; ++i) {
                            shootFan(boss.frame, 150 + i * 2, 120, 1, 25, 1, 0, frameCounter % 7, boss.x,
                                     boss.y, boss.angle, .05 * PI - i * .175 * PI, 3.1, 0.);
                        }
                    } else {
                        for (i = 0; 64 > i; ++i) {
                            shootFan(boss.frame, 150 + i * 2, 120, 1, 21, 1, 0, frameCounter % 7, boss.x,
                                     boss.y, boss.angle, .05 * PI - i * .175 * PI, 3.8, 0.);
                        }
                    }
                    break;
                case 1:
                    bossRoam(100);
                    if (boss.frame == 0)
                        boss.angle = randomFloat(2.) * PI;
                    if (runData.difficulty == 0) {
                        boss.angle += 2. * PI / 75.;
                        shootFan(boss.frame, 125, 10, 1, 1, 1, 1, frameCounter % 7, 32 + GetRand(384), 16.0,
                                 PI / 2, 0.0, 1.0 + randomFloat(1.8), 0.0);
                        shootFan(boss.frame, 130, 6, 3, 1, 1, 0, frameCounter % 7, boss.x, boss.y, boss.angle,
                                 2 * PI, 1.9, 0.);
                    } else if (runData.difficulty == 1) {
                        boss.angle += 2. * PI / 90.;
                        shootFan(boss.frame, 125, 8, 1, 1, 1, 1, frameCounter % 7, 32 + GetRand(384), 16.0,
                                 PI / 2, 0.0, 1.3 + randomFloat(2.1), 0.0);
                        shootFan(boss.frame, 130, 4, 3, 1, 1, 0, frameCounter % 7, boss.x, boss.y, boss.angle,
                                 2 * PI, 2.3, 0.);
                    } else {
                        boss.angle += 2. * PI / 75.;
                        shootFan(boss.frame, 125, 6, 1, 1, 1, 1, frameCounter % 7, 32 + GetRand(384), 16.0,
                                 PI / 2, 0.0, 1.6 + randomFloat(2.4), 0.0);
                        shootFan(boss.frame, 130, 2, 3, 1, 1, 0, frameCounter % 7, boss.x, boss.y, boss.angle,
                                 2 * PI, 2.8, 0.);
                    }
                    break;
            }
            break;
        case 3:
            switch (boss.phase) {
                case 2:
                    bossRoam(120);
                    if (boss.frame == 0) {
                        boss.satelliteX[0] = 0.26 * PI;
                        boss.satelliteY[0] = 0.74 * PI;
                    }
                    if (boss.frame >= 130) {
                        boss.satelliteX[0] += PI / 180.;
                        boss.satelliteY[0] -= PI / 180.;
                    }
                    if (runData.difficulty == 0) {
                        if ((boss.frame - 130) % 18 < 11 && (boss.frame - 130) % 18 >= 2) {
                            shootFan(boss.frame, 130, 1, 1, 10, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     boss.satelliteX[0], 2 * PI, 2.85, 0.);
                            shootFan(boss.frame, 130, 1, 1, 10, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     boss.satelliteY[0], 2 * PI, 2.85, 0.);
                        }
                        shootFan(boss.frame, 130, 24, 1, 9, 1, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 1.85, 0.);
                    } else if (runData.difficulty == 1) {
                        if ((boss.frame - 130) % 18 < 12) {
                            shootFan(boss.frame, 130, 1, 1, 10, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     boss.satelliteX[0], 2 * PI, 3.15, 0.);
                            shootFan(boss.frame, 130, 1, 1, 10, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     boss.satelliteY[0], 2 * PI, 3.15, 0.);
                        }
                        shootFan(boss.frame, 130, 16, 1, 11, 1, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 2.25, 0.);
                    } else {
                        if ((boss.frame - 130) % 18 < 12) {
                            shootFan(boss.frame, 130, 1, 1, 10, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     boss.satelliteX[0], 2 * PI, 4.65, 0.);
                            shootFan(boss.frame, 130, 1, 1, 10, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     boss.satelliteY[0], 2 * PI, 4.65, 0.);
                        }
                        for (i = 0; 3 > i; ++i) {
                            shootFan(boss.frame, 130, 8, 1, 11, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     atan2(runData.y - boss.y, runData.x - boss.x) - .006 * PI +
                                         i * (.006 * PI),
                                     2 * PI, 3.55, 0.);
                        }
                    }
                    break;
                case 1:
                    bossRoam(120);
                    if (boss.frame == 0) {
                        boss.satelliteX[0] = 0.12 * PI;
                        boss.satelliteY[0] = 0.88 * PI;
                    }
                    if (boss.frame >= 120) {
                        boss.satelliteX[0] += PI / 180.;
                        boss.satelliteY[0] -= PI / 180.;
                    }
                    if (runData.difficulty == 0) {
                        if (boss.frame % 48 < 12) {
                            shootFan(boss.frame, 120, 1, 2, 4, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     -boss.satelliteX[0], PI, 1.75, 0.);
                            shootFan(boss.frame, 120, 1, 2, 4, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     -boss.satelliteY[0], PI, 1.75, 0.);
                        }
                    } else if (runData.difficulty == 1) {
                        if (boss.frame % 48 < 12) {
                            shootFan(boss.frame, 120, 1, 2, 5, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     boss.satelliteX[0], 2 * PI, 2.15, 0.);
                            shootFan(boss.frame, 120, 1, 2, 5, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     boss.satelliteY[0], 2 * PI, 2.15, 0.);
                        }
                    } else {
                        if (boss.frame % 48 < 12) {
                            shootFan(boss.frame, 120, 1, 2, 7, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     -boss.satelliteX[0], 2 * PI, 2.85, 0.);
                            shootFan(boss.frame, 120, 1, 2, 7, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     -boss.satelliteY[0], 2 * PI, 2.85, 0.);
                        }
                    }
                    break;
            }
            break;
        case 4:
            switch (boss.phase) {
                case 5:
                    if (runData.difficulty == 0) {
                        if ((boss.frame - 120) % 120 == 0)
                            boss.angle = atan2(runData.y - boss.y, runData.x - boss.x);
                        for (i = 0; 16 > i; ++i) {
                            shootFan(boss.frame, 120 + i * 4, 120, 1, i + 1, 1, 0, frameCounter % 7, boss.x,
                                     boss.y, boss.angle, i * (0.06 * PI), 4.4, 0.);
                        }
                        shootFan(boss.frame, 176, 120, 1, 5, 1, 1, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), .75 * PI, 3.8, 0.0);
                    } else if (runData.difficulty == 1) {
                        if ((boss.frame - 120) % 108 == 0)
                            boss.angle = atan2(runData.y - boss.y, runData.x - boss.x);
                        for (i = 0; 24 > i; ++i) {
                            shootFan(boss.frame, 120 + i * 3, 108, 1, i + 1, 1, 0, frameCounter % 7, boss.x,
                                     boss.y, boss.angle, i * (0.05 * PI), 5.1, 0.);
                        }
                        shootFan(boss.frame, 184, 108, 1, 7, 2, 1, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), .75 * PI, 2.2, 4.4);
                    } else {
                        if ((boss.frame - 120) % 96 == 0)
                            boss.angle = atan2(runData.y - boss.y, runData.x - boss.x);
                        for (i = 0; 32 > i; ++i) {
                            shootFan(boss.frame, 120 + i * 2, 96, 1, i + 1, 1, 0, frameCounter % 7, boss.x,
                                     boss.y, boss.angle, i * (0.05 * PI), 6.5, 0.);
                        }
                        shootFan(boss.frame, 182, 96, 1, 13, 3, 1, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), .75 * PI, 1.5, 5.8);
                    }
                    break;
                case 4:
                    if (boss.frame % 1200 == 0) {
                        if (boss.frame == 0)
                            boss.angle = PI / 2;
                        else
                            boss.angle = atan2(runData.y - boss.y, runData.x - boss.x);
                    }
                    if (runData.difficulty == 0) {
                        for (i = 0; 9 > i; ++i) {
                            for (j = 0; 2 > j; ++j) {
                                shootFan(boss.frame, 120 + i * 4 + j * 40, 80, 1, 15, 1, 0, frameCounter % 7,
                                         boss.x, boss.y, boss.angle + i * 0.016 * (j == 0 ? PI : -PI),
                                         1.5 * PI, 2.5, 0.);
                            }
                        }
                        shootFan(boss.frame, 240, 40, 1, 3, 1, 1, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 2.5, 0.);
                    } else if (runData.difficulty == 1) {
                        for (i = 0; 12 > i; ++i) {
                            for (j = 0; 2 > j; ++j) {
                                shootFan(boss.frame, 120 + i * 3 + j * 40, 80, 1, 21, 1, 0, frameCounter % 7,
                                         boss.x, boss.y, boss.angle + i * 0.012 * (j == 0 ? PI : -PI),
                                         1.5 * PI, 3.0, 0.);
                            }
                        }
                        shootFan(boss.frame, 220, 40, 1, 5, 1, 1, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 2.5, 0.);
                    } else {
                        for (i = 0; 18 > i; ++i) {
                            for (j = 0; 2 > j; ++j) {
                                shootFan(boss.frame, 120 + i * 2 + j * 40, 80, 1, 27, 1, 0, frameCounter % 7,
                                         boss.x, boss.y, boss.angle + i * 0.008 * (j == 0 ? PI : -PI),
                                         1.5 * PI, 4.0, 0.);
                            }
                        }
                        shootFan(boss.frame, 140, 40, 1, 7, 1, 1, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 2.5, 0.);
                    }
                    break;
                case 3:
                    bossRoam(80);
                    if (boss.frame == 0)
                        boss.angle = PI / 2;
                    boss.angle += .05 * PI;
                    if (runData.difficulty == 0) {
                        for (int i = 0; i < 2; ++i) {
                            if ((i == 0 && boss.frame % 120 < 36) || (i == 1 && boss.frame % 120 >= 88))
                                shootFan(boss.frame, 120 + i * 80, 2, 11 + i, 3, 1, 1, frameCounter % 7,
                                         boss.x, boss.y, i == 0 ? boss.angle : -boss.angle, 2 * PI, 3.5, 0.);
                        }
                    } else if (runData.difficulty == 1) {
                        for (int i = 0; i < 2; ++i) {
                            if ((i == 0 && boss.frame % 120 < 42) || (i == 1 && boss.frame % 120 >= 82))
                                shootFan(boss.frame, 120 + i * 80, 1, 11 + i, 3, 1, 1, frameCounter % 7,
                                         boss.x, boss.y, i == 0 ? boss.angle : -boss.angle, 2 * PI, 4.3, 0.);
                        }
                    } else {
                        for (int i = 0; i < 2; ++i) {
                            if ((i == 0 && boss.frame % 120 < 54) || (i == 1 && boss.frame % 120 >= 70))
                                shootFan(boss.frame, 120 + i * 80, 1, 11 + i, 3, 1, 1, frameCounter % 7,
                                         boss.x, boss.y, i == 0 ? boss.angle : -boss.angle, 2 * PI, 5.1, 0.);
                        }
                    }
                    break;
                case 2:
                    moveBossTo(100, 20, 224., 240.);
                    if (boss.frame % 680 == 0 || boss.frame % 680 == 340)
                        boss.angle = 1.5 * PI;
                    if (runData.difficulty == 0) {
                        if (boss.frame % 680 >= 0 && boss.frame % 680 < 280) {
                            boss.angle -= PI / 90.;
                            shootFan(boss.frame, 180, 1, 1, 1, 7, 1, frameCounter % 7, boss.x, boss.y,
                                     boss.angle, 2 * PI, 1.2, 12.8);
                        }
                        if (boss.frame % 680 >= 340 && boss.frame % 680 < 620) {
                            boss.angle += PI / 90.;
                            shootFan(boss.frame, 180, 1, 1, 1, 7, 1, frameCounter % 7, boss.x, boss.y,
                                     boss.angle, 2 * PI, 1.2, 12.8);
                        }
                        shootFan(boss.frame, 300, 60, 1, 5, 1, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 0.7, 0.);
                    } else if (runData.difficulty == 1) {
                        if (boss.frame % 680 >= 0 && boss.frame % 680 < 280) {
                            boss.angle -= PI / 90.;
                            shootFan(boss.frame, 180, 1, 1, 1, 12, 1, frameCounter % 7, boss.x, boss.y,
                                     boss.angle, 2 * PI, 1.0, 12.8);
                        }
                        if (boss.frame % 680 >= 340 && boss.frame % 680 < 620) {
                            boss.angle += PI / 90.;
                            shootFan(boss.frame, 180, 1, 1, 1, 12, 1, frameCounter % 7, boss.x, boss.y,
                                     boss.angle, 2 * PI, 1.0, 12.8);
                        }
                        shootFan(boss.frame, 300, 45, 1, 7, 1, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 0.9, 0.);
                    } else {
                        if (boss.frame % 680 >= 0 && boss.frame % 680 < 280) {
                            boss.angle += PI / 90.;
                            shootFan(boss.frame, 180, 1, 1, 1, 25, 1, frameCounter % 7, boss.x, boss.y,
                                     boss.angle, 2 * PI, 0.8, 12.8);
                        }
                        if (boss.frame % 680 >= 340 && boss.frame % 680 < 620) {
                            boss.angle -= PI / 90.;
                            shootFan(boss.frame, 180, 1, 1, 1, 25, 1, frameCounter % 7, boss.x, boss.y,
                                     boss.angle, 2 * PI, 0.8, 12.8);
                        }
                        shootFan(boss.frame, 300, 30, 1, 9, 1, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 1.1, 0.);
                    }
                    break;
                case 1:
                    bossRoam(100);
                    if (boss.frame == 0)
                        boss.angle = PI / 2;
                    if (runData.difficulty == 0) {
                        boss.angle += sin(boss.frame * PI / 45.);
                        shootFan(boss.frame, 120, 1, 1, 13, 1, 0, frameCounter % 7, boss.x, boss.y,
                                 boss.angle, 2 * PI, 1.5, 0.);
                    } else if (runData.difficulty == 1) {
                        boss.angle += sin(boss.frame * PI / 90.);
                        shootFan(boss.frame, 120, 1, 1, 13, 1, 0, frameCounter % 7, boss.x, boss.y,
                                 boss.angle, 2 * PI, 1.9, 0.);
                    } else {
                        boss.angle += cos(boss.frame * PI / 180.);
                        shootFan(boss.frame, 120, 1, 1, 13, 1, 0, frameCounter % 7, boss.x, boss.y,
                                 boss.angle, 2 * PI, 2.7, 0.);
                    }
                    break;
            }
            break;
        case 5:
            switch (boss.phase) {
                case 3:
                    bossRoam(80);
                    if (boss.frame == 0)
                        boss.angle = 1.7225 * PI;
                    if (boss.frame % 80 < 40)
                        boss.angle -= PI / 90.;
                    else
                        boss.angle += PI / 90.;
                    if (runData.difficulty == 0) {
                        shootFan(boss.frame, 130, 1, 1, 33, 1, 1, frameCounter % 7, boss.x, boss.y,
                                 boss.angle, 1.5 * PI, 7.0, 0.0);
                        shootFan(boss.frame, 130, 10, 1, 7, 1, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 2.4, 0.);
                    } else if (runData.difficulty == 1) {
                        shootFan(boss.frame, 130, 1, 1, 66, 1, 1, frameCounter % 7, boss.x, boss.y,
                                 boss.angle, 1.5 * PI, 9.0, 0.0);
                        shootFan(boss.frame, 130, 8, 1, 9, 1, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 2.7, 0.);
                    } else {
                        shootFan(boss.frame, 130, 1, 1, 99, 2, 1, frameCounter % 7, boss.x, boss.y,
                                 boss.angle, 1.5 * PI, 8.0, 12.0);
                        shootFan(boss.frame, 130, 4, 1, 11, 1, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 3.0, 0.);
                    }
                    break;
                case 2:
                    bossRoam(60);
                    if (boss.frame == 0) {
                        boss.angle = -PI / 4;
                        boss.satelliteX[0] = 0.;
                    }
                    if (boss.satelliteX[0] == 0.)
                        boss.angle += randomFloat(.025) * PI;
                    else
                        boss.angle -= randomFloat(.025) * PI;
                    if (boss.angle > PI / 4)
                        boss.satelliteX[0] = 1.;
                    if (boss.angle < -PI / 4)
                        boss.satelliteX[0] = 0.;
                    if (runData.difficulty == 0) {
                        shootFan(boss.frame, 120, 30, 5, 1, 1, 1, frameCounter % 7, boss.x, boss.y,
                                 randomFloat(2.) * PI, 0.0, 4.0, 0.);
                        shootFan(boss.frame, 120, 20, 1, 2, 3, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x) + boss.angle, .3 * PI, 1.7,
                                 4.2);
                    } else if (runData.difficulty == 1) {
                        shootFan(boss.frame, 120, 27, 5, 1, 1, 1, frameCounter % 7, boss.x, boss.y,
                                 randomFloat(2.) * PI, 0.0, 4.0, 0.);
                        shootFan(boss.frame, 120, 20, 1, 3, 3, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x) + boss.angle, .45 * PI, 2.4,
                                 4.9);
                    } else {
                        shootFan(boss.frame, 120, 24, 5, 1, 1, 1, frameCounter % 7, boss.x, boss.y,
                                 randomFloat(2.) * PI, 0.0, 4.0, 0.);
                        shootFan(boss.frame, 120, 20, 1, 5, 3, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x) + boss.angle, .6 * PI, 3.1,
                                 5.6);
                    }
                    break;
                case 1:
                    bossRoam(70);
                    if (runData.difficulty == 0) {
                        for (i = 0; 2 > i; ++i) {
                            shootFan(boss.frame, 110 + i * 60, 120, 8 + i, 2, 1, 1, frameCounter % 7, boss.x,
                                     boss.y, i == 0 ? .7 * PI : .3 * PI, PI, 6.4, 0.);
                            if (runData.y < boss.y + 16.)
                                shootFan(boss.frame, 200, 60, 8 + i, 3, 1, 1, frameCounter % 7, boss.x,
                                         boss.y, atan2(runData.y - boss.y, runData.x - boss.x), PI, 6.4, 0.);
                        }
                    } else if (runData.difficulty == 1) {
                        for (i = 0; 2 > i; ++i) {
                            shootFan(boss.frame, 110 + i * 54, 108, 8 + i, 2, 1, 1, frameCounter % 7, boss.x,
                                     boss.y, i == 0 ? .7 * PI : .3 * PI, PI, 4.8, 0.);
                            if (runData.y < boss.y + 16.)
                                shootFan(boss.frame, 191, 54, 8 + i, 3, 1, 1, frameCounter % 7, boss.x,
                                         boss.y, atan2(runData.y - boss.y, runData.x - boss.x), PI, 4.8, 0.);
                        }
                    } else {
                        for (i = 0; 2 > i; ++i) {
                            shootFan(boss.frame, 110 + i * 48, 96, 8 + i, 2, 1, 1, frameCounter % 7, boss.x,
                                     boss.y, i == 0 ? .7 * PI : .3 * PI, PI, 4.0, 0.);
                            if (runData.y < boss.y + 16.)
                                shootFan(boss.frame, 182, 48, 8 + i, 3, 1, 1, frameCounter % 7, boss.x,
                                         boss.y, atan2(runData.y - boss.y, runData.x - boss.x), PI, 4.0, 0.);
                        }
                    }
                    break;
            }
            break;
        case 6:
            switch (boss.phase) {
                case 7:
                    bossRoam(120);
                    if (runData.difficulty == 0) {
                        if ((boss.frame - 120) % 180 < 120)
                            for (i = 0; 3 > i; ++i) {
                                shootFan(boss.frame, 120, 30, 1, 5, 11, 0, frameCounter % 7, boss.x, boss.y,
                                         atan2(runData.y - boss.y, runData.x - boss.x) + i * (2. * PI / 3.),
                                         .05 * PI, 2.1, 5.1);
                            }
                    } else if (runData.difficulty == 1) {
                        if ((boss.frame - 120) % 180 < 150)
                            for (i = 0; 3 > i; ++i) {
                                shootFan(boss.frame, 120, 30, 1, 5, 13, 0, frameCounter % 7, boss.x, boss.y,
                                         atan2(runData.y - boss.y, runData.x - boss.x) + i * (2. * PI / 3.),
                                         .055 * PI, 1.8, 5.4);
                            }
                    } else {
                        if ((boss.frame - 120) % 180 < 150)
                            for (i = 0; 5 > i; ++i) {
                                shootFan(boss.frame, 120, 30, 1, 7, 19, 0, frameCounter % 7, boss.x, boss.y,
                                         atan2(runData.y - boss.y, runData.x - boss.x) + i * (2. * PI / 5.),
                                         .075 * PI, 2.4, 7.2);
                            }
                    }
                    shootFan(boss.frame, 210, 180, 6, 1, 1, 1, frameCounter % 7, boss.x, boss.y,
                             atan2(runData.y - boss.y, runData.x - boss.x), 0.0, 4.8, 0.);
                    break;
                case 6:
                    if (runData.difficulty == 0) {
                        if (boss.frame == 0) {
                            boss.satelliteX[0] = 1.5 * PI;
                            boss.satelliteY[0] = 1.5 * PI;
                        }
                        if ((boss.frame + 110) % 32 == 0) {
                            boss.satelliteX[0] += 0.02 * PI;
                            boss.satelliteY[0] -= 0.02 * PI;
                        }
                        for (i = 0; 2 > i; ++i) {
                            shootFan(boss.frame, 110, 24, 12 - i, 23, 1, 0, frameCounter % 7,
                                     boss.x + (i == 0 ? -64 : 64), boss.y,
                                     i == 0 ? boss.satelliteX[0] : boss.satelliteY[0], 2 * PI, 3.0, 0.0);
                        }
                        shootFan(boss.frame, 180, 60, 1, 14, 55, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), .0125 * PI, 5.15, 7.25);
                    } else if (runData.difficulty == 1) {
                        if (boss.frame == 0) {
                            boss.satelliteX[0] = 1.5 * PI;
                            boss.satelliteY[0] = 1.5 * PI;
                        }
                        if ((boss.frame + 110) % 24 == 0) {
                            boss.satelliteX[0] += 0.02 * PI;
                            boss.satelliteY[0] -= 0.02 * PI;
                        }
                        for (i = 0; 2 > i; ++i) {
                            shootFan(boss.frame, 110, 20, 12 - i, 29, 1, 0, frameCounter % 7,
                                     boss.x + (i == 0 ? -64 : 64), boss.y,
                                     i == 0 ? boss.satelliteX[0] : boss.satelliteY[0], 2 * PI, 3.1, 0.0);
                        }
                        shootFan(boss.frame, 180, 54, 1, 16, 77, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), .0135 * PI, 4.75, 9.0);
                    } else {
                        if (boss.frame == 0) {
                            boss.satelliteX[0] = PI / 2;
                            boss.satelliteY[0] = PI / 2;
                        }
                        if ((boss.frame + 110) % 16 == 0) {
                            boss.satelliteX[0] += 0.01 * PI;
                            boss.satelliteY[0] -= 0.01 * PI;
                        }
                        for (i = 0; 2 > i; ++i) {
                            shootFan(boss.frame, 110, 16, 12 - i, 35, 1, 0, frameCounter % 7,
                                     boss.x + (i == 0 ? -64 : 64), boss.y,
                                     i == 0 ? boss.satelliteX[0] : boss.satelliteY[0], 2 * PI, 3.2, 0.0);
                        }
                        shootFan(boss.frame, 180, 48, 1, 18, 99, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), .015 * PI, 5.75, 11.5);
                    }
                    break;
                case 5:
                    bossRoam(80);
                    if (runData.difficulty == 0) {
                        shootFan(boss.frame, 120, 32, 1, 48, 2, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), boss.frame / 32. * PI, 1.15,
                                 2.7);
                    } else if (runData.difficulty == 1) {
                        shootFan(boss.frame, 120, 24, 1, 64, 2, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), boss.frame / 24. * PI, 1.45,
                                 3.3);
                    } else {
                        shootFan(boss.frame, 120, 24, 1, 96, 2, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), boss.frame / 24. * PI, 1.6,
                                 3.6);
                    }
                    break;
                case 4:
                    bossRoam(100);
                    if (runData.difficulty == 0) {
                        shootFan(boss.frame, 140, 0, 1, 1, 1, 1, frameCounter % 7, 24.0, runData.y, 0.0, 0.0,
                                 2.4, 0.0);
                        shootFan(boss.frame, 200, 88, 1, 11, 2, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 1.05, 3.6);
                        for (i = 0; 4 > i; ++i) {
                            shootFan(boss.frame, 240 + i * 50, 200, 1, 14, 55, 0, frameCounter % 7,
                                     i == 0   ? 24.
                                     : i == 2 ? 424.
                                              : runData.x,
                                     i == 1   ? 8.
                                     : i == 3 ? 472.
                                              : runData.y,
                                     0.0 + i * (PI / 2), .016 * PI, 2.4, 6.9);
                        }
                    } else if (runData.difficulty == 1) {
                        shootFan(boss.frame, 140, 0, 1, 1, 1, 1, frameCounter % 7, 24.0, runData.y, 0.0, 0.0,
                                 2.7, 0.0);
                        shootFan(boss.frame, 200, 80, 1, 19, 3, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 1.25, 4.5);
                        for (i = 0; 4 > i; ++i) {
                            shootFan(boss.frame, 240 + i * 40, 160, 1, 16, 77, 0, frameCounter % 7,
                                     i == 0   ? 24.
                                     : i == 2 ? 424.
                                              : runData.x,
                                     i == 1   ? 8.
                                     : i == 3 ? 472.
                                              : runData.y,
                                     0.0 + i * (PI / 2), .0175 * PI, 2.3, 7.1);
                        }
                    } else {
                        shootFan(boss.frame, 140, 0, 1, 1, 1, 1, frameCounter % 7, 424.0, runData.y, PI, 0.0,
                                 3.0, 0.0);
                        shootFan(boss.frame, 200, 72, 1, 23, 4, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 1.6, 5.4);
                        for (i = 0; 4 > i; ++i) {
                            shootFan(boss.frame, 240 + i * 36, 144, 1, 18, 99, 0, frameCounter % 7,
                                     i == 0   ? 424.
                                     : i == 2 ? 24.
                                              : runData.x,
                                     i == 1   ? 472.
                                     : i == 3 ? 8.
                                              : runData.y,
                                     PI + i * (PI / 2), .02 * PI, 2.0, 7.5);
                        }
                    }
                    break;
                case 3: {
                    bossRoam(100);
                    // Keep the horizontal and vertical lane counters separate. Spelling out
                    // the last difficulty test also preserves the original x87 stack slots.
                    if (runData.difficulty == 0) {
                        for (i = 0, j = 0; 17 > j; ++i, ++j) {
                            double& row = boss.y;
                            shootFan(boss.frame, 110, 120, 1, 5, 3, 0, frameCounter % 7, boss.x - 56. + j * 7,
                                     row, atan2(runData.y - row, runData.x - boss.x), 1.35 * PI, 1.3, 4.1);
                            shootFan(boss.frame, 170, 120, 1, 5, 3, 0, frameCounter % 7, boss.x,
                                     row - 56. + i * 7, atan2(runData.y - row, runData.x - boss.x), 1.35 * PI,
                                     1.3, 4.1);
                        }
                    } else if (runData.difficulty == 1) {
                        for (i = 0; 23 > i; ++i) {
                            double& row = boss.y;
                            shootFan(boss.frame, 110, 120, 1, 5, 3, 0, frameCounter % 7, boss.x - 66. + i * 6,
                                     row, atan2(runData.y - row, runData.x - boss.x), 1.35 * PI, 1.1, 4.4);
                            shootFan(boss.frame, 170, 120, 1, 5, 3, 0, frameCounter % 7, boss.x,
                                     row - 66. + i * 6, atan2(runData.y - row, runData.x - boss.x), 1.35 * PI,
                                     1.1, 4.4);
                        }
                    } else if (!(runData.difficulty == 0 || runData.difficulty == 1)) {
                        for (i = 0; 27 > i; ++i) {
                            double& row = boss.y;
                            shootFan(boss.frame, 110, 120, 1, 5, 4, 0, frameCounter % 7, boss.x - 78. + i * 6,
                                     row, atan2(runData.y - row, runData.x - boss.x), 1.35 * PI, 0.9, 4.7);
                            shootFan(boss.frame, 170, 120, 1, 5, 4, 0, frameCounter % 7, boss.x,
                                     row - 78. + i * 6, atan2(runData.y - row, runData.x - boss.x), 1.35 * PI,
                                     0.9, 4.7);
                        }
                    }
                } break;
                case 2:
                    moveBossTo(boss.frame, 60, runData.x, runData.y);
                    if (runData.difficulty == 0) {
                        shootFan(boss.frame, 120, 65, 7, 3, 4, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x) - PI, .825 * PI, 2.2, 4.4);
                    } else if (runData.difficulty == 1) {
                        shootFan(boss.frame, 115, 65, 7, 5, 3, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x) - PI, .875 * PI, 2.2, 5.5);
                    } else {
                        shootFan(boss.frame, 110, 65, 7, 5, 4, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x) - PI, .925 * PI, 2.2, 6.6);
                    }
                    break;
                case 1:
                    if (boss.frame == 0) {
                        boss.satelliteX[0] = 0.;
                        boss.satelliteY[0] = 0.;
                    }
                    boss.satelliteX[0] = boss.x - 90. + randomFloat(180.);
                    boss.satelliteY[0] = boss.y - 45. + randomFloat(90.);
                    if (runData.difficulty == 0) {
                        if (boss.hp > 25000 && boss.frame < 4200) {
                            shootFan(boss.frame, 100, 80, 45, 56, 1, 0, frameCounter % 7, boss.satelliteX[0],
                                     boss.satelliteY[0], randomFloat(2.) * PI, 2 * PI, 2.3, 0.0);
                        } else if (boss.hp > 10000 && boss.frame < 4800) {
                            shootFan(boss.frame, 100, 50, 45, 56, 1, 0, frameCounter % 7, boss.satelliteX[0],
                                     boss.satelliteY[0], randomFloat(2.) * PI, 2 * PI, 2.5, 0.0);
                        } else {
                            shootFan(boss.frame, 100, 30, 45, 56, 1, 0, frameCounter % 7, boss.satelliteX[0],
                                     boss.satelliteY[0], randomFloat(2.) * PI, 2 * PI, 2.7, 0.0);
                        }
                    } else if (runData.difficulty == 1) {
                        if (boss.hp > 25000 && boss.frame < 3900) {
                            shootFan(boss.frame, 100, 80, 45, 65, 1, 0, frameCounter % 7, boss.satelliteX[0],
                                     boss.satelliteY[0], randomFloat(2.) * PI, 2 * PI, 2.6, 0.0);
                        } else if (boss.hp > 10000 && boss.frame < 4500) {
                            shootFan(boss.frame, 100, 50, 45, 65, 1, 0, frameCounter % 7, boss.satelliteX[0],
                                     boss.satelliteY[0], randomFloat(2.) * PI, 2 * PI, 2.8, 0.0);
                        } else {
                            shootFan(boss.frame, 100, 30, 45, 65, 1, 0, frameCounter % 7, boss.satelliteX[0],
                                     boss.satelliteY[0], randomFloat(2.) * PI, 2 * PI, 3.0, 0.0);
                        }
                    } else {
                        if (boss.hp > 25000 && boss.frame < 3600) {
                            shootFan(boss.frame, 100, 80, 45, 31, 1, 1, frameCounter % 7, boss.satelliteX[0],
                                     boss.satelliteY[0], randomFloat(2.) * PI, 2 * PI, 2.9, 0.0);
                            shootFan(boss.frame, 100, 80, 45, 29, 1, 1, frameCounter % 7, boss.satelliteX[0],
                                     boss.satelliteY[0], randomFloat(2.) * PI, 2 * PI, 2.4, 0.0);
                        } else if (boss.hp > 10000 && boss.frame < 4200) {
                            shootFan(boss.frame, 100, 50, 45, 31, 1, 1, frameCounter % 7, boss.satelliteX[0],
                                     boss.satelliteY[0], randomFloat(2.) * PI, 2 * PI, 3.1, 0.0);
                            shootFan(boss.frame, 100, 50, 45, 29, 1, 1, frameCounter % 7, boss.satelliteX[0],
                                     boss.satelliteY[0], randomFloat(2.) * PI, 2 * PI, 2.5, 0.0);
                        } else {
                            shootFan(boss.frame, 100, 30, 45, 31, 1, 1, frameCounter % 7, boss.satelliteX[0],
                                     boss.satelliteY[0], randomFloat(2.) * PI, 2 * PI, 3.3, 0.0);
                            shootFan(boss.frame, 100, 30, 45, 29, 1, 1, frameCounter % 7, boss.satelliteX[0],
                                     boss.satelliteY[0], randomFloat(2.) * PI, 2 * PI, 2.6, 0.0);
                        }
                    }
                    break;
            }
            break;
        case 7:
            switch (boss.phase) {
                case 3:
                    bossRoam(90);
                    if (boss.frame == 0) {
                        boss.angle = 0.;
                        for (i = 0; 3 > i; ++i)
                            boss.satellite[i + 3] = 1;
                    }
                    if (runData.difficulty == 0) {
                        for (i = 0; 3 > i; ++i) {
                            k = i + 1;
                            boss.angle += cos(boss.frame * PI / 135.);
                            boss.satelliteX[i] = sin(boss.frame * PI / 20. * k) * 40.;
                            boss.satelliteY[i] = cos(boss.frame * PI / 20. * k) * 40.;
                            boss.satelliteX[i + 3] = boss.x + boss.satelliteX[i];
                            boss.satelliteY[i + 3] = boss.satelliteY[i] + boss.y;
                            shootFan(boss.frame, 110, 2, 1, 12, 1, 0, frameCounter % 7,
                                     boss.satelliteX[i + 3], boss.satelliteY[i + 3],
                                     boss.angle + i * (2. / 3.) * PI, .04 * PI, 3.0, 0.0);
                        }
                    } else if (runData.difficulty == 1) {
                        for (i = 0; 3 > i; ++i) {
                            k = i + 1;
                            boss.angle += cos(boss.frame * PI / 180.);
                            boss.satelliteX[i] = sin(boss.frame * PI / 20. * k) * 40.;
                            boss.satelliteY[i] = cos(boss.frame * PI / 20. * k) * 40.;
                            boss.satelliteX[i + 3] = boss.x + boss.satelliteX[i];
                            boss.satelliteY[i + 3] = boss.satelliteY[i] + boss.y;
                            shootFan(boss.frame, 110, 2, 1, 25, 1, 0, frameCounter % 7,
                                     boss.satelliteX[i + 3], boss.satelliteY[i + 3],
                                     boss.angle + i * (2. / 3.) * PI, .042 * PI, 3.3, 0.0);
                        }
                    } else {
                        for (i = 0; 3 > i; ++i) {
                            k = i + 1;
                            boss.angle += cos(boss.frame * PI / 270.);
                            boss.satelliteX[i] = sin(boss.frame * PI / 20. * k) * 40.;
                            boss.satelliteY[i] = cos(boss.frame * PI / 20. * k) * 40.;
                            boss.satelliteX[i + 3] = boss.x + boss.satelliteX[i];
                            boss.satelliteY[i + 3] = boss.satelliteY[i] + boss.y;
                            shootFan(boss.frame, 110, 2, 1, 40, 1, 0, frameCounter % 7,
                                     boss.satelliteX[i + 3], boss.satelliteY[i + 3],
                                     boss.angle + i * (2. / 3.) * PI, .048 * PI, 3.6, 0.0);
                        }
                    }
                    break;
                case 2:
                    bossRoam(100);
                    if (boss.frame % 100 == 0) {
                        if (boss.frame < 200)
                            boss.angle = .28 * PI;
                        else
                            boss.angle = atan2(runData.y - boss.y, runData.x - boss.x);
                    }
                    if (boss.frame >= 100 && (boss.frame - 130) % 100 < 60)
                        sweepLaser(boss.frame, 130, 1, 0, 2, 13, 1, 1, frameCounter % 7, boss.x, boss.y,
                                   atan2(runData.y - boss.y, runData.x - boss.x), 0.0, 0.0, 560.0, 1.0);
                    if (runData.difficulty == 0) {
                        for (i = 0; 12 > i; ++i) {
                            if (boss.frame % 100 < i * 5 + 5 && boss.frame % 100 >= i * 5)
                                shootFan(boss.frame, 100, 1, 1, 1 + i * 2, 3, 1, 0,
                                         boss.x - 24. + GetRand(48), boss.y - 24. + GetRand(48), boss.angle,
                                         i * 0.0215 * PI, 2. + i * .3, 8. + i * 0.5);
                        }
                        for (i = 0; 2 > i; ++i) {
                            shootFan(boss.frame, 160 + i * 24, 48, 1, 9, 1, 1, frameCounter % 7, boss.x,
                                     boss.y, PI / 2 + i * PI, 2 * PI, 1.9, 0.0);
                        }
                    } else if (runData.difficulty == 1) {
                        for (i = 0; 12 > i; ++i) {
                            if (boss.frame % 100 < i * 5 + 5 && boss.frame % 100 >= i * 5)
                                shootFan(boss.frame, 100, 1, 1, 1 + i * 2, 5, 1, 0,
                                         boss.x - 24. + GetRand(48), boss.y - 24. + GetRand(48), boss.angle,
                                         i * 0.0255 * PI, 2. + i * .3, 8. + i * 0.5);
                        }
                        for (i = 0; 2 > i; ++i) {
                            shootFan(boss.frame, 160 + i * 18, 36, 1, 11, 1, 1, frameCounter % 7, boss.x,
                                     boss.y, PI / 2 + i * PI, 2 * PI, 2.2, 0.0);
                        }
                    } else {
                        for (i = 0; 12 > i; ++i) {
                            if (boss.frame % 100 < i * 5 + 5 && boss.frame % 100 >= i * 5)
                                shootFan(boss.frame, 100, 1, 1, 1 + i * 2, 7, 1, 0,
                                         boss.x - 24. + GetRand(48), boss.y - 24. + GetRand(48), boss.angle,
                                         i * 0.0325 * PI, 2. + i * .3, 8. + i * 0.8);
                        }
                        for (i = 0; 2 > i; ++i) {
                            shootFan(boss.frame, 160 + i * 24, 48, 1, 13, 5, 1, frameCounter % 7, boss.x,
                                     boss.y, PI / 2 + i * PI, 2 * PI, 2.45, 2.8);
                        }
                    }
                    break;
                case 1:
                    if (boss.frame > 32)
                        moveBossTo(boss.frame, 3, runData.x, boss.y);
                    if (boss.frame == 0)
                        boss.satelliteX[0] = PI / 2;
                    boss.satelliteX[0] += .05 * PI;
                    for (i = 0; 7 > i; ++i) {
                        for (j = 0; 2 > j; ++j) {
                            if (boss.frame % 120 < 60)
                                shootFan(boss.frame, 100 + j * 100, 1, 1, 1, 1, 1, j == 0 ? i : 6 - i,
                                         42 + boss.frame % 60 * 3 + (j * 16 - i) * 18, 16.0, PI / 2, 0.0,
                                         11.1, 0.0);
                            else
                                shootFan(boss.frame, 160, 1, 1, 1, 1, 1, j == 0 ? i : 6 - i,
                                         398 - boss.frame % 60 * 3 + (i - j * 16) * 18, 16.0, PI / 2, 0.0,
                                         11.1, 0.0);
                        }
                    }
                    if (runData.difficulty == 0) {
                        for (i = 0; 2 > i; ++i) {
                            if ((i == 0 && (boss.frame - 200) % 120 < 60) ||
                                (i == 1 && (boss.frame - 200) % 120 >= 60))
                                shootFan(boss.frame, 200 + i * 100, 1, i + 11, 2, 1, 0, frameCounter % 7,
                                         boss.x, boss.y, i == 0 ? boss.satelliteX[0] : -boss.satelliteX[0],
                                         2 * PI, 3.1, 0.0);
                        }
                    } else if (runData.difficulty == 1) {
                        for (i = 0; 2 > i; ++i) {
                            if ((i == 0 && (boss.frame - 200) % 120 < 66) ||
                                (i == 1 && (boss.frame - 200) % 120 >= 54))
                                shootFan(boss.frame, 200 + i * 90, 1, i + 11, 3, 1, 0, frameCounter % 7,
                                         boss.x, boss.y, i == 0 ? boss.satelliteX[0] : -boss.satelliteX[0],
                                         2 * PI, 3.4, 0.0);
                        }
                    } else {
                        for (i = 0; 2 > i; ++i) {
                            if ((i == 0 && (boss.frame - 200) % 120 < 72) ||
                                (i == 1 && (boss.frame - 200) % 120 >= 48))
                                shootFan(boss.frame, 200 + i * 80, 1, i + 11, 3, 2, 0, frameCounter % 7,
                                         boss.x, boss.y, i == 0 ? boss.satelliteX[0] : -boss.satelliteX[0],
                                         2 * PI, 3.6, 3.7);
                        }
                    }
                    break;
            }
            break;
        case 8:
            switch (boss.phase) {
                case 7:
                    bossRoam(120);
                    if (boss.frame == 0)
                        boss.angle = atan2(runData.y - boss.y, runData.x - boss.x);
                    if (boss.frame > 200 && (boss.frame - 200) % 4 == 0)
                        boss.angle -= .136 * PI;
                    if (boss.frame >= 100 && (boss.frame - 100) % 36 == 0)
                        boss.satelliteX[0] = 32 + GetRand(384);
                    for (i = 0; 2 > i; ++i) {
                        if (runData.difficulty == 0) {
                            for (j = 0; 16 > j; ++j) {
                                shootFan(boss.frame, 100 + j, 36, j == 0 ? 21 : 1, 3, 2, 0, frameCounter % 7,
                                         boss.satelliteX[0] - j + i * j * 2, 16.0, PI / 2, .3 * PI, 6.0, 6.0);
                            }
                            shootFan(boss.frame, 200, 6, 20, 4, 2, 0, frameCounter % 7, boss.x, boss.y,
                                     boss.angle * (1 - i * 2), 2 * PI, 20.0, 20.0);
                        } else if (runData.difficulty == 1) {
                            for (j = 0; 17 > j; ++j) {
                                shootFan(boss.frame, 100 + j, 36, j == 0 ? 21 : 1, 3, 2, 0, frameCounter % 7,
                                         boss.satelliteX[0] - j + i * j * 2, 16.0, PI / 2, PI / 4, 6.0, 6.0);
                            }
                            shootFan(boss.frame, 200, 4, 20, 4, 2, 0, frameCounter % 7, boss.x, boss.y,
                                     boss.angle * (1 - i * 2), 2 * PI, 20.0, 20.0);
                        } else {
                            for (j = 0; 18 > j; ++j) {
                                shootFan(boss.frame, 100 + j, 36, j == 0 ? 21 : 1, 5, 3, 0, frameCounter % 7,
                                         boss.satelliteX[0] - j + i * j * 2, 16.0, PI / 2, .35 * PI, 6.0,
                                         6.0);
                            }
                            shootFan(boss.frame, 200, 4, 20, 6, 2, 0, frameCounter % 7, boss.x, boss.y,
                                     boss.angle * (1 - i * 2), 2 * PI, 20.0, 20.0);
                        }
                    }
                    break;
                case 6:
                    bossRoam(40);
                    if (runData.difficulty == 0) {
                        shootFan(boss.frame, 110, 22, 17, 2, 1, 2, frameCounter % 7, boss.x, boss.y, PI / 2,
                                 1.1 * PI, 7.7, 0.);
                        if (runData.y < boss.y + 16.)
                            shootFan(boss.frame, 177, 20, 17, 3, 1, 2, frameCounter % 7, boss.x, boss.y,
                                     atan2(runData.y - boss.y, runData.x - boss.x), 1.1 * PI, 8.3, 0.);
                    } else if (runData.difficulty == 1) {
                        shootFan(boss.frame, 110, 20, 17, 2, 1, 2, frameCounter % 7, boss.x, boss.y, PI / 2,
                                 1.1 * PI, 7.5, 0.);
                        if (runData.y < boss.y + 16.)
                            shootFan(boss.frame, 175, 18, 17, 5, 1, 2, frameCounter % 7, boss.x, boss.y,
                                     atan2(runData.y - boss.y, runData.x - boss.x), 1.1 * PI, 7.6, 0.);
                    } else {
                        shootFan(boss.frame, 110, 18, 17, 2, 1, 2, frameCounter % 7, boss.x, boss.y, PI / 2,
                                 1.1 * PI, 7.3, 0.);
                        if (runData.y < boss.y + 16.)
                            shootFan(boss.frame, 173, 16, 17, 7, 1, 2, frameCounter % 7, boss.x, boss.y,
                                     atan2(runData.y - boss.y, runData.x - boss.x), 1.1 * PI, 7.1, 0.);
                    }
                    break;
                case 5:
                    bossRoam(80);
                    if (boss.frame == 0) {
                        for (i = 0; 4 > i; ++i)
                            boss.satellite[i] = 1;
                        boss.satelliteX[0] = 34.;
                        boss.satelliteY[0] = 16.;
                        boss.satelliteX[1] = 414.;
                        boss.satelliteY[1] = 16.;
                        boss.satelliteX[2] = 416.;
                        boss.satelliteY[2] = 462.;
                        boss.satelliteX[3] = 34.;
                        boss.satelliteY[3] = 464.;
                    }
                    for (i = 0; 4 > i; ++i) {
                        if (boss.satelliteY[i] == 16.) {
                            boss.satelliteX[i] += 2.;
                            boss.angle = PI / 2;
                        }
                        if (boss.satelliteX[i] == 416.) {
                            boss.satelliteY[i] += 2.;
                            boss.angle = PI;
                        }
                        if (boss.satelliteY[i] == 464.) {
                            boss.satelliteX[i] -= 2.;
                            boss.angle = 1.5 * PI;
                        }
                        if (boss.satelliteX[i] == 32.) {
                            boss.satelliteY[i] -= 2.;
                            boss.angle = 0.;
                        }
                        if (runData.difficulty == 0) {
                            if (boss.frame % 36 > 24)
                                shootFan(boss.frame, 108, 1, 1, 7, 1, 0, frameCounter % 7, boss.satelliteX[i],
                                         boss.satelliteY[i], boss.angle, .0145 * PI, 2.87, 0.0);
                        } else if (runData.difficulty == 1) {
                            if (boss.frame % 36 > 21)
                                shootFan(boss.frame, 108, 1, 1, 9, 1, 0, frameCounter % 7, boss.satelliteX[i],
                                         boss.satelliteY[i], boss.angle, .0175 * PI, 3.21, 0.0);
                        } else {
                            if (boss.frame % 36 > 18)
                                shootFan(boss.frame, 108, 1, 1, 15, 1, 0, frameCounter % 7,
                                         boss.satelliteX[i], boss.satelliteY[i], boss.angle, .0225 * PI, 4.32,
                                         0.0);
                        }
                    }
                    if (runData.difficulty == 0) {
                        for (i = 0; 3 > i; ++i) {
                            shootFan(boss.frame, 108 + i * 12, 66, 1, 19, 1, 0, frameCounter % 7, boss.x,
                                     boss.y, atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI,
                                     1.11 + i * 0.41, 0.);
                        }
                    } else if (runData.difficulty == 1) {
                        for (i = 0; 3 > i; ++i) {
                            shootFan(boss.frame, 108 + i * 8, 60, 1, 27, 1, 0, frameCounter % 7, boss.x,
                                     boss.y, atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI,
                                     1.11 + i * 0.55, 0.);
                        }
                    } else {
                        for (i = 0; 3 > i; ++i) {
                            shootFan(boss.frame, 108 + i * 12, 60, 1, 7, 1, 2, frameCounter % 7, boss.x,
                                     boss.y, atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI,
                                     2.11 + i * 0.69, 0.);
                        }
                    }
                    break;
                case 4:
                    if (boss.frame == 0)
                        boss.angle = 0.;
                    if (runData.difficulty == 0) {
                        if ((boss.frame - 100) % 11 == 0)
                            boss.angle += 0.0125 * PI;
                        shootFan(boss.frame, 100, 11, 2, 5, 1, 0, frameCounter % 7, boss.x, boss.y,
                                 boss.angle, 2 * PI, 2.5, 0.);
                        shootFan(boss.frame, 100, 11, 2, 5, 1, 0, frameCounter % 7, boss.x, boss.y,
                                 .75 * PI - boss.angle, 2 * PI, 2.5, 0.);
                    } else if (runData.difficulty == 1) {
                        if ((boss.frame - 100) % 10 == 0)
                            boss.angle += 0.01 * PI;
                        shootFan(boss.frame, 100, 10, 2, 7, 1, 0, frameCounter % 7, boss.x, boss.y,
                                 boss.angle, 2 * PI, 2.7, 0.);
                        shootFan(boss.frame, 100, 10, 2, 7, 1, 0, frameCounter % 7, boss.x, boss.y,
                                 .75 * PI - boss.angle, 2 * PI, 2.7, 0.);
                    } else {
                        if ((boss.frame - 100) % 9 == 0)
                            boss.angle += 0.0075 * PI;
                        shootFan(boss.frame, 100, 9, 2, 9, 1, 0, frameCounter % 7, boss.x, boss.y, boss.angle,
                                 2 * PI, 2.9, 0.);
                        shootFan(boss.frame, 100, 9, 2, 9, 1, 0, frameCounter % 7, boss.x, boss.y,
                                 .75 * PI - boss.angle, 2 * PI, 2.9, 0.);
                    }
                    break;
                case 3:
                    moveBossTo(75, 15, 224., 176.);
                    if (boss.frame == 0) {
                        boss.angle = 0.;
                        boss.satelliteX[0] = 0.;
                        boss.satelliteY[0] = 0.;
                        boss.satelliteX[1] = 0.;
                    }
                    boss.angle -= .0321369 * PI;
                    boss.satelliteX[1] += .0672816 * PI;
                    if ((boss.frame - 200) % 2 == 0) {
                        boss.satelliteX[0] = boss.x + cos(boss.satelliteX[1]) * 150.;
                        boss.satelliteY[0] = boss.y + sin(boss.satelliteX[1]) * 150.;
                    }
                    if (runData.difficulty == 0) {
                        for (i = 0; 2 > i; ++i) {
                            shootFan(boss.frame, 100, 4, 1, 35, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     boss.angle + i * PI, .025 * PI, 2.25, 0.);
                        }
                        shootFan(boss.frame, 200, 2, 1, 2, 1, 1, frameCounter % 7, boss.satelliteX[0],
                                 boss.satelliteY[0], boss.satelliteX[1] + PI, PI / 4, 3.25, 0.0);
                    } else if (runData.difficulty == 1) {
                        for (i = 0; 2 > i; ++i) {
                            shootFan(boss.frame, 100, 3, 1, 55, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     boss.angle + i * PI, .03 * PI, 2.55, 0.);
                        }
                        shootFan(boss.frame, 200, 2, 1, 2, 1, 1, frameCounter % 7, boss.satelliteX[0],
                                 boss.satelliteY[0], boss.satelliteX[1] + PI, .35 * PI, 3.55, 0.0);
                    } else {
                        for (i = 0; 2 > i; ++i) {
                            shootFan(boss.frame, 100, 3, 1, 75, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     boss.angle + i * PI, .035 * PI, 2.85, 0.);
                        }
                        shootFan(boss.frame, 200, 2, 1, 3, 1, 1, frameCounter % 7, boss.satelliteX[0],
                                 boss.satelliteY[0], boss.satelliteX[1] + PI, .35 * PI, 3.85, 0.0);
                    }
                    break;
                case 2:
                    bossRoam(80);
                    if (runData.y < boss.y + 16.)
                        shootFan(boss.frame, 360, 2, 41, 3, 1, 2, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 1.3 * PI, 6.0, 0.);
                    if (runData.difficulty == 0) {
                        shootFan(boss.frame, 120, 48, 41, 2, 1, 2, frameCounter % 7, boss.x, boss.y, PI / 2,
                                 1.3 * PI, 5.9, 0.);
                    } else if (runData.difficulty == 1) {
                        shootFan(boss.frame, 115, 40, 41, 2, 1, 2, frameCounter % 7, boss.x, boss.y, PI / 2,
                                 1.3 * PI, 6.0, 0.);
                    } else {
                        shootFan(boss.frame, 110, 32, 41, 2, 1, 2, frameCounter % 7, boss.x, boss.y, PI / 2,
                                 1.3 * PI, 6.1, 0.);
                    }
                    break;
                case 1:
                    if (boss.frame == 0) {
                        for (i = 0; 4 > i; ++i) {
                            boss.satelliteX[i] = 1.5 * PI;
                            boss.satelliteY[i] = 0.;
                            boss.satelliteX[i + 4] = .65 * PI;
                            boss.satelliteY[i + 4] = 0.;
                        }
                    }
                    if (boss.frame >= 150 && boss.frame < 240) {
                        boss.satelliteX[0] -= .0105 * PI;
                        boss.satelliteX[1] -= .0095 * PI;
                        boss.satelliteX[2] += .0105 * PI;
                        boss.satelliteX[3] += .0095 * PI;
                    } else if (boss.frame >= 240) {
                        for (i = 0; 2 > i; ++i) {
                            if (boss.satelliteY[i] == 0.)
                                boss.satelliteX[i] -= (.004 - i * .001) * PI;
                            else
                                boss.satelliteX[i] += (.004 - i * .001) * PI;
                            if (boss.satelliteX[i] < .55 * PI)
                                boss.satelliteY[i] = 1.;
                            else if (boss.satelliteX[i] > .85 * PI)
                                boss.satelliteY[i] = 0.;
                            const double pulse2 = (.004 - i * .001) * PI;
                            if (boss.satelliteY[i + 2] == 0.)
                                boss.satelliteX[i + 2] += pulse2;
                            else
                                boss.satelliteX[i + 2] -= pulse2;
                            if (boss.satelliteX[i + 2] > 2.45 * PI)
                                boss.satelliteY[i + 2] = 1.;
                            else if (boss.satelliteX[i + 2] < 2.15 * PI)
                                boss.satelliteY[i + 2] = 0.;
                        }
                    }
                    if ((boss.frame - 480) % 180 < 60)
                        sweepLaser(boss.frame, 480, 1, 0, 2, 13, 1, 1, frameCounter % 7, boss.x, boss.y,
                                   atan2(runData.y - boss.y, runData.x - boss.x), 0.0, 0.0, 560.0, 1.0);
                    if (runData.difficulty == 0) {
                        for (i = 0; 4 > i; ++i) {
                            shootFan(boss.frame, 90, 1, 1, 3, 3, 0, frameCounter % 7,
                                     boss.x - 4. + randomFloat(8.), boss.y - 4. + randomFloat(8.),
                                     boss.satelliteX[i], .015 * PI, 7.7, 10.5);
                        }
                        if (!denseMode)
                            for (i = 0; 2 > i; ++i) {
                                shootFan(boss.frame, 90, 1, 1, 7, 3, 0, 2, boss.x - 8. + randomFloat(16.),
                                         boss.y - 8. + randomFloat(16.), 1.1 * PI + i * (.8 * PI), .15 * PI,
                                         7.7, 10.5);
                            }
                        shootFan(boss.frame, 270, 36, 1, 5, 1, 1, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), .7 * PI, 2.5, 0.);
                        if ((boss.frame - 540) % 180 < 90) {
                            boss.satelliteX[4] = boss.x + sin(boss.frame * PI / 45.) * 120.;
                            boss.satelliteY[4] = boss.x - sin(boss.frame * PI / 45.) * 120.;
                            if ((boss.frame - 540) % 180 == 0) {
                                boss.satelliteX[5] = runData.x;
                                boss.satelliteY[5] = runData.y;
                            }
                            boss.satelliteX[6] =
                                atan2(boss.satelliteY[5] - boss.y, boss.satelliteX[5] - boss.satelliteX[4]);
                            boss.satelliteY[6] =
                                atan2(boss.satelliteY[5] - boss.y, boss.satelliteX[5] - boss.satelliteY[4]);
                            sweepLaser(boss.frame, 540, 1, 1, 0, 1, 1, 1, frameCounter % 7,
                                       boss.satelliteX[4], boss.y, boss.satelliteX[6], 0.0, 7.0, 100.0, 20.0);
                            sweepLaser(boss.frame, 540, 1, 1, 0, 1, 1, 1, frameCounter % 7,
                                       boss.satelliteY[4], boss.y, boss.satelliteY[6], 0.0, 7.0, 100.0, 20.0);
                        }
                        if (boss.frame >= 870) {
                            if (boss.satelliteY[7] == 0.)
                                boss.satelliteX[7] -= 0.01234 * PI;
                            else
                                boss.satelliteX[7] += 0.01234 * PI;
                            if (boss.satelliteX[7] < 0.35 * PI) {
                                boss.satelliteY[7] = 1.;
                                boss.satelliteX[7] = 0.35 * PI;
                            } else if (boss.satelliteX[7] > 0.65 * PI) {
                                boss.satelliteY[7] = 0.;
                                boss.satelliteX[7] = 0.65 * PI;
                            }
                            shootFan(boss.frame, 870, 2, 1, 3, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     boss.satelliteX[7], .002 * PI, 2.9, 0.0);
                        }
                        shootFan(boss.frame, 1260, 16, 1, 16, 1, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 3.4, 0.);
                    } else if (runData.difficulty == 1) {
                        for (i = 0; 4 > i; ++i) {
                            shootFan(boss.frame, 90, 1, 1, 3, 3, 0, frameCounter % 7,
                                     boss.x - 4. + randomFloat(8.), boss.y - 4. + randomFloat(8.),
                                     boss.satelliteX[i], .015 * PI, 8.4, 11.2);
                        }
                        if (!denseMode)
                            for (i = 0; 2 > i; ++i) {
                                shootFan(boss.frame, 90, 1, 1, 7, 3, 0, 2, boss.x - 8. + randomFloat(16.),
                                         boss.y - 8. + randomFloat(16.), 1.1 * PI + i * (.8 * PI), .15 * PI,
                                         8.4, 11.2);
                            }
                        shootFan(boss.frame, 270, 30, 1, 7, 1, 1, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), .9 * PI, 2.9, 0.);
                        if ((boss.frame - 540) % 180 < 90) {
                            boss.satelliteX[4] = boss.x + sin(boss.frame * PI / 45.) * 120.;
                            boss.satelliteY[4] = boss.x - sin(boss.frame * PI / 45.) * 120.;
                            if ((boss.frame - 540) % 180 == 0) {
                                boss.satelliteX[5] = runData.x;
                                boss.satelliteY[5] = runData.y;
                            }
                            boss.satelliteX[6] =
                                atan2(boss.satelliteY[5] - boss.y, boss.satelliteX[5] - boss.satelliteX[4]);
                            boss.satelliteY[6] =
                                atan2(boss.satelliteY[5] - boss.y, boss.satelliteX[5] - boss.satelliteY[4]);
                            sweepLaser(boss.frame, 540, 1, 1, 0, 1, 1, 1, frameCounter % 7,
                                       boss.satelliteX[4], boss.y, boss.satelliteX[6], 0.0, 7.7, 120.0, 24.0);
                            sweepLaser(boss.frame, 540, 1, 1, 0, 1, 1, 1, frameCounter % 7,
                                       boss.satelliteY[4], boss.y, boss.satelliteY[6], 0.0, 7.7, 120.0, 24.0);
                        }
                        if (boss.frame >= 870) {
                            if (boss.satelliteY[7] == 0.)
                                boss.satelliteX[7] -= 0.01234 * PI;
                            else
                                boss.satelliteX[7] += 0.01234 * PI;
                            if (boss.satelliteX[7] < 0.35 * PI) {
                                boss.satelliteY[7] = 1.;
                                boss.satelliteX[7] = 0.35 * PI;
                            } else if (boss.satelliteX[7] > 0.65 * PI) {
                                boss.satelliteY[7] = 0.;
                                boss.satelliteX[7] = 0.65 * PI;
                            }
                            shootFan(boss.frame, 870, 2, 1, 4, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     boss.satelliteX[7], .002 * PI, 3.6, 0.0);
                        }
                        shootFan(boss.frame, 1260, 16, 1, 20, 1, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 4.1, 0.);
                    } else {
                        for (i = 0; 4 > i; ++i) {
                            shootFan(boss.frame, 90, 1, 1, 3, 3, 0, frameCounter % 7,
                                     boss.x - 4. + randomFloat(8.), boss.y - 4. + randomFloat(8.),
                                     boss.satelliteX[i], .015 * PI, 9.9, 12.7);
                        }
                        if (!denseMode)
                            for (i = 0; 2 > i; ++i) {
                                shootFan(boss.frame, 90, 1, 1, 7, 3, 0, 2, boss.x - 8. + randomFloat(16.),
                                         boss.y - 8. + randomFloat(16.), 1.1 * PI + i * (.8 * PI), .15 * PI,
                                         9.9, 12.7);
                            }
                        shootFan(boss.frame, 270, 20, 1, 9, 1, 1, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 1.1 * PI, 3.7, 0.);
                        if ((boss.frame - 540) % 180 < 90) {
                            boss.satelliteX[4] = boss.x + sin(boss.frame * PI / 45.) * 120.;
                            boss.satelliteY[4] = boss.x - sin(boss.frame * PI / 45.) * 120.;
                            if ((boss.frame - 540) % 180 == 0) {
                                boss.satelliteX[5] = runData.x;
                                boss.satelliteY[5] = runData.y;
                            }
                            boss.satelliteX[6] =
                                atan2(boss.satelliteY[5] - boss.y, boss.satelliteX[5] - boss.satelliteX[4]);
                            boss.satelliteY[6] =
                                atan2(boss.satelliteY[5] - boss.y, boss.satelliteX[5] - boss.satelliteY[4]);
                            sweepLaser(boss.frame, 540, 1, 1, 0, 1, 1, 1, frameCounter % 7,
                                       boss.satelliteX[4], boss.y, boss.satelliteX[6], 0.0, 8.8, 160.0, 32.0);
                            sweepLaser(boss.frame, 540, 1, 1, 0, 1, 1, 1, frameCounter % 7,
                                       boss.satelliteY[4], boss.y, boss.satelliteY[6], 0.0, 8.8, 160.0, 32.0);
                        }
                        if (boss.frame >= 870) {
                            if (boss.satelliteY[7] == 0.)
                                boss.satelliteX[7] -= 0.00987 * PI;
                            else
                                boss.satelliteX[7] += 0.00987 * PI;
                            if (boss.satelliteX[7] < 0.35 * PI) {
                                boss.satelliteY[7] = 1.;
                                boss.satelliteX[7] = 0.35 * PI;
                            } else if (boss.satelliteX[7] > 0.65 * PI) {
                                boss.satelliteY[7] = 0.;
                                boss.satelliteX[7] = 0.65 * PI;
                            }
                            shootFan(boss.frame, 870, 2, 1, 5, 2, 0, frameCounter % 7, boss.x, boss.y,
                                     boss.satelliteX[7], .0025 * PI, 3.8, 3.9);
                        }
                        shootFan(boss.frame, 1260, 16, 1, 24, 1, 0, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 4.3, 0.);
                    }
                    break;
            }
            break;
        case 9:
            switch (boss.phase) {
                case 4:
                    bossRoam(80);
                    if (runData.difficulty == 0) {
                        for (i = 0; 7 > i; ++i) {
                            shootFan(boss.frame, 100, 8, 31, 1, 1, 1, i,
                                     224. + sin(double(boss.frame + 256) / (10 + i * 4)) * 192., 16.0, PI / 2,
                                     0.0, 0.25 + i * 0.4 + boss.frame / 1200., 0.0);
                        }
                    } else if (runData.difficulty == 1) {
                        for (i = 0; 7 > i; ++i) {
                            shootFan(boss.frame, 100, 7, 40, 1, 1, 1, i,
                                     224. + sin(double(boss.frame + 256) / (14 + i * 3)) * 192., 16.0, PI / 2,
                                     0.0, 0.35 + i * 0.5 + boss.frame / 1000., 0.0);
                        }
                    } else {
                        for (i = 0; 7 > i; ++i) {
                            shootFan(boss.frame, 100, 6, 24, 1, 1, 1, i,
                                     224. + sin(double(boss.frame + 256) / (18 + i * 2)) * 192., 16.0, PI / 2,
                                     0.0, 0.45 + i * 0.6 + boss.frame / 800., 0.0);
                        }
                    }
                    break;
                case 3:
                    if ((boss.frame - 100) % 20 == 0)
                        boss.angle = PI / 2 + sin(double(boss.frame)) * PI * .1;
                    if (runData.y <= boss.y + 16.)
                        shootFan(boss.frame, 300, 1, 27, 1, 1, 2, frameCounter % 7, boss.x, boss.y,
                                 randomFloat(2.) * PI, 0.0, 5.4, 0.);
                    if (runData.difficulty == 0) {
                        for (i = 0; 3 > i; ++i) {
                            for (j = 0; 2 > j; ++j) {
                                shootFan(boss.frame, 100 + i + j * 25, 50, 1, 3, 1, 1, frameCounter % 7,
                                         boss.x, boss.y,
                                         (j == 0 ? .455 * PI : .545 * PI) - 0.18 * PI + i * (0.18 * PI),
                                         .05 * PI, 4.1, 0.);
                            }
                            shootFan(boss.frame, 150 + i * 10, 65, 27, 1, 1, 2, frameCounter % 7, boss.x,
                                     boss.y, boss.angle + 0.82 * PI + i * (0.18 * PI), PI / 2, 5.4, 0.);
                        }
                    } else if (runData.difficulty == 1) {
                        for (i = 0; 3 > i; ++i) {
                            for (j = 0; 2 > j; ++j) {
                                shootFan(boss.frame, 100 + i + j * 25, 50, 1, 3, 1, 1, frameCounter % 7,
                                         boss.x, boss.y,
                                         (j == 0 ? .455 * PI : .545 * PI) - 0.18 * PI + i * (0.18 * PI),
                                         .055 * PI, 4.8, 0.);
                            }
                            shootFan(boss.frame, 125 + i * 15, 85, 27, 3, 1, 2, frameCounter % 7, boss.x,
                                     boss.y, boss.angle + 0.82 * PI + i * (0.18 * PI), PI / 2, 5.4, 0.);
                        }
                    } else {
                        for (i = 0; 5 > i; ++i) {
                            for (j = 0; 2 > j; ++j) {
                                shootFan(boss.frame, 100 + i + j * 20, 40, 1, 3, 1, 1, frameCounter % 7,
                                         boss.x, boss.y,
                                         (j == 0 ? .455 * PI : .545 * PI) - 0.4 * PI + i * (0.2 * PI),
                                         .06 * PI, 5.5, 0.);
                            }
                            shootFan(boss.frame, 100 + i * 10, 95, 27, 5, 1, 2, frameCounter % 7, boss.x,
                                     boss.y, boss.angle + 0.6 * PI + i * (0.2 * PI), PI / 2, 5.4, 0.);
                        }
                    }
                    break;
                case 2:
                    if (boss.frame == 32) {
                        boss.satelliteX[3] = PI / 2;
                        boss.satelliteY[3] = PI / 2;
                        for (i = 0; 2 > i; ++i) {
                            boss.satelliteX[i] = boss.x;
                            boss.satelliteY[i] = boss.y;
                            boss.satellite[i] = 1;
                        }
                    }
                    if (boss.frame >= 48) {
                        for (int i = 0; 2 > i; ++i) {
                            if (boss.frame < 108) {
                                boss.satelliteX[i] += stepToward(1, 16, boss.satelliteX[i],
                                                                 boss.satelliteY[i], i == 0 ? 32 : 416, 240.);
                                boss.satelliteY[i] += stepToward(0, 16, boss.satelliteX[i],
                                                                 boss.satelliteY[i], i == 0 ? 32 : 416, 240.);
                            } else {
                                boss.satelliteX[i] += stepToward(1, 4, boss.satelliteX[i], boss.satelliteY[i],
                                                                 i == 0 ? 32 : 416, runData.y);
                                boss.satelliteY[i] += stepToward(0, 4, boss.satelliteX[i], boss.satelliteY[i],
                                                                 i == 0 ? 32 : 416, runData.y);
                                boss.satelliteY[i] += sin((boss.frame - 108) / 16.) * 32.;
                            }
                        }
                    }
                    boss.satelliteX[3] += .1321369 * PI;
                    boss.satelliteY[3] -= .1321369 * PI;
                    if (runData.difficulty == 0) {
                        for (i = 0; 2 > i; ++i) {
                            for (j = 0; 5 > j; ++j) {
                                sweepLaser(boss.frame, 120, 16, 1, 0, 1, 1, 1, frameCounter % 7,
                                           boss.satelliteX[i] + (j == 0 || j == 4   ? 2
                                                                 : j == 1 || j == 3 ? 1
                                                                                    : 0) *
                                                                    (i == 0 ? -8 : 8),
                                           boss.satelliteY[i] - 12. + j * 6, 0. + i * PI, 0.0, 4.1, 72.0,
                                           12.0);
                            }
                        }
                        if ((boss.frame - 150) % 24 < 10) {
                            sweepLaser(boss.frame, 150, 1, 1, 0, 1, 3, 1, frameCounter % 7, boss.x, boss.y,
                                       boss.satelliteX[3], 2 * PI, 4.2, 48.0, 8.0);
                            sweepLaser(boss.frame, 350, 1, 1, 0, 1, 3, 1, frameCounter % 7, boss.x, boss.y,
                                       boss.satelliteY[3], 2 * PI, 4.2, 48.0, 8.0);
                        }
                    } else if (runData.difficulty == 1) {
                        for (i = 0; 2 > i; ++i) {
                            for (j = 0; 5 > j; ++j) {
                                sweepLaser(boss.frame, 120, 16, 1, 0, 1, 1, 1, frameCounter % 7,
                                           boss.satelliteX[i] + (j == 0 || j == 4   ? 2
                                                                 : j == 1 || j == 3 ? 1
                                                                                    : 0) *
                                                                    (i == 0 ? -8 : 8),
                                           boss.satelliteY[i] - 12. + j * 6, 0. + i * PI, 0.0, 4.6, 72.0,
                                           13.0);
                            }
                        }
                        if ((boss.frame - 150) % 24 < 10) {
                            sweepLaser(boss.frame, 350, 1, 1, 0, 1, 5, 1, frameCounter % 7, boss.x, boss.y,
                                       boss.satelliteX[3], 2 * PI, 4.6, 48.0, 8.0);
                            sweepLaser(boss.frame, 150, 1, 1, 0, 1, 5, 1, frameCounter % 7, boss.x, boss.y,
                                       boss.satelliteY[3], 2 * PI, 4.6, 48.0, 8.0);
                        }
                    } else {
                        for (i = 0; 2 > i; ++i) {
                            for (j = 0; 5 > j; ++j) {
                                sweepLaser(boss.frame, 120, 16, 1, 0, 1, 1, 1, frameCounter % 7,
                                           boss.satelliteX[i] + (j == 0 || j == 4   ? 2
                                                                 : j == 1 || j == 3 ? 1
                                                                                    : 0) *
                                                                    (i == 0 ? -8 : 8),
                                           boss.satelliteY[i] - 12. + j * 6, 0. + i * PI, 0.0, 5.1, 72.0,
                                           14.0);
                            }
                        }
                        if ((boss.frame - 150) % 24 < 10) {
                            sweepLaser(boss.frame, 150, 1, 1, 0, 1, 6, 1, frameCounter % 7, boss.x, boss.y,
                                       boss.satelliteX[3], 2 * PI, 5.0, 48.0, 8.0);
                            sweepLaser(boss.frame, 150, 1, 1, 0, 1, 6, 1, frameCounter % 7, boss.x, boss.y,
                                       boss.satelliteY[3], 2 * PI, 5.0, 48.0, 8.0);
                        }
                    }
                    break;
                case 1:
                    if (boss.frame == 1)
                        boss.flag = 1;
                    boss.x += cos(boss.frame / 30.) * 3.5;
                    if (runData.difficulty == 0) {
                        shootFan(boss.frame, 80, 80, 30, 2, 1, 2, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), .2 * PI, 3.9, 0.);
                    } else if (runData.difficulty == 1) {
                        shootFan(boss.frame, 80, 68, 30, 2, 1, 2, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), .2 * PI, 4.7, 0.);
                    } else {
                        shootFan(boss.frame, 80, 80, 30, 3, 1, 2, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), .2 * PI, 4.3, 0.);
                    }
                    break;
            }
            break;
        case 10:
            switch (boss.phase) {
                case 8:
                    bossRoam(80);
                    if (runData.difficulty == 0) {
                        for (i = 0; 4 > i; ++i) {
                            shootFan(boss.frame, 100 + i * 110, 80, 1, 21, 1, 2, frameCounter % 7,
                                     128 + GetRand(192), 48 + GetRand(64), randomFloat(2.) * PI, 2 * PI, 5.4,
                                     0.0);
                        }
                    } else if (runData.difficulty == 1) {
                        for (i = 0; 4 > i; ++i) {
                            shootFan(boss.frame, 100 + i * 110, 60, 1, 21, 1, 2, frameCounter % 7,
                                     128 + GetRand(192), 48 + GetRand(64), randomFloat(2.) * PI, 2 * PI, 6.0,
                                     0.0);
                        }
                    } else {
                        for (i = 0; 4 > i; ++i) {
                            shootFan(boss.frame, 100 + i * 70, 60, 1, 24, 1, 2, frameCounter % 7,
                                     128 + GetRand(192), 48 + GetRand(64), randomFloat(2.) * PI, 2 * PI, 6.0,
                                     0.0);
                        }
                    }
                    break;
                case 7:
                    if (boss.frame == 0) {
                        boss.angle = 0.;
                        boss.satelliteX[0] = 0.;
                        boss.satelliteY[0] = 0.;
                    }
                    if (boss.frame >= 150 && (boss.frame - 150) % 160 < 20) {
                        if ((boss.frame - 150) % 160 == 0) {
                            boss.satelliteX[0] = 96 + GetRand(256);
                            boss.satelliteY[0] = 80 + GetRand(96);
                        }
                        moveBossTo(boss.frame, 10, boss.satelliteX[0], boss.satelliteY[0]);
                    }
                    if (boss.frame >= 60 && (boss.frame - 60) % 160 < 70) {
                        if ((boss.frame - 60) % 160 == 0)
                            boss.angle = atan2(runData.y - boss.y, runData.x - boss.x);
                        if (runData.difficulty == 0) {
                            shootFan(boss.frame, 60, 1, 1, 1, 1, 1, frameCounter % 7, boss.x, boss.y,
                                     boss.angle, 0.0, 6.8, 0.);
                            boss.angle += 0.09 * PI;
                        } else if (runData.difficulty == 1) {
                            shootFan(boss.frame, 60, 1, 1, 1, 1, 1, frameCounter % 7, boss.x, boss.y,
                                     boss.angle, 0.0, 6.8, 0.);
                            boss.angle += 0.07 * PI;
                        } else {
                            shootFan(boss.frame, 60, 1, 1, 2, 1, 1, frameCounter % 7, boss.x, boss.y,
                                     boss.angle, 2 * PI, 6.8, 0.);
                            boss.angle += 0.15 * PI;
                        }
                    }
                    if (runData.difficulty == 0) {
                        for (i = 0; 3 > i; ++i) {
                            shootFan(boss.frame, 120 + i * 10, 160, 35, 1, 1, 2, frameCounter % 7, boss.x,
                                     boss.y, i % 2 == 0 ? .9 * PI : .1 * PI, 0.0, 6.8, 0.);
                        }
                    } else if (runData.difficulty == 1) {
                        for (i = 0; 5 > i; ++i) {
                            shootFan(boss.frame, 120 + i * 10, 160, 35, 1, 1, 2, frameCounter % 7, boss.x,
                                     boss.y, i % 2 == 0 ? .9 * PI : .1 * PI, 0.0, 6.8, 0.);
                        }
                    } else {
                        for (i = 0; 7 > i; ++i) {
                            shootFan(boss.frame, 120 + i * 8, 160, 35, 1, 1, 2, frameCounter % 7, boss.x,
                                     boss.y, i % 2 == 0 ? .9 * PI : .1 * PI, 0.0, 6.8, 0.);
                        }
                    }
                    break;
                case 6:
                    bossRoam(80);
                    if (runData.difficulty == 0) {
                        for (i = 0; 2 > i; ++i) {
                            shootFan(boss.frame, 100 + i * 150, 60, 1, 17, 1, 2, frameCounter % 7,
                                     128 + GetRand(192), 48 + GetRand(64), randomFloat(2.) * PI, 2 * PI, 6.0,
                                     0.0);
                        }
                        for (i = 0; 4 > i; ++i) {
                            sweepLaser(boss.frame, 300, 100, 0, 60, 3, 1, 1, frameCounter % 7,
                                       i == 0   ? 16.
                                       : i == 2 ? 432.
                                                : runData.x,
                                       i == 1   ? 0.
                                       : i == 3 ? 480.
                                                : runData.y,
                                       i * (PI / 2), 0.0, 0.0, 640.0, 80.0);
                        }
                    } else if (runData.difficulty == 1) {
                        for (i = 0; 2 > i; ++i) {
                            shootFan(boss.frame, 100 + i * 150, 60, 1, 21, 1, 2, frameCounter % 7,
                                     128 + GetRand(192), 48 + GetRand(64), randomFloat(2.) * PI, 2 * PI, 6.0,
                                     0.0);
                        }
                        for (i = 0; 4 > i; ++i) {
                            sweepLaser(boss.frame, 300, 80, 0, 60, 3, 1, 1, frameCounter % 7,
                                       i == 0   ? 16.
                                       : i == 2 ? 432.
                                                : runData.x,
                                       i == 1   ? 0.
                                       : i == 3 ? 480.
                                                : runData.y,
                                       i * (PI / 2), 0.0, 0.0, 640.0, 90.0);
                        }
                    } else {
                        for (i = 0; 2 > i; ++i) {
                            shootFan(boss.frame, 100 + i * 150, 60, 1, 25, 1, 2, frameCounter % 7,
                                     128 + GetRand(192), 48 + GetRand(64), randomFloat(2.) * PI, 2 * PI, 6.0,
                                     0.0);
                        }
                        for (i = 0; 4 > i; ++i) {
                            sweepLaser(boss.frame, 300, 80, 0, 60, 3, 1, 1, frameCounter % 7,
                                       i == 0   ? 16.
                                       : i == 2 ? 432.
                                                : runData.x,
                                       i == 1   ? 0.
                                       : i == 3 ? 480.
                                                : runData.y,
                                       i * (PI / 2), 0.0, 0.0, 640.0, 100.0);
                        }
                    }
                    break;
                case 5:
                    for (i = 0; 4 > i; ++i) {
                        for (k = 0, j = 0; 2 > j; k += i * 128, ++j) {
                            boss.satelliteX[0] = boss.x + i * 64 - k;
                            boss.satelliteY[0] = boss.y + 100. - i * 64;
                            if (runData.difficulty == 0) {
                                shootFan(
                                    boss.frame, 100, 160, boss.frame > 200 ? 19 : 1, 17 + i * 3, 1, 0,
                                    frameCounter % 7, boss.satelliteX[0], boss.satelliteY[0],
                                    atan2(runData.y - (boss.satelliteY[0]), runData.x - (boss.satelliteX[0])),
                                    .66 * PI + i * (.11 * PI), 4.0, 0.0);
                            } else if (runData.difficulty == 1) {
                                shootFan(
                                    boss.frame, 100, 150, boss.frame > 200 ? 19 : 1, 19 + i * 3, 1, 0,
                                    frameCounter % 7, boss.satelliteX[0], boss.satelliteY[0],
                                    atan2(runData.y - (boss.satelliteY[0]), runData.x - (boss.satelliteX[0])),
                                    .66 * PI + i * (.11 * PI), 4.3, 0.0);
                            } else {
                                shootFan(
                                    boss.frame, 100, 120, boss.frame > 200 ? 19 : 1, 23 + i * 3, 1, 0,
                                    frameCounter % 7, boss.satelliteX[0], boss.satelliteY[0],
                                    atan2(runData.y - (boss.satelliteY[0]), runData.x - (boss.satelliteX[0])),
                                    .66 * PI + i * (.11 * PI), 4.8, 0.0);
                            }
                        }
                    }
                    if (runData.difficulty == 0) {
                        for (i = 0; 2 > i; ++i) {
                            shootFan(boss.frame, 120 + i * 24, 140, 20, 3, 1, 1, frameCounter % 7, boss.x,
                                     boss.y, atan2(runData.y - boss.y, runData.x - boss.x), .63 * PI,
                                     18. + i * 2.4, 0.);
                        }
                    } else if (runData.difficulty == 1) {
                        for (i = 0; 3 > i; ++i) {
                            shootFan(boss.frame, 120 + i * 16, 120, 20, 3, 1, 1, frameCounter % 7, boss.x,
                                     boss.y, atan2(runData.y - boss.y, runData.x - boss.x), .54 * PI,
                                     18. + i * 2.4, 0.);
                        }
                    } else {
                        for (i = 0; 4 > i; ++i) {
                            shootFan(boss.frame, 120 + i * 12, 100, 20, 3, 1, 1, frameCounter % 7, boss.x,
                                     boss.y, atan2(runData.y - boss.y, runData.x - boss.x), .45 * PI,
                                     18. + i * 2.4, 0.);
                        }
                    }
                    break;
                case 4:
                    bossRoam(100);
                    if (boss.frame == 0) {
                        boss.satelliteX[0] = -1.;
                        boss.satelliteY[0] = -1.;
                    }
                    if (boss.frame >= 300 && (boss.frame - 300) % 80 == 0) {
                        do {
                            boss.satelliteX[0] = GetRand(6);
                        } while (boss.satelliteX[0] == boss.satelliteY[0]);
                        boss.satelliteY[0] = boss.satelliteX[0];
                    }
                    if (runData.difficulty == 0) {
                        for (i = 0; 7 > i; ++i) {
                            shootFan(boss.frame, 80 + i, 12, 34, 1, 1, 0, frameCounter % 7,
                                     20 + i * 60 + randomFloat(40.), randomFloat(24.) - 16., PI / 2, 0.0,
                                     2.0 + boss.frame * 0.00055, 0.0);
                        }
                    } else if (runData.difficulty == 1) {
                        for (i = 0; 9 > i; ++i) {
                            shootFan(boss.frame, 80 + i, 12, 34, 1, 1, 0, frameCounter % 7,
                                     20 + i * 50 + randomFloat(35.), randomFloat(24.) - 16., PI / 2, 0.0,
                                     2.15 + boss.frame * 0.00065, 0.0);
                        }
                        shootFan(boss.frame, 300, 80, 34, 1, 3, 1, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 0.0, 2.4, 4.0);
                    } else {
                        for (i = 0; 11 > i; ++i) {
                            shootFan(boss.frame, 80 + i, 12, 34, 1, 1, 0, frameCounter % 7,
                                     20 + i * 40 + randomFloat(30.), randomFloat(24.) - 16., PI / 2, 0.0,
                                     2.2 + boss.frame * 0.00075, 0.0);
                        }
                        shootFan(boss.frame, 300, 80, 34, 1, 5, 1, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 0.0, 1.9, 4.1);
                    }
                    sweepLaser(boss.frame, 300, 80, 0, 20, 6, 1, 1, int(boss.satelliteX[0]), -28.0, 16.0, 0.0,
                               0.0, 1.5, 504.0, 36.0);
                    break;
                case 3:
                    bossRoam(80);
                    if (boss.frame == 80)
                        spawnEffect(12, 2, boss.x, boss.y);
                    if (runData.difficulty == 0) {
                        for (i = 0; 36 > i; ++i) {
                            boss.satelliteX[0] = 128 + GetRand(192);
                            boss.satelliteY[0] = 48 + GetRand(64);
                            shootFan(
                                boss.frame, 120 + i * 2, 230, 1, 21, 1, 2, frameCounter % 7,
                                boss.satelliteX[0], boss.satelliteY[0],
                                atan2(runData.y - (boss.satelliteY[0]), runData.x - (boss.satelliteX[0])),
                                2 * PI, 6.0, 0.0);
                        }
                        for (i = 0; 48 > i; ++i) {
                            boss.satelliteX[0] = 128 + GetRand(192);
                            boss.satelliteY[0] = 48 + GetRand(64);
                            shootFan(boss.frame, 190 + i, 230, 14, 9, 1, 0, frameCounter % 7,
                                     boss.satelliteX[0], boss.satelliteY[0], randomFloat(2.) * PI, 2 * PI,
                                     8.5 + randomFloat(2.5), 0.0);
                        }
                    } else if (runData.difficulty == 1) {
                        for (i = 0; 36 > i; ++i) {
                            boss.satelliteX[0] = 128 + GetRand(192);
                            boss.satelliteY[0] = 48 + GetRand(64);
                            shootFan(
                                boss.frame, 120 + i * 2, 220, 1, 25, 1, 2, frameCounter % 7,
                                boss.satelliteX[0], boss.satelliteY[0],
                                atan2(runData.y - (boss.satelliteY[0]), runData.x - (boss.satelliteX[0])),
                                2 * PI, 6.6, 0.0);
                        }
                        for (i = 0; 48 > i; ++i) {
                            boss.satelliteX[0] = 128 + GetRand(192);
                            boss.satelliteY[0] = 48 + GetRand(64);
                            shootFan(boss.frame, 190 + i, 220, 14, 12, 1, 0, frameCounter % 7,
                                     boss.satelliteX[0], boss.satelliteY[0], randomFloat(2.) * PI, 2 * PI,
                                     8.9 + randomFloat(2.5), 0.0);
                        }
                    } else {
                        for (i = 0; 72 > i; ++i) {
                            boss.satelliteX[0] = 128 + GetRand(192);
                            boss.satelliteY[0] = 48 + GetRand(64);
                            shootFan(
                                boss.frame, 120 + i * 1, 210, 1, 29, 1, 2, frameCounter % 7,
                                boss.satelliteX[0], boss.satelliteY[0],
                                atan2(runData.y - (boss.satelliteY[0]), runData.x - (boss.satelliteX[0])),
                                2 * PI, 7.5, 0.0);
                        }
                        for (i = 0; 48 > i; ++i) {
                            boss.satelliteX[0] = 128 + GetRand(192);
                            boss.satelliteY[0] = 48 + GetRand(64);
                            shootFan(boss.frame, 190 + i, 210, 14, 14, 1, 0, frameCounter % 7,
                                     boss.satelliteX[0], boss.satelliteY[0], randomFloat(2.) * PI, 2 * PI,
                                     9.3 + randomFloat(2.5), 0.0);
                        }
                    }
                    break;
                case 2:
                    if (boss.frame == 0)
                        boss.angle = 1.5 * PI;
                    if ((boss.frame - 180) % 240 < 80) {
                        boss.angle += .04 * PI;
                        if (runData.difficulty == 0) {
                            shootFan(boss.frame, 180, 2, 28, 12, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     boss.angle, 2 * PI, 3.7, 0.);
                        } else if (runData.difficulty == 1) {
                            shootFan(boss.frame, 180, 2, 28, 9, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     boss.angle, 2 * PI, 3.7, 0.);
                        } else {
                            shootFan(boss.frame, 180, 2, 28, 11, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     boss.angle, 2 * PI, 3.7, 0.);
                        }
                    } else if (unsigned((boss.frame - 180) % 240 - 120) <= 79u) {
                        boss.angle -= .04 * PI;
                        if (runData.difficulty == 0) {
                            shootFan(boss.frame, 180, 2, 29, 12, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     boss.angle, 2 * PI, 3.7, 0.);
                        } else if (runData.difficulty == 1) {
                            shootFan(boss.frame, 180, 2, 29, 9, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     boss.angle, 2 * PI, 3.7, 0.);
                        } else {
                            shootFan(boss.frame, 180, 2, 29, 11, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     boss.angle, 2 * PI, 3.7, 0.);
                        }
                    }
                    if ((boss.frame - 80) % 270 == 0) {
                        if (boss.frame > 100)
                            boss.satelliteX[8] = atan2(runData.y - boss.y, runData.x - boss.x);
                        else
                            boss.satelliteX[8] = .67 * PI;
                        for (i = 0; 7 > i; ++i) {
                            boss.satelliteX[i] = boss.x + cos(boss.satelliteX[8] + PI / 2) * (60 - i * 20);
                            boss.satelliteY[i] = boss.y + sin(boss.satelliteX[8] + PI / 2) * (60 - i * 20);
                            sweepLaser(boss.frame, 80, 270, 0, 100, 7, 1, 1, frameCounter % 7,
                                       boss.satelliteX[i], boss.satelliteY[i], boss.satelliteX[8], 0.0, 0.0,
                                       640.0, 160.0);
                        }
                    } else if (unsigned((boss.frame - 80) % 270 - 100) <= 99u)
                        for (i = 0; 7 > i; ++i) {
                            sweepLaser(boss.frame, 80 + i * 3, 4, 1, 0, 1, 1, 1, frameCounter % 7,
                                       boss.satelliteX[i], boss.satelliteY[i], boss.satelliteX[8],
                                       boss.satelliteX[8], 10.0, 640.0, 160.0);
                        }
                    break;
                case 1:
                    moveBossTo(40, 20, 224., 144.);
                    if (boss.frame == 0) {
                        boss.angle = atan2(runData.y - boss.y, runData.x - boss.x);
                        boss.satelliteX[0] = atan2(runData.y - boss.y, runData.x - boss.x);
                        boss.satelliteY[0] = 0.;
                        boss.satelliteX[1] = 0.;
                    }
                    if (boss.frame >= 100) {
                        boss.angle += .07 * PI;
                        boss.satelliteX[0] += .035 * PI;
                    }
                    if (runData.difficulty == 0) {
                        shootFan(boss.frame, 100, 3, 32, 1, 1, 1, 0, boss.x, boss.y, boss.angle, 0.0, 9.9,
                                 0.0);
                        if (denseMode) {
                            if (boss.hp <= 70000 || boss.frame >= 5880)
                                shootFan(boss.frame, 500, 3, 33, 1, 1, 1, 4, boss.x, boss.y, boss.angle + PI,
                                         0.0, 9.9, 0.0);
                            if (boss.frame >= 5880)
                                shootFan(boss.frame, 900, 3, 32, 1, 1, 1, 2, boss.x, boss.y,
                                         boss.angle + PI / 2, 0.0, 9.9, 0.0);
                            if (boss.frame >= 5880)
                                shootFan(boss.frame, 1300, 3, 33, 1, 1, 1, 3, boss.x, boss.y,
                                         boss.angle + 1.5 * PI, 0.0, 9.9, 0.0);
                        } else {
                            if (boss.hp <= 120000 || boss.frame >= 5880)
                                shootFan(boss.frame, 500, 3, 33, 1, 1, 1, 4, boss.x, boss.y, boss.angle + PI,
                                         0.0, 9.9, 0.0);
                            if (boss.hp <= 80000 || boss.frame >= 5880)
                                shootFan(boss.frame, 900, 3, 32, 1, 1, 1, 2, boss.x, boss.y,
                                         boss.angle + PI / 2, 0.0, 9.9, 0.0);
                            if (boss.hp <= 35000 || boss.frame >= 5880)
                                shootFan(boss.frame, 1300, 3, 33, 1, 1, 1, 3, boss.x, boss.y,
                                         boss.angle + 1.5 * PI, 0.0, 9.9, 0.0);
                        }
                        if (boss.frame >= 5880 && boss.frame % 120 < 10) {
                            if (boss.satelliteX[1] == 0.)
                                boss.satelliteX[1] = boss.frame;
                            sweepLaser(boss.frame, int(boss.satelliteX[1]), 1, 0, 80, 4, 3, 1,
                                       frameCounter % 7, boss.x, boss.y,
                                       atan2(runData.y - boss.y, runData.x - boss.x) - 0.02 * PI +
                                           randomFloat(0.04) * PI,
                                       .65 * PI, 0.0, 400.0, 100.0);
                        }
                    } else if (runData.difficulty == 1) {
                        shootFan(boss.frame, 100, 2, 32, 1, 1, 1, 0, boss.x, boss.y, boss.angle, 0.0, 9.9,
                                 0.0);
                        if (denseMode) {
                            if (boss.hp <= 75000 || boss.frame >= 4080)
                                shootFan(boss.frame, 500, 2, 33, 1, 1, 1, 4, boss.x, boss.y, boss.angle + PI,
                                         0.0, 9.9, 0.0);
                            if (boss.frame >= 5880)
                                shootFan(boss.frame, 900, 2, 32, 1, 1, 1, 2, boss.x, boss.y,
                                         boss.angle + PI / 2, 0.0, 9.9, 0.0);
                            if (boss.frame >= 5880)
                                shootFan(boss.frame, 1300, 2, 33, 1, 1, 1, 3, boss.x, boss.y,
                                         boss.angle + 1.5 * PI, 0.0, 9.9, 0.0);
                        } else {
                            if (boss.hp <= 120000 || boss.frame >= 4080)
                                shootFan(boss.frame, 500, 2, 33, 1, 1, 1, 4, boss.x, boss.y, boss.angle + PI,
                                         0.0, 9.9, 0.0);
                            if (boss.hp <= 85000 || boss.frame >= 5880)
                                shootFan(boss.frame, 900, 2, 32, 1, 1, 1, 2, boss.x, boss.y,
                                         boss.angle + PI / 2, 0.0, 9.9, 0.0);
                            if (boss.hp <= 40000 || boss.frame >= 5880)
                                shootFan(boss.frame, 1300, 2, 33, 1, 1, 1, 3, boss.x, boss.y,
                                         boss.angle + 1.5 * PI, 0.0, 9.9, 0.0);
                        }
                        if (boss.frame >= 5880 && boss.frame % 120 < 20) {
                            if (boss.satelliteX[1] == 0.)
                                boss.satelliteX[1] = boss.frame;
                            sweepLaser(boss.frame, int(boss.satelliteX[1]), 1, 0, 80, 4, 3, 1,
                                       frameCounter % 7, boss.x, boss.y,
                                       atan2(runData.y - boss.y, runData.x - boss.x) - 0.02 * PI +
                                           randomFloat(0.04) * PI,
                                       .65 * PI, 0.0, 400.0, 100.0);
                        }
                    } else {
                        shootFan(boss.frame, 100, 1, 32, 1, 1, 1, 0, boss.x, boss.y, boss.angle, 0.0, 9.9,
                                 0.0);
                        if (denseMode) {
                            if (boss.hp <= 80000 || boss.frame >= 2280)
                                shootFan(boss.frame, 500, 1, 33, 1, 1, 1, 4, boss.x, boss.y, boss.angle + PI,
                                         0.0, 9.9, 0.0);
                            if (boss.frame >= 4080)
                                shootFan(boss.frame, 900, 1, 32, 1, 1, 1, 2, boss.x, boss.y,
                                         boss.angle + PI / 2, 0.0, 9.9, 0.0);
                            if (boss.frame >= 5880)
                                shootFan(boss.frame, 1300, 1, 33, 1, 1, 1, 3, boss.x, boss.y,
                                         boss.angle + 1.5 * PI, 0.0, 9.9, 0.0);
                        } else {
                            if (boss.hp <= 125000 || boss.frame >= 2280)
                                shootFan(boss.frame, 500, 1, 33, 1, 1, 1, 4, boss.x, boss.y, boss.angle + PI,
                                         0.0, 9.9, 0.0);
                            if (boss.hp <= 95000 || boss.frame >= 4080)
                                shootFan(boss.frame, 900, 1, 32, 1, 1, 1, 2, boss.x, boss.y,
                                         boss.angle + PI / 2, 0.0, 9.9, 0.0);
                            if (boss.hp <= 55000 || boss.frame >= 5880)
                                shootFan(boss.frame, 1300, 1, 33, 1, 1, 1, 3, boss.x, boss.y,
                                         boss.angle + 1.5 * PI, 0.0, 9.9, 0.0);
                        }
                        if (boss.frame >= 5880 && boss.frame % 100 < 20) {
                            if (boss.satelliteX[1] == 0.)
                                boss.satelliteX[1] = boss.frame;
                            sweepLaser(boss.frame, int(boss.satelliteX[1]), 1, 0, 60, 4, 3, 1,
                                       frameCounter % 7, boss.x, boss.y,
                                       atan2(runData.y - boss.y, runData.x - boss.x) - 0.03 * PI +
                                           randomFloat(0.06) * PI,
                                       .55 * PI, 0.0, 400.0, 100.0);
                        }
                    }
                    for (i = 0; 2 > i; ++i) {
                        sweepLaser(boss.frame, 100, 1, 0, 20, 3, 1, 1, frameCounter % 7, boss.x, boss.y,
                                   boss.satelliteX[0] + (i == 0 ? 0. : PI), 0.0, 0.0,
                                   160 + (boss.satelliteY[0] == 0. ? 40 : 0), 80.0);
                    }
                    boss.satelliteY[0] = boss.satelliteY[0] == 0. ? 1 : 0;
                    break;
            }
            break;
        case 15:
            switch (boss.phase) {
                case 10:
                    if (boss.frame == 0)
                        boss.angle = PI;
                    if ((boss.frame - 100) % 10 == 0)
                        boss.angle += .02 * PI;
                    for (i = 0; 5 > i; ++i) {
                        shootFan(boss.frame, 100, 12, 1, 5, 1, 1, frameCounter % 7, boss.x, boss.y,
                                 i * (.4 * PI) - boss.angle, .07 * PI, 5.1, 0.);
                        shootFan(boss.frame, 240, 12, 1, 5, 1, 1, frameCounter % 7, boss.x, boss.y,
                                 i * (.4 * PI) + boss.angle + PI, .05 * PI, 6.3, 0.);
                    }
                    break;
                case 9:
                    bossRoam(100);
                    if (boss.frame == 0) {
                        boss.angle = 0.;
                        boss.satellite[1] = 1;
                        boss.satellite[2] = 1;
                        boss.satelliteX[1] = randomFloat(2.) * PI;
                        boss.satelliteY[1] = randomFloat(2.) * PI;
                    }
                    boss.angle += .0625 * PI;
                    boss.satelliteX[0] = sin(boss.frame * PI / 40.) * 96.;
                    boss.satelliteY[0] = cos(boss.frame * PI / 40.) * 96.;
                    boss.satelliteX[1] = boss.x + boss.satelliteX[0];
                    boss.satelliteY[1] = boss.y + boss.satelliteY[0];
                    boss.satelliteX[2] = boss.x - boss.satelliteX[0];
                    boss.satelliteY[2] = boss.y - boss.satelliteY[0];
                    sweepLaser(boss.frame, 120, 2, 0, 60, 3, 1, 1, frameCounter % 7, boss.satelliteX[1],
                               boss.satelliteY[1], boss.angle, 0.0, 0.0, 480.0, 10.0);
                    sweepLaser(boss.frame, 120, 3, 0, 60, 3, 1, 1, frameCounter % 7, boss.satelliteX[2],
                               boss.satelliteY[2], -boss.angle, 0.0, 0.0, 480.0, 12.0);
                    for (i = 0; 2 > i; ++i) {
                        for (j = 0; 5 > j; ++j) {
                            shootFan(boss.frame, 180, 60, 1, 21, 7, 0, frameCounter % 7,
                                     boss.satelliteX[i + 1], boss.satelliteY[i + 1],
                                     atan2(runData.y - (boss.satelliteY[i + 1]),
                                           runData.x - (boss.satelliteX[i + 1])) -
                                         0.2 * PI + j * (.1 * PI),
                                     .012 * PI, 6.3, 6.6);
                            shootFan(boss.frame, 180, 60, 1, 21, 7, 0, frameCounter % 7,
                                     boss.satelliteX[i + 1], boss.satelliteY[i + 1],
                                     atan2(runData.y - (boss.satelliteY[i + 1]),
                                           runData.x - (boss.satelliteX[i + 1])) -
                                         1.2 * PI + j * (.1 * PI),
                                     .036 * PI, 9.6, 9.9);
                        }
                    }
                    break;
                case 8:
                    bossRoam(100);
                    if (boss.frame == 0)
                        boss.angle = PI / 4;
                    if (boss.frame % 100 == 0)
                        boss.angle += PI / 4;
                    shootFan(boss.frame, 100, 100, 36, 3, 1, 2, frameCounter % 7, boss.x, boss.y, boss.angle,
                             2 * PI, 8.0, 0.);
                    break;
                case 7:
                    moveBossTo(100, 20, 224., 240.);
                    if (boss.frame % 680 == 0 || boss.frame % 680 == 340)
                        boss.angle = 1.5 * PI;
                    if (boss.frame % 680 >= 0 && boss.frame % 680 < 280) {
                        boss.angle += PI / 60.;
                        shootFan(boss.frame, 180, 1, 1, 1, 72, 2, frameCounter % 7, boss.x, boss.y,
                                 boss.angle, 2 * PI, 1.1, 12.8);
                    }
                    if (boss.frame % 680 >= 340 && boss.frame % 680 < 620) {
                        boss.angle -= PI / 60.;
                        shootFan(boss.frame, 180, 1, 1, 1, 72, 2, frameCounter % 7, boss.x, boss.y,
                                 boss.angle, 2 * PI, 1.1, 12.8);
                    }
                    shootFan(boss.frame, 280, 55, 1, 5, 3, 0, frameCounter % 7, boss.x, boss.y,
                             atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 0.7, 0.75);
                    break;
                case 6:
                    bossRoam(60);
                    shootFan(boss.frame, 120, 64, 43, 4, 1, 1, frameCounter % 7, boss.x, boss.y, .4 * PI,
                             2 * PI, 4.8, 0.);
                    shootFan(boss.frame, 152, 64, 44, 4, 1, 1, frameCounter % 7, boss.x, boss.y, .6 * PI,
                             2 * PI, 4.8, 0.);
                    break;
                case 5:
                    bossRoam(100);
                    for (i = 0; 9 > i; ++i) {
                        shootFan(boss.frame, 110, 120, 1, 5, 5, 0, frameCounter % 7, boss.x - 96. + i * 24,
                                 boss.y, atan2(runData.y - boss.y, runData.x - boss.x), 1.35 * PI, 1.1, 5.2);
                        shootFan(boss.frame, 170, 120, 1, 5, 5, 0, frameCounter % 7, boss.x,
                                 boss.y - 96. + i * 24, atan2(runData.y - boss.y, runData.x - boss.x),
                                 1.35 * PI, 1.1, 5.2);
                    }
                    break;
                case 4:
                    for (i = 0; 4 > i; ++i) {
                        for (j = 0; 2 > j; ++j) {
                            boss.satelliteX[0] = boss.x + i * 64 - i * j * 128;
                            boss.satelliteY[0] = boss.y + 100. - i * 64;
                            sweepLaser(
                                boss.frame, 100, 120, 1, 0, boss.frame > 200 ? 10 : 1, 11 + i * 3, 2,
                                frameCounter % 7, boss.satelliteX[0], boss.satelliteY[0],
                                atan2(runData.y - (boss.satelliteY[0]), runData.x - (boss.satelliteX[0])),
                                .66 * PI + i * (.11 * PI), 4.5, 108.0, 12.0);
                        }
                    }
                    break;
                case 3:
                    bossRoam(80);
                    if (boss.frame == 0)
                        boss.angle = 0.;
                    if (boss.frame >= 100)
                        boss.angle += .09 * PI;
                    shootFan(boss.frame, 100, 1, 1, 13, 1, 0, frameCounter % 7, boss.x, boss.y,
                             cos(boss.angle), 2 * PI, 2.4 + boss.angle / 180., 0.);
                    break;
                case 2:
                    if (boss.frame == 0) {
                        reversed = 1;
                        if (runData.power < 999)
                            runData.power = 999;
                    }
                    if (boss.hp > 30000 && boss.frame < 3600)
                        shootFan(boss.frame, 100, 50, 46, 12, 2, 0, frameCounter % 7,
                                 boss.x - 90. + randomFloat(180.), boss.y - 45. + randomFloat(90.),
                                 randomFloat(2.) * PI, 2 * PI, 1.7, 2.4);
                    else
                        shootFan(boss.frame, 100, 30, 46, 18, 2, 0, frameCounter % 7,
                                 boss.x - 90. + randomFloat(180.), boss.y - 45. + randomFloat(90.),
                                 randomFloat(2.) * PI, 2 * PI, 1.8, 2.6);
                    break;
                case 1:
                    if (boss.frame == 0)
                        boss.satelliteX[2] = 36.;
                    if (boss.frame > 252 && (boss.frame - 252) % 60 == 0 && boss.satelliteX[2] > 8.)
                        boss.satelliteX[2] -= 1.;
                    if (boss.frame >= 128) {
                        boss.satelliteX[0] = boss.x - 64. + randomFloat(128.);
                        boss.satelliteY[0] = boss.y - 32. + randomFloat(64.);
                        boss.angle = randomFloat(2.) * PI;
                    }
                    for (i = 0; 2 > i; ++i) {
                        shootFan(boss.frame, 128, 0, 1, 40, 1, i, frameCounter % 7, boss.x, boss.y,
                                 boss.angle, 2 * PI, 8.6, 0.);
                    }
                    for (i = 0; 2 > i; ++i) {
                        for (j = 0; 2 > j; ++j) {
                            shootFan(boss.frame, 252, int(boss.satelliteX[2]), 1, 20, 1, j, frameCounter % 7,
                                     boss.satelliteX[0], boss.satelliteY[0], boss.angle, 2 * PI, 4.3, 0.0);
                        }
                        boss.satelliteX[0] += (224. - boss.satelliteX[0]) * 2.;
                        boss.angle = randomFloat(2.) * PI;
                    }
                    for (i = 0; 41 > i; ++i) {
                        for (j = 0; 2 > j; ++j) {
                            sweepLaser(boss.frame, 128 + i, 24, 0, 0, 4, 1, 1, frameCounter % 7,
                                       j == 0 ? -16 : 464, 10 + i * 12, j * PI, 0.0, 0.0,
                                       (80 - int(boss.satelliteX[2])) * 3, 40.0);
                        }
                    }
                    break;
            }
            break;
        case 16:
            switch (boss.phase) {
                case 12:
                    sweepLaser(boss.frame, 1, 0, 1, 0, 5, 1600, 1, 2, boss.x, boss.y,
                               atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 6.7, 1200.0, 1.0);
                    for (i = 0; 3 > i; ++i) {
                        sweepLaser(boss.frame, 1 + i * 7, 0, 1, i * 7, 1, 67 + i * 31, 1, 2, boss.x, boss.y,
                                   atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 6.7 + i * 1.67,
                                   200 - i * 50, 9 - i * 3);
                    }
                    for (i = 0; 67 > i; ++i) {
                        sweepLaser(boss.frame, 150 + i, 120, 1, 0, 1, 3 + i / 3, 1, 2, boss.x, boss.y,
                                   atan2(runData.y - boss.y, runData.x - boss.x),
                                   .32 * PI - i * (.32 * PI / 67.), 3.2 + i * .167, 150.0, 12 - i / 7);
                    }
                    if (boss.frame >= 110 && (boss.frame - 110) % 120 < 60)
                        sweepLaser(boss.frame, 130, 1, 1, 0, 13, 1, 1, frameCounter % 7, boss.x, boss.y,
                                   atan2(runData.y - boss.y, runData.x - boss.x), 0.0, 0.0, 560.0, 1.0);
                    if (boss.frame == 0) {
                        boss.satelliteX[0] = 0.;
                        boss.satelliteY[0] = 0.;
                        boss.satelliteX[1] = 0.;
                        boss.satelliteX[2] = PI;
                    }
                    boss.satelliteX[1] += .2018448 * PI;
                    boss.satelliteX[2] -= .2018448 * PI;
                    if ((boss.frame - 180) % 2 == 0) {
                        boss.satelliteX[0] = boss.x + cos(boss.satelliteX[1]) * 50.;
                        boss.satelliteY[0] = boss.y + sin(boss.satelliteX[1]) * 50.;
                    }
                    for (i = 0; 2 > i; ++i) {
                        sweepLaser(boss.frame, 180, 6, 1, 0, 1, 2, 1, 2, boss.satelliteX[0],
                                   boss.satelliteY[0], boss.satelliteX[i + 1] + PI, .67 * PI, 3.8, 67.0, 8.0);
                    }
                    break;
                case 11:
                    bossRoam(67);
                    for (i = 0; 32 > i; ++i) {
                        shootFan(boss.frame, 70 + i, 768, 49, 1, 1, 2, 0, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x) - 1.32 * PI + i * (.03 * PI),
                                 0.0, 3.2 + i * .1, 0.);
                        shootFan(boss.frame, 198 + i, 768, 49, 1, 1, 2, 2, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x) + 1.32 * PI - i * (.03 * PI),
                                 0.0, 3.2 + i * .1, 0.);
                        shootFan(boss.frame, 326 + i, 768, 49, 1, 1, 2, 4, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x) - 1.32 * PI + i * (.03 * PI),
                                 0.0, 3.2 + i * .1, 0.);
                        shootFan(boss.frame, 454 + i, 768, 49, 1, 1, 2, 0, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x) + 1.32 * PI - i * (.02 * PI),
                                 0.0, 3.2 + i * .1, 0.);
                        shootFan(boss.frame, 582 + i, 768, 49, 1, 1, 2, 2, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x) - 1.32 * PI + i * (.02 * PI),
                                 0.0, 3.2 + i * .1, 0.);
                        shootFan(boss.frame, 710 + i, 768, 49, 1, 1, 2, 4, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x) + 1.32 * PI - i * (.02 * PI),
                                 0.0, 3.2 + i * .1, 0.);
                    }
                    break;
                case 10:
                    moveBossTo(60, 30, 224., 240.);
                    if (boss.frame == 0) {
                        boss.satelliteX[0] = 0.;
                        boss.satelliteY[0] = 0.;
                        for (i = 0; 7 > i; ++i)
                            boss.satellite[i + 1] = 1;
                        boss.satelliteX[10] = 48.;
                    }
                    boss.satelliteX[1] = boss.x + sin(boss.satelliteY[0]) * boss.satelliteX[0];
                    boss.satelliteY[1] = boss.y + cos(boss.satelliteY[0]) * boss.satelliteX[0];
                    if (boss.frame >= 100) {
                        sweepLaser(boss.frame, 100, 1, 1, 30, 1, 1, 2, frameCounter % 7, boss.satelliteX[1],
                                   boss.satelliteY[1],
                                   atan2(runData.y - (boss.satelliteY[1]), runData.x - (boss.satelliteX[1])),
                                   0.0, 4.5, 67.0, 6.0);
                        boss.satelliteX[0] += .125;
                        boss.satelliteY[0] -= 9.;
                        if (boss.satelliteX[0] > 150.)
                            boss.satelliteX[0] = 150.;
                        else if (boss.satelliteX[0] < 50.)
                            boss.satelliteX[0] += .25;
                    }
                    for (i = 0; 2 > i; ++i) {
                        shootFan(boss.frame, 321, int(boss.satelliteX[10]), i + 32,
                                 6 + (boss.satelliteX[10] <= 32. ? 2 : 0), 1, 1, 2, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 3.2, 0.);
                    }
                    if (boss.frame > 321 && (boss.frame - 321) % int(boss.satelliteX[10]) == 0)
                        boss.satelliteX[10] -= 1.;
                    if (boss.satelliteX[10] < 32.)
                        boss.satelliteX[10] += 7.;
                    for (i = 0; 7 > i; ++i) {
                        boss.satelliteX[i + 1] = boss.x + sin(boss.satelliteY[0] - i * 9 - boss.frame % 7) *
                                                              (boss.satelliteX[0] + i * .125);
                        boss.satelliteY[i + 1] = boss.y + cos(boss.satelliteY[0] - i * 9 - boss.frame % 7) *
                                                              (boss.satelliteX[0] + i * .125);
                    }
                    break;
                case 9:
                    bossRoam(32);
                    boss.satelliteX[0] = (runData.x - 32.) / 384. * 7.;
                    m = int(boss.satelliteX[0]);
                    for (i = 0; 7 > i; ++i) {
                        shootFan(boss.frame, 90, 12, 1, 3, 1, 1, m, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x) - .6 * PI + i * (.2 * PI),
                                 .3 * PI, 4.8, 0.);
                    }
                    for (i = 0; 3 > i; ++i) {
                        for (j = 0; 5 > j; ++j) {
                            shootFan(boss.frame, 230 + j * 6, 110, 52, 1 + j, 1, 2, frameCounter % 7, boss.x,
                                     boss.y,
                                     atan2(runData.y - boss.y, runData.x - boss.x) - .3 * PI + i * (.3 * PI),
                                     j * (.04 * PI), 12.8, 0.);
                        }
                        for (j = 0; 4 > j; ++j) {
                            shootFan(boss.frame, 260 + j * 6, 110, 52, 4 - j, 1, 2, frameCounter % 7, boss.x,
                                     boss.y,
                                     atan2(runData.y - boss.y, runData.x - boss.x) - .3 * PI + i * (.3 * PI),
                                     .12 * PI - j * (.04 * PI), 12.8, 0.);
                        }
                    }
                    break;
                case 8:
                    bossRoam(67);
                    if (boss.frame == 0)
                        boss.angle = 0.;
                    if ((boss.frame - 99) % 88 == 0)
                        boss.angle = atan2(runData.y - boss.y, runData.x - boss.x);
                    for (i = 0; 21 > i; ++i) {
                        sweepLaser(boss.frame, 99 + i, 88, 0, 0, 14, 2 + i / 20 * 19, 1, 2, boss.x, boss.y,
                                   boss.angle, i * (.1 * PI), 4.8, 67.0, 8.0);
                        shootFan(boss.frame, 102 + i, 88, 1, 2 + i / 20 * 19, 1, 1 + i / 20, 0, boss.x,
                                 boss.y, boss.angle, i * (.1 * PI), 4.8, 0.);
                    }
                    break;
                case 7:
                    if (boss.frame == 0) {
                        boss.satelliteX[7] = 0.;
                        boss.satelliteX[6] = .75 * PI;
                        boss.satelliteY[6] = .75 * PI;
                    }
                    boss.satelliteX[6] += .004 * PI;
                    boss.satelliteY[6] -= .004 * PI;
                    for (i = 0; 3 > i; ++i) {
                        boss.satelliteX[i] = boss.x + cos(boss.satelliteX[8] + PI / 2) * (20 - i * 20);
                        boss.satelliteY[i] = boss.y + sin(boss.satelliteX[8] + PI / 2) * (20 - i * 20);
                        shootFan(boss.frame, 200 + i * 7, 80, 55, 7, 1, 1, i * 2, boss.x, boss.y,
                                 boss.satelliteX[6], 2 * PI, 5.0, 0.);
                        shootFan(boss.frame, 240 + i * 7, 80, 54, 7, 1, 1, i * 2, boss.x, boss.y,
                                 boss.satelliteY[6], 2 * PI, 5.0, 0.);
                    }
                    if ((boss.frame - 80) % 300 >= 100) {
                        if ((boss.frame - 80) % 300 < 220) {
                            for (i = 0; 3 > i; ++i) {
                                sweepLaser(boss.frame, 80 + i * 3, 1, 1, 0, 1, 1, 1, frameCounter % 7,
                                           boss.satelliteX[i], boss.satelliteY[i], boss.satelliteX[8], 0.0,
                                           24.0, 120 + (boss.frame - 80) % 300 * 3, 67.0);
                            }
                            if ((boss.frame - 80) % 300 >= 130) {
                                boss.angle = atan2(runData.y - boss.y, runData.x - boss.x);
                                if (boss.angle < 0.)
                                    boss.angle += 2 * PI;
                                if (boss.satelliteX[8] < 0.)
                                    boss.satelliteX[8] += 2 * PI;
                                if (boss.angle > boss.satelliteX[8] + PI && boss.satelliteX[8] < PI / 2)
                                    boss.angle -= 2 * PI;
                                if (boss.angle < boss.satelliteX[8] - PI && boss.satelliteX[8] > 1.5 * PI)
                                    boss.satelliteX[8] -= 2 * PI;
                                boss.satelliteY[8] +=
                                    (boss.satelliteX[7] + .00003 * PI) *
                                    (fmod(boss.angle, 2 * PI) > fmod(boss.satelliteX[8], 2 * PI) ? 1 : -1);
                                boss.satelliteX[8] += boss.satelliteY[8];
                            }
                        }
                    } else {
                        if ((boss.frame - 80) % 300 == 0) {
                            boss.satelliteX[7] += .000015 * PI;
                            goto lockAngle;
                        }
                        if ((boss.frame - 80) % 300 >= 0 && (boss.frame - 80) % 300 < 67) {
                        lockAngle:
                            boss.satelliteY[8] = 0.;
                            boss.satelliteX[8] = atan2(runData.y - boss.y, runData.x - boss.x);
                        }
                        for (i = 0; 3 > i; ++i) {
                            sweepLaser(boss.frame, 80, 1, 0, 2, 13, 1, 1, frameCounter % 7,
                                       boss.satelliteX[i], boss.satelliteY[i], boss.satelliteX[8], 0.0, 0.0,
                                       640.0, 1.0);
                        }
                    }
                    if (unsigned((boss.frame - 80) % 300 - 230) <= 19u)
                        moveBossTo(boss.frame, 30, runData.x, runData.y);
                    break;
                case 6:
                    if (boss.frame == 1)
                        boss.flag = 1;
                    if (boss.frame == 0) {
                        boss.satelliteX[1] = .8 * PI;
                        boss.satelliteX[2] = .9 * PI;
                        boss.satelliteX[3] = .2 * PI;
                        boss.satelliteY[1] = PI / 2;
                        boss.satelliteY[2] = PI / 2;
                    }
                    if (boss.frame >= 100) {
                        boss.satelliteX[1] += .01625 * PI;
                        boss.satelliteX[2] -= .0086 * PI;
                        boss.satelliteX[3] += .00355 * PI;
                        boss.satelliteY[1] += .672816 * PI;
                        boss.satelliteY[2] -= .672816 * PI;
                    }
                    for (k = 0; 3 > k; ++k) {
                        for (i = 0; 3 > i; ++i) {
                            boss.satelliteX[0] =
                                boss.x + cos(boss.satelliteX[i + 1] + i * (2 * PI / 3) + k * (2 * PI / 3)) *
                                             (108 + i * 108);
                            boss.satelliteY[0] =
                                boss.y + sin(boss.satelliteX[i + 1] + i * (2 * PI / 3) + k * (2 * PI / 3)) *
                                             (108 + i * 108);
                            for (j = 0; 16 > j; ++j) {
                                sweepLaser(boss.frame, 100, 2, 0, 0, 15, 1, 1, 0, boss.satelliteX[0],
                                           boss.satelliteY[0], boss.satelliteX[i + 1] + j * (.125 * PI), 0.0,
                                           0.0, 67.0, 28.0);
                            }
                        }
                    }
                    for (i = 0; 2 > i; ++i) {
                        shootFan(boss.frame, 200 + i * 5, 10, 56, 15, 1, 0, 1, boss.x, boss.y,
                                 boss.satelliteY[i + 1], 2 * PI, 1. + boss.frame / 720., 0.);
                    }
                    break;
                case 5:
                    bossRoam(67);
                    if (boss.frame == 1)
                        boss.flag = 1;
                    if (boss.frame == 0) {
                        boss.satelliteX[0] = 7.;
                        boss.satelliteY[0] = 54.;
                        boss.satelliteX[1] = 6.;
                        boss.satelliteY[1] = 64.;
                    }
                    for (j = 0; 2 > j; ++j) {
                        for (i = 0; i < int(boss.satelliteX[j]); ++i) {
                            shootFan(boss.frame, 110 + i * 3, 55, 60, 1, 1, 2, j % 2 * 4,
                                     32 + int(boss.satelliteY[j]) / 2 + i * int(boss.satelliteY[j]),
                                     j % 2 == 0 ? 32 : 448, PI / 2 + j % 2 * PI, 0.0, 0.0, 0.0);
                        }
                        shootFan(boss.frame, 255 + j * 5, 125, 60, 5, 1, 2, 2, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 2. - j * 1.25, 0.);
                        if (runData.x < 96. || runData.x > 352.)
                            shootFan(boss.frame, 345 + j * 5, 85, 60, 5, 1, 2, 2, boss.x, boss.y,
                                     atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 2.25 - j * 1.25,
                                     0.);
                    }
                    break;
                case 4:
                    bossRoam(32);
                    for (i = 0; 3 > i; ++i) {
                        shootFan(boss.frame, 95 + i * 3, 95, 59, 31 + i * 2, 1, 1, 2, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, (i + 1) * 6.7 - .7,
                                 0.);
                    }
                    for (i = 0; 2 > i; ++i) {
                        shootFan(boss.frame, 190 + i * 15, 30, 1, 6 + i, 1, 2, i * 4, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 8.0, 0.);
                    }
                    break;
                case 3:
                    bossRoam(67);
                    if (boss.frame == 0) {
                        boss.satelliteX[0] = 1.75 * PI;
                        boss.satelliteY[0] = 1.25 * PI;
                    }
                    if (boss.frame >= 100 && (boss.frame - 100) % 210 <= 136) {
                        boss.satelliteX[0] += .04672816 * PI;
                        boss.satelliteY[0] -= .04672816 * PI;
                        for (i = 0; 3 > i; ++i) {
                            for (j = 0; 3 > j; ++j) {
                                sweepLaser(boss.frame, 100 + i, 3, 0, 0, 16, 2, 2, j * 2, boss.x, boss.y,
                                           boss.satelliteX[0] + i * (2 * PI / 3), 2 * PI / 3, 26.5, 67.0,
                                           8.0);
                                sweepLaser(boss.frame, 100 + i, 3, 0, 0, 16, 2, 2, j * 2, boss.x, boss.y,
                                           boss.satelliteY[0] + i * (2 * PI / 3), 2 * PI / 3, 26.5, 67.0,
                                           8.0);
                            }
                        }
                    }
                    if ((boss.frame - 242) % 210 == 0)
                        boss.angle = atan2(runData.y - boss.y, runData.x - boss.x);
                    for (i = 0; 5 > i; ++i) {
                        shootFan(boss.frame, 242 + i * 6, 420, 57, 15, 1, 2, 3, boss.x, boss.y,
                                 boss.angle + i * (.1 * PI), 2 * PI, 16.8, 0.);
                        shootFan(boss.frame, 452 + i * 6, 420, 57, 15, 1, 2, 3, boss.x, boss.y,
                                 boss.angle - i * (.1 * PI), 2 * PI, 16.8, 0.);
                    }
                    break;
                case 2:
                    if (boss.frame == 0)
                        boss.hp /= 150;
                    if (boss.frame == 1) {
                        boss.flag = 1;
                        boss.satelliteX[0] = 416.;
                        boss.satelliteY[0] = 460.;
                        boss.satelliteX[1] = 32.;
                        boss.satelliteY[1] = 20.;
                        boss.angle = PI;
                    }
                    if (boss.frame > 85)
                        moveBossTo(boss.frame, 30, runData.x, runData.y);
                    if (boss.frame % 25 == 0)
                        spawnEffect(15, 1, boss.x, boss.y);
                    if (boss.frame >= 2235) {
                        for (i = 0; 2 > i; ++i) {
                            if (boss.satelliteY[i] == 16.) {
                                boss.satelliteX[i] += 4.;
                                boss.angle = PI / 2;
                            }
                            if (boss.satelliteX[i] == 416.) {
                                boss.satelliteY[i] += 4.;
                                boss.angle = PI;
                            }
                            if (boss.satelliteY[i] == 464.) {
                                boss.satelliteX[i] -= 4.;
                                boss.angle = 1.5 * PI;
                            }
                            if (boss.satelliteX[i] == 32.) {
                                boss.satelliteY[i] -= 4.;
                                boss.angle = 0.;
                            }
                        }
                    }
                    for (i = 0; 3 > i; ++i) {
                        if (boss.frame < 840)
                            shootFan(boss.frame, 85 + i * 8, 24, 58, 1, 1, 1, i * 2, 32 + GetRand(384), 8.0,
                                     0.47 * PI + randomFloat(0.06) * PI, 0.0, 0.0, 0.0);
                        else if (boss.frame < 1320)
                            shootFan(boss.frame, 85 + i * 7, 21, 58, 1, 1, 1, i * 2, 32 + GetRand(384), 8.0,
                                     0.46 * PI + randomFloat(0.08) * PI, 0.0, 0.0, 0.0);
                        else if (boss.frame < 1800)
                            shootFan(boss.frame, 85 + i * 6, 18, 58, 1, 1, 1, i * 2, 32 + GetRand(384), 8.0,
                                     0.45 * PI + randomFloat(0.1) * PI, 0.0, 0.0, 0.0);
                        else if (boss.frame < 2160)
                            shootFan(boss.frame, 85 + i * 5, 15, 58, 1, 1, 1, i * 2, 32 + GetRand(384), 8.0,
                                     0.45 * PI + randomFloat(0.1) * PI, 0.0, 0.0, 0.0);
                        shootFan(boss.frame, 2235 + i * 13, 39, 58, 1, 1, 1, i * 2, boss.satelliteX[0],
                                 boss.satelliteY[0],
                                 atan2(runData.y - (boss.satelliteY[0]), runData.x - (boss.satelliteX[0])),
                                 0.0, 0.0, 0.0);
                        shootFan(boss.frame, 2835 + i * 13, 39, 58, 1, 1, 1, i * 2, boss.satelliteX[1],
                                 boss.satelliteY[1],
                                 atan2(runData.y - (boss.satelliteY[1]), runData.x - (boss.satelliteX[1])),
                                 0.0, 0.0, 0.0);
                        shootFan(boss.frame, 3435 + i * 11, 33, 58, 1, 1, 1, i * 2, 32 + GetRand(384), 8.0,
                                 0.44 * PI + randomFloat(0.12) * PI, 0.0, 0.0, 0.0);
                    }
                    if (boss.frame >= 4074)
                        boss.hp = -1;
                    break;
                case 1:
                    if (boss.frame == 1)
                        boss.flag = 1;
                    if (boss.frame == 0) {
                        boss.angle = 0.;
                        for (i = 0; 4 > i; ++i) {
                            boss.satelliteX[i] = 1.5 * PI;
                            boss.satelliteY[i] = -1.;
                        }
                        boss.satelliteX[0] = 0.;
                        boss.satelliteY[8] = 67.;
                        boss.satelliteY[7] = 2 * PI / 67;
                        boss.satelliteY[6] = -1.;
                    }
                    if (boss.angle == 0.) {
                        moveBossTo(60, 30, 224., 173.);
                        if (bombTimer) {
                            boss.hp += 32;
                            if (boss.maxHP < boss.hp)
                                boss.hp = boss.maxHP;
                        }
                        if (boss.frame >= 120) {
                            for (i = 0; 2 > i; ++i) {
                                boss.satelliteX[2 * i] -= boss.satelliteY[7];
                                boss.satelliteX[2 * i + 1] += boss.satelliteY[7];
                            }
                            for (i = 0; 4 > i; ++i) {
                                if ((boss.frame - int(boss.satelliteY[8]) / 4 * i - 120) %
                                        int(boss.satelliteY[8]) ==
                                    0) {
                                    boss.satelliteX[i] = 1.5 * PI;
                                    boss.satelliteY[i] += 1.;
                                }
                                for (j = 0; j < int(boss.satelliteY[8]); ++j) {
                                    shootFan(boss.frame, 120 + int(boss.satelliteY[8]) / 4 * i + j,
                                             int(boss.satelliteY[8]), 61 + i % 2, 1, 1, 0,
                                             (int(boss.satelliteY[i]) + i) % 7, boss.x, boss.y,
                                             boss.satelliteX[i], 0.0, 21.48473647, 0.);
                                }
                            }
                            if (boss.frame >= 300 && (boss.frame - 300) % 60 == 0)
                                boss.satelliteY[6] += 2.;
                            for (i = 0; 2 > i; ++i) {
                                shootFan(boss.frame, 300 + i * 30, 60, 54 + i, 9, 1, 2,
                                         (int(boss.satelliteY[6]) + i) % 7, boss.x, boss.y,
                                         atan2(runData.y - boss.y, runData.x - boss.x), 2 * PI, 3.21369, 0.);
                            }
                        }
                        if (boss.maxHP - boss.hp >= 48000) {
                            boss.flag = 0;
                            eraseBullets[1] = 1;
                            eraseLasers[1] = 1;
                            boss.angle += 1.;
                            boss.satelliteX[8] = boss.frame;
                        }
                    } else if (boss.angle == 1.) {
                        moveBossTo(int(boss.satelliteX[8]) + 1, 30, 224., 112.);
                        if (boss.frame == boss.satelliteX[8] + 1.) {
                            boss.flag = 1;
                            for (i = 0; 4 > i; ++i) {
                                boss.satelliteX[i] = 1.5 * PI;
                                boss.satelliteY[i] = 0.;
                                boss.satelliteX[i + 4] = .65 * PI;
                                boss.satelliteY[i + 4] = 0.;
                            }
                            boss.satelliteY[8] = 0.;
                            boss.satelliteX[9] = .67 * PI;
                            boss.satelliteY[9] = 1.93 * PI;
                            boss.satelliteX[11] = 0.;
                        }
                        if (boss.frame >= int(boss.satelliteX[8]) + 150 &&
                            boss.frame < int(boss.satelliteX[8]) + 239) {
                            boss.satelliteX[0] -= .0105 * PI;
                            boss.satelliteX[1] -= .0095 * PI;
                            boss.satelliteX[2] += .0105 * PI;
                            boss.satelliteX[3] += .0095 * PI;
                        } else if (boss.frame >= int(boss.satelliteX[8]) + 239) {
                            for (i = 0; 2 > i; ++i) {
                                if (boss.satelliteY[i] == 0.)
                                    boss.satelliteX[i] -= (.009 - i * .002) * PI;
                                else
                                    boss.satelliteX[i] += (.004 - i * .001) * PI;
                                if (boss.satelliteX[i] < .65 * PI)
                                    boss.satelliteY[i] = 1.;
                                else if (boss.satelliteX[i] > 1.15 * PI)
                                    boss.satelliteY[i] = 0.;
                                if (boss.satelliteY[i + 2] == 0.)
                                    boss.satelliteX[i + 2] += (.009 - i * .002) * PI;
                                else
                                    boss.satelliteX[i + 2] -= (.004 - i * .001) * PI;
                                if (boss.satelliteX[i + 2] > 2.35 * PI)
                                    boss.satelliteY[i + 2] = 1.;
                                else if (boss.satelliteX[i + 2] < 1.85 * PI)
                                    boss.satelliteY[i + 2] = 0.;
                            }
                        }
                        for (i = 0; 4 > i; ++i) {
                            sweepLaser(boss.frame, int(boss.satelliteX[8]) + 90, 1, 0, 0, 1, 3, 1,
                                       frameCounter % 7, boss.x - 4. + randomFloat(8.),
                                       boss.y - 4. + randomFloat(8.), boss.satelliteX[i], .067 * PI, 10.5,
                                       132.0, 36.0);
                        }
                        if ((boss.frame - int(boss.satelliteX[8]) - 320) % 90 == 0)
                            boss.satelliteY[8] = atan2(runData.y - boss.y, runData.x - boss.x) - .015 * PI;
                        if ((boss.frame - int(boss.satelliteX[8]) - 365) % 90 == 0)
                            boss.satelliteY[8] = atan2(runData.y - boss.y, runData.x - boss.x) + .015 * PI;
                        for (i = 0; 9 > i; ++i) {
                            shootFan(boss.frame, int(boss.satelliteX[8]) + 320 + i * 4, 90, 57, 9, 1, 1, 2,
                                     boss.x, boss.y, boss.satelliteY[8] + i * (.0085 * PI), 2 * PI,
                                     16.8 + boss.satelliteX[11], 0.);
                            shootFan(boss.frame, int(boss.satelliteX[8]) + 365 + i * 4, 90, 57, 9, 1, 1, 2,
                                     boss.x, boss.y, boss.satelliteY[8] - i * (.0085 * PI), 2 * PI,
                                     16.8 + boss.satelliteX[11], 0.);
                        }
                        for (j = 0; 4 > j; ++j) {
                            if ((boss.frame - int(boss.satelliteX[8]) - 560 - j * 2) % 16 == 0)
                                boss.satelliteX[9] += 0.321 * PI;
                            for (i = 0; 3 > i; ++i) {
                                shootFan(boss.frame, int(boss.satelliteX[8]) + 560 + j * 2, 16, 57, 1, 1, 1,
                                         0, boss.x + cos(boss.satelliteX[9] + i * (2 * PI / 3)) * 67.,
                                         boss.y + sin(boss.satelliteX[9] + i * (2 * PI / 3)) * 67.,
                                         boss.satelliteX[9] + 0.67 * PI + i * (2 * PI / 3), 0.0,
                                         16.8 + boss.satelliteX[11], 0.0);
                            }
                        }
                        for (j = 0; 6 > j; ++j) {
                            if ((boss.frame - int(boss.satelliteX[8]) - 920 - j * 2) % 24 == 0)
                                boss.satelliteY[9] -= 0.193 * PI;
                            for (i = 0; 5 > i; ++i) {
                                shootFan(boss.frame, int(boss.satelliteX[8]) + 920 + j * 2, 24, 57, 1, 1, 1,
                                         4, boss.x + cos(boss.satelliteY[9] + i * (.4 * PI)) * 99.,
                                         boss.y + sin(boss.satelliteY[9] + i * (.4 * PI)) * 99.,
                                         boss.satelliteY[9] - 0.67 * PI + i * (.4 * PI), 0.0,
                                         16.8 + boss.satelliteX[11], 0.0);
                            }
                        }
                        if (boss.maxHP - boss.hp >= 127000) {
                            boss.satelliteX[11] += .0128;
                            if (boss.satelliteX[11] >= 193.)
                                boss.satelliteX[11] = 193.;
                            if (runData.y <= boss.x + 67.)
                                for (i = 0; 32 > i; ++i) {
                                    sweepLaser(boss.frame, int(boss.satelliteX[8]), 1, 0, 1, 1, 1, 1, 0,
                                               boss.x, boss.y, randomFloat(2.) * PI, 0.0, 32.1, 128.0, 12.0);
                                }
                        }
                        if (boss.frame >= 6000) {
                            if ((boss.frame - int(boss.satelliteX[8]) - 1640) % 120 == 0)
                                boss.satelliteX[10] =
                                    atan2(runData.y - (boss.y - 16.), runData.x - (boss.x - 134.));
                            if ((boss.frame - int(boss.satelliteX[8]) - 1700) % 120 == 0)
                                boss.satelliteY[10] =
                                    atan2(runData.y - (boss.y - 16.), runData.x - (boss.x + 134.));
                            for (j = 0; 16 > j; ++j) {
                                sweepLaser(boss.frame, int(boss.satelliteX[8]) + 1640 + j * 3, 120, 0, 60, 17,
                                           1, 1, (j + 1) % 3 * 2, boss.x - 134., boss.y - 16.,
                                           boss.satelliteX[10] - .75 * PI + j * (.09375 * PI), 0.0, 0.0,
                                           600.0, 36.0);
                                sweepLaser(boss.frame, int(boss.satelliteX[8]) + 1700 + j * 3, 120, 0, 60, 17,
                                           1, 1, (j + 1) % 3 * 2, boss.x + 134., boss.y - 16.,
                                           boss.satelliteY[10] + .75 * PI - j * (.09375 * PI), 0.0, 0.0,
                                           600.0, 36.0);
                            }
                        }
                    }
                    break;
            }
            break;
        case 17:
            switch (boss.phase) {
                case 1:
                    if (boss.frame == 1) {
                        boss.flag = 1;
                        for (i = 0; 4 > i; ++i) {
                            boss.satelliteX[i] = 1.5 * PI;
                            boss.satelliteY[i] = 0.;
                            boss.satelliteX[i + 4] = .65 * PI;
                            boss.satelliteY[i + 4] = 0.;
                        }
                        boss.satelliteY[8] = 0.;
                        boss.satelliteX[9] = .67 * PI;
                        boss.satelliteY[9] = 1.93 * PI;
                        boss.satelliteX[11] = 0.;
                    }
                    if (boss.frame == 0) {
                        for (i = 0; 5 > i; ++i)
                            extends[i] = 1;
                        runData.lives = 0;
                        runData.bombs = 0;
                        bombTimer = 0;
                        immunity = 0;
                    }
                    if (boss.frame >= 150 && boss.frame < 239) {
                        boss.satelliteX[0] -= .0105 * PI;
                        boss.satelliteX[1] -= .0095 * PI;
                        boss.satelliteX[2] += .0105 * PI;
                        boss.satelliteX[3] += .0095 * PI;
                    } else if (boss.frame >= 239) {
                        for (i = 0; 2 > i; ++i) {
                            if (boss.satelliteY[i] == 0.)
                                boss.satelliteX[i] -= (.009 - i * .002) * PI;
                            else
                                boss.satelliteX[i] += (.004 - i * .001) * PI;
                            if (boss.satelliteX[i] < .65 * PI)
                                boss.satelliteY[i] = 1.;
                            else if (boss.satelliteX[i] > 1.15 * PI)
                                boss.satelliteY[i] = 0.;
                            if (boss.satelliteY[i + 2] == 0.)
                                boss.satelliteX[i + 2] += (.009 - i * .002) * PI;
                            else
                                boss.satelliteX[i + 2] -= (.004 - i * .001) * PI;
                            if (boss.satelliteX[i + 2] > 2.35 * PI)
                                boss.satelliteY[i + 2] = 1.;
                            else if (boss.satelliteX[i + 2] < 1.85 * PI)
                                boss.satelliteY[i + 2] = 0.;
                        }
                    }
                    for (i = 0; 4 > i; ++i) {
                        sweepLaser(boss.frame, 90, 1, 0, 0, 1, 3, 1, frameCounter % 7,
                                   boss.x - 4. + randomFloat(8.), boss.y - 4. + randomFloat(8.),
                                   boss.satelliteX[i], .067 * PI, 10.5, 132.0, 36.0);
                    }
                    if ((boss.frame - int(boss.satelliteX[8]) - 320) % 90 == 0)
                        boss.satelliteY[8] = atan2(runData.y - boss.y, runData.x - boss.x) - .015 * PI;
                    if ((boss.frame - int(boss.satelliteX[8]) - 365) % 90 == 0)
                        boss.satelliteY[8] = atan2(runData.y - boss.y, runData.x - boss.x) + .015 * PI;
                    for (i = 0; 9 > i; ++i) {
                        shootFan(boss.frame, int(boss.satelliteX[8]) + 320 + i * 4, 90, 57, 9, 1, 1, 2,
                                 boss.x, boss.y, boss.satelliteY[8] + i * (.0085 * PI), 2 * PI,
                                 16.8 + boss.satelliteX[11], 0.);
                        shootFan(boss.frame, int(boss.satelliteX[8]) + 365 + i * 4, 90, 57, 9, 1, 1, 2,
                                 boss.x, boss.y, boss.satelliteY[8] - i * (.0085 * PI), 2 * PI,
                                 16.8 + boss.satelliteX[11], 0.);
                    }
                    for (j = 0; 4 > j; ++j) {
                        if ((boss.frame - int(boss.satelliteX[8]) - 560 - j * 2) % 16 == 0)
                            boss.satelliteX[9] += 0.321 * PI;
                        for (i = 0; 3 > i; ++i) {
                            shootFan(boss.frame, int(boss.satelliteX[8]) + 560 + j * 2, 16, 57, 1, 1, 1, 0,
                                     boss.x + cos(boss.satelliteX[9] + i * (2 * PI / 3)) * 67.,
                                     boss.y + sin(boss.satelliteX[9] + i * (2 * PI / 3)) * 67.,
                                     boss.satelliteX[9] + 0.67 * PI + i * (2 * PI / 3), 0.0,
                                     16.8 + boss.satelliteX[11], 0.0);
                        }
                    }
                    for (j = 0; 6 > j; ++j) {
                        if ((boss.frame - int(boss.satelliteX[8]) - 920 - j * 2) % 24 == 0)
                            boss.satelliteY[9] -= 0.193 * PI;
                        for (i = 0; 5 > i; ++i) {
                            shootFan(boss.frame, int(boss.satelliteX[8]) + 920 + j * 2, 24, 57, 1, 1, 1, 4,
                                     boss.x + cos(boss.satelliteY[9] + i * (.4 * PI)) * 99.,
                                     boss.y + sin(boss.satelliteY[9] + i * (.4 * PI)) * 99.,
                                     boss.satelliteY[9] - 0.67 * PI + i * (.4 * PI), 0.0,
                                     16.8 + boss.satelliteX[11], 0.0);
                        }
                    }
                    if (boss.maxHP - boss.hp >= 127000) {
                        boss.satelliteX[11] += .0128;
                        if (boss.satelliteX[11] >= 193.)
                            boss.satelliteX[11] = 193.;
                        if (runData.y <= boss.x + 67.)
                            for (i = 0; 32 > i; ++i) {
                                sweepLaser(boss.frame, int(boss.satelliteX[8]), 1, 0, 1, 1, 1, 1, 0, boss.x,
                                           boss.y, randomFloat(2.) * PI, 0.0, 32.1, 128.0, 12.0);
                            }
                    }
                    if (boss.frame >= 6000) {
                        if ((boss.frame - int(boss.satelliteX[8]) - 1640) % 120 == 0)
                            boss.satelliteX[10] =
                                atan2(runData.y - (boss.y - 16.), runData.x - (boss.x - 134.));
                        if ((boss.frame - int(boss.satelliteX[8]) - 1700) % 120 == 0)
                            boss.satelliteY[10] =
                                atan2(runData.y - (boss.y - 16.), runData.x - (boss.x + 134.));
                        for (j = 0; 16 > j; ++j) {
                            sweepLaser(boss.frame, int(boss.satelliteX[8]) + 1640 + j * 3, 120, 0, 60, 17, 1,
                                       1, (j + 1) % 3 * 2, boss.x - 134., boss.y - 16.,
                                       boss.satelliteX[10] - .75 * PI + j * (.09375 * PI), 0.0, 0.0, 600.0,
                                       36.0);
                            sweepLaser(boss.frame, int(boss.satelliteX[8]) + 1700 + j * 3, 120, 0, 60, 17, 1,
                                       1, (j + 1) % 3 * 2, boss.x + 134., boss.y - 16.,
                                       boss.satelliteY[10] + .75 * PI - j * (.09375 * PI), 0.0, 0.0, 600.0,
                                       36.0);
                        }
                    }
                    break;
            }
            break;
        case 99:
            switch (boss.phase) {
                case 9:
                    if (boss.frame == 0) {
                        boss.satelliteX[0] = .8 * PI;
                        boss.satelliteX[1] = 1.2 * PI;
                    }
                    boss.satelliteX[0] += .672816 * PI;
                    boss.satelliteX[1] -= .672816 * PI;
                    for (i = 0; 2 > i; ++i) {
                        if ((boss.frame - 95 + i * 45) % 90 < 45)
                            sweepLaser(boss.frame, 95 + i, 1, 1, 0, 13, 3, 1, 5, boss.x - 67. + i * 134,
                                       boss.y, boss.satelliteX[i], 2 * PI, 0.0, 600.0, 1.0);
                        else
                            sweepLaser(boss.frame, 140 + i, 1, 1, 0, 13, 3, 1, 0, boss.x - 67. + i * 134,
                                       boss.y, boss.satelliteX[i], 2 * PI, 0.0, 600.0, 10.0);
                    }
                    break;
                case 8:
                    if (boss.frame >= 200)
                        boss.satelliteY[1] = 10. + sin((boss.frame - 200.) / 60.) * 80.;
                    else
                        boss.satelliteY[1] = 10.;
                    for (i = 0; i < int(boss.satelliteY[1]); ++i) {
                        sweepLaser(boss.frame, 2, 2, 0, 15, 15, 1, 1, 0, 128.0, 456 - i * 2, 0.0, 0.0, 0.0,
                                   464.0, 32.0);
                        sweepLaser(boss.frame, 2, 2, 0, 15, 15, 1, 1, 0, 320.0, 456 - i * 2, PI, 0.0, 0.0,
                                   464.0, 32.0);
                    }
                    break;
                case 7:
                    if ((boss.frame - 321) % 270 >= 100) {
                        if ((boss.frame - 321) % 270 < 200) {
                            for (i = 0; 3 > i; ++i) {
                                sweepLaser(boss.frame, 321 + i * 3, 4, 1, 0, 1, 1, 1, frameCounter % 7,
                                           boss.satelliteX[i], boss.satelliteY[i], boss.satelliteX[8],
                                           boss.satelliteX[8], 10.0, 320.0, 32.0);
                            }
                        }
                    } else {
                        if (unsigned((boss.frame - 321) % 270 - 0) <= 66u)
                            boss.satelliteX[8] = atan2(runData.y - boss.y, runData.x - boss.x);
                        for (i = 0; 3 > i; ++i) {
                            boss.satelliteX[i] = boss.x + cos(boss.satelliteX[8] + PI / 2) * (20 - i * 20);
                            boss.satelliteY[i] = boss.y + sin(boss.satelliteX[8] + PI / 2) * (20 - i * 20);
                            sweepLaser(boss.frame, 321, 1, 0, 0, 13, 1, 1, frameCounter % 7,
                                       boss.satelliteX[i], boss.satelliteY[i], boss.satelliteX[8], 0.0, 0.0,
                                       640.0, 1.0);
                        }
                    }
                    break;
                case 6:
                    bossRoam(80);
                    if (runData.difficulty == 0) {
                        for (i = 0; 5 > i; ++i) {
                            boss.satelliteX[0] = 128 + GetRand(192);
                            boss.satelliteY[0] = 48 + GetRand(64);
                            shootFan(
                                boss.frame, 130 + i * 4, 130, 1, 17, 1, 2, frameCounter % 7,
                                boss.satelliteX[0], boss.satelliteY[0],
                                atan2(runData.y - (boss.satelliteY[0]), runData.x - (boss.satelliteX[0])),
                                2 * PI, 6.0, 0.0);
                        }
                    } else if (runData.difficulty == 1) {
                        for (i = 0; 7 > i; ++i) {
                            boss.satelliteX[0] = 128 + GetRand(192);
                            boss.satelliteY[0] = 48 + GetRand(64);
                            shootFan(
                                boss.frame, 130 + i * 3, 130, 1, 19, 1, 2, frameCounter % 7,
                                boss.satelliteX[0], boss.satelliteY[0],
                                atan2(runData.y - (boss.satelliteY[0]), runData.x - (boss.satelliteX[0])),
                                2 * PI, 6.0, 0.0);
                        }
                    } else {
                        for (i = 0; 15 > i; ++i) {
                            boss.satelliteX[0] = 128 + GetRand(192);
                            boss.satelliteY[0] = 48 + GetRand(64);
                            shootFan(
                                boss.frame, 130 + i * 2, 130, 1, 21, 1, 2, frameCounter % 7,
                                boss.satelliteX[0], boss.satelliteY[0],
                                atan2(runData.y - (boss.satelliteY[0]), runData.x - (boss.satelliteX[0])),
                                2 * PI, 6.0, 0.0);
                        }
                    }
                    for (i = 0; 4 > i; ++i) {
                        sweepLaser(boss.frame, 320, 8, 0, 60, 3, 1, 2, frameCounter % 7,
                                   i == 0   ? runData.x - 64.
                                   : i == 2 ? runData.x + 64.
                                            : runData.x,
                                   i == 1   ? runData.y - 64.
                                   : i == 3 ? runData.y + 64.
                                            : runData.y,
                                   i * (PI / 2), 0.0, 0.0, 128.0, 80.0);
                    }
                    break;
                case 5:
                    if (boss.frame == 0) {
                        boss.angle = 0.;
                        boss.satelliteX[0] = 0.;
                    }
                    if (boss.angle > .4 * PI)
                        boss.satelliteX[0] = 1.;
                    if (boss.angle < -.4 * PI)
                        boss.satelliteX[0] = 0.;
                    boss.angle += boss.satelliteX[0] == 0. ? .02 * PI : -.02 * PI;
                    if (runData.difficulty == 0) {
                        shootFan(boss.frame, 100, 4, 1, 1, 1, 1, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x) + boss.angle, 0.0, 1.8, 0.);
                        for (i = 0; 2 > i; ++i) {
                            shootFan(boss.frame, 100, 3, 28 + i, 2, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     atan2(runData.y - boss.y, runData.x - boss.x) + boss.angle - .3 * PI +
                                         i * (.6 * PI),
                                     .225 * PI, 1.3, 0.);
                        }
                    } else if (runData.difficulty == 1) {
                        shootFan(boss.frame, 100, 3, 1, 1, 1, 1, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x) + boss.angle, 0.0, 1.93, 0.);
                        for (i = 0; 2 > i; ++i) {
                            shootFan(boss.frame, 100, 2, 28 + i, 2, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     atan2(runData.y - boss.y, runData.x - boss.x) + boss.angle - .3 * PI +
                                         i * (.6 * PI),
                                     PI / 4, 1.5, 0.);
                        }
                    } else {
                        shootFan(boss.frame, 100, 3, 1, 1, 1, 1, frameCounter % 7, boss.x, boss.y,
                                 atan2(runData.y - boss.y, runData.x - boss.x) + boss.angle, 0.0, 2.06, 0.);
                        for (i = 0; 2 > i; ++i) {
                            shootFan(boss.frame, 100, 2, 28 + i, 3, 1, 0, frameCounter % 7, boss.x, boss.y,
                                     atan2(runData.y - boss.y, runData.x - boss.x) + boss.angle - .3 * PI +
                                         i * (.6 * PI),
                                     .3 * PI, 1.9, 0.);
                        }
                    }
                    break;
                case 3:
                    if (boss.frame == 0) {
                        runData.lives = 0;
                        boss.angle = 1.5 * PI;
                        extends[0] = 1;
                    }
                    if ((boss.frame - 180) % 240 < 80) {
                        boss.angle += .04 * PI;
                        sweepLaser(boss.frame, 180, 1, 0, 0, 1, 3, 0, frameCounter % 7, boss.x, boss.y,
                                   boss.angle, 2 * PI, 3.7, 60.0, 12.0);
                    } else if (unsigned((boss.frame - 180) % 240 - 120) <= 79u) {
                        boss.angle -= .04 * PI;
                        sweepLaser(boss.frame, 180, 1, 0, 0, 1, 3, 0, frameCounter % 7, boss.x, boss.y,
                                   boss.angle, 2 * PI, 3.7, 60.0, 12.0);
                    }
                    if ((boss.frame - 80) % 270 == 0) {
                        if (boss.frame > 100)
                            boss.satelliteX[8] = atan2(runData.y - boss.y, runData.x - boss.x);
                        else
                            boss.satelliteX[8] = PI / 2;
                        for (i = 0; 7 > i; ++i) {
                            boss.satelliteX[i] = boss.x + cos(boss.satelliteX[8] + PI / 2) * (90 - i * 30);
                            boss.satelliteY[i] = boss.y + sin(boss.satelliteX[8] + PI / 2) * (90 - i * 30);
                            sweepLaser(boss.frame, 80, 270, 0, 100, 7, 1, 1, frameCounter % 7,
                                       boss.satelliteX[i], boss.satelliteY[i], boss.satelliteX[8], 0.0, 0.0,
                                       640.0, 160.0);
                        }
                    } else if (unsigned((boss.frame - 80) % 270 - 100) <= 99u)
                        for (i = 0; 7 > i; ++i) {
                            sweepLaser(boss.frame, 80 + i * 3, 4, 1, 0, 1, 1, 1, frameCounter % 7,
                                       boss.satelliteX[i], boss.satelliteY[i], boss.satelliteX[8],
                                       boss.satelliteX[8], 10.0, 640.0, 160.0);
                        }
                    break;
                case 2:
                    bossRoam(100);
                    if (boss.frame == 0)
                        boss.satelliteX[0] = PI / 2;
                    if (boss.frame % 100 == 0) {
                        if (boss.frame < 200)
                            boss.angle = .2 * PI;
                        else
                            boss.angle = atan2(runData.y - boss.y, runData.x - boss.x);
                    }
                    for (i = 0; 12 > i; ++i) {
                        if (boss.frame % 100 < i * 5 + 5 && boss.frame % 100 >= i * 5)
                            sweepLaser(boss.frame, 100, 1, 1, 0, 1, 1 + i * 2, 1, 0,
                                       boss.x - 24. + GetRand(48), boss.y - 24. + GetRand(48), boss.angle,
                                       i * .0215 * PI, 8. + i * .8, 24 + i * 16, 24 + i * 16);
                    }
                    if ((boss.frame - 160) % 4 == 0)
                        boss.satelliteX[0] += .12 * PI;
                    sweepLaser(boss.frame, 160, 4, 1, 0, 1, 2, 2, frameCounter % 7, boss.x, boss.y,
                               boss.satelliteX[0], 2 * PI, 4.8, 120.0, 16.0);
                    break;
                case 1:
                    if (runData.difficulty == 0) {
                        sweepLaser(boss.frame, 100, 0, 1, 0, 2, 1, 1, frameCounter % 7, 224.0, 240.0, PI / 2,
                                   0.0, 0.0, 150.0, 30.0);
                        sweepLaser(boss.frame, 100, 0, 0, 0, 0, 1, 1, frameCounter % 7, 124.0, 360.0, 0.0,
                                   0.0, 0.0, 200.0, 40.0);
                        sweepLaser(boss.frame, 100, 0, 0, 0, 0, 1, 1, frameCounter % 7, 112.0, 90.0, PI / 2,
                                   0.0, 0.0, 300.0, 20.0);
                    } else {
                        if (boss.frame == 0)
                            boss.angle = 0.;
                        boss.angle += .01 * PI;
                        sweepLaser(boss.frame, 100, 2, 1, 0, 1, 3, 1, frameCounter % 7, 224.0, 240.0,
                                   boss.angle, 2 * PI, 5.0, 120.0, 40.0);
                    }
                    break;
            }
            break;
    }
    ++boss.frame;
    boss.pixels = int(double(boss.hp) / boss.maxHP * 312.);
    if (boss.time - boss.frame / 60 <= 99) {
        boss.units = (boss.time - boss.frame / 60 - 1) % 10;
        boss.tens = (boss.time - boss.frame / 60 - 1) / 10;
    } else {
        boss.units = 9;
        boss.tens = 9;
    }
}
