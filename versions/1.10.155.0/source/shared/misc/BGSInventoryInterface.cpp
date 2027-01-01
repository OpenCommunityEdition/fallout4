#include "bscore/bscoretypes.h"
#include "bsmain/bspointerhandle.h"
#include "shared/extradata/extradatalist.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventoryinterface.local.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace {

AgentSearchFunctor::AgentSearchFunctor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTargetRef,
                                       unsigned int auiTargetIndex) : hTargetRef(ahTargetRef), uiTargetIndex(auiTargetIndex),
                                       uiHandleID(0xFFFFFFFF) {}

BSContainer::ForEachResult AgentSearchFunctor::operator()(BGSInventoryInterface::Agent &arAgent) {
    if (arAgent.hItemOwner == hTargetRef && arAgent.usListIndex == uiTargetIndex) {
        ++arAgent.usRefCount;
        uiHandleID = arAgent.uiHandleID;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

const unsigned int &AgentSearchFunctor::QHandleID() const {
    return uiHandleID;
}

}  // namespace

RemoveExtraFunctor::RemoveExtraFunctor(EXTRA_DATA_TYPE aeExtraType) : eExtraType(aeExtraType) {}
