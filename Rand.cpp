#include "Rand.h"

int Rand::getRandInt(int min, int max) {
    std::uniform_int_distribution<int> dist(min, max);
    return dist(rng);
}

int Rand::getRandColor() {
    return getRandInt(2, 8);
}

int Rand::getRandLetter() {
    return letters[Rand::getRandInt(0, 25)];
}