#pragma once
#include "bssystem/bstsmartpointer.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"

class hkbBehaviorGraph;
struct LoadedBehavior;
template <class T> struct BSTSmartPointerHavokRefCount;

struct LoadedBehavior {
    LoadedBehavior(const LoadedBehavior & apLoadedBehavior);
    LoadedBehavior(hkbBehaviorGraph * apLoadedBehavior);
    LoadedBehavior();
    bool operator==(const LoadedBehavior & arLoadedBehavior) const { return spLoadedBehavior == arLoadedBehavior.spLoadedBehavior; }
    BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> spLoadedBehavior;  // 0x0
#ifdef BETAVERSION
    bool bLoadedAsLooseFile;
#endif
};
