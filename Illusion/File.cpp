#include "GV.h"

static int setting(int number, int limit) {
    Score v = number;
    if (v < 0)
        v = 0;
    if (v > limit)
        v = limit;
    return int(v);
}

void SaveScores() {
    FILE* f = fopen("IllusionScore.stg", "wb");
    if (f) {
        fwrite(boards, sizeof(boards), 1, f);
        fwrite(((char*)bests), sizeof(bests), 1, f);
        fwrite(playerName, sizeof(playerName), 1, f);
        fwrite(history.flags, sizeof(history), 1, f);
        fclose(f);
    }
}

void LoadScores() {
    FILE* f = fopen("IllusionScore.stg", "rb");
    if (!f) {
        int i, j, k;
        for (i = 0; i < 4; ++i)
            for (j = 0; j < 2; ++j)
                for (k = 0; k < 3; ++k) {
                    boards[i * 2 + j].score[k] = 1000000 * (k == 0 ? 100 : k == 1 ? 10 : 1);
                    boards[i * 2 + j].bonus[k] = 500000 * (k == 0 ? 100 : k == 1 ? 10 : 1);
                    boards[i * 2 + j].graze[k] = 100 * (k == 0 ? 100 : k == 1 ? 10 : 1);
                    sprintf(boards[i * 2 + j].reached[k], "%d", i != 3 ? 3 - k : 7);
                    strcpy(boards[i * 2 + j].date[k], "--/--/-- --:--");
                    strcpy(boards[i * 2 + j].name[k], "Illusion");
                    boards[i * 2 + j].misses[k] = 99;
                    boards[i * 2 + j].used[k] = 99;
                }
        playerName[0] = 0;
        beginNameInput();
    } else {
        fread(boards, sizeof(boards), 1, f);
        fread(((char*)bests), sizeof(bests), 1, f);
        fread(playerName, sizeof(playerName), 1, f);
        fread(history.flags, sizeof(history), 1, f);
        fclose(f);
    }
}

void writeConfig(bool reset) {
    FILE* f = fopen("Config.txt", "w");
    if (reset) {
        displaySize = 1.;
        volumes[0] = 80;
        volumes[1] = 80;
        windowed = 1;
        displayPoints = 1;
        padThreshold = 500;
        backgroundLight = 100;
    }
    fprintf(f,
            "%0.1f\t//[ウィンドウサイズ変更 "
            "有効値：1.00～2.00]'640*480'に指定した数値を各々乗算した画面サイズになります。\n",
            displaySize);
    fprintf(f, "%d\t//[BGM音量調整          有効値：0～100(％)]BGMの音量を指定した数値の％にします。\n",
            volumes[0]);
    fprintf(f, "%d\t//[SE 音量調整          有効値：0～100(％)]SE の音量を指定した数値の％にします。\n",
            volumes[1]);
    fprintf(f,
            "%d\t//[フルスク⇔ウィンドウ 有効値：0～1      "
            "]フルスクorウィンドウで起動するかの設定です。数値以外や0以下でフルスク、1以上でウィンドウ。\n",
            windowed);
    fprintf(f,
            "%d\t//[パッド入力の遊び     有効値：0～1000   "
            "]パッドの十字キー入力の遊びの設定です。デフォルトは500です。\n",
            padThreshold);
    fprintf(f,
            "%d\t//[アイテムの得点表示   有効値：0～1      "
            "]アイテム取得時の得点表示の有無を設定出来ます、表示が重い環境でどうぞ。0で非表示、1で表示。\n",
            displayPoints);
    fprintf(f,
            "%d\t//[背景光度の調整       "
            "有効値：0～100(％)]背景の明るさを指定した数値の％にします。0で背景が真っ黒になります。\n",
            backgroundLight);
    fclose(f);
}

void ReadConfig() {
    char buffer[256];
    FILE* f = fopen("Config.txt", "r");
    if (!f)
        writeConfig(true);
    else {
        fgets(buffer, 256, f);
        double scale = atof(buffer);
        if (scale < 1.)
            scale = 1.;
        if (scale > 2.)
            scale = 2.;
        displaySize = scale;
        fgets(buffer, 256, f);
        volumes[0] = setting(atoi(buffer), 100);
        fgets(buffer, 256, f);
        volumes[1] = setting(atoi(buffer), 100);
        fgets(buffer, 256, f);
        windowed = setting(atoi(buffer), 1);
        fgets(buffer, 256, f);
        padThreshold = setting(atoi(buffer), 1000);
        fgets(buffer, 256, f);
        displayPoints = setting(atoi(buffer), 1);
        fgets(buffer, 256, f);
        backgroundLight = setting(atoi(buffer), 100);
        fclose(f);
    }
}

void KeyConfig() {
    FILE* f = fopen("keyconfig.stg", "rb");
    if (!f) {
        padBindings[0] = 32;
        padBindings[1] = 64;
        padBindings[2] = 1024;
        padBindings[3] = 16;
        padBindings[4] = 128;
    } else {
        fread(padBindings, sizeof(padBindings), 1, f);
        fclose(f);
    }
    SetJoypadDeadZone(1, padThreshold / 1000.);
}

void Screenshot() {
    if (keyEdge[25] == 1) {
        char filename[32], suffix[33];
        Score now = _time64(0);
        strftime(filename, 31, "%y%m%d_%H%M%S_", _localtime64(&now));
        sprintf(suffix, "%3.3d.png", serialNumber);
        strcat(filename, suffix);
        SaveDrawScreenToPNG(0, 0, 640, 480, filename, 0);
        ++serialNumber;
    }
}

void saveReplay() {
    char filename[48], date[48], suffix[49];
    Score now = _time64(0);
    struct tm* time = _localtime64(&now);
    strftime(dateLabel, 17, "%y/%m/%d %H:%M", time);
    strftime(date, 47, "%y%m%d_%H%M%S", time);
    sprintf(filename, "replay\\%s_", playerName);
    sprintf(suffix, "_%3.3d.rpy", serialNumber);
    strcat(filename, date);
    strcat(filename, suffix);
    gameVersion = 1.30;
    captureStage();
    inputs[runFrame] = 255;
    _mkdir("replay");
    FILE* f = fopen(filename, "wb");
    if (f) {
        fwrite(playerName, 10, 1, f);
        fwrite(dateLabel, 18, 1, f);
        fwrite(&denseMode, 1, 1, f);
        fwrite(&practiceId, 1, 1, f);
        fwrite(&practiceSelected, 1, 1, f);
        fwrite(&runFrame, 4, 1, f);
        fwrite(inputs, 1, runFrame + 1, f);
        fwrite(replayMean, 4, runFrame + 1, f);
        fwrite(stageSnapshots, sizeof(stageSnapshots), 1, f);
        fwrite(&gameVersion, 8, 1, f);
        fwrite(&noRescue, 1, 1, f);
        fclose(f);
        PlaySoundMem(sounds[6], DX_PLAYTYPE_BACK);
        ++serialNumber;
        playbackState.saved = 1;
    }
}

void readReplayHeader(const char* file) {
    char path[260];
    strcpy(path, "replay\\");
    strcat(path, file);
    memset(inputs, 0, sizeof(inputs));
    memset(replayMean, 0, sizeof(replayMean));
    FILE* f = fopen(path, "rb");
    if (f) {
        fread(replayPlayerName, 10, 1, f);
        fread(dateLabel, 18, 1, f);
        fread(&denseMode, 1, 1, f);
        fread(&practiceId, 1, 1, f);
        fread(&practiceSelected, 1, 1, f);
        fread(&runFrame, 4, 1, f);
        fread(inputs, 1, runFrame + 1, f);
        fread(replayMean, 4, runFrame + 1, f);
        fread(stageSnapshots, sizeof(stageSnapshots), 1, f);
        fread(&gameVersion, 8, 1, f);
        fread(&noRescue, 1, 1, f);
        fclose(f);
    }
}

void Fonts() {
    int bytes = int(FileRead_size("img\\Font\\VL-Gothic-Regular.ttf"));
    int file = FileRead_open("img\\Font\\VL-Gothic-Regular.ttf");
    void* data = malloc(bytes);
    FileRead_read(data, bytes, file);
    DWORD count = 0;
    char face[16];
    if (AddFontMemResourceEx(data, bytes, 0, &count)) {
        memcpy(face, "VL ゴシック", sizeof("VL ゴシック"));
    }
    font18 = CreateFontToHandle(face, 18, -1, 3, -1, -1, 0, -1);
    font24 = CreateFontToHandle(face, 24, -1, 3, -1, -1, 0, -1);
    font14 = CreateFontToHandle(face, 14, -1, 3, -1, -1, 0, -1);
    font16 = CreateFontToHandle(face, 16, -1, 3, -1, -1, 0, -1);
    font64 = CreateFontToHandle(face, 64, -1, 3, -1, -1, 0, -1);
}

void Sprites() {
    imageTitle00 = LoadGraph("img\\Title00.png", 0);
    imageTitle01 = LoadGraph("img\\Title01.png", 0);
    imageCircle = LoadGraph("img\\Circle.png", 0);
    imageTitleMenu0 = LoadGraph("img\\TitleMenu0.png", 0);
    imageTitleMenu1 = LoadGraph("img\\TitleMenu1.png", 0);
    imageResult = LoadGraph("img\\Result.png", 0);
    imageLevelSelect = LoadGraph("img\\LevelSelect.png", 0);
    imageYajirushi = LoadGraph("img\\Yajirushi.png", 0);
    imagePlayer0[0] = LoadGraph("img\\Player0.png", 0);
    imagePlayer0[1] = LoadGraph("img\\Player1.png", 0);
    LoadDivGraph("img\\Chara00.png", 4, 4, 1, 32, 32, cursorFrames, 0);
    stoneImages[0] = LoadGraph("img\\StoneWhite.png", 0);
    stoneImages[1] = LoadGraph("img\\StoneBlack.png", 0);
    imageLunarChild = LoadGraph("img\\LunarChild.png", 0);
    imageSlow0 = LoadGraph("img\\Slow0.png", 0);
    imageSlow1 = LoadGraph("img\\Slow1.png", 0);
    LoadDivGraph("img\\P_Shot00.png", 7, 7, 1, 16, 32, shotTextures, 0);
    LoadDivGraph("img\\Item.png", 8, 8, 1, 24, 24, itemTextures, 0);
    effectSheets[0] = LoadGraph("img\\Effect\\effect_004.png", 0);
    effectSheets[1] = LoadGraph("img\\Effect\\fire_001.png", 0);
    effectSheets[2] = LoadGraph("img\\Effect\\magic_001.png", 0);
    effectSheets[3] = LoadGraph("img\\Effect\\thunder_003.png", 0);
    effectSheets[4] = LoadGraph("img\\Effect\\fire_002.png", 0);
    effectSheets[5] = LoadGraph("img\\Effect\\magic_003.png", 0);
    imageLevel = LoadGraph("img\\Level.png", 0);
    imageScoreBoard0 = LoadGraph("img\\ScoreBoard0.png", 0);
    imageScoreBoard1 = LoadGraph("img\\ScoreBoard1.png", 0);
    imageScoreBase = LoadGraph("img\\ScoreBase.png", 0);
    imageFlame = LoadGraph("img\\Flame.png", 0);
    imageBackground21 = LoadGraph("img\\Background21.png", 0);
    imageBackground23 = LoadGraph("img\\Background23.png", 0);
    endScreens[0] = LoadGraph("img\\GameOver.png", 0);
    endScreens[1] = LoadGraph("img\\Pause.png", 0);
    endScreens[2] = LoadGraph("img\\PauseMenu.png", 0);
    endScreens[3] = LoadGraph("img\\Result_C.png", 0);
    endScreens[4] = LoadGraph("img\\Result_ALL.png", 0);
    endScreens[5] = LoadGraph("img\\ReplayOver.png", 0);
    imageBGEX01 = LoadGraph("img\\BGEX01.png", 0);
    imageBGEX02 = LoadGraph("img\\BGEX02.png", 0);
    imageBGEX03 = LoadGraph("img\\BGEX03.png", 0);
    imageLine0 = LoadGraph("img\\Line0.png", 0);
    imageLine1 = LoadGraph("img\\Line1.png", 0);
    imageLine2 = LoadGraph("img\\Line2.png", 0);
    imageSpell00 = LoadGraph("img\\Spell00.png", 0);
    imageSpell01 = LoadGraph("img\\Spell01.png", 0);
    imageBonus = LoadGraph("img\\Bonus.png", 0);
    imageStageName = LoadGraph("img\\StageName.png", 0);
    imageStageClear = LoadGraph("img\\StageClear.png", 0);
    imageEnding = LoadGraph("img\\Ending.png", 0);
    imageGauge = LoadGraph("img\\Gauge.png", 0);
    imageEnemyMarker = LoadGraph("img\\EnemyMarker.png", 0);
    imageGraze = LoadGraph("img\\Graze.png", 0);
    imagePower = LoadGraph("img\\Power.png", 0);
    LoadDivGraph("img\\E_Shot00.png", 7, 7, 1, 12, 12, beamSheets[0], 0);
    LoadDivGraph("img\\E_Shot01.png", 7, 7, 1, 36, 36, beamSheets[1], 0);
    LoadDivGraph("img\\E_Shot02.png", 7, 7, 1, 80, 80, beamSheets[2], 0);
}

void Music() {
    if (!volumes[0])
        return;
    musicBank[0] = LoadBGM("sound\\_title.mp3");
    musicBank[1] = LoadBGM("sound\\_stage1.mp3");
    musicBank[2] = LoadBGM("sound\\_stage2.mp3");
    musicBank[3] = LoadBGM("sound\\_stage3.mp3");
    musicBank[4] = LoadBGM("sound\\_stage4.mp3");
    musicBank[5] = LoadBGM("sound\\_stage5.mp3");
    musicBank[6] = LoadBGM("sound\\_stage5_2.mp3");
    musicBank[7] = LoadBGM("sound\\_stage7.mp3");
    musicBank[8] = LoadBGM("sound\\_stage7_2.mp3");
    musicBank[9] = LoadBGM("sound\\_stage7_3.mp3");
    musicBank[10] = LoadBGM("sound\\_stage10.mp3");
    for (int i = 0; i < 11; ++i)
        ChangeVolumeSoundMem(volumes[0] * 2, musicBank[i]);
}

void Sounds() {
    if (!volumes[1])
        return;
    sounds[0] = LoadSoundMem("sound\\DeathP.wav", 3, -1);
    sounds[1] = LoadSoundMem("sound\\DeathE.wav", 3, -1);
    sounds[2] = LoadSoundMem("sound\\Damage.wav", 3, -1);
    sounds[3] = LoadSoundMem("sound\\Bomb.wav", 3, -1);
    sounds[4] = LoadSoundMem("sound\\Graze.wav", 3, -1);
    sounds[5] = LoadSoundMem("sound\\ItemGet.wav", 3, -1);
    sounds[6] = LoadSoundMem("sound\\Extend.wav", 3, -1);
    sounds[7] = LoadSoundMem("sound\\BossBreak.wav", 3, -1);
    sounds[8] = LoadSoundMem("sound\\Select.wav", 3, -1);
    sounds[9] = LoadSoundMem("sound\\Enter.wav", 3, -1);
    sounds[10] = LoadSoundMem("sound\\SpellGet.wav", 3, -1);
    sounds[11] = LoadSoundMem("sound\\Pause.wav", 3, -1);
    sounds[12] = LoadSoundMem("sound\\BombEnd.wav", 3, -1);
    sounds[13] = LoadSoundMem("sound\\BossSpell.wav", 3, -1);
    sounds[14] = LoadSoundMem("sound\\PowerUp.wav", 3, -1);
    sounds[15] = LoadSoundMem("sound\\BossNext.wav", 3, -1);
    sounds[16] = LoadSoundMem("sound\\PlayerShot.wav", 3, -1);
    sounds[17] = LoadSoundMem("sound\\Reigeki.wav", 3, -1);
    sounds[18] = LoadSoundMem("sound\\TimeOut.wav", 3, -1);
    for (int i = 0; i < 19; ++i)
        ChangeVolumeSoundMem(volumes[1] * 2, sounds[i]);
}

void StageStart() {
    char previous;
    if (!playbackState.watching) {
        if (runData.stage > 1)
            runData.seed = GetNowCount();
    } else {
        if (runData.stage > 1)
            runData.seed = stageSnapshots[runData.stage - 1].seed;
        else
            runData.seed = stageSnapshots[10].seed;
    }
    SRand(runData.seed);
    if (practiceId > 0 && practiceSelected) {
        previous = runData.stage;
        runData.stage = (practiceId - 1) / 2 + 1 - (practiceId >= 15 && practiceId <= 16);
    }
    for (int i = 0; i < 2; i++)
        DeleteGraph(stageBackground[i], 0);
    switch (runData.stage) {
        case 1:
            stageBackground[0] = LoadGraph("img\\Background01.png", 0);
            stageBackground[1] = LoadGraph("img\\Background11.png", 0);
            break;
        case 2:
            stageBackground[0] = LoadGraph("img\\Background02.png", 0);
            stageBackground[1] = LoadGraph("img\\Background12.png", 0);
            break;
        case 3:
            stageBackground[0] = LoadGraph("img\\Background03.png", 0);
            stageBackground[1] = LoadGraph("img\\Background13.png", 0);
            break;
        case 4:
            stageBackground[0] = LoadGraph("img\\Background04.png", 0);
            stageBackground[1] = LoadGraph("img\\Background11.png", 0);
            break;
        case 5:
            stageBackground[0] = LoadGraph("img\\Background05.png", 0);
            stageBackground[1] = LoadGraph("img\\Background12.png", 0);
            break;
        case 7:
            stageBackground[0] = LoadGraph("img\\Background07.png", 0);
            stageBackground[1] = LoadGraph("img\\Background17.png", 0);
            break;
        case 9:
            stageBackground[0] = LoadGraph("img\\Background09.png", 0);
            stageBackground[1] = LoadGraph("img\\Background17.png", 0);
            break;
        case 10:
            stageBackground[0] = LoadGraph("img\\Background10.png", 0);
            break;
    }
    if (practiceId > 0 && practiceSelected)
        runData.stage = previous;
    playStageMusic();
}

void saveKeyConfig() {
    FILE* f = fopen("keyconfig.stg", "wb");
    if (f) {
        fwrite(padBindings, sizeof(padBindings), 1, f);
        fclose(f);
    }
}
