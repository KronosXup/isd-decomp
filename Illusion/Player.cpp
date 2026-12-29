#include "GV.h"

void configureShot() {
    runData.mainCount = 2;
    runData.secondaryCount = 0;
    runData.special = 0;
    for (int i = 0; i < runData.level; ++i) {
        switch (i) {
            case 0:
            case 2:
            case 4:
                runData.mainCount += 2;
                break;
            case 1:
            case 5:
                runData.special += 2;
                break;
            case 3:
                runData.secondaryCount += 2;
                break;
            case 6:
                runData.mainCount += 2;
                runData.secondaryCount += 2;
                break;
            case 7:
                runData.mainCount += 2;
                runData.secondaryCount += 2;
                runData.special += 4;
                break;
            case 8:
                if (runData.ship == 0)
                    runData.secondaryCount += 4;
                runData.special += 4;
                break;
        }
    }
}

void updatePower() {
    int levels[] = {8, 16, 32, 48, 64, 80, 96, 128, 256, 999};
    for (int i = 0; i < 10; ++i) {
        if (runData.power >= levels[i] && !powerLevels[i]) {
            if (stageFrame > 0 && !CheckSoundMem(sounds[14])) {
                PlaySoundMem(sounds[14], DX_PLAYTYPE_BACK);
                spawnEffect(4, 2, runData.x, runData.y);
            }
            ++runData.level;
            powerLevels[i] = 1;
            configureShot();
        } else if (runData.power < levels[i] && powerLevels[i]) {
            --runData.level;
            powerLevels[i] = 0;
            configureShot();
        }
    }
}

void fireStraight(int color, int damage, double speed) {
    double whiteX[] = {-8, 8, -11, 11, -14, 14, -17, 17, -12, 12, -6, 6};
    double whiteY[] = {0, 0, 4, 4, 8, 8, 6, 6, -3, -3, -6, -6};
    double spread[2][12] = {{1.5, 1.5, 1.47, 1.53, 1.44, 1.56, 1.41, 1.59, 1.38, 1.62, 1.45, 1.55},
                            {1.5, 1.5, 1.49, 1.51, 1.48, 1.52, 1.47, 1.53, 1.515, 1.485, 1.525, 1.475}};
    double blackX[] = {-8, 8, -24, 24, -16, 16, -4, 4, -16, 16, -24, 24};
    double blackY[] = {0, 0, 12, 12, 18, 18, 24, 24, 18, 18, 12, 12};
    for (int i = 0; i < runData.mainCount; ++i) {
        for (int j = 0; j < 12; ++j) {
            if (!playerShots[i * 12 + j].active && !playerShots[i * 12 + j].impact) {
                playerShots[i * 12 + j].active = 1;
                playerShots[i * 12 + j].color = char(color);
                playerShots[i * 12 + j].speed = runData.special + speed;
                if (runData.ship == 0) {
                    playerShots[i * 12 + j].x = runData.x + whiteX[i];
                    playerShots[i * 12 + j].y = runData.y + whiteY[i];
                    playerShots[i * 12 + j].angle = spread[runData.focus][i] * PI;
                    playerShots[i * 12 + j].damage = char(damage + runData.secondaryCount);
                } else if (runData.ship == 1) {
                    playerShots[i * 12 + j].x = runData.x + blackX[i];
                    playerShots[i * 12 + j].y = runData.y + blackY[i];
                    playerShots[i * 12 + j].angle = 1.5 * PI;
                    if (i >= 2)
                        playerShots[i * 12 + j].damage = char((damage + runData.secondaryCount) / 3);
                    else
                        playerShots[i * 12 + j].damage =
                            char((damage + runData.secondaryCount) * (boss.active + 2));
                }
                break;
            }
        }
    }
    PlaySoundMem(sounds[16], DX_PLAYTYPE_BACK);
}

void startBomb(int protection, int duration) {
    PlaySoundMem(sounds[3], DX_PLAYTYPE_BACK);
    --runData.bombs;
    ++runData.used;
    bombTimer = duration;
    hitPending = 0;
    immunity = -protection;
    hitAge = 0;
    if (boss.active && boss.capture && boss.frame >= 30)
        boss.capture = 0;
}

void updateWeapons() {
    double speed[2][2] = {{6., 2.5}, {5., 2.5}};
    bool focus = false, shoot = false, bomb = false;
    Byte movement = 0, action = 0;
    if (playbackState.watching) {
        Byte key = inputs[runFrame];
        if (key == 255)
            ended = 1;
        else {
            if (key & 16)
                focus = true;
            if (key & 32)
                shoot = true;
            if (key & 64)
                bomb = true;
            movement = key & 15;
        }
    }
    updatePower();
    if (!hitPending) {
        if (((CheckHitKey(KEY_INPUT_LSHIFT) || CheckHitKey(KEY_INPUT_RSHIFT) || padHeld[6]) &&
             !playbackState.watching) ||
            (playbackState.watching && focus)) {
            runData.focus = true;
            action += 16;
        } else {
            runData.focus = false;
            ringScale = 2.;
        }
        if (!playbackState.watching) {
            if (CheckHitKey(KEY_INPUT_DOWN) || padHeld[0]) {
                if (!reversed)
                    movement += 8;
                else
                    movement += 4;
            }
            if (CheckHitKey(KEY_INPUT_LEFT) || padHeld[1]) {
                if (!reversed)
                    movement += 1;
                else
                    movement += 2;
            }
            if (CheckHitKey(KEY_INPUT_RIGHT) || padHeld[2]) {
                if (!reversed)
                    movement += 2;
                else
                    movement += 1;
            }
            if (CheckHitKey(KEY_INPUT_UP) || padHeld[3]) {
                if (!reversed)
                    movement += 4;
                else
                    movement += 8;
            }
        }
        if (movement == 1)
            runData.x -= speed[runData.ship][runData.focus];
        if (movement == 2 || movement == 3)
            runData.x += speed[runData.ship][runData.focus];
        if (movement == 4 || movement == 12)
            runData.y -= speed[runData.ship][runData.focus];
        if (movement == 8)
            runData.y += speed[runData.ship][runData.focus];
        if (movement == 5 || movement == 13) {
            runData.x -= speed[runData.ship][runData.focus] / 1.4142135623730951;
            runData.y -= speed[runData.ship][runData.focus] / 1.4142135623730951;
        }
        if (movement == 6 || movement == 7 || movement == 14) {
            runData.x += speed[runData.ship][runData.focus] / 1.4142135623730951;
            runData.y -= speed[runData.ship][runData.focus] / 1.4142135623730951;
        }
        if (movement == 9) {
            runData.x -= speed[runData.ship][runData.focus] / 1.4142135623730951;
            runData.y += speed[runData.ship][runData.focus] / 1.4142135623730951;
        }
        if (movement == 10 || movement == 11) {
            runData.x += speed[runData.ship][runData.focus] / 1.4142135623730951;
            runData.y += speed[runData.ship][runData.focus] / 1.4142135623730951;
        }
        if (runData.x < 44.)
            runData.x = 44.;
        else if (runData.x > 404.)
            runData.x = 404.;
        if (runData.y < 32.)
            runData.y = 32.;
        else if (runData.y > 448.)
            runData.y = 448.;
        if ((((CheckHitKey(KEY_INPUT_Z) || padHeld[4]) && !playbackState.watching) ||
             (playbackState.watching && shoot)) &&
            runData.stage != 10) {
            if (runData.cooldown >= 0) {
                if (runData.ship == 0) {
                    fireStraight(frameCounter / 10 % 7, 16, 16.);
                    runData.cooldown -= 3;
                } else if (runData.ship == 1) {
                    fireStraight(frameCounter / 10 % 7, 6, 28.);
                    --runData.cooldown;
                }
            } else
                ++runData.cooldown;
            if (runData.power >= 256 && runData.stage != 10) {
                if (runData.power >= 1024) {
                    if (runFrame % 2 == 0)
                        runData.power += denseMode ? 3 : 1;
                } else if (runData.power >= 768) {
                    if (runFrame % 3 == 0)
                        runData.power += denseMode ? 3 : 1;
                } else if (runData.power >= 512) {
                    if (runFrame % 5 == 0)
                        runData.power += denseMode ? 3 : 1;
                } else if (runFrame % 7 == 0)
                    runData.power += denseMode ? 3 : 1;
            }
            action += 32;
        } else if (runData.cooldown < 0)
            ++runData.cooldown;
    }
    if (hitAge <= 8) {
        if (bombTimer <= 0) {
            if ((((CheckHitKey(KEY_INPUT_X) || padHeld[5]) && !playbackState.watching) ||
                 (playbackState.watching && bomb)) &&
                runData.bombs > 0 && runData.stage != 10) {
                int duration, protection;
                if (runData.ship == 0) {
                    duration = 210;
                    protection = duration + 36;
                } else {
                    duration = 246;
                    protection = duration + 36;
                }
                startBomb(protection, duration);
                action += 64;
                if (!runData.flag)
                    runData.flag = 1;
            }
        } else {
            --bombTimer;
            runData.bonus -= (runData.lives + 1) * 180;
            if (runData.ship == 0) {
                if (!bombTimer) {
                    PlaySoundMem(sounds[12], DX_PLAYTYPE_BACK);
                    whiteBomb[0] = 1;
                    if (!boss.active || !boss.capture)
                        eraseBullets[1] = 1;
                }
            } else if (runData.ship == 1) {
                whiteBomb[1] = 1;
                if (!bombTimer) {
                    PlaySoundMem(sounds[12], DX_PLAYTYPE_BACK);
                    if (!boss.active || !boss.capture)
                        eraseBullets[1] = 1;
                }
            }
        }
    }
    if (!runData.continues && !playbackState.watching) {
        inputs[runFrame] = movement + action;
        replayMean[runFrame] = float(1000. / float(meanFrameMs));
        replayMean[0] = (replayMean[runFrame] + runFrame * replayMean[0]) / (runFrame + 1);
    }
}

void resetContinue() {
    paused = 0;
    ended = 0;
    bossScene = 0;
    endPractice = 0;
    playbackState.saved = 0;
    continueCounter = 0;
    runData.score = 0;
    runData.high = 0;
    runData.graze = 0;
    runData.chain = 0;
    runData.bonus = 500000;
    runData.level = 0;
    runData.mainCount = 2;
    runData.secondaryCount = 0;
    runData.special = 0;
    if (!playbackState.watching)
        memset(stageSnapshots, 0, sizeof(stageSnapshots));
    memset(extends, 0, sizeof(extends));
    memset(powerLevels, 0, sizeof(powerLevels));
    memset(whiteBomb, 0, sizeof(whiteBomb));
    memset(eraseBullets, 0, sizeof(eraseBullets));
    memset(eraseLasers, 0, sizeof(eraseLasers));
    if (practiceId > 0) {
        switch (practiceId) {
            case 1:
                runData.power = practiceSelected ? 64 : 0;
                break;
            case 2:
                runData.power = practiceSelected ? 128 : 256;
                break;
            case 3:
                runData.power = practiceSelected ? 256 : 512;
                break;
            default:
                runData.power = 512;
                break;
        }
        runData.lives = 8;
        runData.bombs = 3;
    } else {
        runData.lives = 2;
        if (runData.difficulty == 3) {
            runData.power = 512;
            runData.bonus = 10000000000i64;
            memset(extends, 1, sizeof(extends));
        } else
            runData.power = 0;
        runData.bombs = 3;
        if (denseMode)
            runData.lives = 6;
    }
}

void startRun() {
    int i, j;
    stepsPerFrame = 1;
    memset(&emptyEnemy, 0, sizeof(emptyEnemy));
    memset(&emptyBullet, 0, sizeof(emptyBullet));
    memset(&emptyEffect, 0, sizeof(emptyEffect));
    memset(&emptySpark, 0, sizeof(emptySpark));
    memset(&playerShotEnd, 0, sizeof(playerShotEnd));
    memset(&emptyLaser, 0, sizeof(emptyLaser));
    memset(&emptyBoss, 0, sizeof(emptyBoss));
    memset(&emptyTimer, 0, sizeof(emptyTimer));
    memset(&emptyFinish, 0, sizeof(emptyFinish));
    resetContinue();
    for (i = 0; i < 128; ++i)
        enemies[i] = emptyEnemy;
    for (i = 0; i < 8192; ++i)
        bullets[i] = emptyBullet;
    for (i = 0; i < 32; ++i)
        effects[i] = emptyEffect;
    for (i = 0; i < 1024; ++i)
        sparks[i] = emptySpark;
    for (i = 0; i < 8192; ++i)
        items[i] = playerShotEnd;
    for (i = 0; i < 2048; ++i)
        lasers[i] = emptyLaser;
    boss = emptyBoss;
    playTimer = emptyTimer;
    result = emptyFinish;
    centerPlayer(runData);
    submenu = 0;
    for (i = 0; i < 11; ++i)
        if (CheckSoundMem(musicBank[i]) == 1)
            StopSoundMem(musicBank[i]);
    immunity = 0;
    bombTimer = 0;
    brightnessLevel = 0;
    for (i = 0; i < 144; ++i)
        playerShots[i] = emptyShot;
    ++boards[runData.ship + runData.difficulty * 2].games;
    reversed = 0;
    hitPending = 0;
    hitAge = 0;
    stageFrame = 0;
    runFrame = 0;
    runStarted = GetNowCount();
    ringScale = 2.;
    ringAngle = 0.;
    sceneryAngle = 0.;
    runData.elapsed = 0;
    runData.focus = 0;
    runData.flag = 0;
    runData.misses = 0;
    runData.used = 0;
    runData.unused = 0;
    runData.breaks = 0;
    runData.captures = 0;
    runData.seen = 0;
    runData.continues = 0;
    display.transition = 0;
    if (practiceId > 0) {
        if (practiceSelected)
            runData.stage = 9;
        else
            runData.stage = practiceId;
    } else
        runData.stage = runData.difficulty == 3 ? 7 : 1;
    if (!playbackState.watching) {
        runData.seed = GetNowCount();
        memset(inputs, 0, sizeof(inputs));
        memset(replayMean, 0, sizeof(replayMean));
        stageSnapshots[10] = runData;
    } else {
        if (menuRow >= 1 && menuRow <= 4 && !practiceId) {
            runData = stageSnapshots[menuRow - 1];
            ++runData.stage;
            runFrame = runData.segment;
            for (i = 0; i < 5; ++i) {
                Points threshold = 100000000;
                for (j = 0; j < i; ++j)
                    threshold *= 100;
                if (runData.score >= threshold && !extends[i])
                    extends[i] = 1;
            }
        } else
            runData = stageSnapshots[10];
    }
    if (practiceId > 0 && !practiceSelected) {
        runData.best = bests[runData.ship + runData.difficulty * 2][practiceId - 1].score;
        runData.bestHigh = 0;
    } else {
        runData.best = boards[runData.ship + runData.difficulty * 2].score[0];
        runData.bestHigh = boards[runData.ship + runData.difficulty * 2].high[0];
    }
}

void updatePilot() {
    if (hitPending) {
        if (hitTraining) {
            spawnEffect(1, 1, runData.x, runData.y);
            ++runData.misses;
            hitPending = 0;
            hitAge = 0;
            return;
        }
        ++hitAge;
        if (hitAge == 1) {
            if (boss.active && boss.capture && boss.frame >= 30)
                boss.capture = 0;
            spawnEffect(1, 1, runData.x, runData.y);
            bombTimer = 0;
        } else {
            if (hitAge == 9) {
                if (runData.power >= 999 && !noRescue) {
                    spawnEffect(3, 1, 224., 240.);
                    PlaySoundMem(sounds[17], DX_PLAYTYPE_BACK);
                    ++runData.breaks;
                    hitPending = 0;
                    hitAge = 0;
                    immunity = -72;
                    runData.power /= 2;
                    bossScene = 1;
                    eraseBullets[1] = 1;
                    eraseLasers[1] = 1;
                } else if (runData.bombs >= 3 && !noRescue) {
                    startBomb(141, 105);
                    runData.bombs -= 2;
                    runData.unused += 2;
                } else {
                    ++runData.misses;
                    --runData.lives;
                    runData.unused += runData.bombs;
                    if (runData.lives >= 0) {
                        if (runData.bombs < 3)
                            runData.bombs = 3;
                        runData.bonus += (runData.bonus - 50000) / -8;
                        if (runData.power >= 128) {
                            if (runData.power > 512)
                                runData.power = 512;
                            runData.power -= 64;
                            scatterItems(7, 2, runData.x, runData.y - 64., 128., 64.);
                        } else {
                            runData.power -= 16;
                            scatterItems(5, 1, runData.x, runData.y - 64., 128., 64.);
                            scatterItems(1, 2, runData.x, runData.y - 64., 128., 64.);
                        }
                        if (!runData.lives) {
                            scatterItems(2, 2, runData.x, runData.y - 64., 128., 64.);
                            scatterItems(3, 6, runData.x, runData.y - 64., 128., 64.);
                        }
                    } else {
                        runData.power = 0;
                        scatterItems(6, 7, 224., 176., 192., 96.);
                    }
                }
            }
            if (hitAge > 32) {
                eraseBullets[0] = 1;
                eraseLasers[0] = 1;
            }
            if (hitAge == 64) {
                ringScale = 2.;
                centerPlayer(runData);
                runData.focus = 0;
                hitPending = 0;
                hitAge = 0;
                immunity = -216;
            }
        }
    }
    if (immunity < 0)
        ++immunity;
}

void updateGameOver() {
    if (runData.lives < 0 || ended) {
        if (continueCounter == 0) {
            ended = 1;
            menuZoom = 12.;
            pauseCursor = 0;
            pauseAction = -1;
            if (!playbackState.watching)
                saveRecord();
            stopMusic();
        }
        if (continueCounter >= 30) {
            if (pauseAction == -1) {
                if ((keyEdge[KEY_INPUT_LSHIFT] == 1 || keyEdge[KEY_INPUT_RSHIFT] == 1 || padEdge[6] == 1) &&
                    !runData.continues && !playbackState.watching && !playbackState.saved)
                    saveReplay();
                if (keyEdge[KEY_INPUT_DOWN] == 1 || padEdge[0] == 1 ||
                    ((keyHold[208] > 10 || padHeld[0] > 10) && frameCounter % 3 == 0)) {
                    PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
                    ++pauseCursor;
                }
                if (keyEdge[KEY_INPUT_UP] == 1 || padEdge[3] == 1 ||
                    ((keyHold[200] > 10 || padHeld[3] > 10) && frameCounter % 3 == 0)) {
                    PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
                    --pauseCursor;
                }
                int first = (runData.difficulty == 3 || practiceId || playbackState.watching) ? 1 : 0;
                pauseCursor = char(loopRange(pauseCursor, first, 2));
                if (keyEdge[KEY_INPUT_Z] == 1 || keyEdge[KEY_INPUT_RETURN] == 1 || padEdge[4] == 1) {
                    PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
                    pauseAction = pauseCursor;
                } else if (keyEdge[16] == 1) {
                    pauseCursor = 1;
                    PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
                    pauseAction = pauseCursor;
                } else if (keyEdge[19] == 1) {
                    pauseCursor = 2;
                    PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
                    pauseAction = pauseCursor;
                }
            } else {
                ++continueCounter;
                menuZoom *= 1.2;
                if (continueCounter >= 50) {
                    switch (pauseAction) {
                        case 0:
                            resetContinue();
                            if (playbackState.saved)
                                playbackState.saved = 0;
                            if (runData.continues < 9)
                                ++runData.continues;
                            playStageMusic();
                            break;
                        case 1:
                            returnTitle();
                            break;
                        case 2:
                            stopSounds();
                            startRun();
                            break;
                    }
                }
            }
        } else {
            ++continueCounter;
            if (menuZoom > 1.) {
                menuZoom /= 1.1;
                if (menuZoom <= 1.)
                    menuZoom = 1.;
            }
        }
    }
}

void updatePause() {
    if (!paused) {
        if ((keyEdge[1] == 1 || padEdge[7] == 1) && runData.stage != 10) {
            paused = 1;
            continueCounter = 0;
            menuZoom = 12.;
            pauseCursor = 0;
            pauseAction = -1;
            PlaySoundMem(sounds[11], DX_PLAYTYPE_BACK);
            stopMusic();
        }
    } else {
        if (continueCounter >= 30) {
            if (pauseAction == -1) {
                if ((keyEdge[KEY_INPUT_LSHIFT] == 1 || keyEdge[KEY_INPUT_RSHIFT] == 1 || padEdge[6] == 1) &&
                    !runData.continues && !playbackState.watching && !playbackState.saved)
                    saveReplay();
                if (keyEdge[KEY_INPUT_DOWN] == 1 || padEdge[0] == 1 ||
                    ((keyHold[208] > 10 || padHeld[0] > 10) && frameCounter % 3 == 0)) {
                    PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
                    ++pauseCursor;
                }
                if (keyEdge[KEY_INPUT_UP] == 1 || padEdge[3] == 1 ||
                    ((keyHold[200] > 10 || padHeld[3] > 10) && frameCounter % 3 == 0)) {
                    PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
                    --pauseCursor;
                }
                pauseCursor = char(loopRange(pauseCursor, 0, 2));
                if (keyEdge[KEY_INPUT_Z] == 1 || keyEdge[KEY_INPUT_RETURN] == 1 || padEdge[4] == 1) {
                    PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
                    pauseAction = pauseCursor;
                } else if (keyEdge[KEY_INPUT_X] == 1 || keyEdge[1] == 1 || padEdge[5] == 1 ||
                           padEdge[7] == 1) {
                    pauseCursor = 0;
                    pauseAction = pauseCursor;
                } else if (keyEdge[16] == 1) {
                    pauseCursor = 1;
                    PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
                    pauseAction = pauseCursor;
                } else if (keyEdge[19] == 1) {
                    pauseCursor = 2;
                    PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
                    pauseAction = pauseCursor;
                }
            } else {
                ++continueCounter;
                menuZoom *= 1.2;
                if (continueCounter >= 50) {
                    switch (pauseAction) {
                        case 0:
                            paused = 0;
                            continueCounter = 0;
                            if (playbackState.saved)
                                playbackState.saved = 0;
                            playStageMusic();
                            break;
                        case 1:
                            returnTitle();
                            break;
                        case 2:
                            stopSounds();
                            startRun();
                            break;
                    }
                }
            }
        } else {
            ++continueCounter;
            if (menuZoom > 1.) {
                menuZoom /= 1.1;
                if (menuZoom <= 1.)
                    menuZoom = 1.;
            }
        }
    }
}
