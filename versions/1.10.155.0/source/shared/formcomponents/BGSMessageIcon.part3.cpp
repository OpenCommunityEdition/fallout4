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
