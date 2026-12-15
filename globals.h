#ifndef GLOBALS_H
#define GLOBALS_H

#include <random>
#include <string>

#define LOG 0
#define streams 10

extern std::random_device rd;
extern std::mt19937 gen;

extern const char RED[];
extern const char GREEN[];
extern const char RESET[];
extern const char YELLOW[];

extern float PROBABILITY_CORRECT;
extern std::string PATH;

int get_rand(int min, int max);

#endif
