#pragma once

#include "struct.h"

// Main.cpp
int Setup();
int stepFrame();
void Clock();
void DisplayFps();

// Bullet.cpp
void moveBullet(int i);
void moveLaser(int i);

// Enemy.cpp
void enemyDefeated(int enemy);
void setCourse(int id, int at, double direction, double speed);
void turnOver(int id, int first, int duration, double turn, double acceleration);
void moveEnemy(int enemy);
void spawnEnemy(int time, int route, int pattern, int x, int y, int hp, int kind, int drop);

// EnemyShot.cpp
int shootFan(int time, int start, int interval, int motion, int count, int layers, int kind, int color,
             double x, double y, double angle, double arc, double speed, double lastSpeed);
void sweepLaser(int time, int start, int interval, char fixed, int delay, int motion, int count, int kind,
                int color, double x, double y, double angle, double arc, double speed, double width,
                double length);
void enemyVolley(int enemy);

// Draw.cpp
int comboColor(int color);
int scoreColor(int color);
void drawCursor(int t, double x, double y, double size);
void RenderGame();

// Collision.cpp
void simulateField();

// Stage.cpp
void captureStage();
void endWave(int at);
void stageOne();
void stageTwo();
void stageThree();
void stageFour();
void stageFive();
void stageExtra();
void practiceBoss();
void credits();
void StageEvents();

// Menu.cpp
void drawRecordCursor(bool show);
void drawTitleMenu();
void beginNameInput();
void enterName();
void selectDifficulty();
void selectExtra();
void selectPractice();
void replayList();
void records();
void musicRoom();
void settings();
int Title();

// Score.cpp
void scoreDigits(int width, Points value);
void drawScore(int x, int y, Points value, bool pad, int separator);
void drawRepeatedDigit(int count, int spacing, int digit);
void drawScoreSmall(int x, int row, int spacing, int width, int scale, Points value);
void drawNumber(int x, int y, Points value);
void addScore(Points value);
void updateScore();
void drawScorePanel();

// Input.cpp
void KeyboardEdges();
void GamepadEdges();
void Shortcuts();

// Player.cpp
void configureShot();
void updatePower();
void fireStraight(int color, int damage, double speed);
void startBomb(int protection, int duration);
void updateWeapons();
void resetContinue();
void startRun();
void updatePilot();
void updateGameOver();
void updatePause();

// Item.cpp
void scatterItems(int count, int kind, double x, double y, double spreadX, double spreadY);
void collectItem(int i, Score bonus);
void advanceItems();

// File.cpp
void SaveScores();
void LoadScores();
void writeConfig(bool reset);
void ReadConfig();
void KeyConfig();
void Screenshot();
void saveReplay();
void readReplayHeader(const char* file);
void Fonts();
void Sprites();
void Music();
void Sounds();
void StageStart();
void saveKeyConfig();

// Math.cpp
double randomFloat(double limit);
Score smallerScore(Score score, Score limit);
double distanceBetween(double x, double y, double tx, double ty);
double stepToward(char horizontal, int duration, double x, double y, double tx, double ty);
void fadeBullet(int id);
void fadeLaser(int id);
void spawnEffect(char kind, char variant, double x, double y);
void spawnParticle();
int loopRange(int val, int first, int last);
Score clampScore(Score value, Score low, Score high);

// System.cpp
void stopMusic();
void stopSounds();
void applyVolume();
void playStageMusic();
void saveRecord();
void returnTitle();
void centerPlayer();

// Boss.cpp
void setBossPhase(short phases, double x, double y, int kind);
void startBoss(char id);
void advanceBoss();
const char* spellName(short spell, bool alternate);
void drawSpellBanner();
void moveBossTo(int start, int duration, double x, double y);
void bossRoam(int delay);

// BossShot.cpp
void bossVolley();

double point(double x, double r, double a, bool h);

static double directionAngle(double dx, double dy) {
    return atan2(dy, dx);
}

static __forceinline double travel(int horizontal, int duration, double x, double y, double tx, double ty) {
    const double vy = ty;
    const double dx = tx - x, dy = vy - y;
    const double speed = pow(pow(dy, 2.) + pow(dx, 2.), .5) / duration;
    const double direction = directionAngle(tx - x, vy - y);
    if (horizontal == 1)
        return cos(direction) * speed;
    return sin(direction) * speed;
}
