#pragma once
#include "bscore/bscoretypes.h"
#include "bsmain/bspointerhandle.h"
#include "shared/extradata/extradatalist.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventoryitem.h"

class TESBoundObject;
class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

namespace `anonymous-namespace' {

class AgentSearchFunctor {
public:
    AgentSearchFunctor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int);
    BSContainer::ForEachResult operator()(BGSInventoryInterface::Agent &);
    const unsigned int & QHandleID() const;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetRef;  // 0x0
    unsigned int uiTargetIndex;  // 0x4
    unsigned int uiHandleID;  // 0x8
};

}  // namespace `anonymous-namespace'

class SetPlayerHasTakenStackFunctor : public BGSInventoryItem::StackDataWriteFunctor {
public:
    SetPlayerHasTakenStackFunctor();
protected:
    virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
};

class RemoveExtraFunctor : public BGSInventoryItem::StackDataWriteFunctor {
public:
    RemoveExtraFunctor(EXTRA_DATA_TYPE aeExtraType);
protected:
    virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
private:
    EXTRA_DATA_TYPE eExtraType;  // 0x10
};
