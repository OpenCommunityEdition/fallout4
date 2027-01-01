#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "TESForm.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <atomic>
#include <stdint.h>

// @f4 0x1407f8dd0
// BGSStoryTeller::FindQuestsForEventsAndUpdate   bgsstoryteller.cpp:537
namespace f4m_1407f8de0 {
void BGSStoryTeller_FindQuestsForEvents(void*, void*);
void BGSStoryTeller_UpdateRunningQuests(void*, void*);

void BGSStoryTeller_FindQuestsForEventsAndUpdate(void* apArg1, void* apArg2)
{
    BGSStoryTeller_FindQuestsForEvents(apArg1, apArg2);
    BGSStoryTeller_UpdateRunningQuests(apArg1, apArg2);
}
}   // namespace f4m_1407f8de0

// @f4 0x1407f93b0
// BGSStoryTeller::FindQuestsForAllEventsInQueue   bgsstoryteller.cpp:287
namespace f4m_1407f93c0 {
// The global manager queried before the deferred reset.  src: data reference
extern "C" void* DAT_1458d32f8;
// Toggles around the per-object reset callback.  src: data reference
extern "C" bool DAT_14374b0a0;

extern "C" void BGSStoryManager_Revert(void* manager);
extern "C" void TESQuest_ClearPartialQuestData();
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void BGSStoryEventManager_ProcessEvents(void* value);
extern "C" void BGSStoryTeller_FindQuestsForEvents(void* self);

// Layout stand-in: only the fields the function reads are given real names.
struct ResetOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

// BGSStoryTeller_FindQuestsForAllEventsInQueue: 79 bytes. Runs the deferred reset when the owner is marked.
void BGSStoryTeller_FindQuestsForAllEventsInQueue(ResetOwner* self)
{
    if (self->unk20 != 0 || self->unk38 != 0)
    {
        BGSStoryManager_Revert(DAT_1458d32f8);
        TESQuest_ClearPartialQuestData();
        void* value = BSTSingletonImplicit_QInstance();
        BGSStoryEventManager_ProcessEvents(value);
        DAT_14374b0a0 = false;
        BGSStoryTeller_FindQuestsForEvents(self);
        DAT_14374b0a0 = true;
    }
}
}   // namespace f4m_1407f93c0

// @f4 0x1407fcd00
// BSTEventSink<TESQuestStageItemDoneEvent>::`scalar deleting destructor'
namespace f4m_1407fcd10 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d04548;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d04548;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1407fcd10

// @f4 0x1407fce70
// `anonymous namespace'::BeginStartUpQuest   bgsstoryteller.cpp:745
namespace f4m_1407fce80 {
void TESQuest_SetEnabled(void*, int);
uint8_t TESQuest_FillAliases(void*, int, int, int);
void BGSStoryTeller_BeginStartUpQuest(void*, void*);

void BeginStartUpQuest_f(void*, void* object, void* object2)
{
    if (TESQuest_FillAliases(object2, 0, 0, 0) == 0) {
        TESQuest_SetEnabled(object2, 0);
        return;
    }
    BGSStoryTeller_BeginStartUpQuest(object, object2);
}
}   // namespace f4m_1407fce80

// @f4 0x142bc2200
// `anonymous namespace'::`dynamic atexit destructor for 'fStoryTellerQuestFindTime''
namespace f4m_142bc2210 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fStoryTellerQuestFindTime:General".
extern SettingT<INISettingCollection> DAT_14374b0e0;

// Exit-time destructor of the INI setting "fStoryTellerQuestFindTime:General".  src: STRING "fStoryTellerQuestFindTime:General" (the setting's key)
void DestroyINISetting_fStoryTellerQuestFindTime_General()
{
    DAT_14374b0e0.~SettingT();
}
}   // namespace f4m_142bc2210
