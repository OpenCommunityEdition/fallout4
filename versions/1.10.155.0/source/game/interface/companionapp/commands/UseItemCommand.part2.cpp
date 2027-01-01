#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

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
