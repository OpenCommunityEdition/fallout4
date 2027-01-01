#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x140b32590
// GameMenuBase::~GameMenuBase   gamemenubase.cpp:28
namespace f4m_140b325a0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t DAT_142d1ce98[];
extern uint8_t DAT_142d1cf48[];
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);
extern void BSTAlignedHeapArrayAllocatorBase_Deallocate(uint64_t);
extern void BSTAlignedHeapArrayAllocatorBase_dtor(uint64_t);
extern void BSFixedString_dtor(uint64_t);
extern void IMenu_dtor(uint64_t);

void GameMenuBase_dtor(uint64_t *argument1)
{
  uint64_t *value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142d1ce98);
  argument1[2] = reinterpret_cast<uint64_t>(DAT_142d1cf48);
  if (*(char *)(argument1 + 0x1b) != '\0') {
    BSFixedString_dtor((uint64_t)(argument1 + 0x1a));
    *(uint8_t *)(argument1 + 0x1b) = 0;
  }
  if (argument1[0x16] != 0) {
    BSTAlignedHeapArrayAllocatorBase_Deallocate((uint64_t)(argument1 + 0x16));
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x18));
  BSTAlignedHeapArrayAllocatorBase_dtor((uint64_t)(argument1 + 0x16));
  if (argument1[0x13] != 0) {
    BSTAlignedHeapArrayAllocatorBase_Deallocate((uint64_t)(argument1 + 0x13));
    *(uint32_t *)(argument1 + 0x15) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x15));
  BSTAlignedHeapArrayAllocatorBase_dtor((uint64_t)(argument1 + 0x13));
  value1 = (uint64_t *)argument1[0x12];
  if (value1 != (uint64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
  }
  value1 = (uint64_t *)argument1[0x11];
  if (value1 != (uint64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
  }
  if (argument1[0xe] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1 + 0xe));
    *(uint32_t *)(argument1 + 0x10) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x10));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1 + 0xe));
  IMenu_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140b325a0

// @f4 0x140b326c0
// GameMenuBase::SetUpButtonBar   gamemenubase.cpp:175
namespace f4m_140b326d0 {
// addr: 0x140b326d0
// src: reasoned from disassembly; PC_PDB_2019 0x140b326d0 (GameMenuBase::SetUpButtonBar)

class BSGFxShaderFXTarget;
class ButtonHintBar;

// BSGFxObject::make_unique_ptr<ButtonHintBar, BSGFxShaderFXTarget, char const*>
void BSGFxObject_make_unique_ptr(ButtonHintBar*& arResult, BSGFxShaderFXTarget& arParent, const char*& arPath);
// BSGFxShaderFXTarget::CreateAndSetFiltersToHUD
void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(ButtonHintBar* apTarget, int aeColorType, float afScale);
// ButtonHintBar::SetIsTopButtonBar
void ButtonHintBar_SetIsTopButtonBar(ButtonHintBar* apBar, bool abTop);

extern float DAT_142c48d60;

struct ShaderFXArray_140b326d0 {
    BSGFxShaderFXTarget** data;
    uint32_t capacity;
    uint32_t pad0C;
    BSTArrayBase base;
};

struct GameMenuBase_140b326d0 {
    char pad00[0x58];
    uint32_t uiMenuFlags;
    char pad5C[0x14];
    ShaderFXArray_140b326d0 ShaderFXObjects;
    void* spFilterHolder;
    ButtonHintBar* spButtonBar;
};

// IMenu::IsMenuDisplayEnabled
bool IMenu_IsMenuDisplayEnabled(const GameMenuBase_140b326d0* apMenu);

void GameMenuBase_SetUpButtonBar(GameMenuBase_140b326d0* self, BSGFxShaderFXTarget& arParentObject, const char* apButtonBarPath, int aeColorType)
{
    self->uiMenuFlags |= 0x40000;
    BSGFxObject_make_unique_ptr(self->spButtonBar, arParentObject, apButtonBarPath);
    if (aeColorType != 0) {
        BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(self->spButtonBar, aeColorType, DAT_142c48d60);
    }
    BSGFxShaderFXTarget* target = reinterpret_cast<BSGFxShaderFXTarget*>(self->spButtonBar);
    ShaderFXArray_140b326d0* arr = &self->ShaderFXObjects;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(arr));
    uint32_t index = arr->base.AddUninitialized(functor, arr->capacity, 8);
    if (index != 0xffffffff) {
        BSGFxShaderFXTarget** slot = &arr->data[index];
        if (slot != NULL) {
            *slot = target;
        }
    }
    if (self->spButtonBar != NULL) {
        ButtonHintBar_SetIsTopButtonBar(self->spButtonBar, (self->uiMenuFlags & 0x80000) > 0 && (self->uiMenuFlags & 0x40) > 0 && IMenu_IsMenuDisplayEnabled(self));
    }
}
}   // namespace f4m_140b326d0

// @f4 0x140b327b0
// GameMenuBase::SetMenuHUDMode   gamemenubase.cpp:187
namespace f4m_140b327c0 {
extern "C" void BSFixedString_op_assign(void* self, void* other);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void SendHUDMessage_PushHudMode(void* self);

struct Cls_140b327c0 {
    uint8_t unk00[0x58];
    uint8_t flags58;
    uint8_t unk59[0x77];
    uint8_t unkD0[8];
    uint8_t initialized;
};

extern "C" void GameMenuBase_SetMenuHUDMode(Cls_140b327c0* self, void* other)
{
    uint8_t* sub = self->unkD0;
    if (sub[8] != 0) {
        if (sub != other) {
            BSFixedString_op_assign(sub, other);
        }
    } else {
        BSFixedString_ctor(sub);
        sub[8] = 1;
    }
    if ((self->flags58 & 0x40) <= 0) {
        return;
    }
    SendHUDMessage_PushHudMode(sub);
}
}   // namespace f4m_140b327c0

// @f4 0x140b32810
// GameMenuBase::ClearMenuHUDMode   gamemenubase.cpp:197
namespace f4m_140b32820 {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t SendHUDMessage_PopHudMode(uint64_t);

void GameMenuBase_ClearMenuHUDMode(uint64_t arg1)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1 + 0xd8);
    if (!(value61 == 0)) {
        const uint8_t value181 = *reinterpret_cast<const uint8_t*>(arg1 + 0x58);
        if (!((value181 & 0x40) <= 0)) {
            SendHUDMessage_PopHudMode((arg1 + 0xd0));
        }
    }
    const uint8_t value361 = *reinterpret_cast<const uint8_t*>(arg1 + 0xd8);
    if (!(value361 == 0)) {
        BSFixedString_dtor(arg1 + 0xd0);
        *reinterpret_cast<uint8_t*>(arg1 + 0xd8) = 0;
    }
}
}   // namespace f4m_140b32820

// @f4 0x140b329b0
// GameMenuBase::AppendShaderFXInfos   gamemenubase.cpp:164
namespace f4m_140b329c0 {
// src: PC_PDB_2019 0x140b329c0
// Game/Interface/Menus/GameMenuBase.cpp
//
// Walks the menu's shader FX objects and appends each one's colour and
// background FX info to the two given arrays.

struct UIShaderFXInfo;

template <uint32_t N>
struct BSTAlignedHeapArrayAllocator
{
    class Allocator
    {
    public:
        void* data;         // 0x00
        uint32_t capacity;  // 0x08
    };
};

class BSGFxShaderFXTarget;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }
    T* begin() const { return empty() ? 0 : (T*)data; }
    T* end() const { return empty() ? 0 : (T*)data + size; }
};

typedef BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> ShaderFXInfoArray;

class BSGFxShaderFXTarget
{
public:
    virtual void Unk00();  // 0x00
    virtual void AppendShaderFXInfos(ShaderFXInfoArray* apColorFXInfos, ShaderFXInfoArray* apBackgroundFXInfos);  // 0x08
};

class IMenu
{
public:
    virtual void Unk00();

    uint8_t unk08[0x68];  // 0x08
};

class GameMenuBase : public IMenu
{
public:
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjectsA;  // 0x70

private:
    virtual void AppendShaderFXInfos(ShaderFXInfoArray& arColorFXInfosA, ShaderFXInfoArray& arBackgroundFXInfosA) const;
};

void GameMenuBase::AppendShaderFXInfos(ShaderFXInfoArray& arColorFXInfosA, ShaderFXInfoArray& arBackgroundFXInfosA) const
{
    if (ShaderFXObjectsA.size > 0)
    {
        BSGFxShaderFXTarget** pBegin = ShaderFXObjectsA.begin();
        BSGFxShaderFXTarget** pEnd = ShaderFXObjectsA.end();
        for (; pBegin != pEnd; ++pBegin)
            (*pBegin)->AppendShaderFXInfos(&arColorFXInfosA, &arBackgroundFXInfosA);
    }
}
}   // namespace f4m_140b329c0

// @f4 0x140b32a40
// GameMenuBase::SetIsTopButtonBar   gamemenubase.cpp:206
namespace f4m_140b32a50 {
extern "C" void IMenu_UpdateFlag(void* self, uint32_t flags, uint8_t arg);
extern "C" bool IMenu_IsMenuDisplayEnabled(void* self);
extern "C" void ButtonHintBar_SetIsTopButtonBar(void* self, bool flag);

struct Cls_140b32a50 {
    uint8_t unk00[0x58];
    uint32_t unk58;
    uint8_t unk5c[0x34];
    void* unk90;
};

extern "C" void GameMenuBase_SetIsTopButtonBar(Cls_140b32a50* self, uint8_t arg)
{
    IMenu_UpdateFlag(self, 0x80000U, arg);
    if (self->unk90 == nullptr) {
        return;
    }
    uint32_t eax = self->unk58;
    if ((eax & 0x80000U) > 0 && (eax & 0x40U) > 0 && IMenu_IsMenuDisplayEnabled(self)) {
        ButtonHintBar_SetIsTopButtonBar(self->unk90, true);
        return;
    }
    ButtonHintBar_SetIsTopButtonBar(self->unk90, false);
}
}   // namespace f4m_140b32a50

// @f4 0x140b32ab0
// GameMenuBase::OnMenuDisplayStateChanged   gamemenubase.cpp:238
namespace f4m_140b32ac0 {
class ButtonHintBar;
class GameMenuBase;

bool IMenu_IsMenuDisplayEnabled(GameMenuBase* menu);
void ButtonHintBar_SetIsTopButtonBar(ButtonHintBar* bar, bool visible);

// The base of the game's menus: flags at 0x58, its button hint bar at 0x90.  src: modding community (F4SE GameMenuBase)
class GameMenuBase {
public:
    void OnMenuDisplayStateChanged();

    char unk00[0x58];
    uint32_t menuFlags;
    char unk5C[0x34];
    ButtonHintBar* buttonHintBar;
};

// Shows the button hint bar while the menu is shown with button hints, and hides it otherwise.  src: modding community (F4SE 0.6.23)
void GameMenuBase::OnMenuDisplayStateChanged()
{
    if (buttonHintBar) {
        ButtonHintBar_SetIsTopButtonBar(buttonHintBar, (menuFlags & 0x80000) > 0 && (menuFlags & 0x40) > 0 && IMenu_IsMenuDisplayEnabled(this));
    }
}
}   // namespace f4m_140b32ac0

// @f4 0x140b32b10
// GameMenuBase::UpdateButtonBarVisibility   gamemenubase.cpp:212
namespace f4m_140b32b20 {
struct Object {
    uint8_t unknown000[0x58];
    uint32_t flags;
    uint8_t unknown05c[0x34];
    void* target;
};

uint8_t IMenu_IsMenuDisplayEnabled();
void ButtonHintBar_SetIsTopButtonBar(void* target, uint8_t value);

void GameMenuBase_UpdateButtonBarVisibility(Object* object)
{
    if (object->target == NULL)
        return;

    uint32_t flags = object->flags;
    if ((flags & 0x80000) > 0 && (flags & 0x40) > 0 && IMenu_IsMenuDisplayEnabled())
        ButtonHintBar_SetIsTopButtonBar(object->target, 1);
    else
        ButtonHintBar_SetIsTopButtonBar(object->target, 0);
}
}   // namespace f4m_140b32b20

// @f4 0x140b32ed0
// GameMenuBase::`scalar deleting destructor'
namespace f4m_140b32ee0 {
extern "C" void GameMenuBase_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *GameMenuBase_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::GameMenuBase_scalar_deleting_destructor(unsigned int flag)
{
    GameMenuBase_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140b32ee0

// @f4 0x142a83de0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142a83df0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a83df0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a83df0
