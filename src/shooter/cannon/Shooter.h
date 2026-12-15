#pragma once

#include "../projectile/Projectile.h"

class Shooter
{
private:
    double angle;
    int currentColor;

    const double positionX;
    const double positionY;

    static const double MIN_ANGLE = 30.0;
    static const double MAX_ANGLE = 150.0;
    static const double ROTATION_STEP = 5.0;
    static const double SHOT_SPEED = 10.0;

    int GenerateRandomColor();

public:
    Shooter(double x, double y);

    void Aim(int direction);
    Projectile Shoot();

    void Reset();
    void RestoreState(double savedAngle, int savedColor);

    double GetAngle() const;
    int GetCurrentColor() const;
    double GetPositionX() const;
    double GetPositionY() const;
};
