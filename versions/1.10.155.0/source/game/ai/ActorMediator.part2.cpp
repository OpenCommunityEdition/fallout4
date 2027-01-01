#include "f4_common.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <emmintrin.h>
#include <stddef.h>
#include "NiPoint3.h"

// @f4 0x140e20f30
// ActorMediator::ActorMediator   actormediator.cpp:29
namespace f4m_140e20f40 {
extern const void* const DAT_142d41a18[];

// src: RTTI
struct ActorMediator
{
    const void* const* vtable; 
    uint64_t unk08;
    uint64_t unk10;
};

extern ActorMediator* DAT_145aa4710;

ActorMediator* ActorMediator_ctor(ActorMediator* object)
{
    ActorMediator* self = (ActorMediator*)((uint8_t*)object + 8);
    if (self != 0)
        DAT_145aa4710 = (ActorMediator*)((uint8_t*)self - 8);
    else
        DAT_145aa4710 = 0;
    object->unk10 = 0;
    object->vtable = DAT_142d41a18;
    return object;
}
}   // namespace f4m_140e20f40

// @f4 0x140e20fa0
// ActorMediator::DoAction   actormediator.cpp:69
namespace f4m_140e20fb0 {
struct Context_140e20fb0;

struct ChildObject_140e20fb0
{
    uint8_t unk00[0x48];          
    uint8_t unk48;                
};

struct Record_140e20fb0
{
    void* unk00;                  
    ChildObject_140e20fb0* child; 
    uint8_t unk10[0x48];          
    uint32_t flags;               
};

bool IAnimationGraphManagerHolder_HasAnimationGraphManager(void* object);
bool ActorMediator_DoActionGetEvent(Context_140e20fb0* context, Record_140e20fb0* record);
bool ActorMediator_DoActionRunEvent(Context_140e20fb0* context, Record_140e20fb0* record);
void ActorStateManager_SetStatesBeforeAction(Record_140e20fb0* record);
void ActorStateManager_SetStatesAfterAction(Record_140e20fb0* record, int flags);

bool ActorMediator_DoAction(Context_140e20fb0* context, Record_140e20fb0* record)
{
    if (record->child != 0 && !IAnimationGraphManagerHolder_HasAnimationGraphManager(&record->child->unk48))
        return false;

    bool success = ActorMediator_DoActionGetEvent(context, record);
    if (success) {
        if ((record->flags & 1) != 0)
            record->flags = 2;
        else
            success = ActorMediator_DoActionRunEvent(context, record);
    } else if ((record->flags & 1) == 0) {
        ActorStateManager_SetStatesBeforeAction(record);
        ActorStateManager_SetStatesAfterAction(record, 0);
    }

    return success;
}
}   // namespace f4m_140e20fb0

// @f4 0x140e21100
// ActorMediator::DoActionGetEvent   actormediator.cpp:106
namespace f4m_140e21110 {
class BGSActionData {
public:
    enum Flags { kEventReady = 2 };
    bool HasEvent() const
    {
        return (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + 0x58) & kEventReady) != 0;
    }
};
namespace ActorStateManager {
    bool TestAction(BGSActionData&);
    bool TestInterpretedAction(BGSActionData&);
}
namespace ActionInterpreter {
    bool InterpretAction(BGSActionData&);
}
class BGSSynchronizedAnimationManager {
public:
    bool InspectAction(BGSActionData&);
};
extern BGSSynchronizedAnimationManager* DAT_1459d7608;
class ActorMediator {
    bool DoActionGetEvent(BGSActionData&);
};

// src: PC_PDB_2019 0x140e21110
bool ActorMediator::DoActionGetEvent(BGSActionData& action)
{
    bool success = true;
    if (!action.HasEvent()) {
        if (!ActorStateManager::TestAction(action))
            success = false;
        if (!ActionInterpreter::InterpretAction(action))
            success = false;
        else if (success && !ActorStateManager::TestInterpretedAction(action))
            success = false;
        success &= DAT_1459d7608->InspectAction(action);
    }
    return success;
}
}   // namespace f4m_140e21110

// @f4 0x140e21190
// ActorMediator::DoActionRunEvent   actormediator.cpp:136
namespace f4m_140e211a0 {
// src: PC_PDB_2019 0x140e211a0 (ActorMediator::DoActionRunEvent, Game/AI/ActorMediator.cpp)

class ActionOutput
{
public:
    void ClearAnimEvent();

    unsigned char unk00[0x10];
    unsigned int eSequenceType;
};

class BGSActionData
{
public:
    virtual ~BGSActionData();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual BGSActionData* Clone() const;
    virtual bool Process();

    unsigned char unk08[0x28 - 0x8];
    ActionOutput kOutput;
    unsigned char unk3C[0x58 - 0x3c];
    unsigned int uiFlags;
};

class BGSAnimationSequencer
{
public:
    static bool EvaluateSequence(BGSActionData& arData);
};

class BGSSynchronizedAnimationManager
{
public:
    bool EvaluateAction(BGSActionData& arData, bool& arSynchronized);
    void PostEvaluateAction(BGSActionData& arData, bool abSucceeded);
};

class AnimationGraph
{
public:
    bool ProcessEvent(BGSActionData& arData);
};

namespace ActorStateManager
{
    void SetStatesBeforeAction(BGSActionData& arData);
    void SetStatesAfterAction(BGSActionData& arData, bool abSucceeded);
}

extern BGSSynchronizedAnimationManager* DAT_1459d7608;
extern AnimationGraph* DAT_145ac72f8;

class ActorMediator
{
public:
    bool DoActionRunEvent(BGSActionData& arData);
};

bool ActorMediator::DoActionRunEvent(BGSActionData& arData)
{
    bool bRunAgain = false;
    if (BGSAnimationSequencer::EvaluateSequence(arData))
        bRunAgain = arData.kOutput.eSequenceType == 2;

    bool bSynchronized = false;
    bool bResult = DAT_1459d7608->EvaluateAction(arData, bSynchronized);
    ActorStateManager::SetStatesBeforeAction(arData);
    if (bResult)
        bResult = DAT_145ac72f8->ProcessEvent(arData);
    ActorStateManager::SetStatesAfterAction(arData, bResult);
    if (bSynchronized)
        DAT_1459d7608->PostEvaluateAction(arData, bResult);

    if (bRunAgain)
    {
        arData.uiFlags &= ~3u;
        arData.kOutput.ClearAnimEvent();
        return arData.Process();
    }
    return bResult;
}
}   // namespace f4m_140e211a0

// @f4 0x140e21540
// ActorMediator::`scalar deleting destructor'
namespace f4m_140e21550 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct BSAnimationGraphEvent;

// src: RTTI (vtable ??_7?$BSTEventSink@UBSAnimationGraphEvent@@@@6B@)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event* event, void* source) = 0;
};

extern void* DAT_145aa4710;     // the singleton pointer

// Clears the singleton pointer when the instance goes away.
struct Singleton_140e21550
{
    ~Singleton_140e21550() { DAT_145aa4710 = 0; }
};

// src: RTTI (ActorMediator, slot 0)
class ActorMediator : public Singleton_140e21550, public BSTEventSink<BSAnimationGraphEvent>
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    void* ActorMediator_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor.
void* ActorMediator::ActorMediator_scalar_deleting_destructor(uint32_t flags)
{
    this->ActorMediator::~ActorMediator();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_140e21550
