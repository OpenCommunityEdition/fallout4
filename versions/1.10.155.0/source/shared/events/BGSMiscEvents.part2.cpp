#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x1407e9870
// BGSAddToPlayerInventoryEvent::CreateMembers   bgsmiscevents.h:174
namespace f4m_1407e9880 {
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
struct Unknown1407e9880Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown1407e9880Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown1407e9880Functor functor;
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
extern Unknown1407e9880Array BGSAddToPlayerInventoryEvent_MemberArray;

// Second strings of the members.
extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d02fec[];
extern const char DAT_142d02ff0[];
extern const char DAT_142d03008[];
extern const char DAT_142d03114[];

// The story manager event raised by the player adding an item to the inventory.  src: PC_PDB_2019 0x1407e9880
class BGSAddToPlayerInventoryEvent {
protected:
    static void CreateMembers();
};

// Lists the members of the event.
// src: PC_PDB_2019 0x1407e9880
void BGSAddToPlayerInventoryEvent::CreateMembers()
{
    BGSAddToPlayerInventoryEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "OwnerRef", DAT_142d02fdc);
    BGSAddToPlayerInventoryEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "OriginalContainer", DAT_142d02fe0);
    BGSAddToPlayerInventoryEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(2), "Location", DAT_142d02fec);
    BGSAddToPlayerInventoryEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(1), "ObjectForm", DAT_142d03114);
    BGSAddToPlayerInventoryEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "AquireType", DAT_142d02ff0);
    BGSAddToPlayerInventoryEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "ItemValue", DAT_142d03008);
}
}   // namespace f4m_1407e9880

// @f4 0x1407ea430
// BGSCrimeGoldEvent::CreateMembers   bgsmiscevents.h:522
namespace f4m_1407ea440 {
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
struct Unknown1407ea440Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown1407ea440Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown1407ea440Functor functor;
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
extern Unknown1407ea440Array BGSCrimeGoldEvent_MemberArray;

// Second strings of the members.
extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d03114[];
extern const char DAT_142d02ff0[];
extern const char DAT_142d03008[];

// src: PC_PDB_2019 0x1407ea440
class BGSCrimeGoldEvent {
protected:
    static void CreateMembers();
};

// Lists the members of the event: the victim, the criminal, the crime faction, the gold value and the crime type.
// src: PC_PDB_2019 0x1407ea440
void BGSCrimeGoldEvent::CreateMembers()
{
    BGSCrimeGoldEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "Victim", DAT_142d02fdc);
    BGSCrimeGoldEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "Criminal", DAT_142d02fe0);
    BGSCrimeGoldEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(1), "CrimeFaction", DAT_142d03114);
    BGSCrimeGoldEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "GoldValue", DAT_142d02ff0);
    BGSCrimeGoldEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "iCrimeType", DAT_142d03008);
}

}   // namespace f4m_1407ea440

// @f4 0x1407ea960
// BGSEscapeJailEvent::CreateMembers   bgsmiscevents.h:479
namespace f4m_1407ea970 {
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
struct Unknown1407ea970Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown1407ea970Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown1407ea970Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSStoryEventMember));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BGSStoryEventMember*>(data) + index) BGSStoryEventMember(type, name, shortName);
        }
    }
};

// The members of the jail escape event.
extern Unknown1407ea970Array BGSEscapeJailEvent_MemberArray;

// Second strings of the members.
extern const char DAT_142d02fec[];
extern const char DAT_142d03114[];

// The event raised when the player escapes from jail.  src: PC_PDB_2019 0x1407ea970
class BGSEscapeJailEvent {
protected:
    static void CreateMembers();
};

// Lists the members of the event: the location and the crime faction.
// src: PC_PDB_2019 0x1407ea970
void BGSEscapeJailEvent::CreateMembers()
{
    BGSEscapeJailEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(2), "Location", DAT_142d02fec);
    BGSEscapeJailEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(1), "pCrimeGroup", DAT_142d03114);
}
}   // namespace f4m_1407ea970

// @f4 0x1407eaa60
// BGSFavorEvent::CreateMembers   bgsmiscevents.h:148
namespace f4m_1407eaa70 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eaa70Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A 24-byte entry built from a kind, a name and a second text.
struct Unknown1407eaa70Entry {
    Unknown1407eaa70Entry(uint32_t kind, const char* name, const char* text);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown1407eaa70Entry* entry, uint32_t kind, const char* name, const char* text);

inline Unknown1407eaa70Entry::Unknown1407eaa70Entry(uint32_t kind, const char* name, const char* text)
{
    BGSStoryEventMember_ctor(this, kind, name, text);
}

static const uint32_t kUnknown1407eaa70EntrySize = 0x18;

// A BSTArray of entries on the heap allocator.
struct Unknown1407eaa70Array {
    Unknown1407eaa70Entry* Data() { return static_cast<Unknown1407eaa70Entry*>(allocator.data); }

    void Add(uint32_t kind, const char* name, const char* text)
    {
        Unknown1407eaa70Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown1407eaa70EntrySize);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown1407eaa70Entry(kind, name, text);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eaa70Array BGSFavorEvent_MemberArray;
extern const char DAT_142d02fec[];
extern const char DAT_142d02fdc[];

// Adds the location and actor entries to the global list.
void BGSFavorEvent_CreateMembers()
{
    BGSFavorEvent_MemberArray.Add(2, "Location", DAT_142d02fec);
    BGSFavorEvent_MemberArray.Add(0, "Actor ", DAT_142d02fdc);
}
}   // namespace f4m_1407eaa70

// @f4 0x1407eb130
// BGSJailEvent::CreateMembers   bgsmiscevents.h:445
namespace f4m_1407eb140 {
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
struct Unknown1407eb140Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown1407eb140Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown1407eb140Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSStoryEventMember));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BGSStoryEventMember*>(data) + index) BGSStoryEventMember(type, name, shortName);
        }
    }
};

// The members of the jail event.
extern Unknown1407eb140Array BGSJailEvent_MemberArray;

// Second strings of the members.
extern const char DAT_142d02fec[];
extern const char DAT_142d03114[];
extern const char DAT_142d02ff0[];
extern const char DAT_142d02fdc[];

// The event raised when the player is sent to jail.  src: PC_PDB_2019 0x1407eb140
class BGSJailEvent {
protected:
    static void CreateMembers();
};

// Lists the members of the event: the guard, the crime faction, the location and the bounty.
// src: PC_PDB_2019 0x1407eb140
void BGSJailEvent::CreateMembers()
{
    BGSJailEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "hGuard", DAT_142d02fdc);
    BGSJailEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(1), "pCrimeGroup", DAT_142d03114);
    BGSJailEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(2), "Location", DAT_142d02fec);
    BGSJailEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "Crime Gold", DAT_142d02ff0);
}
}   // namespace f4m_1407eb140

// @f4 0x1407eb470
// BGSOnActorAttachEvent::CreateMembers   bgsmiscevents.h:607
namespace f4m_1407eb480 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407eb480Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A 24-byte entry built from a kind, a name and a second text.
struct Unknown1407eb480Entry {
    Unknown1407eb480Entry(uint32_t kind, const char* name, const char* text);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown1407eb480Entry* entry, uint32_t kind, const char* name, const char* text);

inline Unknown1407eb480Entry::Unknown1407eb480Entry(uint32_t kind, const char* name, const char* text)
{
    BGSStoryEventMember_ctor(this, kind, name, text);
}

static const uint32_t kUnknown1407eb480EntrySize = 0x18;

// A BSTArray of entries on the heap allocator.
struct Unknown1407eb480Array {
    Unknown1407eb480Entry* Data() { return static_cast<Unknown1407eb480Entry*>(allocator.data); }

    void Add(uint32_t kind, const char* name, const char* text)
    {
        Unknown1407eb480Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown1407eb480EntrySize);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown1407eb480Entry(kind, name, text);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407eb480Array BGSOnActorAttachEvent_MemberArray;
extern const char DAT_142d02fec[];
extern const char DAT_142d02fdc[];

// Adds the location and actor entries to the global list.
void BGSOnActorAttachEvent_CreateMembers()
{
    BGSOnActorAttachEvent_MemberArray.Add(2, "Location", DAT_142d02fec);
    BGSOnActorAttachEvent_MemberArray.Add(0, "Actor ", DAT_142d02fdc);
}
}   // namespace f4m_1407eb480

// @f4 0x1407ebba0
// BGSRemoveFromPlayerEvent::CreateMembers   bgsmiscevents.h:199
namespace f4m_1407ebbb0 {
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
struct Unknown1407ebbb0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown1407ebbb0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown1407ebbb0Functor functor;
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
extern Unknown1407ebbb0Array BGSRemoveFromPlayerEvent_MemberArray;

// Second strings of the members.
extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d02fec[];
extern const char DAT_142d02ff0[];
extern const char DAT_142d03008[];
extern const char DAT_142d03114[];

// The story manager event raised by the player removing an item from the inventory.  src: PC_PDB_2019 0x1407ebbb0
class BGSRemoveFromPlayerEvent {
protected:
    static void CreateMembers();
};

// Lists the members of the event.
// src: PC_PDB_2019 0x1407ebbb0
void BGSRemoveFromPlayerEvent::CreateMembers()
{
    BGSRemoveFromPlayerEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "OwnerRef", DAT_142d02fdc);
    BGSRemoveFromPlayerEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "ItemRef", DAT_142d02fe0);
    BGSRemoveFromPlayerEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(2), "Location", DAT_142d02fec);
    BGSRemoveFromPlayerEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(1), "ObjectForm", DAT_142d03114);
    BGSRemoveFromPlayerEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "RemoveType", DAT_142d02ff0);
    BGSRemoveFromPlayerEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "ItemValue", DAT_142d03008);
}
}   // namespace f4m_1407ebbb0

// @f4 0x1407ebe10
// BGSScriptEvent::CreateMembers   bgsmiscevents.h:92
namespace f4m_1407ebe20 {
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
struct Unknown1407ebe20Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown1407ebe20Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown1407ebe20Functor functor;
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
extern Unknown1407ebe20Array BGSScriptEvent_MemberArray;

// Second strings of the members.
extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d02fec[];
extern const char DAT_142d02ff0[];
extern const char DAT_142d03008[];
extern const char DAT_142d030d8[];

// The story manager event raised by a script raising a story event.  src: PC_PDB_2019 0x1407ebe20
class BGSScriptEvent {
protected:
    static void CreateMembers();
};

// Lists the members of the event.
// src: PC_PDB_2019 0x1407ebe20
void BGSScriptEvent::CreateMembers()
{
    BGSScriptEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(4), "Keyword", DAT_142d030d8);
    BGSScriptEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(2), "Location", DAT_142d02fec);
    BGSScriptEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "Ref 1", DAT_142d02fdc);
    BGSScriptEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "Ref 2", DAT_142d02fe0);
    BGSScriptEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "Value 1", DAT_142d02ff0);
    BGSScriptEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "Value 2", DAT_142d03008);
}
}   // namespace f4m_1407ebe20

// @f4 0x1407ec080
// BGSServedTime::CreateMembers   bgsmiscevents.h:464
namespace f4m_1407ec090 {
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
struct Unknown1407ec090Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown1407ec090Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown1407ec090Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSStoryEventMember));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BGSStoryEventMember*>(data) + index) BGSStoryEventMember(type, name, shortName);
        }
    }
};

// The members of the served-time event.
extern Unknown1407ec090Array BGSServedTime_MemberArray;

// Second strings of the members.
extern const char DAT_142d02fec[];
extern const char DAT_142d03114[];
extern const char DAT_142d02ff0[];
extern const char DAT_142d03008[];

// The event raised when the player serves jail time.  src: PC_PDB_2019 0x1407ec090
class BGSServedTime {
protected:
    static void CreateMembers();
};

// Lists the members of the event: the location, the crime faction, the bounty and the days in jail.
// src: PC_PDB_2019 0x1407ec090
void BGSServedTime::CreateMembers()
{
    BGSServedTime_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(2), "Location", DAT_142d02fec);
    BGSServedTime_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(1), "pCrimeGroup", DAT_142d03114);
    BGSServedTime_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "Crime Gold", DAT_142d02ff0);
    BGSServedTime_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "Days Jail", DAT_142d03008);
}
}   // namespace f4m_1407ec090
