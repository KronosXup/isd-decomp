#include "GV.h"

void drawRecordCursor(bool show) {
    if (selected || show) {
        if (chosenShip == 0) {
            SetDrawBright(255, 255, 255);
            drawCursor(frameCounter, 480., 210., 1.);
            DrawRotaGraphF(460.f, 212.f, 1., PI / 2, imageYajirushi, 1, 0);
            SetDrawBright(0, 0, 0);
            DrawRotaGraphF(480.f, 240.f, 1., 0., cursorFrames[0], 1, 0);
        } else if (chosenShip == 1) {
            SetDrawBright(255, 255, 255);
            DrawRotaGraphF(480.f, 210.f, 1., 0., cursorFrames[0], 1, 0);
            DrawRotaGraphF(460.f, 242.f, 1., PI / 2, imageYajirushi, 1, 0);
            SetDrawBright(0, 0, 0);
            drawCursor(frameCounter, 480., 240., 1.);
        }
        if (!show) {
            SetDrawBright(255, 255, 255);
            DrawGraphF(440.f, 260.f, imagePlayer0[chosenShip], 0);
        }
    }
}

void drawTitleMenu() {
    const char* hint;
    DrawFormatStringToHandle(0, 0, 0xffffff, font14, "Ver%1.2f", 1.30);
    if (denseMode)
        DrawRectGraphF(428.f, 8.f, 0, 96, 120, 24, imageLevel, 1, 0);
    if (showHitbox)
        DrawStringToHandle(100, 0, "[HITBOX]", 0xffffff, font14, 0, 0);
    if (hitTraining)
        DrawStringToHandle(200, 0, "[MUTEKI]", 0xffffff, font14, 0, 0);
    if (noRescue)
        DrawStringToHandle(300, 0, "[NO GUARD!]", 0xffffff, font14, 0, 0);
    switch (titleChoice) {
        case 0:
            if (!submenu)
                hint = "イリュージョンを開始します。";
            else if (!selected)
                hint = "ディフィカルティーを選んでね。";
            else
                hint = "キャラクターを選んでね。";
            break;
        case 1:
            if (!submenu)
                hint = "マジキチゲームを開始します。";
            else if (!selected)
                hint = "ディフィカルティーを選んでね。";
            else
                hint = "キャラクターを選んでね。";
            break;
        case 2:
            if (!submenu)
                hint = "プラクティスを開始します。";
            else if (!selected)
                hint = "ディフィカルティーを選んでね。";
            else if (!detail)
                hint = "キャラクターを選んでね。";
            else if (!practiceSelected) {
                hint = "ステージを選んでね。（上下キーでボスと切り替えられます）";
                DrawFormatStringToHandle(144, 438,
                                         GetColor(225, int(sin(frameCounter / 8.) * 64 + 191),
                                                  int(sin(frameCounter / 8.) * 64 + 191)),
                                         font14, "HiScore");
            } else {
                hint = "ボスを選んでね。（上下キーでステージと切り替えられます）";
                DrawFormatStringToHandle(160, 432,
                                         GetColor(225, int(sin(frameCounter / 8.) * 64 + 191),
                                                  int(sin(frameCounter / 8.) * 64 + 191)),
                                         font18, "%d面%sボスと勝負！！",
                                         (practiceId + 1) / 2 + (practiceId >= 11),
                                         (practiceId + 1) % 2 == 0 ? "中" : "　");
            }
            break;
        case 3:
            if (!submenu)
                hint = "リプレイで過去の行いを閲覧します。";
            else if (!selected)
                hint = "リプレイはポーズ／ゲームオーバー中に低速キーで保存！";
            else if (!detail)
                hint = "閲覧したいリプレイを選んでね。";
            else
                hint = "このリプレイを再生します。よろしいですか？";
            break;
        case 4:
            if (!submenu)
                hint = "イリュージョンした記録を閲覧します。";
            else if (!recordPage) {
                if (menuColumn == 0)
                    hint = "難易度・キャラ別にスコア等の記録を閲覧出来ます。";
                else if (menuColumn == 1)
                    hint = "栄光なる特別な記録を閲覧出来ます。";
                else
                    hint = "お疲れですか？";
            } else if (menuColumn == 0)
                hint = "決定キーで リザルト／スペルリスト を切り替えられます。";
            else
                hint = "これが貴方のイリュージョナリティー能力だッ！！";
            break;
        case 5:
            if (!submenu)
                hint = "ゲーム中に使用されたＢＧＭを視聴します。";
            else
                hint = "聴きたいＢＧＭを選んでね。";
            break;
        case 6:
            if (!submenu)
                hint = "ゲームコンフィグを設定します。";
            else if (!selected) {
                switch (optionRow) {
                    case 0:
                        hint = "ＢＧＭ音量を調節出来ます。（低速キーで初期化）";
                        break;
                    case 1:
                        hint = "ＳＥ　音量を調節出来ます。（低速キーで初期化）";
                        break;
                    case 2:
                        hint = "パッドのボタン割り当てを変更出来ます。";
                        break;
                    case 3:
                        hint = "プレイヤーネームを登録出来ます。";
                        break;
                    case 4:
                        hint = "パッドの遊びを設定出来ます。";
                        break;
                    case 5:
                        hint = "ウィンドウモード時、画面サイズを変更出来ます。";
                        break;
                    default:
                        hint = "こんな感じにしておきます。";
                        break;
                }
            } else {
                switch (listChoice) {
                    case 0:
                        hint = "ショット／決定ボタン";
                        break;
                    case 1:
                        hint = "ボム／取消ボタン";
                        break;
                    case 2:
                        hint = "低速ボタン";
                        break;
                    case 3:
                        hint = "ポーズボタン";
                        break;
                    case 4:
                        hint = "リトライ（捨てゲー）ボタン";
                        break;
                    default:
                        hint = "完了します。";
                        break;
                }
            }
            break;
        case 7:
            hint = "ちょっと休憩します。";
            break;
        default:
            hint = " ";
            break;
    }
    if (nameEdit) {
        hint = "名前を入力します。（ボムキーで後退／低速キーで確定）";
        DrawStringToHandle(422, 450, "Shift", GetColor(225, 255, 255), font14, 0, 0);
    }
    if (onTitle)
        DrawStringToHandle(48, 460, hint, GetColor(225, 255, 255), font18, 0, 0);
}

void beginNameInput() {
    nameEdit = 1;
    if (strlen(playerName))
        strcpy(nameEntry, playerName);
    cursor.column = 0;
    cursor.row = 0;
    nameLength = char(strlen(nameEntry));
}

void enterName() {
    int i, j, k;
    char keys[92];
    memcpy(keys,
           "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 !?\"#$%&'()=^~\\|+-*/<>_,.;:@`",
           92);
    if (MENU_DOWN) {
        PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
        ++cursor.row;
    }
    if (MENU_UP) {
        PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
        --cursor.row;
    }
    if (MENU_RIGHT) {
        PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
        ++cursor.column;
    }
    if (MENU_LEFT) {
        PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
        --cursor.column;
    }
    if (MENU_SLOW) {
        PlaySoundMem(sounds[14], DX_PLAYTYPE_BACK);
        for (i = 7; i >= 0; --i) {
            if (nameEntry[i] == ' ' || !nameEntry[i]) {
                nameEntry[i] = 0;
                if (!strlen(nameEntry))
                    strcpy(nameEntry, "Illusion");
            } else
                break;
        }
        strcpy(playerName, nameEntry);
        nameEdit = 0;
    }
    if (MENU_OK) {
        PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
        if (nameLength > 7)
            nameLength = 7;
        nameEntry[nameLength] = keys[cursor.row * 13 + cursor.column];
        ++nameLength;
    }
    if (MENU_CANCEL) {
        PlaySoundMem(sounds[0], DX_PLAYTYPE_BACK);
        if (!nameLength) {
            if (submenu)
                nameEdit = 0;
        } else {
            nameEntry[nameLength - 1] = 0;
            --nameLength;
        }
    }
    cursor.row = char(loopRange(cursor.row, 0, 6));
    cursor.column = char(loopRange(cursor.column, 0, 12));
    nameLength = char(clampScore(nameLength, 0, 8));
    DrawStringToHandle(160, 200, nameEntry, GetColor(255, 0, 0), font64, 0, 0);
    for (int i = 0, j = 0; i < 2; ++i, j += 2)
        DrawBox(150 - j, 270 - j, 470 - i * 2, 274 - i * 2, GetColor(i * 255, 0, 0), 1);
    // Two passes draw a black shadow and a white line two pixels higher.
    // Counting -bottom up by 2 keeps both corners independent in VC9.
    const int slot = nameLength > 7 ? 7 : nameLength;
    for (int top = 266, rightOffset = slot * 35, shade = 0, negativeBottom = -270; negativeBottom < -266;
         shade += 255, rightOffset -= 2, negativeBottom += 2, top -= 2)
        DrawBox(164 + (top - 266) + slot * 35, top, 196 + rightOffset, -negativeBottom,
                GetColor(shade, shade, shade), 1);
    for (i = 0; i < 7; ++i) {
        int y = 286 + i * 24;
        for (j = 0; j < 13; ++j) {
            if (cursor.row == i && cursor.column == j) {
                for (k = 0; k < 2; ++k)
                    DrawBox(120 + j * 30, y - 4, 140 + j * 30, y + 24, GetColor(k * 255, k * 255, k * 255),
                            !k);
            }
            int shade = int(sin(frameCounter / 16.) * 32 + 223);
            DrawFormatStringToHandle(124 + j * 30, y, GetColor(shade, shade, shade), font18, "%c",
                                     keys[i * 13 + j]);
        }
    }
}

void selectDifficulty() {
    if (!submenu) {
        if (MENU_OK) {
            PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
            practiceId = 0;
            submenu = 1;
            practiceSelected = 0;
            selected = 0;
        }
    } else {
        if (MENU_DOWN) {
            PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
            if (submenu && !selected)
                ++chosenDifficulty;
            else if (selected)
                ++chosenShip;
        }
        if (MENU_UP) {
            PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
            if (submenu && !selected)
                --chosenDifficulty;
            else if (selected)
                --chosenShip;
        }
        chosenDifficulty = char(loopRange(chosenDifficulty, 0, 2));
        chosenShip = char(loopRange(chosenShip, 0, 1));
        for (int i = 0; i < 3; i++) {
            if (chosenDifficulty == i) {
                int shade = int(sin(frameCounter / 16.) * 32 + 223);
                SetDrawBright(shade, shade, shade);
            } else
                SetDrawBright(108, 108, 108);
            if (!selected)
                DrawRectRotaGraphF(230, float(240 + 80 * i), 0, i * 80, 428, 80, 1., 0., imageLevelSelect, 1,
                                   0);
            else if (chosenDifficulty == i) {
                DrawRectRotaGraphF(230, float(320 + levelOffset), 0, i * 80, 428, 80, 1., 0.,
                                   imageLevelSelect, 1, 0);
                levelOffset = levelOffset * 2 / 3;
            }
        }
        drawRecordCursor(false);
        if (MENU_OK) {
            PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
            if (submenu && !selected) {
                selected = 1;
                levelOffset = chosenDifficulty * 80 - 80;
            } else if (selected) {
                practiceId = 0;
                runData.difficulty = chosenDifficulty;
                runData.ship = chosenShip;
                playbackState.watching = 0;
                onTitle = 0;
                paused = 0;
                startRun();
            }
        }
        if (MENU_CANCEL) {
            PlaySoundMem(sounds[0], DX_PLAYTYPE_BACK);
            if (submenu && !selected)
                submenu = 0;
            else if (selected)
                selected = 0;
        }
    }
}

void selectExtra() {
    if (!submenu) {
        if (MENU_OK) {
            PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
            practiceId = 0;
            submenu = 1;
            practiceSelected = 0;
            selected = 0;
        }
    } else {
        if (MENU_DOWN && selected) {
            PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
            ++chosenShip;
        }
        if (MENU_UP && selected) {
            PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
            --chosenShip;
        }
        chosenDifficulty = 3;
        chosenShip = char(loopRange(chosenShip, 0, 1));
        int shade = int(sin(frameCounter / 16.) * 32 + 223);
        SetDrawBright(shade, shade, shade);
        DrawRectRotaGraphF(230, 320, 0, chosenDifficulty * 80, 428, 80, 1., 0., imageLevelSelect, 1, 0);
        drawRecordCursor(false);
        if (MENU_OK) {
            PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
            if (submenu && !selected) {
                selected = 1;
            } else if (selected) {
                practiceId = 0;
                runData.difficulty = chosenDifficulty;
                runData.ship = chosenShip;
                playbackState.watching = 0;
                onTitle = 0;
                paused = 0;
                startRun();
            }
        }
        if (MENU_CANCEL) {
            PlaySoundMem(sounds[0], DX_PLAYTYPE_BACK);
            if (submenu && !selected)
                submenu = 0;
            else if (selected)
                selected = 0;
        }
    }
}

void selectPractice() {
    bool unlocked;
    if (!submenu) {
        if (MENU_OK) {
            PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
            if (!practiceId)
                practiceId = 1;
            else if (practiceId >= 15)
                practiceId -= 4;
            submenu = 1;
            selected = 0;
            detail = 0;
        }
    } else {
        if (!detail) {
            if (MENU_DOWN) {
                PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
                if (submenu && !selected)
                    ++chosenDifficulty;
                else if (selected)
                    ++chosenShip;
            }
            if (MENU_UP) {
                PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
                if (submenu && !selected)
                    --chosenDifficulty;
                else if (selected)
                    --chosenShip;
            }
        }
        chosenDifficulty = char(loopRange(chosenDifficulty, 0, 2));
        chosenShip = char(loopRange(chosenShip, 0, 1));
        for (int i = 0; i < 3; i++) {
            if (chosenDifficulty == i) {
                int shade = int(sin(frameCounter / 16.) * 32 + 223);
                SetDrawBright(shade, shade, shade);
            } else
                SetDrawBright(108, 108, 108);
            if (!selected)
                DrawRectRotaGraphF(230, float(240 + 80 * i), 0, i * 80, 428, 80, 1., 0., imageLevelSelect, 1,
                                   0);
            else if (chosenDifficulty == i) {
                DrawRectRotaGraphF(230, float(320 + levelOffset), 0, i * 80, 428, 80, 1., 0.,
                                   imageLevelSelect, 1, 0);
                levelOffset = levelOffset * 2 / 3;
            }
        }
        drawRecordCursor(false);
        if (detail) {
            if (MENU_RIGHT) {
                PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
                ++practiceId;
            }
            if (MENU_LEFT) {
                PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
                --practiceId;
            }
            if (MENU_UP || MENU_DOWN) {
                PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
                if (practiceSelected) {
                    practiceSelected = false;
                    ++practiceId;
                    practiceId /= 2;
                } else {
                    practiceSelected = true;
                    practiceId = practiceId * 2 - 1;
                }
            }
            if (!practiceSelected) {
                practiceId = char(loopRange(practiceId, 1, 5));
                DrawRectGraphF(20, 400, 0, 0, 200, 40, imageTitleMenu1, 1, 0);
                if (!bests[chosenShip + 2 * chosenDifficulty][practiceId - 1].reached) {
                    SetDrawBright(64, 64, 64);
                    unlocked = false;
                } else
                    unlocked = true;
                DrawRectGraphF(230, 408, practiceId * 20, 0, 20, 20, imageScoreBoard0, 1, 0);
                drawNumber(200, 432, bests[chosenShip + 2 * chosenDifficulty][practiceId - 1].score);
            } else {
                practiceId = char(loopRange(practiceId, 1, 12));
                DrawRectGraphF(20, 400, 0, 40, 200, 40, imageTitleMenu1, 1, 0);
                if (bests[0][(chosenShip + 2 * chosenDifficulty) * 5 + (practiceId - 1) / 2].reached ||
                    (practiceId >= 11 &&
                     ((boards[0].clears > 0 && boards[1].clears > 0) || boards[2].clears > 0 ||
                      boards[3].clears > 0 || boards[4].clears > 0 || boards[5].clears > 0)))
                    unlocked = true;
                else {
                    SetDrawBright(64, 64, 64);
                    unlocked = false;
                }
                DrawRectGraphF(230, 408, ((practiceId + 1) / 2 + (practiceId >= 11)) * 20, 0, 20, 20,
                               imageScoreBoard0, 1, 0);
                DrawRectGraphF(246, 408, ((practiceId + 1) % 2 + 1) * 20, 0, 20, 20, imageScoreBoard0, 1, 0);
            }
            SetDrawBright(255, 255, 255);
            DrawRotaGraphF(136, 392, 1., 0., imageYajirushi, 1, 0);
            DrawRotaGraphF(136, 444, 1., PI, imageYajirushi, 1, 0);
            DrawRotaGraphF(220, 418, 1., PI * 1.5, imageYajirushi, 1, 0);
            DrawRotaGraphF(276, 418, 1., PI / 2, imageYajirushi, 1, 0);
        }
        if (MENU_OK) {
            if (unlocked || !detail)
                PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
            if (submenu && !selected) {
                selected = 1;
                levelOffset = chosenDifficulty * 80 - 80;
            } else if (selected && !detail) {
                detail = 1;
            } else if (detail) {
                if (unlocked) {
                    runData.ship = chosenShip;
                    if (practiceId >= 11) {
                        practiceId += 4;
                        runData.difficulty = 3;
                    } else
                        runData.difficulty = chosenDifficulty;
                    playbackState.watching = 0;
                    onTitle = 0;
                    paused = 0;
                    startRun();
                } else
                    PlaySoundMem(sounds[0], DX_PLAYTYPE_BACK);
            }
        }
        if (keyEdge[46] == 1 && detail) {
            PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
            runData.difficulty = chosenDifficulty;
            runData.ship = chosenShip;
            practiceSelected = true;
            practiceId = 17;
            playbackState.watching = 0;
            onTitle = 0;
            paused = 0;
            startRun();
        }
        if (MENU_CANCEL) {
            PlaySoundMem(sounds[0], DX_PLAYTYPE_BACK);
            if (submenu && !selected)
                submenu = 0;
            else if (selected && !detail)
                selected = 0;
            else if (detail)
                detail = 0;
        }
    }
}

void replayList() {
    int i;
    if (!submenu) {
        if (MENU_OK) {
            PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
            submenu = 1;
            selected = 0;
            detail = 0;
            practiceSelected = false;
            listChoice = 0;
            optionRow = 0;
            menuRow = 0;
            denseMode = 0;
            noRescue = 0;
            memset(replayListData, 0, sizeof(replayListData));
            _mkdir("replay");
            WIN32_FIND_DATAA entry;
            HANDLE search = FindFirstFileA("replay\\*.rpy", &entry);
            if (search != INVALID_HANDLE_VALUE) {
                do {
                    strcpy(replayListData[optionRow], entry.cFileName);
                    ++optionRow;
                    if (optionRow < 0)
                        break;
                } while (FindNextFileA(search, &entry));
                FindClose(search);
            }
            if (optionRow <= 0) {
                memcpy(replayListData[0], "リプレイファイルが見つかりませんでした。",
                       sizeof("リプレイファイルが見つかりませんでした。"));
                optionRow = 1;
            } else
                selected = 1;
        }
    } else {
        if (selected) {
            if (!detail) {
                if (MENU_DOWN) {
                    PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
                    ++listChoice;
                }
                if (MENU_UP) {
                    PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
                    --listChoice;
                }
                listChoice = char(loopRange(listChoice, 0, optionRow - 1));
            } else {
                if (!practiceId && !practiceSelected)
                    menuRow = stageSnapshots[10].difficulty == 3 ? 5 : 0;
                else if (practiceSelected)
                    menuRow = 6;
                else
                    menuRow = practiceId - 1;
            }
        }
        int glow = int(sin(frameCounter / 16.) * 48 + 128);
        int ink;
        if (!detail) {
            for (i = 0; i < optionRow; ++i) {
                if (i != listChoice)
                    ink = GetColor(glow, 255, 255);
                else
                    ink = GetColor(255, glow, glow);
                DrawStringToHandle(60, 200 + i * 16 - (listChoice >= 16 ? (listChoice - 15) * 16 : 0),
                                   replayListData[i], ink, font18, 0, 0);
            }
            DrawRotaGraphF(40, float(210 + (listChoice >= 16 ? 240 : listChoice * 16)), 1., PI / 2,
                           imageYajirushi, 1, 0);
        } else {
            ink = GetColor(255, glow, glow);
            DrawStringToHandle(60, 200, replayListData[listChoice], ink, font18, 0, 0);
            ink = GetColor(glow, 255, 255);
            DrawFormatStringToHandle(60, 240, ink, font24, "%s", replayPlayerName);
            DrawFormatStringToHandle(60, 264, ink, font18, "%s  Ver %1.2f", dateLabel, gameVersion);
            DrawFormatStringToHandle(60, 280, ink, font18, "AVERAGE %2.1f FPS  %6d FRAME", replayMean[0],
                                     runFrame);
            for (i = 0; i < 10; ++i) {
                if (i < 5) {
                    DrawFormatStringToHandle(60, 300 + i * 16, ink, font18, "STAGE %2d %19llu", i + 1,
                                             stageSnapshots[i].score);
                    if (stageSnapshots[i].high > 0)
                        DrawFormatStringToHandle(270, 304 + i * 16, GetColor(128, 255, 0), font18, "%10d",
                                                 stageSnapshots[i].high);
                } else if (i == 6) {
                    if (stageSnapshots[10].difficulty == 3) {
                        DrawFormatStringToHandle(60, 380, ink, font18, "STAGE Ex %19llu",
                                                 stageSnapshots[6].score);
                        if (stageSnapshots[6].high > 0)
                            DrawFormatStringToHandle(270, 384, GetColor(128, 255, 0), font18, "%10d",
                                                     stageSnapshots[6].high);
                    }
                } else if (i == 8) {
                    if (stageSnapshots[8].score > 0) {
                        DrawFormatStringToHandle(60, 380, ink, font18, "STAGE Pr %19llu  Boss No.%2d",
                                                 stageSnapshots[8].score, practiceId);
                        if (stageSnapshots[8].high > 0)
                            DrawFormatStringToHandle(270, 384, GetColor(128, 255, 0), font18, "%10d",
                                                     stageSnapshots[8].high);
                    }
                } else if (i == 9) {
                    ink = GetColor(255, glow, glow);
                    DrawFormatStringToHandle(60, 396, ink, font18, "AllClear %19llu",
                                             stageSnapshots[9].score);
                    if (stageSnapshots[9].high > 0)
                        DrawFormatStringToHandle(270, 400, GetColor(128, 255, 0), font18, "%10d",
                                                 stageSnapshots[9].high);
                }
            }
            if (gameVersion != 1.30)
                DrawFormatStringToHandle(60, 432, ink, font18,
                                         "別バージョンのリプレイのため、ズレる可能性あり！");
            ink = GetColor(glow, 255, 255);
            for (i = 0; i < 4; ++i)
                DrawLine(204 + i * 48, 300, 204 + i * 48, 416, ink, 1);
            DrawRotaGraphF(40, float(310 + menuRow * 16), 1., PI / 2, imageYajirushi, 1, 0);
            DrawRectGraphF(472, 232, 0, stageSnapshots[10].difficulty * 24, 120, 24, imageLevel, 1, 0);
            if (practiceId > 0)
                DrawRectGraphF(516, 248, 0, 120, 120, 24, imageLevel, 1, 0);
            if (denseMode)
                DrawRectGraphF(428, 216, 0, 96, 120, 24, imageLevel, 1, 0);
            if (stageSnapshots[10].ship == 1)
                SetDrawBright(0, 0, 0);
            drawCursor(frameCounter, 416., 242., 1.);
            if (stageSnapshots[10].ship == 1)
                SetDrawBright(255, 255, 255);
        }
        if (MENU_OK && selected) {
            if (!detail) {
                PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
                detail = 1;
                readReplayHeader(replayListData[listChoice]);
            } else {
                if (stageSnapshots[menuRow].score > 0 || stageSnapshots[10].difficulty == 3 ||
                    practiceId > 0 || !menuRow) {
                    PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
                    playbackState.watching = 1;
                    onTitle = 0;
                    paused = 0;
                    startRun();
                } else
                    PlaySoundMem(sounds[0], DX_PLAYTYPE_BACK);
            }
        }
        if (MENU_CANCEL) {
            PlaySoundMem(sounds[0], DX_PLAYTYPE_BACK);
            if (detail)
                detail = 0;
            else
                submenu = 0;
            denseMode = 0;
            noRescue = 0;
        }
    }
}

void records() {
    int i, j;
    const char* title;
    int glow, ink;
    float dx;
    if (!submenu) {
        if (MENU_OK) {
            PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
            submenu = 1;
            selected = 0;
            optionRow = 0;
            menuColumn = 0;
            recordPage = 0;
        }
    } else if (!recordPage) {
        if (MENU_DOWN) {
            PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
            ++menuColumn;
        }
        if (MENU_UP) {
            PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
            --menuColumn;
        }
        menuColumn = char(loopRange(menuColumn, 0, 2));
        for (i = 0; i < 3; ++i) {
            if (menuColumn == i) {
                SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
                dx = float(sin(float(frameCounter / 12.))) * 24;
            } else {
                SetDrawBlendMode(DX_BLENDMODE_ALPHA, 150);
                dx = 0;
            }
            DrawRectRotaGraphF(float(500 + dx), float(220 + i * 32), 0, (i == 2 ? 5 : i + 15) * 40, 200, 40,
                               1., 0., imageTitleMenu1, 1, 0);
        }
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
        if (MENU_OK && menuColumn != 2) {
            PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
            recordPage = 1;
        }
        if (MENU_CANCEL || (MENU_OK && menuColumn == 2)) {
            PlaySoundMem(sounds[0], DX_PLAYTYPE_BACK);
            submenu = 0;
        }
    } else {
        if (!menuColumn) {
            if (MENU_LEFT) {
                PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
                --chosenDifficulty;
            }
            if (MENU_RIGHT) {
                PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
                ++chosenDifficulty;
            }
            if (MENU_DOWN) {
                PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
                ++chosenShip;
            }
            if (MENU_UP) {
                PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
                --chosenShip;
            }
            if (MENU_SLOW) {
                PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
                --optionRow;
            }
            if (MENU_OK) {
                PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
                ++optionRow;
            }
            chosenDifficulty = char(loopRange(chosenDifficulty, 0, 3));
            chosenShip = char(loopRange(chosenShip, 0, 1));
            optionRow = char(loopRange(optionRow, 0, chosenDifficulty == 3 ? 2 : 3));
            DrawRectRotaGraphF(148, 210, 0, chosenDifficulty * 24, 120, 24, 1., 0., imageLevel, 1, 0);
            DrawRotaGraphF(72, 208, 1., PI * 1.5, imageYajirushi, 1, 0);
            DrawRotaGraphF(224, 208, 1., PI / 2, imageYajirushi, 1, 0);
            if (!optionRow) {
                DrawGraphF(20, 224, imageResult, 1);
                for (i = 0; i < 3; ++i) {
                    DrawRectRotaGraphF(float(150 + i * 36), 237,
                                       boards[chosenShip + chosenDifficulty * 2].time[i] / 10 * 20, 0, 20, 20,
                                       1., 0., imageScoreBoard0, 1, 0);
                    DrawRectRotaGraphF(float(162 + i * 36), 237,
                                       boards[chosenShip + chosenDifficulty * 2].time[i] % 10 * 20, 0, 20, 20,
                                       1., 0., imageScoreBoard0, 1, 0);
                    if (i < 2)
                        DrawRectRotaGraphF(float(174 + i * 36), 237, 80, 20, 20, 20, 1., 0., imageScoreBoard0,
                                           1, 0);
                }
                drawNumber(128, 255, boards[chosenShip + chosenDifficulty * 2].games);
                drawNumber(128, 283, boards[chosenShip + chosenDifficulty * 2].clears);
                for (i = 0; i < 3; ++i) {
                    drawScore(60, 348 + i * 40, boards[chosenShip + chosenDifficulty * 2].score[i],
                              boards[chosenShip + chosenDifficulty * 2].high[i] > 0, 2);
                    if (boards[chosenShip + chosenDifficulty * 2].high[i] > 0) {
                        SetDrawBright(128, 255, 0);
                        drawScore(54, 356 + i * 40, boards[chosenShip + chosenDifficulty * 2].high[i], false,
                                  0);
                        SetDrawBright(255, 255, 255);
                    }
                    drawScoreSmall(300, 352 + i * 40, 8, 18, 2,
                                   boards[chosenShip + chosenDifficulty * 2].bonus[i]);
                    DrawFormatStringToHandle(480, 340 + i * 40, GetColor(255 - 64 * i, 0, 127 + 64 * i),
                                             font18, "%s", boards[chosenShip + chosenDifficulty * 2].name[i]);
                    DrawFormatStringToHandle(60, 358 + i * 40, GetColor(255, 255, 255), font16,
                                             "(%s) Graze%7d Miss%2d-Bomb%2d [%s]",
                                             boards[chosenShip + chosenDifficulty * 2].reached[i],
                                             boards[chosenShip + chosenDifficulty * 2].graze[i],
                                             boards[chosenShip + chosenDifficulty * 2].misses[i],
                                             boards[chosenShip + chosenDifficulty * 2].used[i],
                                             boards[chosenShip + chosenDifficulty * 2].date[i]);
                }
            } else {
                glow = int(sin(frameCounter / 16.) * 48 + 128);
                for (i = 0; i < 10; ++i) {
                    short number;
                    if (chosenDifficulty != 3)
                        number = optionRow * 10 + i - 9;
                    else
                        number = optionRow * 10 + i + 24;
                    if (boards[chosenShip + chosenDifficulty * 2].spell[number].attempts > 0) {
                        title = spellName(number, chosenDifficulty == 2);
                        if (boards[chosenShip + chosenDifficulty * 2].spell[number].captured > 0)
                            ink = GetColor(glow, 255, 255);
                        else
                            ink = GetColor(255, glow, glow);
                    } else {
                        title = "　Challenge to Illusion!!";
                        ink = GetColor(glow, glow, glow);
                    }
                    DrawFormatStringToHandle(
                        16, 258 + 20 * i, ink, font18, "No.%2.2d  %s",
                        chosenDifficulty != 3 ? number * 3 + chosenDifficulty - 2 : number + 48, title);
                    DrawFormatStringToHandle(
                        444, 258 + 20 * i, ink, font18, "%4d /%4d",
                        boards[chosenShip + chosenDifficulty * 2].spell[number].captured,
                        boards[chosenShip + chosenDifficulty * 2].spell[number].attempts);
                    if (chosenDifficulty != 3) {
                        if (optionRow == 3 && i == 6)
                            break;
                    } else if (optionRow == 2 && i == 5)
                        break;
                }
            }
            drawRecordCursor(true);
        } else {
            glow = int(sin(frameCounter / 16.) * 48 + 128);
            bool visible, preview = false;
            for (i = 0; i < 15; ++i) {
                if (i >= 10) {
                    switch (i) {
                        case 10:
                        case 11:
                        case 12:
                            if (history.peak[i - 10] > 0) {
                                visible = true;
                                ink = GetColor(glow, 255, 255);
                                DrawFormatStringToHandle(340, 188 + i * 18, ink, font16, "%18d %s",
                                                         history.peak[i - 10],
                                                         i == 10   ? "Ｐ"
                                                         : i == 11 ? "Ｇ"
                                                                   : "個");
                            } else
                                visible = false;
                            break;
                        case 13:
                            if (history.maxBonus > 0) {
                                visible = true;
                                ink = GetColor(glow, 255, 255);
                                DrawFormatStringToHandle(340, 188 + i * 18, ink, font16, "%18I64d 点",
                                                         history.maxBonus);
                                for (j = 0; j < 3; ++j)
                                    DrawLine(406 + j * 44, 370, 406 + j * 44, 440, ink, 1);
                            } else
                                visible = false;
                            break;
                        case 14:
                            if (history.maxMultiplier > 0) {
                                visible = true;
                                ink = GetColor(glow, 255, 255);
                                DrawFormatStringToHandle(340, 188 + i * 18, ink, font16, "%18.2f 倍",
                                                         history.maxMultiplier);
                            } else
                                visible = false;
                            break;
                    }
                } else {
                    if (history.flags[i] > 0 || history.flags[10 + i] > 0) {
                        visible = true;
                        for (j = 0; j < 2; ++j) {
                            if (history.flags[10 * j + i] > 0)
                                DrawRectRotaGraphF(float(430 + 130 * j), float(198 + i * 18), 0,
                                                   (history.flags[10 * j + i] / 10 - 1) * 24, 120, 24, 1., 0.,
                                                   imageLevel, 1, 0);
                            if (history.flags[10 * j + i] % 10 == 1 || history.flags[10 * j + i] % 10 == 3)
                                drawCursor(frameCounter, 370 + j * 130, 198 + i * 18, 1.);
                            if (history.flags[10 * j + i] % 10 == 2 || history.flags[10 * j + i] % 10 == 3) {
                                SetDrawBright(0, 0, 0);
                                drawCursor(frameCounter, 490 + j * 130, 198 + i * 18, 1.);
                                SetDrawBright(255, 255, 255);
                            }
                        }
                    } else if ((boards[4].clears > 0 || boards[5].clears > 0) &&
                               (boards[6].clears > 0 || boards[7].clears > 0)) {
                        visible = true;
                        preview = true;
                    } else
                        visible = false;
                }
                if (visible) {
                    if (i < 10) {
                        if (!preview)
                            ink = GetColor(glow, 255, 255);
                        else
                            ink = GetColor(255, glow, glow);
                    }
                    preview = false;
                    switch (i) {
                        case 0:
                            title = "ノーコンティニュークリア";
                            break;
                        case 1:
                            title = "ノーミスクリア";
                            break;
                        case 2:
                            title = "ノーボムキークリア";
                            break;
                        case 3:
                            title = "ノー次元決壊クリア";
                            break;
                        case 4:
                            title = "ノーミスノーボムクリア";
                            break;
                        case 5:
                            title = "フルスペル取得クリア";
                            break;
                        case 6:
                            title = "ランクＡクリア";
                            break;
                        case 7:
                            title = "ランクＳクリア";
                            break;
                        case 8:
                            title = "ランクＬクリア";
                            break;
                        case 9:
                            title = "ウルトラモードクリア";
                            break;
                        case 10:
                            title = "最高パワー";
                            break;
                        case 11:
                            title = "最高グレイズ";
                            break;
                        case 12:
                            title = "最高ポイント";
                            break;
                        case 13:
                            title = "最高ベース";
                            break;
                        case 14:
                            title = "最高レート";
                            break;
                    }
                } else {
                    ink = GetColor(255, glow, glow);
                    title = "？？？？？？？？？？？？？";
                }
                DrawFormatStringToHandle(80, 188 + i * 18, ink, font16, "%2d : %s", i + 1, title);
            }
        }
        if (MENU_CANCEL) {
            PlaySoundMem(sounds[0], DX_PLAYTYPE_BACK);
            recordPage = 0;
        }
    }
}

void musicRoom() {
    const char* info[3];
    if (!submenu) {
        if (MENU_OK) {
            PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
            submenu = 1;
            listChoice = 0;
        }
    } else {
        if (MENU_RIGHT) {
            PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
            ++listChoice;
        }
        if (MENU_LEFT) {
            PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
            --listChoice;
        }
        listChoice = char(loopRange(listChoice, 0, 10));
        if (MENU_OK) {
            stopMusic();
            PlaySoundMem(musicBank[listChoice], DX_PLAYTYPE_LOOP);
        }
        DrawRectRotaGraphF(220, 260, 0, 440, 200, 40, 1., 0., imageTitleMenu1, 1, 0);
        DrawRectRotaGraphF(230, 258, (listChoice + 1) / 10 * 20, 0, 20, 20, 1., 0., imageScoreBoard0, 1, 0);
        DrawRectRotaGraphF(246, 258, (listChoice + 1) % 10 * 20, 0, 20, 20, 1., 0., imageScoreBoard0, 1, 0);
        DrawRotaGraphF(210, 258, 1., PI * 1.5, imageYajirushi, 1, 0);
        DrawRotaGraphF(266, 258, 1., PI / 2, imageYajirushi, 1, 0);
        switch (listChoice) {
            case 0:
                info[0] = "「タイトルのテーマ」";
                info[1] = "月の雫";
                info[2] = "by. 多夢(TAM) 様";
                break;
            case 1:
                info[0] = "「ステージ１のテーマ」";
                info[1] = "展開メガパーセク";
                info[2] = "by. 島白 様";
                break;
            case 2:
                info[0] = "「ステージ２のテーマ」";
                info[1] = "XEROSIS";
                info[2] = "by. 島白 様";
                break;
            case 3:
                info[0] = "「ステージ３のテーマ」";
                info[1] = "EYes";
                info[2] = "by. 島白 様";
                break;
            case 4:
                info[0] = "「ステージ４のテーマ」";
                info[1] = "scena";
                info[2] = "by. 島白 様";
                break;
            case 5:
                info[0] = "「ステージ５前半のテーマ」";
                info[1] = "seizelig";
                info[2] = "by. 島白 様";
                break;
            case 6:
                info[0] = "「ステージ５後半のテーマ」";
                info[1] = "VELLION";
                info[2] = "by. 島白 様";
                break;
            case 7:
                info[0] = "「ステージＥＸ前半のテーマ」";
                info[1] = "Lescena";
                info[2] = "by. 島白 様";
                break;
            case 8:
                info[0] = "「ステージＥＸ後半のテーマ」";
                info[1] = "Neon starter";
                info[2] = "by. 島白 様";
                break;
            case 9:
                info[0] = "「ステージＥＸボスのテーマ」";
                info[1] = "LiLi-withstand";
                info[2] = "by. 島白 様";
                break;
            case 10:
                info[0] = "「エンディングのテーマ」";
                info[1] = "Limitant";
                info[2] = "by. 島白 様";
                break;
            default:
                info[0] = "";
                info[1] = "";
                info[2] = "";
                break;
        }
        for (int i = 0; i < 3; ++i)
            DrawStringToHandle(140, 280 + 28 * i, info[i], GetColor(255, 255, 255), font18, 0, 0);
        if (MENU_CANCEL) {
            PlaySoundMem(sounds[0], DX_PLAYTYPE_BACK);
            submenu = 0;
            for (int j = 0; j < 11; ++j)
                if (CheckSoundMem(musicBank[j]) == 1)
                    StopSoundMem(musicBank[j]);
            PlaySoundMem(musicBank[0], DX_PLAYTYPE_LOOP);
        }
    }
}

void settings() {
    int i, j;
    float dx, y;
    if (!submenu) {
        if (MENU_OK) {
            PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
            submenu = 1;
            selected = 0;
            listChoice = 0;
            optionRow = 0;
        }
    } else {
        if (!selected) {
            if (MENU_DOWN) {
                PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
                ++optionRow;
            }
            if (MENU_UP) {
                PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
                --optionRow;
            }
            if (MENU_RIGHT) {
                if (optionRow == 0 || optionRow == 1) {
                    ++volumes[optionRow];
                    volumes[optionRow] = loopRange(volumes[optionRow], 0, 100);
                    applyVolume();
                } else if (optionRow == 4) {
                    padThreshold += 10;
                    padThreshold = loopRange(padThreshold, 0, 1000);
                    SetJoypadDeadZone(1, padThreshold / 1000.);
                } else if (optionRow == 5) {
                    double scale = displaySize + .25;
                    if (scale < 1.)
                        scale = 1.;
                    else if (scale > 2.)
                        scale = 2.;
                    displaySize = scale;
                    SetWindowSizeExtendRate(displaySize);
                }
            }
            if (MENU_LEFT) {
                if (optionRow == 0 || optionRow == 1) {
                    --volumes[optionRow];
                    volumes[optionRow] = loopRange(volumes[optionRow], 0, 100);
                    applyVolume();
                } else if (optionRow == 4) {
                    padThreshold -= 10;
                    padThreshold = loopRange(padThreshold, 0, 1000);
                    SetJoypadDeadZone(1, padThreshold / 1000.);
                } else if (optionRow == 5) {
                    double scale = displaySize - .25;
                    if (scale < 1.)
                        scale = 1.;
                    else if (scale > 2.)
                        scale = 2.;
                    displaySize = scale;
                    SetWindowSizeExtendRate(displaySize);
                }
            }
            optionRow = char(loopRange(optionRow, 0, 6));
            if (optionRow == 1 && frameCounter % 60 == 0)
                PlaySoundMem(sounds[6], DX_PLAYTYPE_BACK);
            for (i = 0; i < 7; i++) {

                if (optionRow == i) {
                    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
                    dx = float(sin(float(frameCounter / 12.))) * 24;
                } else {
                    SetDrawBlendMode(DX_BLENDMODE_ALPHA, 150);
                    dx = 0;
                }
                int tile;
                if (i <= 2)
                    tile = i + 2;
                else if (i == 6)
                    tile = 5;
                else
                    tile = i + 9;
                DrawRectRotaGraphF(float(500 + dx), float(220 + i * 32), 0, tile * 40, 200, 40, 1., 0.,
                                   imageTitleMenu1, 1, 0);
                y = float(218 + i * 32);
                if (i < 2) {
                    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
                    if (volumes[i] >= 100)
                        DrawRectRotaGraphF(576, float(y), 20, 0, 20, 20, 1., 0., imageScoreBoard0, 1, 0);
                    DrawRectRotaGraphF(588, float(y), volumes[i] / 10 % 10 * 20, 0, 20, 20, 1., 0.,
                                       imageScoreBoard0, 1, 0);
                    DrawRectRotaGraphF(600, float(y), volumes[i] % 10 * 20, 0, 20, 20, 1., 0.,
                                       imageScoreBoard0, 1, 0);
                } else if (i == 4) {
                    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
                    drawScore(372, int(y), padThreshold, false, 2);
                } else if (i == 5) {
                    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
                    DrawFormatStringToHandle(580, int(y) - 10, 0xffffff, font18, "x%2.2f", displaySize);
                }
            }
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
            if ((optionRow == 0 || optionRow == 1) && MENU_SLOW) {
                PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
                volumes[optionRow] = 80;
                applyVolume();
            }
            if (optionRow == 2 && MENU_OK) {
                PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
                selected = 1;
            }
            if (optionRow == 3 && MENU_OK) {
                PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
                beginNameInput();
            }
            if (MENU_CANCEL || (optionRow == 6 && MENU_OK)) {
                PlaySoundMem(sounds[0], DX_PLAYTYPE_BACK);
                submenu = 0;
                writeConfig(false);
            }
        } else {
            if (MENU_UP) {
                PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
                --listChoice;
            }
            if (MENU_DOWN) {
                PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
                ++listChoice;
            }
            listChoice = char(loopRange(listChoice, 0, 5));
            if (GetJoypadInputState(1) && listChoice < 5 && padNow > 8 && padBindings[listChoice] != padNow) {
                int buttons = 0;
                int state = padNow;
                for (i = 0; i < 28; ++i) {
                    if (state & 1)
                        ++buttons;
                    state >>= 1;
                }
                if (buttons == 1) {
                    PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
                    for (i = 0; i < 5; ++i) {
                        if (padBindings[i] == padNow) {
                            padBindings[i] = padBindings[listChoice];
                            break;
                        }
                    }
                    padBindings[listChoice] = padNow;
                }
            }
            for (i = 0; i < 6; ++i) {

                if (listChoice == i) {
                    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
                    dx = float(sin(float(frameCounter / 12.))) * 24;
                } else {
                    SetDrawBlendMode(DX_BLENDMODE_ALPHA, 150);
                    dx = 0;
                }
                if (i < 5) {
                    DrawRectRotaGraphF(float(500 + dx), float(220 + i * 32), 0, 240 + i * 40, 200, 40, 1., 0.,
                                       imageTitleMenu1, 1, 0);
                    int state = padBindings[i];
                    j = 0;
                    while (state > 1) {
                        state /= 2;
                        ++j;
                    }
                    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

                    DrawRectRotaGraphF(530, float(218 + i * 32), (j - 4) / 10 * 20, 0, 20, 20, 1., 0.,
                                       imageScoreBoard0, 1, 0);
                    DrawRectRotaGraphF(546, float(218 + i * 32), (j - 4) % 10 * 20, 0, 20, 20, 1., 0.,
                                       imageScoreBoard0, 1, 0);
                } else
                    DrawRectRotaGraphF(float(500 + dx), float(220 + i * 32), 0, 200, 200, 40, 1., 0.,
                                       imageTitleMenu1, 1, 0);
            }
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
            if (listChoice == 5 && MENU_OK) {
                PlaySoundMem(sounds[0], DX_PLAYTYPE_BACK);
                selected = 0;
                saveKeyConfig();
            }
        }
    }
}

int Title() {
    bool extra = false;
    SetDrawBright(brightnessLevel, brightnessLevel, brightnessLevel);
    if (submenu || nameEdit)
        SetDrawBlendMode(DX_BLENDMODE_ADD, 160);
    DrawGraphF(0, 0, imageTitle00, 0);
    DrawGraphF(float(GetRand(1) - 1), float(GetRand(1) - 1), imageTitle01, 1);
    if (!submenu && !nameEdit) {
        DrawRectGraphF(float((frameCounter * 2 > 80 ? 320 : frameCounter * 8) - 300), 200, 0, 0, 200, 40,
                       imageCircle, 1, 0);
        if (frameCounter >= 40) {
            if (frameCounter < 512)
                SetDrawBlendMode(DX_BLENDMODE_ALPHA, frameCounter * 4 - 80);
            DrawRectGraphF(float((frameCounter * 2 > 80 ? 320 : frameCounter * 8) - 300), 240, 0, 40, 300, 30,
                           imageCircle, 1, 0);
            if (frameCounter < 512)
                SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
        }
    }
    if (brightnessLevel >= 255) {
        if (nameEdit) {
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
            enterName();
            drawTitleMenu();
        } else {
            if ((boards[0].clears > 0 && boards[1].clears > 0) || boards[2].clears > 0 ||
                boards[3].clears > 0 || boards[4].clears > 0 || boards[5].clears > 0)
                extra = true;
            if (!submenu) {
                for (int i = 0; i < 8; ++i) {
                    float dx;
                    if (titleChoice == i) {
                        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
                        dx = float(sin(float(frameCounter / 12.))) * 24;
                    } else {
                        if (!extra && i == 1)
                            SetDrawBlendMode(DX_BLENDMODE_ALPHA, 60);
                        else
                            SetDrawBlendMode(DX_BLENDMODE_ALPHA, 140);
                        dx = 0;
                    }
                    DrawRectRotaGraphF(float(500 + dx), float(220 + i * 30), 0, i * 40, 220, 40, 1., 0.,
                                       imageTitleMenu0, 1, 0);
                }
            }
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
            if (!submenu) {
                if (MENU_UP) {
                    PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
                    --titleChoice;
                    if (!extra && titleChoice == 1)
                        titleChoice = 0;
                }
                if (MENU_DOWN) {
                    PlaySoundMem(sounds[8], DX_PLAYTYPE_BACK);
                    ++titleChoice;
                    if (!extra && titleChoice == 1)
                        titleChoice = 2;
                }
                if (MENU_CANCEL) {
                    PlaySoundMem(sounds[0], DX_PLAYTYPE_BACK);
                    titleChoice = 7;
                }
                if (keyHold[22] == 60) {
                    PlaySoundMem(sounds[10], DX_PLAYTYPE_BACK);
                    denseMode = !denseMode;
                }
                if (keyHold[35] == 60) {
                    PlaySoundMem(sounds[10], DX_PLAYTYPE_BACK);
                    showHitbox = !showHitbox;
                }
                if (keyHold[49] == 60) {
                    PlaySoundMem(sounds[10], DX_PLAYTYPE_BACK);
                    noRescue = !noRescue;
                }
                if (keyHold[36] == 180) {
                    PlaySoundMem(sounds[10], DX_PLAYTYPE_BACK);
                    for (int d = 0; d < 3; ++d)
                        for (int s = 0; s < 2; ++s)
                            for (int i = 0; i < 5; ++i)
                                bests[d * 2 + s][i].reached = 1;
                }
            }
            titleChoice = char(loopRange(titleChoice, 0, 7));
            switch (titleChoice) {
                case 0:
                    selectDifficulty();
                    break;
                case 1:
                    selectExtra();
                    break;
                case 2:
                    selectPractice();
                    break;
                case 3:
                    replayList();
                    break;
                case 4:
                    records();
                    break;
                case 5:
                    musicRoom();
                    break;
                case 6:
                    settings();
                    break;
                case 7:
                    if (MENU_OK) {
                        PlaySoundMem(sounds[9], DX_PLAYTYPE_BACK);
                        return -1;
                    }
                    break;
            }
            SetDrawBright(brightnessLevel, brightnessLevel, brightnessLevel);
            drawTitleMenu();
        }
    } else
        brightnessLevel += 16;
    return 0;
}
