#pragma once

// What the beta keeps of a search, to show it on the screen.
#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bspathfinding/anglesincos.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsnavmeshprimitives.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

struct BSNavmeshSearchDebugData {
    BSFastNavmeshTriHandle Triangle;
    float fCost;
    float fHeuristic;
    float fSearchSpecificFloat;
    int fSearchSpecificInt;
};

struct BSPathSmootherPOVDebugPOV {
    NiPoint3 Center;
    float fRadius;
    unsigned short iVertexIndex;
};

struct BSPathSmootherPOVDebugRayTest {
    enum Result {
        RESULT_PASS,
        RESULT_FAIL,
        RESULT_INFINITE_LOOP,
    };

    NiPoint3 Start;
    NiPoint3 End;
    Result eResult;
    float fCost;
};

struct BSPathSmootherPOVDebugArcTest {
    enum Result {
        RESULT_PASS,
        RESULT_FAIL,
        RESULT_INFINITE_LOOP,
    };

    AngleSinCosArc Arc;
    Sphere POVSphere;
    Result eResult;
};

struct BSPathSmootherPOVDebugData {
    void CopyTo(BSPathSmootherPOVDebugData &arDest) const {
        POVs.CopyTo(arDest.POVs);
        Rays.CopyTo(arDest.Rays);
        Arcs.CopyTo(arDest.Arcs);
    }

    BSTArray<BSPathSmootherPOVDebugPOV, BSTArrayHeapAllocator> POVs;
    BSTArray<BSPathSmootherPOVDebugRayTest, BSTArrayHeapAllocator> Rays;
    BSTArray<BSPathSmootherPOVDebugArcTest, BSTArrayHeapAllocator> Arcs;
};
#endif

#ifdef BETAVERSION
class BSNavmeshInfo;

struct BSNavmeshInfoSearchDebugData {
    const BSNavmeshInfo *pInfo;
    float fCost;
    float fHeuristic;
};
#endif
