#include "GV.h"


static void tintItem(int i, Byte red, Byte green, Byte blue) {
    items[i].red = red;
    items[i].green = green;
    items[i].blue = blue;
}

void scatterItems(int count, int kind, double x, double y, double spreadX, double spreadY) {
    for (int n = 0; n < count; n++) {
        for (int i = 0; i < 8192; i++) {
            if (!items[i].active && !items[i].label) {
                items[i].active = 1;
                items[i].kind = char(kind);
                items[i].x = GetRand(int(spreadX)) - spreadX * 0.5 + x;
                items[i].y = GetRand(int(spreadY)) - spreadY * 0.5 + y;
                items[i].speed = -3.;
                if (kind == 8) {
                    items[i].attract = 1;
                    items[i].speed = 9.5;
                }
                break;
            }
        }
    }
}

void collectItem(int i, Score bonus) {
    items[i].active = 0;
    if (displayPoints == 1)
        items[i].label = 1;
    items[i].labelX = items[i].x;
    items[i].labelY = items[i].y;
    items[i].labelAge = 48;
    switch (items[i].kind) {
        case 1:
        case 2:
            if (runData.power >= 999 && (runData.difficulty != 3 || bombTimer) && !denseMode) {
                bonus = bonus * runData.stage * 120000;
                runData.bonus += bonus;
                tintItem(i, 128, 255, 128);
            } else {
                runData.power += int(bonus);
                tintItem(i, 255, 128, 128);
            }
            break;
        case 3:
            ++runData.chain;
            if (runData.y > 160. && (!items[i].flag || bombTimer)) {
                bonus = bonus / 2 - bonus / 1028 * (int(runData.y) - 160);
                tintItem(i, 255, 255, 255);
            } else
                tintItem(i, 255, 255, 128);
            bonus = bonus / 10 * 10;
            if (bonus < 10) bonus = 10;
            else {
                Score (*limit)(Score, Score) = smallerScore;
                bonus = limit(bonus, 999999999999999990i64);
            }
            addScore(bonus);
            break;
        case 4:
        case 8:
            bonus *= Score(runData.stage) * runData.stage;
            runData.bonus += bonus;
            tintItem(i, 128, 255, 128);
            break;
        case 5:
            ++runData.lives;
            tintItem(i, 255, 0, 255);
            bonus = bonus / 10 * 10;
            if (bonus < 10) bonus = 10;
            else {
                Score (*limit)(Score, Score) = smallerScore;
                bonus = limit(bonus, 999999999999999990i64);
            }
            addScore(bonus);
            break;
        case 6:
            ++runData.bombs;
            tintItem(i, 0, 255, 255);
            bonus = bonus / 10 * 10;
            if (bonus < 10) bonus = 10;
            else {
                Score (*limit)(Score, Score) = smallerScore;
                bonus = limit(bonus, 999999999999999990i64);
            }
            addScore(bonus);
            break;
        case 7:
            if (runData.power < 256) {
                runData.power = 256;
                tintItem(i, 255, 128, 128);
            } else {
                bonus = bonus * runData.continues * 100;
                runData.bonus += bonus;
                tintItem(i, 128, 255, 128);
            }
            break;
    }
    items[i].count = char(int(log10(double(bonus))) + 1);
    for (int j = 0; j < items[i].count; ++j) {
        Score digit = bonus;
        for (int k = 0; k < j; ++k)
            digit /= 10;
        items[i].digits[j] = char(digit % 10);
    }
    items[i].attract = 0;
    items[i].flag = 0;
    items[i].x = 0;
    items[i].y = 0;
    items[i].heading = 0;
    items[i].spin = 0;
}

void advanceItems() {
    for (int i = 0; i < 8192; ++i) {
        if (items[i].active) {
            if (!hitPending) {
                if (!items[i].attract) {
                    if (runData.y < 160. || bombTimer > 0 || runData.flash >= 2 || runData.power >= 999 ||
                        display.transition == 12 || boss.id == 16) {
                        items[i].attract = 1;
                        items[i].speed = 9.5;
                        items[i].flag = 1;
                    }
                    if (!items[i].attract && runData.focus &&
                        distanceBetween(runData.x, runData.y, items[i].x, items[i].y) <= 72.) {
                        items[i].attract = 1;
                        items[i].speed = 9.5;
                    }
                }
            } else if (hitAge == 1 && items[i].attract) {
                items[i].attract = 0;
                items[i].speed = 0;
                items[i].flag = 0;
            }
            if (items[i].attract) {
                items[i].heading = directionAngle(runData.x - items[i].x, runData.y - items[i].y);
                items[i].x += cos(items[i].heading) * items[i].speed;
                items[i].y += sin(items[i].heading) * items[i].speed;
            } else {
                items[i].y += items[i].speed;
                if (items[i].speed < 3.)
                    items[i].speed += .05;
                if (items[i].speed < -1.)
                    items[i].spin += PI / 4;
                else
                    items[i].spin = 0.;
            }
            if (items[i].y > 496.)
                items[i] = playerShotEnd;
            if (!hitPending && distanceBetween(runData.x, runData.y, items[i].x, items[i].y) <= 24.) {
                PlaySoundMem(sounds[5], DX_PLAYTYPE_BACK);
                switch (items[i].kind) {
                    case 1:
                        collectItem(i, 1);
                        break;
                    case 2:
                        collectItem(i, 8);
                        break;
                    case 3:
                        collectItem(i, runData.bonus * runData.mult[0] +
                                           runData.bonus / 10 * runData.mult[1] +
                                           runData.bonus / 100 * runData.mult[2]);
                        break;
                    case 4:
                        collectItem(i, ((runData.power + 1000) * (runData.difficulty + 2) *
                                            (runData.difficulty + 2) * (runData.difficulty + 2) -
                                        1000) *
                                           10);
                        break;
                    case 5:
                        collectItem(i, ((Score(runData.graze) * runData.power +
                                         Score(runData.stage) * runData.stage * 3200000) *
                                            100 +
                                        1) *
                                           (Score(runData.chain) + 1));
                        PlaySoundMem(sounds[6], DX_PLAYTYPE_BACK);
                        break;
                    case 6:
                        collectItem(i, ((Score(runData.graze) * runData.power +
                                         Score(runData.stage) * runData.stage * 2680000) *
                                            25 +
                                        1) *
                                           (Score(runData.chain) + 1));
                        break;
                    case 7:
                        collectItem(i, 256);
                        break;
                    case 8:
                        collectItem(i, (runData.bombs * 7500 + 2500) * (runData.stage + 1) *
                                           (runData.stage + 1));
                        break;
                }
            }
        } else if (items[i].label) {
            --items[i].labelAge;
            items[i].labelY -= 1.;
            if (items[i].labelAge <= 0)
                items[i] = playerShotEnd;
        }
    }
}
