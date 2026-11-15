#pragma once

class Cell {
private:
    short x;
    short y;
    short color;
    char ch;

public:
    Cell(short x, short y, short color, char ch);

    short getX() const;
    short getY() const;
    short getColor() const;
    char getChar() const;

    void setColor(short color);
    void setChar(char ch);

};