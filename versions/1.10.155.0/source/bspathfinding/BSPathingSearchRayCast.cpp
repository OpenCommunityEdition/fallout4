#include "bspathfinding/bspathingsearchraycast.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

void BSPathingSearchRayCast::AttachChild(NiPointer<NiNode> &spParent, NiPointer<NiAVObject> &spChild) {
    spParent->AttachChild(spChild, true);
}

void BSPathingSearchRayCast::DetachChild(NiPointer<NiAVObject> &spChild) {
    if (spChild->GetParent())
        spChild->GetParent()->DetachChild(spChild);
}

void BSPathingSearchRayCast::DrawLine(const NiPoint3 &aStart, const NiPoint3 &aGoal, const NiColorA &aColor) {}
