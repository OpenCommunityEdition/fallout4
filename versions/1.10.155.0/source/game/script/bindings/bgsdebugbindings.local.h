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

namespace `anonymous-namespace' {

class LatentPlayerMover : public BSTSingletonImplicit<LatentPlayerMover>, public BSTEventSink<BGSActorCellEvent> {
public:
    enum MOVE_TYPE {
        MT_COC,
        MT_MOVETO,
    };
    LatentPlayerMover();
    virtual ~LatentPlayerMover();
    bool TryMovePlayer(const BSFixedString &, GameScript::`anonymous-namespace'::LatentPlayerMover::MOVE_TYPE, unsigned int, BSScript::IVirtualMachine *);
    virtual BSEventNotifyControl ProcessEvent(const BGSActorCellEvent &, BSTEventSource<BGSActorCellEvent> *);
private:
    void MovePlayer(const BSFixedString &, GameScript::`anonymous-namespace'::LatentPlayerMover::MOVE_TYPE, unsigned int, BSScript::IVirtualMachine *);
    BSPrecisionTimer Timer;  // 0x8
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x18
    unsigned int uiStackID;  // 0x20
    bool bMoving;  // 0x24
};

class AliasDumpFunctor {
    AliasDumpFunctor(const GameScript::`anonymous-namespace'::AliasDumpFunctor &);
public:
    AliasDumpFunctor(const TESQuest &, BSLog &);
    BSContainer::ForEachResult operator()(const BGSBaseAlias *);
private:
    GameScript::`anonymous-namespace'::AliasDumpFunctor & operator=(const GameScript::`anonymous-namespace'::AliasDumpFunctor &);
    const TESQuest & rkParent;  // 0x0
    BSLog & rkLog;  // 0x8
};

}  // namespace `anonymous-namespace'

}  // namespace GameScript
