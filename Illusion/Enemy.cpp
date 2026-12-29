#include "GV.h"

inline double aimPlayerFrom(const StageSnapshot& player, const double& x, const double& y);

void enemyDefeated(int enemy) {
    if (enemies[enemy].hp > 0)
        return;
    enemies[enemy].active = 0;
    PlaySoundMem(sounds[1], DX_PLAYTYPE_BACK);
    spawnEffect(0, 1, enemies[enemy].x, enemies[enemy].y);
    addScore((runData.power + 10000) * (runData.chain + 1) * (runData.stage + runData.difficulty) *
             (runData.stage + runData.difficulty) * 10);
    switch (enemies[enemy].drop) {
        case 1:
            scatterItems(1, 1, enemies[enemy].x, enemies[enemy].y, 16.0, 16.0);
            break;
        case 2:
            scatterItems(1, 2, enemies[enemy].x, enemies[enemy].y, 16.0, 16.0);
            break;
        case 3:
            scatterItems(1, 3, enemies[enemy].x, enemies[enemy].y, 16.0, 16.0);
            break;
        case 4:
            scatterItems(1, 4, enemies[enemy].x, enemies[enemy].y, 16.0, 16.0);
            break;
        case 6:
            scatterItems(1, 6, enemies[enemy].x, enemies[enemy].y, 16.0, 16.0);
            break;
        case 11:
            scatterItems(2, 1, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            scatterItems(1, 3, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            break;
        case 12:
            scatterItems(2, 1, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            scatterItems(2, 3, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            break;
        case 13:
            scatterItems(1, 1, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            scatterItems(2, 3, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            break;
        case 14:
            scatterItems(1, 3, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            scatterItems(2, 4, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            break;
        case 15:
            scatterItems(2, 1, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            scatterItems(1, 3, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            scatterItems(1, 4, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            break;
        case 16:
            scatterItems(1, 3, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            scatterItems(3, 4, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            break;
        case 17:
            scatterItems(2, 3, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            scatterItems(1, 4, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            break;
        case 18:
            scatterItems(5, 3, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            scatterItems(2, 4, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            break;
        case 19:
            scatterItems(1, 2, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            scatterItems(3, 3, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            scatterItems(5, 4, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            break;
        case 21:
            scatterItems(3, 1, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            break;
        case 23:
            scatterItems(3, 3, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            break;
        case 24:
            scatterItems(3, 4, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            break;
        case 25:
            scatterItems(7, 3, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            break;
        case 26:
            scatterItems(1, 2, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            scatterItems(4, 4, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            break;
        case 27:
            scatterItems(1, 2, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            scatterItems(5, 3, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            scatterItems(3, 4, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            break;
        case 28:
            scatterItems(11, 4, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            break;
        case 29:
            scatterItems(6, 3, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            scatterItems(6, 4, enemies[enemy].x, enemies[enemy].y, 32.0, 32.0);
            break;
        case 30:
            scatterItems(12, 1, enemies[enemy].x, enemies[enemy].y, 64.0, 64.0);
            scatterItems(8, 3, enemies[enemy].x, enemies[enemy].y, 64.0, 64.0);
            scatterItems(6, 4, enemies[enemy].x, enemies[enemy].y, 64.0, 64.0);
            break;
        case 31:
            scatterItems(10, 1, enemies[enemy].x, enemies[enemy].y, 64.0, 64.0);
            scatterItems(10, 3, enemies[enemy].x, enemies[enemy].y, 64.0, 64.0);
            scatterItems(12, 4, enemies[enemy].x, enemies[enemy].y, 64.0, 64.0);
            break;
        case 32:
            scatterItems(2, 2, enemies[enemy].x, enemies[enemy].y, 64.0, 64.0);
            scatterItems(12, 3, enemies[enemy].x, enemies[enemy].y, 64.0, 64.0);
            scatterItems(18, 4, enemies[enemy].x, enemies[enemy].y, 64.0, 64.0);
            break;
        case 33:
            scatterItems(1, 2, enemies[enemy].x, enemies[enemy].y, 80.0, 80.0);
            scatterItems(14, 3, enemies[enemy].x, enemies[enemy].y, 80.0, 80.0);
            scatterItems(24, 4, enemies[enemy].x, enemies[enemy].y, 80.0, 80.0);
            break;
        case 34:
            scatterItems(18, 1, enemies[enemy].x, enemies[enemy].y, 80.0, 80.0);
            scatterItems(18, 3, enemies[enemy].x, enemies[enemy].y, 80.0, 80.0);
            scatterItems(18, 4, enemies[enemy].x, enemies[enemy].y, 80.0, 80.0);
            if (runData.difficulty == 0)
                shootFan(1, 1, 1, 1, 9, 7, 1, frameCounter % 7, enemies[enemy].x, enemies[enemy].y,
                         atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 2 * PI, 5.35,
                         5.5);
            else if (runData.difficulty == 1)
                shootFan(1, 1, 1, 1, 13, 11, 1, frameCounter % 7, enemies[enemy].x, enemies[enemy].y,
                         atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 2 * PI, 6.25,
                         6.5);
            else
                shootFan(1, 1, 1, 1, 17, 15, 1, frameCounter % 7, enemies[enemy].x, enemies[enemy].y,
                         atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 2 * PI, 7.15,
                         7.5);
            break;
        case 35:
            scatterItems(7, 1, enemies[enemy].x, enemies[enemy].y, 96.0, 96.0);
            scatterItems(20, 3, enemies[enemy].x, enemies[enemy].y, 96.0, 96.0);
            scatterItems(25, 4, enemies[enemy].x, enemies[enemy].y, 96.0, 96.0);
            if (boss.active)
                break;
            scatterItems(3, 6, enemies[enemy].x, enemies[enemy].y, 128.0, 64.0);
            if (runData.difficulty == 0)
                shootFan(1, 1, 1, 1, 360, 4, 0, 0, enemies[enemy].x, enemies[enemy].y,
                         atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 2 * PI, 0.4, 0.7);
            else if (runData.difficulty == 1)
                shootFan(1, 1, 1, 1, 540, 6, 0, 0, enemies[enemy].x, enemies[enemy].y,
                         atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 2 * PI, 0.5, 0.8);
            else
                shootFan(1, 1, 1, 1, 720, 8, 0, 0, enemies[enemy].x, enemies[enemy].y,
                         atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 2 * PI, 0.6, 0.9);
            break;
        case 36:
            scatterItems(3, 2, enemies[enemy].x, enemies[enemy].y, 96.0, 96.0);
            scatterItems(24, 3, enemies[enemy].x, enemies[enemy].y, 96.0, 96.0);
            scatterItems(36, 4, enemies[enemy].x, enemies[enemy].y, 96.0, 96.0);
            break;
        case 37:
            scatterItems(18, 1, enemies[enemy].x, enemies[enemy].y, 108.0, 108.0);
            scatterItems(28, 3, enemies[enemy].x, enemies[enemy].y, 108.0, 108.0);
            scatterItems(40, 4, enemies[enemy].x, enemies[enemy].y, 108.0, 108.0);
            if (enemies[enemy].age >= 24)
                break;
            if (runData.difficulty == 0)
                shootFan(1, 1, 1, 1, 11, 11, 2, frameCounter % 7, enemies[enemy].x, enemies[enemy].y,
                         atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 2 * PI, 2.2, 7.7);
            else if (runData.difficulty == 1)
                shootFan(1, 1, 1, 1, 23, 23, 2, frameCounter % 7, enemies[enemy].x, enemies[enemy].y,
                         atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 2 * PI, 2.2, 8.8);
            else
                shootFan(1, 1, 1, 1, 35, 35, 2, frameCounter % 7, enemies[enemy].x, enemies[enemy].y,
                         atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 2 * PI, 2.2, 9.9);
            break;
        case 38:
            scatterItems(2, 2, enemies[enemy].x, enemies[enemy].y, 96.0, 96.0);
            scatterItems(20, 3, enemies[enemy].x, enemies[enemy].y, 96.0, 96.0);
            scatterItems(32, 4, enemies[enemy].x, enemies[enemy].y, 96.0, 96.0);
            break;
        case 39:
            scatterItems(3, 2, enemies[enemy].x, enemies[enemy].y, 108.0, 108.0);
            scatterItems(32, 3, enemies[enemy].x, enemies[enemy].y, 108.0, 108.0);
            scatterItems(48, 4, enemies[enemy].x, enemies[enemy].y, 108.0, 108.0);
            break;
        case 40:
            scatterItems(4, 2, enemies[enemy].x, enemies[enemy].y, 128.0, 128.0);
            scatterItems(36, 3, enemies[enemy].x, enemies[enemy].y, 128.0, 128.0);
            scatterItems(36, 4, enemies[enemy].x, enemies[enemy].y, 128.0, 128.0);
            break;
        case 51:
            scatterItems(9, 2, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(24, 3, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(36, 4, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            break;
        case 52:
            scatterItems(9, 2, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(36, 3, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(24, 4, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            break;
        case 53:
            scatterItems(27, 2, enemies[enemy].x, enemies[enemy].y, 196.0, 169.0);
            scatterItems(81, 3, enemies[enemy].x, enemies[enemy].y, 196.0, 169.0);
            scatterItems(243, 4, enemies[enemy].x, enemies[enemy].y, 196.0, 169.0);
            if (boss.active)
                break;
            scatterItems(3, 6, enemies[enemy].x, enemies[enemy].y, 121.0, 81.0);
            scatterItems(1, 5, enemies[enemy].x, enemies[enemy].y, 0., 0.);
            break;
        case 54:
            scatterItems(9, 2, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(24, 3, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(36, 4, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            if (enemies[enemy].age < 16)
                for (int i = 0; i < 50; ++i)
                    shootFan(1, 1, 1, 1, 1, 1, i % 2, frameCounter % 7, enemies[enemy].x, enemies[enemy].y,
                             randomFloat(2.) * PI, 0., 2. + randomFloat(4.), 0.);
            break;
        case 55:
            scatterItems(9, 2, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(36, 3, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(24, 4, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            if (enemies[enemy].age < 16)
                for (int i = 0; i < 50; ++i)
                    shootFan(1, 1, 1, 1, 1, 1, i % 2, frameCounter % 7, enemies[enemy].x, enemies[enemy].y,
                             randomFloat(2.) * PI, 0., 2. + randomFloat(4.), 0.);
            break;
        case 56:
            scatterItems(13, 2, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(48, 3, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(36, 4, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            break;
        case 57:
            scatterItems(13, 2, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(36, 3, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(48, 4, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            break;
        case 58:
            scatterItems(25, 2, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(12, 3, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(24, 4, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            break;
        case 59:
            scatterItems(25, 2, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(24, 3, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(12, 4, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            break;
        case 60:
            scatterItems(1, 2, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(96, 3, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(72, 4, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            break;
        case 61:
            scatterItems(1, 2, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(72, 3, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(96, 4, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            break;
        case 62:
            scatterItems(100, 2, enemies[enemy].x, enemies[enemy].y, 196.0, 169.0);
            scatterItems(50, 3, enemies[enemy].x, enemies[enemy].y, 196.0, 169.0);
            scatterItems(999, 4, enemies[enemy].x, enemies[enemy].y, 256.0, 196.0);
            scatterItems(1, 6, enemies[enemy].x, enemies[enemy].y, 0., 0.);
            break;
        case 63:
            scatterItems(1, 2, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(128, 3, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(96, 4, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            break;
        case 64:
            scatterItems(1, 2, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(96, 3, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(128, 4, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            break;
        case 65:
            scatterItems(50, 2, enemies[enemy].x, enemies[enemy].y, 196.0, 169.0);
            scatterItems(100, 3, enemies[enemy].x, enemies[enemy].y, 196.0, 169.0);
            scatterItems(3000, 4, enemies[enemy].x, enemies[enemy].y, 289.0, 225.0);
            scatterItems(1, 6, enemies[enemy].x, enemies[enemy].y, 0., 0.);
            break;
        case 66:
            scatterItems(32, 2, enemies[enemy].x, enemies[enemy].y, 196.0, 169.0);
            scatterItems(128, 3, enemies[enemy].x, enemies[enemy].y, 196.0, 169.0);
            scatterItems(256, 4, enemies[enemy].x, enemies[enemy].y, 196.0, 169.0);
            break;
        case 67:
            scatterItems(32, 2, enemies[enemy].x, enemies[enemy].y, 196.0, 169.0);
            scatterItems(256, 3, enemies[enemy].x, enemies[enemy].y, 196.0, 169.0);
            scatterItems(128, 4, enemies[enemy].x, enemies[enemy].y, 196.0, 169.0);
            break;
        case 68:
            scatterItems(100, 2, enemies[enemy].x, enemies[enemy].y, 324.0, 256.0);
            scatterItems(500, 3, enemies[enemy].x, enemies[enemy].y, 324.0, 256.0);
            scatterItems(7500, 4, enemies[enemy].x, enemies[enemy].y, 324.0, 256.0);
            scatterItems(1, 6, enemies[enemy].x, enemies[enemy].y, 0., 0.);
            break;
        case 69:
            scatterItems(7777, 3, enemies[enemy].x, enemies[enemy].y, 400.0, 400.0);
            if (boss.active)
                break;
            scatterItems(1, 5, enemies[enemy].x, enemies[enemy].y, 0., 0.);
            break;
        case 70:
            scatterItems(35, 2, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(67, 3, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(32, 4, enemies[enemy].x, enemies[enemy].y, 144., 144.);
            if (enemies[enemy].age < 24)
                shootFan(1, 1, 1, 1, 36, 100, 2, frameCounter % 7, enemies[enemy].x, enemies[enemy].y,
                         atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 2 * PI, 0.1, 15.);
            break;
        case 71:
            scatterItems(35, 2, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(32, 3, enemies[enemy].x, enemies[enemy].y, 144.0, 144.0);
            scatterItems(67, 4, enemies[enemy].x, enemies[enemy].y, 144., 144.);
            if (enemies[enemy].age < 24)
                shootFan(1, 1, 1, 1, 36, 100, 2, frameCounter % 7, enemies[enemy].x, enemies[enemy].y,
                         atan2(runData.y - enemies[enemy].y, runData.x - enemies[enemy].x), 2 * PI, 0.1, 15.);
            break;
    }
}

void setCourse(int id, int at, double direction, double speed) {
    if (enemies[id].age == at) {
        enemies[id].angle = direction * 3.14159265358979323846;
        enemies[id].speed = speed;
    }
}

void turnOver(int id, int first, int duration, double turn, double acceleration) {
    if (enemies[id].age >= first && enemies[id].age < first + duration) {
        enemies[id].angle += turn * 3.14159265358979323846;
        enemies[id].speed += acceleration;
    }
}

void moveEnemy(int enemy) {
    const double pi = 3.14159265358979323846;
    switch (enemies[enemy].route) {

        case 1: {
            setCourse(enemy, 0, 0.45, 7.0);
            setCourse(enemy, 18, 0., 0.);
            setCourse(enemy, 240, 1.55, 2.0);
            break;
        }
        case 2: {
            setCourse(enemy, 0, 0.55, 7.0);
            setCourse(enemy, 18, 0., 0.);
            setCourse(enemy, 240, 1.45, 2.0);
            break;
        }
        case 3: {
            setCourse(enemy, 0, 0.5, 4.0);
            setCourse(enemy, 24, 0., 0.);
            setCourse(enemy, 240, 1.5, 1.5);
            break;
        }
        case 4: {
            setCourse(enemy, 0, 0.5, 2.4);
            turnOver(enemy, 68, 36, 0.013888888888888888, 0.);
            break;
        }
        case 5: {
            setCourse(enemy, 0, 0.5, 2.4);
            turnOver(enemy, 64, 36, -0.013888888888888888, 0.);
            break;
        }
        case 6: {
            setCourse(enemy, 0, 0., 7.0);
            break;
        }
        case 7: {
            setCourse(enemy, 0, 1., 7.0);
            break;
        }
        case 8: {
            const int age = enemies[enemy].age;
            const double sine1 = sin(age * pi / 80.) * 0.4;
            setCourse(enemy, age, 0.5 - sine1, 2.5);
            break;
        }
        case 9: {
            const int age = enemies[enemy].age;
            const double cosine1 = cos(age * pi / 80.) * 0.4;
            setCourse(enemy, age, 0.5 + cosine1, 2.5);
            break;
        }
        case 10: {
            setCourse(enemy, 0, 0.5, 5.5);
            setCourse(enemy, 24, 0., 0.);
            setCourse(enemy, 280, 0.5, 3.25);
            break;
        }
        case 11: {
            setCourse(enemy, 0, 0.5, 2.35);
            break;
        }
        case 12: {
            setCourse(enemy, 0, 0., 2.35);
            break;
        }
        case 13: {
            setCourse(enemy, 0, 1., 2.35);
            break;
        }
        case 14: {
            setCourse(enemy, 0, 1.5, 2.35);
            break;
        }
        case 15: {
            setCourse(enemy, 0, 0.8, 1.5);
            break;
        }
        case 16: {
            setCourse(enemy, 0, 0.2, 1.5);
            break;
        }
        case 17: {
            setCourse(enemy, 0, 1.2, 1.5);
            break;
        }
        case 18: {
            setCourse(enemy, 0, 1.8, 1.5);
            break;
        }
        case 19: {
            setCourse(enemy, 0, 1.5, 12.5);
            turnOver(enemy, 16, 20, 0., -0.4);
            turnOver(enemy, 36, 20, 0.025, 0.);
            break;
        }
        case 20: {
            setCourse(enemy, 0, 1.5, 12.5);
            turnOver(enemy, 16, 20, 0., -0.4);
            turnOver(enemy, 36, 20, -0.025, 0.);
            break;
        }
        case 21: {
            setCourse(enemy, 0, 0.5, 4.5);
            turnOver(enemy, 12, 12, -0.041666666666666664, 0.);
            turnOver(enemy, 18, 20, 0., 0.4);
            break;
        }
        case 22: {
            setCourse(enemy, 0, 0.5, 4.5);
            turnOver(enemy, 12, 12, 0.041666666666666664, 0.);
            turnOver(enemy, 18, 20, 0., 0.4);
            break;
        }
        case 23: {
            setCourse(enemy, 0, 0.9, 1.8);
            break;
        }
        case 24: {
            setCourse(enemy, 0, 0.1, 1.8);
            break;
        }
        case 25: {
            setCourse(enemy, 0, 0., 5.2);
            turnOver(enemy, 55, 15, -0.06666666666666667, 0.);
            break;
        }
        case 26: {
            setCourse(enemy, 0, 1., 5.2);
            turnOver(enemy, 55, 15, 0.06666666666666667, 0.);
            break;
        }
        case 27: {
            setCourse(enemy, 0, 0.5, 4.4);
            turnOver(enemy, 0, 44, 0., -0.1);
            break;
        }
        case 28: {
            setCourse(enemy, 0, 0., 6.0);
            turnOver(enemy, 55, 5, -0.1, 0.);
            turnOver(enemy, 110, 5, -0.1, 0.);
            break;
        }
        case 29: {
            setCourse(enemy, 0, 1., 6.0);
            turnOver(enemy, 55, 5, 0.1, 0.);
            turnOver(enemy, 110, 5, 0.1, 0.);
            break;
        }
        case 30: {
            setCourse(enemy, 0, 0.5, 4.2);
            turnOver(enemy, 0, 42, 0., -0.1);
            setCourse(enemy, 180, 1., -3.0);
            turnOver(enemy, 180, 999, 0., 0.1);
            break;
        }
        case 31: {
            setCourse(enemy, 0, 0.5, 4.2);
            turnOver(enemy, 0, 42, 0., -0.1);
            setCourse(enemy, 180, 0., -3.0);
            turnOver(enemy, 180, 999, 0., 0.1);
            break;
        }
        case 32: {
            setCourse(enemy, 0, 0.5, 5.3);
            turnOver(enemy, 0, 53, 0., -0.1);
            setCourse(enemy, 180, 1., -3.0);
            turnOver(enemy, 180, 999, 0., 0.1);
            break;
        }
        case 33: {
            setCourse(enemy, 0, 0.5, 5.3);
            turnOver(enemy, 0, 53, 0., -0.1);
            setCourse(enemy, 180, 0., -3.0);
            turnOver(enemy, 180, 999, 0., 0.1);
            break;
        }
        case 34: {
            setCourse(enemy, 0, 0.5, 4.9);
            turnOver(enemy, 0, 49, 0., -0.1);
            setCourse(enemy, 210, 1.5, -3.0);
            turnOver(enemy, 210, 999, 0., 0.1);
            break;
        }
        case 35: {
            setCourse(enemy, 0, 1., 4.2);
            turnOver(enemy, 0, 42, 0., -0.1);
            setCourse(enemy, 120, 1., -3.0);
            turnOver(enemy, 120, 999, 0., 0.1);
            break;
        }
        case 36: {
            setCourse(enemy, 0, 0., 4.2);
            turnOver(enemy, 0, 42, 0., -0.1);
            setCourse(enemy, 120, 0., -3.0);
            turnOver(enemy, 120, 999, 0., 0.1);
            break;
        }
        case 37: {
            setCourse(enemy, 0, 0.5, 3.6);
            turnOver(enemy, 32, 8, 0.03125, 0.);
            break;
        }
        case 38: {
            setCourse(enemy, 0, 0.5, 3.6);
            turnOver(enemy, 32, 8, -0.03125, 0.);
            break;
        }
        case 39: {
            setCourse(enemy, 0, 1., 2.4);
            turnOver(enemy, 0, 24, 0., -0.1);
            setCourse(enemy, 54, 1., 1.);
            break;
        }
        case 40: {
            setCourse(enemy, 0, 0., 2.4);
            turnOver(enemy, 0, 24, 0., -0.1);
            setCourse(enemy, 54, 0., 1.);
            break;
        }
        case 41: {
            setCourse(enemy, 0, 0.5, 2.5);
            break;
        }
        case 42: {
            setCourse(enemy, 0, 0.5, 4.2);
            turnOver(enemy, 0, 42, 0., -0.1);
            setCourse(enemy, 300, 1., -3.0);
            turnOver(enemy, 300, 999, 0., 0.1);
            break;
        }
        case 43: {
            setCourse(enemy, 0, 0.5, 4.2);
            turnOver(enemy, 0, 42, 0., -0.1);
            setCourse(enemy, 300, 0., -3.0);
            turnOver(enemy, 300, 999, 0., 0.1);
            break;
        }
        case 44: {
            setCourse(enemy, 0, 0.5, 4.9);
            turnOver(enemy, 0, 49, 0., -0.1);
            setCourse(enemy, 300, 1.5, -3.0);
            turnOver(enemy, 300, 999, 0., 0.1);
            break;
        }
        case 45: {
            setCourse(enemy, 0, 0.25, 2.5);
            break;
        }
        case 46: {
            setCourse(enemy, 0, 0.75, 2.5);
            break;
        }
        case 47: {
            setCourse(enemy, 0, 0., 5.0);
            break;
        }
        case 48: {
            setCourse(enemy, 0, 1., 5.0);
            break;
        }
        case 49: {
            setCourse(enemy, 0, 0.5, 2.5);
            const double heading1 = aimPlayerFrom(runData, enemies[enemy].x, enemies[enemy].y);
            setCourse(enemy, 90, heading1 / pi, 3.5);
            break;
        }
        case 50: {
            setCourse(enemy, 0, 0.5, 11.5);
            break;
        }
        case 51: {
            setCourse(enemy, 0, 0.5, 4.0);
            turnOver(enemy, 0, 20, 0., -0.2);
            turnOver(enemy, 120, 999, 0., 0.1);
            break;
        }
        case 52: {
            setCourse(enemy, 0, 0.5, 5.55);
            break;
        }
        case 53: {
            setCourse(enemy, 0, 0.5, 0.);
            turnOver(enemy, 0, 16, 0., 0.5);
            setCourse(enemy, 16, 0.5, 11.5);
            break;
        }
        case 54:
        case 55:
        case 56:
        case 57:
        case 58:
        case 59:
        case 60: {
            break;
        }
        case 61: {
            setCourse(enemy, 0, 0.5, 2.4);
            turnOver(enemy, 64, 36, 0.013888888888888888, 0.);
            break;
        }
        case 62: {
            setCourse(enemy, 0, 0.5, 2.4);
            turnOver(enemy, 68, 36, -0.013888888888888888, 0.);
            break;
        }
        case 63: {
            setCourse(enemy, 0, 0., 3.333);
            break;
        }
        case 64: {
            setCourse(enemy, 0, 1., 3.333);
            break;
        }
        case 65: {
            setCourse(enemy, 0, 1., 4.2);
            turnOver(enemy, 0, 42, 0., -0.1);
            setCourse(enemy, 120, 1.5, -3.0);
            turnOver(enemy, 120, 999, 0., 0.1);
            break;
        }
        case 66: {
            setCourse(enemy, 0, 0., 4.2);
            turnOver(enemy, 0, 42, 0., -0.1);
            setCourse(enemy, 120, 1.5, -3.0);
            turnOver(enemy, 120, 999, 0., 0.1);
            break;
        }
        case 67: {
            setCourse(enemy, 0, 1., 1.6);
            turnOver(enemy, 0, 16, 0., -0.1);
            setCourse(enemy, 24, 1., 2.5);
            break;
        }
        case 68: {
            setCourse(enemy, 0, 0., 1.6);
            turnOver(enemy, 0, 16, 0., -0.1);
            setCourse(enemy, 24, 0., 2.5);
            break;
        }
        case 69: {
            setCourse(enemy, 0, 0.5, 4.9);
            turnOver(enemy, 0, 49, 0., -0.1);
            setCourse(enemy, 120, 1.5, -3.0);
            turnOver(enemy, 120, 999, 0., 0.1);
            break;
        }
    }
    ++enemies[enemy].age;
    if (enemies[enemy].kind + 1 >= 8)
        enemies[enemy].spin += (enemies[enemy].kind + 1 == 9 ? -1 : 1) * 0.035;
    enemies[enemy].x += cos(enemies[enemy].angle) * enemies[enemy].speed;
    enemies[enemy].y += sin(enemies[enemy].angle) * enemies[enemy].speed;
    if (enemies[enemy].x < 0. || enemies[enemy].x > 448. || enemies[enemy].y < -16. ||
        enemies[enemy].y > 496.)
        enemies[enemy].active = 0;
}

void spawnEnemy(int time, int route, int pattern, int x, int y, int hp, int kind, int drop) {
    if (stageFrame != time)
        return;
    for (int i = 0; i < 128; ++i) {
        if (!enemies[i].active) {
            enemies[i].active = 1;
            enemies[i].route = route;
            enemies[i].attack = pattern;
            enemies[i].kind = kind - 1;
            enemies[i].drop = drop;
            enemies[i].age = 0;
            enemies[i].hp = hp;
            enemies[i].x = x;
            enemies[i].y = y;
            enemies[i].angle = 0;
            enemies[i].speed = 0;
            enemies[i].spin = 0;
            break;
        }
    }
}

#include "aim-player.inl"
