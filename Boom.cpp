#include "Boom.h"
#include "Rand.h"

Boom::Boom(int xCord, int yCord, int minRad, int maxRad) : xCord(xCord), yCord(yCord), minRad(minRad), maxRad(maxRad), iterator(minRad) {}

void Boom::step(int i, int x, int y) {
    for(Cell& cell : buffer) {
        cell.setChar(' ');
        drawCell(cell);
    }

    buffer.clear();

    for(int j = 0; j < i; ++j) {
        buffer.push_back(Cell(
            x,
            y,
            Rand::getRandColor(),
            Rand::getRandLetter()
        ));
        ++x;
        --y;
    }

    for(int j = 0; j < i; ++j) {
        buffer.push_back(Cell(
            x,
            y,
            Rand::getRandColor(),
            Rand::getRandLetter()
        ));
        ++x;
        ++y;
    }

    for(int j = 0; j < i; ++j) {
        buffer.push_back(Cell(
            x,
            y,
            Rand::getRandColor(),
            Rand::getRandLetter()
        ));
        --x;
        ++y;
    }

    for(int j = 0; j < i; ++j) {
        buffer.push_back(Cell(
            x,
            y,
            Rand::getRandColor(),
            Rand::getRandLetter()
        ));
        --x;
        --y;
    }

    for(Cell cell : buffer) {
        drawCell(cell);
    }
}

bool Boom::isComplete() const { return complete; }
ULONGLONG Boom::getLastMoveTimes() const { return lastMoveTime; }

void Boom::drawBoom() {
    if(iterator <= maxRad) {
        step(iterator, xCord-iterator, yCord);
        ++iterator;
        lastMoveTime = GetTickCount64();
    } else {
        for(Cell& cell : buffer) {
            cell.setChar(' ');
            drawCell(cell);
        }
        iterator = minRad;
        buffer.clear();
        complete = true;
    }   
}