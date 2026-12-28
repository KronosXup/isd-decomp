#include "GV.h"

double randomFloat(double limit) {
    return GetRand(int(limit * 1000000.0)) / 1000000.0;
}

Score smallerScore(Score score, Score limit) {
    if (score > limit)
        score = limit;
    return score;
}

double distanceBetween(double x, double y, double tx, double ty) {
    return pow(pow(tx - x, 2.0) + pow(ty - y, 2.0), 0.5);
}

double point(double x, double r, double a, bool h) {
    const double dist = r, angle = a;
    return x + dist * (h ? cos(angle) : sin(angle));
}


double stepToward(char horizontal, int duration, double x, double y, double tx, double ty) {
    const double dx = tx - x, dy = ty - y;
    const double speed = pow(pow(dy, 2.0) + pow(dx, 2.0), 0.5) / duration;
    const double angle = directionAngle(dx, dy);
    if (horizontal == 1)
        return cos(angle) * speed;
    return sin(angle) * speed;
}

void fadeBullet(int id) {
    bullets[id].active = 0;
    bullets[id].fading = 1;
    bullets[id].grazed = 0;
    bullets[id].fadeAge = 0;
    bullets[id].age = 0;
    bullets[id].fadeX = bullets[id].x;
    bullets[id].fadeY = bullets[id].y;
    bullets[id].x = 0;
    bullets[id].y = 0;
}

void fadeLaser(int id) {
    lasers[id].active = 0;
    lasers[id].fading = 1;
    lasers[id].fadeAge = 0;
    lasers[id].age = 0;
    lasers[id].fadeX = lasers[id].x;
    lasers[id].fadeY = lasers[id].y;
    lasers[id].x = 0;
    lasers[id].y = 0;
}

void spawnEffect(char kind, char variant, double x, double y) {

    for (int i = 0; i < 32; ++i) {
        if (effects[i].active == 0) {

            effects[i].active = 1;
            effects[i].kind = kind;
            effects[i].variant = variant;
            effects[i].age = 0;
            effects[i].x = x;
            effects[i].y = y;
            break;
        }
    }
}

void spawnParticle() {
    for (int i = 0; i < 1024; ++i) {
        if (!sparks[i].active) {
            sparks[i].active = 1;
            sparks[i].age = 0;
            sparks[i].x = runData.x;
            sparks[i].y = runData.y;
            sparks[i].heading = randomFloat(2.) * 3.14159265358979323846;
            sparks[i].rotation = randomFloat(2.) * 3.14159265358979323846;
            sparks[i].speed = randomFloat(3.5) + 2.5;
            return;
        }
    }
}

int loopRange(int val, int first, int last) {
    if (val < first)
        val = last;
    else if (val > last)
        val = first;
    return val;
}

Score clampScore(Score value, Score low, Score high) {
    if (value < low)
        value = low;
    else if (value > high)
        value = high;
    return value;
}
