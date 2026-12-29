#include "GV.h"

static inline double travel(int horizontal, int duration, const double& x, const double& y, const double& tx, const double& ty) {
    const double vy = ty;
    const double dx = tx - x, dy = vy - y;
    const double speed = pow(pow(dy, 2.) + pow(dx, 2.), .5) / duration;
    const double direction = directionAngle(tx - x, vy - y);
    if (horizontal == 1)
        return cos(direction) * speed;
    return sin(direction) * speed;
}

static void beginPhase(int hp, int drop, int seconds, short spell) {
    boss.hp = hp;
    boss.maxHP = hp;
    boss.phaseFlag = char(drop);
    boss.frame = 0;
    boss.time = seconds;
    boss.spell = spell;
    boss.capture = spell > 0;
}


void setBossPhase(short phases, double x, double y, int kind) {
    boss.x = x;
    boss.phase = phases + 1;
    boss.hp = 0;
    boss.kind = kind - 1;
    boss.y = y;
    boss.maxHP = 0;
    boss.phaseFlag = 0;
    boss.time = 0;
    boss.spell = 0;
}

void startBoss(char id) {
    boss.id = id;
    bossScene = 1;
    boss.active = 1;
    boss.frame = 0;
    for (int i = 0; i < 12; ++i) {
        boss.satelliteX[i] = 0;
        boss.satelliteY[i] = 0;
        boss.satellite[i] = 0;
    }
    switch (boss.id) {
        case 1:
            setBossPhase(2, 0., -16., 1);
            break;
        case 2:
            setBossPhase(4, 352., 496., 2);
            break;
        case 3:
            setBossPhase(2, 480., 176., 3);
            break;
        case 4:
            setBossPhase(5, -16., 288., 4);
            break;
        case 5:
            setBossPhase(3, 288., -16., 5);
            break;
        case 6:
            setBossPhase(7, 192., 0., 6);
            break;
        case 7:
            setBossPhase(3, 64., 496., 4);
            break;
        case 8:
            setBossPhase(7, 448., 48., 3);
            break;
        case 9:
            setBossPhase(4, 0., 112., 2);
            break;
        case 10:
            setBossPhase(8, 512., 112., 5);
            break;
        case 15:
            setBossPhase(10, 224., -16., 7);
            break;
        case 16:
            setBossPhase(12, 224., 112., 1);
            stopMusic();
            PlaySoundMem(musicBank[9], DX_PLAYTYPE_LOOP);
            break;
        case 17:
            setBossPhase(1, 224., -16., 7);
            break;
        case 99:
            setBossPhase(8, 224., -16., 1);
            break;
    }
    ++stageFrame;
}

void advanceBoss() {
    int i;
    int left = boss.time * 60 - boss.frame;
    for (i = 1; i < 11; ++i)
        if (left == i * 60)
            PlaySoundMem(sounds[18], DX_PLAYTYPE_BACK);
    for (i = 1; i < 10; ++i)
        if (left == i * 20)
            PlaySoundMem(sounds[18], DX_PLAYTYPE_BACK);
    for (i = 1; i < 7; ++i)
        if (left == i * 10)
            PlaySoundMem(sounds[18], DX_PLAYTYPE_BACK);
    if (boss.hp <= 0 || boss.time - 1 < boss.frame / 60) {
        if (boss.time - 1 >= boss.frame / 60) {
            switch (boss.phaseFlag) {
                case 1:
                    scatterItems(5, 1, boss.x, boss.y, 96.0, 64.0);
                    scatterItems(1, 2, boss.x, boss.y, 96.0, 64.0);
                    scatterItems(9, 3, boss.x, boss.y, 96.0, 64.0);
                    scatterItems(4, 4, boss.x, boss.y, 96.0, 64.0);
                    break;
                case 2:
                    scatterItems(9, 1, boss.x, boss.y, 96.0, 64.0);
                    scatterItems(2, 2, boss.x, boss.y, 96.0, 64.0);
                    scatterItems(16, 3, boss.x, boss.y, 96.0, 64.0);
                    scatterItems(8, 4, boss.x, boss.y, 96.0, 64.0);
                    break;
                case 3:
                    scatterItems(13, 1, boss.x, boss.y, 128., 80.0);
                    scatterItems(3, 2, boss.x, boss.y, 128.0, 80.0);
                    scatterItems(25, 3, boss.x, boss.y, 128.0, 80.0);
                    scatterItems(16, 4, boss.x, boss.y, 128.0, 80.0);
                    break;
                case 4:
                    scatterItems(17, 1, boss.x, boss.y, 128., 80.0);
                    scatterItems(4, 2, boss.x, boss.y, 128.0, 80.0);
                    scatterItems(36, 3, boss.x, boss.y, 128.0, 80.0);
                    scatterItems(32, 4, boss.x, boss.y, 128.0, 80.0);
                    break;
                case 5:
                    scatterItems(21, 1, boss.x, boss.y, 160.0, 96.0);
                    scatterItems(5, 2, boss.x, boss.y, 160.0, 96.0);
                    scatterItems(49, 3, boss.x, boss.y, 160.0, 96.0);
                    scatterItems(64, 4, boss.x, boss.y, 160.0, 96.0);
                    break;
                case 6:
                    scatterItems(25, 1, boss.x, boss.y, 160.0, 96.0);
                    scatterItems(6, 2, boss.x, boss.y, 160.0, 96.0);
                    scatterItems(64, 3, boss.x, boss.y, 160.0, 96.0);
                    scatterItems(128, 4, boss.x, boss.y, 160.0, 96.0);
                    break;
                case 7:
                    scatterItems(29, 1, boss.x, boss.y, 192.0, 112.0);
                    scatterItems(7, 2, boss.x, boss.y, 192.0, 112.0);
                    scatterItems(81, 3, boss.x, boss.y, 192.0, 112.0);
                    scatterItems(256, 4, boss.x, boss.y, 192.0, 112.0);
                    break;
                case 8:
                    scatterItems(33, 1, boss.x, boss.y, 192.0, 112.0);
                    scatterItems(8, 2, boss.x, boss.y, 192.0, 112.0);
                    scatterItems(100, 3, boss.x, boss.y, 192.0, 112.0);
                    scatterItems(512, 4, boss.x, boss.y, 192.0, 112.0);
                    break;
                case 11:
                    scatterItems(21, 1, boss.x, boss.y, 160.0, 96.0);
                    scatterItems(5, 2, boss.x, boss.y, 160.0, 96.0);
                    scatterItems(49, 3, boss.x, boss.y, 160.0, 96.0);
                    scatterItems(64, 4, boss.x, boss.y, 160.0, 96.0);
                    scatterItems(1, 6, boss.x, boss.y, 0., 0.);
                    break;
                case 12:
                    scatterItems(25, 1, boss.x, boss.y, 160.0, 96.0);
                    scatterItems(6, 2, boss.x, boss.y, 160.0, 96.0);
                    scatterItems(64, 3, boss.x, boss.y, 160.0, 96.0);
                    scatterItems(128, 4, boss.x, boss.y, 160.0, 96.0);
                    scatterItems(1, 6, boss.x, boss.y, 0., 0.);
                    break;
                case 13:
                    scatterItems(33, 1, boss.x, boss.y, 192.0, 112.0);
                    scatterItems(8, 2, boss.x, boss.y, 192.0, 112.0);
                    scatterItems(100, 3, boss.x, boss.y, 192.0, 112.0);
                    scatterItems(512, 4, boss.x, boss.y, 192.0, 112.0);
                    scatterItems(1, 5, boss.x, boss.y, 0., 0.);
                    break;
                case 21:
                    scatterItems(32, 2, boss.x, boss.y, 300.0, 300.0);
                    scatterItems(1111, 3, boss.x, boss.y, 300.0, 300.0);
                    scatterItems(6666, 4, boss.x, boss.y, 300.0, 300.0);
                    break;
                case 22:
                    scatterItems(48, 2, boss.x, boss.y, 350.0, 350.0);
                    scatterItems(2222, 3, boss.x, boss.y, 350.0, 350.0);
                    scatterItems(5555, 4, boss.x, boss.y, 350.0, 350.0);
                    break;
                case 23:
                    scatterItems(64, 2, boss.x, boss.y, 400.0, 400.0);
                    scatterItems(3333, 3, boss.x, boss.y, 400.0, 400.0);
                    scatterItems(4444, 4, boss.x, boss.y, 400.0, 400.0);
                    break;
                case 25:
                    scatterItems(1, 5, boss.x, boss.y, 0., 0.);
                    scatterItems(48, 2, boss.x, boss.y, 350.0, 350.0);
                    scatterItems(2222, 3, boss.x, boss.y, 350.0, 350.0);
                    scatterItems(5555, 4, boss.x, boss.y, 350.0, 350.0);
                    break;
            }
            eraseBullets[1] = 1;
            eraseLasers[1] = 1;
        } else {
            boss.capture = 0;
            eraseBullets[0] = 1;
            eraseLasers[0] = 1;
        }
        --boss.phase;
        if (boss.flag)
            boss.flag = 0;
        if (reversed)
            reversed = 0;
        ResetFrequencySoundMem(sounds[2]);
        for (i = 0; 2 > i; ++i)
            if (hpPitch[i])
                hpPitch[i] = 0;
        for (i = 0; 12 > i; ++i)
            if (boss.satellite[i])
                boss.satellite[i] = 0;
        if (boss.spell > 0) {
            playTimer.active = 1;
            playTimer.frame = 0;
            playTimer.captured = boss.capture;
            if (boss.capture) {
                Points basis = runData.bonus;
                bool big;
                if (basis >= 1000000000000ui64) {
                    basis /= 10;
                    big = true;
                } else
                    big = false;
                Points value = basis + (basis * runData.mult[0] + basis / 10 * runData.mult[1] +
                                        basis / 100 * runData.mult[2]) *
                                           (Points(runData.stage) - 1);
                if (boss.spell == 3 || boss.spell == 7 || boss.spell == 13 || boss.spell == 19 ||
                    boss.spell == 27 || boss.spell == 49)
                    value *= Points(runData.difficulty) + runData.stage + 1;
                if (boss.spell == 26 || boss.spell == 39 || boss.spell == 40 || boss.spell == 48)
                    value *= 3;
                Points award = value / (boss.time * 60) * (boss.time * 59 - boss.frame + 210);
                if (award > value)
                    award = value;
                Points temp = award;
                if (temp > 9999999999999999990ui64)
                    temp = 9999999999999999990ui64;
                award = temp;
                award = award / 10 * 10;
                if (runData.difficulty == 3) {
                    runData.high *= 2;
                    addScore(runData.score);
                }
                int factor = (runData.stage + runData.difficulty) * 128;
                if (big)
                    factor *= 10;
                for (i = 0; i < factor; ++i)
                    addScore(award);
                playTimer.award = award * factor;
                runData.bonus += runData.bonus / 4;
                runData.power += runData.power / 8;
                // Count every capture. Only live play updates the personal record.
                ++runData.captures;
                if (!playbackState.watching) {
                    ++boards[runData.ship + 2 * runData.difficulty].spell[boss.spell].captured;
                }
                PlaySoundMem(sounds[10], DX_PLAYTYPE_BACK);
                spawnEffect(2, 2, runData.x, runData.y);
                if (runData.difficulty == 3 && runData.captures == 1)
                    scatterItems(1, 5, boss.x, boss.y, 0., 0.);
            }
        }
        if (boss.phase > 0) {
            switch (boss.id) {
                case 1:
                    switch (boss.phase) {
                        case 2:
                            beginPhase(6500, 0, 15, 0);
                            break;
                        case 1:
                            beginPhase(10000, 1, 18, 1);
                            break;
                    }
                    break;
                case 2:
                    switch (boss.phase) {
                        case 4:
                            beginPhase(14000, 0, 18, 0);
                            break;
                        case 3:
                            beginPhase(21000, 1, 21, 2);
                            break;
                        case 2:
                            beginPhase(17000, 0, 21, 0);
                            break;
                        case 1:
                            beginPhase(24000, 1, 24, 3);
                            break;
                    }
                    break;
                case 3:
                    switch (boss.phase) {
                        case 2:
                            beginPhase(22000, 0, 18, 0);
                            break;
                        case 1:
                            beginPhase(30000, 2, 21, 4);
                            break;
                    }
                    break;
                case 4:
                    switch (boss.phase) {
                        case 5:
                            beginPhase(23000, 0, 21, 0);
                            break;
                        case 4:
                            beginPhase(27500, 2, 24, 5);
                            break;
                        case 3:
                            beginPhase(25000, 0, 24, 0);
                            break;
                        case 2:
                            beginPhase(42500, 2, 27, 6);
                            break;
                        case 1:
                            beginPhase(35000, 2, 30, 7);
                            break;
                    }
                    break;
                case 5:
                    switch (boss.phase) {
                        case 3:
                            beginPhase(21000, 0, 21, 0);
                            break;
                        case 2:
                            beginPhase(25000, 3, 27, 8);
                            break;
                        case 1:
                            beginPhase(34000, 3, 30, 9);
                            break;
                    }
                    break;
                case 6:
                    switch (boss.phase) {
                        case 7:
                            beginPhase(20000, 0, 24, 0);
                            break;
                        case 6:
                            beginPhase(32000, 3, 33, 10);
                            break;
                        case 5:
                            beginPhase(27000, 0, 27, 0);
                            break;
                        case 4:
                            beginPhase(34000, 3, 36, 11);
                            break;
                        case 3:
                            beginPhase(22000, 0, 30, 0);
                            break;
                        case 2:
                            beginPhase(31000, 3, 39, 12);
                            break;
                        case 1:
                            beginPhase(100000, 3, 100, 13);
                            break;
                    }
                    break;
                case 7:
                    switch (boss.phase) {
                        case 3:
                            beginPhase(22500, 0, 27, 0);
                            break;
                        case 2:
                            beginPhase(30000, 4, 36, 14);
                            break;
                        case 1:
                            beginPhase(47500, 4, 39, 15);
                            break;
                    }
                    break;
                case 8:
                    switch (boss.phase) {
                        case 7:
                            beginPhase(36000, 4, 42, 16);
                            break;
                        case 6:
                            beginPhase(28000, 0, 30, 0);
                            break;
                        case 5:
                            beginPhase(39000, 4, 39, 17);
                            break;
                        case 4:
                            beginPhase(32000, 0, 33, 0);
                            break;
                        case 3:
                            beginPhase(47000, 4, 42, 18);
                            break;
                        case 2:
                            beginPhase(36000, 0, 36, 0);
                            break;
                        case 1:
                            beginPhase(111111, 4, 100, 19);
                            break;
                    }
                    break;
                case 9:
                    switch (boss.phase) {
                        case 4:
                            beginPhase(28000, 0, 33, 0);
                            break;
                        case 3:
                            beginPhase(36000, 5, 39, 20);
                            break;
                        case 2:
                            beginPhase(50000, 11, 42, 21);
                            break;
                        case 1:
                            beginPhase(44000, 5, 45, 22);
                            break;
                    }
                    break;
                case 10:
                    switch (boss.phase) {
                        case 8:
                            beginPhase(32000, 0, 36, 0);
                            break;
                        case 7:
                            beginPhase(40000, 5, 48, 23);
                            break;
                        case 6:
                            beginPhase(35000, 0, 39, 0);
                            break;
                        case 5:
                            beginPhase(52500, 5, 51, 24);
                            break;
                        case 4:
                            beginPhase(65000, 5, 54, 25);
                            break;
                        case 3:
                            beginPhase(48000, 0, 42, 0);
                            break;
                        case 2:
                            beginPhase(80000, 12, 57, 26);
                            break;
                        case 1:
                            beginPhase(150000, 6, 128, 27);
                            break;
                    }
                    break;
                case 15:
                    switch (boss.phase) {
                        case 10:
                            beginPhase(28000, 0, 39, 0);
                            break;
                        case 9:
                            beginPhase(35000, 7, 54, 34);
                            break;
                        case 8:
                            beginPhase(33000, 0, 42, 0);
                            break;
                        case 7:
                            beginPhase(37000, 7, 57, 35);
                            break;
                        case 6:
                            beginPhase(40000, 7, 60, 36);
                            break;
                        case 5:
                            beginPhase(36000, 0, 45, 0);
                            break;
                        case 4:
                            beginPhase(42000, 8, 63, 37);
                            break;
                        case 3:
                            beginPhase(65000, 8, 66, 38);
                            break;
                        case 2:
                            beginPhase(95000, 8, 100, 39);
                            break;
                        case 1:
                            beginPhase(120000, 13, 128, 40);
                            break;
                    }
                    break;
                case 16:
                    switch (boss.phase) {
                        case 12:
                            beginPhase(21000, 0, 68, 0);
                            break;
                        case 11:
                            beginPhase(49000, 21, 68, 41);
                            break;
                        case 10:
                            beginPhase(42000, 21, 68, 42);
                            break;
                        case 9:
                            beginPhase(28000, 21, 68, 43);
                            break;
                        case 8:
                            beginPhase(23000, 0, 68, 0);
                            break;
                        case 7:
                            beginPhase(44000, 25, 68, 44);
                            break;
                        case 6:
                            beginPhase(57000, 22, 68, 45);
                            break;
                        case 5:
                            beginPhase(36000, 22, 68, 46);
                            break;
                        case 4:
                            beginPhase(25000, 0, 68, 0);
                            break;
                        case 3:
                            beginPhase(40000, 23, 68, 47);
                            break;
                        case 2:
                            beginPhase(32136900, 23, 68, 48);
                            break;
                        case 1:
                            beginPhase(167000, 23, 167, 49);
                            break;
                    }
                    break;
                case 17:
                    switch (boss.phase) {
                        case 1:
                            beginPhase(119000, 23, 167, 50);
                            break;
                    }
                    break;
                case 99:
                    beginPhase(1000, 0, 100, 0);
                    break;
            }
            if (boss.spell > 0) {
                PlaySoundMem(sounds[13], DX_PLAYTYPE_BACK);
                if (!playbackState.watching)
                    ++boards[runData.ship + 2 * runData.difficulty].spell[boss.spell].attempts;
                ++runData.seen;
            } else
                PlaySoundMem(sounds[15], DX_PLAYTYPE_BACK);
        } else {
            PlaySoundMem(sounds[7], DX_PLAYTYPE_BACK);
            boss.active = 0;
            boss.spell = 0;
            boss.frame = 0;
            spawnEffect(11, 4, boss.x, boss.y);
            for (i = 0; i < 9; ++i)
                spawnEffect(1, 4, boss.x - 128. + randomFloat(256.), boss.y - 108. + randomFloat(216.));
            if (boss.id < 9)
                scatterItems(1, 6, boss.x, boss.y, 0., 0.);
            if (boss.id == 9 && runData.stage == 5) {
                scatterItems(1, 5, boss.x, boss.y, 0., 0.);
                for (i = 0; i < 11; ++i)
                    if (CheckSoundMem(musicBank[i]) == 1)
                        StopSoundMem(musicBank[i]);
                PlaySoundMem(musicBank[6], DX_PLAYTYPE_LOOP);
            }
            if (boss.id == 10 && runData.stage == 5)
                scatterItems(1, 3, boss.x, boss.y, 0., 0.);
            if (boss.id == 15 && runData.stage == 7) {
                scatterItems(3, 6, boss.x, boss.y, 32., 32.);
                for (i = 0; i < 11; ++i)
                    if (CheckSoundMem(musicBank[i]) == 1)
                        StopSoundMem(musicBank[i]);
                PlaySoundMem(musicBank[8], DX_PLAYTYPE_LOOP);
            }
        }
    }
}

const char* spellName(short spell, bool alternate) {
    switch (spell) {
        case 1:
            if (!alternate)
                return "流転「フォースリング」";
            return "流天「ルーンスリング」";
        case 2:
            if (!alternate)
                return "流輪「スターチェイン」";
            return "流光「ナイトサーカス」";
        case 3:
            if (!alternate)
                return "流星「アルテマメテオ」";
            return "流局「チェックメテオ」";
        case 4:
            if (!alternate)
                return "神威「シンパニッシュメント」";
            return "神威「ヤールングレイプル」";
        case 5:
            if (!alternate)
                return "輪廻「アミギュレイション」";
            return "転生「イーハトーヴ・アリス」";
        case 6:
            if (!alternate)
                return "雷雨「デスファンファング」";
            return "雷夏「ルミネスＣトレイン」";
        case 7:
            if (!alternate)
                return "波粒「リプルドロップリズム」";
            return "大波「ドバドバドーバー海峡」";
        case 8:
            if (!alternate)
                return "決意「バトルドゥーム」";
            return "決死「ハデスドゥーム」";
        case 9:
            if (!alternate)
                return "簾床「ヘヴンズフロア」";
            return "簾壁「オラクルゼウス」";
        case 10:
            if (!alternate)
                return "御柱「ガンキャノンレーション」";
            return "怨柱「レジスタンスブラスター」";
        case 11:
            if (!alternate)
                return "建築「セパレートビルディング」";
            return "建設「ノンフューチャーアース」";
        case 12:
            if (!alternate)
                return "視姦「ナイトメアストーカー」";
            return "死界「ヨグ＝ソートス」";
        case 13:
            if (!alternate)
                return "異次元「ラストディメンジョン」";
            return "「混沌メビウス」";
        case 14:
            if (!alternate)
                return "業火「ソニックメルトファイア」";
            return "劫火「イグニスの冥炎回廊」";
        case 15:
            if (!alternate)
                return "双虹「レインボークライン」";
            return "双姫「ロストエンジェルス」";
        case 16:
            if (!alternate)
                return "隕槍「ギャラクティックランス」";
            return "神槍「ンドゥルアバランシュ」";
        case 17:
            if (!alternate)
                return "弦弧「スプリンタースクランブル」";
            return "楚歌「ハルバルディン」";
        case 18:
            if (!alternate)
                return "風穴「セキュリティアホール」";
            return "封穴「ミョルニルペンダント」";
        case 19:
            if (!alternate)
                return "魔神「ネメシスワールド」";
            return "邪神「トータルアビス」";
        case 20:
            if (!alternate)
                return "因果「アークフェイト」";
            return "応報「メギドブレイク」";
        case 21:
            if (!alternate)
                return "天照「サンライズブリジット」";
            return "粒子「ナノクエイカー」";
        case 22:
            if (!alternate)
                return "円環「ラグナロックレクイエム」";
            return "回環「イデア・デイ」";
        case 23:
            if (!alternate)
                return "忍法「シークタイフーン」";
            return "舞法「エターナルロンド」";
        case 24:
            if (!alternate)
                return "傷跡「スクラッチレコード」";
            return "遺跡「ナラクノハナ」";
        case 25:
            if (!alternate)
                return "装飾「ロマンキネシス」";
            return "銀河「メルクの星屑幻灯」";
        case 26:
            if (!alternate)
                return "邪眼「デスグラッシーズ」";
            return "「ソウルイレイザー」";
        case 27:
            if (!alternate)
                return "「インサニティアプロミネンス」";
            if (!denseMode)
                return "最終章「イリュージョン」";
            return "真・最終章「超時空次元波動砲」";
        case 28:
            return "「６－１－１」";
        case 29:
            return "「６－１－２」";
        case 30:
            return "「６－１－３」";
        case 31:
            return "「６－１－４」";
        case 32:
            return "「６－１－５」";
        case 33:
            return "「６－１－６」";
        case 34:
            return "輝石「トラペゾヘドロン」";
        case 35:
            return "雷盆「ファンファンタスティカ」";
        case 36:
            return "簾咲「エヴァッカーペット」";
        case 37:
            return "無窮「ヴォイドリコール」";
        case 38:
            return "地和「グッバイヘヴン」";
        case 39:
            return "反攻「リバースペインリング」";
        case 40:
            return "幻月「プラネットＸ」";
        case 41:
            return "損傷「月面大地殻変動」";
        case 42:
            return "衛星「サテライトレーザー」";
        case 43:
            return "改竄「ジャミングウェーブ」";
        case 44:
            return "咎人「音を斬穫せし者」";
        case 45:
            return "天体「サニーシンドローム」";
        case 46:
            return "度数６７「老白干酒の海」";
        case 47:
            return "切札「光の護封剣」";
        case 48:
            return "「妖精波紋疾走」";
        case 49:
            return "「封じられし精なる暁」";
        case 50:
            return "「封じられし精なる暁　練習用」";
        default:
            return "「弾幕制作中……」";
    }
}


void drawSpellBanner() {
    const char* name = spellName(boss.spell, runData.difficulty == 2);
    int color = boss.capture ? GetColor(255, 225, 225) : GetColor(192, 96, 96);
    SetDrawBright(int(127. * sin(boss.frame / 30.) + 127.), 0, 255);
    DrawRotaGraphF(188, 56, 1., 0., imageSpell00, 1, 0);
    SetDrawBright(255, 255, 255);
    DrawStringToHandle(48, 48, name, color, font18, 0, 0);
    drawNumber(352, 36, boards[runData.ship + 2 * runData.difficulty].spell[boss.spell].captured);
    drawNumber(352, 56, boards[runData.ship + 2 * runData.difficulty].spell[boss.spell].attempts);
    const int gray = int(sin(boss.frame / 30.) * 55. + 200.);
    DrawLine(368, 56, 412, 56, GetColor(gray, gray, gray), 1);
}



void moveBossTo(int start, int duration, double x, double y) {
    if (boss.frame == start) {
        double direction = directionAngle(x - boss.x, y - boss.y);
        double speed = pow(pow(x - boss.x, 2.) + pow(y - boss.y, 2.), 0.5) / duration;
        boss.dx = cos(direction) * speed;
        boss.dy = sin(direction) * speed;
    }
    if (boss.frame < start + duration && boss.frame >= start) {
        boss.x += boss.dx;
        boss.y += boss.dy;
    }
}

void bossRoam(int delay) {
    if (boss.frame < delay)
        return;
    if (boss.frame % (2 * delay) == 0) {
        boss.dy = randomFloat(32.);
        if (!GetRand(1))
            boss.dy *= -1.;
        if (boss.x <= runData.x)
            boss.dx = 32. + randomFloat(32.);
        else
            boss.dx = -32. - randomFloat(32.);
        if (boss.x < 128.)
            boss.dx = 64.;
        if (boss.x > 320.)
            boss.dx = -64.;
        if (boss.y < 80.)
            boss.dy = 64.;
        if (boss.y > 144.)
            boss.dy = -64.;
    }
    if (boss.frame >= delay && boss.frame % (2 * delay) >= delay) {
        boss.x += travel(1, delay, boss.x, boss.y, boss.x + boss.dx, boss.y + boss.dy);
        boss.y += travel(0, delay, boss.x, boss.y, boss.x + boss.dx, boss.y + boss.dy);
        if (boss.x < 64.)
            boss.x = 64.;
        else if (boss.x > 384.)
            boss.x = 384.;
        if (boss.y < 40.)
            boss.y = 40.;
        else if (boss.y > 144.)
            boss.y = 144.;
    }
}
