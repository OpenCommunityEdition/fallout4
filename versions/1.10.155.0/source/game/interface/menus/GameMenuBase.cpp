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

// @f4 0x140b328f0
// GameMenuBase::TransferCachedShaderFXQuadsForRenderer   gamemenubase.cpp:33
namespace f4m_140b32900 {
// A lock taken and released through the two routines.
struct ItemLock {
    void BSReadWriteLock_LockForRead() throw();
    void BSReadWriteLock_UnlockRead() throw();
};

// Holds a lock for the length of a scope.
struct ItemLockGuard {
    ItemLockGuard(ItemLock& target) throw() : lock(&target) { lock->BSReadWriteLock_LockForRead(); }
    ~ItemLockGuard() throw()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    ItemLock* lock;
};

struct ItemList;
struct ItemFilter;

struct Container {
    void Interface3D_Renderer_TransferCachedShaderFXQuadsForRenderer(ItemList* items, ItemFilter* filter) throw();
};

struct ContainerSource {
    Container* Interface3D_Renderer_GetByName() throw();
};

// The barter menu.  src: RTTI (the class owning this virtual function)
class BarterMenu {
public:
    void GameMenuBase_TransferCachedShaderFXQuadsForRenderer();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    ContainerSource source;
    uint8_t unk49;
    uint16_t unk4A;
    uint32_t unk4C;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t items;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t filter;
    uint64_t unkB8;
    uint64_t unkC0;
    ItemLock itemLock;
};

// Refreshes the menu's item list from its container, when there is one, while holding the item lock.
void BarterMenu::GameMenuBase_TransferCachedShaderFXQuadsForRenderer()
{
    Container* container = source.Interface3D_Renderer_GetByName();
    if (container) {
        ItemLockGuard guard(itemLock);
        container->Interface3D_Renderer_TransferCachedShaderFXQuadsForRenderer(reinterpret_cast<ItemList*>(&items), reinterpret_cast<ItemFilter*>(&filter));
    }
}
}   // namespace f4m_140b32900

// @f4 0x140b32960
// GameMenuBase::SetViewportRect   gamemenubase.cpp:154
namespace f4m_140b32970 {
class Movie;
template <class T> struct NiRect;

namespace Interface3D {
class Renderer;
}

Interface3D::Renderer* Interface3D_Renderer_GetByName(const BSFixedString* name);
void Interface3D_Renderer_SetViewport(Interface3D::Renderer* renderer, Movie* movie, const NiRect<float>& rect);

// The base of the game's menus: its movie at 0x40, its custom renderer's name at 0x48, flags at 0x58 (0x8000: custom rendering).  src: modding community (CommonLibF4 IMenu)
class GameMenuBase {
public:
    void SetViewportRect(const NiRect<float>& rect);

    char unk00[0x40];
    Movie* uiMovie;
    BSFixedString customRendererName;
    char unk50[0x8];
    uint32_t menuFlags;
};

// Passes the menu's viewport to its custom 3D renderer, for menus that render through one.  src: modding community (F4SE 0.6.23)
void GameMenuBase::SetViewportRect(const NiRect<float>& rect)
{
    if (uiMovie && (menuFlags & 0x8000) > 0) {
        Interface3D::Renderer* renderer = Interface3D_Renderer_GetByName(&customRendererName);
        if (renderer) {
            Interface3D_Renderer_SetViewport(renderer, uiMovie, rect);
        }
    }
}
}   // namespace f4m_140b32970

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

// @f4 0x140b32b70
// GameMenuBase::OnAddedToMenuStack   gamemenubase.cpp:220
namespace f4m_140b32b80 {
class GameMenuBase;

void IMenu_OnAddedToMenuStack(GameMenuBase* menu);
void SendHUDMessage_PushHudMode(BSFixedString* hudMode);

// An optional value: the value, then whether it is set.  src: modding community (F4SE BSTOptional)
template <class T>
struct BSTOptional {
    T value;
    bool hasValue;
};

// The base of the game's menus: the HUD mode it asks for at 0xd0.  src: modding community (F4SE GameMenuBase)
class GameMenuBase {
public:
    void OnAddedToMenuStack();

    char unk00[0xd0];
    BSTOptional<BSFixedString> menuHUDMode;
};

// Runs the menu's own handling, then switches the HUD to the menu's HUD mode if it has one.  src: modding community (F4SE 0.6.23)
void GameMenuBase::OnAddedToMenuStack()
{
    IMenu_OnAddedToMenuStack(this);
    if (menuHUDMode.hasValue) {
        SendHUDMessage_PushHudMode(&menuHUDMode.value);
    }
}
}   // namespace f4m_140b32b80

// @f4 0x140b32bb0
// GameMenuBase::OnRemovedFromMenuStack   gamemenubase.cpp:229
namespace f4m_140b32bc0 {
class GameMenuBase;

void IMenu_OnRemovedFromMenuStack(GameMenuBase* menu);
void SendHUDMessage_PopHudMode(BSFixedString* hudMode);

// An optional value: the value, then whether it is set.  src: modding community (F4SE BSTOptional)
template <class T>
struct BSTOptional {
    T value;
    bool hasValue;
};

// The base of the game's menus: the HUD mode it asks for at 0xd0.  src: modding community (F4SE GameMenuBase)
class GameMenuBase {
public:
    void OnRemovedFromMenuStack();

    char unk00[0xd0];
    BSTOptional<BSFixedString> menuHUDMode;
};

// Runs the menu's own handling, then takes the menu's HUD mode off the HUD if it has one.  src: modding community (F4SE 0.6.23)
void GameMenuBase::OnRemovedFromMenuStack()
{
    IMenu_OnRemovedFromMenuStack(this);
    if (menuHUDMode.hasValue) {
        SendHUDMessage_PopHudMode(&menuHUDMode.value);
    }
}
}   // namespace f4m_140b32bc0

// @f4 0x140b32cc0
// BSTArray<BSGFxShaderFXTarget *,BSTArrayHeapAllocator>::BSTArray<BSGFxShaderFXTarget *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b32cd0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b32cd0

// @f4 0x140b32d50
// BSTArray<BSGFxShaderFXTarget *,BSTArrayHeapAllocator>::~BSTArray<BSGFxShaderFXTarget *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b32d60 {
struct BSGFxShaderFXTarget;  // BSGFxShaderFXTarget
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator>
struct BSGFxShaderFXTargetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSGFxShaderFXTargetPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140b32d60

// @f4 0x140b32da0
// BSTOptional<HUDModeType>::~BSTOptional<HUDModeType>   bstoptional.h:178
namespace f4m_140b32db0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTOptional_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140b32db0

// @f4 0x140b32de0
// std::unique_ptr<ButtonHintBar,std::default_delete<ButtonHintBar> >::operator=   memory:1381
namespace f4m_140b32df0 {
struct _140b32df0_Base {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct _140b32df0_Ptr {
    _140b32df0_Base* p;

    // src: reasoned name
    _140b32df0_Ptr* __fastcall MoveAssign(_140b32df0_Ptr* rhs);
};

_140b32df0_Ptr* __fastcall _140b32df0_Ptr::MoveAssign(_140b32df0_Ptr* rhs) {
    if (this != rhs) {
        _140b32df0_Base* np = rhs->p;
        rhs->p = 0;
        _140b32df0_Base* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}
}   // namespace f4m_140b32df0

// @f4 0x140b32e30
// HUDModeType::operator=   hudmodes.h:34
namespace f4m_140b32e40 {
void BSFixedString_op_assign(void*, void*);

void* HUDModeType_op_assign(void* apArg1, void* apArg2)
{
    if (apArg1 != apArg2)
    {
        BSFixedString_op_assign(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_140b32e40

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

// @f4 0x140b32f10
// BSTArray<BSGFxShaderFXTarget *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b32f20 {
struct BSGFxShaderFXTarget;  // BSGFxShaderFXTarget

// BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator>
struct BSGFxShaderFXTargetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSGFxShaderFXTargetPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b32f20

// @f4 0x140b32f40
// BSTOptional<HUDModeType>::ClearValue   bstoptional.h:187
namespace f4m_140b32f50 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTOptional_ClearValue(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140b32f50

// @f4 0x140b32f60
// BSTOptional<HUDModeType>::Create   bstoptional.h:348
namespace f4m_140b32f70 {
extern "C" {
    void BSFixedString_ctor(void* param);
}

void BSTOptional_Create(void* param) {
    if (param != nullptr) {
        BSFixedString_ctor(param);
    }
    ((uint8_t*)param)[8] = 1;
}
}   // namespace f4m_140b32f70

// @f4 0x140b32fa0
// BSTOptional<HUDModeType>::DestructValue   bstoptional.h:368
namespace f4m_140b32fb0 {
// An object with a byte flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    uint8_t flag;

    void BSTOptional_DestructValue();
};

void BSFixedString_dtor(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::BSTOptional_DestructValue()
{
    BSFixedString_dtor(this);
    flag = 0;
}
}   // namespace f4m_140b32fb0

// @f4 0x140b33050
// BSTOptional<HUDModeType>::SetValue   bstoptional.h:242
namespace f4m_140b33060 {
void BSFixedString_ctor();
void BSFixedString_op_assign();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTOptional_SetValue(char* arg0, char* arg1)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x8));
    if (value1 != 0) {
        if (arg0 != arg1) {
            BSFixedString_op_assign();
        }
        return;
    }
    BSFixedString_ctor();
    *reinterpret_cast<uint8_t*>((arg0 + 0x8)) = 1;
}
}   // namespace f4m_140b33060

// @f4 0x140b33120
// std::unique_ptr<ButtonHintBar,std::default_delete<ButtonHintBar> >::reset   memory:1432
namespace f4m_140b33130 {
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void std_unique_ptr_reset(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}
}   // namespace f4m_140b33130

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
