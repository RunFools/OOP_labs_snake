#pragma once

#include <queue>
#include <deque>
#include <array>
#include "Cell.h"
#include "Shape.h"

class Snake : private Shape {
private:
    std::deque<Cell> body;

    int speed;
    int maxSize;
    ULONGLONG lastMoveTime;
    bool epileptionMode = false;
    bool moveUpFlag = false;
    bool touchedBorderFlag = false;

    void drawHead();
    void drawTail();

public:
    Snake(int speed, int maxSize, bool epileptionMode);

    int getSpeed() const;
    int getSize() const;
    ULONGLONG getLastMoveTimes() const;
    Cell getHead() const;
    Cell getTail() const;

    void setEpileptionMode(bool epileptionMode);
    void setLongEnough(bool isLongEnough);

    void addHead(int x, int y);
    void moveLeft();
    void loseTail();

};