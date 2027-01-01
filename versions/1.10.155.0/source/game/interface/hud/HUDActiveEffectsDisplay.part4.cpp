#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>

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
