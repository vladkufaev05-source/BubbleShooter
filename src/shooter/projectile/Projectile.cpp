
#include "Projectile.h"
#include <cmath>

Projectile::Projectile(double startX, double startY, double angle,
                       double speed, int color)
    : x(startX),
      y(startY),
      velocityX(0.0),
      velocityY(0.0),
      color(color),
      isActive(true)
{
    const double PI = std::acos(-1.0);
    double radians = angle * PI / 180.0;

    velocityX = speed * std::cos(radians);
    velocityY = speed * std::sin(radians);
}

void Projectile::Update(double deltaTime)
{
    if (!isActive || deltaTime <= 0)
    {
        return;
    }

    x += velocityX * deltaTime;
    y -= velocityY * deltaTime;
}

void Projectile::Update(double deltaTime, double minX, double maxX)
{
    if (!isActive || deltaTime <= 0 || minX >= maxX)
    {
        return;
    }

    x += velocityX * deltaTime;
    y -= velocityY * deltaTime;

    while (x < minX || x > maxX)
    {
        if (x < minX)
        {
            x = minX + (minX - x);
            velocityX = -velocityX;
        }
        else if (x > maxX)
        {
            x = maxX - (x - maxX);
            velocityX = -velocityX;
        }
    }
}

void Projectile::Stop()
{
    isActive = false;
}

double Projectile::GetX() const
{
    return x;
}

double Projectile::GetY() const
{
    return y;
}

int Projectile::GetColor() const
{
    return color;
}

bool Projectile::IsActive() const
{
    return isActive;
}
