#pragma once

struct TrajectoryPoint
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
        TrajectoryPoint points[]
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
        TrajectoryPoint points[]
    );
};
