#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <cstdint>
#include "MemoryManager.h"

// @f4 0x140cd6a50
// BGSChangeFlags::GetFlagName   bgschangeflags.cpp:17
namespace f4m_140cd6a60 {
const char* BGSChangeFlags_GetFlagName(int flag, int formType, bool shortName) {
    if (flag == 1) return shortName ? "Flags" : "CHANGE_FORM_FLAGS";
    switch (formType) {
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
        switch (flag) {
        case 0x2: return shortName ? "Moved" : "CHANGE_REFR_MOVE";
        case 0x4: return shortName ? "Havok Moved" : "CHANGE_REFR_HAVOK_MOVE";
        case 0x8: return shortName ? "Cell Changed" : "CHANGE_REFR_CELL_CHANGED";
        case 0x10: return shortName ? "Scale" : "CHANGE_REFR_SCALE";
        case 0x20: return shortName ? "Inventory" : "CHANGE_REFR_INVENTORY";
        case 0x40: return shortName ? "Ownership Extra" : "CHANGE_REFR_EXTRA_OWNERSHIP";
        case 0x80: return shortName ? "BaseObject" : "CHANGE_REFR_BASEOBJECT";
        case 0x100: return shortName ? "Link Ref Extra" : "CHANGE_REFR_EXTRA_LINK_REF";
        case 0x200: return shortName ? "Workshop Extra" : "CHANGE_OBJECT_EXTRA_WORKSHOP";
        case 0x2000000: return shortName ? "Promoted" : "CHANGE_REFR_PROMOTED";
        case 0x4000000: return shortName ? "Activating Children" : "CHANGE_REFR_EXTRA_ACTIVATING_CHILDREN";
        case 0x8000000: return shortName ? "Leveled Inventory" : "CHANGE_REFR_LEVELED_INVENTORY";
        case 0x10000000: return shortName ? "Animation" : "CHANGE_REFR_ANIMATION";
        case 0x20000000: return shortName ? "Enc Zone Extra" : "CHANGE_REFR_EXTRA_ENCOUNTER_ZONE";
        case 0x40000000: return shortName ? "Created Only Extra" : "CHANGE_REFR_EXTRA_CREATED_ONLY";
        case 0x80000000: return shortName ? "Game Only Extra" : "CHANGE_REFR_EXTRA_GAME_ONLY";
        }
        if (formType != 65) {
            switch (flag) {
            case 0x400: return shortName ? "Item Data Extra" : "CHANGE_OBJECT_EXTRA_ITEM_DATA";
            case 0x800: return shortName ? "Ammo Extra" : "CHANGE_OBJECT_EXTRA_AMMO";
            case 0x1000: return shortName ? "Lock Extra" : "CHANGE_OBJECT_EXTRA_LOCK";
            case 0x2000: return shortName ? "Force Move" : "CHANGE_OBJECT_FORCE_MOVE";
            case 0x200000: return shortName ? "Empty" : "CHANGE_OBJECT_EMPTY";
            case 0x400000: return shortName ? "Open Default State" : "CHANGE_OBJECT_OPEN_DEFAULT_STATE";
            case 0x800000: return shortName ? "Open State" : "CHANGE_OBJECT_OPEN_STATE";
            }
            if (formType == 32 && flag == 0x20000) return shortName ? "Teleport Extra" : "CHANGE_DOOR_EXTRA_TELEPORT";
        } else {
            switch (flag) {
            case 0x400: return shortName ? "Life State" : "CHANGE_ACTOR_LIFESTATE";
            case 0x800: return shortName ? "Package Data Extra" : "CHANGE_ACTOR_EXTRA_PACKAGE_DATA";
            case 0x1000: return shortName ? "Merchant Container" : "CHANGE_ACTOR_EXTRA_MERCHANT_CONTAINER";
            case 0x20000: return shortName ? "Dismembered Limbs" : "CHANGE_ACTOR_EXTRA_DISMEMBERED_LIMBS";
            case 0x40000: return shortName ? "Leveled Actor" : "CHANGE_ACTOR_LEVELED_ACTOR";
            case 0x80000: return shortName ? "Disp Modifiers" : "CHANGE_ACTOR_DISPOSITION_MODIFIERS";
            case 0x100000: return shortName ? "Temp Modifiers" : "CHANGE_ACTOR_TEMP_MODIFIERS";
            case 0x200000: return shortName ? "Damage Modifiers" : "CHANGE_ACTOR_DAMAGE_MODIFIERS";
            case 0x400000: return shortName ? "Override Modifiers" : "CHANGE_ACTOR_OVERRIDE_MODIFIERS";
            case 0x800000: return shortName ? "Permanent Modifiers" : "CHANGE_ACTOR_PERMANENT_MODIFIERS";
            }
        }
        break;
    case 80:
        switch (flag) {
        case 0x2: return shortName ? "Quest Flags" : "CHANGE_QUEST_FLAGS";
        case 0x4: return shortName ? "Quest Script Delay" : "CHANGE_QUEST_SCRIPT_DELAY";
        case 0x4000000: return shortName ? "Quest Already Run" : "CHANGE_QUEST_ALREADY_RUN";
        case 0x8000000: return shortName ? "Quest Instance Data" : "CHANGE_QUEST_INSTANCES";
        case 0x10000000: return shortName ? "Quest Runtime Data" : "CHANGE_QUEST_RUNDATA";
        case 0x20000000: return shortName ? "Quest Objectives" : "CHANGE_QUEST_OBJECTIVES";
        case 0x40000000: return shortName ? "Quest Script" : "CHANGE_QUEST_SCRIPT";
        case 0x80000000: return shortName ? "Quest Stages" : "CHANGE_QUEST_STAGES";
        }
        break;
    case 125:
        if (flag == 0x2) return shortName ? "Relationship Data" : "CHANGE_RELATIONSHIP_DATA";
        break;
    case 79:
        if (flag == 0x80000000) return shortName ? "Said Once" : "CHANGE_TOPIC_SAIDONCE";
        break;
    case 50:
        if (flag == 0x80000000) return shortName ? "Note Read" : "CHANGE_NOTE_READ";
        break;
    case 63:
        switch (flag) {
        case 0x2: return shortName ? "Flags" : "CHANGE_CELL_FLAGS";
        case 0x4: return shortName ? "Full name" : "CHANGE_CELL_FULLNAME";
        case 0x8: return shortName ? "Ownership" : "CHANGE_CELL_OWNERSHIP";
        case 0x10000000: return shortName ? "Exterior Short" : "CHANGE_CELL_EXTERIOR_SHORT";
        case 0x20000000: return shortName ? "Exterior Char" : "CHANGE_CELL_EXTERIOR_CHAR";
        case 0x40000000: return shortName ? "Detach Time" : "CHANGE_CELL_DETACHTIME";
        case 0x80000000: return shortName ? "Seen Data" : "CHANGE_CELL_SEENDATA";
        }
        break;
    case 14:
        switch (flag) {
        case 0x2: return shortName ? "Faction Flags" : "CHANGE_FACTION_FLAGS";
        case 0x4: return shortName ? "Faction Reactions" : "CHANGE_FACTION_REACTIONS";
        case 0x80000000: return shortName ? "Faction Crime Counts" : "CHANGE_FACTION_CRIME_COUNTS";
        }
        break;
    case 82:
        switch (flag) {
        case 0x40000000: return shortName ? "Waiting Flag" : "CHANGE_PACKAGE_WAITING";
        case 0x80000000: return shortName ? "Never Run Flag" : "CHANGE_PACKAGE_NEVER_RUN";
        }
        break;
    case 45:
        switch (flag) {
        case 0x2: return shortName ? "Base Data" : "CHANGE_ACTOR_BASE_DATA";
        case 0x4: return shortName ? "Attributes" : "CHANGE_ACTOR_BASE_ATTRIBUTES";
        case 0x8: return shortName ? "AI Data" : "CHANGE_ACTOR_BASE_AIDATA";
        case 0x10: return shortName ? "Spell List" : "CHANGE_ACTOR_BASE_SPELLLIST";
        case 0x20: return shortName ? "Full Name" : "CHANGE_ACTOR_BASE_FULLNAME";
        case 0x40: return shortName ? "Factions" : "CHANGE_ACTOR_BASE_FACTIONS";
        case 0x200: return shortName ? "NPC Skills" : "CHANGE_NPC_SKILLS";
        case 0x400: return shortName ? "Class" : "CHANGE_NPC_CLASS";
        case 0x800: return shortName ? "Face" : "CHANGE_NPC_FACE";
        case 0x1000: return shortName ? "Default Outfit" : "CHANGE_NPC_DEFAULT_OUTFIT";
        case 0x2000: return shortName ? "Sleep Outfit" : "CHANGE_NPC_SLEEP_OUTFIT";
        case 0x4000: return shortName ? "Body Scales" : "CHANGE_NPC_BODY_SCALES";
        case 0x1000000: return shortName ? "Gender" : "CHANGE_NPC_GENDER";
        case 0x2000000: return shortName ? "Race" : "CHANGE_NPC_RACE";
        }
        break;
    case 13:
        if (flag == 0x2) return shortName ? "Tag Skills" : "CHANGE_CLASS_TAG_SKILLS";
        break;
    case 106:
        switch (flag) {
        case 0x2: return shortName ? "Zone Flags" : "CHANGE_ENCOUNTER_ZONE_FLAGS";
        case 0x80000000: return shortName ? "Game Data" : "CHANGE_ENCOUNTER_ZONE_GAME_DATA";
        }
        break;
    case 117:
        if (flag == 0x80000000) return shortName ? "Time Last Run" : "CHANGE_QUEST_NODE_TIME_RUN";
        break;
    case 126:
        if (flag == 0x80000000) return shortName ? "Active" : "CHANGE_SCENE_ACTIVE";
        break;
    case 107:
        switch (flag) {
        case 0x40000000: return shortName ? "KeywordData" : "CHANGE_LOCATION_KEYWORDDATA";
        case 0x80000000: return shortName ? "Cleared" : "CHANGE_LOCATION_CLEARED";
        }
        break;
    case 94:
        if (flag == 0x80000000) return shortName ? "Added Form" : "CHANGE_FORM_LIST_ADDED_FORM";
        break;
    case 46:
    case 56:
    case 85:
        if (flag == 0x80000000) return shortName ? "Added Object" : "CHANGE_LEVELED_LIST_ADDED_OBJECT";
        break;
    case 33:
        if (flag == 0x80000000) return shortName ? "Ingredient Use" : "CHANGE_INGREDIENT_USE";
        break;
    case 147:
        if (flag == 0x80000000) return shortName ? "Merge Target" : "CHANGE_INR_MERGE_TARGET";
        break;
    default:
        switch (flag) {
        case 2: return shortName ? "Object Value" : "CHANGE_BASE_OBJECT_VALUE";
        case 4: return shortName ? "Object Full Name" : "CHANGE_BASE_OBJECT_FULLNAME";
        }
        switch (formType) {
        case 28:
            switch (flag) {
            case 0x800000: return shortName ? "Speaker" : "CHANGE_TALKING_ACTIVATOR_SPEAKER";
            }
            break;
        case 30:
            switch (flag) {
            case 0x20: return shortName ? "Teaches Skill" : "CHANGE_BOOK_TEACHES";
            case 0x40: return shortName ? "Read" : "CHANGE_BOOK_READ";
            }
        }
    }
    return "Bad Flag Name";
}
}   // namespace f4m_140cd6a60

// @f4 0x140cd7690
// BGSChangeFlags::IsForcedChange   bgschangeflags.cpp:332
namespace f4m_140cd76a0 {
// Decides whether a value belongs to the accepted value set of a few record
// kinds (0x40-0x49 and 0x50), with a narrower set for kind 0x41.
// src: reasoned name from the accepted value sets

bool BGSChangeFlags_IsForcedChange(int value, int kind)
{
    if (kind >= 0x40)
    {
        if (kind > 0x49)
        {
            if (kind == 0x50 && value == 0x40000000)
                return true;
            return false;
        }

        if (value == 0)
            return true;
        if (value == 0x10000000)
            return true;
        if (value == 0x02000000)
            return true;
        if (value == 0x08000000)
            return true;
        if (kind == 0x41 && value == 0x00040000)
            return true;
        return false;
    }

    return false;
}
}   // namespace f4m_140cd76a0

// @f4 0x140cd76e0
// BGSChangeFlags::ReduceToForcedChanges   bgschangeflags.cpp:377
namespace f4m_140cd76f0 {
class TESDataHandler {
public:
    bool IsFormIDCreated(uint32_t formID);
};

extern "C" TESDataHandler* DAT_1458cf080;
bool ForwardObjectToGlobalManager_1403f4d40(void* form);

struct TESForm {
    uint8_t pad00[0x14];
    uint32_t formID;  // +0x14
    uint16_t pad18;
    uint8_t formType; // +0x1A
};

struct ChangeFlags {
    volatile uint32_t bits;
    bool HasBit(uint32_t shift) const {
        return (bits >> shift) & 1;
    }
};

bool BGSChangeFlags_ReduceToForcedChanges(ChangeFlags* flagsPtr, TESForm* form) {
    int32_t ft = form->formType;
    uint32_t newFlags = 0;
    bool keep = false;
    switch (ft) {
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
        if (DAT_1458cf080->IsFormIDCreated(form->formID)) {
            keep = true;
        }
        if (ForwardObjectToGlobalManager_1403f4d40(form)) {
            if (flagsPtr->HasBit(28)) {
                newFlags |= 0x10000000u;
            }
            if (flagsPtr->HasBit(27)) {
                newFlags |= 0x08000000u;
            }
        }
        if (ft == 0x41) {
            if (flagsPtr->HasBit(18)) {
                newFlags |= 0x00040000u;
            }
        }
        break;
    case 0x50:
        if (flagsPtr->HasBit(30)) {
            newFlags |= 0x40000000u;
        }
        break;
    default:
        break;
    }
    flagsPtr->bits = newFlags;
    return (newFlags != 0 || keep);
}
}   // namespace f4m_140cd76f0

// @f4 0x140cd77c0
// BGSChangeFlags::GetUnrevertibleChanges   bgschangeflags.cpp:428
namespace f4m_140cd77d0 {
// Form flags built for a query.
struct QueryFlags {
    explicit QueryFlags(uint32_t value) : value(value) {}

    uint32_t value;
};

// Clears the masked flags; for actors (type 0x41) also clears 0x400 when asked.
QueryFlags BGSChangeFlags_GetUnrevertibleChanges(uint32_t flags, uint32_t mask, uint32_t formType, bool clearActorFlag) {
    flags &= ~mask & 0xffff;
    if (clearActorFlag && formType == 0x41) {
        flags &= ~0x400u;
    }
    return QueryFlags(flags);
}
}   // namespace f4m_140cd77d0

// @f4 0x140cd77f0
// <lambda_bc4bdd05df3b08801c324f75762af1ea>::<lambda_bc4bdd05df3b08801c324f75762af1ea>   bsqueuedresourcecollection.h:216
namespace f4m_140cd7800 {
// mov eax, dword ptr [rdx]. // src: reasoned name

void* lambda_bc4bdd05_ctor(void* self, void* a2, void* a3, void* a4)
{
    *(int*)((char*)self + 0) = *(int*)((char*)a2 + 0);
    return self;
}
}   // namespace f4m_140cd7800

// @f4 0x140cd7800
// <lambda_bc4bdd05df3b08801c324f75762af1ea>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cd7810 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_bc4bdd05_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140cd7810

// @f4 0x140cd7880
// <lambda_5eb88d5f5214e07ef24ad104c49d8e58>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cd7890 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5eb88d5f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cd7890

// @f4 0x140cd7910
// <lambda_52f82046d44075fdd18632aed6077f72>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cd7920 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_52f82046_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140cd7920

// @f4 0x140cd7930
// <lambda_52f82046d44075fdd18632aed6077f72>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140cd7940 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_52f82046(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140cd7940

// @f4 0x140cd7980
// <lambda_4af20bfea680bd9282e6c522234f1790>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cd7990 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140cd7990 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140cd7990 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140cd7990* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140cd7990* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4af20bfe_op_call(void* context, Entry140cd7990** item)
{
    EntryManager140cd7990* manager = DAT_1438ccfd0;
    Entry140cd7990* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140cd7990

// @f4 0x140cd79d0
// <lambda_4af20bfea680bd9282e6c522234f1790>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140cd79e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4af20bfe(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cd79e0

// @f4 0x142a9c110
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9c120 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9c120

// @f4 0x142a9c120
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9c130 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9c130

// @f4 0x142a9c130
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a9c140 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a9c140

// @f4 0x142bd7de0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd7df0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd7df0

// @f4 0x142bd7df0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd7e00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd7e00
