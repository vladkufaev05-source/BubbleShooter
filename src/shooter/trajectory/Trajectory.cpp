#include "Trajectory.h"
#include <cmath>

int Trajectory::CalculatePoints(
    double startX,
    double startY,
    double angle,
    double speed,
    double deltaTime,
    double minX,
    double maxX,
    double topY,
    int maxSteps,
    Point points[]
)
{
    if (speed <= 0 || deltaTime <= 0 || maxSteps <= 0 ||
        minX >= maxX)
    {
        return 0;
    }

    const double PI = std::acos(-1.0);
    double radians = angle * PI / 180.0;

    double velocityX = speed * std::cos(radians);
    double velocityY = speed * std::sin(radians);

    double x = startX;
    double y = startY;

    int count = 0;

    points[count++] = {x, y};

    for (int i = 0; i < maxSteps - 1; i++)
    {
        x += velocityX * deltaTime;
        y -= velocityY * deltaTime;

        if (x < minX)
        {
            x = minX;
            velocityX = -velocityX;
        }

        if (x > maxX)
        {
            x = maxX;
            velocityX = -velocityX;
        }

        points[count++] = {x, y};

        if (y <= topY)
        {
            break;
        }
    }

    return count;
}

int Trajectory::CalculatePreview(
    double startX,
    double startY,
    double angle,
    double speed,
    double deltaTime,
    double minX,
    double maxX,
    double topY,
    int maxSteps,
    Point points[]
)
{
    return CalculatePoints(
        startX,
        startY,
        angle,
        speed,
        deltaTime,
        minX,
        maxX,
        topY,
        maxSteps,
        points
    );
}