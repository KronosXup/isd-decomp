#include "GV.h"

inline double aimPlayerFrom(const StageSnapshot& player, const double& x, const double& y);





void moveBullet(int i) {
    switch (bullets[i].motion) {
        case 1: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        } break;
        case 2: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].x < 32. || bullets[i].x > 416.) {
                bullets[i].motion = 1;
                bullets[i].angle = PI - bullets[i].angle;
            }
            if (bullets[i].y < 16.) {
                bullets[i].motion = 1;
                bullets[i].angle = 2 * PI - bullets[i].angle;
            }
            break;
        case 3: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].age == 45) {
                bullets[i].speed *= 2.;
                bullets[i].angle = aimPlayerFrom(runData, bullets[i].x, bullets[i].y);
            }
            break;
        case 4: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].age == 45) {
                bullets[i].speed = 2. + randomFloat(1.6);
                bullets[i].angle = PI / 2;
            }
            break;
        case 5: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            bullets[i].speed -= .1;
            if (bullets[i].speed < .2) {
                bullets[i].angle = aimPlayerFrom(runData, bullets[i].x, bullets[i].y);
                if (runData.difficulty == 0) {
                    shootFan(bullets[i].age, 0, 1, 1, 3, 5, 0, frameCounter % 7, bullets[i].x, bullets[i].y,
                             bullets[i].angle, .0085 * PI, 2.7, 5.3);
                } else if (runData.difficulty == 1) {
                    shootFan(bullets[i].age, 0, 1, 1, 3, 7, 0, frameCounter % 7, bullets[i].x, bullets[i].y,
                             bullets[i].angle, .0115 * PI, 3.2, 6.7);
                } else {
                    shootFan(bullets[i].age, 0, 1, 1, 3, 9, 0, frameCounter % 7, bullets[i].x, bullets[i].y,
                             bullets[i].angle, .0155 * PI, 3.7, 8.1);
                }
                fadeBullet(i);
            }
            break;
        case 6: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            bullets[i].speed -= .1;
            if (bullets[i].speed < .5) {
                bullets[i].angle = aimPlayerFrom(runData, bullets[i].x, bullets[i].y);
                if (runData.difficulty == 0) {
                    shootFan(bullets[i].age, 0, 1, 1, 11, 5, 0, frameCounter % 7, bullets[i].x, bullets[i].y,
                             bullets[i].angle, 2 * PI, 3.2, 6.7);
                } else if (runData.difficulty == 1) {
                    shootFan(bullets[i].age, 0, 1, 1, 13, 6, 0, frameCounter % 7, bullets[i].x, bullets[i].y,
                             bullets[i].angle, 2 * PI, 3.7, 7.2);
                } else {
                    shootFan(bullets[i].age, 0, 1, 1, 15, 8, 0, frameCounter % 7, bullets[i].x, bullets[i].y,
                             bullets[i].angle, 2 * PI, 3.7, 8.1);
                }
                fadeBullet(i);
            }
            break;
        case 7: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].x < 32. || bullets[i].x > 416. || bullets[i].y < 16.) {
                if (runData.difficulty == 0) {
                    shootFan(bullets[i].age, 0, 1, 1, 1, 1, bullets[i].kind, bullets[i].color, bullets[i].x,
                             bullets[i].y, aimPlayerFrom(runData, bullets[i].x, bullets[i].y), 0., bullets[i].speed, 0.);
                } else if (runData.difficulty == 1) {
                    shootFan(bullets[i].age, 0, 1, 1, 3, 1, bullets[i].kind, bullets[i].color, bullets[i].x,
                             bullets[i].y, aimPlayerFrom(runData, bullets[i].x, bullets[i].y), .0035 * PI, bullets[i].speed, 0.);
                } else {
                    shootFan(bullets[i].age, 0, 1, 1, 3, 1, bullets[i].kind, bullets[i].color, bullets[i].x,
                             bullets[i].y, aimPlayerFrom(runData, bullets[i].x, bullets[i].y), .0165 * PI, bullets[i].speed, 0.);
                }
                fadeBullet(i);
            }
            break;
        case 8: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].age % 5 == 0 && bullets[i].age > 5)
                shootFan(bullets[i].age, 1, 1, 10, 3, 1, 0, frameCounter % 7, bullets[i].x, bullets[i].y,
                         .8 * PI, .2 * PI, 1., 0.);
            break;
        case 9: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].age % 5 == 0 && bullets[i].age > 5)
                shootFan(bullets[i].age, 1, 1, 10, 3, 1, 0, frameCounter % 7, bullets[i].x, bullets[i].y,
                         .2 * PI, .2 * PI, 1., 0.);
            break;
        case 10: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            bullets[i].speed += .035;
            break;
        case 11:
            bullets[i].angle += bullets[i].age / 30000. * PI;
            {
                bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
                bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
            }
            break;
        case 12:
            bullets[i].angle -= bullets[i].age / 30000. * PI;
            {
                bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
                bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
            }
            break;
        case 13: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].speed > (runData.difficulty == 0 ? -1.8 : -2.4)) {
                bullets[i].speed -= .2;
                bullets[i].angle += .001 * PI;
            }
            break;
        case 14: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].age < 12)
                bullets[i].speed -= .6;
            break;
        case 15: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            bullets[i].speed += .0425;
            break;
        case 16: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].angle != PI / 2 && (bullets[i].x <= 48. || bullets[i].x >= 400.))
                bullets[i].angle = PI / 2;
            if (bullets[i].angle == PI / 2) {
                if (runData.difficulty == 0) {
                    shootFan(bullets[i].age, 0, 16, 1, 1, 1, 1, bullets[i].color, bullets[i].x, bullets[i].y,
                             aimPlayerFrom(runData, bullets[i].x, bullets[i].y), 0., 3.7, 0.);
                } else if (runData.difficulty == 1) {
                    shootFan(bullets[i].age, 0, 12, 1, 1, 1, 1, bullets[i].color, bullets[i].x, bullets[i].y,
                             aimPlayerFrom(runData, bullets[i].x, bullets[i].y), 0., 4.0, 0.);
                } else {
                    shootFan(bullets[i].age, 0, 8, 1, 1, 1, 1, bullets[i].color, bullets[i].x, bullets[i].y,
                             aimPlayerFrom(runData, bullets[i].x, bullets[i].y), 0., 4.3, 0.);
                }
            }
            break;
        case 17: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].angle != PI / 2 && (bullets[i].x <= 48. || bullets[i].x >= 400.))
                bullets[i].angle = PI / 2;
            if (bullets[i].angle == PI / 2) {
                if (runData.difficulty == 0) {
                    shootFan(bullets[i].age, 0, 12, 1, 1, 1, 1, bullets[i].color, bullets[i].x, bullets[i].y,
                             bullets[i].x < 224. ? 0. : PI, 0., 3.7, 0.);
                } else if (runData.difficulty == 1) {
                    shootFan(bullets[i].age, 0, 11, 1, 1, 1, 1, bullets[i].color, bullets[i].x, bullets[i].y,
                             bullets[i].x < 224. ? 0. : PI, 0., 4.0, 0.);
                } else {
                    shootFan(bullets[i].age, 0, 9, 1, 1, 1, 1, bullets[i].color, bullets[i].x, bullets[i].y,
                             bullets[i].x < 224. ? 0. : PI, 0., 4.3, 0.);
                }
            }
            break;
        case 18: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            bullets[i].speed += .12;
            break;
        case 19:
            if ((bullets[i].age - 30) % 30 < 15 || bullets[i].age < 30 || bullets[i].age > 150) {
                bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
                bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
            }
            if ((bullets[i].age - 30) % 30 == 0 && bullets[i].age > 30 && bullets[i].age <= 150)
                bullets[i].speed *= -1.;
            break;
        case 20: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].age < 30)
                bullets[i].speed /= 1.1;
            break;
        case 21: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].age % 8 != 0)
                shootFan(bullets[i].age, 1, 1, 10, 1, 1, 0, 5, bullets[i].x, bullets[i].y,
                         bullets[i].angle + .95 * PI + randomFloat(.1) * PI, 0., bullets[i].speed,
                         bullets[i].speed);
            break;
        case 22: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].age == 10) {
                if (runData.difficulty == 0) {
                    shootFan(bullets[i].age, 1, 1, 23, 3, 1, 1, bullets[i].color, bullets[i].x, bullets[i].y,
                             bullets[i].angle, 2 * PI, bullets[i].speed * .5, 0.);
                } else if (runData.difficulty == 1) {
                    shootFan(bullets[i].age, 1, 1, 23, 3, 1, 1, bullets[i].color, bullets[i].x, bullets[i].y,
                             bullets[i].angle, 2 * PI, bullets[i].speed * .5, 0.);
                } else {
                    shootFan(bullets[i].age, 1, 1, 23, 4, 1, 1, bullets[i].color, bullets[i].x, bullets[i].y,
                             bullets[i].angle, 2 * PI, bullets[i].speed * .5, 0.);
                }
                fadeBullet(i);
            }
            break;
        case 23: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].age == 10) {
                if (runData.difficulty == 0) {
                    shootFan(bullets[i].age, 1, 1, 1, 11, 1, 0, bullets[i].color, bullets[i].x, bullets[i].y,
                             bullets[i].angle, 2 * PI, bullets[i].speed * .5, 0.);
                    shootFan(bullets[i].age, 1, 1, 1, 1, 1, 0, bullets[i].color, bullets[i].x, bullets[i].y,
                             aimPlayerFrom(runData, bullets[i].x, bullets[i].y), 2 * PI, bullets[i].speed * .5, 0.);
                } else if (runData.difficulty == 1) {
                    shootFan(bullets[i].age, 1, 1, 1, 13, 2, 0, bullets[i].color, bullets[i].x, bullets[i].y,
                             bullets[i].angle, 2 * PI, bullets[i].speed * .5, bullets[i].speed * .5);
                    shootFan(bullets[i].age, 1, 1, 1, 1, 2, 0, bullets[i].color, bullets[i].x, bullets[i].y,
                             aimPlayerFrom(runData, bullets[i].x, bullets[i].y), 2 * PI, bullets[i].speed * .5, bullets[i].speed * .5);
                } else {
                    shootFan(bullets[i].age, 1, 1, 1, 9, 2, 0, bullets[i].color, bullets[i].x, bullets[i].y,
                             bullets[i].angle, 2 * PI, bullets[i].speed * .5, bullets[i].speed * .5);
                    shootFan(bullets[i].age, 1, 1, 1, 1, 2, 0, bullets[i].color, bullets[i].x, bullets[i].y,
                             aimPlayerFrom(runData, bullets[i].x, bullets[i].y), 2 * PI, bullets[i].speed * .5, bullets[i].speed * .5);
                }
                fadeBullet(i);
            }
            break;
        case 24: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            bullets[i].speed += .05;
            break;
        case 25: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            bullets[i].speed += .08;
            break;
        case 26: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].age % 2 == 0 && bullets[i].age > 0)
                shootFan(bullets[i].age, 1, 1, 18, 1, 1, 0, frameCounter % 7, bullets[i].x, bullets[i].y,
                         aimPlayerFrom(runData, bullets[i].x, bullets[i].y), 0., 0., 0.);
            break;
        case 27: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            bullets[i].speed -= .1;
            if (bullets[i].speed < .1) {
                const int age = bullets[i].age;
                if (runData.difficulty == 0) {
                    sweepLaser(age, 1, 1, 1, 0, 1, 5, 1, frameCounter % 7, bullets[i].x, bullets[i].y,
                               atan2(runData.y - bullets[i].y, runData.x - bullets[i].x), .55 * PI, 7.0, 160.,
                               16.);
                } else if (runData.difficulty == 1) {
                    sweepLaser(age, 1, 1, 1, 0, 1, 7, 1, frameCounter % 7, bullets[i].x, bullets[i].y,
                               atan2(runData.y - bullets[i].y, runData.x - bullets[i].x), .83 * PI, 8.1, 160.,
                               16.);
                } else {
                    sweepLaser(age, 1, 1, 1, 0, 1, 9, 1, frameCounter % 7, bullets[i].x, bullets[i].y,
                               atan2(runData.y - bullets[i].y, runData.x - bullets[i].x), .97 * PI, 9.2, 160.,
                               16.);
                }
                fadeBullet(i);
            }
            break;
        case 28:
            bullets[i].angle += .0012 * PI;
            {
                bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
                bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
            }
            break;
        case 29:
            bullets[i].angle -= .0012 * PI;
            {
                bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
                bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
            }
            break;
        case 30: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].x < 32. || bullets[i].x > 416.)
                bullets[i].angle = PI - bullets[i].angle;
            if (bullets[i].y < 16. || bullets[i].y > 464.)
                bullets[i].angle = 2 * PI - bullets[i].angle;
            break;
        case 31: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            bullets[i].speed += .04;
            break;
        case 32: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].age > 12 && bullets[i].speed > 3.3)
                bullets[i].speed -= .65;
            if (bullets[i].age < 120)
                bullets[i].angle += .005 * PI;
            break;
        case 33: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].age > 12 && bullets[i].speed > 3.3)
                bullets[i].speed -= .65;
            if (bullets[i].age < 120)
                bullets[i].angle -= .005 * PI;
            break;
        case 34: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            for (int j = 0; j < 4; ++j) {
                if (lasers[j].active && lasers[j].y - lasers[j].length / 3. < bullets[i].y &&
                    lasers[j].y + lasers[j].length / 3. > bullets[i].y) {
                    switch (lasers[j].color) {
                        case 0: {
                            double base = aimPlayerFrom(runData, bullets[i].x, bullets[i].y) - .025 * PI;
                            bullets[i].angle = base + randomFloat(.05) * PI;
                            break;
                        }
                        case 1:
                            bullets[i].angle = .4 * PI;
                            break;
                        case 2:
                            bullets[i].angle = .45 * PI + randomFloat(.1) * PI;
                            break;
                        case 3:
                            bullets[i].angle = .5 * PI;
                            break;
                        case 4:
                            bullets[i].angle = aimPlayerFrom(runData, bullets[i].x, bullets[i].y);
                            break;
                        case 5:
                            bullets[i].angle = .6 * PI;
                            break;
                        case 6:
                            bullets[i].angle = randomFloat(1.) * PI;
                            break;
                    }
                    bullets[i].color = lasers[j].color;
                }
            }
            break;
        case 35: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].x < 32. || bullets[i].x > 416.)
                bullets[i].angle = PI - bullets[i].angle;
            if (bullets[i].y < 16.)
                bullets[i].angle = 2 * PI - bullets[i].angle;
            break;
        case 36: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].speed >= .5)
                bullets[i].speed /= 1.1;
            else {
                shootFan(bullets[i].age, 1, 1, 37, 3, 3, 1, bullets[i].color, bullets[i].x, bullets[i].y,
                         bullets[i].angle, 2 * PI, 3.3, 11.1);
                fadeBullet(i);
            }
            break;
        case 37: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].speed >= .5)
                bullets[i].speed /= 1.1;
            else {
                shootFan(bullets[i].age, 1, 1, 1, 6, 6, 0, bullets[i].color, bullets[i].x, bullets[i].y,
                         bullets[i].angle, 2 * PI, 2.5, 7.5);
                fadeBullet(i);
            }
            break;
        case 38: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].age >= 30)
                bullets[i].speed += .0245;
            break;
        case 39: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].x < 32.) {
                bullets[i].x = 416.;
                bullets[i].motion = 1;
            } else if (bullets[i].x > 416.) {
                bullets[i].x = 32.;
                bullets[i].motion = 1;
            }
            if (bullets[i].y > 464.) {
                bullets[i].y = 16.;
                bullets[i].motion = 1;
            }
            break;
        case 40: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            bullets[i].speed += .045;
            break;
        case 41: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].angle != PI / 2 && (bullets[i].x <= 48. || bullets[i].x >= 400.))
                bullets[i].angle = PI / 2;
            if (bullets[i].angle == PI / 2) {
                if (runData.difficulty == 0) {
                    shootFan(bullets[i].age, 10, 30, 42, 1, 2, 1, bullets[i].color, bullets[i].x,
                             bullets[i].y, bullets[i].x < 224. ? 0. : PI, 0., 1.2, 3.5);
                } else if (runData.difficulty == 1) {
                    shootFan(bullets[i].age, 10, 30, 42, 3, 3, 1, bullets[i].color, bullets[i].x,
                             bullets[i].y, bullets[i].x < 224. ? 0. : PI, 0., 1.0, 4.0);
                } else {
                    shootFan(bullets[i].age, 10, 30, 42, 5, 5, 1, bullets[i].color, bullets[i].x,
                             bullets[i].y, bullets[i].x < 224. ? 0. : PI, 0., 0.8, 4.5);
                }
            }
            break;
        case 42:
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += 1.;
            break;
        case 43: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].age % 8 == 0 && bullets[i].age > 8)
                shootFan(bullets[i].age, 1, 1, 10, 3, 12, 0, frameCounter % 7, bullets[i].x, bullets[i].y,
                         .8 * PI, .18 * PI, 1., 1.5);
            break;
        case 44: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].age % 8 == 0 && bullets[i].age > 8)
                shootFan(bullets[i].age, 1, 1, 10, 3, 12, 0, frameCounter % 7, bullets[i].x, bullets[i].y,
                         .2 * PI, .18 * PI, 1., 1.5);
            break;
        case 45: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].x < 32. || bullets[i].x > 416.) {
                if (runData.difficulty == 0) {
                    sweepLaser(bullets[i].age, 1, 1, 1, 0, 1, 1, 1, bullets[i].color, bullets[i].x,
                               bullets[i].y, PI - bullets[i].angle, 0., bullets[i].speed, 60.0, 6.0);
                } else if (runData.difficulty == 1) {
                    sweepLaser(bullets[i].age, 1, 1, 1, 0, 1, 1, 1, bullets[i].color, bullets[i].x,
                               bullets[i].y, PI - bullets[i].angle, 0., bullets[i].speed, 70.0, 8.0);
                } else {
                    sweepLaser(bullets[i].age, 1, 1, 1, 0, 1, 1, 1, bullets[i].color, bullets[i].x,
                               bullets[i].y, PI - bullets[i].angle, 0., bullets[i].speed, 80.0, 10.0);
                }
                fadeBullet(i);
            }
            if (bullets[i].y < 16.) {
                if (runData.difficulty == 0) {
                    sweepLaser(bullets[i].age, 1, 1, 1, 0, 1, 1, 1, bullets[i].color, bullets[i].x,
                               bullets[i].y, 2 * PI - bullets[i].angle, 0., bullets[i].speed, 60.0, 6.0);
                } else if (runData.difficulty == 1) {
                    sweepLaser(bullets[i].age, 1, 1, 1, 0, 1, 1, 1, bullets[i].color, bullets[i].x,
                               bullets[i].y, 2 * PI - bullets[i].angle, 0., bullets[i].speed, 70.0, 8.0);
                } else {
                    sweepLaser(bullets[i].age, 1, 1, 1, 0, 1, 1, 1, bullets[i].color, bullets[i].x,
                               bullets[i].y, 2 * PI - bullets[i].angle, 0., bullets[i].speed, 80.0, 10.0);
                }
                fadeBullet(i);
            }
            break;
        case 46: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].x < 32. || bullets[i].x > 416.) {
                sweepLaser(bullets[i].age, 1, 1, 1, 0, 1, 1, 1, bullets[i].color, bullets[i].x, bullets[i].y,
                           PI - bullets[i].angle, 0., bullets[i].speed, 60.0, 6.0);
                fadeBullet(i);
            }
            if (bullets[i].y < 16.) {
                sweepLaser(bullets[i].age, 1, 1, 1, 0, 1, 1, 1, bullets[i].color, bullets[i].x, bullets[i].y,
                           2 * PI - bullets[i].angle, 0., bullets[i].speed, 60.0, 6.0);
                fadeBullet(i);
            }
            break;
        case 47:
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += bullets[i].speed;
            break;
        case 48:
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed * .5;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
            break;
        case 49: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].x < 32. || bullets[i].x > 416.) {
                --bullets[i].kind;
                bullets[i].angle = PI - bullets[i].angle;
                if (bullets[i].kind < 0) {
                    bullets[i].kind = 0;
                    bullets[i].motion = 1;
                }
                shootFan(bullets[i].age, 1, 1, bullets[i].motion, 3, 1, bullets[i].kind, bullets[i].color,
                         bullets[i].x, bullets[i].y, bullets[i].angle, .672876 * PI,
                         bullets[i].speed / 5. * 3., 0.);
                fadeBullet(i);
            }
            if (bullets[i].y < 16.) {
                --bullets[i].kind;
                bullets[i].angle = 2 * PI - bullets[i].angle;
                if (bullets[i].kind < 0) {
                    bullets[i].kind = 0;
                    bullets[i].motion = 1;
                }
                shootFan(bullets[i].age, 1, 1, bullets[i].motion, 3, 1, bullets[i].kind, bullets[i].color,
                         bullets[i].x, bullets[i].y, bullets[i].angle, .672876 * PI,
                         bullets[i].speed / 5. * 3., 0.);
                fadeBullet(i);
            }
            break;
        case 50: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].x < 32. || bullets[i].x > 416.) {
                bullets[i].motion = 1;
                bullets[i].kind = 0;
                bullets[i].angle = (runData.x > bullets[i].x ? 0. : 1.) * PI;
            }
            if (bullets[i].y < 16. || bullets[i].y > 464.) {
                bullets[i].motion = 1;
                bullets[i].kind = 0;
                bullets[i].angle = (runData.y > bullets[i].y ? .5 : 1.5) * PI;
            }
            break;
        case 51: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].x < 32. || bullets[i].x > 416.) {
                sweepLaser(bullets[i].age, 1, 1, 1, 0, 1, 1, 2, bullets[i].color, bullets[i].x, bullets[i].y,
                           (runData.x > bullets[i].x ? 0. : 1.) * PI, 0., bullets[i].speed / 5. * 3., 67.0,
                           8.0);
                fadeBullet(i);
            }
            if (bullets[i].y < 16. || bullets[i].y > 464.) {
                sweepLaser(bullets[i].age, 1, 1, 1, 0, 1, 1, 2, bullets[i].color, bullets[i].x, bullets[i].y,
                           (runData.y > bullets[i].y ? .5 : 1.5) * PI, 0., bullets[i].speed / 5. * 3., 67.0,
                           8.0);
                fadeBullet(i);
            }
            break;
        case 52: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].age < 25)
                bullets[i].speed /= 1.125;
            if (bullets[i].age > 35)
                bullets[i].speed += .175;
            break;
        case 53: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if ((bullets[i].x < 32. || bullets[i].x > 416. || bullets[i].y < 16.) && lasers[i].y < 432.) {
                shootFan(bullets[i].age, 1, 1, 1, 1, 1, 0, bullets[i].color, bullets[i].x, bullets[i].y,
                         aimPlayerFrom(runData, bullets[i].x, bullets[i].y), 0., bullets[i].speed, 0.);
                fadeBullet(i);
            }
            break;
        case 54:
            bullets[i].angle += .0035 * PI;
            {
                bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
                bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
            }
            break;
        case 55:
            bullets[i].angle -= .0035 * PI;
            {
                bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
                bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
            }
            break;
        case 56: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            bullets[i].speed += .01;
            break;
        case 57: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].age < 12)
                bullets[i].speed /= 1.12;
            break;
        case 58: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            bullets[i].speed += .067;
            if (distanceBetween(bullets[i].x, bullets[i].y, boss.x, boss.y) <= 50.) {
                switch (bullets[i].color) {
                    case 0:
                        shootFan(bullets[i].age, 1, 1, 1, 1, 3, 2, 0, bullets[i].x, bullets[i].y,
                                 aimPlayerFrom(runData, bullets[i].x, bullets[i].y), 0., bullets[i].speed * .7, bullets[i].speed * .9);
                        break;
                    case 2:
                        sweepLaser(bullets[i].age, 1, 1, 1, 0, 1, 3, 1, 2, bullets[i].x, bullets[i].y,
                                   aimPlayerFrom(runData, bullets[i].x, bullets[i].y), .4 * PI, bullets[i].speed * .8, 67.0, 8.0);
                        break;
                    case 4:
                        shootFan(bullets[i].age, 1, 1, 1, 9, 1, 0, 4, bullets[i].x, bullets[i].y,
                                 aimPlayerFrom(runData, bullets[i].x, bullets[i].y), 2 * PI, bullets[i].speed * .6, 0.);
                        break;
                }
                fadeBullet(i);
            }
            break;
        case 59: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].age < 20)
                bullets[i].speed /= 1.12;
            if (bullets[i].age == 21)
                bullets[i].speed = 0.;
            if (bullets[i].age == 60) {
                bullets[i].motion = 1;
                double base = aimPlayerFrom(runData, bullets[i].x, bullets[i].y) - .06 * PI;
                bullets[i].angle = base + randomFloat(.12) * PI;
                bullets[i].speed = 3.2 + randomFloat(3.2);
            }
            break;
        case 60: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].age > 24)
                bullets[i].speed += .01371;
            break;
        case 61: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].age < 20)
                bullets[i].speed /= 1.12;
            if (bullets[i].age == 21)
                bullets[i].speed = 0.;
            if (bullets[i].age == 40)
                bullets[i].angle += (1.15 * PI - .005 * PI) + randomFloat(.01) * PI;
            if (bullets[i].age >= 41 && bullets[i].age <= 67)
                bullets[i].speed += .0821;
            break;
        case 62: {
            bullets[i].x += cos(bullets[i].angle) * bullets[i].speed;
            bullets[i].y += sin(bullets[i].angle) * bullets[i].speed;
        }
            if (bullets[i].age < 20)
                bullets[i].speed /= 1.12;
            if (bullets[i].age == 21)
                bullets[i].speed = 0.;
            if (bullets[i].age == 40)
                bullets[i].angle += .845 * PI + randomFloat(.01) * PI;
            if (bullets[i].age >= 41 && bullets[i].age <= 67)
                bullets[i].speed += .0821;
            break;
    }
    ++bullets[i].age;
    bullets[i].extra += .064;
    if (bullets[i].x < -32. || bullets[i].x > 480. || bullets[i].y < -48. || bullets[i].y > 528.)
        bullets[i] = emptyBullet;
}

#include "aim-player.inl"

void moveLaser(int i) {
    const int age = lasers[i].age;
    if (age >= 16) {
        switch (lasers[i].motion) {
            case 1: {
                lasers[i].x += cos(lasers[i].angle) * lasers[i].speed;
                lasers[i].y += sin(lasers[i].angle) * lasers[i].speed;
            } break;
            case 2:
                lasers[i].angle += 0.008 * PI;
                break;
            case 3:
                if (age >= 60)
                    fadeLaser(i);
                break;
            case 4:
                if (age >= 20)
                    fadeLaser(i);
                break;
            case 5:
                if (age >= 8)
                    fadeLaser(i);
                break;
            case 6:
                lasers[i].y += lasers[i].speed;
                if (age >= 200)
                    fadeLaser(i);
                break;
            case 7:
                if (age >= 100)
                    fadeLaser(i);
                break;
            case 8: {
                lasers[i].x += cos(lasers[i].angle) * lasers[i].speed;
                lasers[i].y += sin(lasers[i].angle) * lasers[i].speed;
            }
                if (age > 8) {
                    if (lasers[i].width > 80.)
                        lasers[i].width -= 4.;
                    if (lasers[i].length > 80.)
                        lasers[i].length -= 4.;
                }
                break;
            case 9: {
                lasers[i].x += cos(lasers[i].angle) * lasers[i].speed;
                lasers[i].y += sin(lasers[i].angle) * lasers[i].speed;
            }
                if (age < 30)
                    lasers[i].speed /= 1.12;
                break;
            case 10:
                if ((lasers[i].age - 30) % 30 < 15 || lasers[i].age < 30 || lasers[i].age > 150) {
                    lasers[i].x += cos(lasers[i].angle) * lasers[i].speed;
                    lasers[i].y += sin(lasers[i].angle) * lasers[i].speed;
                }
                if ((lasers[i].age - 30) % 30 == 0 && lasers[i].age > 30 && lasers[i].age <= 150)
                    lasers[i].speed *= -1.;
                break;
            case 11:
                lasers[i].angle += 0.0048 * PI;
                {
                    lasers[i].x += cos(lasers[i].angle) * lasers[i].speed;
                    lasers[i].y += sin(lasers[i].angle) * lasers[i].speed;
                }
                break;
            case 12:
                lasers[i].angle -= 0.0048 * PI;
                {
                    lasers[i].x += cos(lasers[i].angle) * lasers[i].speed;
                    lasers[i].y += sin(lasers[i].angle) * lasers[i].speed;
                }
                break;
            case 13:
                fadeLaser(i);
                break;
            case 14: {
                lasers[i].x += cos(lasers[i].angle) * lasers[i].speed;
                lasers[i].y += sin(lasers[i].angle) * lasers[i].speed;
            }
                if ((lasers[i].x < 32 || lasers[i].x > 416 || lasers[i].y < 16) && lasers[i].y < 432) {
                    sweepLaser(age, 1, 1, 1, 0, 1, 1, 2, (lasers[i].color + 2) % 7, lasers[i].x, lasers[i].y,
                               atan2(runData.y - lasers[i].y, runData.x - lasers[i].x), 0.,
                               lasers[i].speed * 1.5, lasers[i].width, lasers[i].length);
                    fadeLaser(i);
                }
                break;
            case 15:
                if (age >= 2)
                    fadeLaser(i);
                break;
            case 16: {
                lasers[i].x += cos(lasers[i].angle) * lasers[i].speed;
                lasers[i].y += sin(lasers[i].angle) * lasers[i].speed;
            }
                if (age < 30)
                    lasers[i].speed /= 1.125;
                break;
            case 17:
                if (age >= 25)
                    fadeLaser(i);
                break;
        }
    }
    ++lasers[i].age;
    if (lasers[i].x < -32. || lasers[i].x > 480. || lasers[i].y < -48. || lasers[i].y > 528.)
        lasers[i].active = 0;
}
