#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1407e6dd0
// BGSKillActorEvent::CreateMembers   bgscombatevents.h:46
namespace f4m_1407e6de0 {
// One named member of a story manager event.  src: f4decomp_symbols.json (BGSStoryEventMember constructor)
class BGSStoryEventMember {
public:
    enum DATA_TYPE {};

    BGSStoryEventMember(DATA_TYPE type, const char* name, const char* shortName);

    const char* unk00;
    const char* unk08;
    uint32_t unk10;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407e6de0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown1407e6de0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown1407e6de0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSStoryEventMember));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BGSStoryEventMember*>(data) + index) BGSStoryEventMember(type, name, shortName);
        }
    }
};

// The members of the event.
extern Unknown1407e6de0Array BGSKillActorEvent_MemberArray;

// Second strings of the members.
extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d02fec[];
extern const char DAT_142d02ff0[];
extern const char DAT_142d03008[];

// src: PC_PDB_2019 0x1407e6de0
class BGSKillActorEvent {
protected:
    static void CreateMembers();
};

// Lists the members of the event: the victim, the killer, the location, the crime status and the relationship rank.
// src: PC_PDB_2019 0x1407e6de0
void BGSKillActorEvent::CreateMembers()
{
    BGSKillActorEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "Victim", DAT_142d02fdc);
    BGSKillActorEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "Killer", DAT_142d02fe0);
    BGSKillActorEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(2), "Location", DAT_142d02fec);
    BGSKillActorEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "Crime Status", DAT_142d02ff0);
    BGSKillActorEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "Relationship Rank to Killer Before Death", DAT_142d03008);
}

}   // namespace f4m_1407e6de0

// @f4 0x1407e6fe0
// BGSTriggerMineExplosionEvent::CreateMembers   bgscombatevents.h:83
namespace f4m_1407e6ff0 {
// One named member of a story manager event.  src: f4decomp_symbols.json (BGSStoryEventMember constructor)
class BGSStoryEventMember {
public:
    enum DATA_TYPE {};

    BGSStoryEventMember(DATA_TYPE type, const char* name, const char* shortName);

    const char* unk00;
    const char* unk08;
    uint32_t unk10;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407e6ff0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown1407e6ff0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown1407e6ff0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSStoryEventMember));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BGSStoryEventMember*>(data) + index) BGSStoryEventMember(type, name, shortName);
        }
    }
};

// The members of the mine explosion event.
extern Unknown1407e6ff0Array BGSTriggerMineExplosionEvent_MemberArray;

// Second strings of the members.
extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];

// The event raised when a mine is triggered.  src: PC_PDB_2019 0x1407e6ff0
class BGSTriggerMineExplosionEvent {
protected:
    static void CreateMembers();
};

// Lists the members of the event: the victim and the mine.
// src: PC_PDB_2019 0x1407e6ff0
void BGSTriggerMineExplosionEvent::CreateMembers()
{
    BGSTriggerMineExplosionEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "Victim", DAT_142d02fdc);
    BGSTriggerMineExplosionEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "Mine", DAT_142d02fe0);
}
}   // namespace f4m_1407e6ff0
