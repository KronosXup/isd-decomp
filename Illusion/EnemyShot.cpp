#include "GV.h"

int shootFan(int time, int start, int interval, int motion, int count, int layers, int kind, int color,
             double x, double y, double angle, double arc, double speed, double lastSpeed) {
    int i, j, k;
    double step = 0., gain = 0.;
    if (denseMode) {
        if (arc != 2 * PI) {
            if (arc == 0)
                arc += PI / 2;
            else
                arc *= 1.5;
        }
        if (!lastSpeed)
            lastSpeed = speed * 1.5;
        else
            lastSpeed *= 1.5;
        if (layers > 1)
            speed *= 0.75;
        count = count * 2 + 1;
        layers = layers * 2 - 1;
    }
    if (!practiceId && !boss.active) {
        if (runData.lives >= 5) {
            double rate = 1. + (runData.difficulty + 2) * 0.006 * (runData.lives - 4);
            speed *= rate;
            if (lastSpeed != 0.)
                lastSpeed *= rate;
        }
        if (runData.lives >= 9 && runData.misses == 0) {
            if (count > 1)
                count += 2;
            if (layers > 1)
                ++layers;
        }
    }
    if (time < start || eraseBullets[1])
        return 0;
    if ((interval > 0 && (time - start) % interval != 0) || (interval <= 0 && time != start))
        return 0;
    if (count > 1) {
        if (arc == 2 * PI)
            arc = arc / count * (count - 1);
        step = arc / (count - 1);
        angle -= arc * 0.5;
    }
    if (layers > 1)
        gain = (lastSpeed - speed) / (layers - 1);
    for (i = 0; i < count; i++) {
        double velocity = speed;
        for (j = 0; j < layers; ++j) {
            for (k = 0; k < 8192; ++k) {
                if (!bullets[k].active && !bullets[k].fading) {
                    bullets[k].motion = motion;
                    bullets[k].active = 1;
                    bullets[k].grazed = 0;
                    bullets[k].kind = kind;
                    bullets[k].color = color;
                    bullets[k].age = 0;
                    bullets[k].x = x;
                    bullets[k].y = y;
                    bullets[k].angle = angle;
                    bullets[k].speed = velocity;
                    bullets[k].extra = 0.;
                    bullets[k].radius = bullets[k].kind == 0 ? 3 : bullets[k].kind == 1 ? 9 : 20;
                    if (k == 8191) {
                        bulletLimitHit = 1;
                        return 0;
                    }
                    break;
                }
            }
            velocity += gain;
        }
        angle += step;
    }
    return 0;
}

void sweepLaser(int time, int start, int interval, char fixed, int delay, int motion, int count, int kind,
                int color, double x, double y, double angle, double arc, double speed, double width,
                double length) {
    double step = 0.;
    if (fixed != 1)
        fixed = 0;
    if (count > 1) {
        if (arc == 2 * PI)
            arc = arc / count * (count - 1);
        step = arc / (count - 1);
        angle -= arc * 0.5;
    }
    if (((interval > 0 && time >= start && (time - start) % interval == 0) ||
         (interval == 0 && time == start)) &&
        !eraseLasers[1]) {
        for (int i = 0; i < count; ++i) {
            for (int j = 0; j < 2048; ++j) {
                if (!lasers[j].active && !lasers[j].fading) {
                    lasers[j].active = 1;
                    lasers[j].age = 0;
                    lasers[j].delay = delay;
                    lasers[j].motion = motion;
                    lasers[j].fixed = fixed;
                    lasers[j].x = x;
                    lasers[j].y = y;
                    lasers[j].angle = angle;
                    lasers[j].speed = speed;
                    lasers[j].width = fixed == 1 ? 0. : width;
                    lasers[j].length = fixed == 1 ? length : 0.;
                    lasers[j].growth = (fixed == 1 ? width / 16. : length / 16.);
                    lasers[j].kind = kind;
                    lasers[j].color = color;
                    break;
                }
            }
            angle += step;
        }
    }
}

void enemyVolley(int enemy) {
    int j, k;
    switch (enemies[enemy].attack) {
        case 1:
            if (runData.difficulty == 0) {
                shootFan(enemies[enemy].age, 36, 48, 1, 1, 1, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         0.075, 2.8, 0.0);
            } else if (runData.difficulty == 1) {
                shootFan(enemies[enemy].age, 36, 24, 1, 2, 1, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         0.075, 3.2, 0.0);
            } else {
                shootFan(enemies[enemy].age, 36, 24, 1, 3, 3, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         0.1, 2.5, 7.5);
            }
            break;
        case 2:
            if (runData.difficulty == 0) {
                shootFan(enemies[enemy].age, 24, 54, 1, 3, 1, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         2 * PI, 2.4, 0.);
            } else if (runData.difficulty == 1) {
                shootFan(enemies[enemy].age, 24, 36, 1, 5, 1, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         2 * PI, 2.8, 0.);
            } else {
                shootFan(enemies[enemy].age, 24, 36, 1, 9, 1, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         2 * PI, 4.0, 0.);
            }
            break;
        case 3:
            if (runData.difficulty == 0) {
                shootFan(enemies[enemy].age, 4, 36, 1, 1, 1, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         0.0, 3.4, 0.0);
            } else if (runData.difficulty == 1) {
                shootFan(enemies[enemy].age, 4, 12, 1, 1, 1, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         0.0, 4.2, 0.0);
            } else {
                shootFan(enemies[enemy].age, 4, 12, 1, 1, 9, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         0.0, 1.5, 6.0);
            }
            break;
        case 4:
            if (runData.difficulty == 0) {
                shootFan(enemies[enemy].age, 3, 14, 1, 2, 1, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, PI / 2, .1 * PI + randomFloat(.1) * PI, 1.8, 0.0);
            } else if (runData.difficulty == 1) {
                shootFan(enemies[enemy].age, 3, 11, 1, 3, 1, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, PI / 2, .3 * PI + randomFloat(.2) * PI, 2.4, 0.0);
            } else {
                shootFan(enemies[enemy].age, 3, 9, 1, 4, 2, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, PI / 2, .5 * PI + randomFloat(.4) * PI, 1.8, 3.6);
            }
            break;
        case 5:
            if (runData.difficulty == 0) {
                shootFan(enemies[enemy].age, 4, 12, 1, 1, 2, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         0.0, 0.8, 1.6);
            } else if (runData.difficulty == 1) {
                shootFan(enemies[enemy].age, 4, 10, 1, 3, 1, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         .2 * PI, 1.8, 0.0);
            } else {
                shootFan(enemies[enemy].age, 4, 8, 1, 5, 2, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         .4 * PI, 1.2, 2.4);
            }
            break;
        case 6:
            if (runData.difficulty == 0) {
                shootFan(enemies[enemy].age, 24, 60, 1, 3, 1, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         1.2 * PI, 2.1, 0.0);
            } else if (runData.difficulty == 1) {
                shootFan(enemies[enemy].age, 24, 48, 1, 5, 1, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         1.2 * PI, 3.3, 0.0);
            } else {
                shootFan(enemies[enemy].age, 24, 36, 1, 7, 2, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         1.2 * PI, 3.8, 5.5);
            }
            break;
        case 7:
            if (runData.difficulty == 0) {
                for (j = 0; 3 > j; ++j) {
                    shootFan(enemies[enemy].age, 16 + 4 * j, 112, 1, 1, 1, j / 2, frameCounter % 7,
                             enemies[enemy].x, enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 0.0,
                             2.7 + 1.8 * j, 0.);
                }
            } else if (runData.difficulty == 1) {
                for (j = 0; 3 > j; ++j) {
                    shootFan(enemies[enemy].age, 12 + 4 * j, 96, 1, 3, 1, j / 2, frameCounter % 7,
                             enemies[enemy].x, enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), .27 * PI,
                             3.0 + 2.0 * j, 0.);
                }
            } else {
                for (j = 0; 3 > j; ++j) {
                    shootFan(enemies[enemy].age, 8 + 4 * j, 80, 1, 5, 1, j / 2, frameCounter % 7,
                             enemies[enemy].x, enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), .41 * PI,
                             3.3 + 2.2 * j, 0.);
                }
            }
            break;
        case 8:
            if (runData.difficulty == 0) {
                if (enemies[enemy].y < 208.)
                    shootFan(enemies[enemy].age, 36, 90, 1, 5, 9, 0, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y, PI / 2, .75 * PI, 0.7, 4.4);
                if (runData.y < 160.) {
                    shootFan(enemies[enemy].age, 36, 15, 1, 5, 9, 0, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y, 1.5 * PI, .75 * PI, 0.7, 4.4);
                    shootFan(enemies[enemy].age, 36, 3, 1, 2, 1, 1, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y, .45 * PI + randomFloat(.1) * PI, PI, 6.6, 0.);
                }
            } else if (runData.difficulty == 1) {
                if (enemies[enemy].y < 208.)
                    shootFan(enemies[enemy].age, 36, 60, 1, 7, 11, 0, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y, PI / 2, .75 * PI, 0.7, 6.1);
                if (runData.y < 160.) {
                    shootFan(enemies[enemy].age, 36, 12, 1, 7, 11, 0, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y, 1.5 * PI, .75 * PI, 0.7, 6.1);
                    shootFan(enemies[enemy].age, 36, 2, 1, 2, 1, 1, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y, .45 * PI + randomFloat(.1) * PI, PI, 7.7, 0.);
                }
            } else {
                if (enemies[enemy].y < 208.)
                    shootFan(enemies[enemy].age, 36, 60, 1, 9, 13, 0, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y, PI / 2, .75 * PI, 0.7, 7.8);
                if (runData.y < 160.) {
                    shootFan(enemies[enemy].age, 36, 12, 1, 9, 13, 0, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y, 1.5 * PI, .75 * PI, 0.7, 7.8);
                    shootFan(enemies[enemy].age, 36, 1, 1, 2, 1, 1, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y, .45 * PI + randomFloat(.1) * PI, PI, 9.9, 0.);
                }
            }
            break;
        case 9:
            if (runData.difficulty == 0) {
                shootFan(enemies[enemy].age, 6, 20, 1, 4, 1, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, PI / 2, 1.5 * PI, 3.25, 0.);
            } else if (runData.difficulty == 1) {
                shootFan(enemies[enemy].age, 6, 12, 1, 4, 1, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, PI / 2, 1.5 * PI, 4.5, 0.);
                sweepLaser(enemies[enemy].age, 8, 60, 1, 0, 1, 1, 1, frameCounter % 7, enemies[enemy].x,
                           enemies[enemy].y,
                           atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 0.0, 4.0, 100.0,
                           20.0);
            } else {
                shootFan(enemies[enemy].age, 6, 4, 1, 4, 1, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, PI / 2, 1.5 * PI, 5.75, 0.);
                sweepLaser(enemies[enemy].age, 8, 48, 1, 0, 1, 3, 1, frameCounter % 7, enemies[enemy].x,
                           enemies[enemy].y,
                           atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), .4 * PI, 4.6,
                           120.0, 30.0);
            }
            break;
        case 10:
            if (runData.difficulty == 0) {
                shootFan(enemies[enemy].age, 8, 86, 1, 15, 1, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         2 * PI, 1.3, 0.0);
            } else if (runData.difficulty == 1) {
                shootFan(enemies[enemy].age, 8, 86, 1, 23, 2, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         2 * PI, 0.9, 1.5);
            } else {
                shootFan(enemies[enemy].age, 8, 86, 1, 31, 2, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         2 * PI, 1.2, 1.8);
            }
            break;
        case 11:
            if (runData.difficulty == 0) {
                if ((enemies[enemy].age - 35) % 20 == 0)
                    enemies[enemy].spin =
                        atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) - 0.23 * PI;
                enemies[enemy].spin += PI / 180.;
                shootFan(enemies[enemy].age, 35, 4, 1, 9, 1, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, enemies[enemy].spin, 2 * PI, 1.8, 0.);
            } else if (runData.difficulty == 1) {
                if ((enemies[enemy].age - 25) % 20 == 0)
                    enemies[enemy].spin =
                        atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) - 0.29 * PI;
                enemies[enemy].spin += PI / 180.;
                shootFan(enemies[enemy].age, 25, 3, 1, 11, 1, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, enemies[enemy].spin, 2 * PI, 2.0, 0.);
            } else {
                if ((enemies[enemy].age - 15) % 20 == 0)
                    enemies[enemy].spin =
                        atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) - 0.36 * PI;
                enemies[enemy].spin += PI / 180.;
                shootFan(enemies[enemy].age, 15, 2, 1, 13, 1, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, enemies[enemy].spin, 2 * PI, 2.4, 0.);
            }
            break;
        case 12:
            if (runData.difficulty == 0) {
                for (j = 0; j < 5; ++j) {
                    shootFan(enemies[enemy].age, 8, 64, 1, 1, 1, 1, frameCounter % 7,
                             enemies[enemy].x + (j == 0   ? 20
                                                 : j == 1 ? -20
                                                          : 0),
                             enemies[enemy].y + (j == 3   ? 20
                                                 : j == 4 ? -20
                                                          : 0),
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 0.0, 3.2,
                             0.0);
                }
                shootFan(enemies[enemy].age, 8, 24, 1, 11, 1, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         2 * PI, 2.2, 0.);
            } else if (runData.difficulty == 1) {
                for (j = 0; j < 5; ++j) {
                    shootFan(enemies[enemy].age, 8, 56, 1, 1, 1, 1, frameCounter % 7,
                             enemies[enemy].x + (j == 0   ? 26
                                                 : j == 1 ? -26
                                                          : 0),
                             enemies[enemy].y + (j == 3   ? 26
                                                 : j == 4 ? -26
                                                          : 0),
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 0.0, 4.8,
                             0.0);
                }
                shootFan(enemies[enemy].age, 8, 20, 1, 22, 1, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         2 * PI, 2.9, 0.);
            } else {
                for (j = 0; j < 5; ++j) {
                    shootFan(enemies[enemy].age, 8, 48, 1, 3, 1, 1, frameCounter % 7,
                             enemies[enemy].x + (j == 0   ? 32
                                                 : j == 1 ? -32
                                                          : 0),
                             enemies[enemy].y + (j == 3   ? 32
                                                 : j == 4 ? -32
                                                          : 0),
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), .3 * PI, 6.0,
                             0.0);
                }
                shootFan(enemies[enemy].age, 8, 16, 1, 33, 1, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         2 * PI, 3.6, 0.);
            }
            break;
        case 13:
            if (runData.difficulty == 0) {
                shootFan(enemies[enemy].age, 4, 0, 4, 1, 16, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, PI, 0.0, 0.1, 9.9 + randomFloat(2.9));
                if (runData.y < enemies[enemy].y)
                    shootFan(enemies[enemy].age, 4, 12, 4, 1, 16, 0, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 0.0, 0.1,
                             9.9 + randomFloat(2.9));
            } else if (runData.difficulty == 1) {
                shootFan(enemies[enemy].age, 4, 0, 4, 1, 26, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, PI, 0.0, 0.1, 9.9 + randomFloat(2.9));
                if (runData.y < enemies[enemy].y)
                    shootFan(enemies[enemy].age, 4, 10, 4, 1, 26, 0, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 0.0, 0.1,
                             9.9 + randomFloat(2.9));
            } else {
                shootFan(enemies[enemy].age, 4, 0, 4, 1, 36, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, PI, 0.0, 0.1, 9.9 + randomFloat(2.9));
                if (runData.y < enemies[enemy].y)
                    shootFan(enemies[enemy].age, 4, 8, 4, 1, 36, 0, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 0.0, 0.1,
                             9.9 + randomFloat(2.9));
            }
            break;
        case 14:
            if (runData.difficulty == 0) {
                shootFan(enemies[enemy].age, 4, 0, 4, 1, 16, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, 0.0, 0.0, 0.1, 9.9 + randomFloat(2.9));
                if (runData.y < enemies[enemy].y)
                    shootFan(enemies[enemy].age, 4, 12, 4, 1, 16, 0, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 0.0, 0.1,
                             9.9 + randomFloat(2.9));
            } else if (runData.difficulty == 1) {
                shootFan(enemies[enemy].age, 4, 0, 4, 1, 26, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, 0.0, 0.0, 0.1, 9.9 + randomFloat(2.9));
                if (runData.y < enemies[enemy].y)
                    shootFan(enemies[enemy].age, 4, 10, 4, 1, 26, 0, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 0.0, 0.1,
                             9.9 + randomFloat(2.9));
            } else {
                shootFan(enemies[enemy].age, 4, 0, 4, 1, 36, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, 0.0, 0.0, 0.1, 9.9 + randomFloat(2.9));
                if (runData.y < enemies[enemy].y)
                    shootFan(enemies[enemy].age, 4, 8, 4, 1, 36, 0, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 0.0, 0.1,
                             9.9 + randomFloat(2.9));
            }
            break;
        case 15:
            if (runData.difficulty == 0) {
                if (enemies[enemy].age == 0)
                    enemies[enemy].spin = atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x);
                if (enemies[enemy].age % 71 == 0)
                    enemies[enemy].spin -= (randomFloat(.25) + .25) * PI;
                if (enemies[enemy].age % 141 == 0)
                    enemies[enemy].spin += (randomFloat(.5) + .5) * PI;
                for (j = 0; 5 > j; ++j) {
                    shootFan(enemies[enemy].age, 4 + j * 6, 42, 1, 13, 1, 1 - j % 2, frameCounter % 7,
                             enemies[enemy].x, enemies[enemy].y, enemies[enemy].spin, 2 * PI, 4.2, 0.);
                }
            } else if (runData.difficulty == 1) {
                if (enemies[enemy].age == 0)
                    enemies[enemy].spin = atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x);
                if (enemies[enemy].age % 61 == 0)
                    enemies[enemy].spin -= (randomFloat(.25) + .25) * PI;
                if (enemies[enemy].age % 121 == 0)
                    enemies[enemy].spin += (randomFloat(.5) + .5) * PI;
                for (j = 0; 5 > j; ++j) {
                    shootFan(enemies[enemy].age, 4 + j * 5, 36, 1, 19, 1, 1 - j % 2, frameCounter % 7,
                             enemies[enemy].x, enemies[enemy].y, enemies[enemy].spin, 2 * PI, 5.1, 0.);
                }
            } else {
                if (enemies[enemy].age == 0)
                    enemies[enemy].spin = atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x);
                if (enemies[enemy].age % 51 == 0)
                    enemies[enemy].spin -= (randomFloat(.25) + .25) * PI;
                if (enemies[enemy].age % 101 == 0)
                    enemies[enemy].spin += (randomFloat(.5) + .5) * PI;
                for (j = 0; 5 > j; ++j) {
                    shootFan(enemies[enemy].age, 4 + j * 4, 30, 1, 23, 1, 1 - j % 2, frameCounter % 7,
                             enemies[enemy].x, enemies[enemy].y, enemies[enemy].spin, 2 * PI, 5.8, 0.);
                }
            }
            break;
        case 16:
            if (runData.difficulty == 0) {
                shootFan(enemies[enemy].age, 4, 0, 4, 1, 7, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, PI, 0.0, 0.1, 9.9 + randomFloat(2.9));
                if (runData.y < enemies[enemy].y)
                    shootFan(enemies[enemy].age, 4, 12, 4, 1, 14, 1, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 0.0, 0.1,
                             9.9 + randomFloat(2.9));
            } else if (runData.difficulty == 1) {
                shootFan(enemies[enemy].age, 4, 0, 4, 1, 9, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, PI, 0.0, 0.1, 9.9 + randomFloat(2.9));
                if (runData.y < enemies[enemy].y)
                    shootFan(enemies[enemy].age, 4, 10, 4, 1, 28, 1, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 0.0, 0.1,
                             9.9 + randomFloat(2.9));
            } else {
                shootFan(enemies[enemy].age, 4, 0, 4, 1, 11, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, PI, 0.0, 0.1, 9.9 + randomFloat(2.9));
                if (runData.y < enemies[enemy].y)
                    shootFan(enemies[enemy].age, 4, 8, 4, 1, 56, 1, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 0.0, 0.1,
                             9.9 + randomFloat(2.9));
            }
            break;
        case 17:
            if (runData.difficulty == 0) {
                shootFan(enemies[enemy].age, 4, 0, 4, 1, 7, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, 0.0, 0.0, 0.1, 9.9 + randomFloat(2.9));
                if (runData.y < enemies[enemy].y)
                    shootFan(enemies[enemy].age, 4, 12, 4, 1, 14, 1, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 0.0, 0.1,
                             9.9 + randomFloat(2.9));
            } else if (runData.difficulty == 1) {
                shootFan(enemies[enemy].age, 4, 0, 4, 1, 9, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, 0.0, 0.0, 0.1, 9.9 + randomFloat(2.9));
                if (runData.y < enemies[enemy].y)
                    shootFan(enemies[enemy].age, 4, 10, 4, 1, 28, 1, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 0.0, 0.1,
                             9.9 + randomFloat(2.9));
            } else {
                shootFan(enemies[enemy].age, 4, 0, 4, 1, 11, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, 0.0, 0.0, 0.1, 9.9 + randomFloat(2.9));
                if (runData.y < enemies[enemy].y)
                    shootFan(enemies[enemy].age, 4, 8, 4, 1, 56, 1, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 0.0, 0.1,
                             9.9 + randomFloat(2.9));
            }
            break;
        case 18:
            if (runData.difficulty == 0) {
                for (j = 0; j < 2; ++j) {
                    shootFan(enemies[enemy].age, 8, 16, 1, 13 + j, 2 - j, 0, frameCounter % 7,
                             enemies[enemy].x, enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 2 * PI,
                             1. - j * .5, 3. - j);
                }
            } else if (runData.difficulty == 1) {
                for (j = 0; j < 2; ++j) {
                    shootFan(enemies[enemy].age, 8, 12, 1, 15 + j, 3 - j, 0, frameCounter % 7,
                             enemies[enemy].x, enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 2 * PI,
                             1.2 - j * .6, 3.6 - j * 1.2);
                }
            } else {
                for (j = 0; j < 2; ++j) {
                    shootFan(enemies[enemy].age, 8, 8, 1, 23 - j, 3 + j, 0, frameCounter % 7,
                             enemies[enemy].x, enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 2 * PI,
                             1.6 - j * .8, 4.8 - j * 1.6);
                }
            }
            break;
        case 19:
            if (runData.difficulty == 0) {
                shootFan(enemies[enemy].age, 12, 32, 1, 3, 5, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         .26 * PI, 1.8, 4.7);
                shootFan(enemies[enemy].age, 12, 50, 1, 2, 1, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         .2 * PI, 2.0, 0.);
            } else if (runData.difficulty == 1) {
                shootFan(enemies[enemy].age, 12, 32, 1, 3, 7, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         .22 * PI, 2.1, 5.8);
                shootFan(enemies[enemy].age, 12, 45, 1, 4, 1, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         .36 * PI, 2.3, 0.);
            } else {
                shootFan(enemies[enemy].age, 12, 32, 1, 3, 11, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         .18 * PI, 2.9, 6.9);
                shootFan(enemies[enemy].age, 12, 40, 1, 6, 1, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         .42 * PI, 3.2, 0.);
            }
            break;
        case 20:
            if (runData.difficulty == 0) {
                shootFan(enemies[enemy].age, 12, 32, 1, 2, 5, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         .18 * PI, 1.8, 4.7);
                shootFan(enemies[enemy].age, 12, 50, 1, 2, 1, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, PI / 2, .2 * PI, 2.0, 0.);
            } else if (runData.difficulty == 1) {
                shootFan(enemies[enemy].age, 12, 32, 1, 2, 7, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         .12 * PI, 2.1, 5.8);
                shootFan(enemies[enemy].age, 12, 45, 1, 4, 1, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, PI / 2, .3 * PI, 2.3, 0.);
            } else {
                shootFan(enemies[enemy].age, 12, 32, 1, 4, 11, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         .18 * PI, 2.9, 6.9);
                shootFan(enemies[enemy].age, 12, 40, 1, 6, 1, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, PI / 2, .4 * PI, 3.2, 0.);
            }
            break;
        case 21:
            if (runData.difficulty == 0) {
                for (k = 0; k < 3; ++k) {
                    for (j = 0; j < 21; ++j) {
                        shootFan(enemies[enemy].age, 27 + j * 2, 60, 1, 15, 1, 0, frameCounter % 7,
                                 enemies[enemy].x, enemies[enemy].y,
                                 atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) -
                                     .005 * PI + k * (.005 * PI),
                                 2 * PI, 3.5 + j * 0.25, 0.);
                    }
                }
            } else if (runData.difficulty == 1) {
                for (k = 0; k < 3; ++k) {
                    for (j = 0; j < 23; ++j) {
                        shootFan(enemies[enemy].age, 24 + j * 2, 60, 1, 19, 1, 0, frameCounter % 7,
                                 enemies[enemy].x, enemies[enemy].y,
                                 atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) -
                                     .005 * PI + k * (.005 * PI),
                                 2 * PI, 3.0 + j * 0.35, 0.);
                    }
                }
            } else if (runData.difficulty == 2) {
                for (k = 0; k < 3; ++k) {
                    for (j = 0; j < 27; ++j) {
                        shootFan(enemies[enemy].age, 24 + j * 2, 60, 1, 23, 1, 0, frameCounter % 7,
                                 enemies[enemy].x, enemies[enemy].y,
                                 atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) -
                                     .005 * PI + k * (.005 * PI),
                                 2 * PI, 2.5 + j * 0.45, 0.);
                    }
                }
            } else {
                for (k = 0; k < 3; ++k) {
                    for (j = 0; j < 19; ++j) {
                        shootFan(enemies[enemy].age, 30 + j * 2, 60, 1, 11, 1, 0, frameCounter % 7,
                                 enemies[enemy].x, enemies[enemy].y,
                                 atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) -
                                     .005 * PI + k * (.005 * PI),
                                 2 * PI, 4.0 + j * 0.15, 0.);
                    }
                }
            }
            break;
        case 22:
            if (enemies[enemy].age == 0)
                enemies[enemy].spin = 0.;
            if (runData.difficulty == 0) {
                for (j = 0; j < 7; ++j) {
                    enemies[enemy].spin = atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) -
                                          0.35 * PI + randomFloat(0.7) * PI;
                    for (k = 0; k < 3; ++k) {
                        shootFan(enemies[enemy].age, 1 + j * 2, 120, 1, 3, 1, 0, frameCounter % 7,
                                 enemies[enemy].x, enemies[enemy].y,
                                 enemies[enemy].spin - .005 * PI + k * (.005 * PI), 2 * PI, 2.8 + j * 0.095,
                                 0.);
                    }
                }
            } else if (runData.difficulty == 1) {
                for (j = 0; j < 8; ++j) {
                    enemies[enemy].spin = atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) -
                                          0.25 * PI + randomFloat(0.5) * PI;
                    for (k = 0; k < 3; ++k) {
                        shootFan(enemies[enemy].age, 1 + j * 2, 120, 1, 4, 1, 0, frameCounter % 7,
                                 enemies[enemy].x, enemies[enemy].y,
                                 enemies[enemy].spin - .005 * PI + k * (.005 * PI), 2 * PI, 2.4 + j * 0.125,
                                 0.);
                    }
                }
            } else {
                for (j = 0; j < 9; ++j) {
                    enemies[enemy].spin = atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) -
                                          0.2 * PI + randomFloat(0.4) * PI;
                    for (k = 0; k < 3; ++k) {
                        shootFan(enemies[enemy].age, 1 + j * 2, 120, 1, 5, 1, 0, frameCounter % 7,
                                 enemies[enemy].x, enemies[enemy].y,
                                 enemies[enemy].spin - .005 * PI + k * (.005 * PI), 2 * PI, 2.0 + j * 0.155,
                                 0.);
                    }
                }
            }
            break;
        case 23:
            if (enemies[enemy].age == 8)
                enemies[enemy].spin = atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x);
            if (enemies[enemy].age > 8) {
                enemies[enemy].spin += (runData.x >= enemies[enemy].x ? .025 * PI : -.025 * PI);
            }
            if (runData.difficulty == 0) {
                shootFan(enemies[enemy].age, 8, 2, 1, 2, 1, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, enemies[enemy].spin, 2 * PI, 1.682, 0.);
            } else if (runData.difficulty == 1) {
                shootFan(enemies[enemy].age, 8, 2, 1, 3, 1, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, enemies[enemy].spin, 2 * PI, 2.2426666666666666, 0.);
            } else {
                shootFan(enemies[enemy].age, 8, 2, 1, 3, 2, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, enemies[enemy].spin, 2 * PI, 0.841, 3.364);
            }
            break;
        case 24:
            if (runData.difficulty == 0) {
                for (k = 0; k < 5; ++k) {
                    for (j = 0; j < 13; ++j) {
                        shootFan(enemies[enemy].age, 8 + j * 2, 0, 1, 3, 1, 0, frameCounter % 7,
                                 enemies[enemy].x - 14. + k * 7, enemies[enemy].y, PI / 2, 2 * PI,
                                 6.728 + j * 0.04, 0.0);
                    }
                }
                shootFan(enemies[enemy].age, 44, 0, 1, 3, 1, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         2 * PI, 3.5, 0.);
            } else if (runData.difficulty == 1) {
                for (k = 0; k < 7; ++k) {
                    for (j = 0; j < 13; ++j) {
                        shootFan(enemies[enemy].age, 6 + j * 2, 0, 1, 5, 1, 0, frameCounter % 7,
                                 enemies[enemy].x - 18. + k * 6, enemies[enemy].y, PI / 2, 2 * PI,
                                 7.63 + j * 0.05, 0.0);
                    }
                }
                shootFan(enemies[enemy].age, 36, 0, 1, 5, 1, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         2 * PI, 4.25, 0.);
            } else {
                for (k = 0; k < 9; ++k) {
                    for (j = 0; j < 13; ++j) {
                        shootFan(enemies[enemy].age, 4 + j * 2, 0, 1, 7, 1, 0, frameCounter % 7,
                                 enemies[enemy].x - 20. + k * 5, enemies[enemy].y, PI / 2, 2 * PI,
                                 8.282 + j * 0.05, 0.0);
                    }
                }
                for (j = 0; j < 2; ++j) {
                    shootFan(enemies[enemy].age, 36 + j * 4, 0, 1, 7, 1, 1, frameCounter % 7,
                             enemies[enemy].x, enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 2 * PI,
                             2.75 + j * 1.75, 0.);
                }
            }
            break;
        case 25:
            if (runData.difficulty == 0) {
                for (k = 0; 7 > k; ++k) {
                    for (j = 0; 16 > j; ++j) {
                        if (j < 4 || j >= 12) {
                            shootFan(enemies[enemy].age, 8 + j, 16, 1, 3, 1, 0, frameCounter % 7,
                                     enemies[enemy].x - 10. + j % 4 * 4, enemies[enemy].y,
                                     atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) +
                                         k * (2 * PI / 7.),
                                     .0101 * PI, 4.43 + 0.051 * j, 0.0);
                        } else {
                            shootFan(enemies[enemy].age, 8 + j, 16, 1, 3, 1, 0, frameCounter % 7,
                                     enemies[enemy].x + 10. - j % 4 * 4, enemies[enemy].y,
                                     atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) +
                                         k * (2 * PI / 7.),
                                     .0101 * PI, 4.43 + 0.051 * j, 0.0);
                        }
                    }
                }
            } else if (runData.difficulty == 1) {
                for (k = 0; 9 > k; ++k) {
                    for (j = 0; 16 > j; ++j) {
                        if (j < 4 || j >= 12) {
                            shootFan(enemies[enemy].age, 5 + j, 16, 1, 3, 1, 0, frameCounter % 7,
                                     enemies[enemy].x - 20. + j % 4 * 5, enemies[enemy].y,
                                     atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) +
                                         k * (2 * PI / 9.),
                                     .0125 * PI, 3.33 + 0.067 * j, 0.0);
                        } else {
                            shootFan(enemies[enemy].age, 5 + j, 16, 1, 3, 1, 0, frameCounter % 7,
                                     enemies[enemy].x + 20. - j % 4 * 5, enemies[enemy].y,
                                     atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) +
                                         k * (2 * PI / 9.),
                                     .0125 * PI, 3.33 + 0.067 * j, 0.0);
                        }
                    }
                }
            } else {
                for (k = 0; 11 > k; ++k) {
                    for (j = 0; 24 > j; ++j) {
                        if (j < 6 || j >= 18) {
                            shootFan(enemies[enemy].age, 2 + j, 24, 1, 3, 1, 0, frameCounter % 7,
                                     enemies[enemy].x - 30. + j % 6 * 6, enemies[enemy].y,
                                     atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) +
                                         k * (2 * PI / 11.),
                                     .0226 * PI, 2.23 + 0.083 * j, 0.0);
                        } else {
                            shootFan(enemies[enemy].age, 2 + j, 24, 1, 3, 1, 0, frameCounter % 7,
                                     enemies[enemy].x + 30. - j % 6 * 6, enemies[enemy].y,
                                     atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) +
                                         k * (2 * PI / 11.),
                                     .0226 * PI, 2.23 + 0.083 * j, 0.0);
                        }
                    }
                }
            }
            break;
        case 26:
            if (enemies[enemy].age == 0)
                enemies[enemy].spin = PI / 2;
            enemies[enemy].spin += PI / 135.;
            if (runData.difficulty == 0) {
                shootFan(enemies[enemy].age, 24, 5, 14, 3, 3, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, enemies[enemy].spin, 1.5 * PI, 9.2, 10.0);
                shootFan(enemies[enemy].age, 24, 5, 14, 3, 3, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, -enemies[enemy].spin, 1.5 * PI, 9.2, 10.0);
                shootFan(enemies[enemy].age, 24, 13, 14, 3, 3, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, enemies[enemy].spin * 9., 1.5 * PI, 8.5, 9.2);
            } else if (runData.difficulty == 1) {
                shootFan(enemies[enemy].age, 24, 4, 14, 4, 3, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, enemies[enemy].spin, 1.5 * PI, 9.2, 10.0);
                shootFan(enemies[enemy].age, 24, 4, 14, 4, 3, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, -enemies[enemy].spin, 1.5 * PI, 9.2, 10.0);
                shootFan(enemies[enemy].age, 24, 11, 14, 4, 3, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, enemies[enemy].spin * 5., 1.5 * PI, 8.5, 9.2);
            } else {
                shootFan(enemies[enemy].age, 24, 3, 14, 4, 3, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, enemies[enemy].spin, 1.5 * PI, 11.1, 12.8);
                shootFan(enemies[enemy].age, 24, 3, 14, 4, 3, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, -enemies[enemy].spin, 1.5 * PI, 11.1, 12.8);
                shootFan(enemies[enemy].age, 24, 8, 14, 4, 3, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, enemies[enemy].spin * 3., 1.5 * PI, 10.0, 11.1);
            }
            break;
        case 27:
            if (runData.difficulty == 0) {
                shootFan(enemies[enemy].age, 40, 70, 22, 2, 1, 2, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         PI * 2 / 3, 7.0, 0.);
            } else if (runData.difficulty == 1) {
                shootFan(enemies[enemy].age, 40, 60, 22, 3, 1, 2, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         2 * PI, 7.5, 0.);
            } else {
                shootFan(enemies[enemy].age, 40, 50, 22, 3, 1, 2, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         2 * PI, 8.0, 0.);
            }
            break;
        case 28:
            if (enemies[enemy].age == 0)
                enemies[enemy].spin = atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x);
            if (runData.difficulty == 0) {
                if (enemies[enemy].age > 0 && (enemies[enemy].age - 40) % 2 == 0)
                    enemies[enemy].spin += 0.098 * PI;
                if (enemies[enemy].age < 1550)
                    shootFan(enemies[enemy].age, 40, 3, 1, 3, 1, 2, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y, enemies[enemy].spin, .0098 * PI, 4.8, 0.);
            } else if (runData.difficulty == 1) {
                if (enemies[enemy].age > 0 && (enemies[enemy].age - 40) % 2 == 0)
                    enemies[enemy].spin += 0.101 * PI;
                if (enemies[enemy].age < 1550)
                    shootFan(enemies[enemy].age, 40, 3, 1, 4, 1, 2, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y, enemies[enemy].spin, .0101 * PI, 5.4, 0.);
            } else {
                if (enemies[enemy].age > 0 && (enemies[enemy].age - 40) % 2 == 0)
                    enemies[enemy].spin += 0.123 * PI;
                if (enemies[enemy].age < 1550)
                    shootFan(enemies[enemy].age, 40, 2, 1, 5, 1, 2, frameCounter % 7, enemies[enemy].x,
                             enemies[enemy].y, enemies[enemy].spin, .0123 * PI, 6.0, 0.);
            }
            break;
        case 29:
            if (enemies[enemy].age == 0)
                enemies[enemy].spin = atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x);
            if (runData.difficulty == 0) {
                if (enemies[enemy].age > 0 && (enemies[enemy].age - 40) % 2 == 0)
                    enemies[enemy].spin -= 0.098 * PI;
                shootFan(enemies[enemy].age, 40, 3, 1, 3, 1, 2, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, enemies[enemy].spin, .0098 * PI, 4.8, 0.);
            } else if (runData.difficulty == 1) {
                if (enemies[enemy].age > 0 && (enemies[enemy].age - 40) % 2 == 0)
                    enemies[enemy].spin -= 0.101 * PI;
                shootFan(enemies[enemy].age, 40, 3, 1, 4, 1, 2, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, enemies[enemy].spin, .0101 * PI, 5.4, 0.);
            } else {
                if (enemies[enemy].age > 0 && (enemies[enemy].age - 40) % 2 == 0)
                    enemies[enemy].spin -= 0.123 * PI;
                shootFan(enemies[enemy].age, 40, 2, 1, 5, 1, 2, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, enemies[enemy].spin, .0123 * PI, 6.0, 0.);
            }
            break;
        case 30:
            if (runData.difficulty == 0) {
                shootFan(enemies[enemy].age, 40, 0, 1, 9, 5, 2, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         2 * PI, 2.2, 5.5);
                shootFan(enemies[enemy].age, 40, 0, 26, 5, 1, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         .05 * PI, 7.7, 0.);
            } else if (runData.difficulty == 1) {
                shootFan(enemies[enemy].age, 40, 0, 1, 13, 5, 2, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         2 * PI, 2.2, 6.0);
                shootFan(enemies[enemy].age, 40, 0, 26, 5, 1, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         .06 * PI, 8.0, 0.);
            } else {
                shootFan(enemies[enemy].age, 40, 0, 1, 17, 5, 2, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         2 * PI, 2.2, 6.6);
                shootFan(enemies[enemy].age, 40, 0, 26, 7, 1, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         .07 * PI, 8.8, 0.);
            }
            break;
        case 31:
            if (runData.difficulty == 0) {
                sweepLaser(enemies[enemy].age, 8, 8, 1, 0, 1, 5, 1, frameCounter % 7, enemies[enemy].x,
                           enemies[enemy].y, PI / 2, 2 * PI, 3.0, 180.0, 24.0);
            } else if (runData.difficulty == 1) {
                sweepLaser(enemies[enemy].age, 8, 8, 1, 0, 1, 7, 1, frameCounter % 7, enemies[enemy].x,
                           enemies[enemy].y, PI / 2, 2 * PI, 3.6, 180.0, 24.0);
                shootFan(enemies[enemy].age, 6, 40, 1, 3, 2, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         .2 * PI, 3.1, 3.2);
            } else {
                sweepLaser(enemies[enemy].age, 8, 8, 1, 0, 1, 9, 1, frameCounter % 7, enemies[enemy].x,
                           enemies[enemy].y, PI / 2, 2 * PI, 4.5, 200.0, 28.0);
                shootFan(enemies[enemy].age, 6, 40, 1, 5, 5, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         .3 * PI, 3.0, 3.2);
            }
            break;
        case 32:
            if (runData.difficulty == 0) {
                if (enemies[enemy].age == 120)
                    enemies[enemy].spin = atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x);
                if (enemies[enemy].age > 120 && (enemies[enemy].age - 120) % 3 == 0) {
                    enemies[enemy].spin += (runData.x <= enemies[enemy].x ? 0.175 * PI : -0.175 * PI);
                }
                sweepLaser(enemies[enemy].age, 120, 3, 1, 0, 1, 1, 1, frameCounter % 7, enemies[enemy].x,
                           enemies[enemy].y, enemies[enemy].spin, 2 * PI, 3.5, 80.0, 12.0);
                shootFan(enemies[enemy].age, 40, 0, 1, 9, 3, 2, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         .7 * PI, 6.0, 7.5);
                sweepLaser(enemies[enemy].age, 40, 0, 1, 0, 1, 9, 1, frameCounter % 7, enemies[enemy].x,
                           enemies[enemy].y,
                           atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), .7 * PI, 8.0,
                           180.0, 30.0);
            } else if (runData.difficulty == 1) {
                if (enemies[enemy].age == 100)
                    enemies[enemy].spin = atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x);
                if (enemies[enemy].age > 100 && (enemies[enemy].age - 100) % 3 == 0) {
                    enemies[enemy].spin += (runData.x <= enemies[enemy].x ? 0.125 * PI : -0.125 * PI);
                }
                sweepLaser(enemies[enemy].age, 100, 3, 1, 0, 1, 1, 1, frameCounter % 7, enemies[enemy].x,
                           enemies[enemy].y, enemies[enemy].spin, 2 * PI, 4.0, 80.0, 12.0);
                shootFan(enemies[enemy].age, 40, 0, 1, 9, 5, 2, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         .67 * PI, 5.75, 8.5);
                sweepLaser(enemies[enemy].age, 40, 0, 1, 0, 1, 9, 1, frameCounter % 7, enemies[enemy].x,
                           enemies[enemy].y,
                           atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), .65 * PI, 8.0,
                           180.0, 24.0);
            } else {
                if (enemies[enemy].age == 80)
                    enemies[enemy].spin = atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x);
                if (enemies[enemy].age > 80 && (enemies[enemy].age - 80) % 3 == 0) {
                    enemies[enemy].spin += (runData.x <= enemies[enemy].x ? 0.075 * PI : -0.075 * PI);
                }
                sweepLaser(enemies[enemy].age, 80, 3, 1, 0, 1, 2, 1, frameCounter % 7, enemies[enemy].x,
                           enemies[enemy].y, enemies[enemy].spin, 2 * PI, 4.5, 80.0, 12.0);
                shootFan(enemies[enemy].age, 40, 0, 1, 9, 9, 2, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         .58 * PI, 5.5, 9.5);
                sweepLaser(enemies[enemy].age, 40, 0, 1, 0, 1, 9, 1, frameCounter % 7, enemies[enemy].x,
                           enemies[enemy].y,
                           atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), .55 * PI, 8.0,
                           180.0, 24.0);
            }
            break;
        case 33:
            if (runData.difficulty == 0) {
                sweepLaser(enemies[enemy].age, 24, 0, 0, 30, 5, 1, 1, frameCounter % 7, enemies[enemy].x,
                           enemies[enemy].y - 32., PI / 2, 0.0, 0.0, 536.0, 36.0);
                sweepLaser(enemies[enemy].age, 54, 8, 0, 0, 5, 1, 1, frameCounter % 7, enemies[enemy].x,
                           enemies[enemy].y - 32., PI / 2, 0.0, 0.0, 536.0, 36.0);
            } else if (runData.difficulty == 1) {
                sweepLaser(enemies[enemy].age, 22, 0, 0, 30, 5, 1, 1, frameCounter % 7, enemies[enemy].x,
                           enemies[enemy].y - 32., PI / 2, 0.0, 0.0, 536.0, 36.0);
                sweepLaser(enemies[enemy].age, 50, 4, 0, 0, 5, 1, 1, frameCounter % 7, enemies[enemy].x,
                           enemies[enemy].y - 32., PI / 2, 0.0, 0.0, 536.0, 36.0);
            } else {
                sweepLaser(enemies[enemy].age, 20, 0, 0, 30, 5, 1, 1, frameCounter % 7, enemies[enemy].x,
                           enemies[enemy].y - 32., PI / 2, 0.0, 0.0, 536.0, 36.0);
                sweepLaser(enemies[enemy].age, 46, 2, 0, 0, 5, 1, 1, frameCounter % 7, enemies[enemy].x,
                           enemies[enemy].y - 32., PI / 2, 0.0, 0.0, 536.0, 36.0);
            }
            break;
        case 34:
            if (runData.difficulty == 0) {
                for (j = 0; 6 > j; ++j) {
                    shootFan(enemies[enemy].age, 10 + j * 5, 0, 1, 7, 1, j % 3, frameCounter % 7,
                             enemies[enemy].x, enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) - 0.015 * PI +
                                 randomFloat(0.03) * PI,
                             2 * PI, 4.5 + randomFloat(2.0), 0.);
                }
            } else if (runData.difficulty == 1) {
                for (j = 0; 6 > j; ++j) {
                    shootFan(enemies[enemy].age, 10 + j * 4, 0, 1, 9, 1, j % 3, frameCounter % 7,
                             enemies[enemy].x, enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) - 0.02 * PI +
                                 randomFloat(0.04) * PI,
                             2 * PI, 5.0 + randomFloat(2.5), 0.);
                }
            } else {
                for (j = 0; 9 > j; ++j) {
                    shootFan(enemies[enemy].age, 10 + j * 3, 0, 1, 13, 1, j % 3, frameCounter % 7,
                             enemies[enemy].x, enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) - 0.02 * PI +
                                 randomFloat(0.04) * PI,
                             2 * PI, 5.5 + randomFloat(3.0), 0.);
                }
            }
            break;
        case 35:
            if (runData.difficulty == 0) {
                for (k = 0; k < 3; ++k) {
                    for (j = 0; j < 11; ++j) {
                        shootFan(enemies[enemy].age, 4 + j, 0, 1, 15, 1, 0, frameCounter % 7,
                                 enemies[enemy].x, enemies[enemy].y,
                                 atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) -
                                     .005 * PI + k * (.005 * PI),
                                 2 * PI, 3.5 + j * 0.21, 0.);
                    }
                }
            } else if (runData.difficulty == 1) {
                for (k = 0; k < 3; ++k) {
                    for (j = 0; j < 15; ++j) {
                        shootFan(enemies[enemy].age, 3 + j, 0, 1, 19, 1, 0, frameCounter % 7,
                                 enemies[enemy].x, enemies[enemy].y,
                                 atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) -
                                     .005 * PI + k * (.005 * PI),
                                 2 * PI, 3.0 + j * 0.31, 0.);
                    }
                }
            } else {
                for (k = 0; k < 3; ++k) {
                    for (j = 0; j < 19; ++j) {
                        shootFan(enemies[enemy].age, 2 + j, 0, 1, 23, 1, 0, frameCounter % 7,
                                 enemies[enemy].x, enemies[enemy].y,
                                 atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) -
                                     .005 * PI + k * (.005 * PI),
                                 2 * PI, 2.5 + j * 0.41, 0.);
                    }
                }
            }
            break;
        case 36:
            if (enemies[enemy].age == 0)
                enemies[enemy].spin = 0.;
            if (runData.difficulty == 0) {
                for (j = 0; j < 11; ++j) {
                    enemies[enemy].spin = atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) -
                                          0.35 * PI + randomFloat(0.7) * PI;
                    for (k = 0; k < 3; ++k) {
                        shootFan(enemies[enemy].age, 1 + j * 2, 120, 1, 3, 1, 0, frameCounter % 7,
                                 enemies[enemy].x, enemies[enemy].y,
                                 enemies[enemy].spin - .005 * PI + k * (.005 * PI), 2 * PI, 2.8 + j * 0.095,
                                 0.);
                    }
                }
            } else if (runData.difficulty == 1) {
                for (j = 0; j < 13; ++j) {
                    enemies[enemy].spin = atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) -
                                          0.25 * PI + randomFloat(0.5) * PI;
                    for (k = 0; k < 3; ++k) {
                        shootFan(enemies[enemy].age, 1 + j * 2, 120, 1, 4, 1, 0, frameCounter % 7,
                                 enemies[enemy].x, enemies[enemy].y,
                                 enemies[enemy].spin - .005 * PI + k * (.005 * PI), 2 * PI, 2.4 + j * 0.125,
                                 0.);
                    }
                }
            } else {
                for (j = 0; j < 15; ++j) {
                    enemies[enemy].spin = atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) -
                                          0.2 * PI + randomFloat(0.4) * PI;
                    for (k = 0; k < 3; ++k) {
                        shootFan(enemies[enemy].age, 1 + j * 2, 120, 1, 5, 1, 0, frameCounter % 7,
                                 enemies[enemy].x, enemies[enemy].y,
                                 enemies[enemy].spin - .005 * PI + k * (.005 * PI), 2 * PI, 2.0 + j * 0.155,
                                 0.);
                    }
                }
            }
            break;
        case 37:
            if (enemies[enemy].age == 0)
                enemies[enemy].spin = 0.;
            if (runData.difficulty == 0) {
                for (j = 0; j < 4; ++j) {
                    enemies[enemy].spin = atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) -
                                          0.35 * PI + randomFloat(0.7) * PI;
                    for (k = 0; k < 3; ++k) {
                        shootFan(enemies[enemy].age, 1 + j * 2, 120, 1, 3, 1, 0, frameCounter % 7,
                                 enemies[enemy].x, enemies[enemy].y,
                                 enemies[enemy].spin - .005 * PI + k * (.005 * PI), 2 * PI, 2.8 + j * 0.095,
                                 0.);
                    }
                }
            } else if (runData.difficulty == 1) {
                for (j = 0; j < 6; ++j) {
                    enemies[enemy].spin = atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) -
                                          0.25 * PI + randomFloat(0.5) * PI;
                    for (k = 0; k < 3; ++k) {
                        shootFan(enemies[enemy].age, 1 + j * 2, 120, 1, 4, 1, 0, frameCounter % 7,
                                 enemies[enemy].x, enemies[enemy].y,
                                 enemies[enemy].spin - .005 * PI + k * (.005 * PI), 2 * PI, 2.4 + j * 0.125,
                                 0.);
                    }
                }
            } else {
                for (j = 0; j < 8; ++j) {
                    enemies[enemy].spin = atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) -
                                          0.2 * PI + randomFloat(0.4) * PI;
                    for (k = 0; k < 3; ++k) {
                        shootFan(enemies[enemy].age, 1 + j * 2, 120, 1, 5, 1, 0, frameCounter % 7,
                                 enemies[enemy].x, enemies[enemy].y,
                                 enemies[enemy].spin - .005 * PI + k * (.005 * PI), 2 * PI, 2.0 + j * 0.155,
                                 0.);
                    }
                }
            }
            break;
        case 38:
            if (runData.difficulty == 0) {
                shootFan(enemies[enemy].age, 40, 160, 22, 2, 1, 2, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         PI * 2 / 3, 8.0, 0.);
            } else if (runData.difficulty == 1) {
                shootFan(enemies[enemy].age, 40, 120, 22, 3, 1, 2, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         2 * PI, 8.0, 0.);
            } else {
                shootFan(enemies[enemy].age, 40, 80, 22, 3, 1, 2, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         2 * PI, 8.0, 0.);
            }
            break;
        case 39:
            if (runData.difficulty == 0) {
                for (j = 0; 6 > j; ++j) {
                    shootFan(enemies[enemy].age, 10 + j * 5, 40, 1, 7, 1, j % 3, frameCounter % 7,
                             enemies[enemy].x, enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) - 0.015 * PI +
                                 randomFloat(0.03) * PI,
                             2 * PI, 4.5 + randomFloat(2.0), 0.);
                }
            } else if (runData.difficulty == 1) {
                for (j = 0; 6 > j; ++j) {
                    shootFan(enemies[enemy].age, 10 + j * 4, 34, 1, 9, 1, j % 3, frameCounter % 7,
                             enemies[enemy].x, enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) - 0.02 * PI +
                                 randomFloat(0.04) * PI,
                             2 * PI, 5.0 + randomFloat(2.5), 0.);
                }
            } else {
                for (j = 0; 9 > j; ++j) {
                    shootFan(enemies[enemy].age, 10 + j * 3, 37, 1, 13, 1, j % 3, frameCounter % 7,
                             enemies[enemy].x, enemies[enemy].y,
                             atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) - 0.02 * PI +
                                 randomFloat(0.04) * PI,
                             2 * PI, 5.5 + randomFloat(3.0), 0.);
                }
            }
            break;
        case 51:
            shootFan(enemies[enemy].age, 16, 8, 1, 3, 66, 1, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                     .15 * PI, 10.0, 13.0);
            break;
        case 52:
            for (j = 0; j < 3; ++j) {
                shootFan(enemies[enemy].age, 25, 5, 1, 2, 2, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y,
                         atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) - .8 * PI +
                             j * (.2 * PI) + enemies[enemy].age * (.01 * PI),
                         .025 * PI, 3.2, 5.1);
                shootFan(enemies[enemy].age, 25, 5, 1, 2, 2, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y,
                         atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x) + .8 * PI -
                             j * (.2 * PI) - enemies[enemy].age * (.01 * PI),
                         .025 * PI, 3.2, 5.1);
            }
            for (j = 0; j < 5; ++j) {
                shootFan(enemies[enemy].age, 40 + 15 * j, 0, 1, 21, 1, 2, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                         2 * PI, 7.2, 0.);
            }
            break;
        case 53:
            shootFan(enemies[enemy].age, 40, 0, 1, 1, 66, 0, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, PI / 2, 0.0, 0.25, 12.5);
            break;
        case 54:
            shootFan(enemies[enemy].age, 40, 0, 1, 1, 66, 0, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, PI, 0.0, 0.25, 12.5);
            break;
        case 55:
            shootFan(enemies[enemy].age, 40, 0, 1, 1, 66, 0, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, 0.0, 0.0, 0.25, 12.5);
            break;
        case 57:
            shootFan(enemies[enemy].age, 40, 0, 1, 1, 66, 0, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 0.0,
                     0.25, 12.5);
            break;
        case 58:
            if (enemies[enemy].age == 1)
                enemies[enemy].spin = .95 * PI;
            enemies[enemy].spin -= .0098 * PI;
            shootFan(enemies[enemy].age, 3, 9, 1, 3, 7, 0, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                     enemies[enemy].spin, 6.0, 6.15);
            break;
        case 59:
            if (enemies[enemy].age == 1)
                enemies[enemy].spin = .95 * PI;
            enemies[enemy].spin -= .0098 * PI;
            shootFan(enemies[enemy].age, 3, 8, 1, 3, 7, 0, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                     enemies[enemy].spin, 6.0, 6.2);
            break;
        case 60:
            if (enemies[enemy].age == 1)
                enemies[enemy].spin = .95 * PI;
            enemies[enemy].spin -= .0098 * PI;
            shootFan(enemies[enemy].age, 3, 7, 1, 3, 7, 0, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                     enemies[enemy].spin, 6.0, 6.25);
            break;
        case 61:
            if (enemies[enemy].age == 1)
                enemies[enemy].spin = .95 * PI;
            enemies[enemy].spin -= .0098 * PI;
            shootFan(enemies[enemy].age, 3, 11, 1, 3, 7, 1, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                     enemies[enemy].spin, 6.0, 6.25);
            break;
        case 62:
            if (enemies[enemy].age == 1)
                enemies[enemy].spin = .95 * PI;
            enemies[enemy].spin -= .0098 * PI;
            shootFan(enemies[enemy].age, 3, 9, 1, 3, 7, 1, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                     enemies[enemy].spin, 6.0, 6.3);
            break;
        case 63:
            if (enemies[enemy].age == 1)
                enemies[enemy].spin = .95 * PI;
            enemies[enemy].spin -= .0098 * PI;
            shootFan(enemies[enemy].age, 3, 13, 1, 3, 7, 2, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                     enemies[enemy].spin, 6.0, 6.1);
            break;
        case 71:
            shootFan(enemies[enemy].age, 40, 0, 1, 1, 11, 0, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, PI / 2, 0.0, 0.25, 12.5);
            break;
        case 72:
            shootFan(enemies[enemy].age, 40, 0, 1, 1, 11, 0, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 0.0,
                     0.25, 12.5);
            break;
        case 73:
            shootFan(enemies[enemy].age, 40, 0, 1, 1, 11, 0, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, 0.0, 0.0, 0.25, 12.5);
            break;
        case 74:
            shootFan(enemies[enemy].age, 40, 0, 1, 1, 11, 0, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, PI, 0.0, 0.25, 12.5);
            break;
        case 75:
            shootFan(enemies[enemy].age, 8, 0, 1, 7, 1, 2, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                     2 * PI, 12.5, 0.);
            shootFan(enemies[enemy].age, 80, 0, 1, 2, 1, 2, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, PI / 2, PI, 12.5, 0.);
            break;
        case 76:
            shootFan(enemies[enemy].age, 8, 0, 1, 10, 1, 1, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                     2 * PI, 12.5, 0.);
            shootFan(enemies[enemy].age, 80, 0, 1, 2, 1, 2, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, PI / 2, PI, 12.5, 0.);
            break;
        case 77:
            sweepLaser(enemies[enemy].age, 8, 2, 0, 0, 4, 1, 1, frameCounter % 7, enemies[enemy].x,
                       enemies[enemy].y - 32., PI / 2, 0.0, 0.0, 536.0, 36.0);
            break;
        case 78:
            shootFan(enemies[enemy].age, 20, 60, 47, 5, 1, 1, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                     0.45 * PI, 5.75, 0.);
            break;
        case 79:
            shootFan(enemies[enemy].age, 20, 60, 47, 7, 1, 1, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                     0.55 * PI, 5.75, 0.);
            break;
        case 80:
            shootFan(enemies[enemy].age, 20, 60, 47, 9, 1, 1, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                     0.65 * PI, 5.75, 0.);
            break;
        case 81:
            shootFan(enemies[enemy].age, 20, 60, 48, 4, 1, 2, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                     0.45 * PI, 7.35, 0.);
            break;
        case 82:
            shootFan(enemies[enemy].age, 20, 60, 48, 5, 1, 2, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                     0.45 * PI, 7.35, 0.);
            break;
        case 83:
            shootFan(enemies[enemy].age, 20, 60, 48, 6, 1, 2, frameCounter % 7, enemies[enemy].x,
                     enemies[enemy].y, atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x),
                     0.55 * PI, 7.35, 0.);
            break;
        case 84:
            for (j = 0; j < 3; ++j) {
                shootFan(enemies[enemy].age, 3 + 3 * j, 12, 1, 1, 1, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, randomFloat(2.) * PI, 0.0, 2.22 + randomFloat(2.22), 0.);
            }
            break;
        case 85:
            for (j = 0; j < 3; ++j) {
                shootFan(enemies[enemy].age, 3 + 6 * j, 36, 1, 1, 1, 2, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, randomFloat(2.) * PI, 0.0, 2.22 + randomFloat(2.22), 0.);
            }
            break;
        case 86:
            for (j = 0; j < 3; ++j) {
                shootFan(enemies[enemy].age, 3 + 3 * j, 21, 1, 1, 1, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, randomFloat(2.) * PI, 0.0, 2.22 + randomFloat(2.22), 0.);
            }
            break;
        case 87:
            for (j = 0; j < 3; ++j) {
                shootFan(enemies[enemy].age, 3 + 3 * j, 9, 1, 1, 1, 0, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, randomFloat(2.) * PI, 0.0, 2.22 + randomFloat(2.22), 0.);
            }
            break;
        case 88:
            for (j = 0; j < 3; ++j) {
                shootFan(enemies[enemy].age, 3 + 6 * j, 33, 1, 1, 1, 2, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, randomFloat(2.) * PI, 0.0, 2.22 + randomFloat(2.22), 0.);
            }
            break;
        case 89:
            for (j = 0; j < 3; ++j) {
                shootFan(enemies[enemy].age, 3 + 3 * j, 18, 1, 1, 1, 1, frameCounter % 7, enemies[enemy].x,
                         enemies[enemy].y, randomFloat(2.) * PI, 0.0, 2.22 + randomFloat(2.22), 0.);
            }
            break;
        case 90:
            for (j = 0; j < 3; ++j) {
                sweepLaser(enemies[enemy].age, 3 + 3 * j, 18, 1, 0, 1, 1, 1, frameCounter % 7,
                           enemies[enemy].x, enemies[enemy].y, randomFloat(2.) * PI, 0.0,
                           2.22 + randomFloat(2.22), 80.0, 12.0);
            }
            break;
        case 91:
            for (j = 0; j < 3; ++j) {
                sweepLaser(enemies[enemy].age, 3 + 3 * j, 21, 1, 0, 1, 1, 1, frameCounter % 7,
                           enemies[enemy].x, enemies[enemy].y, randomFloat(2.) * PI, 0.0,
                           2.22 + randomFloat(2.22), 160.0, 8.0);
            }
            break;
        case 92:
            if (enemies[enemy].age == 0) {
                enemies[enemy].spin = 0.;
                enemies[127].x = 0.;
                enemies[127].y = 0.;
                enemies[127].angle = 0.;
            }
            enemies[enemy].spin -= .0321369 * PI;
            enemies[127].angle += .0672816 * PI;
            if ((enemies[enemy].age - 200) % 2 == 0) {
                enemies[127].x = enemies[enemy].x + cos(enemies[127].angle) * 50.;
                enemies[127].y = enemies[enemy].y + sin(enemies[127].angle) * 50.;
            }
            for (j = 0; j < 4; ++j) {
                shootFan(enemies[enemy].age, 30 + 5 * j, 2, 1, j + 1, 1, 0, frameCounter % 7, enemies[127].x,
                         enemies[127].y, enemies[127].angle + PI, j * (.16 * PI), 2.22 + .555 * j, 0.0);
            }
            break;
    }
}
