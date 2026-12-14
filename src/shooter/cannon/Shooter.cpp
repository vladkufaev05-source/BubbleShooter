#include "Shooter.h"

#include <random>

int Shooter::GenerateRandomColor()
{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<int> colorDist(1, 5);

    return colorDist(gen);
}

Shooter::Shooter(double x, double y)
    : angle(90.0),
      currentColor(GenerateRandomColor()),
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

Projectile Shooter::Shoot()
{
    // Создаём снаряд с текущим цветом.
    Projectile projectile(
        positionX,
        positionY,
        angle,
        SHOT_SPEED,
        currentColor
    );

    // Генерируем цвет следующего шара.
    currentColor = GenerateRandomColor();

    return projectile;
}

void Shooter::Reset()
{
    angle = 90.0;
    currentColor = GenerateRandomColor();
}

void Shooter::RestoreState(double savedAngle, int savedColor)
{
    if (savedAngle >= MIN_ANGLE &&
        savedAngle <= MAX_ANGLE &&
        savedColor >= 1 &&
        savedColor <= 5)
    {
        angle = savedAngle;
        currentColor = savedColor;
    }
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
