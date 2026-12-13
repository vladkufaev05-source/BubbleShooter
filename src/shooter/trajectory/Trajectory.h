#pragma once

struct Point
{
    double x;
    double y;
};

class Trajectory
{
public:
    static int CalculatePoints(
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
    );

    static int CalculatePreview(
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
    );
};