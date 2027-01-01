#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/objects/tesobjectarmo.h"

class Actor;
class ActorValueInfo;
class BGSInventoryItem;
class BGSKeyword;
class TESBoundObject;
class TESForm;
class TESHitEvent;
struct TESTriggerEnterEvent;
struct TESTriggerLeaveEvent;
template <class T> class BSAutoQueuedResourceCollection;
template <class T> class BSTEventSource;
namespace MainStatus { struct StageEvent; }
namespace TESModelDB { class TESQueuedHandles; }

namespace {

class LoadWatcher : public BSTEventSink<MainStatus::StageEvent> {
public:
    LoadWatcher();
    virtual ~LoadWatcher();
    virtual BSEventNotifyControl ProcessEvent(const MainStatus::StageEvent &, BSTEventSource<MainStatus::StageEvent> *);
};

}  // namespace

namespace PowerArmor {

class CheckOutfitKeywordFunctor {
public:
    CheckOutfitKeywordFunctor(BGSKeyword * apKeyword);
    BSContainer::ForEachResult operator()(TESForm * apForm);
    bool QFoundKeyword();
private:
    BGSKeyword * pKeyword;  // 0x0
    bool bfound;  // 0x8
};

class EventHandler : public BSTEventSink<TESHitEvent>, public BSTEventSink<TESTriggerEnterEvent>, public BSTEventSink<TESTriggerLeaveEvent> {
public:
    EventHandler();
    virtual ~EventHandler();
    virtual BSEventNotifyControl ProcessEvent(const TESTriggerLeaveEvent &, BSTEventSource<TESTriggerLeaveEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESTriggerEnterEvent &, BSTEventSource<TESTriggerEnterEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESHitEvent &, BSTEventSource<TESHitEvent> *);
    void AddListener();
    void RemoveListener();
private:
    BSSpinLock SpinLock;  // 0x18
    unsigned int uiUseCount;  // 0x20
};

}  // namespace PowerArmor

namespace {

struct QueueAddonsFunctor {
private:
    QueueAddonsFunctor(const QueueAddonsFunctor &);
public:
    QueueAddonsFunctor(BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> &, SEX, bool);
    BSContainer::ForEachResult operator()(const TESObjectARMO::ArmorAddon &);
private:
    QueueAddonsFunctor & operator=(const QueueAddonsFunctor &);
    BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> & rQueuedModel;  // 0x0
    SEX eSex;  // 0x8
    bool bPlayer;  // 0xc
};

class FindPowerArmorUnwearablesConditionFunctor {
    FindPowerArmorUnwearablesConditionFunctor(const FindPowerArmorUnwearablesConditionFunctor &);
public:
    FindPowerArmorUnwearablesConditionFunctor(const ActorValueInfo *, Actor *, bool);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
    void UnequipAllFound();
    void QueueAllFound(QueueAddonsFunctor &);
private:
    FindPowerArmorUnwearablesConditionFunctor & operator=(const FindPowerArmorUnwearablesConditionFunctor &);
    const ActorValueInfo * pCondition;  // 0x0
    Actor * pActor;  // 0x8
    BSScrapArray<TESBoundObject *> FoundDataA;  // 0x10
    bool bNot;  // 0x30
};

struct SetAddonTextureDegradeFunctor {
private:
    SetAddonTextureDegradeFunctor(const SetAddonTextureDegradeFunctor &);
public:
    SetAddonTextureDegradeFunctor(SEX);
    BSContainer::ForEachResult operator()(const TESObjectARMO::ArmorAddon &);
    bool QAllResourcesAvailable();
private:
    SetAddonTextureDegradeFunctor & operator=(const SetAddonTextureDegradeFunctor &);
    SEX eSex;  // 0x0
    bool bAllResourcesAvailable;  // 0x4
};

class RecreateInstanceDataFunctor : public BGSInventoryItem::StackDataWriteFunctor {
    RecreateInstanceDataFunctor(const RecreateInstanceDataFunctor &);
public:
    RecreateInstanceDataFunctor(TESBoundObject *);
protected:
    virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
private:
    RecreateInstanceDataFunctor & operator=(const RecreateInstanceDataFunctor &);
    TESBoundObject * pObject;  // 0x10
};

class RemoveLeveledExtraFunctor : public BGSInventoryItem::StackDataWriteFunctor {
    RemoveLeveledExtraFunctor(const RemoveLeveledExtraFunctor &);
public:
    RemoveLeveledExtraFunctor();
protected:
    virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
private:
    RemoveLeveledExtraFunctor & operator=(const RemoveLeveledExtraFunctor &);
};

}  // namespace
