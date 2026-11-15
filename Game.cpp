#include <iostream>
#include <cstring>
#include <stdexcept>
#include <algorithm>
#include <vector>
#include <queue>
#include <windows.h>
#include "Snake.h"
#include "Boom.h"
#include "Rand.h"

template<class... Ts>
struct overloaded : Ts... {
    using Ts::operator()...;
};
template<class... Ts>
overloaded(Ts...) -> overloaded<Ts...>;

const int LEFT_X = 0;
const int RIGHT_X = 119;
const int TOP_Y = 0;
const int BOTTOM_Y = 29;

const int tick = 10;                //Time between two updates, ms
const ULONGLONG boomSpeed = 500;    //Time between boom waves, ms

int snakeCount;
int snakeSpeedMs;
int snakeSize;
bool epileptionMode;
int boomChance;
int boomMinRad;
int boomMaxRad;

//Checks the input and returns game run flag
bool checkInput(int argc, char* argv[]) {

    auto checkInputElement = overloaded {
        [argv](int inputNumber, int lowerLimit, int upperLimit, std::string exceptionMessage) {
            int input;
            try { input = std::stoi(argv[inputNumber]); } 
            catch (const std::invalid_argument& e) { throw std::invalid_argument("Char instead of number"); }
            if (input < lowerLimit || input > upperLimit) { throw std::invalid_argument(exceptionMessage); }
            return input;
        },
        
        [argv](int inputNumber, std::string exceptionMessage) {
            if(std::strcmp(argv[inputNumber], "Y") != 0 && std::strcmp(argv[inputNumber], "N") != 0) { throw std::invalid_argument(exceptionMessage); }
            if(std::strcmp(argv[inputNumber], "Y") == 0) { return true; }
            return false;
        },

        [](int lowerLimit, int upperLimit, std::string exceptionMessage) {
            int input;
            if(!(std::cin >> input)) { throw std::invalid_argument("Char instead of number"); }
            if (input < lowerLimit || input > upperLimit) { throw std::invalid_argument(exceptionMessage); }
            return input;
        },
        
        [](std::string exceptionMessage) {
            std::string input;
            std::cin >> input;
            if(input != "Y" && input != "N") { throw std::invalid_argument("Invalid epileption mode"); }
            if(input == "Y") { return true; }
            return false;
        }
    };

    if(argc > 1) {
        if(std::strcmp(argv[1], "--help") == 0 || std::strcmp(argv[1], "/?") == 0) {
            std::cout << "Snake speed (1-30)" << std::endl;
            std::cout << "Snake size (1-30)" << std::endl;
            std::cout << "Epileption mode (Y/N)" << std::endl;

            return false;
        } else {
            try {
                if(argc != 8) { throw std::invalid_argument("Invalid number of arguments"); }
                snakeCount = checkInputElement(1, 1, 30, "Count out of range");
                snakeSpeedMs = 1000 / checkInputElement(2, 1, 30, "Speed out of range");
                snakeSize = checkInputElement(3, 1, 30, "Size out of range");
                epileptionMode = checkInputElement(4, "Invalid epileption mode");
                boomChance = checkInputElement(5, 1, 1000, "Chance out of range");
                boomMinRad = checkInputElement(6, 1, 10, "Min Rad out of range");
                boomMaxRad = checkInputElement(7, 1, 10, "Max Rad out of range");
                if(boomMaxRad < boomMinRad) { throw std::invalid_argument("Max Rad can't be lower than Min Rad"); }
            } catch (const std::invalid_argument& e) {
                std::cout << "Invalid input: " << e.what() << std::endl;
                return false;
            }
        }
    } else {
        try {
            std::cout << "Snake Count (1-30): ";
            snakeCount = checkInputElement(1, 30, "Count out of range");

            std::cout << "Snake Speed (1-30): ";
            snakeSpeedMs = 1000 / checkInputElement(1, 30, "Speed out of range");

            std::cout << "Snake Size (1-30): ";
            snakeSize = checkInputElement(1, 30, "Size out of range");

            std::cout << "Epileption Mode (Y/N): ";
            epileptionMode = checkInputElement("Invalid epileption mode");

            std::cout << "Boom Chance (1-1000): ";
            boomChance = checkInputElement(1, 1000, "Chance out of range");

            std::cout << "Boom Min Rad (1-10): ";
            boomMinRad = checkInputElement(1, 10, "Min Rad out of range");

            std::cout << "Boom Max Rad (1-10): ";
            boomMaxRad = checkInputElement(1, 10, "Max Rad out of range");

            if(boomMaxRad < boomMinRad) { throw std::invalid_argument("Max Rad can't be lower than Min Rad"); }

        } catch (const std::invalid_argument& e) {
            std::cout << "Invalid input: " << e.what() << std::endl;
            return false;
        }
        
    }
    return true;
}

//Updates and renders the frame
void update(std::vector<Snake>& snakes, std::vector<Boom>& booms) {
    ULONGLONG now = GetTickCount64();

        for (Snake& snake : snakes) {
        if (now - snake.getLastMoveTimes() >= (ULONGLONG)snake.getSpeed()) {
            snake.moveLeft();

            if (Rand::getRandInt(1, 1000) <= boomChance) {
                Boom boom(snake.getHead().getX(), snake.getHead().getY(), boomMinRad, boomMaxRad);
                boom.drawBoom();
                booms.push_back(boom);

                snake.loseTail();
            }
        }
    }

    for (Boom& boom : booms) {
        if (now - boom.getLastMoveTimes() >= boomSpeed) {
            boom.drawBoom();
        }
    }

    for (int i = snakes.size() - 1 ; i >= 0; --i) {
        if (snakes[i].getSize() == 0) {
            snakes.erase(snakes.begin() + i);
        }
    }

    for (int i = booms.size() - 1 ; i >= 0; --i) {
        if (booms[i].isComplete()) {
            booms.erase(booms.begin() + i);
        }
    }
}

//Runs the game loop
void run(bool running) {
    if(!running) return;

    system("cls");

    std::vector<int> spawnDellays(snakeCount);
    for(int& i : spawnDellays) {
        i = Rand::getRandInt(0, 1000);
    }
    std::sort(spawnDellays.begin(), spawnDellays.end(), std::greater<int>());

    std::vector<Snake> snakes;
    std::vector<Boom> booms;
    bool allSnakesSpawnedFlag = false;
    ULONGLONG start = GetTickCount64();
    
    while(true) {
        if(!allSnakesSpawnedFlag && GetTickCount64() - start >= spawnDellays.back()) {
            snakes.push_back(Snake(snakeSpeedMs, snakeSize, epileptionMode));
            snakes.back().addHead(RIGHT_X, Rand::getRandInt(TOP_Y + 1, BOTTOM_Y - 1));
            spawnDellays.pop_back();

            if(spawnDellays.size() == 0) {
                allSnakesSpawnedFlag = true;
            }
        }

        update(snakes, booms);
        Sleep(tick);
    }
}

int main(int argc, char* argv[]) {
    run(checkInput(argc, argv));
}
