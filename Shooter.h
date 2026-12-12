#pragma once

class Shooter
{
private:
    double angle;
    int currentColor;

    const double positionX;
    const double positionY;

    static constexpr double MIN_ANGLE = 30.0;
    static constexpr double MAX_ANGLE = 150.0;
    static constexpr double ROTATION_STEP = 5.0;

public:
    Shooter(double x, double y, int color);

    void Aim(int direction);
    void Shoot();

    double GetAngle() const;
    int GetCurrentColor() const;
    double GetPositionX() const;
    double GetPositionY() const;
};