#pragma once
#include "bscore/bscoretypes.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class LocalMapRenderer;
class NiAVObject;
class NiNode;
class TESObjectCELL;

namespace `anonymous-namespace' {

class ScopedCull {
public:
    ScopedCull(NiAVObject *, bool);
    ~ScopedCull();
private:
    bool bOriginalState;  // 0x0
    NiPointer<NiAVObject> spObject;  // 0x8
};

struct AccumulateSceneFunctor {
    AccumulateSceneFunctor(LocalMapRenderer &);
    BSContainer::ForEachResult operator()(TESObjectCELL &) const;
    `anonymous-namespace'::AccumulateSceneFunctor & operator=(const `anonymous-namespace'::AccumulateSceneFunctor &);
    LocalMapRenderer & Renderer;  // 0x0
    bool bAccumulateLand;  // 0x8
};

}  // namespace `anonymous-namespace'

class BuildOverlayFunctor {
public:
    BuildOverlayFunctor(NiNode * apParent, unsigned short asSampleDensity);
    void SetExtents(const NiPoint3 & aMin, const NiPoint3 & aMax);
    BSContainer::ForEachResult operator()(TESObjectCELL & arCell) const;
private:
    NiNode * pparent;  // 0x0
    unsigned short ussampleDensity;  // 0x8
    NiPoint3 minExtent;  // 0xc
    NiPoint3 maxExtent;  // 0x18
};
