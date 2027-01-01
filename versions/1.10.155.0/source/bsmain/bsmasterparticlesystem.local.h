#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/gamebryoenums.h"

class BSTArrayHeapAllocator;
class NiAVObject;
class NiParticles;
template <class T, class U> class BSTArray;

namespace {

class FindNiParticlesFunctor {
    FindNiParticlesFunctor(const FindNiParticlesFunctor &);
public:
    FindNiParticlesFunctor(BSTArray<NiParticles *, BSTArrayHeapAllocator> &);
    BSVisit::BSVisitControl operator()(NiAVObject *);
private:
    FindNiParticlesFunctor & operator=(const FindNiParticlesFunctor &);
    BSTArray<NiParticles *, BSTArrayHeapAllocator> & rParticlesA;  // 0x0
};

struct SortFunctor {
    SortFunctor();
    int operator()(const NiAVObject *, const NiAVObject *) const;
private:
    NiPoint3 kCameraLoc;  // 0x0
};

}  // namespace
