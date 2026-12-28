#include "GV.h"



void simulateField() {
    int i, j, k, enemy;
    int target = -1, awards = 0;
    double aimDistances[2], bearing[4];
    aimDistances[0] = 0.;
    advanceItems();
    if (runData.flash > 0)
        runData.flash /= 2;
    if (ringScale > 1.)
        ringScale -= .125;
    else if (ringScale < 1.)
        ringScale = 1.;
    ringAngle += .035;
    if (bombTimer <= 0)
        sceneryAngle += .005;
    else if (runData.lives % 2 == 0)
        sceneryAngle -= .075;
    else
        sceneryAngle += .075;
    if (runData.power >= 999 && runData.stage != 10 && runFrame % 50 == 0 && !noRescue)
        spawnEffect(5, 2, runData.x, runData.y);
    if (GetNowCount() - runStarted >= 1000) {
        runStarted = GetNowCount();
        ++boards[runData.ship + runData.difficulty * 2].time[2];
        for (i = 2; 0 < i; --i) {
            if (boards[runData.ship + runData.difficulty * 2].time[i] >= 60) {
                ++boards[runData.ship + runData.difficulty * 2].time[i - 1];
                boards[runData.ship + runData.difficulty * 2].time[i] -= 60;
            }
        }
        if (!endPractice) {
            ++runData.seconds;
            if (runData.seconds >= 60) {
                ++runData.minutes;
                runData.seconds -= 60;
            }
        }
    }
    if (runData.stage != 10) {
        for (i = 0; i < 5; ++i) {
            Points threshold = 100000000;
            for (j = 0; j < i; ++j)
                threshold *= 100;
            if (runData.score >= threshold && !extends[i]) {
                if (awards <= 1)
                    PlaySoundMem(sounds[6], DX_PLAYTYPE_BACK);
                if (runData.lives >= 16)
                    ++runData.bombs;
                else
                    ++runData.lives;
                ++awards;
                extends[i] = 1;
            }
        }
    }
    for (k = 0; k < 12; ++k) {
        for (i = 0; i < 12; ++i) {
            if (playerShots[k * 12 + i].active) {
                playerShots[k * 12 + i].x +=
                    cos(playerShots[k * 12 + i].angle) * playerShots[k * 12 + i].speed;
                playerShots[k * 12 + i].y +=
                    sin(playerShots[k * 12 + i].angle) * playerShots[k * 12 + i].speed;
                if (runData.ship == 1 && k >= 2) {
                    if (boss.active) {
                        playerShots[k * 12 + i].angle =
                            atan2(int(boss.y) + GetRand(24) - 12 - playerShots[k * 12 + i].y,
                                  int(boss.x) + GetRand(24) - 12 - playerShots[k * 12 + i].x);
                    } else {
                        for (j = 0; j < 128; ++j) {
                            if (enemies[j].active && enemies[j].kind + 1 <= 7) {
                                aimDistances[1] = pow(pow(enemies[j].y - playerShots[k * 12 + i].y, 2.) +
                                                          pow(enemies[j].x - playerShots[k * 12 + i].x, 2.),
                                                      .5);
                                if (aimDistances[0] > aimDistances[1] || aimDistances[0] == 0.) {
                                    aimDistances[0] = aimDistances[1];
                                    target = j;
                                }
                            }
                        }
                        if (target > -1) {
                            playerShots[k * 12 + i].angle =
                                atan2(int(enemies[target].y) + GetRand(24) - 12 - playerShots[k * 12 + i].y,
                                      int(enemies[target].x) + GetRand(24) - 12 - playerShots[k * 12 + i].x);
                        }
                    }
                }
                if (playerShots[k * 12 + i].x < 0. || playerShots[k * 12 + i].x > 448. ||
                    playerShots[k * 12 + i].y < 0. || playerShots[k * 12 + i].y > 504.)
                    playerShots[k * 12 + i] = emptyShot;
            }
            if (playerShots[k * 12 + i].impact) {
                playerShots[k * 12 + i].impactY -= 2.;
                ++playerShots[k * 12 + i].age;
                if (playerShots[k * 12 + i].age >= 8)
                    playerShots[k * 12 + i] = emptyShot;
            }
        }
    }
    for (enemy = 0; enemy < 128; ++enemy) {
        if (enemies[enemy].active) {
            moveEnemy(enemy);
            if (!bulletLimitHit)
                enemyVolley(enemy);
            if (enemies[enemy].kind + 1 <= 7 || (enemies[enemy].kind + 1 == 8 && runData.ship == 1) ||
                (enemies[enemy].kind + 1 == 9 && runData.ship == 0)) {
                if (pow(pow(enemies[enemy].x - runData.x, 2.) + pow(enemies[enemy].y - runData.y, 2.), .5) <=
                    (enemies[enemy].kind + 1 <= 7 ? 10 : 30)) {
                    if (immunity >= 0 && !hitPending) {
                        PlaySoundMem(sounds[0], DX_PLAYTYPE_BACK);
                        hitPending = 1;
                    }
                }
                for (k = 0; k < 12; ++k) {
                    for (j = 0; j < 12; ++j) {
                        if (playerShots[k * 12 + j].active &&
                            pow(pow(enemies[enemy].x - playerShots[k * 12 + j].x, 2.) +
                                    pow(enemies[enemy].y - playerShots[k * 12 + j].y, 2.),
                                .5) <= 30.) {
                            enemies[enemy].hp -= playerShots[k * 12 + j].damage;
                            addScore((Score(runData.chain) + 1) * (Score(runData.captures) + 1) *
                                     (Score(runData.power) + 1) * runData.stage * runData.stage * 20);
                            PlaySoundMem(sounds[2], DX_PLAYTYPE_BACK);
                            playerShots[k * 12 + j].active = 0;
                            playerShots[k * 12 + j].impact = 1;
                            playerShots[k * 12 + j].age = 0;
                            playerShots[k * 12 + j].impactX = playerShots[k * 12 + j].x;
                            playerShots[k * 12 + j].impactY = playerShots[k * 12 + j].y;
                            playerShots[k * 12 + j].x = 0;
                            playerShots[k * 12 + j].y = 0;
                        }
                    }
                }
            }
            if (enemies[enemy].kind + 1 <= 7 || boss.active) {
                if (bossScene)
                    enemies[enemy].hp = -1;
                else {
                    if (whiteBomb[0])
                        enemies[enemy].hp -= 1000 + runData.chain / 2;
                    if (whiteBomb[1])
                        enemies[enemy].hp -= 1 + runData.chain / 500;
                }
            }
            enemyDefeated(enemy);
        }
    }
    if (boss.active) {
        advanceBoss();
        bossVolley();
        if (pow(pow(boss.x - runData.x, 2.) + pow(boss.y - runData.y, 2.), .5) <= 24.) {
            if (immunity >= 0 && !hitPending) {
                PlaySoundMem(sounds[0], DX_PLAYTYPE_BACK);
                hitPending = 1;
            }
        }
        for (j = 0; j < 12; ++j) {
            for (k = 0; k < 12; ++k) {
                if (playerShots[j * 12 + k].active) {
                    if ((boss.spell == 13 || boss.spell == 19 || boss.spell == 27 || boss.spell == 39 ||
                         boss.spell == 40 || boss.id == 16) &&
                        bombTimer > 0)
                        continue;
                    if (pow(pow(boss.y - playerShots[j * 12 + k].y, 2.) +
                                pow(boss.x - playerShots[j * 12 + k].x, 2.),
                            .5) <= 60.) {
                        if (boss.frame >= 30 &&
                            (!(boss.spell == 19 || boss.spell == 27 || (boss.id == 16 && boss.spell > 0)) ||
                             !immunity))
                            boss.hp -= playerShots[j * 12 + k].damage;
                        addScore((Score(runData.chain) + 1) * (Score(runData.captures) + 1) *
                                 (Score(runData.power) + 1) * runData.stage * runData.stage * 20);
                        PlaySoundMem(sounds[2], DX_PLAYTYPE_BACK);
                        playerShots[j * 12 + k].active = 0;
                        playerShots[j * 12 + k].impact = 1;
                        playerShots[j * 12 + k].age = 0;
                        playerShots[j * 12 + k].impactX = playerShots[j * 12 + k].x;
                        playerShots[j * 12 + k].impactY = playerShots[j * 12 + k].y;
                        playerShots[j * 12 + k].x = 0;
                        playerShots[j * 12 + k].y = 0;
                    }
                }
            }
        }
        if (boss.pixels < 50 && !hpPitch[0]) {
            SetFrequencySoundMem(22050, sounds[2]);
            hpPitch[0] = 1;
        } else if (boss.pixels < 100 && !hpPitch[1]) {
            SetFrequencySoundMem(33075, sounds[2]);
            hpPitch[1] = 1;
        }
        if (boss.spell != 27 && runData.difficulty != 3) {
            if (whiteBomb[0])
                boss.hp -= 1000 + runData.chain / 2;
            if (whiteBomb[1])
                boss.hp -= 1 + runData.chain / 500;
        }
    }
    for (i = 0; 8192 > i; ++i) {
        if (bullets[i].active) {
            moveBullet(i);
            if (!bullets[i].grazed &&
                pow(pow(bullets[i].x - runData.x, 2.) + pow(bullets[i].y - runData.y, 2.), .5) <=
                    bullets[i].radius * (runData.power >= 999 ? 9 : 8) / ((bullets[i].kind + 1) / 2 + 1)) {
                PlaySoundMem(sounds[4], DX_PLAYTYPE_BACK);
                spawnParticle();
                bullets[i].grazed = 1;
                runData.graze += 1;
                runData.flash += 1;
            }
            if (pow(pow(bullets[i].x - runData.x, 2.) + pow(bullets[i].y - runData.y, 2.), .5) <=
                bullets[i].radius) {
                if (immunity >= 0 && !hitPending && bullets[i].age >= 4) {
                    PlaySoundMem(sounds[0], DX_PLAYTYPE_BACK);
                    hitPending = 1;
                }
                fadeBullet(i);
            }
            if (!boss.flag) {
                if (eraseBullets[0])
                    fadeBullet(i);
                if (eraseBullets[1]) {
                    scatterItems(1, 8, bullets[i].x, bullets[i].y, 0., 0.);
                    fadeBullet(i);
                }
            }
        } else if (bullets[i].fading) {
            ++bullets[i].fadeAge;
            if (bullets[i].fadeAge > 16)
                bullets[i] = emptyBullet;
        }
    }
    for (i = 0; i < 2048; ++i) {
        if (lasers[i].active) {
            if (lasers[i].delay <= 0) {
                moveLaser(i);
                if (!lasers[i].fading) {
                    if (lasers[i].age < 16) {
                        if (lasers[i].fixed == 0)
                            lasers[i].length += lasers[i].growth;
                        else if (lasers[i].fixed == 1)
                            lasers[i].width += lasers[i].growth;
                    }
                    for (j = 0; j < 2; ++j) {
                        bearing[0] = atan2(runData.y - (lasers[i].y + sin(lasers[i].angle - (1 - j) * PI) *
                                                                          (lasers[i].width / 12.)),
                                           runData.x - (lasers[i].x + cos(lasers[i].angle - (1 - j) * PI) *
                                                                          (lasers[i].width / 12.)));
                        bearing[1] = atan2(
                            runData.y - (lasers[i].y +
                                         sin(lasers[i].angle) *
                                             (lasers[i].width + (j == 0 ? 1 : -1) * (lasers[i].width / 12.))),
                            runData.x - (lasers[i].x + cos(lasers[i].angle) *
                                                           (lasers[i].width +
                                                            (j == 0 ? 1 : -1) * (lasers[i].width / 12.))));
                        bearing[2] = atan2(
                            runData.y - (lasers[i].y + sin(lasers[i].angle - PI / 2) *
                                                           (lasers[i].length * .5 * (j == 0 ? 3.25 : .75))),
                            runData.x - (lasers[i].x + cos(lasers[i].angle - PI / 2) *
                                                           (lasers[i].length * .5 * (j == 0 ? 3.25 : .75))));
                        bearing[3] = atan2(
                            runData.y - (lasers[i].y + sin(lasers[i].angle + PI / 2) *
                                                           (lasers[i].length * .5 * (j == 0 ? 3.25 : .75))),
                            runData.x - (lasers[i].x + cos(lasers[i].angle + PI / 2) *
                                                           (lasers[i].length * .5 * (j == 0 ? 3.25 : .75))));
                        for (k = 0; 4 > k; ++k)
                            if (bearing[k] < 0.)
                                bearing[k] += 2 * PI;
                        if (lasers[i].angle < 0.)
                            lasers[i].angle += 2 * PI;
                        if (lasers[i].angle > 2 * PI)
                            lasers[i].angle = fmod(lasers[i].angle, 2 * PI);
                        if (bearing[0] + (bearing[0] <= PI / 2 && bearing[0] + 1.5 * PI <= lasers[i].angle
                                              ? 2 * PI
                                              : 0.) >=
                                lasers[i].angle - PI / 2 &&
                            bearing[0] - (bearing[0] >= 1.5 * PI && bearing[0] - 1.5 * PI >= lasers[i].angle
                                              ? 2 * PI
                                              : 0.) <=
                                lasers[i].angle + PI / 2 &&
                            bearing[1] + (bearing[1] <= PI ? PI : -PI) >=
                                lasers[i].angle - PI / 2 +
                                    (bearing[1] <= PI && bearing[1] + PI / 2 >= lasers[i].angle   ? 2 * PI
                                     : bearing[1] >= PI && bearing[1] + PI / 2 <= lasers[i].angle ? -2 * PI
                                                                                                  : 0.) &&
                            bearing[1] + (bearing[1] <= PI ? PI : -PI) <=
                                lasers[i].angle + PI / 2 +
                                    (bearing[1] <= PI && bearing[1] + PI / 2 >= lasers[i].angle   ? 2 * PI
                                     : bearing[1] >= PI && bearing[1] + PI / 2 <= lasers[i].angle ? -2 * PI
                                                                                                  : 0.) &&
                            bearing[2] >=
                                lasers[i].angle - (bearing[2] <= PI && lasers[i].angle >= PI ? 2 * PI : 0.) &&
                            bearing[2] <= lasers[i].angle + PI -
                                              (bearing[2] <= PI && lasers[i].angle >= PI ? 2 * PI : 0.) &&
                            bearing[3] >= lasers[i].angle - PI +
                                              (bearing[3] >= PI && lasers[i].angle <= PI ? 2 * PI : 0.) &&
                            bearing[3] <=
                                lasers[i].angle + (bearing[3] >= PI && lasers[i].angle <= PI ? 2 * PI : 0.)) {
                            if (j == 0) {
                                PlaySoundMem(sounds[4], DX_PLAYTYPE_BACK);
                                spawnParticle();
                                runData.graze += 3;
                                runData.flash += 3;
                            } else if (lasers[i].length > 1.) {
                                if (immunity >= 0 && !hitPending) {
                                    PlaySoundMem(sounds[0], DX_PLAYTYPE_BACK);
                                    hitPending = 1;
                                }
                            }
                        }
                    }
                }
            } else
                --lasers[i].delay;
            if (!boss.flag) {
                if (eraseLasers[0])
                    fadeLaser(i);
                if (eraseLasers[1]) {
                    if (lasers[i].length > 1.) {
                        for (j = 0; j < lasers[i].width * .25; ++j)
                            scatterItems(1, 8, lasers[i].x + cos(lasers[i].angle) * (j * 4),
                                         lasers[i].y + sin(lasers[i].angle) * (j * 4), 0., 0.);
                    }
                    fadeLaser(i);
                }
            }
        } else if (lasers[i].fading) {
            ++lasers[i].fadeAge;
            if (lasers[i].fixed == 0) {
                lasers[i].length -= lasers[i].growth;
                if (lasers[i].length < 0.)
                    lasers[i].length = 0.;
            } else if (lasers[i].fixed == 1) {
                lasers[i].width -= lasers[i].growth;
                if (lasers[i].width < 0.)
                    lasers[i].width = 0.;
            }
            if (lasers[i].fadeAge >= 16)
                lasers[i] = emptyLaser;
        }
    }
    for (i = 0; i < 2; ++i) {
        if (whiteBomb[i])
            whiteBomb[i] = 0;
        if (eraseBullets[i])
            eraseBullets[i] = 0;
        if (eraseLasers[i])
            eraseLasers[i] = 0;
    }
    if (bossScene)
        bossScene = 0;
    if (bulletLimitHit)
        bulletLimitHit = 0;
    for (i = 0; i < 32; ++i) {
        if (effects[i].active) {
            ++effects[i].age;
            switch (effects[i].kind) {
                case 2:
                case 3:
                    if (effects[i].age > 30 * effects[i].variant)
                        effects[i].active = 0;
                    break;
                case 4:
                case 5:
                case 15:
                    if (effects[i].age > 25 * effects[i].variant)
                        effects[i].active = 0;
                    break;
                default:
                    if (effects[i].age > 20 * effects[i].variant)
                        effects[i].active = 0;
                    break;
            }
        }
    }
    for (i = 0; i < 1024; ++i) {
        if (sparks[i].active) {
            ++sparks[i].age;
            sparks[i].x += cos(sparks[i].heading) * (sparks[i].speed - sparks[i].age * .125);
            sparks[i].y += sin(sparks[i].heading) * (sparks[i].speed - sparks[i].age * .125);
            if (sparks[i].age > 16)
                sparks[i].active = 0;
        }
    }
    updateScore();
    if (playTimer.active && !paused)
        ++playTimer.frame;
    if (!boss.active)
        ++stageFrame;
    ++runFrame;
}
