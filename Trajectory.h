#pragma once

#include <vector>

struct Point
{
    double x;
    double y;
};

class Trajectory
{
public:
    static std::vector<Point> CalculatePoints(
        double startX,
        double startY,
        double angle,
        double speed,
        double deltaTime,
        double minX,
        double maxX,
        double topY,
        int maxSteps
    );
};