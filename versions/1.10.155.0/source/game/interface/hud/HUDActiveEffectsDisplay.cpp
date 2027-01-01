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

// @f4 0x140a07480
// BSTArray<std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >,BSTArrayHeapAllocator>::Add<BSGFxShaderFXTarget *>   bstarray.inl:629
namespace f4m_140a07490 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140a07490 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add(PointerArray_140a07490* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140a07490

// @f4 0x140a07650
// Find<BSTEventSink<PlayerActiveEffectIconsEvent> *,ArrayEqualFunctor<BSTEventSink<PlayerActiveEffectIconsEvent> *,BSTEventSink<PlayerActiveEffectIconsEvent> *>,BSTArrayHeapAllocator,BSTEventSink<Player   bstarrayalg.h:197
namespace f4m_140a07660 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_f(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a07660

// @f4 0x140a076a0
// Find<BSTEventSink<PlayerActiveEffectIconsEvent> *,BSTArrayHeapAllocator,BSTEventSink<PlayerActiveEffectIconsEvent> *>   bstarrayalg.h:220
namespace f4m_140a076b0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a076b0

// @f4 0x140a076f0
// Find<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> > *,BSTEventSink<BSTValueRequestEvent<PlayerA   bstarrayalg.h:197
namespace f4m_140a07700 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_3(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a07700

// @f4 0x140a07740
// Find<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> > *>   bstarrayalg.h:220
namespace f4m_140a07750 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_4(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a07750

// @f4 0x140a07790
// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a077a0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a603e0;   // the static object
extern LazyResult* DAT_145a60368;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a60368) {
        DAT_145a60368 = BSTGlobalEvent_EventSource_ctor(&DAT_145a603e0, argument);
    }
}
}   // namespace f4m_140a077a0

// @f4 0x140a077c0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a077d0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60370;   // the static object
extern LazyResult* DAT_145a60360;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a60360) {
        DAT_145a60360 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a60370, argument);
    }
}
}   // namespace f4m_140a077d0

// @f4 0x140a077f0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent> > > >::InitSDM<BSTGlo   bstsingleton.h:111
namespace f4m_140a07800 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a603e0;   // the static object
extern LazyResult* DAT_145a60368;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a60368) {
        DAT_145a60368 = BSTGlobalEvent_EventSource_ctor(&DAT_145a603e0, argument);
    }
}
}   // namespace f4m_140a07800

// @f4 0x140a07820
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerA   bstsingleton.h:111
namespace f4m_140a07830 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60370;   // the static object
extern LazyResult* DAT_145a60360;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a60360) {
        DAT_145a60360 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a60370, argument);
    }
}
}   // namespace f4m_140a07830

// @f4 0x140a07850
// IsInArray<BSTEventSink<PlayerActiveEffectIconsEvent> *,ArrayEqualFunctor<BSTEventSink<PlayerActiveEffectIconsEvent> *,BSTEventSink<PlayerActiveEffectIconsEvent> *>,BSTArrayHeapAllocator,BSTEventSink<P   bstarrayalg.h:305
namespace f4m_140a07860 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_f(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a07860

// @f4 0x140a078b0
// IsInArray<BSTEventSink<PlayerActiveEffectIconsEvent> *,BSTArrayHeapAllocator,BSTEventSink<PlayerActiveEffectIconsEvent> *>   bstarrayalg.h:310
namespace f4m_140a078c0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a078c0

// @f4 0x140a07910
// IsInArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> > *,BSTEventSink<BSTValueRequestEvent<Pl   bstarrayalg.h:305
namespace f4m_140a07920 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_3(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a07920

// @f4 0x140a07970
// IsInArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> > *>   bstarrayalg.h:310
namespace f4m_140a07980 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_4(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a07980

// @f4 0x140a079d0
// BSTGlobalEvent::Notify<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >   bstglobalevent.h:86
namespace f4m_140a079e0 {
// 0x140a079e0: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* DAT_145a60360;
extern "C" char DAT_145a60370;
extern "C" void* DAT_1458cec18;
extern "C" void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);
extern "C" void BSTEventSource_Notify(void*, void*);

void BSTGlobalEvent_Notify(void* self) {
    void* p = DAT_145a60360;
    if (!p) {
        p = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a60370, (char*)DAT_1458cec18 + 0x10);
        DAT_145a60360 = p;
    }
    BSTEventSource_Notify((char*)p + 0x10, self);
}
}   // namespace f4m_140a079e0

// @f4 0x140a07a20
// BSTGlobalEvent::RegisterSink<PlayerActiveEffectIconsEvent>   bstglobalevent.h:58
namespace f4m_140a07a30 {
struct RegistryData
{
    void* lock;
};
struct RegistryKey;
struct RegistryStorage;
struct RegistrySource
{
    void* dispatch;
    uint64_t state;
    RegistryKey* key;
};
struct Registry
{
    void* dispatch;
    uint64_t state;
    RegistryData data;
};
struct RegistryListener;

extern Registry* DAT_145a60368;
extern RegistrySource* DAT_1458cec18;
extern RegistryStorage DAT_145a603e0;

Registry* BSTGlobalEvent_EventSource_ctor(RegistryStorage* storage, RegistryKey** key);
void BSTEventSource_RegisterSink(RegistryData* data, RegistryListener* listener);

void BSTGlobalEvent_RegisterSink(RegistryListener* listener)
{
    Registry* registry = DAT_145a60368;
    if (!registry)
    {
        registry = BSTGlobalEvent_EventSource_ctor(&DAT_145a603e0, &DAT_1458cec18->key);
        DAT_145a60368 = registry;
    }
    return BSTEventSource_RegisterSink(&registry->data, listener);
}
}   // namespace f4m_140a07a30

// @f4 0x140a07a90
// BSScrapArray<ActiveEffectIcon>::BSScrapArray<ActiveEffectIcon>   bsscraparray.inl:23
namespace f4m_140a07aa0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140a07aa0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140a07aa0* BSScrapArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls140a07aa0* Cls140a07aa0::BSScrapArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140a07aa0

// @f4 0x140a07ac0
// BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a07ad0 {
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
}   // namespace f4m_140a07ad0

// @f4 0x140a07ae0
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a07af0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a07af0

// @f4 0x140a07b00
// BSTArray<ActiveEffectIcon,BSScrapArrayAllocator>::BSTArray<ActiveEffectIcon,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140a07b10 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140a07b10 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140a07b10* BSTArray_ctor_3();
};

extern void BSTArrayBase_ctor(void*);

Cls140a07b10* Cls140a07b10::BSTArray_ctor_3()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140a07b10

// @f4 0x140a07b30
// BSTArray<std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >,BSTArrayHeapAllocator>::BSTArray<std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >,   bstarray.inl:43
namespace f4m_140a07b40 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a07b40

// @f4 0x140a07b80
// BSTEventSource<PlayerActiveEffectIconsEvent>::BSTEventSource<PlayerActiveEffectIconsEvent>   bstevent.h:126
namespace f4m_140a07b90 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A07B90 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A07B90();
};

// Starts unlocked with empty lists.
LockedLists140A07B90::LockedLists140A07B90() : flag(false)
{
}
}   // namespace f4m_140a07b90

// @f4 0x140a07bf0
// BSTEventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >::BSTEventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >   bstevent.h:126
namespace f4m_140a07c00 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A07C00 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A07C00();
};

// Starts unlocked with empty lists.
LockedLists140A07C00::LockedLists140A07C00() : flag(false)
{
}
}   // namespace f4m_140a07c00

// @f4 0x140a07c60
// BSTOptional<PlayerActiveEffectIcons>::BSTOptional<PlayerActiveEffectIcons>   bstoptional.h:142
namespace f4m_140a07c70 {
// src: reasoned name. An optional value with its flag at +0x20.
struct OptionalCopiedF20 {
    char value[0x20];  // 00
    bool present;       // 20
};

void PlayerActiveEffectIcons_ctor(OptionalCopiedF20* optional, const OptionalCopiedF20* other);  // copy-constructs the value

// src: reasoned name (one instance of an optional copy constructor template). Starts empty and copies the other
// value when it holds one.
OptionalCopiedF20* BSTOptional_ctor(OptionalCopiedF20* optional, const OptionalCopiedF20* other)
{
    optional->present = false;
    if (other->present) {
        PlayerActiveEffectIcons_ctor(optional, other);
        optional->present = true;
    }
    return optional;
}
}   // namespace f4m_140a07c70

// @f4 0x140a07d80
// BSTValueEventSink<PlayerActiveEffectIconsEvent>::BSTValueEventSink<PlayerActiveEffectIconsEvent>   bstvalueevent.h:192
namespace f4m_140a07d90 {
// vtable of BSTValueEventSink<PlayerActiveEffectIconsEvent> (src: RTTI)
extern const void* const DAT_142d13968[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140a07d90 {
    const void* const* vtable;
    SinkVtableSlot140a07d90() : vtable(DAT_142d13968) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140a07d90 {
    bool value;
    SinkFlag140a07d90() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140a07d90 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140a07d90() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<PlayerActiveEffectIconsEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_PlayerActiveEffectIconsEvent {
public: // members
    BSTValueEventSink_PlayerActiveEffectIconsEvent();

    SinkVtableSlot140a07d90 vtable;
    uint8_t value[0x20];
    SinkFlag140a07d90 hasValue;
    uint8_t pad29[7];
    SinkFlag140a07d90 pending;
    uint8_t pad31[7];
    SinkLock140a07d90 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a60368;
extern char* DAT_145a60360;
extern uint8_t DAT_145a603e0[];
extern uint8_t DAT_145a60370[];
extern char* DAT_1458cec18;
char* BSTGlobalEvent_EventSource_ctor(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_RegisterSink(void* source, BSTValueEventSink_PlayerActiveEffectIconsEvent* sink);
void BSTEventSource_Notify(void* source, BSTValueEventSink_PlayerActiveEffectIconsEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<PlayerActiveEffectIconsEvent> (registers with the value event source)
BSTValueEventSink_PlayerActiveEffectIconsEvent::BSTValueEventSink_PlayerActiveEffectIconsEvent()
{
    char* source = DAT_145a60368;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor(DAT_145a603e0, DAT_1458cec18 + 0x10);
        DAT_145a60368 = source;
    }
    BSTEventSource_RegisterSink(source + 0x10, this);
    BSTValueEventSink_PlayerActiveEffectIconsEvent* self = this;
    char* requests = DAT_145a60360;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_2(DAT_145a60370, DAT_1458cec18 + 0x10);
        DAT_145a60360 = requests;
    }
    BSTEventSource_Notify(requests + 0x10, &self);
}
}   // namespace f4m_140a07d90

// @f4 0x140a07fd0
// BSTValueEventSink<PlayerActiveEffectIconsEvent>::BSTEventValueData::BSTEventValueData
namespace f4m_140a07fe0 {
// src: reasoned name. An optional 0x20-byte value (flag at +0x20) followed by a byte at +0x28.
struct OptionalWithByte_20_28 {
    char value[0x20];      // 00
    bool present;           // 20
    char unk21[0x7];  // 21
    uint8_t trailing;       // 28
};

void PlayerActiveEffectIcons_ctor(OptionalWithByte_20_28* optional, const OptionalWithByte_20_28* other);  // copy-constructs the value

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the optional
// value when the other has one, then the trailing byte; returns the copy.
OptionalWithByte_20_28* BSTValueEventSink_BSTEventValueData_ctor(OptionalWithByte_20_28* optional, const OptionalWithByte_20_28* other)
{
    optional->present = false;
    if (other->present) {
        PlayerActiveEffectIcons_ctor(optional, other);
        optional->present = true;
    }
    optional->trailing = other->trailing;
    return optional;
}
}   // namespace f4m_140a07fe0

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

// @f4 0x140a08150
// BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a08160 {
struct BSTEventSinkPlayerActiveEffectIconsEvent;  // BSTEventSink<PlayerActiveEffectIconsEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActiveEffectIconsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerActiveEffectIconsEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a08160

// @f4 0x140a08190
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> > *,BSTArrayHeapAllocator   bstarray.inl:155
namespace f4m_140a081a0 {
struct BSTEventSinkBSTValueRequestEventPlayerActiveEffectIconsEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerActiveEffectIconsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPlayerActiveEffectIconsEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a081a0

// @f4 0x140a081d0
// BSTArray<ActiveEffectIcon,BSScrapArrayAllocator>::~BSTArray<ActiveEffectIcon,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140a081e0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140a081e0

// @f4 0x140a08200
// BSTArray<std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >,BSTArrayHeapAllocator>::~BSTArray<std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >   bstarray.inl:155
namespace f4m_140a08210 {
// src: reasoned name. An object owned by the array and deleted through its virtual destructor.
class OwnedArrayItem {
public:
    virtual ~OwnedArrayItem();
};

// A BSTArray of owned object pointers on the engine heap.
struct OwnedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_dtor(BSTArrayBase* base);                  // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// src: reasoned name (the destructor of a BSTArray that owns its items, one instance of the template, written out
// as a free function). Deletes every item, frees the block, then runs the base destructors.
void BSTArray_dtor_4(OwnedItemArray* array)
{
    OwnedArrayItem** items = static_cast<OwnedArrayItem**>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            if (*items) {
                delete *items;
            }
        }
        array->Deallocate();
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace f4m_140a08210

// @f4 0x140a082a0
// BSTEventSource<PlayerActiveEffectIconsEvent>::~BSTEventSource<PlayerActiveEffectIconsEvent>
namespace f4m_140a082b0 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a082b0

// @f4 0x140a08340
// BSTEventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >::~BSTEventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >
namespace f4m_140a08350 {
struct ArrayStorage {
    void* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

extern "C" {
    void BSTArrayHeapAllocator_Deallocate(ArrayStorage*);
    void BSTArrayBase_dtor(uint32_t*);
    void BSTArrayHeapAllocator_dtor(ArrayStorage*);
}

struct ArrayGroup {
    void* dispatch;
    ArrayStorage primary;
    ArrayStorage secondary;
    ArrayStorage pending;
};

inline void DestroyArray(ArrayStorage& storage)
{
    if (storage.entries) {
        BSTArrayHeapAllocator_Deallocate(&storage);
        storage.count = 0;
    }
    BSTArrayBase_dtor(&storage.count);
    BSTArrayHeapAllocator_dtor(&storage);
}

void BSTEventSource_dtor_2(ArrayGroup* group)
{
    DestroyArray(group->pending);
    DestroyArray(group->secondary);
    DestroyArray(group->primary);
}
}   // namespace f4m_140a08350

// @f4 0x140a084a0
// BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>::~EventSource<PlayerActiveEffectIconsEvent>
namespace f4m_140a084b0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60368;

struct EventSource140a084b0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a084b0::BSTGlobalEvent_EventSource_dtor()
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a60368 = NULL;
}
}   // namespace f4m_140a084b0

// @f4 0x140a084d0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >::~EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >
namespace f4m_140a084e0 {
struct RegisteredObject140a084e0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_2(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a60360;

void BSTGlobalEvent_EventSource_dtor_2(RegisteredObject140a084e0* self)
{
    BSTEventSource_dtor_2(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a60360 = nullptr;
}
}   // namespace f4m_140a084e0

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

// @f4 0x140a087c0
// BSTEventSink<PlayerActiveEffectIconsEvent>::`scalar deleting destructor'
namespace f4m_140a087d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct PlayerActiveEffectIconsEvent;

// src: RTTI (BSTEventSink<PlayerActiveEffectIconsEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<PlayerActiveEffectIconsEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a087d0

// @f4 0x140a08810
// BSTValueEventSink<PlayerActiveEffectIconsEvent>::`scalar deleting destructor'
namespace f4m_140a08820 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (PlayerActiveEffectIconsEvent): the event, seen only as its 0x20 bytes.
struct PlayerActiveEffectIconsEvent {
public:
    char unk[0x20];
};

struct LazyResult;
extern LazyResult* DAT_145a60368;  // the event's value source (declared as elsewhere in this unit)

void BSTEventSource_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<PlayerActiveEffectIconsEvent>::~BSTValueEventSink()
{
    if (DAT_145a60368) {
        BSTEventSource_UnregisterSink(reinterpret_cast<BSTValueEventSourceSingleton<PlayerActiveEffectIconsEvent>*>(DAT_145a60368)->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<PlayerActiveEffectIconsEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<PlayerActiveEffectIconsEvent>* BSTValueEventSink_scalar_deleting_destructor(BSTValueEventSink<PlayerActiveEffectIconsEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<PlayerActiveEffectIconsEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a08820

// @f4 0x140a088a0
// BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>::`scalar deleting destructor'
namespace f4m_140a088b0 {
extern void* DAT_145a60368;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfPlayerActiveEffectIconsEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfPlayerActiveEffectIconsEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a60368 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a088b0

// @f4 0x140a08910
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >::`scalar deleting destructor'
namespace f4m_140a08920 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a60360;

struct EventSource140a08920 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a08920* BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor_2(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a08920* EventSource140a08920::BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags)
{
    BSTEventSource_dtor_2(source);
    vftable = DAT_142c4b900;
    DAT_145a60360 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a08920

// @f4 0x140a08980
// std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >::`scalar deleting destructor'
namespace f4m_140a08990 {
// src: reasoned name. An object owned outright and deleted through its virtual destructor.
class OwnedPolymorphicObject {
public:
    virtual ~OwnedPolymorphicObject();
};

// src: reasoned name (a unique-pointer holder: one owned object).
struct OwnedObjectHolder {
    OwnedPolymorphicObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one owned object, written out).
// Deletes the object, and returns the holder's memory to the engine heap when bit 0 of flags is set.
OwnedObjectHolder* std_unique_ptr_scalar_deleting_destructor(OwnedObjectHolder* holder, uint32_t flags)
{
    if (holder->object) {
        delete holder->object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140a08990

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

// @f4 0x140a08af0
// BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a08b00 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a08b00

// @f4 0x140a08b50
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a08b60 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a08b60

// @f4 0x140a08bb0
// BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a08bc0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a08bc0

// @f4 0x140a08bf0
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a08c00 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_2(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a08c00

// @f4 0x140a08c30
// BSTArray<std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a08c40 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_3(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a08c40

// @f4 0x140a08c70
// BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a08c80 {
struct BSTEventSinkPlayerActiveEffectIconsEvent;  // BSTEventSink<PlayerActiveEffectIconsEvent>

// BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActiveEffectIconsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerActiveEffectIconsEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a08c80

// @f4 0x140a08ca0
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a08cb0 {
struct BSTEventSinkBSTValueRequestEventPlayerActiveEffectIconsEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerActiveEffectIconsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventPlayerActiveEffectIconsEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a08cb0

// @f4 0x140a08cd0
// BSTArray<ActiveEffectIcon,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a08ce0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140a08ce0

// @f4 0x140a08d00
// BSTArray<std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a08d10 {
// src: reasoned name. An object owned by the array and deleted through its virtual destructor.
class OwnedArrayItem {
public:
    virtual ~OwnedArrayItem();
};

// A BSTArray of owned object pointers on the engine heap.
struct OwnedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (the clear of a BSTArray that owns its items, one instance of the template). Deletes every
// item, frees the block when asked to, and empties the array.
void BSTArray_Clear_2(OwnedItemArray* array, bool freeMemory)
{
    OwnedArrayItem** items = static_cast<OwnedArrayItem**>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            if (*items) {
                delete *items;
            }
        }
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_140a08d10

// @f4 0x140a08e50
// BSTOptional<PlayerActiveEffectIcons>::Create   bstoptional.h:348
namespace f4m_140a08e60 {
// An object that carries its prepared state in a flag at 0x20.
struct PreparedObject
{
    char unk00[0x20];
    bool prepared;
};

// Fills in the object's tracked state.
void PlayerActiveEffectIcons_ctor(PreparedObject* object);

// Prepares the object when it is there and marks it prepared.
void BSTOptional_Create(PreparedObject* object)
{
    if (object != NULL)
        PlayerActiveEffectIcons_ctor(object);
    object->prepared = true;
}
}   // namespace f4m_140a08e60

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

// @f4 0x140a08f60
// BSTArray<std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140a08f70 {
struct VirtualObject
{
    virtual void unknown000(int value) = 0;
};

struct PointerArray
{
    VirtualObject** elements;
};

void BSTArray_DestructItems(PointerArray* array, uint32_t index, uint32_t count)
{
    VirtualObject** current = array->elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        VirtualObject* object = *current;
        if (object)
            object->unknown000(1);
        ++current;
    }
}
}   // namespace f4m_140a08f70

// @f4 0x140a09040
// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a09050 {
// BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent();
};

extern BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent* g_145a60368;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEventSingleton::KillSDM()
{
    if (g_145a60368) {
        g_145a60368->~BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent();
        g_145a60368 = nullptr;
    }
}
}   // namespace f4m_140a09050

// @f4 0x140a09070
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a09080 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent* g_145a60360;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEventSingleton::KillSDM()
{
    if (g_145a60360) {
        g_145a60360->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent();
        g_145a60360 = nullptr;
    }
}
}   // namespace f4m_140a09080

// @f4 0x140a090a0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a090b0 {
// BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent();
};

extern BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent* g_145a60368;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>>>>
struct BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEventSDMBase::KillSDM()
{
    if (g_145a60368) {
        g_145a60368->~BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent();
        g_145a60368 = nullptr;
    }
}
}   // namespace f4m_140a090b0

// @f4 0x140a090d0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerA   bstsingleton.h:128
namespace f4m_140a090e0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent* g_145a60360;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEventSDMBase::KillSDM()
{
    if (g_145a60360) {
        g_145a60360->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent();
        g_145a60360 = nullptr;
    }
}
}   // namespace f4m_140a090e0

// @f4 0x140a09100
// BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a09110 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a09110

// @f4 0x140a09130
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a09140 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_2(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a09140

// @f4 0x140a09160
// BSTEventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >::Notify   bstevent.h:207
namespace f4m_140a09170 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a09170Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a09170Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a09170;
class Unknown140a09170;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a09170 {
public:
    virtual ~UnknownSink140a09170();
    virtual int ProcessEvent(const UnknownEvent140a09170* event, Unknown140a09170* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a09170 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a09170*> sinks;
    BSTArray<UnknownSink140a09170*> pendingRegisters;
    BSTArray<UnknownSink140a09170*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140a09170* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a09170::BSTEventSource_Notify(const UnknownEvent140a09170* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a09170

// @f4 0x140a09520
// BSTValueEventSink<PlayerActiveEffectIconsEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a09530 {
void BSTValueEventSink_OnEventReceived();

int BSTValueEventSink_ProcessEvent()
{
    BSTValueEventSink_OnEventReceived();
    return 0;
}
}   // namespace f4m_140a09530

// @f4 0x140a09530
// BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a09540 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a60368;
void BSTEventSource_UnregisterSink_2(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_ProcessEvent(void* source, void*, void* target) {
    BSTEventSource_UnregisterSink_2(target, source);
    if (DAT_145a60368) {
        DAT_145a60368->Destroy(false);
        DAT_145a60368 = nullptr;
    }
    return 0;
}
}   // namespace f4m_140a09540

// @f4 0x140a09570
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a09580 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
struct PlayerActiveEffectIconsEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_2(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent > >* g_145a60360;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_2(this);
    if (g_145a60360) {
        g_145a60360->~EventSource();
        g_145a60360 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a09580

// @f4 0x140a095b0
// HUDComponentBase::ProcessHUDMessage   hudcomponentbase.h:44
namespace f4m_140a095c0 {
class HUDActiveEffectsDisplay;

bool HUDComponentBase_ProcessHUDMessage(const HUDActiveEffectsDisplay*)
{
    return false;
}
}   // namespace f4m_140a095c0

// @f4 0x140a095c0
// BSTOptional<PlayerActiveEffectIcons>::QBuffer   bstoptional.h:378
namespace f4m_140a095d0 {
// Returns the object itself: an accessor that hands back its own address.
// src: reasoned name from what the bytes do
void* BSTOptional_QBuffer(void* object)
{
    return object;
}
}   // namespace f4m_140a095d0

// @f4 0x140a095d0
// BSTOptional<PlayerActiveEffectIcons>::QBuffer   bstoptional.h:387
namespace f4m_140a095e0 {
// Returns the object itself: an accessor that hands back its own address.
// src: reasoned name from what the bytes do
void* BSTOptional_QBuffer_2(void* object)
{
    return object;
}
}   // namespace f4m_140a095e0

// @f4 0x140a095e0
// BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent> >::QBuffer   bstsingleton.h:212
namespace f4m_140a095f0 {
struct StaticObject;

extern StaticObject DAT_145a603e0;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* BSTSingletonSDMOpStaticBuffer_QBuffer()
{
    return &DAT_145a603e0;
}
}   // namespace f4m_140a095f0

// @f4 0x140a095f0
// BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> > >::QBuffer   bstsingleton.h:212
namespace f4m_140a09600 {
struct StaticObject;

extern StaticObject DAT_145a60370;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* BSTSingletonSDMOpStaticBuffer_QBuffer_2()
{
    return &DAT_145a60370;
}
}   // namespace f4m_140a09600

// @f4 0x140a09600
// BSTValueEventSink<PlayerActiveEffectIconsEvent>::BSTEventValueData::QEventReceived   bstvalueevent.h:179
namespace f4m_140a09610 {
// src: reasoned name. An object with a uint8_t field at +0x28.
struct FieldHolder_u8_28 {
    char unk00[0x28];
    uint8_t field;  // 28
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t BSTValueEventSink_BSTEventValueData_QEventReceived(const FieldHolder_u8_28* holder)
{
    return holder->field;
}
}   // namespace f4m_140a09610

// @f4 0x140a09610
// BSTValueEvent<PlayerActiveEffectIcons>::QEventValue   bstvalueevent.h:136
namespace f4m_140a09620 {
// Returns the object itself: an accessor that hands back its own address.
// src: reasoned name from what the bytes do
void* BSTValueEvent_QEventValue(void* object)
{
    return object;
}
}   // namespace f4m_140a09620

// @f4 0x140a09620
// BSTOptional<PlayerActiveEffectIcons>::QHasValue   bstoptional.h:337
namespace f4m_140a09630 {
// src: reasoned name. An object with a uint8_t field at +0x20.
struct FieldHolder_u8_20 {
    char unk00[0x20];
    uint8_t field;  // 20
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t BSTOptional_QHasValue(const FieldHolder_u8_20* holder)
{
    return holder->field;
}
}   // namespace f4m_140a09630

// @f4 0x140a09630
// BSTValueEventSink<PlayerActiveEffectIconsEvent>::BSTEventValueData::QHasValue   bstvalueevent.h:174
namespace f4m_140a09640 {
// src: reasoned name. An object with a uint8_t field at +0x20.
struct FieldHolder_u8_20 {
    char unk00[0x20];
    uint8_t field;  // 20
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t BSTValueEventSink_BSTEventValueData_QHasValue(const FieldHolder_u8_20* holder)
{
    return holder->field;
}
}   // namespace f4m_140a09640

// @f4 0x140a09640
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent> > > >::QInitialized   bstsingleton.h:98
namespace f4m_140a09650 {
extern void* DAT_145a60368;

bool BSTSingletonSDMBase_QInitialized()
{
    return DAT_145a60368 != 0;
}
}   // namespace f4m_140a09650

// @f4 0x140a09650
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerA   bstsingleton.h:98
namespace f4m_140a09660 {
extern void* DAT_145a60360;

bool BSTSingletonSDMBase_QInitialized_2()
{
    return DAT_145a60360 != 0;
}
}   // namespace f4m_140a09660

// @f4 0x140a09660
// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_140a09670 {
extern void* DAT_145a60368;

void* BSTSingletonSDM_QInstance()
{
    return DAT_145a60368;
}
}   // namespace f4m_140a09670

// @f4 0x140a09670
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_140a09680 {
// A global singleton pointer.
extern void* DAT_145a60360;

// Returns the singleton stored at DAT_145a60360.
void* BSTSingletonSDM_QInstance_2()
{
    return DAT_145a60360;
}
}   // namespace f4m_140a09680

// @f4 0x140a09680
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent> > > >::QInstance   bstsingleton.h:138
namespace f4m_140a09690 {
extern void* DAT_145a60368;

void* BSTSingletonSDMBase_QInstance()
{
    return DAT_145a60368;
}
}   // namespace f4m_140a09690

// @f4 0x140a09690
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerA   bstsingleton.h:138
namespace f4m_140a096a0 {
extern void* DAT_145a60360;

void* BSTSingletonSDMBase_QInstance_2()
{
    return DAT_145a60360;
}
}   // namespace f4m_140a096a0

// @f4 0x140a096a0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent> > > >::QInstancePtr   bstsingleton.h:81
namespace f4m_140a096b0 {
struct StaticObject;

extern StaticObject DAT_145a60368;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* BSTSingletonSDMBase_QInstancePtr()
{
    return &DAT_145a60368;
}
}   // namespace f4m_140a096b0

// @f4 0x140a096b0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerA   bstsingleton.h:81
namespace f4m_140a096c0 {
struct StaticObject;

extern StaticObject DAT_145a60360;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* BSTSingletonSDMBase_QInstancePtr_2()
{
    return &DAT_145a60360;
}
}   // namespace f4m_140a096c0

// @f4 0x140a096c0
// BSTOptional<PlayerActiveEffectIcons>::QValue   bstoptional.h:327
namespace f4m_140a096d0 {
// Returns the object it was handed unchanged.
void* BSTOptional_QValue(void* object)
{
    return object;
}
}   // namespace f4m_140a096d0

// @f4 0x140a096d0
// BSTOptional<PlayerActiveEffectIcons>::QValue   bstoptional.h:316
namespace f4m_140a096e0 {
// Returns the object it was called on unchanged.
void* BSTOptional_QValue_2(void* self)
{
    return self;
}
}   // namespace f4m_140a096e0

// @f4 0x140a096e0
// BSTValueEventSink<PlayerActiveEffectIconsEvent>::BSTEventValueData::QValue   bstvalueevent.h:167
namespace f4m_140a096f0 {
// Returns the object pointer it is given.
void* BSTValueEventSink_BSTEventValueData_QValue(void* object)
{
    return object;
}
}   // namespace f4m_140a096f0

// @f4 0x140a096f0
// BSTEventSource<PlayerActiveEffectIconsEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a09700 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140a09700

// @f4 0x140a098c0
// BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a098d0 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a098d0

// @f4 0x140a09920
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a09930 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a09930

// @f4 0x140a099a0
// BSTOptional<PlayerActiveEffectIcons>::SetValue   bstoptional.h:242
namespace f4m_140a099b0 {
// src: reasoned name. An optional value with its flag at +0x20.
struct OptionalAssignedF20 {
    char value[0x20];  // 00
    bool present;       // 20
};

void PlayerActiveEffectIcons_op_assign(OptionalAssignedF20* optional, const void* value);  // assigns over the held value
void PlayerActiveEffectIcons_ctor(OptionalAssignedF20* optional, const void* value);  // constructs the value in place

// src: reasoned name (one instance of an optional assignment template). Assigns over the held value, or
// constructs it and marks it held when the optional is empty.
void BSTOptional_SetValue(OptionalAssignedF20* optional, const void* value)
{
    if (optional->present) {
        PlayerActiveEffectIcons_op_assign(optional, value);
    } else {
        PlayerActiveEffectIcons_ctor(optional, value);
        optional->present = true;
    }
}
}   // namespace f4m_140a099b0

// @f4 0x140a09a00
// BSTEventSource<PlayerActiveEffectIconsEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a09a10 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a09a10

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

// @f4 0x142a77f20
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a77f30 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a77f30

// @f4 0x142a77f40
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a77f50 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a77f50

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
