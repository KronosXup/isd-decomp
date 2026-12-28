#pragma once

typedef unsigned char Byte;
typedef __int64 Score;
typedef unsigned __int64 Points;

struct Enemy {
    char active, route, attack, kind, drop;
    int age, hp;
    double x, y, angle, speed, spin;
};

struct Bullet {
    char active, grazed, fading, kind, color, fadeAge;
    int motion, radius, age;
    double x, y, angle, speed, fadeX, fadeY, extra;
};

struct Laser {
    char active, fading, fixed, kind, color;
    int motion, age, delay, fadeAge;
    double x, y, angle, speed, width, length, growth, fadeX, fadeY;
};

struct Effect {
    char active, kind, variant;
    int age;
    double x, y;
};

struct Item {
    char active, attract, label, flag, kind, labelAge;
    char count, digits[19];
    Byte red, green, blue;
    double x, y, heading, speed, labelX, labelY, spin;
};

struct Spark {
    char active;
    int age;
    double x, y, heading, rotation, speed;
};

struct Stats {
    short misses, used, pad, breaks, captures, total;
};

struct StageStats {
    short misses, bombs[2], breaks, cards[2], time[2];
};

struct StageSnapshot {
    bool focus;
    char flag, difficulty, stage, ship, lives, bombs, continues, level, mainCount, secondaryCount, special;
    char cooldown, other;
    short mult[3];
    union {
        struct {
            short misses, used, unused, breaks, captures, seen;
            union {
                int elapsed;
                struct {
                    short minutes, seconds;
                };
            };
        };
        Stats stats;
        StageStats stageStats;
    };
    int power, graze, chain, flash, segment, seed, bestHigh, high;
    unsigned __int64 best, score;
    Score bonus;
    double x, y;
};

struct StageBest {
    char reached;
    unsigned __int64 score;
};

struct SpellRecord {
    int captured, attempts;
};

struct Finish {
    char active, rank;
    unsigned __int64 subtotal[3], score[3];
};

struct Board {
    int time[3], games, clears;
    int high[3];
    Points score[3], bonus[3];
    int graze[3];
    char reached[3][2], date[3][18], name[3][10];
    short misses[3];
    union {
        short used[3];
        SpellRecord spell[51];
    };
};

struct Shot {
    char active, impact, color, damage;
    char age;
    double x, y, angle, speed, impactX, impactY;
};

struct GameTimer {
    union {
        int ticks[4];
        struct {
            char active, captured;
            int frame;
            Points award;
        };
    };
};

struct Boss {
    char active, capture, satellite[12], flag, id, phase, kind, phaseFlag;
    short spell;
    int frame, hp, maxHP, pixels, time, tens, units;
    double x, y, satelliteX[12], satelliteY[12], angle, dx, dy;
};

struct __declspec(align(8)) DisplayState {
    char transition, digits[19];
    int hudX, digitX, hudY;
};

struct Playback {
    char watching, saved;
};

struct Records {
    union {
        char flags[48];
        struct {
            char cleared[20];
            union {
                int peak[3];
                struct {
                    int maxPower, maxGraze, maxChain;
                };
            };
            Score maxBonus;
            double maxMultiplier;
        };
    };
};

struct __declspec(align(8)) Tick {
    int value;
};

struct NameCursor {
    char column, row;
};

typedef char CheckEnemy[sizeof(Enemy) == 56 ? 1 : -1];
typedef char CheckBullet[sizeof(Bullet) == 80 ? 1 : -1];
typedef char CheckLaser[sizeof(Laser) == 96 ? 1 : -1];
typedef char CheckEffect[sizeof(Effect) == 24 ? 1 : -1];
typedef char CheckItem[sizeof(Item) == 88 ? 1 : -1];
typedef char CheckSpark[sizeof(Spark) == 48 ? 1 : -1];
typedef char CheckBoard[sizeof(Board) == 600 ? 1 : -1];
typedef char CheckSnap[sizeof(StageSnapshot) == 112 ? 1 : -1];
typedef char CheckBoss[sizeof(Boss) == 288 ? 1 : -1];
