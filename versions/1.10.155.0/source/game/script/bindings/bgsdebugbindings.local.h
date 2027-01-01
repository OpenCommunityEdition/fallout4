#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"

class BGSBaseAlias;
class BSFixedString;
class BSLog;
class TESQuest;
struct BGSActorCellEvent;
template <class T> class BSTEventSource;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IVirtualMachine; }

namespace GameScript {

namespace {

class LatentPlayerMover : public BSTSingletonImplicit<LatentPlayerMover>, public BSTEventSink<BGSActorCellEvent> {
public:
    enum MOVE_TYPE {
        MT_COC,
        MT_MOVETO,
    };
    LatentPlayerMover();
    virtual ~LatentPlayerMover();
    bool TryMovePlayer(const BSFixedString &, MOVE_TYPE, unsigned int, BSScript::IVirtualMachine *);
    virtual BSEventNotifyControl ProcessEvent(const BGSActorCellEvent &, BSTEventSource<BGSActorCellEvent> *);
private:
    void MovePlayer(const BSFixedString &, MOVE_TYPE, unsigned int, BSScript::IVirtualMachine *);
    BSPrecisionTimer Timer;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
    unsigned int uiStackID;
    bool bMoving;
};

class AliasDumpFunctor {
    AliasDumpFunctor(const AliasDumpFunctor &);
public:
    AliasDumpFunctor(const TESQuest &, BSLog &);
    BSContainer::ForEachResult operator()(const BGSBaseAlias *);
private:
    AliasDumpFunctor &operator=(const AliasDumpFunctor &);
    const TESQuest &rkParent;
    BSLog &rkLog;
};

}  // namespace

}  // namespace GameScript
