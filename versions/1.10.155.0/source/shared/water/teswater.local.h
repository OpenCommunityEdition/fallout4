#pragma once
#include "gamebryo/gamebryoenums.h"

class BSGeometry;
class BSMultiBoundAABB;
class BSTArrayHeapAllocator;
class DoAddWater;
class DoFadeWaterRipples;
class DoRemoveWater;
class NiAVObject;
class TESWaterForm;
template <class T, class U> class BSTArray;
template <class T> class NiPointer;

class DoAddWater {
public:
    DoAddWater(TESWaterForm * apWaterType, float afForcedHeight, const BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator> * apMultiBoundShapeA, bool abNoDisplacements, bool abProceduralWater);
    BSVisit::BSVisitControl operator()(NiAVObject * apAVObject);
private:
    DoAddWater & operator=(const DoAddWater &);
    TESWaterForm * pWaterType;  // 0x0
    float fForcedHeight;  // 0x8
    const BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator> * pMultiBoundShapeA;  // 0x10
    bool bNoDisplacements;  // 0x18
    bool bProceduralWater;  // 0x19
};

class DoRemoveWater {
public:
    DoRemoveWater();
    BSVisit::BSVisitControl operator()(NiAVObject * apAVObject);
private:
    DoRemoveWater & operator=(const DoRemoveWater &);
};

class DoFadeWaterRipples {
public:
    DoFadeWaterRipples(float afFadeAmount);
    BSVisit::BSVisitControl operator()(BSGeometry * apGeometry);
private:
    DoFadeWaterRipples & operator=(const DoFadeWaterRipples &);
    float fFadeAmount;  // 0x0
};
