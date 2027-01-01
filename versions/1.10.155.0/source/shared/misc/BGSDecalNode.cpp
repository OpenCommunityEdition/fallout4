#include "bscore/bscoretypes.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/bgsdecalnode.local.h"
#include "shared/tempeffects/bstempeffect.h"

namespace {

RemoveDecalFunctor::RemoveDecalFunctor(BSTempEffect *apEffect) : pEffect(apEffect) {}

BSContainer::ForEachResult RemoveDecalFunctor::operator()(const NiPointer<BSTempEffect> &arEffectPtr, bool &arbShouldDelete) const {
    if (arEffectPtr == pEffect) {
        arbShouldDelete = true;
        return BSContainer::Stop;
    }
    arbShouldDelete = false;
    return BSContainer::Continue;
}

RemoveTempDecalFunctor::RemoveTempDecalFunctor(NiAVObject *apAVObj) : pAVObj(apAVObj) {}

}  // namespace
