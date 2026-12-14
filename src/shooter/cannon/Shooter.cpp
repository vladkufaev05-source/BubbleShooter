#include "Shooter.h"

Shooter::Shooter(double x, double y, int color) :
    angle(90.0),
    currentColor(color),
    positionX(x),
    positionY(y)
{
}

void Shooter::Aim(int direction)
{
    if (direction == -1)
    {
        angle -= ROTATION_STEP;
    }
    else if (direction == 1)
    {
        angle += ROTATION_STEP;
    }

    if (angle < MIN_ANGLE)
    {
        angle = MIN_ANGLE;
    }

    if (angle > MAX_ANGLE)
    {
        angle = MAX_ANGLE;
    }
}

Projectile Shooter::Shoot() const
{
    return Projectile(
        positionX,
        positionY,
        angle,
        SHOT_SPEED,
        currentColor
    );
}

void Shooter::Reset()
{
    angle = 90.0;
}

double Shooter::GetAngle() const
{
    return angle;
}

int Shooter::GetCurrentColor() const
{
    return currentColor;
}

double Shooter::GetPositionX() const
{
    return positionX;
}

double Shooter::GetPositionY() const
{
    return positionY;
}
