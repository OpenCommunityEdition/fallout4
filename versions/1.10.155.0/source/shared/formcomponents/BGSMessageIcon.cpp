#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140142530
// BGSMessageIcon::BGSMessageIcon   bgsmessageicon.cpp:24
namespace f4m_140142540 {
extern "C" void* DAT_142c58338;
extern "C" void TESIcon_ctor(void* self);

struct BGSMessageIcon_140142540 {
    void* vtable;
    void* unk08;
};

extern "C" BGSMessageIcon_140142540* BGSMessageIcon_ctor(BGSMessageIcon_140142540* self)
{
    self->vtable = &DAT_142c58338;
    TESIcon_ctor(&self->unk08);
    void** obj = static_cast<void**>(self->unk08);
    void (*fn)(void*) = reinterpret_cast<void (*)(void*)>(obj[2]);
    fn(&self->unk08);
    return self;
}
}   // namespace f4m_140142540

// @f4 0x140142570
// BGSMessageIcon::~BGSMessageIcon   bgsmessageicon.cpp:31
namespace f4m_140142580 {
class TESIcon {
public:
    virtual ~TESIcon();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    const void* textureName;
};

struct BGSMessageIcon {
    const void* dispatch;
    TESIcon icon;
};

extern const void* const DAT_142c58338[];
extern const void* const DAT_142c4bf38[];
void TESTexture_dtor(TESIcon* icon);

// RTTI: BGSMessageIcon and BaseFormComponent.
extern "C" void BGSMessageIcon_dtor(BGSMessageIcon* component)
{
    component->dispatch = DAT_142c58338;
    component->icon.ClearDataComponent();
    TESTexture_dtor(&component->icon);
    component->dispatch = DAT_142c4bf38;
}
}   // namespace f4m_140142580

// @f4 0x1401425c0
// BGSMessageIcon::InitializeDataComponent   bgsmessageicon.cpp:39
namespace f4m_1401425d0 {
// Sets a message icon component's data to its defaults: its icon sets its own.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; members after CommonLibF4 FormComponents.h.
class TESForm;

// Slots 00-06 after CommonLibF4 FormComponents.h (the CopyComponent overloads declared in reverse, the order
// Visual C++ gives their slots).
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);
    virtual void CopyComponent(BaseFormComponent* copy);
};

class TESIcon : public BaseFormComponent
{
public:
    unsigned char unknown008[0x8];
};

// src: RTTI (BGSMessageIcon)
class BGSMessageIcon : public BaseFormComponent
{
public:
    void BGSMessageIcon_InitializeDataComponent();

    TESIcon icon;
};

void BGSMessageIcon::BGSMessageIcon_InitializeDataComponent()
{
    icon.InitializeDataComponent();
}
}   // namespace f4m_1401425d0

// @f4 0x1401425e0
// BGSMessageIcon::ClearDataComponent   bgsmessageicon.cpp:52
namespace f4m_1401425f0 {
// Clears a message icon component's data: its icon clears its own.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; members after CommonLibF4 FormComponents.h.
class TESForm;

// Slots 00-06 after CommonLibF4 FormComponents.h (the CopyComponent overloads declared in reverse, the order
// Visual C++ gives their slots).
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);
    virtual void CopyComponent(BaseFormComponent* copy);
};

class TESIcon : public BaseFormComponent
{
public:
    unsigned char unknown008[0x8];
};

// src: RTTI (BGSMessageIcon)
class BGSMessageIcon : public BaseFormComponent
{
public:
    void BGSMessageIcon_ClearDataComponent();

    TESIcon icon;
};

void BGSMessageIcon::BGSMessageIcon_ClearDataComponent()
{
    icon.ClearDataComponent();
}
}   // namespace f4m_1401425f0

// @f4 0x140142600
// BGSMessageIcon::LoadMessageIcon   bgsmessageicon.cpp:67
namespace f4m_140142610 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void TESTexture_LoadTextureChunk(void*);

void BGSMessageIcon_LoadMessageIcon(Object* apArg1)
{
    TESTexture_LoadTextureChunk(&apArg1->m8);
}
}   // namespace f4m_140142610

// @f4 0x140142610
// BGSMessageIcon::CopyComponent   bgsmessageicon.cpp:74
namespace f4m_140142620 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern __declspec(thread) int etMemContextS;
extern unsigned char DAT_1436cdee8[];
extern unsigned char DAT_1436ced70[];
void* BSFixedString_op_shift_left(void*, void*);
void* BSFixedString_QString(void*);
Object* RTDynamicCast(void*, int, void*, void*, int);

void BGSMessageIcon_CopyComponent(Object2* apArg1, void* apArg2)
{
    Object* result = (Object*)(RTDynamicCast(apArg2, 0, DAT_1436cdee8, DAT_1436ced70, 0));
    if (result != 0)
    {
        void* result2 = BSFixedString_QString(&result->m10);
        int value3 = etMemContextS;
        etMemContextS = 0x62;
        BSFixedString_op_shift_left(&apArg1->m10, result2);
        etMemContextS = value3;
    }
}
}   // namespace f4m_140142620

// @f4 0x140142700
// <lambda_4e7ab1e1ec0919d05ea53a98e312ce8b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140142710 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4e7ab1e1_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140142710

// @f4 0x140142780
// <lambda_78b26265a4816fb6e2e79014b58b19a6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140142790 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_78b26265_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140142790

// @f4 0x140142810
// <lambda_4555c93c31c985487f31f0c07357fee9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140142820 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_4555c93c_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140142820

// @f4 0x140142830
// <lambda_4555c93c31c985487f31f0c07357fee9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140142840 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_4555c93c(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140142840

// @f4 0x140142860
// <lambda_ae903c19f42f50a7d2aab32e464f3ec5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140142870 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ae903c19_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140142870

// @f4 0x1401428b0
// <lambda_ae903c19f42f50a7d2aab32e464f3ec5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401428c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ae903c19(ManagedObject* const& object)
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
}   // namespace f4m_1401428c0

// @f4 0x140142910
// BGSMessageIcon::`scalar deleting destructor'
namespace f4m_140142920 {
// The class vtables and the memory manager's one-time-init state.
// src: RTTI (??_7BGSMessageIcon@@6B@, ??_7BaseFormComponent@@6B@)
extern "C" uint8_t DAT_142c58338[];
extern "C" uint8_t DAT_142c4bf38[];

// src: reasoned name
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

// Releases the embedded texture and brings the memory manager up.
// src: reasoned name
extern "C" void TESTexture_dtor(void* texture) throw();
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state) throw();

// The texture record embedded at offset 8; its fourth virtual (slot 3) is the
// release hook the destructor runs first.  src: reasoned name
struct TextureRef
{
    virtual void T0();
    virtual void T1();
    virtual void T2();
    virtual void Unload();
};

// A message icon: a vtable slot followed by the embedded texture.
// src: reasoned name
struct Owner
{
    void* m_pVtable;        // 0x00
    TextureRef m_texture;   // 0x08
};

// src: reasoned name — destroys the message icon and frees it when requested.
void* BGSMessageIcon_scalar_deleting_destructor(Owner* self, unsigned int flags)
{
    self->m_pVtable = DAT_142c58338;
    self->m_texture.Unload();
    TESTexture_dtor(&self->m_texture);
    self->m_pVtable = DAT_142c4bf38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(self, false);
    }

    return self;
}
}   // namespace f4m_140142920

// @f4 0x1429aae00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429aae10 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429aae10

// @f4 0x1429aae10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429aae20 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429aae20

// @f4 0x142b573a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b573b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b573b0

// @f4 0x142b573b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b573c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b573c0
