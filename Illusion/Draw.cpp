#include "GV.h"

static inline double travel(int horizontal, int duration, double x, double y, double tx, double ty) {
    const double vy = ty;
    const double dx = tx - x, dy = vy - y;
    const double speed = pow(pow(dy, 2.) + pow(dx, 2.), .5) / duration;
    const double direction = directionAngle(tx - x, vy - y);
    if (horizontal == 1)
        return cos(direction) * speed;
    return sin(direction) * speed;
}







int comboColor(int color) {
    switch (color) {
        case 0:
            return SetDrawBright(255, 0, 0);
        case 1:
            return SetDrawBright(224, 128, 64);
        case 2:
            return SetDrawBright(255, 255, 0);
        case 3:
            return SetDrawBright(32, 192, 64);
        case 4:
            return SetDrawBright(64, 64, 192);
        case 5:
            return SetDrawBright(64, 192, 192);
        case 6:
            return SetDrawBright(160, 64, 192);
        default:
            return SetDrawBright(255, 255, 255);
    }
}


int scoreColor(int color) {
    switch (color) {
        case 0:
            return GetColor(255, 0, 0);
        case 1:
            return GetColor(224, 128, 64);
        case 2:
            return GetColor(255, 255, 0);
        case 3:
            return GetColor(32, 192, 64);
        case 4:
            return GetColor(64, 64, 192);
        case 5:
            return GetColor(64, 192, 192);
        case 6:
            return GetColor(160, 64, 192);
        default:
            return GetColor(255, 255, 255);
    }
}

void drawCursor(int t, double x, double y, double size) {
    if (t % 32 < 8)
        DrawRotaGraphF(float(x), float(y), size, 0., cursorFrames[t / 2 % 4], 1, 0);
    else if (t % 32 < 16)
        DrawRotaGraphF(float(x), float(y), size, 0., cursorFrames[3 - t / 2 % 4], 1, 1);
    else if (t % 32 < 24)
        DrawRotaGraphF(float(x), float(y), size, 0., cursorFrames[t / 2 % 4], 1, 1);
    else
        DrawRotaGraphF(float(x), float(y), size, 0., cursorFrames[3 - t / 2 % 4], 1, 0);
}

void RenderGame() {
    char& watching = playbackState.watching;
    int i, j, k;
    char previous;
    double light, zoom, x, y, dx[4], dy[4];
    SetDrawArea(32, 16, 416, 464);
    if (bombTimer <= 0) {
        light = backgroundLight / 100.;
        if (!boss.spell) {
            if (stageFrame <= 56)
                SetDrawBright(stageFrame * 8 - 192, stageFrame * 8 - 192, stageFrame * 8 - 192);
            if (stageFrame <= 80) {
                switch (runData.stage) {
                    case 4:
                        zoom = 21.2 - stageFrame * .25;
                        break;
                    case 5:
                        zoom = 17. - stageFrame / 5.;
                        break;
                    default:
                        zoom = 18. - stageFrame / 5.;
                        break;
                }
            } else {
                switch (runData.stage) {
                    case 4:
                        zoom = 1.2;
                        break;
                    case 5:
                        zoom = 1.;
                        break;
                    default:
                        zoom = 2.;
                        break;
                }
            }
            if (practiceId > 0 && practiceSelected) {
                previous = runData.stage;
                runData.stage = (practiceId - 1) / 2 + 1 - (practiceId >= 15 && practiceId <= 16);
            }
            switch (runData.stage) {
                case 1:
                    SetDrawBlendMode(DX_BLENDMODE_ADD, int(60. * light));
                    for (i = 0; 4 > i; ++i)
                        DrawRotaGraphF(224, float(((runFrame + i * 40) * 4) % 640 - 80), zoom, 0.,
                                       stageBackground[0], 1, 0);
                    SetDrawBlendMode(DX_BLENDMODE_ADD, int(100. * light));
                    for (i = 0; 2 > i; ++i)
                        DrawRotaGraphF(224, float((runFrame * 6 + i * 320) % 640 - 80), zoom, 0.,
                                       stageBackground[0], 1, 0);
                    if (stageFrame < 333 && !practiceId && !practiceSelected) {
                        if (stageFrame >= 300)
                            SetDrawBlendMode(DX_BLENDMODE_ADD, (333 - stageFrame) * 6);
                        else
                            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
                        for (i = 0; 2 > i; ++i)
                            DrawRotaGraphF(float((stageFrame * 13 + i * 400) % 768 - 168), 160, 1., 0.,
                                           imageLine0, 1, 0);
                        if (stageFrame >= 30) {
                            SetDrawBright(255, stageFrame % 20 < 10 ? 255 : 128,
                                          stageFrame % 20 < 10 ? 255 : 0);
                            DrawRotaGraphF(224, 160, 1., 0., imageLine1, 1, 0);
                            SetDrawBright(255, 255, 255);
                        }
                    }
                    break;
                case 2:
                    SetDrawBlendMode(DX_BLENDMODE_INVSRC, int(120. * light));
                    x = sin(runFrame * PI / 120.) * 192. + 224.;
                    y = cos(runFrame * PI / 240.) * 224. + 240.;
                    for (i = 0; 2 > i; ++i) {
                        int offset = ((runFrame + i * 105) * 8) % 1920 - 840;
                        DrawRotaGraphF(float(448. - x), float(y + offset), zoom, sceneryAngle * -3.,
                                       stageBackground[0], 1, 0);
                        DrawRotaGraphF(float(x), float(y + offset), zoom, sceneryAngle * 3.,
                                       stageBackground[0], 1, 0);
                        DrawRotaGraphF(float(x), float(256. - y + offset), zoom, sceneryAngle * 3.,
                                       stageBackground[0], 1, 0);
                        DrawRotaGraphF(float(448. - x), float(256. - y + offset), zoom, sceneryAngle * -3.,
                                       stageBackground[0], 1, 0);
                    }
                    break;
                case 3:
                    SetDrawBlendMode(DX_BLENDMODE_INVSRC, int(180. * light));
                    x = sin(runFrame * PI / 180.) * 192. + 224.;
                    y = sin(runFrame * PI / 180.) * 224. + 240.;
                    DrawRotaGraphF(float(448. - x), float(y), 1.8, sceneryAngle * -3., stageBackground[0], 1,
                                   0);
                    DrawRotaGraphF(float(x), float(480. - y), 1.8, sceneryAngle * 3., stageBackground[0], 1,
                                   0);
                    break;
                case 4:
                    x = cos(runFrame * PI / 90.) * 192. + 224.;
                    y = cos(runFrame * PI / 90.) * 224. + 240.;
                    DrawBox(32, 16, 416, 464, GetColor(int((sin(runFrame / 40.) * 24. + 24.) * light), 0, 0),
                            1);
                    SetDrawBlendMode(DX_BLENDMODE_ADD, int(140. * light));
                    DrawRotaGraphF(224, float(y), zoom, sceneryAngle * 8., stageBackground[0], 1, 0);
                    SetDrawBlendMode(3, int(80. * light));
                    DrawRotaGraphF(float(x), 240, zoom, sceneryAngle * 8., stageBackground[0], 1, 0);
                    break;
                case 5:
                    if (stageFrame <= 5100)
                        SetDrawBlendMode(DX_BLENDMODE_ADD, int(100. * light));
                    else
                        SetDrawBlendMode(DX_BLENDMODE_INVSRC, int(160. * light));
                    for (i = 0; 4 > i; ++i) {
                        SetDrawArea(i == 3 ? 224 : 32, i == 0 ? 240 : 16, i == 2 ? 224 : 416,
                                    i == 1 ? 240 : 464);
                        for (j = 0; 4 > j; ++j) {
                            for (k = 0; 4 > k; ++k) {
                                dx[k] = 224. + travel(1, 80, 224., 240.,
                                                      (i == 2   ? 32
                                                       : i == 3 ? 416
                                                                : (k == 0 || k == 3 ? 32 : 416)),
                                                      (i == 0   ? 464
                                                       : i == 1 ? 16
                                                                : (k == 0 || k == 3 ? 16 : 464))) *
                                                   (runFrame + (k / 2 - runFrame / 80 * 2 + j - 2) * 40);
                                dy[k] = 240. + travel(0, 80, 224., 240.,
                                                      (i == 2   ? 32
                                                       : i == 3 ? 416
                                                                : (k == 0 || k == 3 ? 32 : 416)),
                                                      (i == 0   ? 464
                                                       : i == 1 ? 16
                                                                : (k == 0 || k == 3 ? 16 : 464))) *
                                                   (runFrame + (k / 2 - runFrame / 80 * 2 + j - 2) * 40);
                            }
                            DrawModiGraphF(float(dx[0]), float(dy[0]), float(dx[1]), float(dy[1]),
                                           float(dx[2]), float(dy[2]), float(dx[3]), float(dy[3]),
                                           stageBackground[0], 1);
                        }
                    }
                    SetDrawArea(32, 16, 416, 464);
                    if (stageFrame > 5000 && stageFrame <= 5200) {
                        SetDrawBlendMode(
                            DX_BLENDMODE_ADD,
                            (stageFrame <= 5150 ? (stageFrame - 5000) * 2 : (5200 - stageFrame) * 2) * 2);
                        DrawBox(32, 16, 416, 464, GetColor(255, 255, 255), 1);
                    }
                    if (stageFrame > 5050 && stageFrame <= 5300) {
                        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
                        DrawStringToHandle(48, 432, "機体と同じ色の石には当たらないぞ！", GetColor(255, 0, 0),
                                           font18, 0, 0);
                    }
                    if (stageFrame > 9900) {
                        SetDrawBlendMode(DX_BLENDMODE_ADD, (stageFrame - 9900) * 2 / 2);
                        DrawBox(32, 16, 416, 464, GetColor(255, 0, 0), 1);
                    }
                    break;
                case 7:
                    if (practiceId != 16 || !practiceSelected) {
                        if (stageFrame <= 5836) {
                            SetDrawBlendMode(DX_BLENDMODE_INVSRC, int(60. * light));
                            for (i = 0; 9 > i; ++i) {
                                x = 224. + sin(runFrame * PI / (60 + i * 60)) * 192.;
                                y = ((runFrame + i * 90) * 8) % 1860 - 840;
                                DrawRotaGraphF(float(x), float(y), 1.5 - i * .25, i + sceneryAngle * 2.,
                                               stageBackground[0], 1, 0);
                                DrawRotaGraphF(float(x), float(y), 1.5 - i * .25, i - sceneryAngle * 2.,
                                               stageBackground[0], 1, 0);
                            }
                            SetDrawBlendMode(DX_BLENDMODE_ADD, int(50. * light));
                            for (i = 0; 9 > i; ++i) {
                                x = 224. - sin(runFrame * PI / (60 + i * 60)) * 192.;
                                y = 840 - ((runFrame + i * 90) * 8) % 1860;
                                DrawRotaGraphF(float(x), float(y), 1.5 - i * .25, i + sceneryAngle * 2.,
                                               stageBackground[0], 1, 0);
                                DrawRotaGraphF(float(x), float(y), 1.5 - i * .25, i - sceneryAngle * 2.,
                                               stageBackground[0], 1, 0);
                            }
                        } else if (stageFrame <= 14411) {
                            SetDrawBlendMode(DX_BLENDMODE_ADD, int(150. * light));
                            for (i = 0; 2 > i; ++i)
                                DrawRotaGraphF(224, float(((i * 72 + runFrame) * 8) % 1152 - 288), 1., 0.,
                                               imageBGEX01, 1, 0);
                            if (stageFrame >= 8000) {
                                SetDrawBlendMode(
                                    DX_BLENDMODE_INVSRC,
                                    int(((stageFrame - 8000) / 10 <= 90 ? (stageFrame - 8000) / 10 : 90) * 2 *
                                        light));
                                for (k = 0; 2 > k; ++k)
                                    DrawRotaGraphF(224, float(((k * 72 + runFrame) * 8) % 1152 - 288), 1., 0.,
                                                   imageBGEX01, 1, 0);
                            }
                        } else {
                            y = stageFrame >= 14500 && stageFrame < 15076 ? stageFrame - 14500.
                                : stageFrame >= 15076                     ? 576.
                                                                          : 0.;
                            SetDrawBlendMode(DX_BLENDMODE_ADD, int(200. * light));
                            DrawGraphF(32, float(y - 560.), imageBGEX02, 1);
                            SetDrawBlendMode(DX_BLENDMODE_ADD,
                                             int(int(sin(runFrame / 24.) * 24 + 12) * 2 * light));
                            DrawBox(32, 16, 416, 464, GetColor(255, 0, 0), 1);
                            if (stageFrame >= 14966 && stageFrame < 15200) {
                                if (stageFrame >= 15166)
                                    SetDrawBlendMode(DX_BLENDMODE_ADD, (15200 - stageFrame) * 6);
                                else
                                    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
                                for (i = 0; 2 > i; ++i)
                                    DrawRotaGraphF(float((stageFrame * 13 + i * 400) % 768 - 168), 160, 1.,
                                                   0., imageLine0, 1, 0);
                                if (stageFrame >= 30) {
                                    SetDrawBright(255, stageFrame % 20 < 10 ? 255 : 128,
                                                  stageFrame % 20 < 10 ? 255 : 0);
                                    DrawRotaGraphF(224, 160, 1., 0., imageLine2, 1, 0);
                                    SetDrawBright(255, 255, 255);
                                }
                            }
                        }
                    } else {
                        DrawGraphF(32, 16, imageBGEX02, 1);
                        SetDrawBlendMode(DX_BLENDMODE_ADD,
                                         int(int(sin(runFrame / 24.) * 24 + 12) * 2 * light));
                        DrawBox(32, 16, 416, 464, GetColor(255, 0, 0), 1);
                    }
                    if (stageFrame > 5761 && stageFrame <= 5911) {
                        SetDrawBlendMode(
                            DX_BLENDMODE_ADD,
                            (stageFrame <= 5811 ? (stageFrame - 5761) * 2 : (5911 - stageFrame) * 2) * 2);
                        DrawBox(32, 16, 416, 464, GetColor(255, 255, 255), 1);
                    }
                    if (stageFrame > 14261 && stageFrame <= 14561) {
                        SetDrawBlendMode(
                            2,
                            (stageFrame <= 14361 ? (stageFrame - 14261) * 1 : (14561 - stageFrame) * 1) * 2);
                        DrawBox(32, 16, 416, 464, GetColor(255, 255, 255), 1);
                    }
                    break;
                case 9:
                    SetDrawBlendMode(DX_BLENDMODE_INVSRC, int(light * 60.));
                    DrawRotaGraphF(224, 240, 1.5, sceneryAngle * -4.0, stageBackground[0], 1, 0);
                    DrawRotaGraphF(224, 16, 0.25, sceneryAngle * 2.5, stageBackground[0], 1, 0);
                    DrawRotaGraphF(128, 128, 0.5, sceneryAngle * 2.75, stageBackground[0], 1, 0);
                    DrawRotaGraphF(224, 464, 0.25, sceneryAngle * 2.25, stageBackground[0], 1, 0);
                    DrawRotaGraphF(320, 352, 0.5, sceneryAngle * 3.5, stageBackground[0], 1, 0);
                    DrawRotaGraphF(32, 240, 0.25, sceneryAngle * -3.0, stageBackground[0], 1, 0);
                    DrawRotaGraphF(128, 352, 0.5, sceneryAngle * -2.5, stageBackground[0], 1, 0);
                    DrawRotaGraphF(416, 240, 0.25, sceneryAngle * -2.75, stageBackground[0], 1, 0);
                    DrawRotaGraphF(320, 128, 0.5, sceneryAngle * -3.0, stageBackground[0], 1, 0);
                    DrawRotaGraphF(224, 240, 0.25, sceneryAngle * 3.5, stageBackground[0], 1, 0);
                    break;
                case 10:
                    DrawGraphF(32, 16, stageBackground[0], 0);
                    if (stageFrame >= 600) {
                        SetDrawBlendMode(DX_BLENDMODE_ADD, (stageFrame - 600) / 2 * 2);
                        DrawBox(32, 16, 416, 464, GetColor(255, 255, 255), 1);
                    }
                    break;
            }
            if (practiceId > 0 && practiceSelected)
                runData.stage = previous;
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
            SetDrawBright(255, 255, 255);
        } else if (boss.id == 16) {
            SetDrawBlendMode(DX_BLENDMODE_ADD, int(light * 160.));
            DrawGraphF(32, 16, imageBGEX03, 1);
            SetDrawBlendMode(DX_BLENDMODE_ADD, int(sin(runFrame / 24.) * 24. + 12.) * 2);
            DrawBox(32, 16, 416, 464,
                    GetColor(int(sin(runFrame / 24.) * 127 + 128), int(sin(runFrame / 16.) * 127 + 128),
                             int(sin(runFrame / 8.) * 127 + 128)),
                    1);
            SetDrawBlendMode(DX_BLENDMODE_ADD, int(light * 20.));
            x = sin(runFrame * PI / 120.) * 192. + 224.;
            y = cos(runFrame * PI / 120.) * 224. + 240.;
            DrawRotaGraphF(float(448. - x), float(y), 2.5, sceneryAngle * 2.5, imageBackground23, 1, 0);
            DrawRotaGraphF(float(x), float(480. - y), 2.5, sceneryAngle * 2.5, imageBackground23, 1, 0);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
        } else {
            if (!reversed) {
                SetDrawBlendMode(DX_BLENDMODE_INVSRC, int(light * 160.));
                DrawGraphF(0, 0, stageBackground[1], 1);
            }
            SetDrawBlendMode(DX_BLENDMODE_INVSRC, int(light * 40.));
            x = sin(runFrame * PI / 360.) * 192. + 224.;
            y = cos(runFrame * PI / 360.) * 224. + 240.;
            DrawRotaGraphF(float(448. - x), float(y), 2.5, sceneryAngle * -3., imageBackground23, 1, 0);
            DrawRotaGraphF(float(x), float(480. - y), 2.5, sceneryAngle * 3., imageBackground23, 1, 0);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
        }
    } else {
        if (runData.ship == 1)
            SetDrawBlendMode(DX_BLENDMODE_INVSRC, 200);
        DrawRotaGraphF(224, 240, 1., -sceneryAngle, imageBackground21, 1, 0);
        DrawRotaGraphF(224, 240, 1., sceneryAngle, imageBackground21, 1, 0);
        if (runData.ship == 1)
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
    }
    for (i = 0; 32 > i; ++i) {
        if (effects[i].active) {
            switch (effects[i].kind) {
                case 2: {
                    DrawRectExtendGraphF(float(float(runData.x) - 192.), float(float(runData.y) - 192.),
                                         float(float(runData.x) + 192.), float(float(runData.y) + 192.),
                                         effects[i].age / effects[i].variant % 5 * 192,
                                         effects[i].age / effects[i].variant / 5 * 192, 192, 192,
                                         effectSheets[effects[i].kind], 1);
                } break;
                case 3:
                    DrawRectExtendGraphF(32, 16, 416, 464, effects[i].age / effects[i].variant % 5 * 192,
                                         effects[i].age / effects[i].variant / 5 * 192, 192, 192,
                                         effectSheets[effects[i].kind], 1);
                    break;
                case 4:
                case 5: {
                    DrawRectExtendGraphF(float(float(runData.x) - 96.), float(float(runData.y) - 96.),
                                         float(float(runData.x) + 96.), float(float(runData.y) + 96.),
                                         effects[i].age / effects[i].variant % 5 * 192,
                                         effects[i].age / effects[i].variant / 5 * 192, 192, 192,
                                         effectSheets[effects[i].kind], 1);
                } break;
                case 11:
                    DrawRectRotaGraphF(float(effects[i].x), float(effects[i].y),
                                       effects[i].age / effects[i].variant % 5 * 192,
                                       effects[i].age / effects[i].variant / 5 * 192, 192, 192, 3., 0.,
                                       effectSheets[1], 1, 0);
                    break;
                case 12:
                    SetDrawBright(0, 255, 0);
                    DrawRectRotaGraphF(float(effects[i].x), float(effects[i].y),
                                       effects[i].age / effects[i].variant % 5 * 192,
                                       effects[i].age / effects[i].variant / 5 * 192, 192, 192, 3., 0.,
                                       effectSheets[1], 1, 0);
                    SetDrawBright(255, 255, 255);
                    break;
                case 15:
                    SetDrawBright(64, 0, 255);
                    {
                        DrawRectExtendGraphF(float(float(boss.x) - 96.), float(float(boss.y) - 96.),
                                             float(float(boss.x) + 96.), float(float(boss.y) + 96.),
                                             effects[i].age / effects[i].variant % 5 * 192,
                                             effects[i].age / effects[i].variant / 5 * 192, 192, 192,
                                             effectSheets[5], 1);
                    }
                    SetDrawBright(255, 255, 255);
                    break;
                default:
                    DrawRectRotaGraphF(float(effects[i].x), float(effects[i].y),
                                       effects[i].age / effects[i].variant % 5 * 192,
                                       effects[i].age / effects[i].variant / 5 * 192, 192, 192, 1., 0.,
                                       effectSheets[effects[i].kind], 1, 0);
                    break;
            }
        }
    }
    for (i = 0; 1024 > i; ++i) {
        if (sparks[i].active)
            DrawRotaGraphF(float(sparks[i].x), float(sparks[i].y), 1. - sparks[i].age / 24.,
                           sparks[i].rotation, imageGraze, 1, 0);
    }
    for (i = 0; 128 > i; ++i) {
        if (enemies[i].active) {
            if (enemies[i].kind + 1 <= 7) {
                if (showHitbox) {
                    SetDrawBright(255, 255, 255);
                    SetDrawBlendMode(DX_BLENDMODE_ADD, 128);
                    DrawCircle(int(enemies[i].x), int(enemies[i].y), 10, GetColor(255, 0, 0), 1, 1);
                    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
                }
                if (enemies[i].age < 8)
                    SetDrawBlendMode(DX_BLENDMODE_ADD, (enemies[i].age + 1) * 24);
                comboColor(enemies[i].kind);
                drawCursor(runFrame, enemies[i].x, enemies[i].y, 1.);
            } else if (enemies[i].kind + 1 <= 9) {
                if (enemies[i].age < 8)
                    SetDrawBlendMode(DX_BLENDMODE_ADD, (enemies[i].age + 1) * 24);
                SetDrawBright(255, 255, 255);
                DrawRotaGraphF(float(enemies[i].x), float(enemies[i].y), 1., enemies[i].spin,
                               stoneImages[enemies[i].kind - 7], 1, 0);
            }
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
        }
    }
    if (boss.active) {
        SetDrawBright(int(sin(boss.frame / 30.) * 64 + 160), 0, 0);
        DrawRotaGraphF(float(boss.x), float(boss.y), sin(boss.frame / 16.) * 1.5 + 3., boss.frame * .125,
                       imageSlow0, 1, 0);
        if (showHitbox) {
            SetDrawBright(255, 255, 255);
            SetDrawBlendMode(DX_BLENDMODE_ADD, 128);
            DrawCircle(int(boss.x), int(boss.y), 24, GetColor(255, 0, 0), 1, 1);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
        }
        if (boss.id == 16 || boss.id == 17) {
            SetDrawBright(255, 255, 255);
            for (i = 0; 2 > i; ++i) {
                SetDrawBlendMode(i == 0 ? 10 : 2, 255);
                DrawRotaGraphF(float(boss.x), float(boss.y), sin(runFrame / 3.) * .2 + 1.25, 0.,
                               imageLunarChild, 1, 0);
            }
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
            SetDrawBright(0, 0, 0);
            DrawRotaGraphF(float(boss.x), float(boss.y), sin((runFrame + 3.) * .5) * .2 + 1.05, 0.,
                           imageLunarChild, 1, 0);
            if (boss.spell == 48)
                SetDrawBright(225, 0, 255);
            else
                SetDrawBright(225, 225, 255);
            DrawRotaGraphF(float(boss.x), float(boss.y), 1., sin(runFrame * .5) * .0025 * PI, imageLunarChild,
                           1, 0);
        } else {
            comboColor(boss.kind);
            drawCursor(runFrame, boss.x, boss.y, 3.);
        }
        for (i = 0; 12 > i; ++i) {
            if (boss.satellite[i])
                DrawRotaGraphF(float(boss.satelliteX[i]), float(boss.satelliteY[i]),
                               sin(boss.frame / 15.) * .5 + 1., boss.frame * .125, imageSlow0, 1, 0);
        }
    }
    SetDrawBright(255, 255, 255);
    int glow = int(sin(runFrame / 8.) * 32 + 223);
    for (i = 0; 8192 > i; ++i) {
        if (items[i].active) {
            SetDrawBright(glow, glow, glow);
            DrawRotaGraphF(float(items[i].x), float(items[i].y), 1., items[i].spin,
                           itemTextures[items[i].kind - 1], 1, 0);
        } else if (items[i].label && runData.difficulty != 3) {
            SetDrawBright(items[i].red, items[i].green, items[i].blue);
            for (j = 0; j < items[i].count; ++j)
                DrawRectRotaGraphF(float(items[i].labelX + (items[i].count - j) * 10), float(items[i].labelY),
                                   items[i].digits[j] * 12, 0, 12, 12, 1., 0., imageScoreBoard1, 1, 0);
        }
    }
    SetDrawBright(255, 255, 255);
    for (i = 0; 12 > i; ++i) {
        for (j = 0; 12 > j; ++j) {
            if (playerShots[i * 12 + j].active)
                DrawRotaGraphF(float(playerShots[i * 12 + j].x), float(playerShots[i * 12 + j].y), 1.,
                               playerShots[i * 12 + j].angle + PI / 2,
                               shotTextures[playerShots[i * 12 + j].color], 1, 0);
            else if (playerShots[i * 12 + j].impact) {
                SetDrawBlendMode(DX_BLENDMODE_ADD, 255);
                DrawRotaGraphF(float(playerShots[i * 12 + j].impactX), float(playerShots[i * 12 + j].impactY),
                               playerShots[i * 12 + j].age * .2 + 1., playerShots[i * 12 + j].angle + PI / 2,
                               shotTextures[playerShots[i * 12 + j].color], 1, 0);
                SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
            }
        }
    }
    if (runData.focus) {
        for (i = 0; 2 > i; ++i) {
            double angle = i == 0 ? ringAngle : -ringAngle;
            int glow2 = int(sin(runFrame / 16.) * 64. + 160.);
            SetDrawBright(glow2, glow2, glow2);
            DrawRotaGraphF(float(runData.x), float(runData.y), ringScale, angle, imageSlow0, 1, 0);
            SetDrawBright(255, 255, 255);
        }
    }
    if (!hitPending) {
        if (immunity < 0 && runFrame % 4 >= 2)
            SetDrawBright(128, 128, 128);
        else if (runData.ship == 1) {
            drawCursor(runFrame, runData.x, runData.y, 1.05);
            SetDrawBright(0, 0, 0);
        }
        drawCursor(runFrame, runData.x, runData.y, 1.);
        if ((immunity < 0 && runFrame % 4 >= 2) || runData.ship == 1)
            SetDrawBright(255, 255, 255);
    }
    SetDrawBlendMode(DX_BLENDMODE_ADD, 255);
    for (i = 0; 2048 > i; ++i) {
        if (lasers[i].active) {
            if (lasers[i].delay <= 0) {
                DrawModiGraphF(
                    float(point(lasers[i].x, (lasers[i].length * .5), lasers[i].angle + PI / 2, true)),
                    float(point(lasers[i].y, (lasers[i].length * .5), lasers[i].angle + PI / 2, false)),
                    float(point(lasers[i].x, (lasers[i].length * .5), lasers[i].angle - PI / 2, true)),
                    float(point(lasers[i].y, (lasers[i].length * .5), lasers[i].angle - PI / 2, false)),
                    float(point(point(lasers[i].x, lasers[i].width, lasers[i].angle, true),
                                (lasers[i].length * .5), lasers[i].angle - PI / 2, true)),
                    float(point(point(lasers[i].y, lasers[i].width, lasers[i].angle, false),
                                (lasers[i].length * .5), lasers[i].angle - PI / 2, false)),
                    float(point(point(lasers[i].x, lasers[i].width, lasers[i].angle, true),
                                (lasers[i].length * .5), lasers[i].angle + PI / 2, true)),
                    float(point(point(lasers[i].y, lasers[i].width, lasers[i].angle, false),
                                (lasers[i].length * .5), lasers[i].angle + PI / 2, false)),
                    beamSheets[lasers[i].kind][lasers[i].color], 1);
                if (showHitbox) {
                    for (j = 0; 2 > j; ++j) {
                        DrawTriangle(
                            int(point(point(lasers[i].x, (lasers[i].width / 12.),
                                            lasers[i].angle - (1 - j) * PI, true),
                                      ((j == 0 ? 3.25 : .75) * (lasers[i].length * .5)),
                                      lasers[i].angle + PI / 2, true)),
                            int(point(point(lasers[i].y, (lasers[i].width / 12.),
                                            lasers[i].angle - (1 - j) * PI, false),
                                      ((j == 0 ? 3.25 : .75) * (lasers[i].length * .5)),
                                      lasers[i].angle + PI / 2, false)),
                            int(point(point(lasers[i].x, (lasers[i].width / 12.),
                                            lasers[i].angle - (1 - j) * PI, true),
                                      ((j == 0 ? 3.25 : .75) * (lasers[i].length * .5)),
                                      lasers[i].angle - PI / 2, true)),
                            int(point(point(lasers[i].y, (lasers[i].width / 12.),
                                            lasers[i].angle - (1 - j) * PI, false),
                                      ((j == 0 ? 3.25 : .75) * (lasers[i].length * .5)),
                                      lasers[i].angle - PI / 2, false)),
                            int(point(point(lasers[i].x,
                                            (lasers[i].width + (j == 0 ? 1 : -1) * (lasers[i].width / 12.)),
                                            lasers[i].angle, true),
                                      ((j == 0 ? 3.25 : .75) * (lasers[i].length * .5)),
                                      lasers[i].angle - PI / 2, true)),
                            int(point(point(lasers[i].y,
                                            (lasers[i].width + (j == 0 ? 1 : -1) * (lasers[i].width / 12.)),
                                            lasers[i].angle, false),
                                      ((j == 0 ? 3.25 : .75) * (lasers[i].length * .5)),
                                      lasers[i].angle - PI / 2, false)),
                            GetColor(j * 255, 0, 255 - j * 255), 1);
                        DrawTriangle(
                            int(point(point(lasers[i].x,
                                            (lasers[i].width + (j == 0 ? 1 : -1) * (lasers[i].width / 12.)),
                                            lasers[i].angle, true),
                                      ((j == 0 ? 3.25 : .75) * (lasers[i].length * .5)),
                                      lasers[i].angle - PI / 2, true)),
                            int(point(point(lasers[i].y,
                                            (lasers[i].width + (j == 0 ? 1 : -1) * (lasers[i].width / 12.)),
                                            lasers[i].angle, false),
                                      ((j == 0 ? 3.25 : .75) * (lasers[i].length * .5)),
                                      lasers[i].angle - PI / 2, false)),
                            int(point(point(lasers[i].x,
                                            (lasers[i].width + (j == 0 ? 1 : -1) * (lasers[i].width / 12.)),
                                            lasers[i].angle, true),
                                      ((j == 0 ? 3.25 : .75) * (lasers[i].length * .5)),
                                      lasers[i].angle + PI / 2, true)),
                            int(point(point(lasers[i].y,
                                            (lasers[i].width + (j == 0 ? 1 : -1) * (lasers[i].width / 12.)),
                                            lasers[i].angle, false),
                                      ((j == 0 ? 3.25 : .75) * (lasers[i].length * .5)),
                                      lasers[i].angle + PI / 2, false)),
                            int(point(point(lasers[i].x, (lasers[i].width / 12.),
                                            lasers[i].angle - (1 - j) * PI, true),
                                      ((j == 0 ? 3.25 : .75) * (lasers[i].length * .5)),
                                      lasers[i].angle + PI / 2, true)),
                            int(point(point(lasers[i].y, (lasers[i].width / 12.),
                                            lasers[i].angle - (1 - j) * PI, false),
                                      ((j == 0 ? 3.25 : .75) * (lasers[i].length * .5)),
                                      lasers[i].angle + PI / 2, false)),
                            GetColor(j * 255, 0, 255 - j * 255), 1);
                    }
                }
            } else {
                DrawLine(int(lasers[i].x), int(lasers[i].y),
                         int(point(lasers[i].x, lasers[i].width, lasers[i].angle, true)),
                         int(point(lasers[i].y, lasers[i].width, lasers[i].angle, false)),
                         scoreColor(lasers[i].color), 2);
            }
        } else if (lasers[i].fading) {
            DrawModiGraphF(
                float(point(lasers[i].fadeX, (lasers[i].length * .5), lasers[i].angle + PI / 2, true)),
                float(point(lasers[i].fadeY, (lasers[i].length * .5), lasers[i].angle + PI / 2, false)),
                float(point(lasers[i].fadeX, (lasers[i].length * .5), lasers[i].angle - PI / 2, true)),
                float(point(lasers[i].fadeY, (lasers[i].length * .5), lasers[i].angle - PI / 2, false)),
                float(point(point(lasers[i].fadeX, lasers[i].width, lasers[i].angle, true),
                            (lasers[i].length * .5), lasers[i].angle - PI / 2, true)),
                float(point(point(lasers[i].fadeY, lasers[i].width, lasers[i].angle, false),
                            (lasers[i].length * .5), lasers[i].angle - PI / 2, false)),
                float(point(point(lasers[i].fadeX, lasers[i].width, lasers[i].angle, true),
                            (lasers[i].length * .5), lasers[i].angle + PI / 2, true)),
                float(point(point(lasers[i].fadeY, lasers[i].width, lasers[i].angle, false),
                            (lasers[i].length * .5), lasers[i].angle + PI / 2, false)),
                beamSheets[lasers[i].kind][lasers[i].color], 1);
        }
    }
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
    for (i = 0; 8192 > i; ++i) {
        if (bullets[i].active) {
            if (Byte(bullets[i].kind) <= 1) {
                if (bullets[i].age < 8)
                    DrawRotaGraphF(float(bullets[i].x), float(bullets[i].y), 2.6 - bullets[i].age * .2,
                                   bullets[i].extra, beamSheets[bullets[i].kind][bullets[i].color], 1, 0);
                else
                    DrawRotaGraphF(float(bullets[i].x), float(bullets[i].y), 1., bullets[i].extra,
                                   beamSheets[bullets[i].kind][bullets[i].color], 1, 0);
            } else
                DrawRotaGraphF(float(bullets[i].x), float(bullets[i].y), 1., bullets[i].extra,
                               beamSheets[bullets[i].kind][bullets[i].color], 1, 0);
            if (showHitbox) {
                SetDrawBlendMode(DX_BLENDMODE_ADD, 128);
                DrawCircle(int(bullets[i].x), int(bullets[i].y),
                           bullets[i].radius * 8 / ((bullets[i].kind + 1) / 2 + 1), GetColor(0, 0, 255), 1,
                           1);
                SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
                DrawCircle(int(bullets[i].x), int(bullets[i].y), bullets[i].radius, GetColor(255, 0, 0), 1,
                           1);
            }
        } else if (bullets[i].fading) {
            SetDrawBlendMode(11, 255);
            DrawRotaGraphF(float(bullets[i].fadeX), float(bullets[i].fadeY), 1. - bullets[i].fadeAge / 16.,
                           0., beamSheets[bullets[i].kind][bullets[i].color], 1, 0);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
        }
    }
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
    if (bombTimer > 0) {
        SetDrawBright(255, 0, int(sin(runFrame / 12.) * 127 + 127));
        DrawRotaGraphF(188, 440, 1., 0., imageSpell00, 1, 0);
        SetDrawBright(255, 255, 255);
        // A running game has exactly two ship IDs. Preserve both original tests:
        // an out-of-range ID falls through to a stack slot in the reference.
        const char* title;
        if (runData.ship == 0)
            title = "「グランドイリュージョン」";
        else if (runData.ship == 1)
            title = "「ワイルドディルージョン」";
        DrawStringToHandle(48, 432, title, GetColor(192, 192, 192), font18, 0, 0);
    }
    if (display.transition > 0) {
        int glow2 = int(sin(runFrame / 8.) * 32 + 223);
        SetDrawBright(glow2, glow2, glow2);
        if (display.transition == 12)
            DrawRotaGraphF(224, 176, 1., 0., imageStageClear, 1, 0);
        else
            DrawRectRotaGraphF(224, 176, 0, (display.transition - 1) * 80, 360, 80, 1., 0., imageStageName, 1,
                               0);
        SetDrawBright(255, 255, 255);
    }
    if (boss.active) {
        for (i = 0; i < boss.pixels; ++i)
            DrawRotaGraphF(float(i + 68), 28, 1., 0., imageGauge, 1, 0);
        if (boss.tens > 0)
            DrawRectRotaGraphF(386, 28, boss.tens * 20, 0, 20, 20, 1., 0., imageScoreBoard0, 1, 0);
        else
            SetDrawBright(255, 32, 32);
        DrawRectRotaGraphF(398, 28, boss.units * 20, 0, 20, 20, 1., 0., imageScoreBoard0, 1, 0);
        DrawRectRotaGraphF(402, 34, 40, 20, 20, 20, 1., 0., imageScoreBoard0, 1, 0);
        DrawRectRotaGraphF(410, 32, (9 - boss.frame % 60 / 6) * 20, 0, 20, 20, .75, 0., imageScoreBoard0, 1,
                           0);
        SetDrawBright(255, 255, 128);
        DrawRectRotaGraphF(52, 28, (boss.phase - 1) % 10 * 20, 0, 20, 20, 1.25, 0., imageScoreBoard0, 1, 0);
        if (boss.phase - 1 > 9)
            DrawRectRotaGraphF(40, 28, (boss.phase - 1) / 10 * 20, 0, 20, 20, 1.25, 0., imageScoreBoard0, 1,
                               0);
        SetDrawBright(255, 255, 255);
        if (boss.spell > 0) {
            if (runData.y < 96.)
                SetDrawBlendMode(DX_BLENDMODE_ALPHA, 100);
            drawSpellBanner();
            Points award;
            if (boss.capture) {
                Points basis = (Points(runData.difficulty) + runData.stage) * Points(runData.bonus) * 128;
                Points value = basis + (basis / 100 * runData.mult[2] + basis / 10 * runData.mult[1] +
                                        runData.mult[0] * basis) *
                                           (Points(runData.stage) - 1);
                if (boss.spell == 3 || boss.spell == 7 || boss.spell == 13 || boss.spell == 19 ||
                    boss.spell == 27 || boss.spell == 49)
                    value *= (Points(runData.difficulty) + runData.stage + 1);
                if (boss.spell == 26 || boss.spell == 39 || boss.spell == 40 || boss.spell == 48)
                    value *= 3;
                award = value / (boss.time * 60) * (boss.time * 59 - boss.frame + 210);
                if (award > value)
                    award = value;
                Points temp = award;
                if (temp > 9999999999999999990ui64)
                    temp = 9999999999999999990ui64;
                award = temp / 10 * 10;
            } else
                award = 0;
            DrawGraphF(164, 68, imageBonus, 1);
            drawScoreSmall(212, 76, 8, 19, 2, award);
            if (runData.y < 96.)
                SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
        }
    }
    if (playTimer.active) {
        DrawRectRotaGraph(224, 112, 0, 40 - Byte(playTimer.captured) * 40, 250, 40, 1., 0., imageSpell01, 1,
                          0);
        if (playTimer.captured) {
            if (!playTimer.frame)
                PlaySoundMem(sounds[10], DX_PLAYTYPE_BACK);
            drawScore(124, 132, playTimer.award, 0, 2);
        }
        if (playTimer.frame > 150)
            playTimer.active = 0;
    }
    if (endPractice) {
        DrawRotaGraphF(176, 377, 1., 0., endScreens[3], 1, 0);
        drawNumber(224, 308, runData.misses);
        drawNumber(224, 374, runData.breaks);
        for (i = 0; 2 > i; ++i) {
            drawNumber(224, 330 + 22 * i, runData.stageStats.bombs[i]);
            drawNumber(224 + 36 * i, 396, runData.stageStats.cards[i]);
            DrawRectGraphF(float(236 + 36 * i), 418, runData.stageStats.time[i] / 10 * 20, 0, 20, 20,
                           imageScoreBoard0, 1, 0);
            DrawRectGraphF(float(248 + 36 * i), 418, runData.stageStats.time[i] % 10 * 20, 0, 20, 20,
                           imageScoreBoard0, 1, 0);
            DrawRectGraphF(260, float(396 + 22 * i), 100 - 20 * i, 20, 20, 20, imageScoreBoard0, 1, 0);
        }
        if (result.active) {
            DrawRectRotaGraphF(192, 192, 0, 0, 240, 180, 1., 0., endScreens[4], 1, 0);
            for (i = 0; 3 > i; ++i) {
                if (result.subtotal[i] > 0) {
                    drawScore(90, 158 + 40 * i, result.subtotal[i], 0, 1);
                    DrawRectGraphF(320, float(148. + 40 * i), 0, 0, 20, 20, imageScoreBoard0, 1, 0);
                    DrawRectGraphF(332, float(148. + 40 * i), 0, 0, 20, 20, imageScoreBoard0, 1, 0);
                }
                DrawRectGraphF(344, float(148. + 40 * i), 0, 0, 20, 20, imageScoreBoard0, 1, 0);
            }
            DrawRectRotaGraphF(256, 272, result.rank * 38, 180, 38, 40, 1., 0., endScreens[4], 1, 0);
            const char* label;
            switch (result.rank) {
                case 0:
                    label = "ノーコンティニュークリアしよう！";
                    break;
                case 1:
                    label = "クリアおめでとう、でもまだまだ！";
                    break;
                case 2:
                    label = "イリュージョナーの仲間入りだッ！";
                    break;
                case 3:
                    label = "最強のイリュージョニスト降臨！？";
                    break;
                case 4:
                    label = "あなたが神か－全次元を統べる者－";
                    break;
                default:
                    label = "評価不能";
                    break;
            }
            DrawStringToHandle(60, 284, label, GetColor(int(sin(runFrame * .125) * 63. + 192.), 64, 64),
                               font18, 0, 0);
            const char rank = result.rank, dense = denseMode;
            if (rank >= 1 && dense && noRescue)
                DrawStringToHandle(44, 448, "こんなにたくさん遊んでくれてありがとう！！",
                                   GetColor(int(sin(runFrame * .125) * 63. + 192.), 64, 64), font14, 0, 0);
            else if (rank >= 1 && noRescue)
                DrawStringToHandle(44, 448, "タイトル画面でＨキーを１秒以上押すと……？",
                                   GetColor(int(sin(runFrame * .125) * 63. + 192.), 64, 64), font14, 0, 0);
            else if (dense)
                DrawStringToHandle(44, 448, "タイトル画面でＮキーを１秒以上押すと……？",
                                   GetColor(int(sin(runFrame * .125) * 63. + 192.), 64, 64), font14, 0, 0);
            else if (rank >= 2)
                DrawStringToHandle(44, 448, "タイトル画面でＵキーを１秒以上押すと……？",
                                   GetColor(int(sin(runFrame * .125) * 63. + 192.), 64, 64), font14, 0, 0);
            if (stageFrame >= 800) {
                SetDrawBlendMode(DX_BLENDMODE_ADD, stageFrame * 2 - 1600);
                DrawBox(32, 16, 416, 464, GetColor(255, 255, 255), 1);
                if (stageFrame >= 900) {
                    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
                    for (i = 0, j = 0; 30 > i; ++i) {
                        switch (i) {
                            case 0:
                                label = "  ILLUSION ~ Super Dimension.  ";
                                break;
                            case 1:
                                label = "        --- Credits ---";
                                j += 2;
                                break;
                            case 2:
                                label = "< Main Programmer >";
                                j += 1;
                                break;
                            case 3:
                            case 6:
                            case 22:
                                label = "  えなめる";
                                break;
                            case 4:
                            case 7:
                            case 23:
                                label = "             [ ENAMEL SWORD ! ]";
                                break;
                            case 5:
                                label = "< Illusion Graphics >";
                                j += 1;
                                break;
                            case 8:
                                label = "< Other Graphics >";
                                j += 1;
                                break;
                            case 9:
                                label = "  SNAO 様";
                                break;
                            case 10:
                                label = "                  [ 月とサカナ ]";
                                break;
                            case 11:
                                label = "  はっぷん 様";
                                break;
                            case 12:
                                label = "             [ はっぷんずげ～と ]";
                                break;
                            case 13:
                                label = "< Effects >";
                                j += 1;
                                break;
                            case 14:
                                label = "  Mr.Bubble 様";
                                break;
                            case 15:
                                label = "                [ Bubble Blog ]";
                                break;
                            case 16:
                                label = "< Music >";
                                j += 1;
                                break;
                            case 17:
                                label = "  島白 様";
                                break;
                            case 18:
                                label = "                [ WhiteIsland ]";
                                break;
                            case 19:
                                label = "  TAM(多夢) 様";
                                break;
                            case 20:
                                label = "          [ TAM Music Factory ]";
                                break;
                            case 21:
                                label = "< Sound Effects >";
                                j += 1;
                                break;
                            case 24:
                                label = "< String Font >";
                                j += 1;
                                break;
                            case 25:
                                label = "  鈴木大輔 様";
                                break;
                            case 26:
                                label = "      [ VL Gothic Font Family ]";
                                break;
                            case 27:
                                label = "        --- And You ---";
                                j += 2;
                                break;
                            case 28:
                                label = "   Thank you for Illusion !!   ";
                                break;
                            case 29:
                                if (runData.continues > 0)
                                    label = "          Try Again !          ";
                                else if (runData.difficulty == 0)
                                    label = "   Let's Play Maniac Level !   ";
                                else if (runData.difficulty == 1)
                                    label = " Let's Play Dimension Level !! ";
                                else if (runData.difficulty == 2)
                                    label = "  Your Hyper Illusionist !!!!  ";
                                else if (runData.difficulty == 3)
                                    label = "   Your Great Illusioner !!!   ";
                                ++j;
                                break;
                        }
                        DrawFormatStringToHandle(32, (j + i) * 21 - stageFrame + 1380,
                                                 GetColor(255, i / 2 + i * 8 + 8, i / 2 + i * 8 + 8), font18,
                                                 label);
                    }
                    float center = float((j + i) * 21 - stageFrame + 1532);
                    if (center <= 240.f)
                        center = 240.f;
                    DrawRectRotaGraphF(224, float(center), 0, 0, 200, 40, 1., 0., imageCircle, 1, 0);
                    if (stageFrame >= 2260) {
                        SetDrawBlendMode(DX_BLENDMODE_ALPHA, stageFrame * 2 - 4520);
                        DrawGraphF(224, 288, imageEnding, 1);
                        if (!runData.continues && noRescue)
                            DrawFormatStringToHandle(32, 448, GetColor(255, 0, 0), font14,
                                                     "東方封精暁で使える落書き「%s」", "あいえすでぃ");
                    }
                    if (stageFrame >= 2550) {
                        SetDrawBlendMode(DX_BLENDMODE_ALPHA, stageFrame * 2 - 5100);
                        DrawBox(32, 16, 416, 464, GetColor(0, 0, 0), 1);
                    }
                }
                SetDrawBlendMode(DX_BLENDMODE_ALPHA, (900 - stageFrame) * 2);
            }
        }
    }
    if (runData.focus)
        DrawRotaGraphF(float(runData.x), float(runData.y), 1., ringAngle, imageSlow1, 1, 0);
    if (watching)
        drawNumber(376, 444, int(replayMean[runFrame]));
    if (paused || ended) {
        SetDrawBlendMode(DX_BLENDMODE_ALPHA,
                         (continueCounter <= 30 ? continueCounter * 2 : (50 - continueCounter) * 2) * 2);
        DrawBox(32, 16, 416, 464, GetColor(0, 0, 0), 1);
        for (i = 0; 12 > i; ++i) {
            for (j = 0; 14 > j; ++j) {
                DrawBox(32 + i * 32, 16 + j * 32, 64 + i * 32, 48 + j * 32, GetColor((i + j) % 2 * 255, 0, 0),
                        1);
            }
        }
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
        if (continueCounter >= 30) {
            if (playbackState.saved)
                DrawStringToHandle(56, 432, "リプレイを保存しました！", GetColor(255, 255, 255), font18, 0,
                                   0);
            else if (!runData.continues && !watching)
                DrawStringToHandle(56, 432, "低速キーでリプレイを保存出来ます", GetColor(255, 255, 255),
                                   font18, 0, 0);
        }
        if (paused) {
            DrawRotaGraphF(224, 240, menuZoom, 0., endScreens[1], 1, 0);
            if (continueCounter >= 30) {
                for (k = 0; 3 > k; ++k) {
                    if (pauseCursor == k)
                        SetDrawBright(int(sin(frameCounter * .0625) * 48. + 207.), 255, 255);
                    else
                        SetDrawBright(64, 64, 64);
                    if (pauseCursor == k || pauseAction == -1)
                        DrawRectGraphF(96, float(192 + k * 64), 0, k * 70, 280, 70, endScreens[2], 1, 0);
                }
                SetDrawBright(255, 255, 255);
            }
        }
    }
    if (runData.lives < 0 || ended) {
        DrawRotaGraphF(224, 240, menuZoom, 0., endScreens[Byte(watching) ? 5 : 0], 1, 0);
        if (continueCounter >= 30) {
            for (i = 0; 3 > i; ++i) {
                if (pauseCursor == i)
                    SetDrawBright(int(sin(frameCounter * .0625) * 48. + 207.), 255, 255);
                else
                    SetDrawBright(64, 64, 64);
                if (pauseCursor == i || pauseAction == -1) {
                    if (i == 0) {
                        if (runData.difficulty != 3 && !practiceId && !watching)
                            DrawRectGraph(96, 192, 0, 210, 280, 70, endScreens[2], 1, 0);
                    } else
                        DrawRectGraph(96, 192 + i * 64, 0, i * 70, 280, 70, endScreens[2], 1, 0);
                }
            }
            SetDrawBright(255, 255, 255);
        }
    }
    SetDrawArea(0, 0, 640, 480);
    drawScorePanel();
    if (boss.active) {
        if (runFrame % (boss.pixels / 4 + 2) == 0)
            SetDrawBright(32, 32, 32);
        DrawRotaGraphF(float(boss.x), 473, 1., 0., imageEnemyMarker, 1, 0);
        SetDrawBright(255, 255, 255);
    }
    DrawFormatStringToHandle(0, 0, 0xffffff, font14, "Ver%1.2f", 1.30);
    if (showHitbox)
        DrawStringToHandle(100, 0, "[HITBOX]", 0xffffff, font14, 0, 0);
    if (hitTraining)
        DrawStringToHandle(200, 0, "[MUTEKI]", 0xffffff, font14, 0, 0);
    if (noRescue)
        DrawStringToHandle(300, 0, "[NO GUARD!]", 0xffffff, font14, 0, 0);
    if (watching)
        DrawStringToHandle(2, 464, "[Ctrl]キーで高速再生が出来ます。", GetColor(255, 255, 255), font14, 0, 0);
    DisplayFps();
}
