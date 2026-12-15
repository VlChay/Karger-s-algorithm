#include "globals.h"
#include <algorithm>

std::random_device rd;
std::mt19937 gen(rd());

const char RED[] = "\033[1;31m";
const char GREEN[] = "\033[32m";
const char RESET[] = "\033[1;0m";
const char YELLOW[] = "\033[1;33m";

float PROBABILITY_CORRECT = 0.9;
std::string PATH = "tmp_graph";

int get_rand(int min, int max){
    if (min > max) std::swap(min, max);
    static thread_local std::random_device rnd;
    static thread_local std::mt19937 safety_gen(rnd());
    std::uniform_int_distribution<> dist(min, max);
    return dist(safety_gen);
}
