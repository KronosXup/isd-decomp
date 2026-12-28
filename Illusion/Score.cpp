#include "GV.h"

void scoreDigits(int width, Points value) {
    memset(display.digits, 0, sizeof(display.digits));
    for (int i = 0; i < width; ++i) {
        Points v = value;
        for (int j = 0; j < width - i - 1; ++j)
            v /= 10;
        display.digits[i] = char(v % 10);
    }
}

void drawScore(int x, int y, Points value, bool pad, int separator) {
    bool visible = false;
    scoreDigits(19, value);
    for (int i = 0; i < 19; ++i) {
        x += 12;
        for (int j = 0; j < i + 1; ++j) {
            if (display.digits[j] > 0 || (pad && i > 0)) {
                visible = true;
                break;
            }
            visible = false;
        }
        if (visible || i == 18) {
            DrawRectGraphF(float(x - 10), float(y - 10), display.digits[i] * 20, 0, 20, 20, imageScoreBoard0,
                           1, 0);
            if (i % 4 == separator && i != 18)
                DrawRectGraphF(float(x - 6), float(y - 4), 40, 20, 20, 20, imageScoreBoard0, 1, 0);
        }
    }
}


void addScore(Points value) {
    const Points carry = 1000000000000000000ui64, top = 9999999999999999990ui64;
    Points v = runData.score + value;
    if (v > top)
        v = top;
    runData.score = v;
    while (runData.score >= carry) {
        ++runData.high;
        runData.score -= carry;
    }
}

void drawRepeatedDigit(int count, int spacing, int digit) {
    display.digitX = display.hudX + 30;
    for (int i = 0; i < count; ++i) {
        display.digitX += spacing;
        DrawRectGraphF(float(display.digitX - 10), float(display.hudY - 10), digit * 20, 20, 20, 20,
                       imageScoreBoard0, 1, 0);
    }
}

void drawScoreSmall(int x, int row, int spacing, int width, int scale, Points value) {
    bool visible = false;
    scoreDigits(width, value);
    for (int i = 0; i < width; ++i) {
        if (display.digits[i] || visible || i == width - 1) {
            x += spacing;
            switch (scale) {
                case 1:
                    DrawRectGraphF(float(x - 10), float(row - 10), display.digits[i] * 20, 0, 20, 20,
                                   imageScoreBoard0, 1, 0);
                    if ((width - i) % 4 == 1 && i != width - 1)
                        DrawRectGraphF(float(x - 6), float(row - 4), 40, 20, 20, 20, imageScoreBoard0, 1, 0);
                    break;
                case 2:
                    DrawRectGraphF(float(x - 5), float(row - 5), (display.digits[i] % 5) * 10,
                                   (display.digits[i] / 5) * 10, 10, 10, imageScoreBase, 1, 0);
                    if ((width - i) % 4 == 1 && i != width - 1)
                        DrawRectGraphF(float(x - 3), float(row - 2), 20, 20, 10, 10, imageScoreBase, 1, 0);
            }
            visible = true;
        }
    }
}

void drawNumber(int x, int y, Points value) {
    bool visible = false;
    scoreDigits(19, value);
    for (int i = 0; i < 19; ++i) {
        if (display.digits[i] || visible || i == 18) {
            x += 12;
            DrawRectGraphF(float(x), float(y), display.digits[i] * 20, 0, 20, 20, imageScoreBoard0, 1, 0);
            visible = true;
            if (i % 4 == 2 && i != 18)
                DrawRectGraphF(float(x + 4), float(y + 6), 40, 20, 20, 20, imageScoreBoard0, 1, 0);
        }
    }
}


void updateScore() {
    const Points carry = 1000000000000000000ui64, top = 9999999999999999990ui64;
    Points v = runData.score;
    if (v > top)
        v = top;
    runData.score = v;
    while (runData.score >= carry) {
        ++runData.high;
        runData.score -= carry;
    }
    if (runData.bestHigh < runData.high) {
        runData.bestHigh = runData.high;
        runData.best = runData.score;
    } else if (runData.bestHigh == runData.high && runData.best < runData.score)
        runData.best = runData.score;
    runData.score = runData.score / 10 * 10 + runData.continues;
    runData.lives = char(clampScore(runData.lives, -1, 16));
    runData.bombs = char(clampScore(runData.bombs, -1, 16));
    runData.power = int(clampScore(runData.power, 0, 999999));
    runData.graze = int(clampScore(runData.graze, 0, 9999999));
    int capped = int(clampScore(runData.chain, 0, 999999));
    // VC9 schedules the chain store between the two little-endian reads.
    Score reward;
    memcpy(&reward, &runData.bonus, sizeof(unsigned));
    runData.chain = capped;
    memcpy((char*)&reward + 4, (const char*)&runData.bonus + 4, sizeof(unsigned));
    runData.bonus = clampScore(reward / 10 * 10, 10, 999999999999990i64);
    for (int i = 0; i < 3; ++i) {
        if (i == 0) {
            runData.mult[0] = short(clampScore(runData.power / 100 + runData.graze / 10000 + 1, 1, 9999));
        } else {
            int digit = runData.power % (i == 1 ? 100 : 10) / (i == 1 ? 10 : 1) +
                        runData.graze % (i == 1 ? 10000 : 1000) / (i == 1 ? 1000 : 100);
            if (digit > 9) {
                if (i == 1)
                    ++runData.mult[0];
                else {
                    ++runData.mult[1];
                    if (runData.mult[1] > 9) {
                        ++runData.mult[0];
                        runData.mult[1] %= 10;
                    }
                }
            }
            runData.mult[i] = short(clampScore(digit % 10, 0, 9));
            runData.mult[0] = short(clampScore(runData.mult[0], 1, 9999));
        }
    }
    if (history.maxPower < runData.power)
        history.maxPower = runData.power;
    if (history.maxGraze < runData.graze)
        history.maxGraze = runData.graze;
    if (history.maxChain < runData.chain)
        history.maxChain = runData.chain;
    if (history.maxBonus < runData.bonus)
        history.maxBonus = runData.bonus;
    double factor =
        (double(runData.mult[0] * 100) + double(runData.mult[1] * 10) + double(runData.mult[2])) / 100.;
    if (history.maxMultiplier < factor)
        history.maxMultiplier = factor;
}

void drawScorePanel() {
    if (runData.difficulty >= 2) {
        SetDrawBlendMode(DX_BLENDMODE_INVSRC, int(sin(frameCounter / 32.) * 16 + 84) * 2);
        SetDrawBright(255, 0, 255);
    }
    DrawGraphF(0, 0, imageFlame, 1);
    if (runData.difficulty >= 2) {
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
        SetDrawBright(255, 255, 255);
    }
    if (practiceId > 0)
        DrawRectGraphF(516, 24, 0, 120, 120, 24, imageLevel, 1, 0);
    DrawRectGraphF(472, 16, 0, runData.difficulty * 24, 120, 24, imageLevel, 1, 0);
    if (denseMode)
        DrawRectGraphF(428, 8, 0, 96, 120, 24, imageLevel, 1, 0);
    display.hudX = 464;
    display.hudY = 28;
    for (int i = 0; i < 8; ++i) {
        display.hudY += 28;
        switch (i) {
            case 0:
                drawScore(display.hudX - 64, display.hudY, runData.best, runData.bestHigh > 0, 2);
                if (runData.bestHigh > 0) {
                    SetDrawBright(128, 255, 0);
                    drawScore(display.hudX - 70, display.hudY + 12, runData.bestHigh, false, 0);
                    SetDrawBright(255, 255, 255);
                }
                break;
            case 1:
                drawScore(display.hudX - 64, display.hudY, runData.score, runData.high > 0, 2);
                if (runData.high > 0) {
                    SetDrawBright(128, 255, 0);
                    drawScore(display.hudX - 70, display.hudY + 12, runData.high, false, 0);
                    SetDrawBright(255, 255, 255);
                }
                break;
            case 2:
                if (runData.lives > 8 || runData.bombs > 8)
                    drawRepeatedDigit(runData.lives, 8, 0);
                else
                    drawRepeatedDigit(runData.lives, 16, 0);
                break;
            case 3:
                if (runData.lives > 8 || runData.bombs > 8)
                    drawRepeatedDigit(runData.bombs, 8, 1);
                else
                    drawRepeatedDigit(runData.bombs, 16, 1);
                break;
            case 4:
                if (runData.power >= 999)
                    SetDrawBright(255, 16, 16);
                else if (runData.power >= 256)
                    SetDrawBright(255, 128, 128);
                drawScoreSmall(display.hudX + 28, display.hudY, 12, 6, 1, runData.power);
                if (runData.power >= 256)
                    SetDrawBright(255, 255, 255);
                if (runData.power >= 999 && !noRescue) {
                    SetDrawBright(255, frameCounter % 10 < 5 ? 255 : 128, frameCounter % 10 < 5 ? 255 : 0);
                    DrawRectGraphF(float(display.hudX + 74), float(display.hudY - 9), 0, 28, 100, 28,
                                   imagePower, 1, 0);
                    SetDrawBright(255, 255, 255);
                } else {
                    DrawRectGraphF(float(display.hudX + 74), float(display.hudY - 9), 0, 0, 50, 28,
                                   imagePower, 1, 0);
                    if (runData.level < 9)
                        DrawRectGraphF(float(display.hudX + 120), float(display.hudY - 6),
                                       (runData.level + 1) * 20, 0, 20, 20, imageScoreBoard0, 1, 0);
                    else
                        DrawRectGraphF(float(display.hudX + 124), float(display.hudY - 9), 50, 0, 50, 28,
                                       imagePower, 1, 0);
                }
                break;
            case 5:
                drawScoreSmall(display.hudX + 28, display.hudY, 12, 7, 1, runData.graze);
                break;
            case 6:
                drawScoreSmall(display.hudX + 28, display.hudY, 12, 6, 1, runData.chain);
                break;
            case 7:
                drawScoreSmall(display.hudX + 28, display.hudY, 8, 15, 2, runData.bonus);
                display.hudY += 16;
                for (int j = 0; j < 3; ++j) {
                    int shift;
                    if (runData.mult[0] >= 1000)
                        shift = 3;
                    else if (runData.mult[0] >= 100)
                        shift = 2;
                    else if (runData.mult[0] >= 10)
                        shift = 1;
                    else
                        shift = 0;
                    int offset = (shift + j) * 8;
                    if (j == 0)
                        drawScoreSmall(display.hudX + 48, display.hudY, 8, 4, 2, runData.mult[0]);
                    else
                        drawScoreSmall(display.hudX + 56 + offset, display.hudY, 8, 1, 2, runData.mult[j]);
                    if (j < 2)
                        DrawRectGraphF(float(display.hudX + 39 + j * (offset + 11)), float(display.hudY - 5),
                                       j * 10, 20, 10, 10, imageScoreBase, 1, 0);
                }
                break;
        }
    }
}
