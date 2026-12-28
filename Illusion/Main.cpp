#include "GV.h"

Tick lastTickMs = {0};
char titleChoice = 0;
char listChoice = 0;
char chosenDifficulty = 0;
char chosenShip = 0;
char optionRow = 0;
char menuRow = 0;
char menuColumn = 0;
char hitPending = 0;
StageSnapshot stageSnapshots[11] = {0};
Boss emptyBoss = {0};
float replayMean[144000] = {0};
char hpPitch[2] = {0};
char reversed = 0;
char paused = 0;
int padHeld[9] = {0};
int imageFlame = 0;
int stageBackground[2] = {0};
int imageBackground21 = 0;
int imageBackground23 = 0;
char nameEntry[10] = {0};
char bossScene = 0;
char ended = 0;
int stoneImages[2] = {0};
int imageLunarChild = 0;
char dateLabel[18] = {0};
char pauseAction = 0;
char nameLength = 0;
StageSnapshot runData = {0};
char playerName[10] = {0};
char hitTraining = 0;
char noRescue = 0;
char submenu = 0;
char selected = 0;
char detail = 0;
bool practiceSelected = 0;
char nameEdit = 0;
char recordPage = 0;
char showHitbox = 0;
char onTitle = 0;
int frameCounter = 0;
Enemy emptyEnemy = {0};
int continueCounter = 0;
int imageScoreBoard0 = 0;
int imageScoreBoard1 = 0;
int imageScoreBase = 0;
Finish emptyFinish = {0};
Laser emptyLaser = {0};
Spark sparks[1024] = {0};
Bullet emptyBullet = {0};
int levelOffset = 0;
int imageGauge = 0;
int imageEnemyMarker = 0;
int imageYajirushi = 0;
int imageGraze = 0;
int imagePower = 0;
int sounds[19] = {0};
int shotTextures[7] = {0};
GameTimer playTimer = {0};
int itemTextures[8] = {0};
char whiteBomb[2] = {0};
char pauseCursor = 0;
char bulletLimitHit = 0;
int runFrame = 0;
double meanFrameMs = 0;
int imageSlow0 = 0;
int imageSlow1 = 0;
int endScreens[6] = {0};
Laser lasers[2048] = {0};
char replayPlayerName[10] = {0};
char denseMode = 0;
char endPractice = 0;
short brightnessLevel = 0;
char practiceId = 0;
Board boards[8] = {0};
int imageBGEX01 = 0;
int imageBGEX02 = 0;
int imageBGEX03 = 0;
int imageLevel = 0;
int imageLevelSelect = 0;
int runStarted = 0;
int padThreshold = 0;
int imageTitle00 = 0;
int imageTitle01 = 0;
int imageCircle = 0;
int effectSheets[6] = {0};
short bombTimer = 0;
Effect emptyEffect = {0};
int stepsPerFrame = 0;
int timerBase = 0;
Enemy enemies[128] = {0};
int imageStageName = 0;
int imageStageClear = 0;
int imageEnding = 0;
int stageFrame = 0;
Item items[8192] = {0};
double gameVersion = 0;
char powerLevels[10] = {0};
int frameTimes[60] = {0};
Shot emptyShot = {0};
Finish result = {0};
double displaySize = 0;
Effect effects[32] = {0};
Records history = {0};
short immunity = 0;
int keyHold[256] = {0};
char keyEdge[256] = {0};
int musicBank[11] = {0};
int font18 = 0;
int font24 = 0;
int font14 = 0;
int font16 = 0;
int font64 = 0;
int serialNumber = 0;
int cursorFrames[4] = {0};
NameCursor cursor = {0};
Playback playbackState = {0};
unsigned char inputs[144000] = {0};
StageBest bests[6][5] = {0};
GameTimer emptyTimer = {0};
int beamSheets[3][7] = {0};
int imageLine0 = 0;
int imageLine1 = 0;
int imageLine2 = 0;
int hitAge = 0;
int imageTitleMenu0 = 0;
int imageTitleMenu1 = 0;
int imageResult = 0;
Spark emptySpark = {0};
int imagePlayer0[2] = {0};
Bullet bullets[8192] = {0};
int padNow = 0;
char eraseBullets[2] = {0};
Boss boss = {0};
Shot playerShots[144] = {0};
Item playerShotEnd = {0};
char padEdge[9] = {0};
DisplayState display = {0};
double ringAngle = 0;
double ringScale = 0;
double sceneryAngle = 0;
double menuZoom = 0;
int timerSlot = 0;
char eraseLasers[2] = {0};
char replayListData[128][260] = {0};
int imageSpell00 = 0;
int imageSpell01 = 0;
int imageBonus = 0;
int padBindings[5] = {0};
int volumes[2] = {0};
int windowed = 0;
int displayPoints = 0;
int backgroundLight = 0;
char extends[5] = {0};

int Setup() {
    char title[40];
    ReadConfig();
    sprintf(title, "ILLUSION - Super Dimension.  Ver%1.2f", 1.30);
    SetMainWindowText(title);
    ChangeWindowMode(windowed);
    SetGraphMode(640, 480, 32, 60);
    SetWindowSizeExtendRate(displaySize);
    SetOutApplicationLogValidFlag(0);
    SetAlwaysRunFlag(1);
    SetWindowIconID(100);
    SetUseDXArchiveFlag(1);
    SetDXArchiveExtension("dat");
    return DxLib_Init();
}

int stepFrame() {
    ClsDrawScreen();
    if (GetActiveFlag()) {
        KeyboardEdges();
        GamepadEdges();
    } else {
        memset(keyEdge, 0, sizeof(keyEdge));
        memset(keyHold, 0, sizeof(keyHold));
        memset(padEdge, 0, sizeof(padEdge));
        memset(padHeld, 0, sizeof(padHeld));
    }

    if (frameCounter <= 1) {
        LoadGraphScreen(280, 420, "img\\NowIllusioning.png", 1);
        if (frameCounter == 1) {
            LoadScores();
            Fonts();
            Sprites();
            Music();
            Sounds();
            KeyConfig();
            SetDrawMode(DX_DRAWMODE_BILINEAR);
            returnTitle();
        }
    } else if (!onTitle) {
        Shortcuts();
        for (int i = 0; i < stepsPerFrame; ++i) {
            if (!ended) {
                if (!paused) {
                    updatePilot();
                    updateWeapons();
                    StageEvents();
                    simulateField();
                }
                updatePause();
            }
            updateGameOver();
        }
        RenderGame();
    } else if (Title() == -1)
        return -1;

    ++frameCounter;
    Clock();
    Screenshot();
    ScreenFlip();
    if (ProcessMessage() == -1)
        return -1;
    return 0;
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

void Clock() {
    int wait = 0;
    if (timerSlot == 0) {
        if (lastTickMs.value != 0)
            wait = timerBase + 1000 - GetNowCount();
    } else {
        wait = int(timerBase + timerSlot * (1000. / 60.)) - GetNowCount();
    }
    if (wait > 0)
        Sleep(wait);
    int now = GetNowCount();
    if (!timerSlot)
        timerBase = now;
    frameTimes[timerSlot] = now - lastTickMs.value;
    lastTickMs.value = now;
    if (timerSlot == 59) {
        meanFrameMs = 0.;
        for (int i = 0; i < 60; ++i)
            meanFrameMs += frameTimes[i];
        meanFrameMs /= 60;
    }
    ++timerSlot;
    timerSlot %= 60;
}

void DisplayFps() {
    if (meanFrameMs != 0) {
        double fps = 1000. / meanFrameMs;
        int color;
        if (fps >= 61)
            color = GetColor(255, 128, 128);
        else if (fps >= 59)
            color = GetColor(255, 255, 255);
        else if (fps >= 45)
            color = GetColor(128, 128, 255);
        else if (fps >= 30)
            color = GetColor(64, 64, 255);
        else if (fps >= 15)
            color = GetColor(32, 32, 255);
        else
            color = GetColor(0, 0, 255);
        SetDrawBright(255, 255, 255);
        DrawFormatStringToHandle(562, 464, color, font16, "%2.1fFPS", fps);
    }
}
