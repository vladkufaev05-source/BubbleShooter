#pragma once

class Projectile
{
private:
    double x;
    double y;

    double velocityX;
    double velocityY;

    int color;
    bool isActive;

public:
    Projectile(double startX, double startY, double angle,
               double speed, int color);

    void Update(double deltaTime);
    void Update(double deltaTime, double minX, double maxX);

    void Stop();

    double GetX() const;
    double GetY() const;

    int GetColor() const;
    bool IsActive() const;
};