#pragma once

#include <random>
#include<array>


class Rand {
private:
    inline static const std::array<char, 26> letters {
    'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 
    'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R',
    'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z'
    };

    inline static std::mt19937 rng{ std::random_device{}() };

public:
    static int getRandInt(int min, int max);
    static int getRandColor();
    static int getRandLetter();
};
