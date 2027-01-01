#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>

// @f4 0x140a06b50
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a06b60 {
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
}   // namespace f4m_140a06b60

// @f4 0x140a06ba0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a06bb0 {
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
}   // namespace f4m_140a06bb0

// @f4 0x140a06fa0
// HUDActiveEffectsDisplay::UpdateDisplayObject   hudactiveeffectsdisplay.cpp:114
namespace f4m_140a06fb0 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
  BSScrapArrayAllocator() throw() : scrapHeap(0), data(0), capacity(0) {}
  ScrapHeap* scrapHeap;
  void* data;
  unsigned capacity;
};
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator*) throw();
extern void BSTArrayBase_ctor(BSTArrayBase*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() { BSTArrayBase_ctor(this); }
  ~BSScrapArray() throw() {
    if (this->data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T& operator[](unsigned i) throw() { return static_cast<T*>(data)[i]; }
};

struct ActiveEffectIcon {
  unsigned uiFrame;
  int eColor;
};
enum EffectIconColor {};

struct PlayerActiveEffectIcons {
  PlayerActiveEffectIcons(const PlayerActiveEffectIcons&) throw();
  bool HasIcons() const throw();
  void GetIconArray(BSScrapArray<ActiveEffectIcon>& arOutArray) const throw();
  char iconData[0x20];
};

template <class T> struct BSTOptional {
  BSTOptional(const BSTOptional& o) throw() : engaged(false) {
    if (o.engaged) {
      new (storage) T(*reinterpret_cast<const T*>(o.storage));
      engaged = true;
    }
  }
  T* operator->() throw() { return reinterpret_cast<T*>(storage); }
  __declspec(align(8)) char storage[sizeof(T)];
  bool engaged;
};

template <class T> struct BSTValueEventSinkData {
  BSTOptional<T> value;
  bool changed;
};

template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink() throw() {}
};
struct PlayerActiveEffectIconsEvent;
template <class E> class BSTValueEventSink : public BSTEventSink<E> {
public:
  __forceinline BSTValueEventSinkData<PlayerActiveEffectIcons> ConsumeData() throw() {
    BSAutoLock<BSSpinLock> locker(lock);
    BSTValueEventSinkData<PlayerActiveEffectIcons> copy(data);
    data.changed = false;
    return copy;
  }
  BSTValueEventSinkData<PlayerActiveEffectIcons> data;
  BSSpinLock lock;
};

class BSGFxObject {
public:
  char value[0x30];
  void SetMemberUInt(const char* apMemberName, unsigned int aValue) throw();
  void SetMemberBool(const char* apMemberName, bool aValue) throw();
};
class BSGFxDisplayObject : public BSGFxObject {
public:
  virtual ~BSGFxDisplayObject();
  char displayState[16];
};
class BSGFxShaderFXTarget : public BSGFxDisplayObject {
public:
  char shaderState[0xb0 - 0x48];
};
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
  virtual void UpdateDisplayObject() throw();
  void SetWidgetDisplayEnabled(bool aEnabled) throw();
  char componentState[0xf8 - 0xb0];
};
class PowerArmorGeometry {
public:
  bool GetPowerArmorShouldBeVisible() const throw();
};
extern PowerArmorGeometry* DAT_145a601b0;

template <class T> struct UniquePtr {
  T* ptr;
  T* get() const throw() { return ptr; }
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T& operator[](unsigned i) throw() { return static_cast<T*>(data)[i]; }
};

class HUDActiveEffectsDisplay : public HUDComponentBase {
public:
  BSTValueEventSink<PlayerActiveEffectIconsEvent> CurrentActiveEffectIcons;
  BSGFxShaderFXTarget ClipHolderInternal_mc;
  BSTArray<UniquePtr<BSGFxShaderFXTarget> > ActiveEffectClipsA;
  const char* ClipFlashClass;
  const unsigned int MaxNumClips;
  const float ClipHeight;
  const float ClipSpacer;
  bool bInPowerArmorMode;

private:
  virtual void UpdateDisplayObject() throw();
  void SetIconColor(BSGFxShaderFXTarget& arClip, EffectIconColor eColor) throw();
};

// src: PC_PDB_2019 0x140a06fb0
void HUDActiveEffectsDisplay::UpdateDisplayObject()
{
  HUDComponentBase::UpdateDisplayObject();
  BSTValueEventSinkData<PlayerActiveEffectIcons> sinkCopy(CurrentActiveEffectIcons.ConsumeData());
  if (sinkCopy.changed) {
    bool bhasIcons = sinkCopy.value.engaged && sinkCopy.value->HasIcons();
    SetWidgetDisplayEnabled(bhasIcons);
    BSScrapArray<ActiveEffectIcon> effectIconsA;
    if (bhasIcons)
      sinkCopy.value->GetIconArray(effectIconsA);
    for (unsigned int i = 0; i < ActiveEffectClipsA.size; ++i) {
      BSGFxShaderFXTarget* pclip = ActiveEffectClipsA[i].get();
      if (i < effectIconsA.size) {
        ActiveEffectIcon& icon = effectIconsA[effectIconsA.size - i - 1];
        pclip->SetMemberUInt("IconFrame", icon.uiFrame);
        SetIconColor(*pclip, (EffectIconColor)icon.eColor);
      } else {
        pclip->SetMemberUInt("IconFrame", 1);
      }
    }
  }
  bool bvisible = DAT_145a601b0->GetPowerArmorShouldBeVisible();
  if (bInPowerArmorMode != bvisible) {
    bInPowerArmorMode = bvisible;
    SetMemberBool("bInPowerArmorMode", bvisible);
  }
}
}   // namespace f4m_140a06fb0

// @f4 0x140a07180
// HUDActiveEffectsDisplay::SetColor   hudactiveeffectsdisplay.cpp:71
namespace f4m_140a07190 {
// Does nothing (an empty override or callback).
void HUDActiveEffectsDisplay_SetColor()
{
}
}   // namespace f4m_140a07190

// @f4 0x140a07190
// HUDActiveEffectsDisplay::SetIconColor   hudactiveeffectsdisplay.cpp:80
namespace f4m_140a071a0 {
enum EffectIconColor
{
    EFFECT_ICON_COLOR_DEFAULT = 0,
    EFFECT_ICON_COLOR_POSITIVE = 1,
    EFFECT_ICON_COLOR_NEGATIVE = 2,
    EFFECT_ICON_COLOR_WARNING = 3
};

enum HUDColorTypes
{
    HUD_COLOR_TYPE_STANDARD = 2,
    HUD_COLOR_TYPE_WARNING = 5
};

class BSGFxShaderFXTarget
{
public:
    void CreateAndSetFiltersToHUD(HUDColorTypes aType, float afBrightness);
    void CreateAndSetFiltersToColor(unsigned int auiR, unsigned int auiG, unsigned int auiB, float afBrightness);
};

class HUDActiveEffectsDisplay
{
private:
    void SetIconColor(BSGFxShaderFXTarget& arClip, EffectIconColor eColor);
};

extern unsigned int DAT_143805f80;
extern unsigned int DAT_143805f98;
extern unsigned int DAT_143805fb0;
extern unsigned int DAT_143806010;
extern unsigned int DAT_143806028;
extern unsigned int DAT_143806040;

// src: PC_PDB_2019 0x140a071a0
void HUDActiveEffectsDisplay::SetIconColor(BSGFxShaderFXTarget& arClip, EffectIconColor eColor)
{
    switch (eColor)
    {
    case EFFECT_ICON_COLOR_DEFAULT:
        arClip.CreateAndSetFiltersToHUD(HUD_COLOR_TYPE_STANDARD, 1.0f);
        break;
    case EFFECT_ICON_COLOR_POSITIVE:
        arClip.CreateAndSetFiltersToColor(DAT_143805f80, DAT_143805f98, DAT_143805fb0, 1.0f);
        break;
    case EFFECT_ICON_COLOR_NEGATIVE:
        arClip.CreateAndSetFiltersToColor(DAT_143806010, DAT_143806028, DAT_143806040, 1.0f);
        break;
    case EFFECT_ICON_COLOR_WARNING:
        arClip.CreateAndSetFiltersToHUD(HUD_COLOR_TYPE_WARNING, 1.0f);
        break;
    default:
        break;
    }
}
}   // namespace f4m_140a071a0

// @f4 0x140a07250
// <lambda_1c79e480cb23d4f1bb9a7ebb85cfab50>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a07260 {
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

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_1c79e480_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a07260

// @f4 0x140a072d0
// <lambda_72808d3de5362443cac5e33af510667e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a072e0 {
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

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_72808d3d_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a072e0

// @f4 0x140a07360
// <lambda_245eefe28b094b89967f98722df1668a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a07370 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_245eefe2_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a07370

// @f4 0x140a073b0
// <lambda_245eefe28b094b89967f98722df1668a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a073c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_245eefe2(ManagedObject* const& object)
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
}   // namespace f4m_140a073c0

// @f4 0x140a07430
// <lambda_da5c692c3d20d650f6a9575ae95dec8f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a07440 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_da5c692c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a07440

// @f4 0x140a07450
// <lambda_da5c692c3d20d650f6a9575ae95dec8f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a07460 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_da5c692c(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a07460

// @f4 0x140a08020
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MemberValue,Scaleform::AllocatorGH_CPP<Scaleform::GFx::MemberValue,2>,Scaleform::ArrayDefaultPolicy> >::~ArrayBase<Scaleform::ArrayData<Scalef
namespace f4m_140a08030 {
void Scaleform_ConstructorCPP_DestructArray(void* first, void* second);

struct ObjectData
{
    void* unknown000;
    void* unknown008;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* entry);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_dtor(ObjectData* object)
{
    Scaleform_ConstructorCPP_DestructArray(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        Scaleform_Memory_pGlobalHeap->unknown060(entry);
}
}   // namespace f4m_140a08030

// @f4 0x140a08060
// Scaleform::ArrayCPP<Scaleform::GFx::MemberValue,2,Scaleform::ArrayDefaultPolicy>::~ArrayCPP<Scaleform::GFx::MemberValue,2,Scaleform::ArrayDefaultPolicy>
namespace f4m_140a08070 {
// src: reasoned name (Scaleform::MemoryHeap, seen through the global heap pointer). Free is vtable slot 12; the
// slots before it are not modelled.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Free(void* block);
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap (reasoned name)

// src: reasoned name (Scaleform::ArrayDataBase): the block of items and how many there are.
struct ScaleformArrayData {
    void* data;     // 00
    uint64_t size;  // 08
};

void Scaleform_ConstructorCPP_DestructArray(void* items, uint64_t count);  // destroys count items

// src: reasoned name (Scaleform::ArrayDataBase<T>::~ArrayDataBase, one instance of the template, written out as a
// free function). Destroys the items, then frees the block to the global heap when there is one.
void Scaleform_ArrayCPP_dtor(ScaleformArrayData* array)
{
    Scaleform_ConstructorCPP_DestructArray(array->data, array->size);
    if (array->data) {
        Scaleform_Memory_pGlobalHeap->Free(array->data);
    }
}
}   // namespace f4m_140a08070

// @f4 0x140a080a0
// Scaleform::ArrayData<Scaleform::GFx::MemberValue,Scaleform::AllocatorGH_CPP<Scaleform::GFx::MemberValue,2>,Scaleform::ArrayDefaultPolicy>::~ArrayData<Scaleform::GFx::MemberValue,Scaleform::AllocatorGH
namespace f4m_140a080b0 {
// src: reasoned name (Scaleform::MemoryHeap, seen through the global heap pointer). Free is vtable slot 12; the
// slots before it are not modelled.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Free(void* block);
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap (reasoned name)

// src: reasoned name (Scaleform::ArrayDataBase): the block of items and how many there are.
struct ScaleformArrayData {
    void* data;     // 00
    uint64_t size;  // 08
};

void Scaleform_ConstructorCPP_DestructArray(void* items, uint64_t count);  // destroys count items

// src: reasoned name (Scaleform::ArrayDataBase<T>::~ArrayDataBase, one instance of the template, written out as a
// free function). Destroys the items, then frees the block to the global heap when there is one.
void Scaleform_ArrayData_dtor(ScaleformArrayData* array)
{
    Scaleform_ConstructorCPP_DestructArray(array->data, array->size);
    if (array->data) {
        Scaleform_Memory_pGlobalHeap->Free(array->data);
    }
}
}   // namespace f4m_140a080b0

// @f4 0x140a080e0
// Scaleform::ArrayDataBase<Scaleform::GFx::MemberValue,Scaleform::AllocatorGH_CPP<Scaleform::GFx::MemberValue,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::GFx::MemberValue,Scaleform::All   sf_array.h:94
namespace f4m_140a080f0 {
// src: reasoned name (Scaleform::MemoryHeap, seen through the global heap pointer). Free is vtable slot 12; the
// slots before it are not modelled.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Free(void* block);
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap (reasoned name)

// src: reasoned name (Scaleform::ArrayDataBase): the block of items and how many there are.
struct ScaleformArrayData {
    void* data;     // 00
    uint64_t size;  // 08
};

void Scaleform_ConstructorCPP_DestructArray(void* items, uint64_t count);  // destroys count items

// src: reasoned name (Scaleform::ArrayDataBase<T>::~ArrayDataBase, one instance of the template, written out as a
// free function). Destroys the items, then frees the block to the global heap when there is one.
void Scaleform_ArrayDataBase_dtor(ScaleformArrayData* array)
{
    Scaleform_ConstructorCPP_DestructArray(array->data, array->size);
    if (array->data) {
        Scaleform_Memory_pGlobalHeap->Free(array->data);
    }
}
}   // namespace f4m_140a080f0

// @f4 0x140a08120
// BSScrapArray<ActiveEffectIcon>::~BSScrapArray<ActiveEffectIcon>
namespace f4m_140a08130 {
struct ActiveEffectIcon;  // ActiveEffectIcon
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<ActiveEffectIcon, BSScrapArrayAllocator>
struct ActiveEffectIconArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void ActiveEffectIconArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140a08130

// @f4 0x140a08510
// BSGFxDisplayObject::DisplayObjectInit::~DisplayObjectInit
namespace f4m_140a08520 {
struct Node_140a08520;

void Scaleform_ConstructorCPP_DestructArray(void* owner, void* pending);
void BSFixedStringCS_dtor(void* object);

struct Manager_140a08520
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* object);
};

extern Manager_140a08520* Scaleform_Memory_pGlobalHeap;

struct Node_140a08520
{
    uint8_t unk00[0xe0];
    uint8_t unkE0[0x08];
    uint8_t unkE8[0x10];
    void* unkF8;
    void* unk100;
};

void BSGFxDisplayObject_DisplayObjectInit_dtor(Node_140a08520* node)
{
    Scaleform_ConstructorCPP_DestructArray(node->unkF8, node->unk100);

    if (node->unkF8)
        Scaleform_Memory_pGlobalHeap->unk60(node->unkF8);

    BSFixedStringCS_dtor(node->unkE8);
    BSFixedStringCS_dtor(node->unkE0);
}
}   // namespace f4m_140a08520

// @f4 0x140a08600
// Scaleform::GFx::MemberValue::~MemberValue
namespace f4m_140a08610 {
class SysAllocator
{
public:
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
    virtual void Free(void* apMemory);
};
extern SysAllocator* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{

struct StringNode
{
    void* pData;
    volatile long RefCount;
};

// src: Scaleform GFx 4 SDK (layout)
class String
{
public:
    ~String() throw()
    {
        StringNode* node = (StringNode*)(pData & ~(uintptr_t)3);
        if (_InterlockedDecrement(&node->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(node);
    }

    uintptr_t pData;
};

namespace GFx
{

class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VTC_ManagedBit = 0x40
    };

    class ObjectInterface
    {
    public:
        void Value_ObjectInterface_ObjectRelease(Value* value, void* data) throw();   // ObjectRelease
    };

    Value() throw() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value() throw()
    {
        if (IsManagedValue())
        {
            pObjectInterface->Value_ObjectInterface_ObjectRelease(this, mValue);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return ((uint32_t)Type >> 6) & 1; }

    ObjectInterface* pObjectInterface;  // 0x00
    ValueType Type;                     // 0x08
    void* mValue;                       // 0x10
};

struct MemberValue
{
    String Key;
    Value mValue;

    ~MemberValue() throw();
};

}
}

// src: PC_PDB_2019 0x140a08610
Scaleform::GFx::MemberValue::~MemberValue() throw()
{
}
}   // namespace f4m_140a08610

// @f4 0x140a08660
// Scaleform::GFx::MemberValueSet::~MemberValueSet
namespace f4m_140a08670 {
// src: reasoned name (Scaleform::MemoryHeap, seen through the global heap pointer). Free is vtable slot 12; the
// slots before it are not modelled.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Free(void* block);
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap (reasoned name)

// src: reasoned name (Scaleform::ArrayDataBase): the block of items and how many there are.
struct ScaleformArrayData {
    void* data;     // 00
    uint64_t size;  // 08
};

void Scaleform_ConstructorCPP_DestructArray(void* items, uint64_t count);  // destroys count items

// src: reasoned name (Scaleform::ArrayDataBase<T>::~ArrayDataBase, one instance of the template, written out as a
// free function). Destroys the items, then frees the block to the global heap when there is one.
void GFx_MemberValueSet_dtor(ScaleformArrayData* array)
{
    Scaleform_ConstructorCPP_DestructArray(array->data, array->size);
    if (array->data) {
        Scaleform_Memory_pGlobalHeap->Free(array->data);
    }
}
}   // namespace f4m_140a08670

// @f4 0x140a089f0
// HUDActiveEffectsDisplay::`scalar deleting destructor'
namespace f4m_140a08a00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDActiveEffectsDisplay_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDActiveEffectsDisplay_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDActiveEffectsDisplay_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a08a00

// @f4 0x140a08a50
// Scaleform::GFx::MemberValue::`scalar deleting destructor'
namespace f4m_140a08a60 {
// src: PC_PDB_2019 0x140a08a60
// Scaleform::GFx::MemberValue::`scalar deleting destructor'

namespace Scaleform {

class String;

namespace GFx {

class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    ObjectInterface* pObj;    // +0x00
    unsigned int     flags;   // +0x08
    unsigned int     pad0;    // +0x0c
    void*            handle;  // +0x10
};

// The string node whose low pointer bits tag the value.
struct StringNode
{
    unsigned __int64 pad00;    // +0x00
    long             RefCount; // +0x08
};

class MemberValue
{
public:
    Scaleform::String* Key;       // +0x00
    Scaleform::GFx::Value mValue; // +0x08
};

} // namespace GFx
} // namespace Scaleform

extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void MemoryManager_Deallocate(char* mgr, void* p, bool aligned);
extern "C" void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern unsigned int DAT_1438cce00;
extern "C" char DAT_1438cc980[];

// src: PC_PDB_2019 0x140a08a60
void* GFx_MemberValue_scalar_deleting_destructor(void* pthis, unsigned int flags)
{
    char* self = (char*)pthis;
    Scaleform::GFx::Value* val = (Scaleform::GFx::Value*)(self + 8);

    unsigned int tf = val->flags;
    if (((tf >> 6) & 1) ? true : false)
    {
        val->pObj->ObjectRelease(val, val->handle);
        val->pObj = 0;
    }
    val->flags = 0;

    Scaleform::GFx::StringNode* node =
        (Scaleform::GFx::StringNode*)(*(unsigned __int64*)self & ~3ULL);
    if (!_InterlockedDecrement(&node->RefCount))
    {
        // The global allocator's release sits at vtable slot 0x60.
        void** vt = *(void***)Scaleform_Memory_pGlobalHeap;
        ((void (*)(void*, void*))vt[12])(Scaleform_Memory_pGlobalHeap, node);
    }

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, pthis, false);
    }
    return pthis;
}
}   // namespace f4m_140a08a60

// @f4 0x140a08ea0
// Scaleform::ConstructorCPP<Scaleform::GFx::MemberValue>::DestructArray   sf_allocator.h:438
namespace f4m_140a08eb0 {
// addr: 0x140a08eb0
// src: reasoned; PC_PDB_2019 0x140a08eb0 (Scaleform::ConstructorCPP<Scaleform::GFx::MemberValue>::DestructArray, params p, count)
class MemoryHeap_140a08eb0 {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* p) throw();
};
class Value_140a08eb0;
struct ObjectInterface_140a08eb0;
void Value_ObjectInterface_ObjectRelease(ObjectInterface_140a08eb0* self, Value_140a08eb0* val, void* pobj) throw();
class Value_140a08eb0 {
public:
    ObjectInterface_140a08eb0* pObjectInterface;
    unsigned int Type;
    void* pData;
    void* DataAux;
    ~Value_140a08eb0() {
        bool managed = (Type & 0x40) != 0;
        if (managed) {
            Value_ObjectInterface_ObjectRelease(pObjectInterface, this, pData);
            pObjectInterface = 0;
        }
        Type = 0;
    }
};
extern MemoryHeap_140a08eb0* Scaleform_Memory_pGlobalHeap;
struct StringData_140a08eb0 {
    unsigned long long Size;
    long RefCount;
};
struct String_140a08eb0 {
    unsigned long long HeapTypeBits;
    ~String_140a08eb0() {
        StringData_140a08eb0* d = (StringData_140a08eb0*)(HeapTypeBits & ~(unsigned long long)3);
        if (_InterlockedDecrement(&d->RefCount) == 0) Scaleform_Memory_pGlobalHeap->Free(d);
    }
};
struct MemberValue_140a08eb0 {
    String_140a08eb0 Key;
    Value_140a08eb0 Val;
};
void Scaleform_ConstructorCPP_DestructArray(MemberValue_140a08eb0* p, unsigned long long count) {
    p += count - 1;
    for (unsigned long long i = 0; i < count; ++i, --p) p->~MemberValue_140a08eb0();
}
}   // namespace f4m_140a08eb0

// @f4 0x142a77e60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a77e70 {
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
}   // namespace f4m_142a77e70

// @f4 0x142a77e90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a77ea0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a77ea0

// @f4 0x142a77ea0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a77eb0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a77eb0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a77eb0

// @f4 0x142a77ef0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a77f00 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a77f00

// @f4 0x142a77f00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a77f10 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a77f10

// @f4 0x142a77f10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a77f20 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a77f20

// @f4 0x142a77f60
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a77f70 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a77f70

// @f4 0x142a77f70
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a77f80 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a77f80

// @f4 0x142a77f90
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a77fa0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a77fa0

// @f4 0x142a77fb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a77fc0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a77fc0

// @f4 0x142a77fd0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a77fe0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a77fe0

// @f4 0x142a77ff0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a78000 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a60354;
extern float DAT_145a60358;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a60354 = fBS2HkScaleSC_f;
	DAT_145a60358 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a78000

// @f4 0x142a78020
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a78030 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a60344;
extern float DAT_145a60348;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a60344 = fHk2BSScaleSC;
	DAT_145a60348 = fHk2BSScaleSC;
}
}   // namespace f4m_142a78030

// @f4 0x142bc7e30
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc7e40 {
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
void DestroyNiPtrArray_142bc7e40() {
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
}   // namespace f4m_142bc7e40

// @f4 0x142bc7e90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc7ea0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc7ea0

// @f4 0x142bc7ea0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc7eb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc7eb0

// @f4 0x142bc7eb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc7ec0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc7ec0
