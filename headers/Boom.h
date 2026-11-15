#pragma once

#include <vector>
#include "Shape.h"

class Boom : private Shape {
private:
    static const int DELAY_MS = 500;

    int xCord;
    int yCord;
    int minRad;
    int maxRad;
    bool complete = false;
    ULONGLONG lastMoveTime = GetTickCount64(); 

    int iterator;
    std::vector<Cell> buffer;

    void step(int i, int x, int y);

public:
    Boom(int xCord, int yCord, int minRad, int maxRad);

    bool isComplete() const;
    ULONGLONG getLastMoveTimes() const;

    void setXCord(int xCord);
    void setYCord(int yCord);
    void drawBoom();
};