#include "GV.h"









void stopMusic() {
    for (int i = 0; i < 11; ++i)
        if (CheckSoundMem(musicBank[i]) == 1)
            StopSoundMem(musicBank[i]);
}

void stopSounds() {
    for (int i = 0; i < 19; ++i)
        if (CheckSoundMem(sounds[i]) == 1)
            StopSoundMem(sounds[i]);
}

void applyVolume() {
    if (optionRow == 0) {
        for (int i = 0; i < 11; ++i)
            ChangeVolumeSoundMem(volumes[0] * 2, musicBank[i]);
    } else if (optionRow == 1) {
        for (int i = 0; i < 19; ++i)
            ChangeVolumeSoundMem(volumes[1] * 2, sounds[i]);
    }
}

void playStageMusic() {
    stopMusic();
    if (display.transition == 12)
        return;
    bool restart = stageFrame <= 0;
    if (runData.stage == 5 && stageFrame > 5001)
        PlaySoundMem(musicBank[6], 3, restart);
    else if (runData.stage == 7 && stageFrame > 5761) {
        if (boss.active)
            PlaySoundMem(musicBank[9], 3, restart);
        else if (stageFrame < 14391)
            PlaySoundMem(musicBank[8], 3, restart);
    } else if (runData.stage >= 1 && runData.stage <= 5)
        PlaySoundMem(musicBank[runData.stage], 3, restart);
    else if (runData.stage == 7)
        PlaySoundMem(musicBank[7], 3, restart);
    else if (runData.stage == 9) {
        if (practiceId > 0 && practiceSelected) {
            int offset;
            if (practiceId == 10)
                offset = 1;
            else if (practiceId == 15)
                offset = -1;
            else if (practiceId == 16)
                offset = 1;
            else
                offset = 0;
            PlaySoundMem(musicBank[(practiceId - 1) / 2 + 1 + offset], 3, restart);
        }
    } else if (runData.stage == 10)
        PlaySoundMem(musicBank[10], 3, restart);
}

void saveRecord() {
    if (practiceId > 0) {
        Points& best = *(Points*)(((char*)bests) +
                                  16 * ((runData.ship + 2 * runData.difficulty) * 5 + runData.stage - 1) + 8);
        if (best < runData.score && !practiceSelected)
            best = runData.score;
        return;
    }
    int i;
    for (i = 0; i < 3; ++i) {
        if (boards[runData.ship + 2 * runData.difficulty].high[i] < runData.high ||
            (boards[runData.ship + 2 * runData.difficulty].high[i] == runData.high &&
             boards[runData.ship + 2 * runData.difficulty].score[i] < runData.score)) {
            if (i == 0) {
                boards[runData.ship + 2 * runData.difficulty].high[i + 2] =
                    boards[runData.ship + 2 * runData.difficulty].high[i + 1];
                boards[runData.ship + 2 * runData.difficulty].score[i + 2] =
                    boards[runData.ship + 2 * runData.difficulty].score[i + 1];
                boards[runData.ship + 2 * runData.difficulty].bonus[i + 2] =
                    boards[runData.ship + 2 * runData.difficulty].bonus[i + 1];
                boards[runData.ship + 2 * runData.difficulty].graze[i + 2] =
                    boards[runData.ship + 2 * runData.difficulty].graze[i + 1];
                strcpy(boards[runData.ship + 2 * runData.difficulty].reached[i + 2],
                       boards[runData.ship + 2 * runData.difficulty].reached[i + 1]);
                strcpy(boards[runData.ship + 2 * runData.difficulty].date[i + 2],
                       boards[runData.ship + 2 * runData.difficulty].date[i + 1]);
                strcpy(boards[runData.ship + 2 * runData.difficulty].name[i + 2],
                       boards[runData.ship + 2 * runData.difficulty].name[i + 1]);
                boards[runData.ship + 2 * runData.difficulty].misses[i + 2] =
                    boards[runData.ship + 2 * runData.difficulty].misses[i + 1];
                boards[runData.ship + 2 * runData.difficulty].used[i + 2] =
                    boards[runData.ship + 2 * runData.difficulty].used[i + 1];
            }
            if (i <= 1) {
                boards[runData.ship + 2 * runData.difficulty].high[i + 1] =
                    boards[runData.ship + 2 * runData.difficulty].high[i];
                boards[runData.ship + 2 * runData.difficulty].score[i + 1] =
                    boards[runData.ship + 2 * runData.difficulty].score[i];
                boards[runData.ship + 2 * runData.difficulty].bonus[i + 1] =
                    boards[runData.ship + 2 * runData.difficulty].bonus[i];
                // Keep the neighboring ranks on one base pointer.
                int* grazeRow = boards[runData.ship + 2 * runData.difficulty].graze + i;
                grazeRow[1] = grazeRow[0];
                strcpy(boards[runData.ship + 2 * runData.difficulty].reached[i + 1],
                       boards[runData.ship + 2 * runData.difficulty].reached[i]);
                strcpy(boards[runData.ship + 2 * runData.difficulty].date[i + 1],
                       boards[runData.ship + 2 * runData.difficulty].date[i]);
                strcpy(boards[runData.ship + 2 * runData.difficulty].name[i + 1],
                       boards[runData.ship + 2 * runData.difficulty].name[i]);
                boards[runData.ship + 2 * runData.difficulty].misses[i + 1] =
                    boards[runData.ship + 2 * runData.difficulty].misses[i];
                boards[runData.ship + 2 * runData.difficulty].used[i + 1] =
                    boards[runData.ship + 2 * runData.difficulty].used[i];
            }
            boards[runData.ship + 2 * runData.difficulty].high[i] = runData.high;
            boards[runData.ship + 2 * runData.difficulty].score[i] = runData.score;
            boards[runData.ship + 2 * runData.difficulty].bonus[i] = runData.bonus;
            boards[runData.ship + 2 * runData.difficulty].graze[i] = runData.graze;
            if (runData.stage == 10)
                strcpy(boards[runData.ship + 2 * runData.difficulty].reached[i], "C");
            else
                sprintf(boards[runData.ship + 2 * runData.difficulty].reached[i], "%d", runData.stage);
            Score now = _time64(0);
            struct tm* local = _localtime64(&now);
            strftime(boards[runData.ship + 2 * runData.difficulty].date[i], 15, "%y/%m/%d %H:%M", local);
            if (denseMode) {
                char* at = boards[runData.ship + 2 * runData.difficulty].date[i];
                if (noRescue)
                    strcat(at, " UN");
                else
                    strcat(at, " UL");
            } else if (noRescue) {
                char* at = boards[runData.ship + 2 * runData.difficulty].date[i];
                strcat(at, " NG");
            }

            strcpy(boards[runData.ship + 2 * runData.difficulty].name[i], playerName);
            boards[runData.ship + 2 * runData.difficulty].misses[i] = runData.misses;
            boards[runData.ship + 2 * runData.difficulty].used[i] = runData.used;
            return;
        }
    }
}

void returnTitle() {
    onTitle = 1;
    stopMusic();
    stopSounds();
    PlaySoundMem(musicBank[0], DX_PLAYTYPE_LOOP);
}

void centerPlayer(StageSnapshot& player) {
    player.x = 224.;
    player.y = 416.;
}
