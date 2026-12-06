#include "Trajectory.h"
#include <cmath>

std::vector<Point> Trajectory::CalculatePoints(
    double startX,
    double startY,
    double angle,
    double speed,
    double deltaTime,
    double minX,
    double maxX,
    double topY,
    int maxSteps
)
{
    std::vector<Point> points;

    if (speed <= 0 || deltaTime <= 0 || maxSteps <= 0 ||
        minX >= maxX)
    {
        return points;
    }

    const double PI = std::acos(-1.0);
    double radians = angle * PI / 180.0;

    double velocityX = speed * std::cos(radians);
    double velocityY = speed * std::sin(radians);

    double x = startX;
    double y = startY;

    points.push_back({x, y});

    for (int i = 0; i < maxSteps; i++)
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

        points.push_back({x, y});

        if (y <= topY)
        {
            break;
        }
    }

    return points;
}