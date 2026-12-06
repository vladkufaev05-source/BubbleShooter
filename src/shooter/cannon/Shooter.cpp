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

void Shooter::Shoot()
{
    // Реализация выстрела будет добавлена позже.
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