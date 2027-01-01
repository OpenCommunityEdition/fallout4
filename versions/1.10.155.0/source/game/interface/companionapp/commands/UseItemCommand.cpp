#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1409fc630
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409fc640 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fc640

// @f4 0x1409fc680
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409fc690 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409fc690

// @f4 0x1409fc6d0
// UseItemCommand::UseItemCommand   useitemcommand.cpp:35
namespace f4m_1409fc6e0 {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned int u30;
};
extern void* DAT_142d12e18[];
void PipboyCommand_ctor(Object* apThis);

Object* UseItemCommand_ctor(Object* apThis)
{
	PipboyCommand_ctor(apThis);
	apThis->pVtable = DAT_142d12e18;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_1409fc6e0

// @f4 0x1409fc700
// UseItemCommand::Init   useitemcommand.cpp:41
namespace f4m_1409fc710 {
uint64_t Json_Value_op_at(uint64_t, uint32_t);
uint64_t Json_Value_asUInt(uint64_t);

uint64_t UseItemCommand_Init(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = Json_Value_op_at(arg2, 0);
    const uint64_t callResult2 = Json_Value_asUInt(callResult1);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = static_cast<uint32_t>(callResult2);
    const uint64_t callResult3 = Json_Value_op_at(arg2, 1);
    const uint64_t callResult4 = Json_Value_asUInt(callResult3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = static_cast<uint32_t>(callResult4);
    const uint64_t callResult5 = Json_Value_op_at(arg2, 2);
    const uint64_t callResult6 = Json_Value_asUInt(callResult5);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = static_cast<uint32_t>(callResult6);
    return callResult6;
}
}   // namespace f4m_1409fc710

// @f4 0x1409fc770
// UseItemCommand::DoValidate   useitemcommand.cpp:51
namespace f4m_1409fc780 {
struct MemoryManager_1409fc780;
extern MemoryManager_1409fc780 DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager_1409fc780* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager_1409fc780* manager, size_t size, uint32_t alignment, bool aligned);

struct CountTable_1409fc780;
struct Entry_1409fc780;

struct Request_1409fc780 {
    uint8_t unk00[8];
    uint32_t id;               
    uint8_t unk0c[0x1c];
    uint32_t formId;           
    uint32_t required;         
    uint32_t expected;         
};

extern uint8_t* DAT_1458d0af0;
extern CountTable_1409fc780* DAT_1458d4980;

uint32_t PipboyInventoryData_QInventoryVersion(void* source);
bool BGSInventoryInterface_IsValidHandle(uint32_t* formId);
Entry_1409fc780* BGSInventoryInterface_RequestInventoryItem(CountTable_1409fc780* table, uint32_t* formId);
uint32_t BGSInventoryItem_GetStackCount(Entry_1409fc780* entry);
void* PipboyCommandResult_ctor(void* object, uint32_t id, bool satisfied, uint32_t flags);

static __forceinline bool IsSatisfied_1409fc780(Request_1409fc780* request)
{
    bool satisfied = request->expected == PipboyInventoryData_QInventoryVersion(DAT_1458d0af0 + 0x358);
    if (satisfied) {
        if (BGSInventoryInterface_IsValidHandle(&request->formId)) {
            Entry_1409fc780* entry = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, &request->formId);
            satisfied = BGSInventoryItem_GetStackCount(entry) > request->required;
        } else {
            satisfied = false;
        }
    }
    return satisfied;
}

void* UseItemCommand_DoValidate(Request_1409fc780* request)
{
    bool satisfied = IsSatisfied_1409fc780(request);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x10, 0, false);
    if (memory)
        return PipboyCommandResult_ctor(memory, request->id, satisfied, 0);
    return 0;
}
}   // namespace f4m_1409fc780

// @f4 0x1409fc830
// UseItemCommand::DoExecute   useitemcommand.cpp:73
namespace f4m_1409fc840 {
struct BSFixedString
{
    const char* data;
    bool operator==(const BSFixedString& other) const { return data == other.data; }
};

struct TESForm
{
    const void* const* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// Pooled heap used for small game objects.
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);

struct FormLookup
{
    TESForm* BGSInventoryInterface_GetObjectA(const uint32_t* id);
};
extern FormLookup* DAT_1458d4980;

struct MenuState
{
    int32_t GetUnk1a8() const { return *reinterpret_cast<const int32_t*>(reinterpret_cast<const char*>(this) + 0x1a8); }
    bool GetUnk1c6() const { return *(reinterpret_cast<const char*>(this) + 0x1c6) != 0; }
    bool GetUnk1c7() const { return *(reinterpret_cast<const char*>(this) + 0x1c7) != 0; }
    bool PipboyManager_QPipboyActive();
    void PipboyManager_PlayPipboyOpenAnim(const BSFixedString& menuName);
};
extern MenuState* DAT_1459d9dd0;

struct ActiveFormManager
{
    TESForm*& Unka40() { return *reinterpret_cast<TESForm**>(reinterpret_cast<char*>(this) + 0xa40); }
    bool PowerArmor_QActorInPowerArmor();
    bool PlayerCharacter_IsHolotapePlaying(bool value);
    void PlayerCharacter_PauseHolotape(bool value);
    void PlayerCharacter_StopHolotape(bool value);
    void PlayerCharacter_PlayHolotape(bool value);
};
extern ActiveFormManager* pPlayer;

const BSFixedString& BSFixedString_QEmptyString();
const BSFixedString& InterfaceStrings_QPipboyMenu();
const BSFixedString& BGSNote_GetNoteProgram(TESForm* form);
void* BGSNote_GetNoteTerminal(TESForm* form);
void PipboyInventoryMenu_UseItem(uint32_t id, uint32_t extra, bool* first, bool* second);

struct Message
{
    Message* PipboyCommandResult_ctor(uint32_t value, bool flag, bool extra);
};

struct Request
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    Message* UseItemCommand_DoExecute();
};

Message* Request::UseItemCommand_DoExecute()
{
    bool first = false;
    bool second = false;
    MenuState* menus = DAT_1459d9dd0;
    if (!menus->GetUnk1c6() && !menus->GetUnk1c7() && menus->GetUnk1a8() == 0)
    {
        bool handled = false;
        TESForm* form = DAT_1458d4980->BGSInventoryInterface_GetObjectA(&unk28);
        if (form && form->formType == 0x32)
        {
            const BSFixedString& empty = BSFixedString_QEmptyString();
            if (BGSNote_GetNoteProgram(form) == empty && !BGSNote_GetNoteTerminal(form))
            {
                if (pPlayer->PowerArmor_QActorInPowerArmor() || pPlayer->Unka40() == form)
                {
                    if (pPlayer->Unka40() == form && pPlayer->PlayerCharacter_IsHolotapePlaying(false))
                    {
                        pPlayer->PlayerCharacter_PauseHolotape(false);
                    }
                    else
                    {
                        if (pPlayer->Unka40())
                            pPlayer->PlayerCharacter_StopHolotape(false);
                        pPlayer->Unka40() = form;
                        pPlayer->PlayerCharacter_PlayHolotape(false);
                    }
                    handled = true;
                }
            }
            else if (!DAT_1459d9dd0->PipboyManager_QPipboyActive())
            {
                MenuState* state = DAT_1459d9dd0;
                state->PipboyManager_PlayPipboyOpenAnim(InterfaceStrings_QPipboyMenu());
            }
        }
        if (!handled)
            PipboyInventoryMenu_UseItem(unk28, unk2c, &first, &second);
    }
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x10, 0, false);
    if (memory)
        return static_cast<Message*>(memory)->PipboyCommandResult_ctor(unk08, first, false);
    return 0;
}
}   // namespace f4m_1409fc840

// @f4 0x1409fca00
// <lambda_9ace8be9a1308711b574e1a808c7ba4a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409fca10 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_9ace8be9_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fca10

// @f4 0x1409fca80
// <lambda_518361f428a62acd059fa73997aea94a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409fca90 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_518361f4_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fca90

// @f4 0x1409fcb00
// <lambda_e27e7903d3375647d1ff5d19ce93835d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409fcb10 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_e27e7903_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fcb10

// @f4 0x1409fcb80
// <lambda_ca37d28263391f87bf4b8c2da523e6f7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409fcb90 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458d0800;  // the host singleton

void BSResource_Streamer_RescheduleEntry_4(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_ca37d282_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_4(DAT_1458d0800->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fcb90

// @f4 0x1409fcc00
// <lambda_26992ee9978b8712bc8db38a8bc3662e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409fcc10 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cf070;  // the host singleton

void BSResource_Streamer_RescheduleEntry_5(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_26992ee9_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_5(DAT_1458cf070->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fcc10

// @f4 0x1409fcc90
// <lambda_03fe2511033f33f774970023767db806>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409fcca0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_03fe2511_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409fcca0

// @f4 0x1409fccb0
// <lambda_03fe2511033f33f774970023767db806>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409fccc0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_03fe2511(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409fccc0

// @f4 0x1409fcd00
// <lambda_a6f973bc891ab57ede717385bef3e1a7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409fcd10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a6f973bc_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409fcd10

// @f4 0x1409fcd50
// <lambda_a6f973bc891ab57ede717385bef3e1a7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409fcd60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a6f973bc(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409fcd60

// @f4 0x1409fcdb0
// <lambda_f1d8497aad6421608c8a36cc2ef462fa>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409fcdc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f1d8497a_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409fcdc0

// @f4 0x1409fce00
// <lambda_f1d8497aad6421608c8a36cc2ef462fa>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409fce10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f1d8497a(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409fce10

// @f4 0x1409fce60
// <lambda_59f19ae64f88e61c419f8ecfff122c8e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409fce70 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_59f19ae6_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1409fce70

// @f4 0x1409fce80
// <lambda_59f19ae64f88e61c419f8ecfff122c8e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409fce90 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force_2(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_59f19ae6(void* object) {
    BSResource_EntryDB_Force_2(DAT_1458d0800, object);
    return true;
}
}   // namespace f4m_1409fce90

// @f4 0x1409fceb0
// <lambda_eae61ccaa90e9dae2d9094d02c225152>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409fcec0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_eae61cca_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_1409fcec0

// @f4 0x1409fced0
// <lambda_eae61ccaa90e9dae2d9094d02c225152>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409fcee0 {
extern void* DAT_1458cf070;
void BSResource_EntryDB_Force_3(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_eae61cca(void* object) {
    BSResource_EntryDB_Force_3(DAT_1458cf070, object);
    return true;
}
}   // namespace f4m_1409fcee0

// @f4 0x1409fcf10
// UseItemCommand::`scalar deleting destructor'
namespace f4m_1409fcf20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PipboyCommand_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* UseItemCommand_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PipboyCommand_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1409fcf20

// @f4 0x142a77050
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a77060 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a77060

// @f4 0x142a77080
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a77090 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a77090

// @f4 0x142a77090
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a770a0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a770a0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a770a0

// @f4 0x142a770e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a770f0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a770f0

// @f4 0x142a770f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a77100 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a77100

// @f4 0x142a77100
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142a77110 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a77110

// @f4 0x142a77110
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a77120 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_4;

void init_MaxKeyValue_4()
{
    atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a77120

// @f4 0x142a77120
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a77130 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_5;

void init_MaxKeyValue_5()
{
    atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a77130

// @f4 0x142a77130
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a77140 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a77140

// @f4 0x142a77150
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a77160 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a77160

// @f4 0x142a77170
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a77180 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a77180

// @f4 0x142a77180
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a77190 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a77190

// @f4 0x142a771a0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a771b0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a771b0

// @f4 0x142a771c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a771d0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a771d0

// @f4 0x142a771e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a771f0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a771f0

// @f4 0x142a77200
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a77210 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5fd94;
extern float DAT_145a5fd98;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5fd94 = fBS2HkScaleSC_f;
	DAT_145a5fd98 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a77210

// @f4 0x142a77230
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a77240 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5fd84;
extern float DAT_145a5fd88;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5fd84 = fHk2BSScaleSC;
	DAT_145a5fd88 = fHk2BSScaleSC;
}
}   // namespace f4m_142a77240

// @f4 0x142bc7890
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc78a0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bc78a0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc78a0

// @f4 0x142bc78f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc7900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc7900

// @f4 0x142bc7900
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc7910 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bc7910

// @f4 0x142bc7910
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bc7920 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bc7920

// @f4 0x142bc7920
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc7930 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142bc7930

// @f4 0x142bc7930
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bc7940 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142bc7940
