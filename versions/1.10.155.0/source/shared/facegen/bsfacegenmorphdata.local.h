#pragma once
#include "gamebryo/gamebryoenums.h"

class BSGeometry;
struct ExtractWrinkleDataFunctor;

struct ExtractWrinkleDataFunctor {
private:
    ExtractWrinkleDataFunctor(const ExtractWrinkleDataFunctor &);
public:
    ExtractWrinkleDataFunctor(float * apfWeights, unsigned int & auiRLE, unsigned int & auiLastNonZero, unsigned int auiMaxWeights);
    BSVisit::BSVisitControl operator()(BSGeometry * apGeometry);
private:
    ExtractWrinkleDataFunctor & operator=(const ExtractWrinkleDataFunctor &);
    float * pfWeights;  // 0x0
    unsigned int & uiRLE;  // 0x8
    unsigned int & uiLastNonZero;  // 0x10
    unsigned int uiMaxWeights;  // 0x18
    unsigned int uiCurrWeights;  // 0x1c
};
