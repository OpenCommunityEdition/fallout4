#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "MagicTarget.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include "BSSimpleList.h"
#include <new>
#include "BSSpinLock.h"
#include <atomic>
#include "Setting.h"
#include <string.h>

// @f4 0x140c6ab50
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c6ab60 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c6ab60

// @f4 0x140c6aba0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c6abb0 {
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
}   // namespace f4m_140c6abb0

// @f4 0x140c6abf0
// ActiveEffectFactory::CheckTargetOverride   magictarget.cpp:127
namespace f4m_140c6ac00 {
class EffectSetting
{
public:
    int GetArchetype() const
    {
        return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0xD0);
    }
};

class EffectItem
{
public:
    float magnitude;
    int area;
    int duration;
    EffectSetting* baseEffect;
};

namespace ActiveEffectFactory
{
struct CheckTargetArgs
{
    unsigned int& FailureReason()
    {
        return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0x2C);
    }
};
typedef bool (*CheckTargetFunction)(CheckTargetArgs&);
extern "C" CheckTargetFunction DAT_145a6a870[];

// src: PC_PDB_2019 0x140c6ac00
bool CheckTargetOverride(EffectItem* effect, CheckTargetArgs& args)
{
    const bool allowed = effect && (!DAT_145a6a870[effect->baseEffect->GetArchetype()] ||
                                    DAT_145a6a870[effect->baseEffect->GetArchetype()](args));
    if (!allowed && !args.FailureReason())
        args.FailureReason() = 1;
    return allowed;
}
}
}   // namespace f4m_140c6ac00

// @f4 0x140c6ad70
// ActiveEffectList::Remove   magictarget.cpp:1894
namespace f4m_140c6ad80 {
struct PointerArray_140c6ad80
{
    void** data;       
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t size;     
};

void BSTArray_Remove(PointerArray_140c6ad80* array, uint32_t index, int mode);

void ActiveEffectList_Remove(PointerArray_140c6ad80* array, void* value)
{
    uint32_t size = array->size;
    uint32_t found = UINT32_MAX;
    uint32_t index = 0;
    if (size != 0)
    {
        do
        {
            if (found != UINT32_MAX)
                break;
            if (array->data[index] == value)
                found = index;
            ++index;
        } while (index < size);
    }
    if (found != UINT32_MAX)
        BSTArray_Remove(array, found, 1);
}
}   // namespace f4m_140c6ad80

// @f4 0x140c6adc0
// ActiveEffectList::Save   magictarget.cpp:1901
namespace f4m_140c6add0 {
class ActiveEffect;
class BGSSaveGameBuffer;

// BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
// src: PDB 1.10.155
struct ActiveEffectArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Active effect array plus the iteration guard.  src: PDB 1.10.155
struct __declspec(align(8)) ActiveEffectList
{
    ActiveEffectArray DataA;
    unsigned __int8 ucIterating;

    void ActiveEffectList_Save(BGSSaveGameBuffer* apSaveGameBuffer);
};

extern "C" void ActiveEffect_SaveActiveEffect(ActiveEffect* apEffect, BGSSaveGameBuffer* apSaveGameBuffer);
extern "C" void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* apSaveGameBuffer, uint32_t auiValue);

// ActiveEffectList::Save  // src: PDB 1.10.155
void ActiveEffectList::ActiveEffectList_Save(BGSSaveGameBuffer* apSaveGameBuffer)
{
    uint32_t count;
    if (this != nullptr)
        count = DataA.size;
    else
        count = 0;

    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, count);

    for (uint32_t i = 0; i < count; ++i)
        ActiveEffect_SaveActiveEffect(static_cast<ActiveEffect**>(DataA.data)[i], apSaveGameBuffer);
}
}   // namespace f4m_140c6add0

// @f4 0x140c6ae40
// ActiveEffectList::Load   magictarget.cpp:1909
namespace f4m_140c6ae50 {
struct Obj_140c6ae50
{
    virtual void Destroy(uint32_t flags);
    volatile long refCount;     // 0x08
};

struct Src_140c6ae50;

struct Array_140c6ae50
{
    Obj_140c6ae50** data;
};

void ActiveEffectList_Revert(Array_140c6ae50* self);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(Src_140c6ae50* src);
void BSTArray_SetSize(Array_140c6ae50* self, uint32_t n);
Obj_140c6ae50* ActiveEffect_LoadActiveEffect(Src_140c6ae50* src);

void ActiveEffectList_Load(Array_140c6ae50* self, Src_140c6ae50* src)
{
    ActiveEffectList_Revert(self);
    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(src);
    BSTArray_SetSize(self, count);
    for (uint32_t i = 0; i < count; ++i)
    {
        Obj_140c6ae50** slot = &self->data[i];
        Obj_140c6ae50* newObj = ActiveEffect_LoadActiveEffect(src);
        Obj_140c6ae50* old = *slot;
        if (newObj != old)
        {
            if (newObj)
                _InterlockedIncrement(&newObj->refCount);
            *slot = newObj;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->Destroy(1);
        }
    }
}
}   // namespace f4m_140c6ae50

// @f4 0x140c6aee0
// ActiveEffectList::FinishLoad   magictarget.cpp:1922
namespace f4m_140c6aef0 {
struct BGSLoadFormBuffer;

struct ActiveEffect
{
    void* vtable;
    void FinishLoad(BGSLoadFormBuffer* apLoadGameBuffer);
};

class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct ActiveEffectList
{
    BSTPointerArray DataA;
    uint8_t ucIterating;
};

struct Flag
{
    volatile uint32_t value;
};

extern "C" int BSTArray_Remove(BSTPointerArray* a, uint32_t index, uint32_t count);

void ActiveEffect::FinishLoad(BGSLoadFormBuffer* apLoadGameBuffer)
{
}

void ActiveEffectList_FinishLoad(ActiveEffectList* apThis, BGSLoadFormBuffer* apLoadGameBuffer)
{
    uint32_t iterating = 0;
    Flag flag;
    flag.value = iterating;

    void** iter = apThis->DataA.size == 0 ? 0 : (void**)apThis->DataA.data;

    while (1)
    {
        uint32_t count = apThis->DataA.size;
        iterating |= 1;
        void** end = count == 0 ? 0 : (void**)((uint8_t*)apThis->DataA.data + (uint64_t)count * 8);
        {
            bool more = iter != end;
            if ((iterating & 1) != 0)
                iterating &= ~1u;
            if (!more)
                return;
        }
        ActiveEffect* effect = (ActiveEffect*)*iter;
        if (effect != 0)
        {
            ((void (__fastcall *)(ActiveEffect*, BGSLoadFormBuffer*))(*(void***)effect)[13])(effect, apLoadGameBuffer);
            iter = (void**)((uint8_t*)iter + 8);
        }
        else
        {
            uint64_t index = ((uint8_t*)iter - (uint8_t*)apThis->DataA.data) >> 3;
            BSTArray_Remove(&apThis->DataA, (uint32_t)index, 1);
            iter = (&apThis->DataA.size)[0] == 0 ? 0 : (void**)((uint8_t*)apThis->DataA.data + (uint64_t)(uint32_t)index * 8);
        }
    }
}
}   // namespace f4m_140c6aef0

// @f4 0x140c6afa0
// ActiveEffectList::Revert   magictarget.cpp:1939
namespace f4m_140c6afb0 {
extern "C" void TaskQueueInterface_QueueDeleteActiveEffect(void* self, void* item);
extern "C" void* TaskQueueInterface_pInstance;

struct Cls_140c6afb0 {
    void** data;
    uint8_t unk08[8];
    uint32_t size;
};

struct RefCounted_140c6afb0 {
    volatile long refCount;
};

extern "C" void ActiveEffectList_Revert(Cls_140c6afb0* self, void* arg)
{
    if (self->size == 0) {
        return;
    }
    do {
        uint32_t idx = self->size - 1;
        void* item = self->data[idx];
        if (item != nullptr && arg != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(item);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0xe])(item, arg);
        }
        TaskQueueInterface_QueueDeleteActiveEffect(TaskQueueInterface_pInstance, item);

        uint32_t idx2 = self->size - 1;
        void** slot = &self->data[idx2];
        void* p = *slot;
        if (p != nullptr) {
            *slot = nullptr;
            RefCounted_140c6afb0* rc = reinterpret_cast<RefCounted_140c6afb0*>(reinterpret_cast<uint8_t*>(p) + 8);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(p);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p, 1);
            }
        }

        uint32_t idx3 = self->size - 1;
        void* q = self->data[idx3];
        if (q != nullptr) {
            RefCounted_140c6afb0* rc = reinterpret_cast<RefCounted_140c6afb0*>(reinterpret_cast<uint8_t*>(q) + 8);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(q);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(q, 1);
            }
        }
    } while (--self->size != 0);
}
}   // namespace f4m_140c6afb0

// @f4 0x140c6b070
// ActiveEffectFactory::AutoAERegistrar::AutoAERegistrar   magictarget.cpp:83
namespace f4m_140c6b080 {
class ActiveEffect;
class Actor;
class MagicItem;

namespace EffectArchetypes {
// src: modding community (Buffout 4 PDB)
enum ArchetypeID {
};
}

typedef void* ActiveEffectFunction;

// The functions registered for each effect archetype.  src: reasoned (.data)
extern ActiveEffectFunction DAT_145a6a550[];
extern ActiveEffectFunction DAT_145a6a6e0[];
extern ActiveEffectFunction DAT_145a6a870[];

namespace ActiveEffectFactory {
// Registers one archetype's create and load functions at start-up.  src: modding community (Buffout 4 PDB)
struct AutoAERegistrar {
    AutoAERegistrar(EffectArchetypes::ArchetypeID archetype, ActiveEffectFunction create, ActiveEffectFunction load,
        ActiveEffectFunction check);
};

// src: modding community (Buffout 4 PDB, name); body src: reasoned
AutoAERegistrar::AutoAERegistrar(EffectArchetypes::ArchetypeID archetype, ActiveEffectFunction create,
    ActiveEffectFunction load, ActiveEffectFunction check)
{
    DAT_145a6a870[archetype] = check;
    DAT_145a6a550[archetype] = create;
    DAT_145a6a6e0[archetype] = load;
}
}
}   // namespace f4m_140c6b080

// @f4 0x140c6b0b0
// ActiveEffectFactory::CheckCast   magictarget.cpp:120
namespace f4m_140c6b0c0 {
class EffectSetting
{
public:
    int GetArchetype() const
    {
        return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0xD0);
    }
};

class EffectItem
{
public:
    float magnitude;
    int area;
    int duration;
    EffectSetting* baseEffect;
};

class MagicCaster;
class MagicItem;

namespace ActiveEffectFactory
{
typedef bool (*CheckCastFunction)(MagicCaster*, MagicItem*, EffectItem*, unsigned int&);
extern "C" CheckCastFunction DAT_145a6a6e0[];

// src: PC_PDB_2019 0x140c6b0c0
bool CheckCast(MagicCaster* caster, MagicItem* item, EffectItem* effect, unsigned int& reason)
{
    return effect && (!DAT_145a6a6e0[effect->baseEffect->GetArchetype()] ||
                      DAT_145a6a6e0[effect->baseEffect->GetArchetype()](caster, item, effect, reason));
}
}
}   // namespace f4m_140c6b0c0

// @f4 0x140c6b100
// ActiveEffectFactory::Activate   magictarget.cpp:89
namespace f4m_140c6b110 {
// src: PC_PDB_2019 0x140c6b110

class Actor;
class MagicItem;
class EffectItem;
class TESBoundObject;
class EffectSetting;
class ActiveEffect;

namespace MagicSystem { enum CastingSource { kCastingSourceNone = 0 }; }

// The target mangling is ?Activate@ActiveEffectFactory@@YA... -> 'YA' is a
// namespace-scope free function, not a static member ('SA').
namespace ActiveEffectFactory {
    ActiveEffect* Activate(Actor*, MagicSystem::CastingSource, MagicItem*, EffectItem*, TESBoundObject*, bool);
}

class EffectSetting {
public:
    char pad0[0xd0];
    int index;
};

class EffectItem {
public:
    char pad0[0x10];
    EffectSetting* pEffectSetting;
    char pad1[0x18];
};

class ActiveEffect {
public:
    char pad0[0x90];
    MagicSystem::CastingSource eCastingSource;
    char pad1[0x58];
};

class MemoryManager {
    friend ActiveEffect* ActiveEffectFactory::Activate(Actor*, MagicSystem::CastingSource, MagicItem*, EffectItem*, TESBoundObject*, bool);
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    void* Allocate(unsigned __int64, unsigned int, bool);
};

__declspec(thread) char AAApad[0x9c0];
extern "C" __declspec(thread) unsigned int etMemContextS;

extern "C" {
    extern void* DAT_145a6a550[];
    extern unsigned int DAT_1438cce00;
    extern MemoryManager DAT_1438cc980;

    typedef ActiveEffect* (*InstantiateFn)(Actor*, MagicItem*, EffectItem*);
    ActiveEffect* ActiveEffect_ctor(ActiveEffect*, Actor*, MagicItem*, EffectItem*);
    void ActiveEffect_SetEnchantmentSource(ActiveEffect*, TESBoundObject*, bool);
}

ActiveEffect* ActiveEffectFactory::Activate(Actor* apCaster, MagicSystem::CastingSource aeCastingSource, MagicItem* apSpell, EffectItem* apEffectItem, TESBoundObject* apSource, bool abWornEnchantment)
{
    union { unsigned int u; unsigned char b[4]; } saved; saved.u = etMemContextS;
    etMemContextS = 0x5c;

    EffectSetting* setting = apEffectItem ? apEffectItem->pEffectSetting : 0;
    ActiveEffect* result = 0;
    if (setting) {
        InstantiateFn fn = (InstantiateFn)DAT_145a6a550[setting->index];
        if (fn) {
            result = fn(apCaster, apSpell, apEffectItem);
        } else {
            if (DAT_1438cce00 != 2)
                MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
            void* mem = DAT_1438cc980.Allocate(0x98, 0, false);
            if (mem)
                result = ActiveEffect_ctor((ActiveEffect*)mem, apCaster, apSpell, apEffectItem);
        }
        if (result) {
            result->eCastingSource = aeCastingSource;
            ActiveEffect_SetEnchantmentSource(result, apSource, abWornEnchantment);
        }
    }
    etMemContextS = saved.u;
    return result;
}
}   // namespace f4m_140c6b110

// @f4 0x140c6b220
// MagicTarget::~MagicTarget   magictarget.cpp:257
namespace f4m_140c6b230 {
// src: RTTI (MagicTarget vtable; its scalar deleting destructor 0x140c72a30 calls this). Frees the target's list of
// post-creation modifications: each node releases its modification reference and goes back to the MemoryManager.

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class MagicTarget
{
public:
    // src: RTTI (MagicTarget::IPostCreationModification)
    class IPostCreationModification
    {
    public:
        virtual ~IPostCreationModification();

        volatile long refCount;   // 08
    };

    struct ModificationNode
    {
        ~ModificationNode() throw()
        {
            IPostCreationModification* object = modification;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }
        static void operator delete(void* block) { GetMemoryManager().Deallocate(block, false); }

        void* unk00;
        void* unk08;
        IPostCreationModification* modification;   // 10
        ModificationNode* next;                     // 18
    };

    virtual ~MagicTarget() throw();

    ModificationNode* postCreationModifications;   // 08
};

MagicTarget::~MagicTarget() throw()
{
    while (postCreationModifications) {
        ModificationNode* node = postCreationModifications;
        postCreationModifications = postCreationModifications->next;
        delete node;
    }
}
}   // namespace f4m_140c6b230

// @f4 0x140c6b2b0
// MagicTarget::Dispel   magictarget.cpp:1275
namespace f4m_140c6b2c0 {
// src: PC_PDB_2019 0x140c6b2c0
// Dispels active effects whose bound-object source matches, unless flag bit 18 is set.

class TESBoundObject;
class ActiveEffect;
class MagicTarget;

class ActiveEffect {
public:
	virtual void Unk_00();
	void Dispel(bool abNow);

	static bool TestFlag(const unsigned int& auiFlags, unsigned int auiBit)
	{
		return ((auiFlags >> auiBit) & 1) != 0;
	}

	char _pad08[0x60 - 8];
	TESBoundObject* pSource;
	char _pad68[0x84 - 0x68];
	unsigned int uiFlags;
};

class ActiveEffectList {
public:
	bool empty() const { return uiSize == 0; }
	ActiveEffect** begin() const
	{
		return empty() ? 0 : static_cast<ActiveEffect**>(pData);
	}
	ActiveEffect** end() const
	{
		return empty() ? 0 : static_cast<ActiveEffect**>(pData) + uiSize;
	}

	void* pData;
	unsigned int uiCapacity;
	unsigned int uiPad0;
	unsigned int uiSize;
	unsigned int uiPad1;
	unsigned char ucIterating;
};

class MagicTarget {
public:
	virtual void Unk_00();
	virtual void Unk_01();
	virtual void Unk_02();
	virtual void Unk_03();
	virtual void Unk_04();
	virtual void Unk_05();
	virtual void Unk_06();
	virtual ActiveEffectList* GetActiveEffectList();

	void Dispel(TESBoundObject* apEnchantmentSource, bool abNow);

	void* pPostUpdateDispelList;
	unsigned char ucFlags;
};

static_assert(offsetof(ActiveEffect, pSource) == 0x60, "pSource");
static_assert(offsetof(ActiveEffect, uiFlags) == 0x84, "uiFlags");
static_assert(offsetof(ActiveEffectList, uiSize) == 0x10, "uiSize");
static_assert(offsetof(ActiveEffectList, ucIterating) == 0x18, "ucIterating");
static_assert(offsetof(MagicTarget, pPostUpdateDispelList) == 0x8, "pPostUpdateDispelList");
static_assert(offsetof(MagicTarget, ucFlags) == 0x10, "ucFlags");

void MagicTarget::Dispel(TESBoundObject* apEnchantmentSource, bool abNow)
{
	if (!apEnchantmentSource) {
		return;
	}

	ActiveEffectList* pList = GetActiveEffectList();
	if (!pList) {
		return;
	}

	++pList->ucIterating;

	ActiveEffect** pBegin = pList->begin();
	ActiveEffect** pEnd = pList->end();
	for (; pBegin != pEnd; ++pBegin) {
		ActiveEffect* pEffect = *pBegin;
		if (!pEffect) {
			continue;
		}
		if (ActiveEffect::TestFlag(pEffect->uiFlags, 18)) {
			continue;
		}
		if (pEffect->pSource != apEnchantmentSource) {
			continue;
		}
		pEffect->Dispel(abNow);
	}

	--pList->ucIterating;
}
}   // namespace f4m_140c6b2c0

// @f4 0x140c6b360
// MagicTarget::Dispel   magictarget.cpp:1108
namespace f4m_140c6b370 {
class ActiveEffect;
struct EffectSlot {
  ActiveEffect *operator->() const { return ptr; }
  ActiveEffect *ptr;
  operator ActiveEffect *() const { return ptr; }
};

struct EffectIterator {
  EffectSlot *current;
  EffectIterator(EffectSlot *p) : current(p) {}
  EffectIterator(const EffectIterator &rhs) : current(rhs.current) {}
  EffectIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const EffectIterator &rhs) const {
    return current != rhs.current;
  }
  EffectSlot &operator*() const { return *current; }
};
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase {
  EffectIterator begin() const {
    EffectSlot *p;
    if (!size)
      p = 0;
    else
      p = static_cast<EffectSlot *>(data);
    return EffectIterator(p);
  }
  EffectIterator end() const {
    EffectSlot *p;
    if (!size)
      p = 0;
    else
      p = static_cast<EffectSlot *>(data) + size;
    return EffectIterator(p);
  }
  template <class F> BSContainer::ForEachResult ForEach(F &visitor) {
    EffectIterator it = begin();
    const EffectIterator last = end();
    for (; it != last; ++it) {
      BSContainer::ForEachResult result = visitor(*it);
      if (result != BSContainer::Continue)
        return result;
    }
    return BSContainer::Continue;
  }
};
struct ActiveEffectList {
  EffectArray DataA;
  unsigned char ucIterating;
  template <class F> void ForEach(F &visitor) {
    ++ucIterating;
    DataA.ForEach(visitor);
    --ucIterating;
  }
};
class MagicItem;
class Actor;
class EffectItem {
public:
  bool EffectItem_Compare(const EffectItem *) const;
};
class TESBoundObject;
namespace MagicSystem {
enum CastingSource { kAny = 4 };
}
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle {
public:
  bool operator==(const BSPointerHandle &other) const {
    return handle.value == other.handle.value;
  }
  H handle;
  BSPointerHandle() { handle.value = 0; }
  BSPointerHandle(const BSPointerHandle &h) : handle(h.handle) {}
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class MagicTarget {
public:
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual ActiveEffectList *GetActiveEffectList();
  template <class Visitor> void ForEachActiveEffect(Visitor &visit) {
    ActiveEffectList *list = GetActiveEffectList();
    if (list) {
      list->ForEach(visit);
    }
  }
  void MagicTarget_QueueSpellDispel(const MagicItem *, ActorHandle, const EffectSlot &);
  struct DispelFromBoundObject;
  struct SpellDispelData;
  SpellDispelData *pPostUpdateDispelList;
  unsigned char ucFlags;
  bool IsUpdating() const { return (ucFlags & 1) != 0; }
  void Dispel(const MagicItem *, ActorHandle, const TESBoundObject *,
              const EffectItem *, MagicSystem::CastingSource);
};

class ActiveEffect {
public:
  void ActiveEffect_Dispel(bool);
  char controller[0x38];
  ActorHandle hCaster;
  char effectState[12];
  const MagicItem *pSpell;
  const EffectItem *pEffect;
  MagicTarget *pTarget;
  const TESBoundObject *pSource;
  char elapsedState[0x1c];
  unsigned uiFlags;
  char conditionState[8];
  MagicSystem::CastingSource eCastingSource;
  bool hasFlag(unsigned bit) const { return (uiFlags >> bit) & 1; }
};
extern ActorHandle BSUntypedPointerHandle_hNull;

struct MagicTarget::DispelFromBoundObject {
  const MagicItem *pSpell;
  ActorHandle hCaster;
  const TESBoundObject *pObject;
  const EffectItem *pEffectItem;
  MagicTarget *pTarget;
  MagicSystem::CastingSource eOnlyThisSource;
  BSContainer::ForEachResult operator()(const EffectSlot &entry) {

    if (entry && !entry->hasFlag(18) && entry->pSpell == pSpell &&
        (hCaster == BSUntypedPointerHandle_hNull || entry->hCaster == hCaster) &&
        (!pObject || pObject == entry->pSource) &&
        (!pEffectItem || !pEffectItem->EffectItem_Compare(entry->pEffect)) &&
        (eOnlyThisSource == MagicSystem::kAny ||
         entry->eCastingSource == eOnlyThisSource)) {
      if (pTarget->IsUpdating()) {
        pTarget->MagicTarget_QueueSpellDispel(pSpell, hCaster, entry);
      } else
        entry->ActiveEffect_Dispel(true);
    }
    return BSContainer::Continue;
  }
};

// src: PC_PDB_2019 0x140c6b370
void MagicTarget::Dispel(const MagicItem *apSpell, ActorHandle ahCaster,
                         const TESBoundObject *apSourceObject,
                         const EffectItem *apSourceEffect,
                         MagicSystem::CastingSource aeSource) {
  DispelFromBoundObject visit;
  visit.pSpell = apSpell;
  visit.hCaster = ahCaster;
  visit.pObject = apSourceObject;
  visit.pEffectItem = apSourceEffect;
  visit.pTarget = this;
  visit.eOnlyThisSource = aeSource;

  ForEachActiveEffect(visit);
}
}   // namespace f4m_140c6b370

// @f4 0x140c6b4b0
// MagicTarget::Dispel   magictarget.cpp:1120
namespace f4m_140c6b4c0 {
// src: PC_PDB_2019 0x140c6b4c0
// Walks active effects with a match functor; returns whether any effect was dispelled.

class MagicItem;
class ActiveEffect;
class Actor;
class MagicTarget;
class ActiveEffectList;

template <unsigned int FREE_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
	BSUntypedPointerHandle() : m_bits(0) {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_bits(other.m_bits) {}
	unsigned int m_bits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
	BSPointerHandle() {}
	BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct DispelMatchFunctor {
	const MagicItem** ppSpell;
	ActorHandle* pCaster;
	ActiveEffect** ppActiveEffect;
	unsigned char* pContinue;
	MagicTarget* pTarget;
	bool* pResult;
};

int lambda_05ee6a9e_op_call(DispelMatchFunctor* apFunctor, ActiveEffect** apEntry);

class ActiveEffectList {
public:
	bool empty() const { return uiSize == 0; }
	ActiveEffect** begin() const
	{
		return empty() ? 0 : static_cast<ActiveEffect**>(pData);
	}
	ActiveEffect** end() const
	{
		return empty() ? 0 : static_cast<ActiveEffect**>(pData) + uiSize;
	}

	void* pData;
	unsigned int uiCapacity;
	unsigned int uiPad0;
	unsigned int uiSize;
	unsigned int uiPad1;
	unsigned char ucIterating;
};

class MagicTarget {
public:
	virtual void Unk_00();
	virtual void Unk_01();
	virtual void Unk_02();
	virtual void Unk_03();
	virtual void Unk_04();
	virtual void Unk_05();
	virtual void Unk_06();
	virtual ActiveEffectList* GetActiveEffectList();

	bool Dispel(const MagicItem* apSpell, ActorHandle ahCaster, ActiveEffect* apActiveEffect);

	void* pPostUpdateDispelList;
	unsigned char ucFlags;
};

static_assert(offsetof(ActiveEffectList, uiSize) == 0x10, "uiSize");
static_assert(offsetof(ActiveEffectList, ucIterating) == 0x18, "ucIterating");
static_assert(sizeof(DispelMatchFunctor) == 0x30, "functor");

bool MagicTarget::Dispel(const MagicItem* apSpell, ActorHandle ahCaster, ActiveEffect* apActiveEffect)
{
	bool bResult = false;
	unsigned char ucContinue = 1;

	DispelMatchFunctor functor;
	functor.ppSpell = &apSpell;
	functor.pCaster = &ahCaster;
	functor.ppActiveEffect = &apActiveEffect;
	functor.pContinue = &ucContinue;
	functor.pTarget = this;
	functor.pResult = &bResult;

	ActiveEffectList* pList = GetActiveEffectList();
	if (pList) {
		++pList->ucIterating;

		ActiveEffect** pBegin = pList->begin();
		ActiveEffect** pEnd = pList->end();
		for (; pBegin != pEnd; ++pBegin) {
			if (lambda_05ee6a9e_op_call(&functor, pBegin) != 1) {
				break;
			}
		}

		--pList->ucIterating;
	}

	return bResult;
}
}   // namespace f4m_140c6b4c0

// @f4 0x140c6b570
// MagicTarget::Dispel   magictarget.cpp:1167
namespace f4m_140c6b580 {
struct ArgumentRefs {
    void** second;
    void** third;
    void** first;
    void** fourth;
};

struct ScopedTarget {
    uint8_t unk00[0x18];
    uint8_t depth;
};

void BSTArray_ForEach(ScopedTarget* target, ArgumentRefs* arguments);

class TargetSource {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual ScopedTarget* GetTarget();

    void MagicTarget_Dispel(void* first, void* second, void* third, void* fourth);
};

// Forwards the four arguments by reference to the current target.
void TargetSource::MagicTarget_Dispel(void* first, void* second, void* third, void* fourth) {
    ArgumentRefs arguments;
    arguments.second = &second;
    arguments.third = &third;
    arguments.first = &first;
    arguments.fourth = &fourth;
    ScopedTarget* target = GetTarget();
    if (target) {
        ++target->depth;
        BSTArray_ForEach(target, &arguments);
        --target->depth;
    }
}
}   // namespace f4m_140c6b580

// @f4 0x140c6b5e0
// MagicTarget::Dispel   magictarget.cpp:1190
namespace f4m_140c6b5f0 {
// MagicTarget::Dispel: dispels every active effect whose spell is of the given type; with the poison type, alchemy
// items flagged as poison count too.

class Actor;
namespace MagicSystem
{
    enum SpellType
    {
        kSpell = 0,
        kDisease = 1,
        kPower = 2,
        kLesserPower = 3,
        kAbility = 4,
        kPoison = 5,
        kEnchantment = 6,
        kAlchemy = 7
    };
}

class MagicItem
{
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual MagicSystem::SpellType GetSpellType() const;   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual bool IsPoison() const;                          // slot 117 (+0x3a8)
};

class AlchemyItem : public MagicItem
{
};

class EffectItem
{
public:
    bool Compare(const EffectItem* apOther) const;
};

class ActiveEffect
{
public:
    bool IsCaster(const Actor* apCaster) const;
    void Dispel(bool abForce);

    MagicItem* QSpell() const { return *reinterpret_cast<MagicItem* const*>(reinterpret_cast<const char*>(this) + 0x48); }
    EffectItem* QEffect() const { return *reinterpret_cast<EffectItem* const*>(reinterpret_cast<const char*>(this) + 0x50); }
    float& QElapsedSeconds() { return *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x78); }
    unsigned int QFlags() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x84); }
    bool QDispelled() const { return ((QFlags() >> 18) & 1) != 0; }
};

template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
    struct iterator
    {
        T* p;
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        T* operator->() const { return p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& r) const { return p != r.p; }
    };
    iterator ibegin() { return iterator(begin()); }
    iterator iend() { return iterator(end()); }
};

class ActiveEffectList
{
public:
    BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator> DataA;   // 00
    unsigned char ucIterating;                                               // 18
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual ActiveEffectList* GetActiveEffectList();   // slot 7 (+0x38)

    void Dispel(MagicSystem::SpellType aeSpellType);
};

// src: PC_PDB_2019 0x140c6b5f0
void MagicTarget::Dispel(MagicSystem::SpellType aeSpellType)
{
    ActiveEffectList* pList = GetActiveEffectList();
    if (pList)
    {
        ++pList->ucIterating;
        typedef BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator>::iterator It;
        for (It it = pList->DataA.ibegin(), itEnd = pList->DataA.iend(); it != itEnd; ++it)
        {
            ActiveEffect* pEffect = it->get();
            if (pEffect && !pEffect->QDispelled())
            {
                MagicItem* pSpell = pEffect->QSpell();
                AlchemyItem* pAlchemy = pSpell->GetSpellType() == MagicSystem::kAlchemy ? static_cast<AlchemyItem*>(pEffect->QSpell()) : 0;
                bool bPoison = pAlchemy ? pAlchemy->IsPoison() : false;
                if (pEffect->QSpell()->GetSpellType() == aeSpellType || (bPoison && aeSpellType == MagicSystem::kPoison))
                    pEffect->Dispel(true);
            }
        }
        --pList->ucIterating;
    }
}
}   // namespace f4m_140c6b5f0

// @f4 0x140c6b6e0
// MagicTarget::Dispel   magictarget.cpp:1218
namespace f4m_140c6b6f0 {
class Object;
struct Localm28;
struct Result0;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual Result0* V7();
};

struct Localm28
{
	void* p0;
	void* p8;
	Object* p10;
	char pad18[0x8];
};

struct Result0
{
	char pad00[0x18];
	unsigned char u18;
};

unsigned __int64 BSTArray_ForEach_2(Result0*, void*);

unsigned __int64 MagicTarget_Dispel_2(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Localm28 kLocalm28;
	kLocalm28.p10 = apThis;
	kLocalm28.p0 = &auiArg2;
	kLocalm28.p8 = &auiArg1;
	Result0* r0 = apThis->V7();
	unsigned __int64 v0;
	v0 = (unsigned __int64)r0;
	if (r0)
	{
	++r0->u18;
	unsigned __int64 r1 = BSTArray_ForEach_2(r0, &kLocalm28);
	--r0->u18;
	v0 = r1;
	}
	return v0;
}
}   // namespace f4m_140c6b6f0

// @f4 0x140c6b740
// MagicTarget::Dispel   magictarget.cpp:1237
namespace f4m_140c6b750 {
class ActiveEffect;
class EffectSetting;
class MagicItem;

class ActiveEffectList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t unknown14;
    uint8_t traversalCount;

    class iterator
    {
    public:
        iterator(ActiveEffect** apEntry) : entry(apEntry) {}
        ActiveEffect*& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        ActiveEffect** entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data));
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data) + size);
    }
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual ActiveEffectList* GetActiveEffectList();

    void Dispel(const EffectSetting* apSetting, MagicItem* apSpellException);

private:
    void QueueRemoveEffect(ActiveEffect& arEffect);
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    EffectSetting* QEffectSetting() const;
    void Dispel(bool abForce);

    bool IsInactive() const
    {
        return ((uiFlags >> 18) & 1) != 0;
    }

    uint64_t unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40;
    MagicItem* pSpell;
    uint64_t unknown50, unknown58, unknown60, unknown68, unknown70;
    uint64_t unknown78;
    uint32_t unknown80;
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140c6b750
void MagicTarget::Dispel(const EffectSetting* apSetting, MagicItem* apSpellException)
{
    ActiveEffectList* effects = GetActiveEffectList();
    if (effects) {
        ++effects->traversalCount;
        for (ActiveEffect* effect : *effects) {
            if (effect && !effect->IsInactive() && effect->QEffectSetting() == apSetting &&
                effect->pSpell != apSpellException) {
                effect->Dispel(true);
                QueueRemoveEffect(*effect);
            }
        }
        --effects->traversalCount;
    }
}
}   // namespace f4m_140c6b750

// @f4 0x140c6b810
// MagicTarget::Dispel   magictarget.cpp:1255
namespace f4m_140c6b820 {
class Object;
struct Localm28;
struct Result0;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual Result0* V7();
};

struct Localm28
{
	void* p0;
	void* p8;
	Object* p10;
	char pad18[0x8];
};

struct Result0
{
	char pad00[0x18];
	unsigned char u18;
};

unsigned __int64 BSTArray_ForEach_3(Result0*, void*);

unsigned __int64 MagicTarget_Dispel_3(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	Localm28 kLocalm28;
	kLocalm28.p10 = apThis;
	kLocalm28.p0 = &auiArg2;
	kLocalm28.p8 = &auiArg1;
	Result0* r0 = apThis->V7();
	unsigned __int64 v0;
	v0 = (unsigned __int64)r0;
	if (r0)
	{
	++r0->u18;
	unsigned __int64 r1 = BSTArray_ForEach_3(r0, &kLocalm28);
	--r0->u18;
	v0 = r1;
	}
	return v0;
}
}   // namespace f4m_140c6b820

// @f4 0x140c6b870
// MagicTarget::Dispel   magictarget.cpp:1295
namespace f4m_140c6b880 {
// src: PC_PDB_2019 0x140c6b880
// Dispels every active effect; when deleting, also sets flag bit 31 first.

class ActiveEffect;
class MagicTarget;

class ActiveEffect {
public:
	virtual void Unk_00();
	void Dispel(bool abNow);

	char _pad08[0x84 - 8];
	unsigned int uiFlags;
};

class ActiveEffectList {
public:
	bool empty() const { return uiSize == 0; }
	ActiveEffect** begin() const
	{
		return empty() ? 0 : static_cast<ActiveEffect**>(pData);
	}
	ActiveEffect** end() const
	{
		return empty() ? 0 : static_cast<ActiveEffect**>(pData) + uiSize;
	}

	void* pData;
	unsigned int uiCapacity;
	unsigned int uiPad0;
	unsigned int uiSize;
	unsigned int uiPad1;
	unsigned char ucIterating;
};

class MagicTarget {
public:
	virtual void Unk_00();
	virtual void Unk_01();
	virtual void Unk_02();
	virtual void Unk_03();
	virtual void Unk_04();
	virtual void Unk_05();
	virtual void Unk_06();
	virtual ActiveEffectList* GetActiveEffectList();

	void Dispel(bool abDeleting);

	void* pPostUpdateDispelList;
	unsigned char ucFlags;
};

static_assert(offsetof(ActiveEffect, uiFlags) == 0x84, "uiFlags");
static_assert(offsetof(ActiveEffectList, uiSize) == 0x10, "uiSize");
static_assert(offsetof(ActiveEffectList, ucIterating) == 0x18, "ucIterating");

void MagicTarget::Dispel(bool abDeleting)
{
	ActiveEffectList* pList = GetActiveEffectList();
	if (!pList) {
		return;
	}

	++pList->ucIterating;

	ActiveEffect** pBegin = pList->begin();
	ActiveEffect** pEnd = pList->end();
	for (; pBegin != pEnd; ++pBegin) {
		ActiveEffect* pEffect = *pBegin;
		if (!pEffect) {
			continue;
		}
		if (abDeleting) {
			pEffect->uiFlags |= 0x80000000u;
		}
		pEffect->Dispel(true);
	}

	--pList->ucIterating;
}
}   // namespace f4m_140c6b880

// @f4 0x140c6b900
// MagicTarget::DispelAllSpells   magictarget.cpp:1373
namespace f4m_140c6b910 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

class MagicItem;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, 8 bytes)
template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (ActiveEffect: its spell at 0x48)
class ActiveEffect
{
public:
    void Dispel(bool abForce);
    MagicItem* GetSpell() const { return pSpell; }

    char cActiveEffect[0x48];
    MagicItem* pSpell;
};

// The active effects of a magic target; the counter keeps the list from changing while it is walked.
// src: layout from the offsets this function reads (the effects, then the counter at 0x18)
class ActiveEffectList
{
public:
    template <class F>
    void ForEachActiveEffect(const F& arFunctor)
    {
        ++ucIterating;
        kEffects.ForEach(arFunctor);
        --ucIterating;
    }

    BSTArray<BSTSmartPointer<ActiveEffect> > kEffects;
    unsigned char ucIterating;
};

bool GetEffectsDispel_f(MagicItem* apSpell);   // `anonymous namespace'::GetEffectsDispel

// src: PC_PDB_2019 (MagicTarget, 24 bytes)
class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual ActiveEffectList* GetActiveEffectList();   // slot 7 (+0x38)

    void DispelAllSpells(bool abNow);

    void* pPostUpdateDispelList;
    unsigned char ucFlags;
};

// The lambda in MagicTarget.cpp: dispels an effect whose spell can be dispelled.
class DispelEffectFunctor
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& aspEffect) const
    {
        MagicItem* pSpell = aspEffect.get() ? aspEffect->GetSpell() : 0;
        if (pSpell && GetEffectsDispel_f(pSpell))
            aspEffect->Dispel(rbNow);
        return BSContainer::Continue;
    }

    const bool& rbNow;
};

// Dispels every active effect whose spell can be dispelled.
// src: PC_PDB_2019 0x140c6b910
void MagicTarget::DispelAllSpells(bool abNow)
{
    ActiveEffectList* pList = GetActiveEffectList();
    if (pList)
    {
        const DispelEffectFunctor func = { abNow };
        pList->ForEachActiveEffect(func);
    }
}
}   // namespace f4m_140c6b910

// @f4 0x140c6b9a0
// MagicTarget::IsSpellTarget   magictarget.cpp:294
namespace f4m_140c6b9b0 {
// src: PC_PDB_2019 0x140c6b9b0
// True when an active effect's spell matches and its effect item is not a usage-monitor setting.

class MagicItem;
class EffectItem;
class ActiveEffect;
class MagicTarget;

class Effect {
public:
	bool MatchesReferenceEffectSetting() const;
};

class EffectItem : public Effect {
};

class ActiveEffect {
public:
	virtual void Unk_00();

	char _pad08[0x48 - 8];
	MagicItem* pSpell;
	EffectItem* pEffect;
};

class ActiveEffectList {
public:
	bool empty() const { return uiSize == 0; }
	ActiveEffect** begin() const
	{
		return empty() ? 0 : static_cast<ActiveEffect**>(pData);
	}
	ActiveEffect** end() const
	{
		return empty() ? 0 : static_cast<ActiveEffect**>(pData) + uiSize;
	}

	void* pData;
	unsigned int uiCapacity;
	unsigned int uiPad0;
	unsigned int uiSize;
	unsigned int uiPad1;
	unsigned char ucIterating;
};

class MagicTarget {
public:
	virtual void Unk_00();
	virtual void Unk_01();
	virtual void Unk_02();
	virtual void Unk_03();
	virtual void Unk_04();
	virtual void Unk_05();
	virtual void Unk_06();
	virtual ActiveEffectList* GetActiveEffectList();

	bool IsSpellTarget(MagicItem* apSpell);

	void* pPostUpdateDispelList;
	unsigned char ucFlags;
};

static_assert(offsetof(ActiveEffect, pSpell) == 0x48, "pSpell");
static_assert(offsetof(ActiveEffect, pEffect) == 0x50, "pEffect");
static_assert(offsetof(ActiveEffectList, uiSize) == 0x10, "uiSize");
static_assert(offsetof(ActiveEffectList, ucIterating) == 0x18, "ucIterating");

bool MagicTarget::IsSpellTarget(MagicItem* apSpell)
{
	bool bFound = false;
	ActiveEffectList* pList = GetActiveEffectList();
	if (pList) {
		++pList->ucIterating;

		ActiveEffect** pBegin = pList->begin();
		ActiveEffect** pEnd = pList->end();
		for (; pBegin != pEnd; ++pBegin) {
			bFound = false;
			ActiveEffect* pEffect = *pBegin;
			if (pEffect) {
				if (pEffect->pSpell == apSpell) {
					if (!pEffect->pEffect->MatchesReferenceEffectSetting()) {
						bFound = true;
						break;
					}
				}
			}
		}

		--pList->ucIterating;
	}
	return bFound;
}
}   // namespace f4m_140c6b9b0

// @f4 0x140c6ba50
// MagicTarget::IsSpellTypeTarget   magictarget.cpp:321
namespace f4m_140c6ba60 {
class DispatchInterface140c6ba60_12 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BSTArray_ForEach_4(uint64_t, uint64_t);

uint64_t MagicTarget_IsSpellTypeTarget(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint8_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    localState1.value1 = static_cast<uint32_t>(arg2);
    localState1.value2 = 0;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140c6ba60_12*>(arg1)->Invoke();
    if (!(callResult1 == 0)) {
        *reinterpret_cast<uint8_t*>(callResult1 + 0x18) = (*reinterpret_cast<const uint8_t*>(callResult1 + 0x18) + 1);
        BSTArray_ForEach_4(callResult1, reinterpret_cast<uintptr_t>(&localState1));
        *reinterpret_cast<uint8_t*>(callResult1 + 0x18) = (*reinterpret_cast<const uint8_t*>(callResult1 + 0x18) - 1);
        const uint8_t value8 = localState1.value2;
        return static_cast<uint64_t>(static_cast<uint32_t>(value8));
    }
    return callResult1;
}
}   // namespace f4m_140c6ba60

// @f4 0x140c6baa0
// MagicTarget::IsLastEffect   magictarget.cpp:334
namespace f4m_140c6bab0 {
// A reference effect; only the reference-setting test is needed here.
// src: RTTI (Effect)
class Effect
{
};

// The entry that carries the effect.  src: reasoned name
struct EffectEntry
{
    uint8_t m_auGap00[0x50];  // 0x00
    Effect* m_pEffect;        // 0x50
};

// A reference-counted hit-manager object returned by the context.  src: reasoned name
struct RefObject
{
    uint8_t m_auGap00[0x18];  // 0x00
    uint8_t m_uRefCount;      // 0x18
};

// The per-object visitor state passed to the hit manager.  src: reasoned name
struct ApplyContext
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual RefObject* GetHitManager();

    uint8_t m_auGap08[0x20];  // 0x08
};

// The filter state the hit manager walks with.  src: reasoned name
struct HitFilter
{
    void** m_ppTarget;      // 0x00
    EffectEntry** m_ppEntry; // 0x08
    bool* m_pResult;        // 0x10
};

extern "C" bool EffectItem_IsUsageMonitorEffect(Effect* effect);
extern "C" void BSTArray_ForEach_5(RefObject* hitManager, void** filter);

// Applies the entry's effect through the hit manager unless its settings match.
// src: reasoned name
bool MagicTarget_IsLastEffect(ApplyContext* self, void* target, EffectEntry* entry)
{
    bool result = false;

    if (EffectItem_IsUsageMonitorEffect(entry->m_pEffect))
        return result;

    result = true;

    HitFilter filter;
    filter.m_ppTarget = &target;
    filter.m_ppEntry = &entry;
    filter.m_pResult = &result;

    RefObject* hitManager = self->GetHitManager();

    if (hitManager != NULL)
    {
        ++hitManager->m_uRefCount;
        BSTArray_ForEach_5(hitManager, (void**)&filter);
        --hitManager->m_uRefCount;
    }

    return result;
}
}   // namespace f4m_140c6bab0

// @f4 0x140c6bb20
// MagicTarget::IsEnchantmentTarget   magictarget.cpp:378
namespace f4m_140c6bb30 {
class EnchantmentItem;
class NiNode;

// src: RTTI and the TESForm base of the enchantable object
class TESBoundObject : public TESForm {};

// src: RTTI and the base relationship used by enchantment effects
class MagicItem : public TESBoundObject {};
class EnchantmentItem : public MagicItem {};

// src: PC_PDB_2019 GetFormEnchanting and RTTI
class TESEnchantableForm : public BaseFormComponent
{
public:
    EnchantmentItem* pFormEnchanting;
};

// src: PC_PDB_2019 iterator name and the array traversal
template <class Item>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const Item* current) : current(current) {}
    bool operator!=(const BSTArrayConstIterator& other) const { return current != other.current; }
    BSTArrayConstIterator& operator++() { ++current; return *this; }
    const Item& operator*() const { return *current; }

private:
    const Item* current;
};

// src: reasoned from the empty-array sentinel and the shared array layout
template <class Item>
class EffectArray : public BSTArray<Item*, BSTArrayHeapAllocator>
{
public:
    BSTArrayConstIterator<Item*> begin() const { return this->size == 0 ? nullptr : static_cast<Item**>(this->data); }
    BSTArrayConstIterator<Item*> end() const { return this->size == 0 ? nullptr : static_cast<Item**>(this->data) + this->size; }

    template <class Visitor>
    void ForEach(const Visitor& visit)
    {
        auto item = begin();
        auto last = end();
        for (; item != last; ++item)
        {
            if (visit(*item))
                break;
        }
    }
};

// src: RTTI and the instance enchantment array returned by the virtual accessor
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    virtual void* GetKeywordData();
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual void* GetBlockBashData();
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual EffectArray<EnchantmentItem>* GetEnchantmentArray() const;
};

// src: PC_PDB_2019 GetInstanceData and GetEnchantment
class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
    EnchantmentItem* GetEnchantment() const;
};

// src: reasoned from the sound handle, effect controller and caster used by ActiveEffect
struct BSSoundHandle
{
    unsigned int soundID;
    bool assumeSuccess;
    unsigned int state;
};

class ActiveEffectReferenceEffectController
{
public:
    virtual ~ActiveEffectReferenceEffectController();
    ActiveEffect* activeEffect;
    NiPoint3 explosionLocation;
    bool useExplosionLocation;
};

class ActiveEffect : public BSIntrusiveRefCounted
{
public:
    virtual ~ActiveEffect();
    ActiveEffectReferenceEffectController hitEffectController;
    BSSoundHandle persistentSound;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > caster;
    NiNode* sourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
};

// src: PC_PDB_2019 ActiveEffectList and the iteration counter used during traversal
class ActiveEffectList
{
public:
    EffectArray<ActiveEffect> effects;
    unsigned char iterationDepth;
};

// src: MagicTarget virtual layout and the active-effect traversal
class MagicTargetEffectListSource
{
public:
    virtual ~MagicTargetEffectListSource();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void BeforeEffectTraversal();
    virtual ActiveEffectList* GetActiveEffectList();
};

// src: reasoned from the enchantment callback's captures
struct EnchantmentVisitor
{
    MagicTarget* target;
    bool* found;
    TESBoundObject** source;
};

void lambda_8cf0d581_op_call(const EnchantmentVisitor* visitor, EnchantmentItem* enchantment);

// src: PC_PDB_2019 0x140c6bb30
bool MagicTarget_IsEnchantmentTarget(MagicTarget* target, TESBoundObject* apEnchantmentSource, ExtraDataList* apExtra)
{
    bool bfound = false;
    if (apEnchantmentSource != nullptr)
    {
        TBO_InstanceData* instanceData;
        if (apExtra != nullptr)
            instanceData = apExtra->GetInstanceData();
        else
            instanceData = nullptr;

        const EnchantmentVisitor visitor = { target, &bfound, &apEnchantmentSource };
        auto isEnchantmentActive = [target, &bfound, &apEnchantmentSource](EnchantmentItem* enchantment) {
            if (enchantment != nullptr)
            {
                ActiveEffectList* effectList = reinterpret_cast<MagicTargetEffectListSource*>(target)->GetActiveEffectList();
                if (effectList != nullptr)
                {
                    ++effectList->iterationDepth;
                    auto effect = effectList->effects.begin();
                    auto last = effectList->effects.end();
                    for (; effect != last; ++effect)
                    {
                        ActiveEffect* activeEffect = *effect;
                        bfound = activeEffect != nullptr && activeEffect->pSpell == enchantment &&
                                 (*effect)->pSource == apEnchantmentSource;
                        if (bfound)
                            break;
                    }
                    --effectList->iterationDepth;
                }
            }
            return bfound;
        };

        TESEnchantableForm* form = dynamic_cast<TESEnchantableForm*>(static_cast<TESForm*>(apEnchantmentSource));
        if (form != nullptr)
        {
            if (instanceData != nullptr || (apExtra != nullptr && (instanceData = apExtra->GetInstanceData()) != nullptr))
            {
                EffectArray<EnchantmentItem>* enchantments = instanceData->GetEnchantmentArray();
                if (enchantments != nullptr)
                    enchantments->ForEach(isEnchantmentActive);
            }

            EnchantmentItem* enchantment = form->pFormEnchanting;
            if (enchantment == nullptr && apExtra != nullptr)
                enchantment = apExtra->GetEnchantment();
            lambda_8cf0d581_op_call(&visitor, enchantment);
        }
    }
    return bfound;
}
}   // namespace f4m_140c6bb30

// @f4 0x140c6bd10
// MagicTarget::HasEffect   magictarget.cpp:407
namespace f4m_140c6bd20 {
class ActiveEffect;
class EffectSetting;

class ActiveEffectList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t unknown14;
    uint8_t traversalCount;

    ActiveEffect** begin() const
    {
        return !size ? nullptr : static_cast<ActiveEffect**>(data);
    }

    ActiveEffect** end() const
    {
        return !size ? nullptr : static_cast<ActiveEffect**>(data) + size;
    }
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual ActiveEffectList* GetActiveEffectList();

    bool HasEffect(const EffectSetting* apSetting);
};

class ActiveEffect
{
public:
    EffectSetting* QEffectSetting() const;
};

// src: PC_PDB_2019 0x140c6bd20
bool MagicTarget::HasEffect(const EffectSetting* apSetting)
{
    bool found = false;
    ActiveEffectList* effects = GetActiveEffectList();
    if (effects) {
        ++effects->traversalCount;
        enum VisitResult { Continue, Stop };
        auto visit = [&found, apSetting](ActiveEffect* effect) {
            found = effect && effect->QEffectSetting() == apSetting;
            return found ? Stop : Continue;
        };
        for (ActiveEffect* effect : *effects) {
            if (visit(effect) == Stop)
                break;
        }
        --effects->traversalCount;
    }
    return found;
}
}   // namespace f4m_140c6bd20

// @f4 0x140c6be50
// MagicTarget::HasHostileEffect   magictarget.cpp:487
namespace f4m_140c6be60 {
struct CapturedQueryArgument {
  bool *result;
  void **argument;
};
extern void BSTArray_ForEach_6(void *processor,
                          const CapturedQueryArgument *capture);
// src: reasoned — runs a captured query while tracking the processor's
// recursion depth.
bool RunCapturedProcessorQuery(void *owner, void *argument) {
  bool result = false;
  CapturedQueryArgument capture = {&result, &argument};
  typedef void *(*GetProcessor)(void *);
  GetProcessor *methods = *static_cast<GetProcessor **>(owner);
  void *processor = methods[7](owner);
  if (processor) {
    uint8_t *depth = static_cast<uint8_t *>(processor) + 0x18;
    ++*depth;
    BSTArray_ForEach_6(processor, &capture);
    --*depth;
  }
  return result;
}
}   // namespace f4m_140c6be60

// @f4 0x140c6beb0
// MagicTarget::IsTakingHealthDamageFromActiveEffect   magictarget.cpp:1731
namespace f4m_140c6bec0 {
class ActiveEffect;

class ActiveEffectList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t unknown14;
    uint8_t traversalCount;

    ActiveEffect** begin() const
    {
        return !size ? nullptr : static_cast<ActiveEffect**>(data);
    }

    ActiveEffect** end() const
    {
        return !size ? nullptr : static_cast<ActiveEffect**>(data) + size;
    }
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual ActiveEffectList* GetActiveEffectList();

    bool IsTakingHealthDamageFromActiveEffect();
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual bool IsTakingHealthDamage();

    uint64_t unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40, unknown48, unknown50;
    uint64_t unknown58, unknown60, unknown68, unknown70, unknown78;
    uint32_t unknown80;
    uint32_t flags;

    bool IsActive() const
    {
        return static_cast<uint8_t>(~(flags >> 15)) & 1;
    }
};

// src: PC_PDB_2019 0x140c6bec0
bool MagicTarget::IsTakingHealthDamageFromActiveEffect()
{
    bool takingHealthDamage = false;
    ActiveEffectList* effects = GetActiveEffectList();
    if (effects) {
        ++effects->traversalCount;
        enum VisitResult { Continue, Stop };
        auto visit = [&takingHealthDamage](ActiveEffect* effect) {
            takingHealthDamage = effect && effect->IsActive() && effect->IsTakingHealthDamage();
            return takingHealthDamage ? Stop : Continue;
        };
        for (ActiveEffect* effect : *effects) {
            if (visit(effect) == Stop)
                break;
        }
        --effects->traversalCount;
    }
    return takingHealthDamage;
}
}   // namespace f4m_140c6bec0

// @f4 0x140c6bf60
// MagicTarget::IsTakingRadDamageFromActiveEffect   magictarget.cpp:1743
namespace f4m_140c6bf70 {
class ActiveEffect;

class ActiveEffectList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t unknown14;
    uint8_t traversalCount;

    ActiveEffect** begin() const
    {
        return !size ? nullptr : static_cast<ActiveEffect**>(data);
    }

    ActiveEffect** end() const
    {
        return !size ? nullptr : static_cast<ActiveEffect**>(data) + size;
    }
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual ActiveEffectList* GetActiveEffectList();

    bool IsTakingRadDamageFromActiveEffect();
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual bool IsTakingRadDamage();

    uint64_t unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40, unknown48, unknown50;
    uint64_t unknown58, unknown60, unknown68, unknown70, unknown78;
    uint32_t unknown80;
    uint32_t flags;

    bool IsActive() const
    {
        return static_cast<uint8_t>(~(flags >> 15)) & 1;
    }
};

// src: PC_PDB_2019 0x140c6bf70
bool MagicTarget::IsTakingRadDamageFromActiveEffect()
{
    bool takingRadDamage = false;
    ActiveEffectList* effects = GetActiveEffectList();
    if (effects) {
        ++effects->traversalCount;
        enum VisitResult { Continue, Stop };
        auto visit = [&takingRadDamage](ActiveEffect* effect) {
            takingRadDamage = effect && effect->IsActive() && effect->IsTakingRadDamage();
            return takingRadDamage ? Stop : Continue;
        };
        for (ActiveEffect* effect : *effects) {
            if (visit(effect) == Stop)
                break;
        }
        --effects->traversalCount;
    }
    return takingRadDamage;
}
}   // namespace f4m_140c6bf70

// @f4 0x140c6c010
// MagicTarget::GetEffectMagnitude   magictarget.cpp:505
namespace f4m_140c6c020 {
class EffectSetting;

class ActiveEffect
{
public:
    EffectSetting* QEffectSetting() const;
    float GetMagnitude() const;
};

template <class T>
struct BSTSmartPointer
{
    T* pObject;
    T* get() const { return pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase
{
    T* begin() { return size == 0 ? 0 : (T*)data; }
    T* end() { return size == 0 ? 0 : (T*)data + size; }
};

class ActiveEffectList
{
public:
    BSTArray<BSTSmartPointer<ActiveEffect> > DataA;
    unsigned char ucIterating;
};

class MagicTarget
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual ActiveEffectList* GetActiveEffectList();

    float GetEffectMagnitude(const EffectSetting* apSetting);
};

// src: PC_PDB_2019 0x140c6c020
float MagicTarget::GetEffectMagnitude(const EffectSetting* apSetting)
{
    float fMagnitude = 0.0f;
    ActiveEffectList* list = GetActiveEffectList();
    if (list)
    {
        ++list->ucIterating;
        BSTSmartPointer<ActiveEffect>* it = list->DataA.begin();
        BSTSmartPointer<ActiveEffect>* last = list->DataA.end();
        for (; it != last; ++it)
        {
            if (it->get() && it->get()->QEffectSetting() == apSetting)
            {
                fMagnitude = it->get()->GetMagnitude();
                break;
            }
        }
        --list->ucIterating;
    }
    return fMagnitude;
}
}   // namespace f4m_140c6c020

// @f4 0x140c6c0b0
// MagicTarget::GetUsageMonitorEffectMagnitude   magictarget.cpp:526
namespace f4m_140c6c0c0 {
// addr: 0x140c6c0c0
// src: reasoned; PC_PDB_2019 0x140c6c0c0 (MagicTarget GetUsageMonitorEffectMagnitude, param apSpell)

class MagicItem_140c6c0c0;

void* MagicItem_GetUsageMonitorEffect(void* apSpell);

class ActiveEffect_140c6c0c0 {
public:
    float ActiveEffect_GetMagnitude() const;
    uint8_t pad00[0x50];
    void* pSource;
};

template <class T>
class EffectArray_140c6c0c0 {
public:
    T* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
};

class ActiveEffectList_140c6c0c0 {
public:
    EffectArray_140c6c0c0<ActiveEffect_140c6c0c0*> effects;
    uint8_t cIterating;
};

class MagicTarget_140c6c0c0 {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual ActiveEffectList_140c6c0c0* GetActiveEffectList();
    bool MagicTarget_IsSpellTarget(MagicItem_140c6c0c0* apSpell);
    float MagicTarget_GetUsageMonitorEffectMagnitude(MagicItem_140c6c0c0* apSpell);
};

float MagicTarget_140c6c0c0::MagicTarget_GetUsageMonitorEffectMagnitude(MagicItem_140c6c0c0* apSpell)
{
    float fMagnitude = 0.0f;
    if (apSpell) {
        void* pIdentity = MagicItem_GetUsageMonitorEffect(apSpell);
        if (pIdentity && MagicTarget_IsSpellTarget(apSpell)) {
            ActiveEffectList_140c6c0c0* pList = GetActiveEffectList();
            if (pList) {
                ++pList->cIterating;
                ActiveEffect_140c6c0c0** pIt = pList->effects.uiSize == 0 ? 0 : pList->effects.pData;
                ActiveEffect_140c6c0c0** pEnd = pList->effects.uiSize == 0 ? 0 : pList->effects.pData + pList->effects.uiSize;
                for (; pIt != pEnd; ++pIt) {
                    ActiveEffect_140c6c0c0* pEffect = *pIt;
                    if (pEffect && pEffect->pSource == pIdentity) {
                        fMagnitude += pEffect->ActiveEffect_GetMagnitude();
                    }
                }
                --pList->cIterating;
            }
        }
    }
    return fMagnitude;
}
}   // namespace f4m_140c6c0c0

// @f4 0x140c6c190
// MagicTarget::HandleAddActiveEffect   magictarget.cpp:1814
namespace f4m_140c6c1a0 {
// addr: 0x140c6c1a0
// src: public name MagicTarget::HandleAddActiveEffect, PC_PDB_2019 0x140c6c1a0

struct MagicTarget_140c6c1a0;

struct ActiveEffect_140c6c1a0 {
    virtual void V00();
    virtual void V01();
    virtual void SetTarget(MagicTarget_140c6c1a0* apTarget);
};

struct ActiveEffectList_140c6c1a0 {
    ActiveEffect_140c6c1a0** pData;
    unsigned int uiCapacity;
    unsigned int uiPad;
    unsigned int uiSize;
};

struct ActiveEffectPtr_140c6c1a0 {
    ActiveEffect_140c6c1a0* p;
};

struct MagicTarget_140c6c1a0 {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual ActiveEffectList_140c6c1a0* GetActiveEffectList();
    virtual void V08();
    virtual void OnEffectAdded(ActiveEffect_140c6c1a0* apEffect);
};

// ActiveEffectList::Insert
extern void ActiveEffectList_Insert(ActiveEffectList_140c6c1a0* apList, ActiveEffect_140c6c1a0& arEffect);

void MagicTarget_HandleAddActiveEffect(MagicTarget_140c6c1a0* self, ActiveEffectPtr_140c6c1a0& arspEffect) {
    if (arspEffect.p) {
        arspEffect.p->SetTarget(self);
        ActiveEffectList_140c6c1a0* pList = self->GetActiveEffectList();
        if (pList) {
            ActiveEffect_140c6c1a0* pEffect = arspEffect.p;
            unsigned int uiIndex = 0xFFFFFFFF;
            for (unsigned int i = 0; i < pList->uiSize && uiIndex == 0xFFFFFFFF; ++i) {
                if (pList->pData[i] == pEffect) {
                    uiIndex = i;
                }
            }
            if (!(uiIndex < pList->uiSize)) {
                ActiveEffectList_Insert(pList, *pEffect);
            }
        }
        self->OnEffectAdded(arspEffect.p);
    }
}
}   // namespace f4m_140c6c1a0

// @f4 0x140c6c220
// MagicTarget::HandleRemoveActiveEffect   magictarget.cpp:1837
namespace f4m_140c6c230 {
struct ActiveEffectList;
class MagicTarget;

// Active effect: virtual slots through OnRemove (slot 3).  src: PDB 1.10.155
class ActiveEffect
{
public:
    virtual ~ActiveEffect() = 0;
    virtual void AdjustForPerks(void* apTarget, MagicTarget* apMagicTarget) = 0;
    virtual void OnAdd(MagicTarget* apTarget) = 0;
    virtual void OnRemove() = 0;
};

// Magic target interface; virtual slots through EffectRemoved (slot 10).  src: PDB 1.10.155
class MagicTarget
{
public:
    struct AddTargetData;

    virtual ~MagicTarget() = 0;
    virtual bool AddTarget(AddTargetData* apData) = 0;
    virtual void* GetTargetStatsObject() = 0;
    virtual bool MagicTargetIsActor() = 0;
    virtual bool IsInvulnerable() = 0;
    virtual void InvalidateCommandedActorEffect(ActiveEffect* apEffect) = 0;
    virtual bool CanAddActiveEffect() = 0;
    virtual ActiveEffectList* GetActiveEffectList() = 0;
    virtual float CheckResistance(const void* apSpell, void* apEffect, void* apSource) = 0;
    virtual void EffectAdded(ActiveEffect* apEffect) = 0;
    virtual void EffectRemoved(ActiveEffect* apEffect) = 0;
};

// Intrusive smart pointer holding the raw effect pointer.  src: PDB 1.10.155
struct ActiveEffectSmartPointer
{
    ActiveEffect* pPtr;
};

// ActiveEffectList::Remove
void ActiveEffectList_Remove(ActiveEffectList* apList, ActiveEffect* apEffect);

// MagicTarget::HandleRemoveActiveEffect  src: PDB 1.10.155
void MagicTarget_HandleRemoveActiveEffect(MagicTarget* apTarget, const ActiveEffectSmartPointer* arspEffect)
{
    ActiveEffect* pEffect = arspEffect->pPtr;
    if (pEffect != nullptr)
    {
        ActiveEffectList* pEffectList = apTarget->GetActiveEffectList();
        if (pEffectList != nullptr)
        {
            apTarget->EffectRemoved(pEffect);
            pEffect->OnRemove();
            ActiveEffectList_Remove(pEffectList, pEffect);
        }
    }
}
}   // namespace f4m_140c6c230

// @f4 0x140c6c280
// MagicTarget::HandleTransferEffect   magictarget.cpp:1847
namespace f4m_140c6c290 {
extern "C" void ActiveEffectList_Insert(void* self, void* arg);
extern "C" void ActiveEffectList_Remove(void* self, void* arg);

struct Cls_140c6c290 {
    void* vtable;
};

struct Cls_140c6c290_b {
    void* vtable;
};

struct Cls_140c6c290_c {
    uint8_t unk00[0x58];
    void* unk58;
    uint8_t unk60[0x24];
    uint32_t unk84;
};

extern "C" void MagicTarget_HandleTransferEffect(Cls_140c6c290* self, Cls_140c6c290_b** a2, Cls_140c6c290_b* a3)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* rsi = reinterpret_cast<void*(*)(Cls_140c6c290*)>(vtbl[7])(self);
    void** vtbl2 = *reinterpret_cast<void***>(a3);
    void* rax = reinterpret_cast<void*(*)(Cls_140c6c290_b*)>(vtbl2[7])(a3);
    Cls_140c6c290_c* rbx = *reinterpret_cast<Cls_140c6c290_c**>(a2);
    if (rsi != nullptr && rax != nullptr && rbx != nullptr) {
        rbx->unk84 &= 0xbfffffffU;
        ActiveEffectList_Insert(rax, rbx);
        ActiveEffectList_Remove(rsi, rbx);
        rbx->unk58 = a3;
    }
}
}   // namespace f4m_140c6c290

// @f4 0x140c6c300
// MagicTarget::IPostCreationModification::~IPostCreationModification   magictarget.cpp:545
namespace f4m_140c6c310 {
// The destructor of MagicTarget::IPostCreationModification: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace MagicTarget {
// src: RTTI
class IPostCreationModification {
public:
    virtual ~IPostCreationModification();
};
}

MagicTarget::IPostCreationModification::~IPostCreationModification()
{
}
}   // namespace f4m_140c6c310

// @f4 0x140c6c320
// MagicTarget::ResultsCollector::ReportResults   magictarget.cpp:173
namespace f4m_140c6c330 {
// src: PC_PDB_2019 0x140c6c330
class Actor;
class TESForm;
class MagicItem;
class MagicTarget;

class TESObjectREFR {
public:
    char pad[0xe0];
    TESForm* baseForm;                 // +0xe0
    char const* GetBaseFullName() const;  // ?GetBaseFullName@TESObjectREFR@@QEBAPEBDXZ
};

class Actor : public TESObjectREFR {
};

class TESFullName {
public:
    static unsigned int GetFullNameLength(TESForm* form);  // ?GetFullNameLength@TESFullName@@SAIPEAVTESForm@@@Z
};

namespace SendHUDMessage {
    void ShowHUDMessage(char const* a1, char const* a2, bool a3, bool a4);  // ?ShowHUDMessage@SendHUDMessage@@YAXPEBD0_N1@Z
}
using SendHUDMessage::ShowHUDMessage;

int FormatTextBuffer(char* buffer, unsigned __int64 size, char const* format, ...);  // ?FormatTextBuffer@@YAHPEAD_KPEBDZZ

extern "C" {
    extern Actor* TESObjectREFR_pPlayerRefr;
    extern char const* DAT_143732128;
}

class SpellExt {
public:
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual void unused6();
    virtual int Check();
    virtual char const* GetName();
};

class MagicItem {
public:
    virtual void unused000();
    virtual void unused001();
    virtual void unused002();
    virtual void unused003();
    virtual void unused004();
    virtual void unused005();
    virtual void unused006();
    virtual void unused007();
    virtual void unused008();
    virtual void unused009();
    virtual void unused010();
    virtual void unused011();
    virtual void unused012();
    virtual void unused013();
    virtual void unused014();
    virtual void unused015();
    virtual void unused016();
    virtual void unused017();
    virtual void unused018();
    virtual void unused019();
    virtual void unused020();
    virtual void unused021();
    virtual void unused022();
    virtual void unused023();
    virtual void unused024();
    virtual void unused025();
    virtual void unused026();
    virtual void unused027();
    virtual void unused028();
    virtual void unused029();
    virtual void unused030();
    virtual void unused031();
    virtual void unused032();
    virtual void unused033();
    virtual void unused034();
    virtual void unused035();
    virtual void unused036();
    virtual void unused037();
    virtual void unused038();
    virtual void unused039();
    virtual void unused040();
    virtual void unused041();
    virtual void unused042();
    virtual void unused043();
    virtual void unused044();
    virtual void unused045();
    virtual void unused046();
    virtual void unused047();
    virtual void unused048();
    virtual void unused049();
    virtual void unused050();
    virtual void unused051();
    virtual void unused052();
    virtual void unused053();
    virtual void unused054();
    virtual void unused055();
    virtual void unused056();
    virtual void unused057();
    virtual void unused058();
    virtual void unused059();
    virtual void unused060();
    virtual void unused061();
    virtual void unused062();
    virtual void unused063();
    virtual void unused064();
    virtual void unused065();
    virtual void unused066();
    virtual void unused067();
    virtual void unused068();
    virtual void unused069();
    virtual void unused070();
    virtual void unused071();
    virtual void unused072();
    virtual void unused073();
    virtual void unused074();
    virtual void unused075();
    virtual void unused076();
    virtual void unused077();
    virtual void unused078();
    virtual void unused079();
    virtual void unused080();
    virtual void unused081();
    virtual void unused082();
    virtual void unused083();
    virtual void unused084();
    virtual void unused085();
    virtual void unused086();
    virtual void unused087();
    virtual void unused088();
    virtual void unused089();
    virtual void unused090();
    virtual void unused091();
    virtual void unused092();
    virtual void unused093();
    virtual void unused094();
    virtual void unused095();
    virtual void unused096();
    virtual void unused097();
    virtual void unused098();
    virtual void unused099();
    virtual void unused100();
    virtual void unused101();
    virtual void unused102();
    virtual int NeedCheck();
    virtual void unused104();
    virtual void unused105();
    virtual void unused106();
    virtual int GetStatus();
    char pad[0x60];                    // +8 .. +0x67
    SpellExt ext;                      // +0x68
};

class MagicTarget {
public:
    Actor* GetTargetAsActor();         // ?GetTargetAsActor@MagicTarget@@QEAAPEAVActor@@XZ

    class ResultsCollector {
    public:
        MagicTarget* pTarget;          // +0
        Actor* pCaster;                // +8
        MagicItem* pSpell;             // +0x10
        unsigned short usImmunities;   // +0x18
        unsigned short usNonTrivials;  // +0x1a

        void ReportResults();
    };
};

void MagicTarget::ResultsCollector::ReportResults()
{
    if (!pCaster) return;
    if (!pTarget) return;
    if (!pSpell) return;
    if (pCaster != TESObjectREFR_pPlayerRefr) return;

    if (!pSpell->ext.Check()) return;
    if (pSpell->NeedCheck() == 0) {
        if (pSpell->GetStatus() == 1) return;
    }

    if (usImmunities == 0) return;
    if (usImmunities != usNonTrivials) return;

    Actor* actor = pTarget->GetTargetAsActor();
    if (!actor) return;
    if (TESFullName::GetFullNameLength(actor->baseForm) == 0) return;

    char msg[0x400];
    msg[0] = 0;
    MagicItem* spell = pSpell;
    SpellExt* ext = &spell->ext;
    char const* format = DAT_143732128;
    char const* spellName = ext->GetName();
    char const* name = actor->GetBaseFullName();
    FormatTextBuffer(msg, 0x400, format, name, spellName);
    if (msg[0] == 0) return;
    ShowHUDMessage(msg, 0, true, true);
}
}   // namespace f4m_140c6c330

// @f4 0x140c6c460
// MagicTarget::AddTargetData::CheckAddEffect   magictarget.cpp:672
namespace f4m_140c6c470 {
// src: PDB 1.10.155

class ActorValueInfo;
class TESObjectREFR;
class EffectItem;
class EffectSetting;

class EffectSetting
{
public:
    bool CheckConditions(TESObjectREFR* caster, TESObjectREFR* target);
    const ActorValueInfo* GetResistanceVariable() const;

    unsigned char unk_000[0x1A8];
    void* unk_1A8;
};

class TESObjectREFR
{
public:
    unsigned char unk_000[0x43C];
    unsigned int flags;
};

class EffectItem
{
public:
    virtual void unk_00();
    virtual void unk_08();
    virtual TESObjectREFR* GetCaster();
    virtual void unk_18();
    virtual bool IsHostile();
};

class Effect : public EffectItem
{
public:
    unsigned int GetHostileFlag() const;

    unsigned char unk_008[0x8];
    EffectSetting* effectSetting;
};

namespace ActiveEffectFactory
{
struct CheckTargetArgs
{
    EffectItem* item;
    TESObjectREFR* target;
    unsigned char unk_010[0x18];
    unsigned char unk_028;
};

bool CheckTargetOverride(EffectItem* item, CheckTargetArgs& args);
}  // namespace ActiveEffectFactory

float GetAdjustedNonnegativeAmount(const void* effect, void* target);

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;  // PlayerCharacter::Singleton

struct AddTargetCounter
{
    unsigned char unk_000[0x18];
    unsigned short unk_018;
    unsigned short unk_01A;
};

class MagicTarget
{
public:
    struct AddTargetData
    {
        unsigned char unk_000[0x10];
        Effect* effect;
        unsigned char unk_018[0x10];
        AddTargetCounter* counter;

        bool CheckAddEffect(ActiveEffectFactory::CheckTargetArgs& args, float magnitude);
    };
};

bool MagicTarget::AddTargetData::CheckAddEffect(ActiveEffectFactory::CheckTargetArgs& args, float magnitude)
{
    TESObjectREFR* caster = args.item->GetCaster();
    bool magnitudePositive = magnitude > 0.0f;

    if (args.target)
    {
        if (args.unk_028)
            args.target->flags |= 0x40000000;
        else
            args.target->flags &= 0xBFFFFFFF;
    }

    bool conditionsMet = !this->effect->effectSetting->unk_1A8
        || this->effect->effectSetting->CheckConditions(caster, args.target);

    if (args.target)
        args.target->flags &= 0xBFFFFFFF;

    if (this->counter)
    {
        if (GetAdjustedNonnegativeAmount(this->effect, args.target) > 0.0f)
        {
            if (!conditionsMet && caster != TESObjectREFR_pPlayerRefr)
            {
                ++this->counter->unk_018;
            }
            else if (!magnitudePositive)
            {
                Effect* effect = this->effect;
                EffectSetting* setting = effect->effectSetting;

                if (setting->GetResistanceVariable())
                    ++this->counter->unk_018;
            }

            ++this->counter->unk_01A;
        }
    }

    if (magnitudePositive)
    {
        if (!args.item->IsHostile() || !(unsigned char)this->effect->GetHostileFlag())
        {
            if (conditionsMet && ActiveEffectFactory::CheckTargetOverride(this->effect, args))
                return true;
        }
    }

    return false;
}
}   // namespace f4m_140c6c470

// @f4 0x140c6c5d0
// MagicTarget::AddTarget   magictarget.cpp:552
namespace f4m_140c6c5e0 {
extern unsigned BSUntypedPointerHandle_hNull;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
  BSPointerHandle() {}
  BSPointerHandle(const H &aHandle) : H(aHandle) {}
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry
    BSPointerHandleManager_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >>
         11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle,
                                                                       *this);
  }
};

class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned formFlags;
  unsigned formID;
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BSPointerHandle<TESObjectREFR> GetHandle() throw();
};
class ActorValueInfo;
class MagicItem;
class EffectItem;
class Actor : public TESObjectREFR {
public:
  virtual void UnkA001();
  virtual void UnkA002();
  virtual void UnkA003();
  virtual void UnkA004();
  virtual void UnkA005();
  virtual void UnkA006();
  virtual void UnkA007();
  virtual void UnkA008();
  virtual void UnkA009();
  virtual void UnkA00a();
  virtual void UnkA00b();
  virtual void UnkA00c();
  virtual void UnkA00d();
  virtual void UnkA00e();
  virtual void UnkA00f();
  virtual void UnkA010();
  virtual void UnkA011();
  virtual void UnkA012();
  virtual void UnkA013();
  virtual void UnkA014();
  virtual void UnkA015();
  virtual void UnkA016();
  virtual void UnkA017();
  virtual void UnkA018();
  virtual void UnkA019();
  virtual void UnkA01a();
  virtual void UnkA01b();
  virtual void UnkA01c();
  virtual void UnkA01d();
  virtual void UnkA01e();
  virtual void UnkA01f();
  virtual void UnkA020();
  virtual void UnkA021();
  virtual void UnkA022();
  virtual void UnkA023();
  virtual void UnkA024();
  virtual void UnkA025();
  virtual void UnkA026();
  virtual void UnkA027();
  virtual void UnkA028();
  virtual void UnkA029();
  virtual void UnkA02a();
  virtual void UnkA02b();
  virtual void UnkA02c();
  virtual void UnkA02d();
  virtual void UnkA02e();
  virtual void UnkA02f();
  virtual void UnkA030();
  virtual void UnkA031();
  virtual void UnkA032();
  virtual void UnkA033();
  virtual void UnkA034();
  virtual void UnkA035();
  virtual void UnkA036();
  virtual void UnkA037();
  virtual void UnkA038();
  virtual void UnkA039();
  virtual void UnkA03a();
  virtual void UnkA03b();
  virtual void UnkA03c();
  virtual void UnkA03d();
  virtual void UnkA03e();
  virtual void UnkA03f();
  virtual void UnkA040();
  virtual void UnkA041();
  virtual void UnkA042();
  virtual void UnkA043();
  virtual void UnkA044();
  virtual void UnkA045();
  virtual void UnkA046();
  virtual void UnkA047();
  virtual void UnkA048();
  virtual void UnkA049();
  virtual void UnkA04a();
  virtual void UnkA04b();
  virtual void UnkA04c();
  virtual void UnkA04d();
  virtual void UnkA04e();
  virtual void UnkA04f();
  virtual void UnkA050();
  virtual void UnkA051();
  virtual void UnkA052();
  virtual void UnkA053();
  virtual void UnkA054();
  virtual void UnkA055();
  virtual void UnkA056();
  virtual void UnkA057();
  virtual void UnkA058();
  virtual void UnkA059();
  virtual void UnkA05a();
  virtual void UnkA05b();
  virtual void UnkA05c();
  virtual void UnkA05d();
  virtual void UnkA05e();
  virtual void UnkA05f();
  virtual void UnkA060();
  virtual void UnkA061();
  virtual void UnkA062();
  virtual void UnkA063();
  virtual void UnkA064();
  virtual void UnkA065();
  virtual void UnkA066();
  virtual void UnkA067();
  virtual void UnkA068();
  virtual void UnkA069();
  virtual void UnkA06a();
  virtual void UnkA06b();
  virtual void UnkA06c();
  virtual void UnkA06d();
  virtual void UnkA06e();
  virtual void UnkA06f();
  virtual void UnkA070();
  virtual void UnkA071();
  virtual void UnkA072();
  virtual void UnkA073();
  virtual void UnkA074();
  virtual void UnkA075();
  virtual void UnkA076();
  virtual void UnkA077();
  virtual void UnkA078();
  virtual void UnkA079();
  virtual void UnkA07a();
  virtual void UnkA07b();
  virtual void UnkA07c();
  virtual void UnkA07d();
  virtual void UnkA07e();
  virtual void UnkA07f();
  virtual void UnkA080();
  virtual void UnkA081();
  virtual void UnkA082();
  virtual void UnkA083();
  virtual void UnkA084();
  virtual void UnkA085();
  virtual void UnkA086();
  virtual void UnkA087();
  virtual void UnkA088();
  virtual void UnkA089();
  virtual void UnkA08a();
  virtual void UnkA08b();
  virtual void UnkA08c();
  virtual void UnkA08d();
  virtual void UnkA08e();
  virtual void UnkA08f();
  virtual void UnkA090();
  virtual void UnkA091();
  virtual void UnkA092();
  virtual void UnkA093();
  virtual void UnkA094();
  virtual void UnkA095();
  virtual void UnkA096();
  virtual void UnkA097();
  virtual void UnkA098();
  virtual void UnkA099();
  virtual void UnkA09a();
  virtual void UnkA09b();
  virtual void UnkA09c();
  virtual void UnkA09d();
  virtual void UnkA09e();
  virtual void UnkA09f();
  virtual void UnkA0a0();
  virtual void UnkA0a1();
  virtual void UnkA0a2();
  virtual void UnkA0a3();
  virtual void UnkA0a4();
  virtual void UnkA0a5();
  virtual void UnkA0a6();
  virtual void UnkA0a7();
  virtual void UnkA0a8();
  virtual void UnkA0a9();
  virtual void UnkA0aa();
  virtual void UnkA0ab();
  virtual void UnkA0ac();
  virtual void UnkA0ad();
  virtual void UnkA0ae();
  virtual void UnkA0af();
  virtual void UnkA0b0();
  virtual void UnkA0b1();
  virtual void UnkA0b2();
  virtual void UnkA0b3();
  virtual void UnkA0b4();
  virtual void UnkA0b5();
  virtual void UnkA0b6();
  virtual void UnkA0b7();
  virtual void UnkA0b8();
  virtual void UnkA0b9();
  virtual void UnkA0ba();
  virtual void UnkA0bb();
  virtual void UnkA0bc();
  virtual void UnkA0bd();
  virtual void UnkA0be();
  virtual void UnkA0bf();
  virtual void UnkA0c0();
  virtual void UnkA0c1();
  virtual void UnkA0c2();
  virtual void UnkA0c3();
  virtual void UnkA0c4();
  virtual void UnkA0c5();
  virtual void UnkA0c6();
  virtual void UnkA0c7();
  virtual void UnkA0c8();
  virtual void UnkA0c9();
  virtual void UnkA0ca();
  virtual void UnkA0cb();
  virtual void UnkA0cc();
  virtual void UnkA0cd();
  virtual void UnkA0ce();
  virtual void UnkA0cf();
  virtual void UnkA0d0();
  virtual void UnkA0d1();
  virtual void UnkA0d2();
  virtual void UnkA0d3();
  virtual void UnkA0d4();
  virtual void UnkA0d5();
  virtual void UnkA0d6();
  virtual void UnkA0d7();
  virtual void UnkA0d8();
  virtual void UnkA0d9();
  virtual void UnkA0da();
  virtual void UnkA0db();
  virtual void UnkA0dc();
  virtual void UnkA0dd();
  virtual void UnkA0de();
  virtual void UnkA0df();
  virtual void UnkA0e0();
  virtual void UnkA0e1();
  virtual void UnkA0e2();
  virtual void UnkA0e3();
  virtual void UnkA0e4();
  virtual void UnkA0e5();
  virtual void UnkA0e6();
  virtual void UnkA0e7();
  virtual void UnkA0e8();
  virtual void UnkA0e9();
  virtual void UnkA0ea();
  virtual void UnkA0eb();
  virtual void UnkA0ec();
  virtual void UnkA0ed();
  virtual void UnkA0ee();
  virtual void UnkA0ef();
  virtual void UnkA0f0();
  virtual void UnkA0f1();
  virtual void UnkA0f2();
  virtual void UnkA0f3();
  virtual void UnkA0f4();
  virtual void UnkA0f5();
  virtual void UnkA0f6();
  virtual void UnkA0f7();
  virtual void UnkA0f8();
  virtual void UnkA0f9();
  virtual void UnkA0fa();
  virtual void UnkA0fb();
  virtual void UnkA0fc();
  virtual void UnkA0fd();
  virtual void UnkA0fe();
  virtual void UnkA0ff();
  virtual void UnkA100();
  virtual void UnkA101();
  virtual void UnkA102();
  virtual void UnkA103();
  virtual void UnkA104();
  virtual void UnkA105();
  virtual void UnkA106();
  virtual void UnkA107();
  virtual void UseSkill(ActorValueInfo *apSkill, float afAmount, TESForm *apSource);
};
namespace MagicSystem {
enum CastingType { kConstantEffect, kFireAndForget, kConcentration };
enum Delivery { kSelf };
}
class EffectSetting : public TESForm {
public:
  char settingData[0xf4 - sizeof(TESForm)];
  MagicSystem::Delivery eDelivery;
};
class EffectItem {
public:
  char itemData[0x10];
  EffectSetting *pEffectSetting;
};
class MagicItem : public TESForm {
public:
  struct SkillUsageData {
    EffectItem *pEffect;
    ActorValueInfo *pSkill;
    float fMagnitude;
    bool bCustom;
  };
  virtual void Unk001();
  virtual void Unk002();
  virtual void Unk003();
  virtual void Unk004();
  virtual void Unk005();
  virtual void Unk006();
  virtual void Unk007();
  virtual void Unk008();
  virtual void Unk009();
  virtual void Unk00a();
  virtual void Unk00b();
  virtual void Unk00c();
  virtual void Unk00d();
  virtual void Unk00e();
  virtual void Unk00f();
  virtual void Unk010();
  virtual void Unk011();
  virtual void Unk012();
  virtual void Unk013();
  virtual void Unk014();
  virtual void Unk015();
  virtual void Unk016();
  virtual void Unk017();
  virtual void Unk018();
  virtual void Unk019();
  virtual void Unk01a();
  virtual void Unk01b();
  virtual void Unk01c();
  virtual void Unk01d();
  virtual void Unk01e();
  virtual void Unk01f();
  virtual void Unk020();
  virtual void Unk021();
  virtual void Unk022();
  virtual void Unk023();
  virtual void Unk024();
  virtual void Unk025();
  virtual void Unk026();
  virtual void Unk027();
  virtual void Unk028();
  virtual void Unk029();
  virtual void Unk02a();
  virtual void Unk02b();
  virtual void Unk02c();
  virtual void Unk02d();
  virtual void Unk02e();
  virtual void Unk02f();
  virtual void Unk030();
  virtual void Unk031();
  virtual void Unk032();
  virtual void Unk033();
  virtual void Unk034();
  virtual void Unk035();
  virtual void Unk036();
  virtual void Unk037();
  virtual void Unk038();
  virtual void Unk039();
  virtual void Unk03a();
  virtual void Unk03b();
  virtual void Unk03c();
  virtual void Unk03d();
  virtual void Unk03e();
  virtual void Unk03f();
  virtual void Unk040();
  virtual void Unk041();
  virtual void Unk042();
  virtual void Unk043();
  virtual void Unk044();
  virtual void Unk045();
  virtual void Unk046();
  virtual void Unk047();
  virtual void Unk048();
  virtual void Unk049();
  virtual void Unk04a();
  virtual void Unk04b();
  virtual void Unk04c();
  virtual void Unk04d();
  virtual void Unk04e();
  virtual void Unk04f();
  virtual void Unk050();
  virtual void Unk051();
  virtual void Unk052();
  virtual void Unk053();
  virtual void Unk054();
  virtual void Unk055();
  virtual void Unk056();
  virtual void Unk057();
  virtual void Unk058();
  virtual void Unk059();
  virtual void Unk05a();
  virtual void Unk05b();
  virtual void Unk05c();
  virtual void Unk05d();
  virtual void Unk05e();
  virtual void Unk05f();
  virtual void Unk060();
  virtual void Unk061();
  virtual void Unk062();
  virtual void Unk063();
  virtual void Unk064();
  virtual void Unk065();
  virtual void Unk066();
  virtual void Unk067();
  virtual void Unk068();
  virtual MagicSystem::CastingType GetCastingType() const;
  virtual void Unk06a();
  virtual void Unk06b();
  virtual void Unk06c();
  virtual void Unk06d();
  virtual void Unk06e();
  virtual bool IgnoreResistance() const;
  virtual void Unk070();
  virtual void Unk071();
  virtual bool GetNoAbsorb() const;
  virtual void Unk073();
  virtual bool GetSkillUsageData(SkillUsageData &arData) const;
};
namespace TESObjectREFR_Events {
void SendMagicEffectApply(const NiPointer<TESObjectREFR> &ahTarget,
                          const NiPointer<TESObjectREFR> &ahCaster,
                          unsigned int auiMagicEffectFormID) throw();
}

class MagicTarget {
public:
  struct AddTargetData {
    Actor *pCaster;
    MagicItem *pMagicItem;
    EffectItem *pEffect;
  };
  struct SpellDispelData;
  virtual ~MagicTarget();
  virtual bool AddTarget(AddTargetData &arData);
  virtual TESObjectREFR *GetTargetStatsObject();
  virtual bool MagicTargetIsActor();
  virtual bool IsInvulnerable() const;
  virtual void InvalidateCommandedActorEffect(void *apEffect);
  virtual bool CanAddActiveEffect() const = 0;
  virtual void *GetActiveEffectList() = 0;
  virtual float CheckResistance(MagicItem *, EffectItem *, void *) const;
  virtual void EffectAdded(void *);
  virtual void EffectRemoved(void *);
  virtual void EffectActiveStatusChanged(void *);
  virtual bool CheckAbsorb(Actor *apCaster, MagicItem *apSpell,
                           const EffectItem *apEffectItem);
  SpellDispelData *pPostUpdateDispelList;
  unsigned char ucFlags;

private:
  bool CheckAddEffect(const AddTargetData &arData) throw();
};

// src: PC_PDB_2019 0x140c6c5e0
bool MagicTarget::AddTarget(AddTargetData &arData) {
  EffectSetting *setting = arData.pEffect->pEffectSetting;
  if ((!setting || setting->eDelivery != MagicSystem::kSelf) &&
      !arData.pMagicItem->IgnoreResistance() &&
      !arData.pMagicItem->GetNoAbsorb() &&
      CheckAbsorb(arData.pCaster, arData.pMagicItem, arData.pEffect))
    return false;
  TESObjectREFR *target = GetTargetStatsObject();
  if (target) {
    EffectSetting *effectSetting = arData.pEffect->pEffectSetting;
    BSPointerHandleSmartPointer<TESObjectREFR> htarget(target->GetHandle());
    BSPointerHandleSmartPointer<TESObjectREFR> hcaster(
        arData.pCaster ? arData.pCaster->GetHandle()
                       : BSUntypedPointerHandle<21, 5>());
    TESObjectREFR_Events::SendMagicEffectApply(
        htarget, hcaster, effectSetting ? effectSetting->formID : 0);
  }
  bool result = CheckAddEffect(arData);
  if (result && arData.pCaster &&
      arData.pMagicItem->GetCastingType() == MagicSystem::kFireAndForget) {
    MagicItem::SkillUsageData skillData;
    skillData.pEffect = arData.pEffect;
    skillData.pSkill = 0;
    skillData.fMagnitude = 0.0f;
    skillData.bCustom = false;
    if (arData.pMagicItem->GetSkillUsageData(skillData) && !skillData.bCustom)
      arData.pCaster->UseSkill(skillData.pSkill, skillData.fMagnitude,
                               arData.pMagicItem);
  }
  return result;
}
}   // namespace f4m_140c6c5e0

// @f4 0x140c6cc50
// MagicTarget::GetTargetAsActor   magictarget.cpp:269
namespace f4m_140c6cc60 {
class DispatchInterface140c6cc60_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t MagicTarget_GetTargetAsActor(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140c6cc60_c*>(arg1)->Invoke();
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        return arg1 - 0x110;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140c6cc60

// @f4 0x140c6cc80
// MagicTarget::EvaluateSpellConditions   magictarget.cpp:1588
namespace f4m_140c6cc90 {
// One entry in a notification list. The class interface is only known up to the
// slot that this unit calls.
class Entry {
public:
    virtual void Entry00();
    virtual void Entry01();
    virtual void Entry02();
    virtual void Entry03();
    virtual void Entry04();
    virtual void Entry05();
    virtual void Entry06();
    virtual void Slot7(float value, bool visible);
};

// The list that owns the entries, together with its reentrancy counter.
struct EntryList {
    Entry** data;
    uint32_t capacity;
    uint32_t unused0C;
    uint32_t size;
    uint32_t unused14;
    uint8_t updating;

    Entry** begin() { return size == 0 ? 0 : data; }
    Entry** end() { return size == 0 ? 0 : data + size; }
};

// The object that hands out the list through a virtual slot.
class ListProvider {
public:
    virtual void Entry00();
    virtual void Entry01();
    virtual void Entry02();
    virtual void Entry03();
    virtual void Entry04();
    virtual void Entry05();
    virtual void Entry06();
    virtual EntryList* Slot7();
};

// Calls a virtual slot with 0.0f and true on every entry of the provider's list while marking the list as updating.
void MagicTarget_EvaluateSpellConditions(ListProvider* provider)
{
    EntryList* list = provider->Slot7();
    if (!list)
        return;

    ++list->updating;

    Entry** it = list->begin();
    Entry** last = list->end();
    for (; it != last; ++it)
    {
        Entry* entry = *it;
        if (entry)
            entry->Slot7(0.0f, true);
    }

    --list->updating;
}
}   // namespace f4m_140c6cc90

// @f4 0x140c6cfe0
// MagicTarget::SetDisplacementSpell   magictarget.cpp:1407
namespace f4m_140c6cff0 {
class MagicItem;

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void SetElapsedTime(float afTime, bool abForce);

    char pad08[0x48 - 0x08];
    MagicItem* pSpell;
    char pad50[0x70 - 0x50];
    MagicItem* pDisplacementSpell;
};

template <class T>
struct EffectIter
{
    T* p;
    bool operator!=(T* o) const { return p != o; }
    void operator++() { ++p; }
    T& operator*() const { return *p; }
};

struct ActiveEffectList
{
    ActiveEffect** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    char cIterating;

    EffectIter<ActiveEffect*> begin() { EffectIter<ActiveEffect*> it; it.p = !uiSize ? 0 : pData; return it; }
    ActiveEffect** end() { return !uiSize ? 0 : pData + uiSize; }
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual ActiveEffectList* GetActiveEffectList();

    void SetDisplacementSpell(MagicItem* apDisplacementSpell, MagicItem* apDisplacedSpell);
};

// src: PC_PDB_2019 0x140c6cff0
void MagicTarget::SetDisplacementSpell(MagicItem* apDisplacementSpell, MagicItem* apDisplacedSpell)
{
    ActiveEffectList* pList = GetActiveEffectList();
    if (pList)
    {
        ++pList->cIterating;
        EffectIter<ActiveEffect*> it = pList->begin();
        ActiveEffect** const e = pList->end();
        for (; it != e; ++it)
        {
            ActiveEffect* pEffect = *it;
            if (pEffect && pEffect->pSpell == apDisplacedSpell)
            {
                pEffect->pDisplacementSpell = apDisplacementSpell;
                pEffect->SetElapsedTime(0.0f, true);
            }
        }
        --pList->cIterating;
    }
}
}   // namespace f4m_140c6cff0

// @f4 0x140c6d080
// MagicTarget::IsAddicted   magictarget.cpp:1601
namespace f4m_140c6d090 {
class ActiveEffect;
class MagicItem;

class ActiveEffectList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t unknown14;
    uint8_t traversalCount;

    class iterator
    {
    public:
        iterator(ActiveEffect** apEntry) : entry(apEntry) {}
        ActiveEffect*& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        ActiveEffect** entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data));
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data) + size);
    }
};

class AlchemyItem
{
public:
    struct Data
    {
        int32_t iCostOverride;
        uint32_t uiFlags;
        MagicItem* pAddictionItem;
    };

    uint8_t baseClasses[0x1a8];
    Data data;
};
class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual ActiveEffectList* GetActiveEffectList();

    bool IsAddicted(AlchemyItem* apAddictedToPotion);
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    uint64_t unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40;
    MagicItem* pSpell;
};

enum VisitResult { Stop, Continue };

// src: PC_PDB_2019 0x140c6d090
bool MagicTarget::IsAddicted(AlchemyItem* apAddictedToPotion)
{
    VisitResult result = Continue;
    if (apAddictedToPotion) {
        MagicItem* addiction = apAddictedToPotion->data.pAddictionItem;
        if (addiction) {
            ActiveEffectList* effects = GetActiveEffectList();
            if (effects) {
                ++effects->traversalCount;
                for (ActiveEffect* effect : *effects) {
                    if (effect && effect->pSpell == addiction) {
                        result = Stop;
                        break;
                    }
                }
                --effects->traversalCount;
            }
        }
    }
    return result == Stop;
}
}   // namespace f4m_140c6d090

// @f4 0x140c6d120
// MagicTarget::TransferEffect   magictarget.cpp:1622
namespace f4m_140c6d130 {
// Reasoned: runs the operation only with both arguments present.
struct FUN_140c6d130_Owner
{
    void MagicTarget_QueueTransferEffect(void* a, void* b);
    void MagicTarget_TransferEffect(void* a, void* b);
};

void FUN_140c6d130_Owner::MagicTarget_TransferEffect(void* a, void* b)
{
    if (a && b)
        MagicTarget_QueueTransferEffect(a, b);
}
}   // namespace f4m_140c6d130

// @f4 0x140c6d140
// MagicTarget::FindEffect   magictarget.cpp:469
namespace f4m_140c6d150 {
class ActiveEffect;
class MagicItem;
class EffectItem;

class ActiveEffectList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t unknown14;
    uint8_t traversalCount;

    class iterator
    {
    public:
        iterator(ActiveEffect** apEntry) : entry(apEntry) {}
        ActiveEffect*& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        ActiveEffect** entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data));
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data) + size);
    }};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual ActiveEffectList* GetActiveEffectList();

    ActiveEffect* FindEffect(MagicItem* apSpell, EffectItem* apEffectItem);
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    uint64_t unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40;
    MagicItem* pSpell;
    EffectItem* pEffect;
};

// src: PC_PDB_2019 0x140c6d150
ActiveEffect* MagicTarget::FindEffect(MagicItem* apSpell, EffectItem* apEffectItem)
{
    ActiveEffect* found = nullptr;
    ActiveEffectList* effects = GetActiveEffectList();
    if (effects) {
        ++effects->traversalCount;
        for (ActiveEffect* effect : *effects) {
            if (effect && effect->pSpell == apSpell && effect->pEffect == apEffectItem) {
                found = effect;
                break;
            }
        }
        --effects->traversalCount;
    }
    return found;
}
}   // namespace f4m_140c6d150

// @f4 0x140c6d1e0
// MagicTarget::FindEffect   magictarget.cpp:362
namespace f4m_140c6d1f0 {
struct Local8;
struct Localm28;
class Object;
struct Result0;

struct Local8
{
	unsigned __int64 u0;
};

struct Localm28
{
	void* p0;
	void* p8;
	void* p10;
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual Result0* V7();
};

struct Result0
{
	char pad00[0x18];
	unsigned char u18;
};

void BSTArray_ForEach_7(Result0*, void*);

unsigned __int64 MagicTarget_FindEffect(Object* apThis, unsigned int auiArg1, unsigned char auiArg2)
{
	Localm28 kLocalm28;
	Local8 kLocal8;
	kLocal8.u0 = 0;
	kLocalm28.p0 = &auiArg1;
	kLocalm28.p8 = &auiArg2;
	kLocalm28.p10 = &kLocal8;
	Result0* r0 = apThis->V7();
	if (r0)
	{
	++r0->u18;
	BSTArray_ForEach_7(r0, &kLocalm28);
	--r0->u18;
	}
	return kLocal8.u0;
}
}   // namespace f4m_140c6d1f0

// @f4 0x140c6d250
// MagicTarget::GetMagicTargetFormID   magictarget.cpp:1557
namespace f4m_140c6d260 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t MagicTarget_GetMagicTargetFormID(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[3](arg0);
    if (result2 != 0) {
        uint32_t value6 = *reinterpret_cast<uint32_t*>((arg0 - 0xFC));
        return value6;
    }
    char* value3 = *reinterpret_cast<char**>(arg0);
    char* result4 = (*reinterpret_cast<char* (***)(char*)>(arg0))[2](arg0);
    uint32_t value5 = *reinterpret_cast<uint32_t*>((result4 + 0x14));
    return value5;
}
}   // namespace f4m_140c6d260

// @f4 0x140c6d290
// MagicTarget::GetMagicTargetByNumericID   magictarget.cpp:1574
namespace f4m_140c6d2a0 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t);
uint64_t TESForm_GetFormByNumericID();

uint64_t MagicTarget_GetMagicTargetByNumericID(void)



{

  int64_t *value1;

  uint64_t value2;

  

  value1 = (int64_t *)TESForm_GetFormByNumericID();

  if (value1 != (int64_t *)0x0) {

    value1 = (int64_t *)(*reinterpret_cast<const StoredCallback1*>((*value1 + 0x198)))((uint64_t)(value1));

    if (value1 != (int64_t *)0x0) {

                    

                    

      value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 1000)))((uint64_t)(value1));

      return value2;

    }

  }

  return 0;

}
}   // namespace f4m_140c6d2a0

// @f4 0x140c6d2d0
// MagicTarget::InvalidateCommandedActorEffect   magictarget.cpp:1712
namespace f4m_140c6d2e0 {
class MagicTarget;

// src: RTTI (slot 5 of MagicTarget's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void MagicTarget_InvalidateCommandedActorEffect(MagicTarget* object)
{
}
}   // namespace f4m_140c6d2e0

// @f4 0x140c6d360
// MagicTarget::CheckResistance   magictarget.cpp:1638
namespace f4m_140c6d370 {
extern float DAT_142c48d60;

float MagicTarget_CheckResistance()
{
    return DAT_142c48d60;
}
}   // namespace f4m_140c6d370

// @f4 0x140c6d370
// MagicTarget::AdjustResistedEffects   magictarget.cpp:1868
namespace f4m_140c6d380 {
void BSTArray_ForEach_8(char*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MagicTarget_AdjustResistedEffects(char* arg0, uint64_t arg1)
{
    uint64_t out1;
    char* value1 = *reinterpret_cast<char**>(arg0);
    out1 = arg1;
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[7](arg0);
    if (result2 != 0) {
        *reinterpret_cast<uint8_t*>((result2 + 0x18)) += 1;
        BSTArray_ForEach_8(result2, &out1);
        *reinterpret_cast<uint8_t*>((result2 + 0x18)) -= 1;
    }
}
}   // namespace f4m_140c6d380

// @f4 0x140c6d3b0
// MagicTarget::EffectAdded   magictarget.cpp:1647
namespace f4m_140c6d3c0 {
class MagicTarget;

// src: RTTI (slot 9 of MagicTarget's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void MagicTarget_EffectAdded(MagicTarget* object)
{
}
}   // namespace f4m_140c6d3c0

// @f4 0x140c6d3c0
// MagicTarget::EffectRemoved   magictarget.cpp:1653
namespace f4m_140c6d3d0 {
class MagicTarget;

// src: RTTI (slot 10 of MagicTarget's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void MagicTarget_EffectRemoved(MagicTarget* object)
{
}
}   // namespace f4m_140c6d3d0

// @f4 0x140c6d3d0
// MagicTarget::EffectActiveStatusChanged   magictarget.cpp:1661
namespace f4m_140c6d3e0 {
class MagicTarget;

// src: RTTI (slot 11 of MagicTarget's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void MagicTarget_EffectActiveStatusChanged(MagicTarget* object)
{
}
}   // namespace f4m_140c6d3e0

// @f4 0x140c6d3e0
// MagicTarget::CheckAbsorb   magictarget.cpp:1670
namespace f4m_140c6d3f0 {
class MagicTarget;

bool MagicTarget_CheckAbsorb(const MagicTarget*)
{
    return false;
}
}   // namespace f4m_140c6d3f0

// @f4 0x140c6d3f0
// MagicTarget::ResetEffectElapsedTime   magictarget.cpp:1384
namespace f4m_140c6d400 {
// MagicTarget::ResetEffectElapsedTime: restarts the first active effect of the spell (optionally from that caster and
// for that effect item); returns whether one was found.

class Actor;
class MagicItem;

class EffectItem
{
public:
    bool Compare(const EffectItem* apOther) const;
};

class ActiveEffect
{
public:
    bool IsCaster(const Actor* apCaster) const;

    MagicItem* QSpell() const { return *reinterpret_cast<MagicItem* const*>(reinterpret_cast<const char*>(this) + 0x48); }
    EffectItem* QEffect() const { return *reinterpret_cast<EffectItem* const*>(reinterpret_cast<const char*>(this) + 0x50); }
    float& QElapsedSeconds() { return *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x78); }
    unsigned int QFlags() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x84); }
    bool QDispelled() const { return ((QFlags() >> 18) & 1) != 0; }
};

template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
    struct iterator
    {
        T* p;
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        T* operator->() const { return p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& r) const { return p != r.p; }
    };
    iterator ibegin() { return iterator(begin()); }
    iterator iend() { return iterator(end()); }
};

class ActiveEffectList
{
public:
    BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator> DataA;   // 00
    unsigned char ucIterating;                                               // 18
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual ActiveEffectList* GetActiveEffectList();   // slot 7 (+0x38)

    bool ResetEffectElapsedTime(MagicItem* apSpell, Actor* apCaster, ActiveEffect* apActiveEffect);
};

// src: PC_PDB_2019 0x140c6d400
bool MagicTarget::ResetEffectElapsedTime(MagicItem* apSpell, Actor* apCaster, ActiveEffect* apActiveEffect)
{
    bool bResult = false;
    ActiveEffectList* pList = GetActiveEffectList();
    if (pList)
    {
        ++pList->ucIterating;
        typedef BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator>::iterator It;
        for (It it = pList->DataA.ibegin(), itEnd = pList->DataA.iend(); it != itEnd; ++it)
        {
            ActiveEffect* pEffect = it->get();
            if (pEffect && !pEffect->QDispelled() && pEffect->QSpell() == apSpell
                && (!apCaster || pEffect->IsCaster(apCaster))
                && (!apActiveEffect || !pEffect->QEffect()->Compare(apActiveEffect->QEffect())))
            {
                pEffect->QElapsedSeconds() = 0.0f;
                bResult = true;
                break;
            }
        }
        --pList->ucIterating;
    }
    return bResult;
}
}   // namespace f4m_140c6d400

// @f4 0x140c6da20
// MagicTarget::QueueAddEffect   magictarget.cpp:1774
namespace f4m_140c6da30 {
extern "C" void* TaskQueueInterface_pInstance;
extern "C" void* TESObjectREFR_GetHandle(void* self, void* out);
extern "C" void TaskQueueInterface_QueueAddActiveEffect(void* a, void* b, void* c);

struct Cls_140c6da30 {
    void** vtable;
};

extern "C" void MagicTarget_QueueAddEffect(Cls_140c6da30* self, void* arg)
{
    void* result = nullptr;
    bool ok = reinterpret_cast<bool(*)(Cls_140c6da30*)>(self->vtable[3])(self);
    if (ok) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) - 0x110;
        if (p != nullptr) {
            result = p;
        }
    }
    if (result == nullptr) {
        result = reinterpret_cast<void*(*)(Cls_140c6da30*)>(self->vtable[2])(self);
        if (result == nullptr) {
            return;
        }
    }
    uint8_t buf[8];
    void* global = TaskQueueInterface_pInstance;
    void* out = TESObjectREFR_GetHandle(result, buf);
    TaskQueueInterface_QueueAddActiveEffect(global, out, arg);
}
}   // namespace f4m_140c6da30

// @f4 0x140c6da90
// MagicTarget::QueueRemoveEffect   magictarget.cpp:1787
namespace f4m_140c6daa0 {
extern "C" void* TaskQueueInterface_pInstance;
extern "C" void* TESObjectREFR_GetHandle(void* self, void* out);
extern "C" void TaskQueueInterface_QueueRemoveActiveEffect(void* a, void* b, void* c);

struct Cls_140c6da30 {
    void** vtable;
};

extern "C" void MagicTarget_QueueRemoveEffect(Cls_140c6da30* self, void* arg)
{
    void* result = nullptr;
    bool ok = reinterpret_cast<bool(*)(Cls_140c6da30*)>(self->vtable[3])(self);
    if (ok) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) - 0x110;
        if (p != nullptr) {
            result = p;
        }
    }
    if (result == nullptr) {
        result = reinterpret_cast<void*(*)(Cls_140c6da30*)>(self->vtable[2])(self);
        if (result == nullptr) {
            return;
        }
    }
    uint8_t buf[8];
    void* global = TaskQueueInterface_pInstance;
    void* out = TESObjectREFR_GetHandle(result, buf);
    TaskQueueInterface_QueueRemoveActiveEffect(global, out, arg);
}
}   // namespace f4m_140c6daa0

// @f4 0x140c6db00
// MagicTarget::QueueTransferEffect   magictarget.cpp:1801
namespace f4m_140c6db10 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}
	BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle.Handle) {}

	HANDLE Handle;
};

class TESObjectREFR
{
public:
	virtual ~TESObjectREFR();

	BSPointerHandle<TESObjectREFR> GetHandle();

	unsigned char pad08[0x110 - 8];
};

class Actor;
class ActiveEffect;

class MagicTarget
{
public:
	virtual ~MagicTarget();
	virtual bool AddTarget();
	virtual TESObjectREFR* GetTargetStatsObject();
	virtual bool MagicTargetIsActor() const;

	void QueueTransferEffect(ActiveEffect& arEffect, MagicTarget& arNewTarget);

	void* pPostUpdateDispelList;
	unsigned char ucFlags;
};

class Actor : public TESObjectREFR, public MagicTarget
{
};

class TaskQueueInterface
{
public:
	void QueueTransferActiveEffect(BSPointerHandle<TESObjectREFR> ahOldTarget, BSPointerHandle<TESObjectREFR> ahNewTarget, ActiveEffect& arEffect);
};

// The task queue singleton (no symbol yet).
extern TaskQueueInterface* g_145ac64f0;

// The reference a magic target belongs to: the actor itself, or the target's stats object.
inline TESObjectREFR* GetTargetReference(MagicTarget& arTarget)
{
	TESObjectREFR* ref = 0;
	if (arTarget.MagicTargetIsActor())
	{
		ref = static_cast<Actor*>(&arTarget);
	}
	if (!ref)
	{
		ref = arTarget.GetTargetStatsObject();
	}
	return ref;
}

// src: PC_PDB_2019 0x140c6db10
void MagicTarget::QueueTransferEffect(ActiveEffect& arEffect, MagicTarget& arNewTarget)
{
	TESObjectREFR* oldRef = GetTargetReference(*this);
	TESObjectREFR* newRef = GetTargetReference(arNewTarget);
	if (oldRef && newRef)
	{
		TaskQueueInterface* taskQueue = g_145ac64f0;
		taskQueue->QueueTransferActiveEffect(oldRef->GetHandle(), newRef->GetHandle(), arEffect);
	}
}
}   // namespace f4m_140c6db10

// @f4 0x140c6dbb0
// MagicTarget::RemoveEffect   magictarget.cpp:1519
namespace f4m_140c6dbc0 {
struct Target_140c6dbc0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void* unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50(void* arg);
};

struct Source_140c6dbc0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
};

struct Item_140c6dbc0
{
    uint8_t unk00[0x84];
    uint32_t flags;              
};

void ActiveEffectList_Remove(void* a, void* b);

void MagicTarget_RemoveEffect(Target_140c6dbc0* target, Item_140c6dbc0* item, bool flag)
{
    if (item == 0)
        return;

    if (flag)
    {
        void* result = target->unk38();
        if (result != 0)
        {
            target->unk50(item);
            ((Source_140c6dbc0*)item)->unk18();
            ActiveEffectList_Remove(result, item);
        }
    }
    else
    {
        item->flags |= 0x80000000;
    }
}
}   // namespace f4m_140c6dbc0

// @f4 0x140c6dc60
// MagicTarget::DispelFromBoundObject::operator()   magictarget.cpp:1089
namespace f4m_140c6dc70 {
class ActiveEffect;
class EffectItem;
uint32_t MagicTarget_DispelFromBoundObject_op_call(uint8_t *self, uint8_t *a1);
class ActiveEffect {
public:
    void Dispel(bool);
};
class EffectItem {
public:
    bool Compare(EffectItem const *) const;
};

extern int BSUntypedPointerHandle_hNull;

void MagicTarget_QueueSpellDispel(uint8_t *, uint8_t *, uint8_t, uint8_t *);
inline bool bit_18(uint32_t f) { return (f >> 18) & 1; }

uint32_t MagicTarget_DispelFromBoundObject_op_call(uint8_t *self, uint8_t *a1)
{
    int64_t v1;
    bool v2;
    uint32_t home_10;

    v1 = *(int64_t *)a1;
    if (((((v1 != 0) && (!bit_18(*(uint32_t *)(v1 + 0x84)))) && (*(int64_t *)(v1 + 0x48) == *(int64_t *)self)) && ((*(int *)(self + 8) == BSUntypedPointerHandle_hNull || (*(int *)(v1 + 0x38) == *(int *)(self + 8))))) && ((*(int64_t *)(self + 0x10) == 0 || (*(int64_t *)(self + 0x10) == *(int64_t *)(v1 + 0x60))))) {
        if ((*(uint8_t **)(self + 0x18) != (uint8_t *)0x0) && (v2 = ((EffectItem *)(*(uint8_t **)(self + 0x18)))->Compare((EffectItem const *)(*(uint8_t **)(v1 + 0x50))), v2)) {
            return 1;
        }
        if ((*(int *)(self + 0x28) == 4) || (*(int *)(*(int64_t *)a1 + 0x90) == *(int *)(self + 0x28))) {
            if (((uint8_t)(*(uint8_t **)(self + 0x20))[0x10] & 1) != 0) {
                home_10 = *(uint32_t *)(self + 8);
                MagicTarget_QueueSpellDispel(*(uint8_t **)(self + 0x20),(uint8_t *)(*(uint64_t *)self),(uint8_t)(&home_10),a1);
                return 1;
            }
            ((ActiveEffect *)(*(uint8_t **)a1))->Dispel(true);
        }
    }
    return 1;
}
}   // namespace f4m_140c6dc70

// @f4 0x140c6dd40
// MagicTarget::QueueSpellDispel   magictarget.cpp:1053
namespace f4m_140c6dd50 {
extern __declspec(thread) uint32_t etMemContextS;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct NiRefObject {
    virtual ~NiRefObject();

    long refCount;
};

struct RefPointer {
    NiRefObject* object;

    RefPointer& operator=(const RefPointer& other)
    {
        NiRefObject* incoming = other.object;
        NiRefObject* old = object;
        if (incoming != old) {
            if (incoming)
                _InterlockedIncrement(&incoming->refCount);
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
};

struct PendingEntry {
    void* key;
    uint32_t value;
    RefPointer object;
    PendingEntry* next;
};

struct SavedContext {
    uint32_t value;
};

struct PendingList {
    void* unk00;
    PendingEntry* head;

    void MagicTarget_QueueSpellDispel(void* key, const uint32_t& value, const RefPointer& object);
};

void PendingList::MagicTarget_QueueSpellDispel(void* key, const uint32_t& value, const RefPointer& object)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x5c;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(sizeof(PendingEntry), 0, false);
    PendingEntry* entry;
    if (memory) {
        entry = static_cast<PendingEntry*>(memory);
        entry->key = 0;
        entry->value = 0;
        entry->object.object = 0;
        entry->next = 0;
    } else {
        entry = 0;
    }
    entry->key = key;
    entry->value = value;
    entry->object = object;
    PendingEntry* previous = head;
    head = entry;
    entry->next = previous;
    etMemContextS = saved.value;
}
}   // namespace f4m_140c6dd50

// @f4 0x140c6de50
// MagicTarget::DispelQueuedSpells   magictarget.cpp:1070
namespace f4m_140c6de60 {
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void MemoryManager_Deallocate(void* p, bool aligned);
    static __forceinline MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState((char*)&DAT_1438cc980, (unsigned*)&DAT_1438cce00);
        return *(MemoryManager*)&DAT_1438cc980;
    }
protected:
    static void MemoryManager_UpdateInitState(char* a, unsigned* b);
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& r) : uiHandle(r.uiHandle) {}
    unsigned int uiHandle;
};

class Actor;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& r) : H(r) {}
};

class MagicItem;

class ActiveEffect
{
public:
    virtual void DeleteThis(unsigned);
    volatile long refCount;
};

struct ActiveEffectPtr
{
    ActiveEffect* p;
    ~ActiveEffectPtr() { ActiveEffect* q = p; if (q && _InterlockedDecrement(&q->refCount) == 0) q->DeleteThis(1); }
};

class MagicTarget
{
public:
    struct SpellDispelData
    {
        const MagicItem* pSpell;
        BSPointerHandle<Actor> hCaster;
        ActiveEffectPtr spEffect;
        SpellDispelData* pNext;
        static __forceinline void operator delete(void* p) { MemoryManager::GetSingleton().MemoryManager_Deallocate(p, false); }
    };
    virtual ~MagicTarget();
    bool MagicTarget_Dispel_4(const MagicItem* apSpell, BSPointerHandle<Actor> ahCaster, ActiveEffect* apEffect);
    void DispelQueuedSpells();

    SpellDispelData* pPostUpdateDispelList;
    unsigned char ucFlags;
};

// src: PC_PDB_2019 0x140c6de60
void MagicTarget::DispelQueuedSpells()
{
    while (pPostUpdateDispelList)
    {
        SpellDispelData* pData = pPostUpdateDispelList;
        pPostUpdateDispelList = pPostUpdateDispelList->pNext;
        if (pData)
        {
            MagicTarget_Dispel_4(pData->pSpell, pData->hCaster, pData->spEffect.p);
            delete pData;
        }
    }
}
}   // namespace f4m_140c6de60

// @f4 0x140c6df30
// ActiveEffectFactory::ReportAddTargetFailure   magictarget.cpp:140
namespace f4m_140c6df40 {
class Actor;
class EffectSetting;

class TESObjectREFR
{
public:
    const char* GetBaseFullName() const;
};

class MagicTarget
{
public:
    struct AddTargetData;
    virtual ~MagicTarget();
    virtual bool AddTarget(AddTargetData& data);
    virtual TESObjectREFR* GetTargetStatsObject();
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(void* source);
    virtual void LoadComponent(void* file);
    virtual void SaveComponent(void* file);
    virtual void InitItem();
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;
};

class TESForm
{
public:
    virtual ~TESForm();

private:
    const void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESObject : public TESForm {};
class BGSPreviewTransform : public BaseFormComponent { const void* transform; };
class BGSSoundTagComponent : public BaseFormComponent {};

class TESBoundObject : public TESObject
{
    int16_t bounds[6];
    struct TemplateItems : BaseFormComponent, BSTArrayHeapAllocator, BSTArrayBase {} templateItems;
    BGSPreviewTransform previewTransform;
    BGSSoundTagComponent soundTag;
};

class MagicItem : public TESBoundObject, public TESFullName {};

static_assert(sizeof(TESBoundObject) == 0x68, "TESBoundObject layout");

namespace ActiveEffectFactory {

struct CheckTargetArgs
{
    enum FailReason { kNoFailure, kRejected, kTargetTooPowerful };

    MagicTarget* pTarget;
    Actor* pCaster;
    float fMagnitude;
    EffectSetting* pEffectSetting;
    MagicItem* pSpell;
    bool bDualCast;
    FailReason eFailReason;
};

void ReportAddTargetFailure(const CheckTargetArgs& arArgs);
}

extern Actor* TESObjectREFR_pPlayerRefr;
extern const char* DAT_143732110;
int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

namespace SendHUDMessage {
void ShowHUDMessage(const char* text, const char* sound, bool showImmediately, bool allowDuplicate);
}

// src: PC_PDB_2019 0x140c6df40
void ActiveEffectFactory::ReportAddTargetFailure(const CheckTargetArgs& arArgs)
{
    if (arArgs.pCaster && arArgs.pCaster == TESObjectREFR_pPlayerRefr) {
        char msg[1024];
        msg[0] = '\0';
        if (arArgs.eFailReason != CheckTargetArgs::kTargetTooPowerful || !arArgs.pTarget)
            return;

        TESObjectREFR* target = arArgs.pTarget->GetTargetStatsObject();
        if (target && arArgs.pSpell && arArgs.pSpell->GetFullNameLength()) {
            const char* format = DAT_143732110;
            const char* spell = arArgs.pSpell->GetFullName();
            const char* name = target->GetBaseFullName();
            FormatTextBuffer(msg, sizeof(msg), format, name, spell);
        }
        if (msg[0])
            SendHUDMessage::ShowHUDMessage(msg, nullptr, true, true);
    }
}
}   // namespace f4m_140c6df40

// @f4 0x140c6e040
// <lambda_fcde67ea210a7c6728bc5681e3e3deb1>::operator()   magictarget.cpp:343
namespace f4m_140c6e050 {
uint64_t EffectItem_IsUsageMonitorEffect(uint64_t, uint64_t, uint64_t);

uint64_t lambda_fcde67ea_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value131 == 0)) {
        const uint64_t value241 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value271 = *reinterpret_cast<const uint64_t*>(value241);
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value131 + 0x48);
        if (!(value301 != value271)) {
            const uint32_t value361 = *reinterpret_cast<const uint32_t*>(value131 + 0x84);
            if (!((static_cast<uint8_t>(((static_cast<uint64_t>((value361 >> 15)) & 0xffffffffffffff00ULL) | (~static_cast<uint8_t>((value361 >> 15))))) & 1) == 0)) {
                const uint64_t value511 = *reinterpret_cast<const uint64_t*>(value131 + 0x50);
                const uint64_t callResult551 = EffectItem_IsUsageMonitorEffect(value511, arg2, value271);
                if (!(static_cast<uint8_t>(callResult551) != 0)) {
                    const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                    const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value641);
                    const uint64_t value711 = *reinterpret_cast<const uint64_t*>(arg2);
                    if (!(value711 == value681)) {
                        const uint64_t value761 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
                        *reinterpret_cast<uint8_t*>(value761) = 0;
                    }
                }
            }
        }
    }
    const uint64_t value831 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint8_t value941 = *reinterpret_cast<const uint8_t*>(value831);
    return static_cast<uint8_t>(value941 != static_cast<uint8_t>(0));
}
}   // namespace f4m_140c6e050

// @f4 0x140c6e0d0
// <lambda_02bc31ecac0e97da3d60470e940ebe3f>::operator()   magictarget.cpp:365
namespace f4m_140c6e0e0 {
extern "C" void* ActiveEffect_QEffectSetting(void* ptr);

struct Cls_140c6e0e0 {
    void* unk00;
    uint8_t* unk08;
    void** unk10;
};

extern "C" bool lambda_02bc31ec_op_call(Cls_140c6e0e0* self, void** other)
{
    void* rcx = *other;
    if (rcx != nullptr) {
        void* rax = ActiveEffect_QEffectSetting(rcx);
        void* r8 = self->unk00;
        int r9d = *static_cast<int*>(r8);
        if (*reinterpret_cast<int*>(static_cast<uint8_t*>(rax) + 0xd0) == r9d) {
            uint8_t* rax2 = self->unk08;
            if (*rax2 != 0) {
                goto store;
            }
            void* rax3 = *other;
            uint32_t ecx = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(rax3) + 0x84);
            ecx >>= 0xf;
            uint8_t cl = static_cast<uint8_t>(~ecx);
            if ((cl & 1) == 0) {
                goto done;
            }
        store:
            void** rcx2 = self->unk10;
            void* rax4 = *other;
            *rcx2 = rax4;
        }
    }
done:
    void** rcx3 = self->unk10;
    return *rcx3 == nullptr;
}
}   // namespace f4m_140c6e0e0

// @f4 0x140c6e160
// <lambda_8cf0d58164a9d56279a0286d34f96c7e>::operator()   magictarget.cpp:384
namespace f4m_140c6e170 {
class MagicItem;
class TESBoundObject;

struct ActiveEffect
{
    uint64_t unknown00, unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40;
    MagicItem* pSpell;
    void* pEffect;
    void* pTarget;
    TESBoundObject* pSource;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apEntry) : entry(apEntry) {}
        T& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        T* entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : static_cast<T*>(data));
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : static_cast<T*>(data) + size);
    }
};

class ActiveEffectList
{
public:
    BSTArray<ActiveEffect*> effects;
    uint8_t traversalCount;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual ActiveEffectList* GetActiveEffectList();
};

struct ActiveEffectSearch
{
    MagicTarget* target;
    bool* found;
    TESBoundObject* const* source;
};

int lambda_8cf0d581_op_call(const ActiveEffectSearch* search, MagicItem* apEnch)
{
    if (apEnch)
    {
        bool* found = search->found;
        TESBoundObject* const* source = search->source;
        ActiveEffectList* list = search->target->GetActiveEffectList();
        if (list)
        {
            ++list->traversalCount;
            for (ActiveEffect* effect : list->effects)
            {
                *found = effect && effect->pSpell == apEnch && effect->pSource == *source;
                if (*found)
                    break;
            }
            --list->traversalCount;
        }
    }
    return *search->found ? 0 : 1;
}
}   // namespace f4m_140c6e170

// @f4 0x140c6e2c0
// <lambda_1b8a4bc1ca57837682d658a0bc1dfbb0>::operator()   magictarget.cpp:410
namespace f4m_140c6e2d0 {
void* ActiveEffect_QEffectSetting(void* item);

// A visitor: records whether the item resolves to the target; stops on the first match.
struct Visitor_140c6e2d0
{
    int lambda_1b8a4bc1_op_call(void* const* item);

    bool*  found;  // 0x00
    void** target; // 0x08
};

int Visitor_140c6e2d0::lambda_1b8a4bc1_op_call(void* const* item)
{
    *found = *item && ActiveEffect_QEffectSetting(*item) == *target;
    return *found == false;
}
}   // namespace f4m_140c6e2d0

// @f4 0x140c6e390
// <lambda_777eb10d8304d61b253faf882e59cba2>::operator()   magictarget.cpp:490
namespace f4m_140c6e3a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class Actor;

class Effect
{
public:
    unsigned int GetHostileFlag(void) const;
};

class ActiveEffect
{
public:
    bool IsCaster(class Actor const* actor) const;

    unsigned char unknown000[0x50];
    Effect* effect;
};

struct Item
{
    ActiveEffect* active;
};

struct Output
{
    bool* flag;
    Actor** actor;
};

int lambda_777eb10d_op_call(Output* object, Item* item)
{
    *object->flag = item->active
        && (uint8_t)item->active->effect->GetHostileFlag()
        && item->active->IsCaster(*object->actor);
    return *object->flag == false;
}
}   // namespace f4m_140c6e3a0

// @f4 0x140c6e420
// <lambda_46f3ff28dae0dd8a0a6d3d65c24acb4c>::operator()   magictarget.cpp:508
namespace f4m_140c6e430 {
extern "C" void* ActiveEffect_QEffectSetting(void* self);
extern "C" float ActiveEffect_GetMagnitude(void* self);

struct Cls_140c6e430 {
    void** unk00;
    float* unk08;
};

extern "C" int lambda_46f3ff28_op_call(Cls_140c6e430* self, void** arg)
{
    void* p = *arg;
    if (p != nullptr) {
        void* r = ActiveEffect_QEffectSetting(p);
        void** table = self->unk00;
        if (r == *table) {
            float v = ActiveEffect_GetMagnitude(*arg);
            *self->unk08 = v;
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_140c6e430

// @f4 0x140c6e4a0
// <lambda_0269be6f67ce099fbe8f98ee00c9f5a0>::operator()   magictarget.cpp:533
namespace f4m_140c6e4b0 {
float ActiveEffect_GetMagnitude(uint64_t, uint64_t);

uint32_t lambda_0269be6f_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1 + 0x50);
    if (value4 != value3) {
        return 1;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const float callResult1 = ActiveEffect_GetMagnitude(value1, value3);
    const float value7 = *reinterpret_cast<const float*>(value5);
    *reinterpret_cast<float*>(value5) = (callResult1 + value7);
    return 1;
}
}   // namespace f4m_140c6e4b0

// @f4 0x140c6e4e0
// `anonymous namespace'::CalcEffectiveMagnitude   magictarget.cpp:614
namespace f4m_140c6e4f0 {
// The effect state the scalars are taken from.  src: reasoned name
struct EffectState {
    uint8_t m_pad00[0x70];      // 0x00
    uint32_t m_uFlags70;        // 0x70
    uint8_t m_pad74[0x2c];      // 0x74
    float m_fPitch;             // 0xa0
    uint8_t m_padA4[0x20];      // 0xa4
    float m_fRangeMax;          // 0xc4
    float m_fRangeMin;          // 0xc8
};

// The object that owns the effect state.  src: reasoned name
struct EffectOwner {
    uint8_t m_pad00[0x10];      // 0x00
    EffectState* m_pState;      // 0x10
};

// Returns the number of live instances of the effect.  src: traced callee
extern "C" int32_t EffectItem_GetDuration(void* self);

// Applies the effect parameters.  src: traced callee
extern "C" void MagicFormulas_CalcActiveEffectMagnitude(float first, float second, float third,
                              float fourth, float fifth);

// Re-applies the effect with the state's current parameters.  src: reasoned name
float CalcEffectiveMagnitude_f(EffectOwner* self)
{
    // Each parameter is read from the state as it is muted, so the muted flag
    // word is consulted again for every value.
    EffectState* state1 = self->m_pState;
    float rangeMax = (state1->m_uFlags70 & 0x600) == 0 ? state1->m_fRangeMax : 0.0f;

    EffectState* state2 = self->m_pState;
    float pitch = (state2->m_uFlags70 & 0x600) == 0 ? state2->m_fPitch : 0.0f;

    EffectState* state3 = self->m_pState;
    float rangeMin = (state3->m_uFlags70 & 0x600) == 0 ? state3->m_fRangeMin : 0.0f;

    EffectState* state4 = self->m_pState;
    float offset = (state4->m_uFlags70 & 0x600) == 0 ? state4->m_fRangeMin : 0.0f;

    int32_t count = EffectItem_GetDuration(self);
    MagicFormulas_CalcActiveEffectMagnitude(0.0f, (float)count + offset, rangeMin, pitch, rangeMax);

    return 0.0f;
}
}   // namespace f4m_140c6e4f0

// @f4 0x140c6e5d0
// <lambda_52cab9485cddb41f40b9380f1930a364>::operator()   magictarget.cpp:909
namespace f4m_140c6e5e0 {
class NiAVObject;

// An image space modifier (a form)
class TESImageSpaceModifier : public TESForm
{
};

class ImageSpaceModifierInstanceForm
{
public:
    static ImageSpaceModifierInstanceForm* TriggerIfNotActive(TESImageSpaceModifier* apModifier, float afStrength, NiAVObject* apObject);
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// Manager of the default objects
class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    void* unk00;   // 0x00
    void* unk08;   // 0x08
    void* unk10;   // 0x10
    void* unk18;   // 0x18
    void* unk20;   // 0x20
    void* unk28;   // 0x28
    void* unk30;   // 0x30
    void* unk38;   // 0x38
    void* unk40;   // 0x40
    void* unk48;   // 0x48
    void* unk50;   // 0x50
    void* unk58;   // 0x58
    void* unk60;   // 0x60
    void* unk68;   // 0x68
    void* unk70;   // 0x70
    void* unk78;   // 0x78
    void* unk80;   // 0x80
    void* unk88;   // 0x88
    void* unk90;   // 0x90
    void* unk98;   // 0x98
    void* unkA0;   // 0xa0
    void* unkA8;   // 0xa8
    void* unkB0;   // 0xb0
    void* unkB8;   // 0xb8
    TESForm* unkC0;   // 0xc0: an image space modifier
};

// An item (spell, ingredient or potion) whose effect has an archetype; only that virtual slot is used here
class MagicItem
{
public:
    virtual void unresolved_vfunc_000();
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual void unresolved_vfunc_095();
    virtual void unresolved_vfunc_096();
    virtual void unresolved_vfunc_097();
    virtual void unresolved_vfunc_098();
    virtual void unresolved_vfunc_099();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual int unresolved_vfunc_103();   // +0x338: the archetype of the effect
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
};

class AlchemyItem : public MagicItem
{
public:
    void* unk08;   // 0x08
    void* unk10;   // 0x10
    void* unk18;   // 0x18
    void* unk20;   // 0x20
    void* unk28;   // 0x28
    void* unk30;   // 0x30
    void* unk38;   // 0x38
    void* unk40;   // 0x40
    void* unk48;   // 0x48
    void* unk50;   // 0x50
    void* unk58;   // 0x58
    void* unk60;   // 0x60
    void* unk68;   // 0x68
    void* unk70;   // 0x70
    void* unk78;   // 0x78
    void* unk80;   // 0x80
    void* unk88;   // 0x88
    void* unk90;   // 0x90
    void* unk98;   // 0x98
    void* unkA0;   // 0xa0
    void* unkA8;   // 0xa8
    void* unkB0;   // 0xb0
    void* unkB8;   // 0xb8
    void* unkC0;   // 0xc0
    void* unkC8;   // 0xc8
    void* unkD0;   // 0xd0
    void* unkD8;   // 0xd8
    void* unkE0;   // 0xe0
    void* unkE8;   // 0xe8
    void* unkF0;   // 0xf0
    void* unkF8;   // 0xf8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    void* unk120;   // 0x120
    void* unk128;   // 0x128
    void* unk130;   // 0x130
    void* unk138;   // 0x138
    void* unk140;   // 0x140
    void* unk148;   // 0x148
    void* unk150;   // 0x150
    void* unk158;   // 0x158
    void* unk160;   // 0x160
    void* unk168;   // 0x168
    void* unk170;   // 0x170
    void* unk178;   // 0x178
    void* unk180;   // 0x180
    void* unk188;   // 0x188
    void* unk190;   // 0x190
    void* unk198;   // 0x198
    void* unk1A0;   // 0x1a0
    void* unk1A8;   // 0x1a8
    void* unk1B0;   // 0x1b0
};

class ActiveEffect;
class MagicTarget
{
public:
    bool IsLastEffect(MagicItem* apItem, ActiveEffect* apEffect);
    bool IsAddicted(AlchemyItem* apItem);
};

class Visitor;

// The dynamic array on a heap block: the block (with the buffer and its capacity) first, then the number of items
template <class T, class Allocator = BSScrapArrayAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != -1)
        {
            T* pItem = (T*)data + uiIndex;
            if (pItem)
                *pItem = arItem;
        }
        return uiIndex;
    }

private:
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }
};

template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return _ptr; }

    T* _ptr;   // 0x00
};

// Result of a for-each visitor
enum ForEachResult
{
    VisitStop = 0,
    VisitContinue = 1
};

// An active effect on a target
class ActiveEffect
{
public:
    bool ShouldUpdate() const;

    void* unk00;   // 0x00
    void* unk08;   // 0x08
    void* unk10;   // 0x10
    void* unk18;   // 0x18
    void* unk20;   // 0x20
    void* unk28;   // 0x28
    void* unk30;   // 0x30
    void* unk38;   // 0x38
    void* unk40;   // 0x40
    MagicItem* unk48;   // 0x48: the item the effect comes from
    void* unk50;   // 0x50
    MagicTarget* unk58;   // 0x58: the target of the effect
    void* unk60;   // 0x60
    void* unk68;   // 0x68
    void* unk70;   // 0x70
    void* unk78;   // 0x78
    unsigned int unk80;   // 0x80
    unsigned int unk84;   // 0x84: flags

protected:
    void UpdateEffect(float afDeltaTime);

public:
    friend ForEachResult lambda_52cab948_op_call(Visitor* apVisitor, const BSTSmartPointer<ActiveEffect>* apEffect);
};

// A reference; its magic target is the part compared here
class TESObjectREFR : public TESForm
{
public:
    void* unk20;   // 0x20
    void* unk28;   // 0x28
    void* unk30;   // 0x30
    void* unk38;   // 0x38
    void* unk40;   // 0x40
    void* unk48;   // 0x48
    void* unk50;   // 0x50
    void* unk58;   // 0x58
    void* unk60;   // 0x60
    void* unk68;   // 0x68
    void* unk70;   // 0x70
    void* unk78;   // 0x78
    void* unk80;   // 0x80
    void* unk88;   // 0x88
    void* unk90;   // 0x90
    void* unk98;   // 0x98
    void* unkA0;   // 0xa0
    void* unkA8;   // 0xa8
    void* unkB0;   // 0xb0
    void* unkB8;   // 0xb8
    void* unkC0;   // 0xc0
    void* unkC8;   // 0xc8
    void* unkD0;   // 0xd0
    void* unkD8;   // 0xd8
    void* unkE0;   // 0xe0
    void* unkE8;   // 0xe8
    void* unkF0;   // 0xf0
    void* unkF8;   // 0xf8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
};

class PlayerCharacter : public TESObjectREFR, public MagicTarget
{
};

extern PlayerCharacter* pPlayer;

// A visitor of a for-each over the active effects: the time passed since the last update and the list that
// receives the effects found with flag 31 set and flag 30 clear
class Visitor
{
public:
    float* unk00;   // 0x00
    BSTArray<ActiveEffect*>* unk08;   // 0x08
};

// The visitor of a for-each over the active effects: updates every effect that should be updated; when flag 31
// of an effect was clear before and flag 18 is set, sets flag 31 and, if the target of the effect is the player
// and its item is the last one of that kind and not one the player is addicted to, starts an image space
// modifier; puts every effect with flag 31 set and flag 30 clear into the visitor's list
ForEachResult lambda_52cab948_op_call(Visitor* apVisitor, const BSTSmartPointer<ActiveEffect>* apEffect)
{
    ActiveEffect* pEffect = apEffect->get();
    if (pEffect)
    {
        const bool bFlag31 = (bool)((pEffect->unk84 >> 0x1f) & 1);
        if (pEffect->ShouldUpdate())
        {
            pEffect->UpdateEffect(*apVisitor->unk00);
        }
        if (!bFlag31 && (bool)((pEffect->unk84 >> 0x12) & 1))
        {
            AlchemyItem* pDrug = (AlchemyItem*)pEffect->unk48;
            MagicTarget* pTarget = pEffect->unk58;
            pEffect->unk84 |= 0x80000000;
            if (pTarget == (MagicTarget*)pPlayer && pDrug->unresolved_vfunc_103() == 7 && pTarget->IsLastEffect(pDrug, pEffect))
            {
                if (!(pDrug->unresolved_vfunc_103() == 7 && pTarget->IsAddicted(pDrug)))
                {
                    if (pDrug->unk1B0)
                    {
                        TESImageSpaceModifier* pModifier = dynamic_cast<TESImageSpaceModifier*>(BGSDefaultObjectManager::QInstance().unkC0);
                        if (pModifier)
                        {
                            ImageSpaceModifierInstanceForm::TriggerIfNotActive(pModifier, 1.0f, 0);
                        }
                    }
                }
            }
        }
        if ((bool)((pEffect->unk84 >> 0x1f) & 1) && !(bool)((pEffect->unk84 >> 0x1e) & 1))
        {
            apVisitor->unk08->Add(pEffect);
        }
    }
    return VisitContinue;
}
}   // namespace f4m_140c6e5e0

// @f4 0x140c6e7d0
// <lambda_05ee6a9e4ed35b1bc926caa169fbac60>::operator()   magictarget.cpp:1126
namespace f4m_140c6e7e0 {
extern uint32_t BSUntypedPointerHandle_hNull;

class Actor;
class MagicItem;

class EffectItem {
public:
    bool Compare(const EffectItem* apOther) const;
};

template <int Bits, int Gen>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : m_uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : m_uiHandle(arOther.m_uiHandle) {}
    uint32_t m_uiHandle;
};

template <class T, class THandle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public THandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : THandle(arOther) {}
};

class ActiveEffect {
public:
    void Dispel(bool abForce);

    bool IsFlagSet(uint32_t auiBit) const {
        return (static_cast<uint8_t>(uiFlags >> auiBit) & 1) != 0;
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCaster;
    uint32_t unk3C;
    uint64_t unk40;
    MagicItem* pSpell;
    EffectItem* pEffect;
    uint64_t unk58;
    void* pSource;
    uint64_t unk68, unk70, unk78;
    uint32_t unk80;
    uint32_t uiFlags;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class TPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

struct DispelEffectFunctor;

class MagicTarget {
public:
    uint64_t unk00, unk08;
    uint8_t ucFlags;

private:
    friend struct DispelEffectFunctor;
    void QueueSpellDispel(
        const MagicItem* apSpell,
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahCaster,
        const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspActiveEffect);
};

struct DispelEffectFunctor {
    MagicItem* const* ppSpell;
    const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* phCaster;
    ActiveEffect* const* ppMatchEffect;
    bool* pbStop;
    MagicTarget* pTarget;
    bool* pbDispelled;

    unsigned int operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspActiveEffect) const;
};

// src: PC_PDB_2019 0x140c6e7e0
unsigned int DispelEffectFunctor::operator()(
    const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspActiveEffect) const {
    ActiveEffect* pEffect = arspActiveEffect.pPtr;
    unsigned int uiResult = 0;
    if (pEffect && !pEffect->IsFlagSet(18)) {
        if (pEffect->pSpell == *ppSpell) {
            uint32_t uiCaster = phCaster->m_uiHandle;
            if (uiCaster == BSUntypedPointerHandle_hNull || pEffect->hCaster.m_uiHandle == uiCaster) {
                int bMatches = 1;
                if (*ppMatchEffect) {
                    bMatches = ((*ppMatchEffect)->pSource == pEffect->pSource);
                }
                if (bMatches) {
                    bool bDispel = true;
                    if (*ppMatchEffect) {
                        bDispel = !pEffect->pEffect->Compare((*ppMatchEffect)->pEffect);
                        *pbStop = !bDispel;
                    }
                    if (bDispel) {
                        if (pTarget->ucFlags & 1) {
                            pTarget->QueueSpellDispel(*ppSpell, *phCaster, arspActiveEffect);
                        } else {
                            pEffect->Dispel(true);
                        }
                        *pbDispelled = true;
                    }
                }
            }
        }
    }
    return *pbStop ? 1 : 0;
}
}   // namespace f4m_140c6e7e0

// @f4 0x140c6e900
// <lambda_592734d0a59430b34c087a05affb6a9b>::operator()   magictarget.cpp:1169
namespace f4m_140c6e910 {
struct Entry {
    char pad[0x48];
    void* ownerKey;
    void* categoryKey;
    char pad2[0x84 - 0x58];
    uint32_t flags;

    bool IsHidden() const { return ((flags >> 18) & 1) != 0; }
};

struct Filter {
    void** ownerKey;
    void** requiredTag;
    void** categoryKey;
    bool* keepGoing;
};

bool ActiveEffect_IsCaster(Entry* entry, void* tag);
void ActiveEffect_Dispel(Entry* entry, bool value);

int lambda_592734d0_op_call(Filter* filter, Entry** slot)
{
    Entry* entry = *slot;
    if (entry && !entry->IsHidden() && entry->ownerKey == *filter->ownerKey) {
        void* tag = *filter->requiredTag;
        if (!tag || ActiveEffect_IsCaster(entry, tag)) {
            if (entry->categoryKey == *filter->categoryKey) {
                ActiveEffect_Dispel(entry, true);
                if (*filter->keepGoing) {
                    return 0;
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140c6e910

// @f4 0x140c6e9a0
// <lambda_603a34622b7c8d68c7fc1d57fea280c7>::operator()   magictarget.cpp:1193
namespace f4m_140c6e9b0 {
// A magic effect (the definition of an effect); only two of its virtual slots are used here
class MagicEffect
{
public:
    virtual void unresolved_vfunc_000();
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual void unresolved_vfunc_095();
    virtual void unresolved_vfunc_096();
    virtual void unresolved_vfunc_097();
    virtual void unresolved_vfunc_098();
    virtual void unresolved_vfunc_099();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual int unresolved_vfunc_103();   // +0x338: the archetype of the effect
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual bool unresolved_vfunc_117();   // +0x3a8
};

class ActiveEffect
{
public:
    void Dispel(bool abForce);

    MagicEffect* GetMagicEffect() const { return unk48; }

    void* unk00;   // 0x00
    void* unk08;   // 0x08
    void* unk10;   // 0x10
    void* unk18;   // 0x18
    void* unk20;   // 0x20
    void* unk28;   // 0x28
    void* unk30;   // 0x30
    void* unk38;   // 0x38
    void* unk40;   // 0x40
    MagicEffect* unk48;   // 0x48: the magic effect this active effect was made from
    void* unk50;   // 0x50
    void* unk58;   // 0x58
    void* unk60;   // 0x60
    void* unk68;   // 0x68
    void* unk70;   // 0x70
    void* unk78;   // 0x78
    unsigned int unk80;   // 0x80
    unsigned int unk84;   // 0x84: flags, bit 0x12 keeps an effect from being dispelled
};

template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return _ptr; }

    T* _ptr;   // 0x00
};

// Result of a for-each visitor
enum ForEachResult
{
    VisitStop = 0,
    VisitContinue = 1
};

// A visitor that dispels effects of one archetype; its first field points to that archetype's value
class Visitor
{
public:
    int* unk00;   // 0x00
};

// The visitor of a for-each over the active effects: dispels every effect that may be dispelled and whose
// archetype is the visitor's value, or is of archetype 7 with the effect's flag set when the value is 5
ForEachResult lambda_603a3462_op_call(Visitor* apVisitor, const BSTSmartPointer<ActiveEffect>* apEffect)
{
    ActiveEffect* pEffect = apEffect->get();
    if (pEffect && !((bool)((pEffect->unk84 >> 0x12) & 1)))
    {
        MagicEffect* pArchetype = pEffect->GetMagicEffect();
        MagicEffect* pMatch = (pArchetype->unresolved_vfunc_103() == 7) ? pEffect->GetMagicEffect() : 0;
        const bool bFlag = pMatch ? pMatch->unresolved_vfunc_117() : false;
        const int iValue = *apVisitor->unk00;
        if (pEffect->GetMagicEffect()->unresolved_vfunc_103() == iValue || (bFlag && iValue == 5))
        {
            pEffect->Dispel(true);
        }
    }
    return VisitContinue;
}
}   // namespace f4m_140c6e9b0

// @f4 0x140c6ea70
// <lambda_aeb720c57f5c348c55b3c850052e9046>::operator()   magictarget.cpp:1220
namespace f4m_140c6ea80 {
struct Filter;
struct Owner;

struct Item
{
    uint8_t unk00[0x84];
    uint32_t flags;

    bool IsFlag18() const { return (flags >> 18) & 1; }
    bool ActiveEffect_IsCaster(Filter* filter);
    Owner* ActiveEffect_QEffectSetting();
    void ActiveEffect_Dispel(bool enable);
};

struct ItemList
{
    void MagicTarget_QueueRemoveEffect(Item* item);
};

// Visitor: items of the captured owner that pass the optional filter are enabled and collected.
struct CollectMatchingItems
{
    Filter** filter;
    Owner** owner;
    ItemList* results;

    int lambda_aeb720c5_op_call(Item* const& entry);
};

int CollectMatchingItems::lambda_aeb720c5_op_call(Item* const& entry)
{
    Item* item = entry;
    bool matches = !*filter || item->ActiveEffect_IsCaster(*filter);
    if (item && !item->IsFlag18() && item->ActiveEffect_QEffectSetting() == *owner && matches)
    {
        item->ActiveEffect_Dispel(true);
        results->MagicTarget_QueueRemoveEffect(item);
    }
    return 1;
}
}   // namespace f4m_140c6ea80

// @f4 0x140c6eb20
// <lambda_cadb6cdd667341cbf0f4fb03d0d5e3f3>::operator()   magictarget.cpp:1239
namespace f4m_140c6eb30 {
uint64_t ActiveEffect_QEffectSetting(uint64_t);
uint64_t ActiveEffect_Dispel(uint64_t, uint8_t);
uint64_t MagicTarget_QueueRemoveEffect(uint64_t, uint64_t);

uint32_t lambda_cadb6cdd_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x84);
    if ((static_cast<uint8_t>((value2 >> 0x12)) & 1) != 0) {
        return 1;
    }
    const uint64_t callResult1 = ActiveEffect_QEffectSetting(value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
    if (callResult1 != value5) {
        return 1;
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value1 + 0x48);
    if (value8 == value7) {
        return 1;
    }
    ActiveEffect_Dispel(value1, 1);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    MagicTarget_QueueRemoveEffect(value10, value1);
    return 1;
}
}   // namespace f4m_140c6eb30

// @f4 0x140c6ebb0
// <lambda_f184e5600be95db8c3d9fd8f0a32b9c9>::operator()   magictarget.cpp:1257
namespace f4m_140c6ebc0 {
struct Actor;
struct ActiveEffect_140c6ebc0;
struct EffectSetting_140c6ebc0;
struct MagicTarget_140c6ebc0;

extern "C" {
bool ActiveEffect_IsCaster(ActiveEffect_140c6ebc0* pEffect, const Actor* pActor);
EffectSetting_140c6ebc0* ActiveEffect_QEffectSetting(ActiveEffect_140c6ebc0* pEffect);
void ActiveEffect_Dispel(ActiveEffect_140c6ebc0* pEffect, bool bDispel);
void MagicTarget_QueueRemoveEffect(MagicTarget_140c6ebc0* pTarget, ActiveEffect_140c6ebc0& effect);
}

// src: PC_PDB_2019 0x140c6ebc0
// addr: 0x140c6ebc0
struct ActiveEffect_140c6ebc0
{
    void* pVtable;                     // +0x00
    unsigned char pad[0x84 - 0x08];    // +0x08
    unsigned int uiFlags;              // +0x84
};

struct EffectSetting_140c6ebc0
{
    unsigned char pad[0xd0];           // +0x00
    int eArchetype;                    // +0xd0
};

struct MagicTarget_140c6ebc0
{
    unsigned char pad[0x08];
};

// Captured smart pointers of the lambda: the effect to test, the archetype
// object and the target that owns the effect list.
struct DispelContext_140c6ebc0
{
    ActiveEffect_140c6ebc0* pEffectToCheck;      // +0x00
    void* pArchetypeCheck;             // +0x08
    MagicTarget_140c6ebc0* pTarget;              // +0x10
};

// src: reasoned - dispels an active effect whose archetype matches the captured effect.
int lambda_f184e560_op_call(DispelContext_140c6ebc0* ctx, ActiveEffect_140c6ebc0** ppEffect)
{
    ActiveEffect_140c6ebc0* pCheckEffect = ctx->pEffectToCheck;
    ActiveEffect_140c6ebc0* pEffect = *ppEffect;
    void* pVtable = *(void**)pCheckEffect;

    bool bCaster = pVtable == nullptr || ActiveEffect_IsCaster(pEffect, (const Actor*)pVtable);

    if (pEffect != nullptr && ((unsigned char)((unsigned int)pEffect->uiFlags >> 0x12) & 1) == 0)
    {
        EffectSetting_140c6ebc0* pSetting = ActiveEffect_QEffectSetting(pEffect);
        if (pSetting->eArchetype == *(const int*)ctx->pArchetypeCheck && bCaster)
        {
            ActiveEffect_Dispel(pEffect, true);
            MagicTarget_QueueRemoveEffect(ctx->pTarget, *pEffect);
        }
    }
    return 1;
}
}   // namespace f4m_140c6ebc0

// @f4 0x140c6ec70
// <lambda_3cfa351a1811d74d58f3f33171c5d7e2>::operator()   magictarget.cpp:1279
namespace f4m_140c6ec80 {
uint64_t ActiveEffect_Dispel(uint64_t, uint32_t, uint64_t);

uint32_t lambda_3cfa351a_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x84);
        if (!((static_cast<uint8_t>((value2 >> 0x12)) & 1) != 0)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value1 + 0x60);
            if (!(value5 != value4)) {
                const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                const uint8_t value7 = *reinterpret_cast<const uint8_t*>(value6);
                ActiveEffect_Dispel(value1, static_cast<uint32_t>(value7), arg1);
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_140c6ec80

// @f4 0x140c6ecd0
// <lambda_eaaee81ea4c477e5e212252bb224cf52>::operator()   magictarget.cpp:1297
namespace f4m_140c6ece0 {
extern "C" void ActiveEffect_Dispel(void* self, uint8_t flag);

extern "C" int lambda_eaaee81e_op_call(void** self, void** param)
{
    void* obj = *param;
    if (obj != nullptr) {
        uint8_t* flag = reinterpret_cast<uint8_t*>(*self);
        if (*flag != 0) {
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x84) |= 0x80000000U;
        }
        ActiveEffect_Dispel(obj, 1);
    }
    return 1;
}
}   // namespace f4m_140c6ece0

// @f4 0x140c6ed10
// `anonymous namespace'::GetEffectsDispel   magictarget.cpp:1319
namespace f4m_140c6ed20 {
// src: REASONED - anonymous-namespace GetEffectsDispel: a spell that is not permanent still
// dispels its effects unless the effect type says otherwise; the dispel effect type asks the
// spell for its own answer.

class MagicItem
{
public:
    bool IsPermanent() const;
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual void V98();
    virtual void V99();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual int GetEffectType() const;
    virtual void V104();
    virtual int GetDispelFlag() const;
};

bool GetEffectsDispel_f(MagicItem const& arSpell)
{
    bool bDispel = !arSpell.IsPermanent();
    if (bDispel)
    {
        switch (arSpell.GetEffectType())
        {
        case 0:
        case 2:
        case 3:
        case 7:
        case 8:
        case 11:
        case 13:
            bDispel = true;
            break;
        case 6:
            bDispel = arSpell.GetDispelFlag() != 0;
            break;
        default:
            break;
        }
    }
    return bDispel;
}
}   // namespace f4m_140c6ed20

// @f4 0x140c6ede0
// <lambda_871b7014622a57dbb57654185dbe3e9f>::operator()   magictarget.cpp:1387
namespace f4m_140c6edf0 {
struct Item_140c6edf0 {
    char pad0[0x48];
    void* owner;            // 0x48
    void* key;              // 0x50
    char pad58[0x20];
    uint32_t state;         // 0x78
    char pad7c[8];
    uint32_t flags;         // 0x84
    bool IsFlagged() const { return (flags >> 18) & 1; }
};

struct Ref_140c6edf0 {
    char pad0[0x50];
    void* key;              // 0x50
};

bool ActiveEffect_IsCaster(Item_140c6edf0* item, Ref_140c6edf0* ref);
bool EffectItem_Compare(void* a, void* b);

struct Closure_140c6edf0 {
    void** owner;               // 0x00
    Ref_140c6edf0** first;      // 0x08
    Ref_140c6edf0** second;     // 0x10
    bool* found;                // 0x18

    int lambda_871b7014_op_call(Item_140c6edf0** item);
};

int Closure_140c6edf0::lambda_871b7014_op_call(Item_140c6edf0** pItem)
{
    Item_140c6edf0* it = *pItem;
    if (it && !it->IsFlagged() && it->owner == *owner) {
        Ref_140c6edf0* a = *first;
        if (!a || ActiveEffect_IsCaster(it, a)) {
            Ref_140c6edf0* b = *second;
            int differs = 1;
            if (b)
                differs = EffectItem_Compare(it->key, b->key) == 0;
            if (differs) {
                it->state = 0;
                *found = true;
            }
        }
    }
    return !*found;
}
}   // namespace f4m_140c6edf0

// @f4 0x140c6eea0
// <lambda_d76a7a8ebac3b0f5e0f5ac24beff67bf>::operator()   magictarget.cpp:1409
namespace f4m_140c6eeb0 {
struct Target_140c6eeb0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void Update(float delay, bool now); // slot 7

    uint8_t unk08[0x40];
    void*   owner; // 0x48
    uint8_t unk50[0x20];
    void*   value; // 0x70
};

// A visitor: sets the value on targets owned by *owner.
struct Visitor_140c6eeb0
{
    int lambda_d76a7a8e_op_call(Target_140c6eeb0** target);

    void** owner; // 0x00
    void** value; // 0x08
};

int Visitor_140c6eeb0::lambda_d76a7a8e_op_call(Target_140c6eeb0** target)
{
    Target_140c6eeb0* t = *target;
    if (t && t->owner == *owner)
    {
        t->value = *value;
        t->Update(0.0f, true);
    }
    return 1;
}
}   // namespace f4m_140c6eeb0

// @f4 0x140c6eef0
// <lambda_7d23c84981b8fb333f3dc71185b0ee4b>::operator()   magictarget.cpp:1590
namespace f4m_140c6ef00 {
class Target_140c6ef00
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual void Slot7(float value, bool flag);
};

struct Handle_140c6ef00
{
    Target_140c6ef00* target;
};

class Owner_140c6ef00
{
public:
    int lambda_7d23c849_op_call(Handle_140c6ef00* handle);
};

int Owner_140c6ef00::lambda_7d23c849_op_call(Handle_140c6ef00* handle)
{
    Target_140c6ef00* target = handle->target;
    if (target)
        target->Slot7(0.0f, true);
    return 1;
}
}   // namespace f4m_140c6ef00

// @f4 0x140c6ef20
// <lambda_7d23c84981b8fb333f3dc71185b0ee4b>::<helper_func_cdecl>   magictarget.cpp:1594
namespace f4m_140c6ef30 {
struct Object;
class Type1_0;

struct Object
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7(float, unsigned char);
};



unsigned int lambda_7d23c849(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (v0)
	{
	v0->V7(0.0f, 1);
	}
	return 1;
}
}   // namespace f4m_140c6ef30

// @f4 0x140c6efb0
// FindActiveEffectByIDFunctor::operator()   magictarget.cpp:1692
namespace f4m_140c6efc0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FindActiveEffectByIDFunctor_op_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        uint16_t value2 = *reinterpret_cast<uint16_t*>(arg0);
        uint16_t value3 = *reinterpret_cast<uint16_t*>((value1 + 0x8C));
        if (value3 == value2) {
            char* value4 = *reinterpret_cast<char**>((arg0 + 0x8));
            if (value1 != value4) {
                long value5 = _InterlockedIncrement(reinterpret_cast<long*>((value1 + 0x8)));
                *reinterpret_cast<char**>((arg0 + 0x8)) = value1;
                if (value4 != 0) {
                    long value6 = _InterlockedDecrement(reinterpret_cast<long*>((value4 + 0x8)));
                    if (value6 == 0) {
                        char* value7 = *reinterpret_cast<char**>(value4);
                        (*reinterpret_cast<void (***)(char*, uint32_t, char*, char*)>(value4))[0](value4, 1, value1, arg0);
                    }
                }
            }
            return 0;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_140c6efc0

// @f4 0x140c6f020
// <lambda_b810f9f5a1ecb12d0c2d7080dca3a748>::operator()   magictarget.cpp:1733
namespace f4m_140c6f030 {
struct Object_140c6f030
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual bool Query();       // +0x40

    char pad08[0x84 - 8];
    uint32_t flags;             // 0x84

    bool IsActive() const { return (~(flags >> 15)) & 1; }
};

struct Result_140c6f030
{
    uint8_t value;
};

struct Collector_140c6f030
{
    Result_140c6f030* result;

    int lambda_b810f9f5_op_call(Object_140c6f030** pobj);
};

int Collector_140c6f030::lambda_b810f9f5_op_call(Object_140c6f030** pobj)
{
    Object_140c6f030* obj = *pobj;
    int found = (obj && obj->IsActive() && obj->Query()) ? 1 : 0;
    result->value = (uint8_t)found;
    return result->value == 0;
}
}   // namespace f4m_140c6f030

// @f4 0x140c6f090
// <lambda_f674adc174130801697f1785fb58ba52>::operator()   magictarget.cpp:1745
namespace f4m_140c6f0a0 {
struct TargetObject
{
    virtual ~TargetObject();
    virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30();
    virtual void vf38(); virtual void vf40();
    virtual bool Check();

    uint8_t pad08[0x7C];
    uint32_t flags;
};

struct ResultHolder
{
    bool* found;
};

uint32_t lambda_f674adc1_op_call(ResultHolder* holder, TargetObject** objPtr)
{
    TargetObject* obj = *objPtr;
    *holder->found = (obj && (static_cast<uint8_t>(~static_cast<uint8_t>(obj->flags >> 15)) & 1) != 0 && obj->Check());
    return *holder->found ? 0 : 1;
}
}   // namespace f4m_140c6f0a0

// @f4 0x140c6f0f0
// `anonymous namespace'::GetTargetObjectReference   magictarget.cpp:1760
namespace f4m_140c6f100 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GetTargetObjectReference_f(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[3](arg0);
    if (result2 != 0) {
        if ((arg0 - 0x110) == 0) {
            char* value3 = *reinterpret_cast<char**>(arg0);
            (*reinterpret_cast<void (***)(char*)>(arg0))[2](arg0);
        }
        return;
    }
    char* value4 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*)>(arg0))[2](arg0);
}
}   // namespace f4m_140c6f100

// @f4 0x140c6f140
// <lambda_4204faf81fdcbbf0811afa471126d9c2>::operator()   magictarget.cpp:1870
namespace f4m_140c6f150 {
class EffectSource {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual float Evaluate(void* a, void* b, void* c);
};

struct ActiveEffect {
    uint8_t unk00[0x48];
    void* a;
    void* b;
    EffectSource* source;
    void* c;
};

struct EffectOwner;
EffectOwner* ActiveEffect_QEffectSetting(ActiveEffect* effect);
void* EffectSetting_GetResistanceVariable(EffectOwner* owner);
void ActiveEffect_ResetMagnitude(ActiveEffect* effect, float magnitude, void* unused1, void* unused2);

struct EffectRefresher {
    uint32_t lambda_4204faf8_op_call(ActiveEffect** effect);

    void* target;
};

// Re-evaluates the effect when it belongs to the target; always continues.
uint32_t EffectRefresher::lambda_4204faf8_op_call(ActiveEffect** effect) {
    if (*effect && ActiveEffect_QEffectSetting(*effect) && EffectSetting_GetResistanceVariable(ActiveEffect_QEffectSetting(*effect)) == target) {
        ActiveEffect* active = *effect;
        EffectSource* source = active->source;
        if (source) {
            ActiveEffect_ResetMagnitude(active, source->Evaluate(active->a, active->b, active->c), 0, 0);
        }
    }
    return 1;
}
}   // namespace f4m_140c6f150

// @f4 0x140c6f220
// <lambda_028c0d67717ffcb7cb4bcc835090c699>::operator()   magictarget.cpp:1926
namespace f4m_140c6f230 {
class DispatchInterface140c6f230_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t) = 0;
};

uint32_t lambda_028c0d67_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value1 != 0)) {
        *reinterpret_cast<uint8_t*>(arg3) = 1;
        return static_cast<uint32_t>(value1 + 0x1);
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
    reinterpret_cast<DispatchInterface140c6f230_24*>(value1)->Invoke(value4, arg3, arg1);
    return 1;
}
}   // namespace f4m_140c6f230

// @f4 0x140c6f270
// <lambda_644f30d05de9d024f63bca3be7fdc922>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c6f280 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_644f30d0_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c6f280

// @f4 0x140c6f2f0
// <lambda_c056861c95d21a6691a47b2043b9b161>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c6f300 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c056861c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c6f300

// @f4 0x140c6f370
// <lambda_c5b8e37212bb089b14da4b53269847a8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c6f380 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c5b8e372_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c6f380

// @f4 0x140c6f400
// <lambda_eaa23241c6f71b063a661ca08402107e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c6f410 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_eaa23241_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c6f410

// @f4 0x140c6f450
// <lambda_eaa23241c6f71b063a661ca08402107e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c6f460 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_eaa23241(ManagedObject* const& object)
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
}   // namespace f4m_140c6f460

// @f4 0x140c6f4d0
// <lambda_001df3ca2d1029c40a70fdf50835d5a4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c6f4e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_001df3ca_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c6f4e0

// @f4 0x140c6f4f0
// <lambda_001df3ca2d1029c40a70fdf50835d5a4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c6f500 {
// Singleton instance pointer for BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>.
extern unsigned __int64 DAT_1438ccfd8;

// BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>::Force // src: PDB 1.10.155
extern void BSResource_EntryDB_Force(unsigned __int64 aInstance, unsigned __int64 aHandle);

// <lambda_001df3ca2d1029c40a70fdf50835d5a4>::<helper_func_cdecl> // src: PDB 1.10.155
char lambda_001df3ca(unsigned __int64 aHandle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, aHandle);
    return 1;
}
}   // namespace f4m_140c6f500

// @f4 0x140c6f560
// <lambda_6fa0dd5e9671a204c85ee6f1f915060d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c6f570 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c6f570 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c6f570 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c6f570* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c6f570* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_6fa0dd5e_op_call(void* context, Entry140c6f570** item)
{
    EntryManager140c6f570* manager = DAT_1458cd0a0;
    Entry140c6f570* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c6f570

// @f4 0x140c6f5b0
// <lambda_6fa0dd5e9671a204c85ee6f1f915060d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c6f5c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6fa0dd5e(ManagedObject* const& object)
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
}   // namespace f4m_140c6f5c0

// @f4 0x140c6f620
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_028c0d67717ffcb7cb4bcc835090c699> >   bstarray.h:614
namespace f4m_140c6f630 {
// src: RTTI
class ActiveEffect {
public:
    virtual ~ActiveEffect();
    virtual void UnidentifiedSlot01();
    virtual void UnidentifiedSlot02();
    virtual void UnidentifiedSlot03();
    virtual void UnidentifiedSlot04();
    virtual void UnidentifiedSlot05();
    virtual void UnidentifiedSlot06();
    virtual void UnidentifiedSlot07();
    virtual void UnidentifiedSlot08();
    virtual void UnidentifiedSlot09();
    virtual void UnidentifiedSlot10();
    virtual void UnidentifiedSlot11();
    virtual void UnidentifiedSlot12();
    virtual void LoadGame(void* buffer); // src: reasoned from the effect callback and its captured buffer

    long refCount; // src: reasoned from intrusive reference release
};

// src: PC_PDB_2019 0x140c73040
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        RefCountPolicy::Release(object);
    }

    T* get() const { return object; } // src: reasoned from pointee access

private:
    T* object;
};

// src: PC_PDB_2019
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* position = nullptr) : position(position) {}
    BSTArrayIterator(const BSTArrayIterator& other) : position(other.position) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& other)
    {
        if (this != &other)
            position = other.position;
        return *this;
    }

    bool operator!=(T* other) const { return position != other; }
    bool CanCompare() const { return true; }
    T& operator*() const { return *position; }
    BSTArrayIterator& operator++()
    {
        ++position;
        return *this;
    }

    ptrdiff_t operator-(const BSTArrayIterator& other) const { return position - other.position; }
    T* get() const { return position; } // src: reasoned from iterator address

protected:
    void Reset() { position = nullptr; }

private:
    T* position;
};

// src: PC_PDB_2019
template <class T>
class BSTArrayConstIterator : public BSTArrayIterator<T> {
public:
    explicit BSTArrayConstIterator(const BSTArrayIterator<T>& other)
    {
        BSTArrayIterator<T>::operator=(other);
    }
    ~BSTArrayConstIterator() { this->Reset(); }
};

// src: PC_PDB_2019 0x140c6f630
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;

    __forceinline Iterator begin() { return GetIterator(0); }
    __forceinline T* EndPosition() throw()
    {
        if (!size)
            return nullptr;
        return Items() + size;
    }
    void Remove(uint32_t index, uint32_t count); // src: PC_PDB_2019 0x140c73040

    T* Items() { return static_cast<T*>(this->data); } // src: reasoned from allocator storage
    __forceinline Iterator GetIterator(uint32_t index)
    {
        if (!size)
            return Iterator();
        return Iterator(Items() + index);
    }

    __forceinline Iterator RemoveFast(Iterator curr)
    {
        uint32_t index = static_cast<uint32_t>(curr.get() - Items());
        uint32_t tailCount = size - index - 1;
        uint32_t moveCount = tailCount < 1u ? tailCount : 1u;
        Items()[index].~T();
        MoveItems(Items(), index, size - moveCount, moveCount, sizeof(T));
        --size;
        return GetIterator(index);
    }

    __forceinline Iterator RemoveAt(Iterator curr)
    {
        uint32_t index = static_cast<uint32_t>(curr.get() - Items());
        Remove(index, 1);
        return GetIterator(index);
    }
};

typedef BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> ActiveEffectPtr;
typedef BSTArray<ActiveEffectPtr, BSTArrayHeapAllocator> ActiveEffectArray;

// src: reasoned from the captured argument and removal of empty entries
struct LoadEffectPredicate {
    void*& buffer;

    bool operator()(const ActiveEffectPtr& effect) const
    {
        if (effect.get()) {
            effect.get()->LoadGame(buffer);
            return false;
        }
        return true;
    }
};

// src: PC_PDB_2019 0x140c6f630
void BSTArray_ConditionalRemove(ActiveEffectArray* effects, const LoadEffectPredicate& aFunctor, bool abRemoveFast)
{
    ActiveEffectArray::Iterator curr = effects->begin();
    while (curr.CanCompare() && BSTArrayConstIterator<ActiveEffectPtr>(curr) != effects->EndPosition()) {
        if (!aFunctor(*curr))
            ++curr;
        else if (abRemoveFast)
            curr = effects->RemoveFast(curr);
        else
            curr = effects->RemoveAt(curr);
    }
}
}   // namespace f4m_140c6f630

// @f4 0x140c6f800
// Find<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,ArrayEqualFunctor<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,ActiveEffect *>,BSTArrayHeapAllocator,ActiveEffect    bstarrayalg.h:197
namespace f4m_140c6f810 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c6f810

// @f4 0x140c6f850
// Find<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator,ActiveEffect *>   bstarrayalg.h:220
namespace f4m_140c6f860 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c6f860

// @f4 0x140c6f9f0
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<MagicTarget::DispelFromBoundObject>   bstarray.h:676
namespace f4m_140c6fa00 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int MagicTarget_DispelFromBoundObject_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_9(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = MagicTarget_DispelFromBoundObject_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c6fa00

// @f4 0x140c6fa60
// ActiveEffectList::ForEach<MagicTarget::DispelFromBoundObject>   magictarget.h:62
namespace f4m_140c6fa70 {
class TESObjectREFR;

void BSTArray_ForEach_9(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach()
{
    unk18++;
    BSTArray_ForEach_9(this);
    unk18--;
}
}   // namespace f4m_140c6fa70

// @f4 0x140c6fa80
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::HasSameUsageEffect>   bstarray.h:676
namespace f4m_140c6fa90 {
namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    volatile long lRefCount;           // +0x08
    char pad0c[0x50 - 0x0c];
    class EffectSetting* pUsage;       // +0x50
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->lRefCount); }
    template <class T>
    static void Release(T* apObject)
    {
        if (!_InterlockedDecrement(&apObject->lRefCount))
            delete apObject;
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pObject;
        T* pOld = pObject;
        if (pNew != pOld) {
            if (pNew)
                RefCountPolicy::Acquire(pNew);
            pObject = pNew;
            if (pOld)
                RefCountPolicy::Release(pOld);
        }
        return *this;
    }
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};

namespace
{
    struct HasSameUsageEffect
    {
        BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& arspEffect)
        {
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            if (arspEffect && arspEffect->pUsage == pUsage) {
                spFoundEffect = arspEffect;
                eResult = BSContainer::kStop;
            }
            return eResult;
        }

        EffectSetting* pUsage;                         // +0x00
        BSTSmartPointer<ActiveEffect> spFoundEffect;   // +0x08
    };
}

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    T& operator*() const { return *pCurrent; }
    T* pCurrent;
};

template <class F, class I>
struct CallFunctorT
{
    __forceinline CallFunctorT(F& arFunctor, I& arIter) : rFunctor(arFunctor), rIter(arIter) {}
    __forceinline BSContainer::ForEachResult operator()() const { return rFunctor(*rIter); }
    F& rFunctor;
    I& rIter;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(A::data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(A::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);

};

template <class T, class A>
template <class F>
BSContainer::ForEachResult BSTArray<T, A>::ForEach(F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
    {
        CallFunctorT<F, iterator> kCall(functor, kIter);
        eResult = kCall();
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}

// src: PC_PDB_2019 0x140c6fa90
template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator>::ForEach<HasSameUsageEffect>(HasSameUsageEffect&);
}   // namespace f4m_140c6fa90

// @f4 0x140c6fb40
// ActiveEffectList::ForEach<`anonymous namespace'::HasSameUsageEffect>   magictarget.h:62
namespace f4m_140c6fb50 {
class TESObjectREFR;

void BSTArray_ForEach_10(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_2();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_2()
{
    unk18++;
    BSTArray_ForEach_10(this);
    unk18--;
}
}   // namespace f4m_140c6fb50

// @f4 0x140c6fb60
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::ResetElapsedTimeMatchingEffects>   bstarray.h:676
namespace f4m_140c6fb70 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int ResetElapsedTimeMatchingEffects_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_11(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = ResetElapsedTimeMatchingEffects_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c6fb70

// @f4 0x140c6fbd0
// ActiveEffectList::ForEach<`anonymous namespace'::ResetElapsedTimeMatchingEffects>   magictarget.h:62
namespace f4m_140c6fbe0 {
class TESObjectREFR;

void BSTArray_ForEach_11(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_3();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_3()
{
    unk18++;
    BSTArray_ForEach_11(this);
    unk18--;
}
}   // namespace f4m_140c6fbe0

// @f4 0x140c6fbf0
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_0269be6f67ce099fbe8f98ee00c9f5a0> >   bstarray.h:700
namespace f4m_140c6fc00 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class EffectItem;

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 (ActiveEffect, 152 bytes: pEffect at 0x50)
class ActiveEffect
{
public:
    float GetMagnitude() const;

    char cData[0x50];
    EffectItem* pEffect;
};

// The lambda in MagicTarget.cpp that adds up the magnitude of the active effects of an effect item.
class lambda_0269be6f67ce099fbe8f98ee00c9f5a0
{
public:
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect>& arspEffect) const
    {
        ActiveEffect* pEffect = arspEffect;
        if (pEffect && pEffect->pEffect == rpEffectItem)
        {
            float& rfTotal = rfMagnitude;
            rfTotal += pEffect->GetMagnitude();
        }
        return BSContainer::Continue;
    }

    EffectItem* const& rpEffectItem;
    float& rfMagnitude;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x140c6fc00
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect> >::ForEach<lambda_0269be6f67ce099fbe8f98ee00c9f5a0>(const lambda_0269be6f67ce099fbe8f98ee00c9f5a0& functor);
}   // namespace f4m_140c6fc00

// @f4 0x140c6fc70
// ActiveEffectList::ForEach<<lambda_0269be6f67ce099fbe8f98ee00c9f5a0> >   magictarget.h:69
namespace f4m_140c6fc80 {
class TESObjectREFR;

void BSTArray_ForEach_12(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_4();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_4()
{
    unk18++;
    BSTArray_ForEach_12(this);
    unk18--;
}
}   // namespace f4m_140c6fc80

// @f4 0x140c6fc90
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_02bc31ecac0e97da3d60470e940ebe3f> >   bstarray.h:700
namespace f4m_140c6fca0 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
namespace EffectArchetypes {enum ArchetypeID {};}
class EffectSetting {
public:EffectArchetypes::ArchetypeID Archetype()const{return *reinterpret_cast<const EffectArchetypes::ArchetypeID*>(reinterpret_cast<const char*>(this)+208);}
};
class ActiveEffect {
public:
 EffectSetting* QEffectSetting()const;
 bool TestFlagClear(unsigned int bit)const {
  unsigned int flags=*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this)+132);
  unsigned char clearBits=static_cast<unsigned char>(~(flags>>bit));return (clearBits&1)!=0;
 }
};struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(const F&);
};
struct FindArchetypeEffectVisitor {
 const EffectArchetypes::ArchetypeID& archetype;const bool& includeFlagged;ActiveEffect*& found;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry)const {
  if(entry.get()&&entry.get()->QEffectSetting()->Archetype()==archetype&&(includeFlagged||entry.get()->TestFlagClear(15)))found=entry.get();
  return static_cast<BSContainer::ForEachResult>(found==0);
 }
};
// src: PC_PDB_2019 0x140c6fca0
// src: reasoned name for the archetype-selection visitor captures
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<FindArchetypeEffectVisitor>(const FindArchetypeEffectVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}
}   // namespace f4m_140c6fca0

// @f4 0x140c6fd50
// ActiveEffectList::ForEach<<lambda_02bc31ecac0e97da3d60470e940ebe3f> >   magictarget.h:69
namespace f4m_140c6fd60 {
class TESObjectREFR;

void BSTArray_ForEach_7(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_5();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_5()
{
    unk18++;
    BSTArray_ForEach_7(this);
    unk18--;
}
}   // namespace f4m_140c6fd60

// @f4 0x140c6fd70
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_05ee6a9e4ed35b1bc926caa169fbac60> >   bstarray.h:700
namespace f4m_140c6fd80 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_05ee6a9e_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_13(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_05ee6a9e_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c6fd80

// @f4 0x140c6fde0
// ActiveEffectList::ForEach<<lambda_05ee6a9e4ed35b1bc926caa169fbac60> >   magictarget.h:69
namespace f4m_140c6fdf0 {
class TESObjectREFR;

void BSTArray_ForEach_13(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_6();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_6()
{
    unk18++;
    BSTArray_ForEach_13(this);
    unk18--;
}
}   // namespace f4m_140c6fdf0

// @f4 0x140c6fe00
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_1b8a4bc1ca57837682d658a0bc1dfbb0> >   bstarray.h:700
namespace f4m_140c6fe10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    int m10;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    Object5* m0;
    Object4* m8;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    unsigned char m0;
};

extern "C" void* ActiveEffect_QEffectSetting(void* obj);

int BSTArray_ForEach_14(Object* apArg1, Object3* apArg2)
{
    void* value;
    if (apArg1->m10 == 0)
    {
        value = 0;
    }
    else
    {
        value = apArg1->m0;
    }
    void* value2;
    if (apArg1->m10 == 0)
    {
        value2 = 0;
    }
    else
    {
        value2 = (uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)apArg1->m10) * 8;
    }
    int result = 1;
    if ((void*)value != (void*)value2)
    {
        Object2* cur = (Object2*)value;
        do
        {
            int value5;
            if (cur->m0 != 0 && ActiveEffect_QEffectSetting(cur->m0) == (void*)apArg2->m8->m0)
            {
                value5 = 1;
            }
            else
            {
                value5 = 0;
            }
            apArg2->m0->m0 = (unsigned char)value5;
            result = (apArg2->m0->m0 == 0);
            if (result != 1)
            {
                break;
            }
            cur = (Object2*)((uint8_t*)cur + 0x8);
        } while (((void*)(cur)) != (void*)value2);
    }
    return result;
}
}   // namespace f4m_140c6fe10

// @f4 0x140c6fea0
// ActiveEffectList::ForEach<<lambda_1b8a4bc1ca57837682d658a0bc1dfbb0> >   magictarget.h:69
namespace f4m_140c6feb0 {
class TESObjectREFR;

void BSTArray_ForEach_14(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_7();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_7()
{
    unk18++;
    BSTArray_ForEach_14(this);
    unk18--;
}
}   // namespace f4m_140c6feb0

// @f4 0x140c6fec0
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_31314e8005e1e1b64329dd0bb49515a8> >   bstarray.h:700
namespace f4m_140c6fed0 {
class ActiveEffect;
class MagicItem;
class EffectItem;

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    uint64_t unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40;
    MagicItem* pSpell;
    EffectItem* pEffect;
};

enum ForEachResult { kStop, kContinue };

struct FindEffectFunctor
{
    MagicItem*& spell;
    EffectItem*& effectItem;
    ActiveEffect*& found;

    ForEachResult operator()(ActiveEffect* apEffect) const
    {
        if (apEffect && apEffect->pSpell == spell && apEffect->pEffect == effectItem)
            found = apEffect;
        return found ? kStop : kContinue;
    }
};

class ActiveEffectList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(ActiveEffect** apEntry) : entry(apEntry) {}
        ActiveEffect*& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        ActiveEffect** entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data));
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data) + size);
    }

    ForEachResult BSTArray_ForEach_15(const FindEffectFunctor& arFunctor) const;
};

// src: PC_PDB_2019 0x140c6fed0 (BSTArray<BSTSmartPointer<ActiveEffect>>::ForEach<lambda>; a template over a lambda, so placeholder name)
ForEachResult ActiveEffectList::BSTArray_ForEach_15(const FindEffectFunctor& arFunctor) const
{
    ForEachResult result = kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        result = arFunctor(*it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140c6fed0

// @f4 0x140c6ff40
// ActiveEffectList::ForEach<<lambda_31314e8005e1e1b64329dd0bb49515a8> >   magictarget.h:69
namespace f4m_140c6ff50 {
class TESObjectREFR;

void BSTArray_ForEach_15(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_8();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_8()
{
    unk18++;
    BSTArray_ForEach_15(this);
    unk18--;
}
}   // namespace f4m_140c6ff50

// @f4 0x140c6ff60
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_3cfa351a1811d74d58f3f33171c5d7e2> >   bstarray.h:700
namespace f4m_140c6ff70 {
struct EffectSetting;
struct ActiveEffect
{
    uint8_t effectState[0x60];
    const EffectSetting* setting;
    uint8_t timingState[0x1c];
    uint32_t flags;

    bool IsDispelled() const { return (flags & (1u << 18)) ? true : false; }
    void ActiveEffect_Dispel(bool force);
};

struct DispelVisitor
{
    const EffectSetting* const* setting;
    const bool* force;

    void Visit(ActiveEffect* effect) const
    {
        if (effect && !effect->IsDispelled() && effect->setting == *setting)
            effect->ActiveEffect_Dispel(*force);
    }
};

struct ActiveEffects
{
    ActiveEffect** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    ActiveEffect* const* GetIterator(uint32_t index) const
    {
        ActiveEffect* const* iterator = 0;
        if (size != 0)
            iterator = entries + index;
        return iterator;
    }
};

enum VisitResult { Continue = 1 };

VisitResult BSTArray_ForEach_16(const ActiveEffects* effects, const DispelVisitor* visitor)
{
    ActiveEffect* const* begin = effects->GetIterator(0);
    ActiveEffect* const* end = effects->GetIterator(effects->size);
    for (ActiveEffect* const* entry = begin; entry != end; ++entry)
        visitor->Visit(*entry);
    return Continue;
}
}   // namespace f4m_140c6ff70

// @f4 0x140c6ffe0
// ActiveEffectList::ForEach<<lambda_3cfa351a1811d74d58f3f33171c5d7e2> >   magictarget.h:69
namespace f4m_140c6fff0 {
class TESObjectREFR;

void BSTArray_ForEach_16(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_9();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_9()
{
    unk18++;
    BSTArray_ForEach_16(this);
    unk18--;
}
}   // namespace f4m_140c6fff0

// @f4 0x140c70000
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_4204faf81fdcbbf0811afa471126d9c2> >   bstarray.h:700
namespace f4m_140c70010 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
// Traversal/API precedent: submitted sub_6bafddc8f1d44a628ccb,
// sol-3/clm_cc464684ba994ff0ab28/candidate.cpp. Own target semantics below.
// Layouts: PC_PDB_2019 Mathisto edec9b8; lane2 600-active174 Library evidence.
class MagicItem; class Actor; class EffectItem; class TESBoundObject; class ActorValueInfo; class ActiveEffect;
class EffectSetting { public: const ActorValueInfo* GetResistanceVariable() const; };
class MagicTarget {
public:
    struct IPostCreationModification;
    // Minimal ABI view until the shared header supplies the virtual interface.
    // The native MagicTarget vtable slot8 resolves to CheckResistance, verified
    // locally and by PC_PDB_2019 function 0x140c6d370.
    float CheckResistance(const MagicItem* spell, EffectItem* effect, TESBoundObject* source) const {
        typedef float (*Check)(const MagicTarget*, const MagicItem*, EffectItem*, TESBoundObject*);
        return reinterpret_cast<Check>((*reinterpret_cast<void* const* const*>(this))[8])(this, spell, effect, source);
    }
};
class BSIntrusiveRefCounted { public: unsigned int uiRefCount; };
class ReferenceEffectController { public: virtual ~ReferenceEffectController(); };
template<int I,int A> class BSUntypedPointerHandle { public: unsigned int iBits; };
template<class T,class Handle> class BSPointerHandle : public Handle {};
class TESObjectREFR; class NiNode;
class ActiveEffectReferenceEffectController : public ReferenceEffectController {
public: ActiveEffect* pEffect; NiPoint3 WindPoint; BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hTarget;
};
class BSSoundHandle {public: unsigned int iSoundID; bool bAssumeSuccess; unsigned char eState;};
template<class T> class NiPointer { public: T* pObject; };
class ActiveEffect : public BSIntrusiveRefCounted {
public:
    virtual ~ActiveEffect();
    ActiveEffectReferenceEffectController HitEffectController;
    BSSoundHandle PersistentSound;
    BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > hCaster;
    NiPointer<NiNode> spSourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
    EffectSetting* QEffectSetting() const;
    template<class Modification> void ResetMagnitude(float,Actor*,Modification*);
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(const F&);
};
struct RecalculateResistanceEffectsVisitor {
    const ActorValueInfo* resistance;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry) const {
        if (entry.get() && entry.get()->QEffectSetting() && entry.get()->QEffectSetting()->GetResistanceVariable() == resistance) {
            ActiveEffect* effect = entry.get();
            if (effect->pTarget) {
                float value = effect->pTarget->CheckResistance(effect->pSpell,effect->pEffect,effect->pSource);
                effect->ResetMagnitude<MagicTarget::IPostCreationModification>(value,0,0);
            }
        }
        return BSContainer::Continue;
    }
};
// src: PC_PDB_2019 0x140c70010
// src: reasoned name for resistance recalculation callback
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<RecalculateResistanceEffectsVisitor>(const RecalculateResistanceEffectsVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}



static_assert(offsetof(ActiveEffect,pSpell)==72,"Spell layout");
static_assert(offsetof(ActiveEffect,pTarget)==88,"Target layout");
}   // namespace f4m_140c70010

// @f4 0x140c700b0
// ActiveEffectList::ForEach<<lambda_4204faf81fdcbbf0811afa471126d9c2> >   magictarget.h:69
namespace f4m_140c700c0 {
class TESObjectREFR;

void BSTArray_ForEach_8(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_10();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_10()
{
    unk18++;
    BSTArray_ForEach_8(this);
    unk18--;
}
}   // namespace f4m_140c700c0

// @f4 0x140c700d0
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_46f3ff28dae0dd8a0a6d3d65c24acb4c> >   bstarray.h:700
namespace f4m_140c700e0 {
struct Object_140c700e0;

uint64_t ActiveEffect_QEffectSetting(Object_140c700e0* object);
float ActiveEffect_GetMagnitude(Object_140c700e0* object);

struct ItemList_140c700e0
{
    Object_140c700e0** data;    // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Object_140c700e0** begin() { return size == 0 ? 0 : data; }
    Object_140c700e0** end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_17(struct Query_140c700e0* query);
};

struct Query_140c700e0
{
    const uint64_t* key;        // 0x00
    float* out;                 // 0x08
};

// Finds the first object whose key matches and writes its value out; returns false when found.
int ItemList_140c700e0::BSTArray_ForEach_17(Query_140c700e0* query)
{
    Object_140c700e0** it = begin();
    Object_140c700e0** last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        if (*it)
        {
            uint64_t k = ActiveEffect_QEffectSetting(*it);
            if (k == *query->key)
            {
                *query->out = ActiveEffect_GetMagnitude(*it);
                result = 0;
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_140c700e0

// @f4 0x140c70160
// ActiveEffectList::ForEach<<lambda_46f3ff28dae0dd8a0a6d3d65c24acb4c> >   magictarget.h:69
namespace f4m_140c70170 {
class TESObjectREFR;

void BSTArray_ForEach_17(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_11();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_11()
{
    unk18++;
    BSTArray_ForEach_17(this);
    unk18--;
}
}   // namespace f4m_140c70170

// @f4 0x140c70180
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_52cab9485cddb41f40b9380f1930a364> >   bstarray.h:700
namespace f4m_140c70190 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_52cab948_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_18(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_52cab948_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c70190

// @f4 0x140c701f0
// ActiveEffectList::ForEach<<lambda_52cab9485cddb41f40b9380f1930a364> >   magictarget.h:69
namespace f4m_140c70200 {
class TESObjectREFR;

void BSTArray_ForEach_18(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_12();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_12()
{
    unk18++;
    BSTArray_ForEach_18(this);
    unk18--;
}
}   // namespace f4m_140c70200

// @f4 0x140c70210
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_592734d0a59430b34c087a05affb6a9b> >   bstarray.h:700
namespace f4m_140c70220 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class MagicItem;class Actor;struct EffectItem;
class ActiveEffect {
public:
 bool IsCaster(const Actor*)const;void Dispel(bool);
 MagicItem* Spell()const{return *reinterpret_cast<MagicItem*const*>(reinterpret_cast<const char*>(this)+72);}
 EffectItem* Effect()const{return *reinterpret_cast<EffectItem*const*>(reinterpret_cast<const char*>(this)+80);}
 bool TestFlag(unsigned int bit)const{unsigned int flags=*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this)+132);unsigned char shifted=static_cast<unsigned char>(flags>>bit);return (shifted&1)!=0;}
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(const F&);
};
struct DispelMatchingEffectsVisitor {
 MagicItem* const& spell;Actor* const& caster;EffectItem* const& effectRecord;const bool& stopAfterOne;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry)const {
  ActiveEffect* effect=entry.get();
  if(effect&&!effect->TestFlag(18)&&effect->Spell()==spell&&(!caster||effect->IsCaster(caster))&&effect->Effect()==effectRecord){
   effect->Dispel(true);
   if(stopAfterOne)return BSContainer::Stop;
  }
  return BSContainer::Continue;
 }
};
// src: PC_PDB_2019 0x140c70220
// src: reasoned name for matching-effect visitor captures
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<DispelMatchingEffectsVisitor>(const DispelMatchingEffectsVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}
}   // namespace f4m_140c70220

// @f4 0x140c702f0
// ActiveEffectList::ForEach<<lambda_592734d0a59430b34c087a05affb6a9b> >   magictarget.h:69
namespace f4m_140c70300 {
class TESObjectREFR;

void BSTArray_ForEach(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_13();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_13()
{
    unk18++;
    BSTArray_ForEach(this);
    unk18--;
}
}   // namespace f4m_140c70300

// @f4 0x140c70310
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_603a34622b7c8d68c7fc1d57fea280c7> >   bstarray.h:700
namespace f4m_140c70320 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_603a3462_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_19(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_603a3462_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c70320

// @f4 0x140c70380
// ActiveEffectList::ForEach<<lambda_603a34622b7c8d68c7fc1d57fea280c7> >   magictarget.h:69
namespace f4m_140c70390 {
class TESObjectREFR;

void BSTArray_ForEach_19(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_14();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_14()
{
    unk18++;
    BSTArray_ForEach_19(this);
    unk18--;
}
}   // namespace f4m_140c70390

// @f4 0x140c703a0
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_777eb10d8304d61b253faf882e59cba2> >   bstarray.h:700
namespace f4m_140c703b0 {
// BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<<lambda_777eb10d8304d61b253faf882e59cba2> >
// src: PC_PDB_2019 0x140c703b0
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class Actor;
class EffectItem
{
public:
    bool EffectItem_IsHostile() const; // EffectItem::IsHostile
};

class ActiveEffect
{
public:
    bool IsCaster(const Actor* apActor) const;
    char pad[0x50];
    EffectItem* pEffect; // +0x50
};

template <class T> class BSTSmartPointer
{
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
};

struct Lambda_140c703b0
{
    bool* pbResult;
    Actor** ppCaster;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& arEffect) const
    {
        *pbResult = arEffect && arEffect->pEffect->EffectItem_IsHostile() && arEffect->IsCaster(*ppCaster);
        return (BSContainer::ForEachResult)(*pbResult == false);
    }
};

template <class T> class Array_140c703b0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? NULL : (T*)data; }
    T* end() { return size == 0 ? NULL : (T*)data + size; }
    template <class F> BSContainer::ForEachResult ForEach(const F& functor)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (T* it = begin(), *last = end(); it != last; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

template BSContainer::ForEachResult Array_140c703b0<BSTSmartPointer<ActiveEffect> >::ForEach<Lambda_140c703b0>(const Lambda_140c703b0&);
}   // namespace f4m_140c703b0

// @f4 0x140c70450
// ActiveEffectList::ForEach<<lambda_777eb10d8304d61b253faf882e59cba2> >   magictarget.h:69
namespace f4m_140c70460 {
class TESObjectREFR;

void BSTArray_ForEach_6(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_15();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_15()
{
    unk18++;
    BSTArray_ForEach_6(this);
    unk18--;
}
}   // namespace f4m_140c70460

// @f4 0x140c70470
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_7d23c84981b8fb333f3dc71185b0ee4b> >   bstarray.h:700
namespace f4m_140c70480 {
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038(float value, bool flag);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_20();

    Element** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_20()
{
    Element** begin = count == 0 ? 0 : items;
    Element** end = count == 0 ? 0 : items + count;
    for (Element** element = begin; element != end; ++element)
    {
        Element* item = *element;
        if (item)
            item->unknown038(0.0f, true);
    }
    return 1;
}
}   // namespace f4m_140c70480

// @f4 0x140c704d0
// ActiveEffectList::ForEach<<lambda_7d23c84981b8fb333f3dc71185b0ee4b> >   magictarget.h:69
namespace f4m_140c704e0 {
class ActiveEffect
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void Update(float afDelta, bool abFlag);
};

template <class T>
struct BSTSmartPointer
{
    T* pObject;
    T* get() const { return pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase
{
    T* begin() { return size == 0 ? 0 : (T*)data; }
    T* end() { return size == 0 ? 0 : (T*)data + size; }
};

struct Lambda_140c704e0
{
    void operator()(const BSTSmartPointer<ActiveEffect>& spEffect) const
    {
        if (spEffect)
            spEffect->Update(0.0f, true);
    }
};

class ActiveEffectList
{
public:
    BSTArray<BSTSmartPointer<ActiveEffect> > DataA;
    unsigned char ucIterating;
};
// src: PC_PDB_2019 0x140c704e0
void ActiveEffectList_ForEach_16(ActiveEffectList* list, const Lambda_140c704e0& arFunctor)
{
    ++list->ucIterating;
    BSTSmartPointer<ActiveEffect>* it = list->DataA.begin();
    BSTSmartPointer<ActiveEffect>* last = list->DataA.end();
    for (; it != last; ++it)
        arFunctor(*it);
    --list->ucIterating;
}
}   // namespace f4m_140c704e0

// @f4 0x140c70540
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_871b7014622a57dbb57654185dbe3e9f> >   bstarray.h:700
namespace f4m_140c70550 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_871b7014_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_21(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_871b7014_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c70550

// @f4 0x140c705b0
// ActiveEffectList::ForEach<<lambda_871b7014622a57dbb57654185dbe3e9f> >   magictarget.h:69
namespace f4m_140c705c0 {
class TESObjectREFR;

void BSTArray_ForEach_21(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_17();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_17()
{
    unk18++;
    BSTArray_ForEach_21(this);
    unk18--;
}
}   // namespace f4m_140c705c0

// @f4 0x140c70630
// ActiveEffectList::ForEach<<lambda_88b924a527baae1bef60a24c38e8a3c8> >   magictarget.h:69
namespace f4m_140c70640 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class MagicItem;
class ActiveEffect {public:unsigned char omittedMembers[72];MagicItem* pSpell;};struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
  template<class F>BSContainer::ForEachResult ForEach(const F& functor) {
  BSTArrayConstIterator<T> current=begin();const T* finish=end();
  BSContainer::ForEachResult result=BSContainer::Continue;
  for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
  return result;
 }
};
// Reasoned name and captures for MagicTarget.cpp's lambda_88b924a527baae1bef60a24c38e8a3c8.
struct StopAtMatchingSpell {
 MagicItem* const& spell;BSContainer::ForEachResult& result;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry)const {
  ActiveEffect* effect=entry.get();
  if(effect&&effect->pSpell==spell)result=BSContainer::Stop;
  return result;
 }
};
class ActiveEffectList {
public:BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator> DataA;unsigned char ucIterating;
 template<class F>void ForEach(const F& arFunctor);
};
// src: PC_PDB_2019 0x140c70640
template<>void ActiveEffectList::ForEach<StopAtMatchingSpell>(const StopAtMatchingSpell& arFunctor) {
 ++ucIterating;
 DataA.ForEach(arFunctor);
 --ucIterating;
}
}   // namespace f4m_140c70640

// @f4 0x140c706a0
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::ForEach<<lambda_8cf0d58164a9d56279a0286d34f96c7e> >   bstarray.h:712
namespace f4m_140c706b0 {
struct Item_140c706b0;
struct Visitor_140c706b0;

uint32_t lambda_8cf0d581_op_call(Visitor_140c706b0* visitor, Item_140c706b0* item);

struct Array_140c706b0 : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t BSTArray_ForEach_22(Visitor_140c706b0* visitor);
};

// Visits each item until one returns something other than 1, and returns that; 1 when all were visited.
uint32_t Array_140c706b0::BSTArray_ForEach_22(Visitor_140c706b0* visitor)
{
    Item_140c706b0** it = size == 0 ? NULL : static_cast<Item_140c706b0**>(data);
    Item_140c706b0** end = size == 0 ? NULL : static_cast<Item_140c706b0**>(data) + size;
    uint32_t result = 1;
    for (; it != end; ++it)
    {
        result = lambda_8cf0d581_op_call(visitor, *it);
        if (result != 1)
        {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140c706b0

// @f4 0x140c70710
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_aeb720c57f5c348c55b3c850052e9046> >   bstarray.h:700
namespace f4m_140c70720 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class Actor;class EffectSetting;
class ActiveEffect {
public:
 bool IsCaster(const Actor*)const;void Dispel(bool);EffectSetting* QEffectSetting()const;
 bool TestFlag(unsigned int bit)const{unsigned int flags=*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this)+132);unsigned char shifted=static_cast<unsigned char>(flags>>bit);return (shifted&1)!=0;}
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(const F&);
};
struct DispelSettingVisitor;
class MagicTarget {
 friend struct DispelSettingVisitor;
 void QueueRemoveEffect(ActiveEffect&);
};
struct DispelSettingVisitor {
 Actor* const& caster;EffectSetting* const& setting;MagicTarget* target;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry)const {
  ActiveEffect* effect=entry.get();
  bool casterMatches=!caster||effect->IsCaster(caster);
  if(effect&&!effect->TestFlag(18)&&effect->QEffectSetting()==setting&&casterMatches){
   effect->Dispel(true);target->QueueRemoveEffect(*effect);
  }
  return BSContainer::Continue;
 }
};// src: PC_PDB_2019 0x140c70720
// src: reasoned name for matching-effect visitor captures
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<DispelSettingVisitor>(const DispelSettingVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}
}   // namespace f4m_140c70720

// @f4 0x140c707e0
// ActiveEffectList::ForEach<<lambda_aeb720c57f5c348c55b3c850052e9046> >   magictarget.h:69
namespace f4m_140c707f0 {
class TESObjectREFR;

void BSTArray_ForEach_2(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_18();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_18()
{
    unk18++;
    BSTArray_ForEach_2(this);
    unk18--;
}
}   // namespace f4m_140c707f0

// @f4 0x140c70800
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_b6c43b3c85d3057a4f9fb3415fdb90a4> >   bstarray.h:700
namespace f4m_140c70810 {
class MagicItem;
class TESBoundObject;

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    uint64_t unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40;
    MagicItem* pSpell;
    void* pEffect;
    void* pTarget;
    TESBoundObject* pSource;
};

enum ForEachResult { kStop, kContinue };

struct FindEnchantmentEffectFunctor
{
    bool& found;
    MagicItem* const& spell;
    TESBoundObject* const& source;

    ForEachResult operator()(ActiveEffect* const& apEffect) const
    {
        found = apEffect && apEffect->pSpell == spell && apEffect->pSource == source;
        return found ? kStop : kContinue;
    }
};

class ActiveEffectList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(ActiveEffect** apEntry) : entry(apEntry) {}
        ActiveEffect*& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        ActiveEffect** entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data));
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data) + size);
    }

    ForEachResult BSTArray_ForEach_23(const FindEnchantmentEffectFunctor& functor) const;
};

// src: PC_PDB_2019 0x140c70810 (BSTArray<BSTSmartPointer<ActiveEffect>>::ForEach<lambda>; placeholder name)
ForEachResult ActiveEffectList::BSTArray_ForEach_23(const FindEnchantmentEffectFunctor& functor) const
{
    ForEachResult result = kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140c70810

// @f4 0x140c70880
// ActiveEffectList::ForEach<<lambda_b6c43b3c85d3057a4f9fb3415fdb90a4> >   magictarget.h:69
namespace f4m_140c70890 {
class TESObjectREFR;

void BSTArray_ForEach_23(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_19();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_19()
{
    unk18++;
    BSTArray_ForEach_23(this);
    unk18--;
}
}   // namespace f4m_140c70890

// @f4 0x140c708a0
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_b810f9f5a1ecb12d0c2d7080dca3a748> >   bstarray.h:700
namespace f4m_140c708b0 {
// addr: 0x140c708b0
// src: reasoned; PC_PDB_2019 0x140c708b0

struct ActiveEffect_140c708b0 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual bool v08();
    uint8_t pad[0x7c];
    uint32_t flags;
};

struct Lambda_140c708b0 {
    bool* pResult;
};

struct Array_140c708b0 {
    ActiveEffect_140c708b0** data;
    uint32_t cap;
    uint32_t pad;
    uint32_t size;
};

int BSTArray_ForEach_24(Array_140c708b0* arr, const Lambda_140c708b0* fn)
{
    ActiveEffect_140c708b0** it = arr->size == 0 ? 0 : arr->data;
    ActiveEffect_140c708b0** e = arr->size == 0 ? 0 : arr->data + arr->size;
    int r = 1;
    for (; it != e; ++it) {
        ActiveEffect_140c708b0* fx = *it;
        *fn->pResult = fx && ((uint8_t)~(uint8_t)(fx->flags >> 15) & 1 ? fx->v08() : false);
        r = *fn->pResult == false;
        if (r != 1) break;
    }
    return r;
}
}   // namespace f4m_140c708b0

// @f4 0x140c70950
// ActiveEffectList::ForEach<<lambda_b810f9f5a1ecb12d0c2d7080dca3a748> >   magictarget.h:69
namespace f4m_140c70960 {
class TESObjectREFR;

void BSTArray_ForEach_24(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_20();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_20()
{
    unk18++;
    BSTArray_ForEach_24(this);
    unk18--;
}
}   // namespace f4m_140c70960

// @f4 0x140c70970
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_cadb6cdd667341cbf0f4fb03d0d5e3f3> >   bstarray.h:700
namespace f4m_140c70980 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class Actor;class EffectSetting;
class MagicItem;struct EffectItem;class MagicTarget;class TESBoundObject;class ReferenceEffect;
class ActiveEffect {
public:
 unsigned char priorEffectState[72];MagicItem* pSpell;EffectItem* pEffect;MagicTarget* pTarget;TESBoundObject* pSource;BSSimpleList<ReferenceEffect*>* pHitEffects;MagicItem* pDisplacementSpell;
 float fElapsedSeconds,fDuration,fMagnitude;unsigned int uiFlags;
 void Dispel(bool);EffectSetting* QEffectSetting()const;
 bool TestFlag(unsigned int bit)const{unsigned char shifted=static_cast<unsigned char>(uiFlags>>bit);return (shifted&1)!=0;}
};struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(const F&);
};
struct DispelOtherSpellSettingVisitor;
class MagicTarget {
 friend struct DispelOtherSpellSettingVisitor;
 void QueueRemoveEffect(ActiveEffect&);
};
struct DispelOtherSpellSettingVisitor {
 EffectSetting* const& setting;MagicItem* const& excludedSpell;MagicTarget* target;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry)const {
  ActiveEffect* effect=entry.get();
  if(effect&&!effect->TestFlag(18)&&effect->QEffectSetting()==setting&&effect->pSpell!=excludedSpell){
   effect->Dispel(true);target->QueueRemoveEffect(*effect);
  }
  return BSContainer::Continue;
 }
};
// src: PC_PDB_2019 0x140c70980
// src: reasoned names for captures selecting matching effects from a different spell
 template<>template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<DispelOtherSpellSettingVisitor>(const DispelOtherSpellSettingVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}
}   // namespace f4m_140c70980

// @f4 0x140c70a10
// ActiveEffectList::ForEach<<lambda_cadb6cdd667341cbf0f4fb03d0d5e3f3> >   magictarget.h:69
namespace f4m_140c70a20 {
class TESObjectREFR;

void BSTArray_ForEach_25(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_21();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_21()
{
    unk18++;
    BSTArray_ForEach_25(this);
    unk18--;
}
}   // namespace f4m_140c70a20

// @f4 0x140c70a30
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_d76a7a8ebac3b0f5e0f5ac24beff67bf> >   bstarray.h:700
namespace f4m_140c70a40 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class ActiveEffect
{
public:
    void** vtable;
    char pad0[0x40];
    void* unk48;
    char pad1[0x20];
    void* unk70;
};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* ptr;

    operator T*() const { return ptr; }
};

class BSTSmartPointerIntrusiveRefCount
{
};

typedef void (*ActiveEffectVFunc)(ActiveEffect*, float, bool);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* ptr) : current(ptr) {}
        T& operator*() const { return *current; }
        iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const iterator& other) const { return current != other.current; }

        T* current;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)data + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

struct ApplyActiveEffectFunctor_140c70a40
{
    void** match;
    void** value;

    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& item) const
    {
        ActiveEffect* effect = item.ptr;
        if (effect)
        {
            if (effect->unk48 != *match)
                return BSContainer::kContinue;

            void* value = *this->value;
            effect->unk70 = value;
            ActiveEffectVFunc* vtable = *reinterpret_cast<ActiveEffectVFunc**>(effect);
            vtable[0x38 / 8](effect, 0.0f, true);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140c70a40
template <>
template <>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<ApplyActiveEffectFunctor_140c70a40>(const ApplyActiveEffectFunctor_140c70a40& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140c70a40

// @f4 0x140c70ab0
// ActiveEffectList::ForEach<<lambda_d76a7a8ebac3b0f5e0f5ac24beff67bf> >   magictarget.h:69
namespace f4m_140c70ac0 {
class TESObjectREFR;

void BSTArray_ForEach_26(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_22();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_22()
{
    unk18++;
    BSTArray_ForEach_26(this);
    unk18--;
}
}   // namespace f4m_140c70ac0

// @f4 0x140c70ad0
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_eaaee81ea4c477e5e212252bb224cf52> >   bstarray.h:700
namespace f4m_140c70ae0 {
struct Node_140c70ae0
{
    char pad00[0x84];
    uint32_t flags;             // 0x84
};

void ActiveEffect_Dispel(Node_140c70ae0* node, uint8_t flag);

struct NodeList_140c70ae0
{
    Node_140c70ae0** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Node_140c70ae0** begin() { return size == 0 ? 0 : data; }
    Node_140c70ae0** end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_ForEach_27(NodeList_140c70ae0* list, const char** mark)
{
    Node_140c70ae0** it = list->begin();
    Node_140c70ae0** last = list->end();
    for (; it != last; ++it)
    {
        Node_140c70ae0* node = *it;
        if (node)
        {
            if (**mark)
                node->flags |= 0x80000000;
            ActiveEffect_Dispel(node, 1);
        }
    }
    return 1;
}
}   // namespace f4m_140c70ae0

// @f4 0x140c70b40
// ActiveEffectList::ForEach<<lambda_eaaee81ea4c477e5e212252bb224cf52> >   magictarget.h:69
namespace f4m_140c70b50 {
class TESObjectREFR;

void BSTArray_ForEach_27(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_23();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_23()
{
    unk18++;
    BSTArray_ForEach_27(this);
    unk18--;
}
}   // namespace f4m_140c70b50

// @f4 0x140c70b60
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_f184e5600be95db8c3d9fd8f0a32b9c9> >   bstarray.h:700
namespace f4m_140c70b70 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class Actor;
namespace EffectArchetypes {enum ArchetypeID:int;}
class EffectSetting {
public:struct EffectSettingData {unsigned char otherData[96];EffectArchetypes::ArchetypeID eArchetype;};
 unsigned char settingState[112];EffectSettingData data;
};
class ActiveEffect {
public:
 bool IsCaster(const Actor*)const;void Dispel(bool);EffectSetting* QEffectSetting()const;
 bool TestFlag(unsigned int bit)const{unsigned int flags=*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this)+132);unsigned char shifted=static_cast<unsigned char>(flags>>bit);return (shifted&1)!=0;}
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(const F&);
};
struct DispelArchetypeVisitor;
class MagicTarget {
 friend struct DispelArchetypeVisitor;
 void QueueRemoveEffect(ActiveEffect&);
};
struct DispelArchetypeVisitor {
 Actor* const& caster;const EffectArchetypes::ArchetypeID& archetype;MagicTarget* target;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry)const {
  ActiveEffect* effect=entry.get();
  bool casterMatches=!caster||effect->IsCaster(caster);
  if(effect&&!effect->TestFlag(18)&&effect->QEffectSetting()->data.eArchetype==archetype&&casterMatches){
   effect->Dispel(true);target->QueueRemoveEffect(*effect);
  }
  return BSContainer::Continue;
 }
};// src: PC_PDB_2019 0x140c70b70
// src: reasoned name for matching-effect visitor captures
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<DispelArchetypeVisitor>(const DispelArchetypeVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}
}   // namespace f4m_140c70b70

// @f4 0x140c70c30
// ActiveEffectList::ForEach<<lambda_f184e5600be95db8c3d9fd8f0a32b9c9> >   magictarget.h:69
namespace f4m_140c70c40 {
class TESObjectREFR;

void BSTArray_ForEach_3(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_24();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_24()
{
    unk18++;
    BSTArray_ForEach_3(this);
    unk18--;
}
}   // namespace f4m_140c70c40

// @f4 0x140c70c50
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_f674adc174130801697f1785fb58ba52> >   bstarray.h:700
namespace f4m_140c70c60 {
// addr: 0x140c70c60
// src: Fallout4 PC_PDB_2019 0x140c70c60 BSTArray ForEach over ActiveEffect smart pointers

struct ActiveEffect_140c70c60 {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual bool V09();

    char pad08[0x7C];
    unsigned int uiFlags;
};

struct EffectPtr_140c70c60 {
    ActiveEffect_140c70c60* pEffect;
};

struct EffectFunctor_140c70c60 {
    bool* pbResult;
};

struct EffectArray_140c70c60 {
    EffectPtr_140c70c60* pData;
    unsigned int uiCapacity;
    unsigned int uiPad;
    unsigned int uiSize;
};

int BSTArray_ForEach_28(EffectArray_140c70c60* self, const EffectFunctor_140c70c60& arFunctor) {
    EffectPtr_140c70c60* pIter = self->uiSize == 0 ? 0 : self->pData;
    EffectPtr_140c70c60* pEnd = self->uiSize == 0 ? 0 : self->pData + self->uiSize;
    int iResult = 1;
    for (; pIter != pEnd; ++pIter) {
        ActiveEffect_140c70c60* pEffect = pIter->pEffect;
        *arFunctor.pbResult = pEffect && ((unsigned char)~(pEffect->uiFlags >> 15) & 1) && pEffect->V09();
        iResult = *arFunctor.pbResult ? 0 : 1;
        if (iResult != 1)
            break;
    }
    return iResult;
}
}   // namespace f4m_140c70c60

// @f4 0x140c70d00
// ActiveEffectList::ForEach<<lambda_f674adc174130801697f1785fb58ba52> >   magictarget.h:69
namespace f4m_140c70d10 {
class TESObjectREFR;

void BSTArray_ForEach_28(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_25();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_25()
{
    unk18++;
    BSTArray_ForEach_28(this);
    unk18--;
}
}   // namespace f4m_140c70d10

// @f4 0x140c70d20
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_fcde67ea210a7c6728bc5681e3e3deb1> >   bstarray.h:700
namespace f4m_140c70d30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* data;
    uint8_t pad8[0x8];
    uint32_t count;
};

struct Object2
{
    void* ptr;
};

struct Object3
{
    Object6* m0;
    Object4* m8;
    Object5* m10;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    uint8_t flag;
};

struct Object6
{
    void* m0;
};

struct Object7
{
    uint8_t pad0[0x48];
    void* m48;
    void* m50;
    uint8_t pad58[0x2c];
    uint32_t m84;
};

extern "C" bool EffectItem_IsUsageMonitorEffect(void* obj);

int BSTArray_ForEach_5(Object* arr, Object3* functor)
{
    
    Object2* it;
    Object2* end;
    Object* array = arr;
    if (!(((uint32_t)(arr->count)) != 0)) {
        it = nullptr;
    } else {
        it = (Object2*)array->data;
    }
    if (!(((uint32_t)(arr->count)) != 0)) {
        end = nullptr;
    }
    else
    {
        end = (Object2*)((uint8_t*)array->data + (uint64_t)((uint32_t)(arr->count)) * 8);
    }
    int result = 1;
    if (it != end)
    {
        do
        {
            Object7* effect = (Object7*)it->ptr;
            if (effect != nullptr)
            {
                if (effect->m48 == functor->m0->m0)
                {
                    uint8_t bit = (uint8_t)(effect->m84 >> 15);
                    bit = ~bit;
                    if ((bit & 1) != 0)
                    {
                        void* hoist0 = effect->m50;
                        if (!EffectItem_IsUsageMonitorEffect(hoist0))
                        {
                            if (it->ptr != functor->m8->m0)
                            {
                                functor->m10->flag = 0;
                            }
                        }
                    }
                }
            }
            result = functor->m10->flag != 0;
            if (result != 1)
                break;
            it = (Object2*)((uint8_t*)it + 8);
        } while (it != end);
    }
    return result;
}
}   // namespace f4m_140c70d30

// @f4 0x140c70de0
// ActiveEffectList::ForEach<<lambda_fcde67ea210a7c6728bc5681e3e3deb1> >   magictarget.h:69
namespace f4m_140c70df0 {
class TESObjectREFR;

void BSTArray_ForEach_5(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_26();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_26()
{
    unk18++;
    BSTArray_ForEach_5(this);
    unk18--;
}
}   // namespace f4m_140c70df0

// @f4 0x140c70e00
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::DispelEffectFunctor>   bstarray.h:676
namespace f4m_140c70e10 {
// src: PDB 1.10.155
struct MagicItem;

// src: PDB 1.10.155
struct ActiveEffect {
    void* pad[9];
    MagicItem* pSpell;

    MagicItem* GetSpell() const { return pSpell; }
};

// src: PDB 1.10.155
struct DispelEffectFunctor {
    bool remove;
};

// src: BSTArray.h (shared allocator and count types)
struct EffectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool GetEffectsDispel_f(MagicItem* item);
void ActiveEffect_Dispel(ActiveEffect* effect, bool remove);

// src: PC_PDB_2019 0x140c70e10
int BSTArray_ForEach_29(EffectArray* array, DispelEffectFunctor& functor)
{
    EffectArray* self = array;
    uint32_t count = self->base.size;
    ActiveEffect** first = !count ? 0 : (ActiveEffect**)self->allocator.data;
    ActiveEffect** last = !array->base.size ? 0 : (ActiveEffect**)self->allocator.data + count;

    for (ActiveEffect** it = first; it != last; ++it) {
        ActiveEffect* effect = *it;
        MagicItem* spell = effect ? effect->GetSpell() : 0;
        if (spell && GetEffectsDispel_f(spell))
            ActiveEffect_Dispel(*it, functor.remove);
    }
    return 1;
}
}   // namespace f4m_140c70e10

// @f4 0x140c70e80
// ActiveEffectList::ForEach<`anonymous namespace'::DispelEffectFunctor>   magictarget.h:62
namespace f4m_140c70e90 {
class TESObjectREFR;

void BSTArray_ForEach_29(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_27();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_27()
{
    unk18++;
    BSTArray_ForEach_29(this);
    unk18--;
}
}   // namespace f4m_140c70e90

// @f4 0x140c70ea0
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<StartSpellHelpers::DoneEffectGatherFunctor>   bstarray.h:676
namespace f4m_140c70eb0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140c70eb0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// ActiveEffectReferenceEffectController: the hit effects of an active effect.  src: PC_PDB_2019 (32 bytes)
struct Unknown140c70eb0Controller {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
};

// A magic effect active on a target.  src: PC_PDB_2019 (class ActiveEffect: BSIntrusiveRefCounted at 0x08, uiFlags at 0x84)
class ActiveEffect {
public:
    virtual ~ActiveEffect();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    bool IsDone() const { return ((uiFlags >> 18) & 1) != 0; }

    uint32_t uiRefCount;
    Unknown140c70eb0Controller HitEffectController;
    void* PersistentSound;
    uint32_t hCaster;
    void* spSourceNode;
    void* pSpell;
    void* pEffect;
    void* pTarget;
    void* pSource;
    void* pHitEffects;
    void* pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    uint32_t uiFlags;
};

// BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>.  src: PC_PDB_2019 0x140c70eb0
class Unknown140c70eb0EffectPtr {
public:
    Unknown140c70eb0EffectPtr(const Unknown140c70eb0EffectPtr& aRhs) : pObject(aRhs.pObject)
    {
        if (aRhs.pObject) {
            aRhs.pObject->IncRefCount();
        }
    }

    ActiveEffect* operator->() const { return pObject; }

    ActiveEffect* pObject;
};

// A position in the array.
class Unknown140c70eb0Iterator {
public:
    explicit Unknown140c70eb0Iterator(Unknown140c70eb0EffectPtr* item) : item(item) {}
    Unknown140c70eb0EffectPtr*& Get() { return item; }
    Unknown140c70eb0EffectPtr& operator*() const { return *item; }
    Unknown140c70eb0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140c70eb0Iterator& other) const { return item != other.item; }

    Unknown140c70eb0EffectPtr* item;
};

// BSContainer::ForEachResult
enum Unknown140c70eb0Result {
    kStop = 0,
    kContinue = 1
};

// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>.
// src: PC_PDB_2019 0x140c70eb0
class Unknown140c70eb0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140c70eb0Iterator begin()
    {
        Unknown140c70eb0EffectPtr* first = nullptr;
        if (size) {
            first = static_cast<Unknown140c70eb0EffectPtr*>(data);
        }
        return Unknown140c70eb0Iterator(first);
    }
    Unknown140c70eb0Iterator end()
    {
        Unknown140c70eb0EffectPtr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140c70eb0EffectPtr*>(data) + size;
        }
        return Unknown140c70eb0Iterator(last);
    }

    void Add(const Unknown140c70eb0EffectPtr& item)
    {
        Unknown140c70eb0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown140c70eb0EffectPtr));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<Unknown140c70eb0EffectPtr*>(data) + index) Unknown140c70eb0EffectPtr(item);
        }
    }

    Unknown140c70eb0Result BSTArray_ForEach_30(class Unknown140c70eb0DoneEffectGatherFunctor& functor);
};

// Gathers the effects that are done.  src: PC_PDB_2019 (StartSpellHelpers::DoneEffectGatherFunctor, 24 bytes)
class Unknown140c70eb0DoneEffectGatherFunctor {
public:
    Unknown140c70eb0Array Effects;
};

// BSTArray<BSTSmartPointer<ActiveEffect>>::ForEach<StartSpellHelpers::DoneEffectGatherFunctor>  src: PC_PDB_2019 0x140c70eb0
// Adds every effect that is done to the functor's array.
Unknown140c70eb0Result Unknown140c70eb0Array::BSTArray_ForEach_30(Unknown140c70eb0DoneEffectGatherFunctor& functor)
{
    for (auto& effect : *this) {
        if (effect.pObject && effect->IsDone()) {
            Unknown140c70eb0Functor allocatorFunctor;
            allocatorFunctor.vtable = DAT_142c4a948;
            allocatorFunctor.allocator = &functor.Effects;
            uint32_t index = functor.Effects.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocatorFunctor), functor.Effects.capacity, sizeof(Unknown140c70eb0EffectPtr));
            allocatorFunctor.vtable = DAT_142c496c8;
            if (index != (uint32_t)-1) {
                new (static_cast<Unknown140c70eb0EffectPtr*>(functor.Effects.data) + index) Unknown140c70eb0EffectPtr(effect);
            }
        }
    }
    return kContinue;
}
}   // namespace f4m_140c70eb0

// @f4 0x140c70f80
// ActiveEffectList::ForEach<StartSpellHelpers::DoneEffectGatherFunctor>   magictarget.h:62
namespace f4m_140c70f90 {
class TESObjectREFR;

void BSTArray_ForEach_30(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_28();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_28()
{
    unk18++;
    BSTArray_ForEach_30(this);
    unk18--;
}
}   // namespace f4m_140c70f90

// @f4 0x140c70fa0
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<FindActiveEffectByIDFunctor>   bstarray.h:676
namespace f4m_140c70fb0 {
// src: PC_PDB_2019 0x140c70fb0

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    volatile long lRefCount;           // +0x08
    char pad0c[0x8c - 0x0c];
    unsigned short usUniqueID;         // +0x8c
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->lRefCount); }
    template <class T>
    static void Release(T* apObject)
    {
        if (!_InterlockedDecrement(&apObject->lRefCount))
            delete apObject;
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pObject;
        T* pOld = pObject;
        if (pNew != pOld) {
            if (pNew)
                RefCountPolicy::Acquire(pNew);
            pObject = pNew;
            if (pOld)
                RefCountPolicy::Release(pOld);
        }
        return *this;
    }
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};

class FindActiveEffectByIDFunctor
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& arspEffect)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (arspEffect && arspEffect->usUniqueID == usID) {
            spFoundEffect = arspEffect;
            eResult = BSContainer::kStop;
        }
        return eResult;
    }

    unsigned short usID;                           // +0x00
    BSTSmartPointer<ActiveEffect> spFoundEffect;   // +0x08
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    T& operator*() const { return *pCurrent; }
    T* pCurrent;
};

template <class F, class I>
struct CallFunctorT
{
    __forceinline CallFunctorT(F& arFunctor, I& arIter) : rFunctor(arFunctor), rIter(arIter) {}
    __forceinline BSContainer::ForEachResult operator()() const { return rFunctor(*rIter); }
    F& rFunctor;
    I& rIter;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(A::data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(A::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);

};

template <class T, class A>
template <class F>
BSContainer::ForEachResult BSTArray<T, A>::ForEach(F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
    {
        CallFunctorT<F, iterator> kCall(functor, kIter);
        eResult = kCall();
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator>::ForEach<FindActiveEffectByIDFunctor>(FindActiveEffectByIDFunctor&);
}   // namespace f4m_140c70fb0

// @f4 0x140c71060
// ActiveEffectList::ForEach<FindActiveEffectByIDFunctor>   magictarget.h:62
namespace f4m_140c71070 {
class TESObjectREFR;

void BSTArray_ForEach_31(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_29();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_29()
{
    unk18++;
    BSTArray_ForEach_31(this);
    unk18--;
}
}   // namespace f4m_140c71070

// @f4 0x140c71080
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<FindEffectKeywordOnTargetFunctor>   bstarray.h:676
namespace f4m_140c71090 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 (class names)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != nullptr; }

    T* pPtr;
};
class EffectItem;
class MagicItem;

// src: PC_PDB_2019 (class name).  Reasoned fields: the spell and the effect item.
class ActiveEffect {
public:
    uint8_t unk00[0x48];
    MagicItem* pSpell;
    EffectItem* pEffect;
};

// Counts effect items until one matches.  Reasoned class: the base the keyword search derives from.
class EffectItemMatchFunctor {
public:
    virtual ~EffectItemMatchFunctor();
    virtual void Reset();
    virtual bool Match(EffectItem* apEffect);

    BSContainer::ForEachResult operator()(EffectItem* apEffect)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        if (Match(apEffect)) {
            iFoundIndex = iIndex;
            result = BSContainer::Stop;
        } else {
            ++iIndex;
        }
        return result;
    }

    int iFoundIndex;
    unsigned int uiUnk0C;
    int iIndex;
    void* pUnk18;
};

// src: PC_PDB_2019 (class and field names)
class FindEffectKeywordOnTargetFunctor : public EffectItemMatchFunctor {
public:
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        if (arspEffect) {
            result = EffectItemMatchFunctor::operator()(arspEffect->pEffect);
            if (result == BSContainer::Stop) {
                pSpell = arspEffect->pSpell;
            }
        }
        return result;
    }

    MagicItem* pSpell;
};

// src: PC_PDB_2019 0x140c71090
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach(FindEffectKeywordOnTargetFunctor&);
}   // namespace f4m_140c71090

// @f4 0x140c71140
// ActiveEffectList::ForEach<FindEffectKeywordOnTargetFunctor>   magictarget.h:62
namespace f4m_140c71150 {
class TESObjectREFR;

void BSTArray_ForEach_32(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_30();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_30()
{
    unk18++;
    BSTArray_ForEach_32(this);
    unk18--;
}
}   // namespace f4m_140c71150

// @f4 0x140c71160
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<IsSpellTargetFunctor>   bstarray.h:676
namespace f4m_140c71170 {
class MagicItem;
class Effect
{
public:
    bool MatchesReferenceEffectSetting() const;
};
class EffectItem
{
public:
    bool IsUsageMonitorEffect();
};

class ActiveEffect
{
public:
    char pad00[0x48];
    MagicItem* pSpell;          // 0x48
    EffectItem* pEffect;        // 0x50
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class IsSpellTargetFunctor
{
public:
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& aEffect)
    {
        ActiveEffect* effect = aEffect.pPtr;
        bFound = effect && effect->pSpell == pCheckSpell && !effect->pEffect->IsUsageMonitorEffect();
        return bFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    MagicItem* pCheckSpell;
    bool bFound;
};

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);

    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
};

typedef BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> ActiveEffectArray;

// src: PC_PDB_2019 0x140c71170
template <>
template <>
BSContainer::ForEachResult ActiveEffectArray::ForEach<IsSpellTargetFunctor>(IsSpellTargetFunctor& functor)
{
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>* it = begin();
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>* last = end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (it != last)
    {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140c71170

// @f4 0x140c71200
// ActiveEffectList::ForEach<IsSpellTargetFunctor>   magictarget.h:62
namespace f4m_140c71210 {
class TESObjectREFR;

void BSTArray_ForEach_33(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_31();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_31()
{
    unk18++;
    BSTArray_ForEach_33(this);
    unk18--;
}
}   // namespace f4m_140c71210

// @f4 0x140c71220
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<IsSpellTypeTargetFunctor>   bstarray.h:676
namespace f4m_140c71230 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 (class names)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != nullptr; }

    T* pPtr;
};
namespace MagicSystem {
    enum SpellType {
        kSpellType_Spell = 0
    };
}

// src: PC_PDB_2019 (class and member names).  GetSpellType is the 104th virtual function.
class MagicItem {
public:
    virtual ~MagicItem();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void V043();
    virtual void V044();
    virtual void V045();
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual void V059();
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void V068();
    virtual void V069();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V090();
    virtual void V091();
    virtual void V092();
    virtual void V093();
    virtual void V094();
    virtual void V095();
    virtual void V096();
    virtual void V097();
    virtual void V098();
    virtual void V099();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual MagicSystem::SpellType GetSpellType() const;
};

// src: PC_PDB_2019 (class name).  Reasoned fields: the spell, and the inactive flag.
class ActiveEffect {
public:
    bool IsInactive() const { return ((uiFlags >> 18) & 1) != 0; }

    uint8_t unk00[0x48];
    MagicItem* pSpell;
    uint8_t unk50[0x84 - 0x50];
    unsigned int uiFlags;
};

// src: PC_PDB_2019 (class and field names)
class IsSpellTypeTargetFunctor {
public:
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect)
    {
        bFound = arspEffect && arspEffect->pSpell && arspEffect->pSpell->GetSpellType() == eSpellType &&
                 !arspEffect->IsInactive();
        return bFound ? BSContainer::Stop : BSContainer::Continue;
    }

    MagicSystem::SpellType eSpellType;
    bool bFound;
};

// src: PC_PDB_2019 0x140c71230
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach(IsSpellTypeTargetFunctor&);
}   // namespace f4m_140c71230

// @f4 0x140c712d0
// ActiveEffectList::ForEach<IsSpellTypeTargetFunctor>   magictarget.h:62
namespace f4m_140c712e0 {
class TESObjectREFR;

void BSTArray_ForEach_4(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_32();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_32()
{
    unk18++;
    BSTArray_ForEach_4(this);
    unk18--;
}
}   // namespace f4m_140c712e0

// @f4 0x140c712f0
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<KeywordDispelFunctor>   bstarray.h:676
namespace f4m_140c71300 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 (class names)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != nullptr; }

    T* pPtr;
};
class BGSKeyword;
class TBO_InstanceData;

// src: PC_PDB_2019 (class and member names)
class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 (class name).  Reasoned layout: the keyword form follows the form data.
class EffectSettingBase {
public:
    virtual ~EffectSettingBase();

    uint8_t unk08[0x48 - 0x08];
};

class EffectSetting : public EffectSettingBase, public BGSKeywordForm {};

// src: PC_PDB_2019 (class and member names).  Reasoned field: the item that cast the effect.
class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;
    void Dispel(bool abForce);

    uint8_t unk00[0x48];
    void* pSource;
};

// Dispels every other effect whose base effect has the current keyword.  src: PC_PDB_2019 (class and field names)
class KeywordDispelFunctor {
public:
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect)
    {
        if (arspEffect && arspEffect->pSource != spThisEffect->pSource && arspEffect->QEffectSetting() &&
            arspEffect->QEffectSetting()->HasKeyword(pCurrentKeyword, nullptr)) {
            arspEffect->Dispel(true);
        }
        return BSContainer::Continue;
    }

    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spThisEffect;
    BGSKeyword* pCurrentKeyword;
};

// src: PC_PDB_2019 0x140c71300
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach(KeywordDispelFunctor&);
}   // namespace f4m_140c71300

// @f4 0x140c71390
// ActiveEffectList::ForEach<KeywordDispelFunctor>   magictarget.h:62
namespace f4m_140c713a0 {
class TESObjectREFR;

void BSTArray_ForEach_34(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_33();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_33()
{
    unk18++;
    BSTArray_ForEach_34(this);
    unk18--;
}
}   // namespace f4m_140c713a0

// @f4 0x140c713b0
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<StartSpellHelpers::SpellEffectGatherFunctor>   bstarray.h:676
namespace f4m_140c713c0 {
struct ScanEntry
{
    uint8_t unk00[0x48];
    void* owner;         // 48
    uint8_t unk50[0x36];
    uint8_t flags;       // 86
};

struct ScanContext
{
    uint8_t unk00[0x18];
    void* owner;  // 18

    void BSTArray_Add(ScanEntry** entry);
};

struct ScanEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ScanEntry** begin()
    {
        ScanEntry** first = 0;
        if (size)
            first = static_cast<ScanEntry**>(data);
        return first;
    }
    ScanEntry** end()
    {
        ScanEntry** last = 0;
        if (size)
            last = static_cast<ScanEntry**>(data) + size;
        return last;
    }
};

// Hands every entry owned by the context's owner and not yet flagged to the context.
int BSTArray_ForEach_35(ScanEntryArray* entries, ScanContext* context)
{
    for (ScanEntry*& entry : *entries)
    {
        if (entry && entry->owner == context->owner && !(entry->flags & 1))
            context->BSTArray_Add(&entry);
    }
    return 1;
}
}   // namespace f4m_140c713c0

// @f4 0x140c71430
// ActiveEffectList::ForEach<StartSpellHelpers::SpellEffectGatherFunctor>   magictarget.h:62
namespace f4m_140c71440 {
class TESObjectREFR;

void BSTArray_ForEach_35(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_34();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_34()
{
    unk18++;
    BSTArray_ForEach_35(this);
    unk18--;
}
}   // namespace f4m_140c71440

// @f4 0x140c71450
// MagicTarget::ForEachActiveEffect<MagicTarget::DispelFromBoundObject>   magictarget.h:258
namespace f4m_140c71460 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_9(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_9(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71460

// @f4 0x140c71490
// MagicTarget::ForEachActiveEffect<`anonymous namespace'::HasSameUsageEffect>   magictarget.h:258
namespace f4m_140c714a0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_10(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_2(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_10(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c714a0

// @f4 0x140c714d0
// MagicTarget::ForEachActiveEffect<`anonymous namespace'::ResetElapsedTimeMatchingEffects>   magictarget.h:258
namespace f4m_140c714e0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_11(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_3(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_11(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c714e0

// @f4 0x140c71510
// MagicTarget::ForEachActiveEffect<<lambda_0269be6f67ce099fbe8f98ee00c9f5a0> >   magictarget.h:260
namespace f4m_140c71520 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_12(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_4(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_12(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71520

// @f4 0x140c71550
// MagicTarget::ForEachActiveEffect<<lambda_02bc31ecac0e97da3d60470e940ebe3f> >   magictarget.h:260
namespace f4m_140c71560 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_7(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_5(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_7(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71560

// @f4 0x140c71590
// MagicTarget::ForEachActiveEffect<<lambda_05ee6a9e4ed35b1bc926caa169fbac60> >   magictarget.h:260
namespace f4m_140c715a0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_13(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_6(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_13(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c715a0

// @f4 0x140c715d0
// MagicTarget::ForEachActiveEffect<<lambda_1b8a4bc1ca57837682d658a0bc1dfbb0> >   magictarget.h:260
namespace f4m_140c715e0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_14(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_7(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_14(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c715e0

// @f4 0x140c71610
// MagicTarget::ForEachActiveEffect<<lambda_31314e8005e1e1b64329dd0bb49515a8> >   magictarget.h:260
namespace f4m_140c71620 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_15(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_8(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_15(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71620

// @f4 0x140c71650
// MagicTarget::ForEachActiveEffect<<lambda_3cfa351a1811d74d58f3f33171c5d7e2> >   magictarget.h:260
namespace f4m_140c71660 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_16(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_9(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_16(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71660

// @f4 0x140c71690
// MagicTarget::ForEachActiveEffect<<lambda_4204faf81fdcbbf0811afa471126d9c2> >   magictarget.h:260
namespace f4m_140c716a0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_8(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_10(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_8(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c716a0

// @f4 0x140c716d0
// MagicTarget::ForEachActiveEffect<<lambda_46f3ff28dae0dd8a0a6d3d65c24acb4c> >   magictarget.h:260
namespace f4m_140c716e0 {
struct Target_140c716e0
{
    char pad00[0x18];
    uint8_t depth;              // 0x18
};

class Source_140c716e0
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual Target_140c716e0* GetTarget();   // 0x38
};

void BSTArray_ForEach_17(Target_140c716e0* target, void* argument);

// Runs BSTArray_ForEach_17 on the source's target with its nesting depth raised for the duration of the call.
void MagicTarget_ForEachActiveEffect_11(Source_140c716e0* source, void* argument)
{
    Target_140c716e0* target = source->GetTarget();
    if (target)
    {
        ++target->depth;
        BSTArray_ForEach_17(target, argument);
        --target->depth;
    }
}
}   // namespace f4m_140c716e0

// @f4 0x140c71710
// MagicTarget::ForEachActiveEffect<<lambda_52cab9485cddb41f40b9380f1930a364> >   magictarget.h:260
namespace f4m_140c71720 {
// The object returned by the virtual lookup: a pointer-bearing record with a
// one-byte use count at offset 0x18.  src: disassembly / vtable layout
struct GuardRecord {
    void* entries;
    void* end;
    void* storage;
    uint8_t useCount;   // +0x18
};

void BSTArray_ForEach_18(GuardRecord* record, void* arg);

// An interface whose 8th virtual method (slot at vtable +0x38) performs the
// lookup.  src: vtable slot from the indirect call
struct LookupInterface {
    virtual void* slot0() = 0;
    virtual void* slot1() = 0;
    virtual void* slot2() = 0;
    virtual void* slot3() = 0;
    virtual void* slot4() = 0;
    virtual void* slot5() = 0;
    virtual void* slot6() = 0;
    virtual GuardRecord* findRecord(void* arg) = 0;  // +0x38
};

void MagicTarget_ForEachActiveEffect_12(LookupInterface* self, void* arg)
{
    GuardRecord* record = self->findRecord(arg);
    if (record) {
        ++record->useCount;
        BSTArray_ForEach_18(record, arg);
        --record->useCount;
    }
}
}   // namespace f4m_140c71720

// @f4 0x140c71750
// MagicTarget::ForEachActiveEffect<<lambda_592734d0a59430b34c087a05affb6a9b> >   magictarget.h:260
namespace f4m_140c71760 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_13(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71760

// @f4 0x140c71790
// MagicTarget::ForEachActiveEffect<<lambda_603a34622b7c8d68c7fc1d57fea280c7> >   magictarget.h:260
namespace f4m_140c717a0 {
// The object a query returns: a byte-nesting counter at +0x18.
// src: reasoned name (call site; byte at +0x18)
struct ScriptTarget {
    uint8_t pad00[0x18];  // 0x00
    uint8_t nesting;      // 0x18
};

// The querying object's vtable; the query entry is at +0x38.
// src: reasoned name (call site)
struct ScriptQueryVtbl {
    uint8_t pad00[0x38];                                              // 0x00
    ScriptTarget* (__fastcall* query)(void* self, void* argument);     // 0x38
};

struct ScriptQuery {
    ScriptQueryVtbl* vtbl;  // 0x00
};

extern "C" void BSTArray_ForEach_19(ScriptTarget* target, void* argument);

// Runs the query and, when it returns a target, brackets the follow-up call
// with the target's nesting counter.  src: reasoned name (call site; see
// BSTArray_ForEach_19)
void ScriptQuery_Invoke(ScriptQuery* self, void* argument)
{
    ScriptTarget* target = self->vtbl->query(self, argument);
    if (target) {
        ++target->nesting;
        BSTArray_ForEach_19(target, argument);
        --target->nesting;
    }
}
}   // namespace f4m_140c717a0

// @f4 0x140c717d0
// MagicTarget::ForEachActiveEffect<<lambda_777eb10d8304d61b253faf882e59cba2> >   magictarget.h:260
namespace f4m_140c717e0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_6(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_14(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_6(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c717e0

// @f4 0x140c71810
// MagicTarget::ForEachActiveEffect<<lambda_7d23c84981b8fb333f3dc71185b0ee4b> >   magictarget.h:260
namespace f4m_140c71820 {
// One entry in a notification list. The class interface is only known up to the
// slot that this unit calls.
class Entry {
public:
    virtual void Entry00();
    virtual void Entry01();
    virtual void Entry02();
    virtual void Entry03();
    virtual void Entry04();
    virtual void Entry05();
    virtual void Entry06();
    virtual void Apply(float value, bool visible);
};

// The list that owns the entries, together with its reentrancy counter.
struct EntryList {
    Entry** data;
    uint32_t capacity;
    uint32_t unused0C;
    uint32_t size;
    uint32_t unused14;
    uint8_t updating;

    Entry** begin() { return size == 0 ? 0 : data; }
    Entry** end() { return size == 0 ? 0 : data + size; }
};

// The object that hands out the list through a virtual accessor.
class EntryProvider {
public:
    virtual void Entry00();
    virtual void Entry01();
    virtual void Entry02();
    virtual void Entry03();
    virtual void Entry04();
    virtual void Entry05();
    virtual void Entry06();
    virtual EntryList* List();
};

// Applies a zero value, visible, to every entry of the provider's list while marking the list as updating.
void MagicTarget_ForEachActiveEffect_15(EntryProvider* provider)
{
    EntryList* list = provider->List();
    if (!list)
        return;

    ++list->updating;

    Entry** it = list->begin();
    Entry** last = list->end();
    for (; it != last; ++it)
    {
        Entry* entry = *it;
        if (entry)
            entry->Apply(0.0f, true);
    }

    --list->updating;
}
}   // namespace f4m_140c71820

// @f4 0x140c71880
// MagicTarget::ForEachActiveEffect<<lambda_871b7014622a57dbb57654185dbe3e9f> >   magictarget.h:260
namespace f4m_140c71890 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_21(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_16(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_21(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71890

// @f4 0x140c718c0
// MagicTarget::ForEachActiveEffect<<lambda_88b924a527baae1bef60a24c38e8a3c8> >   magictarget.h:260
namespace f4m_140c718d0 {
struct ResolvedTarget140c718d0;

struct TargetSource140c718d0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual ResolvedTarget140c718d0* GetTarget();
};

void ActiveEffectList_ForEach_35(ResolvedTarget140c718d0* target, void* arg);

// Forwards the argument to the source's target, if it has one.
void MagicTarget_ForEachActiveEffect_17(TargetSource140c718d0* source, void* arg)
{
    ResolvedTarget140c718d0* target = source->GetTarget();
    if (target)
        ActiveEffectList_ForEach_35(target, arg);
}
}   // namespace f4m_140c718d0

// @f4 0x140c718f0
// MagicTarget::ForEachActiveEffect<<lambda_aeb720c57f5c348c55b3c850052e9046> >   magictarget.h:260
namespace f4m_140c71900 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_2(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_18(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_2(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71900

// @f4 0x140c71930
// MagicTarget::ForEachActiveEffect<<lambda_b6c43b3c85d3057a4f9fb3415fdb90a4> >   magictarget.h:260
namespace f4m_140c71940 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_23(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_19(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_23(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71940

// @f4 0x140c71970
// MagicTarget::ForEachActiveEffect<<lambda_b810f9f5a1ecb12d0c2d7080dca3a748> >   magictarget.h:260
namespace f4m_140c71980 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_24(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_20(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_24(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71980

// @f4 0x140c719b0
// MagicTarget::ForEachActiveEffect<<lambda_cadb6cdd667341cbf0f4fb03d0d5e3f3> >   magictarget.h:260
namespace f4m_140c719c0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_25(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_21(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_25(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c719c0

// @f4 0x140c719f0
// MagicTarget::ForEachActiveEffect<<lambda_d76a7a8ebac3b0f5e0f5ac24beff67bf> >   magictarget.h:260
namespace f4m_140c71a00 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_26(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_22(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_26(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71a00

// @f4 0x140c71a30
// MagicTarget::ForEachActiveEffect<<lambda_eaaee81ea4c477e5e212252bb224cf52> >   magictarget.h:260
namespace f4m_140c71a40 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_27(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_23(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_27(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71a40

// @f4 0x140c71a70
// MagicTarget::ForEachActiveEffect<<lambda_f184e5600be95db8c3d9fd8f0a32b9c9> >   magictarget.h:260
namespace f4m_140c71a80 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_3(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_24(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_3(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71a80

// @f4 0x140c71ab0
// MagicTarget::ForEachActiveEffect<<lambda_f674adc174130801697f1785fb58ba52> >   magictarget.h:260
namespace f4m_140c71ac0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_28(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_25(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_28(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71ac0

// @f4 0x140c71af0
// MagicTarget::ForEachActiveEffect<<lambda_fcde67ea210a7c6728bc5681e3e3deb1> >   magictarget.h:260
namespace f4m_140c71b00 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_5(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_26(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_5(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71b00

// @f4 0x140c71b30
// MagicTarget::ForEachActiveEffect<`anonymous namespace'::DispelEffectFunctor>   magictarget.h:258
namespace f4m_140c71b40 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_29(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_27(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_29(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71b40

// @f4 0x140c71b70
// MagicTarget::ForEachActiveEffect<StartSpellHelpers::DoneEffectGatherFunctor>   magictarget.h:258
namespace f4m_140c71b80 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_30(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_28(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_30(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71b80

// @f4 0x140c71bb0
// MagicTarget::ForEachActiveEffect<FindActiveEffectByIDFunctor>   magictarget.h:258
namespace f4m_140c71bc0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_31(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_29(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_31(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71bc0

// @f4 0x140c71bf0
// MagicTarget::ForEachActiveEffect<FindEffectKeywordOnTargetFunctor>   magictarget.h:258
namespace f4m_140c71c00 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_32(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_30(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_32(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71c00

// @f4 0x140c71c30
// MagicTarget::ForEachActiveEffect<IsSpellTargetFunctor>   magictarget.h:258
namespace f4m_140c71c40 {
struct IsSpellTargetFunctor;

// BSTArray<...>::ForEach<IsSpellTargetFunctor>: walks the effect array.
void BSTArray_ForEach_33(__int64 aiArray, __int64 aiFunc);

// The effect array: heap block, then the element count.  src: PDB 1.10.155
struct __declspec(align(8)) ActiveEffectsArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Active effect array plus the iteration guard.  src: PDB 1.10.155
struct __declspec(align(8)) ActiveEffectList
{
    ActiveEffectsArray activeEffects;
    unsigned __int8 ucIterating;
};

// Magic target interface: only GetActiveEffectList (slot 7) is used here.  src: PDB 1.10.155
class MagicTarget
{
public:
    virtual ~MagicTarget() = 0;
    virtual bool AddTarget(void* apData) = 0;
    virtual void* GetTargetStatsObject() = 0;
    virtual bool MagicTargetIsActor() = 0;
    virtual bool IsInvulnerable() const = 0;
    virtual void InvalidateCommandedActorEffect(void* apEffect) = 0;
    virtual bool CanAddActiveEffect() const = 0;
    virtual ActiveEffectList* GetActiveEffectList() = 0;
};

// MagicTarget::ForEachActiveEffect<IsSpellTargetFunctor>  src: PDB 1.10.155
void MagicTarget_ForEachActiveEffect_31(MagicTarget* apTarget, IsSpellTargetFunctor& arFunc)
{
    ActiveEffectList* pEffectList = apTarget->GetActiveEffectList();
    if (pEffectList != nullptr)
    {
        ++pEffectList->ucIterating;
        BSTArray_ForEach_33(reinterpret_cast<__int64>(pEffectList), reinterpret_cast<__int64>(&arFunc));
        --pEffectList->ucIterating;
    }
}
}   // namespace f4m_140c71c40

// @f4 0x140c71c70
// MagicTarget::ForEachActiveEffect<IsSpellTypeTargetFunctor>   magictarget.h:258
namespace f4m_140c71c80 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_4(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_32(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_4(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71c80

// @f4 0x140c71cb0
// MagicTarget::ForEachActiveEffect<KeywordDispelFunctor>   magictarget.h:258
namespace f4m_140c71cc0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_34(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_33(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_34(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71cc0

// @f4 0x140c71cf0
// MagicTarget::ForEachActiveEffect<StartSpellHelpers::SpellEffectGatherFunctor>   magictarget.h:258
namespace f4m_140c71d00 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_35(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_34(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_35(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71d00

// @f4 0x140c71d30
// TESEnchantableForm::ForEachEnchantingOnForm<<lambda_8cf0d58164a9d56279a0286d34f96c7e> >   tesenchantableform.h:84
namespace f4m_140c71d40 {
class TESEnchantableForm {public:
    virtual ~TESEnchantableForm();
    void* field_08;
};

struct Node {
    virtual void* slot_00();
    virtual void* slot_01();
    virtual void* slot_02();
    virtual void* slot_03();
    virtual void* slot_04();
    virtual void* slot_05();
    virtual void* slot_06();
    virtual void* GetTarget();
};

struct Owner {};
struct Output {};

Node* ExtraDataList_GetInstanceData(Owner* owner);
void* ExtraDataList_GetEnchantment(Owner* owner);
void BSTArray_ForEach_22(void* target, Output* output);
void lambda_8cf0d581_op_call(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void TESEnchantableForm_ForEachEnchantingOnForm(TESForm* form, Owner* owner, Node* node, Output* output)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(form);
    if (enchantable) {
        if (!node && owner) {
            node = ExtraDataList_GetInstanceData(owner);
        }
        if (node) {
            void* target = node->GetTarget();
            if (target) {
                BSTArray_ForEach_22(target, output);
            }
        }
        void* value = enchantable->field_08;
        if (!value && owner) {
            value = ExtraDataList_GetEnchantment(owner);
        }
        lambda_8cf0d581_op_call(output, value);
    }
}
}   // namespace f4m_140c71d40

// @f4 0x140c71de0
// BGSKeywordForm::ForEachKeyword<KeywordDispelFunctor>   bgskeywordform.h:64
namespace f4m_140c71df0 {
extern "C" bool BGSKeyword_IsType(void* self, uint32_t type);
extern "C" void BSTArray_ForEach_34(void* self, void* arg);

struct Cls_140c71df0 {
    uint8_t unk00[0x10];
    void** items;
    uint32_t count;
};

struct Arg_140c71df0 {
    void* unk00;
    void* unk08;
};

extern "C" void BGSKeywordForm_ForEachKeyword(Cls_140c71df0* self, Arg_140c71df0* arg)
{
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            void* item = self->items[i];
            if (item != nullptr && BGSKeyword_IsType(item, 0x12)) {
                void* p = arg->unk00;
                if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x58) != nullptr) {
                    arg->unk08 = item;
                    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x58);
                    void** vtbl = *reinterpret_cast<void***>(q);
                    void* r = reinterpret_cast<void*(*)(void*)>(vtbl[7])(q);
                    if (r != nullptr) {
                        ++*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(r) + 0x18);
                        BSTArray_ForEach_34(r, arg);
                        --*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(r) + 0x18);
                    }
                }
            }
            ++i;
        } while (i < self->count);
    }

    void** vtbl = *reinterpret_cast<void***>(self);
    void* r = reinterpret_cast<void*(*)(void*)>(vtbl[7])(self);
    if (r != nullptr && BGSKeyword_IsType(r, 0x12)) {
        void* p = arg->unk00;
        if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x58) != nullptr) {
            arg->unk08 = r;
            void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x58);
            void** vtbl2 = *reinterpret_cast<void***>(q);
            void* r2 = reinterpret_cast<void*(*)(void*)>(vtbl2[7])(q);
            if (r2 != nullptr) {
                ++*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(r2) + 0x18);
                BSTArray_ForEach_34(r2, arg);
                --*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(r2) + 0x18);
            }
        }
    }
}
}   // namespace f4m_140c71df0

// @f4 0x140c71ed0
// RemoveFirstEqual<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,ArrayEqualFunctor<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,ActiveEffect *>,BSTArrayHeapAllocator,A   bstarrayalg.h:409
namespace f4m_140c71ee0 {
// Removes the first element equal to *item from a BSTArray of pointers; returns whether one was found.

struct PointerArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_Remove(PointerArray* array, uint32_t index, uint32_t count);

bool RemoveFirstEqual_f(PointerArray* array, void* const* item)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->heap.data)[i] == *item) {
            found = i;
        }
    }
    if (found != 0xFFFFFFFF) {
        BSTArray_Remove(array, found, 1);
    }
    return found != 0xFFFFFFFF;
}
}   // namespace f4m_140c71ee0

// @f4 0x140c71f40
// RemoveFirstEqual<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator,ActiveEffect *>   bstarrayalg.h:417
namespace f4m_140c71f50 {
// Removes the first element equal to *item from a BSTArray of pointers; returns whether one was found.

struct PointerArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_Remove(PointerArray* array, uint32_t index, uint32_t count);

bool RemoveFirstEqual_2(PointerArray* array, void* const* item)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->heap.data)[i] == *item) {
            found = i;
        }
    }
    if (found != 0xFFFFFFFF) {
        BSTArray_Remove(array, found, 1);
    }
    return found != 0xFFFFFFFF;
}
}   // namespace f4m_140c71f50

// @f4 0x140c71fb0
// SortedInsert<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,<lambda_8e0b4dd0a6a9df379b3773870fa727c3>,BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_140c71fc0 {
class SortedArray;
class SortedObject;

extern int32_t FindFirstGreaterEqualSorted(const SortedArray* entries, SortedObject* const& entry);
extern void BSTArray_Insert(SortedArray* entries, uint32_t index, SortedObject* const& entry);

int32_t SortedInsert_f(SortedArray* entries, SortedObject* const& entry)
{
    const int32_t index = FindFirstGreaterEqualSorted(entries, entry);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_140c71fc0

// @f4 0x140c71ff0
// BSScrapArray<ActiveEffect *>::BSScrapArray<ActiveEffect *>   bsscraparray.inl:35
namespace f4m_140c72000 {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    void* field_00;
    void* field_08;
    uint32_t field_10;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* BSScrapArray_ctor(ScrapArray* array, uint32_t capacity)
{
    array->allocator.field_00 = 0;
    array->allocator.field_08 = 0;
    array->allocator.field_10 = 0;
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, capacity, 8);
    return array;
}
}   // namespace f4m_140c72000

// @f4 0x140c72060
// BSTArray<ActiveEffect *,BSScrapArrayAllocator>::BSTArray<ActiveEffect *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140c72070 {
class ActiveEffect;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<ActiveEffect*, BSScrapArrayAllocator>
class ActiveEffectPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    ActiveEffectPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
ActiveEffectPtrScrapBSTArray* ActiveEffectPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(ActiveEffect*));
    return this;
}
}   // namespace f4m_140c72070

// @f4 0x140c720d0
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140c720e0 {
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
}   // namespace f4m_140c720e0

// @f4 0x140c72180
// StartSpellHelpers::DoneEffectGatherFunctor::DoneEffectGatherFunctor   magictarget.cpp:998
namespace f4m_140c72190 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* StartSpellHelpers_DoneEffectGatherFunctor_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140c72190

// @f4 0x140c721a0
// StartSpellHelpers::EffectGatherFunctor::EffectGatherFunctor   magictarget.cpp:975
namespace f4m_140c721b0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* StartSpellHelpers_EffectGatherFunctor_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140c721b0

// @f4 0x140c72280
// StartSpellHelpers::SpellEffectGatherFunctor::SpellEffectGatherFunctor   magictarget.cpp:983
namespace f4m_140c72290 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint8_t unknown14[4];
    void* f18;
};
// Constructs the array and stores the associated pointer.
Obj* StartSpellHelpers_SpellEffectGatherFunctor_ctor(Obj* self, void* a)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    self->f18 = a;
    return self;
}
}   // namespace f4m_140c72290

// @f4 0x140c722b0
// BSScrapArray<ActiveEffect *>::~BSScrapArray<ActiveEffect *>
namespace f4m_140c722c0 {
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

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140c722c0

// @f4 0x140c722e0
// BSTArray<ActiveEffect *,BSScrapArrayAllocator>::~BSTArray<ActiveEffect *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140c722f0 {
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

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140c722f0

// @f4 0x140c72310
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140c72320 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct RefCountedItem_140c72320 {
    virtual ~RefCountedItem_140c72320();

    long refCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray_140c72320 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArray_dtor_2(RefCountedItemArray_140c72320* array)
{
    RefCountedItem_140c72320** items = static_cast<RefCountedItem_140c72320**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                RefCountedItem_140c72320* item = *items;
                if (item && _InterlockedDecrement(&item->refCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace f4m_140c72320

// @f4 0x140c72480
// BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_140c72490 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted140c72490 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer140c72490 {
    RefCounted140c72490* object;

    SmartPointer140c72490* BSTSmartPointer_op_assign(const SmartPointer140c72490& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer140c72490* SmartPointer140c72490::BSTSmartPointer_op_assign(const SmartPointer140c72490& other)
{
    RefCounted140c72490* newObject = other.object;
    RefCounted140c72490* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_140c72490

// @f4 0x140c724c0
// BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140c724d0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign_2(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign_2(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140c724d0

// @f4 0x140c72570
// `anonymous namespace'::DispelEffectFunctor::operator()   magictarget.cpp:1359
namespace f4m_140c72580 {
struct Object;
struct Object2;
struct DispelEffectFunctor;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x48];
    void* m48; // +0x48

    void* QEffectSetting() const { return m48; }
};

struct DispelEffectFunctor
{
    unsigned char m0; // +0x0
};

void ActiveEffect_Dispel(void*, int);
unsigned char GetEffectsDispel_f(void*, Object*);

int DispelEffectFunctor_op_call(DispelEffectFunctor* apThis, Object* arspEffect)
{
    void* value = arspEffect->m0 ? arspEffect->m0->QEffectSetting() : 0;
    if (value != 0 && (GetEffectsDispel_f(value, arspEffect)) != 0)
    {
        ActiveEffect_Dispel(arspEffect->m0, apThis->m0);
    }
    return 1;
}
}   // namespace f4m_140c72580

// @f4 0x140c725c0
// StartSpellHelpers::DoneEffectGatherFunctor::operator()   magictarget.cpp:1000
namespace f4m_140c725d0 {
uint64_t BSTArray_Add();

uint32_t StartSpellHelpers_DoneEffectGatherFunctor_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x84);
    if ((static_cast<uint8_t>((value2 >> 0x12)) & 1) == 0) {
        return 1;
    }
    BSTArray_Add();
    return 1;
}
}   // namespace f4m_140c725d0

// @f4 0x140c725f0
// FindEffectKeywordOnTargetFunctor::operator()   magictarget.cpp:430
namespace f4m_140c72600 {
// addr: 0x140c72600
// src: reasoned; PC_PDB_2019 0x140c72600 (FindEffectKeywordOnTargetFunctor::operator())

struct EffectSetting_140c72600;
struct MagicItem_140c72600;

struct ActiveEffect_140c72600 {
    uint8_t pad00[0x48];
    MagicItem_140c72600* spell;
    EffectSetting_140c72600* effect;
};

struct ActiveEffectPtr_140c72600 {
    ActiveEffect_140c72600* ptr;
};

enum ForEachResult_140c72600 {
    kStop_140c72600 = 0,
    kContinue_140c72600 = 1
};

struct FindEffectFunctor_140c72600 {
    virtual ~FindEffectFunctor_140c72600();
    virtual void Unk01();
    virtual bool Match(EffectSetting_140c72600* apEffect);

    uint32_t foundIndex;
    uint32_t pad0C;
    uint32_t index;
    uint32_t pad14;
    uint64_t pad18;

    ForEachResult_140c72600 Visit(EffectSetting_140c72600* apEffect)
    {
        ForEachResult_140c72600 result = kContinue_140c72600;
        if (Match(apEffect)) {
            foundIndex = index;
            result = kStop_140c72600;
        } else {
            ++index;
        }
        return result;
    }
};

struct FindEffectKeywordOnTargetFunctor_140c72600 : FindEffectFunctor_140c72600 {
    MagicItem_140c72600* pSpell;
    ForEachResult_140c72600 FindEffectKeywordOnTargetFunctor_op_call(ActiveEffectPtr_140c72600& arspEffect);
};

ForEachResult_140c72600 FindEffectKeywordOnTargetFunctor_140c72600::FindEffectKeywordOnTargetFunctor_op_call(ActiveEffectPtr_140c72600& arspEffect)
{
    ForEachResult_140c72600 result = kContinue_140c72600;
    if (arspEffect.ptr) {
        result = Visit(arspEffect.ptr->effect);
        if (result == kStop_140c72600) {
            pSpell = arspEffect.ptr->spell;
        }
    }
    return result;
}
}   // namespace f4m_140c72600

// @f4 0x140c72660
// `anonymous namespace'::HasSameUsageEffect::operator()   magictarget.cpp:600
namespace f4m_140c72670 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t HasSameUsageEffect_op_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        char* value3 = *reinterpret_cast<char**>((value1 + 0x50));
        if (value3 == value2) {
            char* value4 = *reinterpret_cast<char**>((arg0 + 0x8));
            if (value1 != value4) {
                long value5 = _InterlockedIncrement(reinterpret_cast<long*>((value1 + 0x8)));
                *reinterpret_cast<char**>((arg0 + 0x8)) = value1;
                if (value4 != 0) {
                    long value6 = _InterlockedDecrement(reinterpret_cast<long*>((value4 + 0x8)));
                    if (value6 == 0) {
                        char* value7 = *reinterpret_cast<char**>(value4);
                        (*reinterpret_cast<void (***)(char*, uint32_t, char*, char*)>(value4))[0](value4, 1, value1, arg0);
                    }
                }
            }
            return 0;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_140c72670

// @f4 0x140c726b0
// IsSpellTargetFunctor::operator()   magictarget.cpp:279
namespace f4m_140c726c0 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class MagicItem;
struct Effect {
    bool MatchesReferenceEffectSetting() const;
};

class ActiveEffect {
public:
    const MagicItem* GetMagicItem() const { return magicItem; }
    const Effect* GetEffect() const { return effect; }

private:
    unsigned char precedingState[0x48];
    MagicItem* magicItem;
    Effect* effect;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

class IsSpellTargetFunctor {
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& activeEffect);

private:
    const MagicItem* spell;
    bool found;
};

// src: PC_PDB_2019 0x140c726c0
BSContainer::ForEachResult IsSpellTargetFunctor::operator()(
    const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& activeEffect)
{
    const ActiveEffect* effect = activeEffect.get();
    found = effect && effect->GetMagicItem() == spell && !effect->GetEffect()->MatchesReferenceEffectSetting();
    return found ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_140c726c0

// @f4 0x140c72700
// IsSpellTypeTargetFunctor::operator()   magictarget.cpp:306
namespace f4m_140c72710 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace MagicSystem
{
    enum SpellType
    {
    };
}

class MagicItem
{
public:
    virtual ~MagicItem();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    // vtable slot 103 (+0x338)
    virtual MagicSystem::SpellType GetSpellType() const;
};

class ActiveEffect
{
public:
    char unk00[0x48];
    MagicItem* pSpell;          // 48
    char unk50[0x84 - 0x50];
    unsigned int uiFlags;       // 84

    // src: modding community (ActiveEffect flag kDispelled = 1 << 18)
    bool IsDispelled() const { return (uiFlags >> 18) & 1; }
};

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

class IsSpellTypeTargetFunctor
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect);

    MagicSystem::SpellType eSpellType;  // 00
    bool bFound;                        // 04
};

// src: PC_PDB_2019 0x140c72710
BSContainer::ForEachResult IsSpellTypeTargetFunctor::operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect)
{
    bFound = arspEffect.pPtr && arspEffect.pPtr->pSpell && arspEffect.pPtr->pSpell->GetSpellType() == eSpellType
        && !arspEffect.pPtr->IsDispelled();
    return bFound ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_140c72710

// @f4 0x140c72770
// KeywordDispelFunctor::operator()   magictarget.cpp:219
namespace f4m_140c72780 {
extern "C" void* ActiveEffect_QEffectSetting(void* self);
extern "C" void ActiveEffect_Dispel(void* self, bool flag);

struct Cls_140c72780 {
    void* unk00;
    void* unk08;
};

extern "C" int KeywordDispelFunctor_op_call(Cls_140c72780* self, void** other)
{
    void* rcx = *other;
    if (rcx != nullptr) {
        void* rax = self->unk00;
        void* r8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x48);
        if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rcx) + 0x48) != r8) {
            void* rax2 = ActiveEffect_QEffectSetting(rcx);
            if (rax2 != nullptr) {
                void* rcx2 = *other;
                void* rax3 = ActiveEffect_QEffectSetting(rcx2);
                void* rdx = self->unk08;
                void* rax4 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax3) + 0x48);
                bool al = reinterpret_cast<bool(*)(void*, void*, int)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax4) + 8))(reinterpret_cast<uint8_t*>(rax3) + 0x48, rdx, 0);
                if (al) {
                    void* rcx3 = *other;
                    ActiveEffect_Dispel(rcx3, true);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140c72780

// @f4 0x140c727e0
// KeywordDispelFunctor::operator()   magictarget.cpp:239
namespace f4m_140c727f0 {
uint8_t BGSKeyword_IsType(char*, uint32_t);
void BSTArray_ForEach_34(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t KeywordDispelFunctor_op_call_2(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        uint8_t result1 = BGSKeyword_IsType(arg1, 0x12);
        if (result1 != 0) {
            char* value2 = *reinterpret_cast<char**>(arg0);
            char* value3 = *reinterpret_cast<char**>((value2 + 0x58));
            if (value3 != 0) {
                *reinterpret_cast<char**>((arg0 + 0x8)) = arg1;
                char* value4 = *reinterpret_cast<char**>((value2 + 0x58));
                char* value5 = *reinterpret_cast<char**>(value4);
                char* result6 = (*reinterpret_cast<char* (***)(char*)>(value4))[7](value4);
                if (result6 != 0) {
                    *reinterpret_cast<uint8_t*>((result6 + 0x18)) += 1;
                    BSTArray_ForEach_34(result6, arg0);
                    *reinterpret_cast<uint8_t*>((result6 + 0x18)) -= 1;
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140c727f0

// @f4 0x140c72850
// `anonymous namespace'::ResetElapsedTimeMatchingEffects::operator()   magictarget.cpp:631
namespace f4m_140c72860 {
class Actor;
class EffectSetting
{
public:
    bool IsFlagSet5() const { return (flags >> 5) & 1; }
    char pad00[0x70];
    uint32_t flags;                     // 0x70
};

class EffectItem
{
public:
    bool Compare(const EffectItem* other) const;
};

struct MagicTarget
{
    struct IPostCreationModification;
};

class ActiveEffect
{
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual bool CheckSlot20();         // 0xa0

    bool IsCaster(const Actor* caster) const;
    EffectSetting* QEffectSetting() const;
    void Restart();
    template <class T>
    void ResetMagnitude(float afMagnitude, Actor* apActor, T* apMod);

    uint64_t GetSpell() const { return field48; }
    EffectItem* GetEffect() const { return pItem; }
    bool IsFlag18() const { return (flags >> 18) & 1; }

    char pad08[0x40];
    uint64_t field48;                   // 0x48
    EffectItem* pItem;                  // 0x50
    char pad58[8];
    uint64_t field60;                   // 0x60
    char pad68[0x84 - 0x68];
    uint32_t flags;                     // 0x84
    char pad88[8];
    uint32_t field90;                   // 0x90
};

struct ResetContext
{
    Actor* pCaster;                     // 0x00
    uint64_t field08;                   // 0x08
    EffectItem* pItem;                  // 0x10
    uint64_t field18;                   // 0x18
    MagicTarget::IPostCreationModification* pMod;   // 0x20
    char pad28[0x18];
    uint32_t field40;                   // 0x40
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};

struct ResetElapsedTimeMatchingEffects
{
    int ResetElapsedTimeMatchingEffects_op_call(const BSTSmartPointer<ActiveEffect>& arspEffect);

    ResetContext* pContext;             // 0x00
    float fElapsed;                     // 0x08
    bool bReset;                        // 0x0c
};

// src: PC_PDB_2019 0x140c72860
int ResetElapsedTimeMatchingEffects::ResetElapsedTimeMatchingEffects_op_call(const BSTSmartPointer<ActiveEffect>& arspEffect)
{
    ActiveEffect* effect = arspEffect.get();
    if (effect && !effect->IsFlag18() && effect->field48 == pContext->field08)
    {
        if (arspEffect->CheckSlot20())
        {
            if (pContext->field40 != arspEffect->field90 || pContext->field18 != arspEffect->field60)
                return 1;
        }
        if (pContext->pCaster && !arspEffect->IsCaster(pContext->pCaster))
            return 1;
        if (!pContext->pItem->Compare(arspEffect->GetEffect()))
        {
            arspEffect->Restart();
            bReset = true;
            if (arspEffect->QEffectSetting()->IsFlagSet5())
                arspEffect->ResetMagnitude(fElapsed, pContext->pCaster, pContext->pMod);
        }
    }
    return 1;
}
}   // namespace f4m_140c72860

// @f4 0x140c72930
// StartSpellHelpers::SpellEffectGatherFunctor::operator()   magictarget.cpp:985
namespace f4m_140c72940 {
void BSTArray_Add(char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t StartSpellHelpers_SpellEffectGatherFunctor_op_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x18));
        char* value3 = *reinterpret_cast<char**>((value1 + 0x48));
        if (value3 == value2) {
            uint8_t value4 = *reinterpret_cast<uint8_t*>((value1 + 0x86));
            if ((value4 & 1) == 0) {
                BSTArray_Add(arg0, arg1, value1);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140c72940

// @f4 0x140c72960
// BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_140c72970 {
extern "C" {
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, void* c);
}

extern int DAT_1438cce00;
extern char DAT_1438cc980[];

struct RefObj {
    void** vtable;
    volatile long refCount;
};

struct Holder {
    RefObj* object;
};

extern "C" Holder* BSTSmartPointer_scalar_deleting_destructor(Holder* self, int flag) {
    RefObj* obj = self->object;
    if (obj) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            void** vt = obj->vtable;
            ((void(__fastcall*)(RefObj*, int))vt[0])(obj, 1);
        }
    }
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140c72970

// @f4 0x140c729d0
// FindEffectKeywordOnTargetFunctor::`scalar deleting destructor'
namespace f4m_140c729e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVMagicItemTraversalFunctor@@)
class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}
};

// src: RTTI (.?AVMagicItemFindFunctor@@)
class MagicItemFindFunctor : public MagicItemTraversalFunctor {
public:
    virtual ~MagicItemFindFunctor() {}
};

// src: RTTI (.?AVMagicItemFindKeywordFunctor@@)
class MagicItemFindKeywordFunctor : public MagicItemFindFunctor {
public:
    virtual ~MagicItemFindKeywordFunctor() {}
};

// src: RTTI (.?AVFindEffectKeywordOnTargetFunctor@@)
class FindEffectKeywordOnTargetFunctor : public MagicItemFindKeywordFunctor {
public:
    virtual ~FindEffectKeywordOnTargetFunctor() {}
};

// src: RTTI (slot 0 of FindEffectKeywordOnTargetFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FindEffectKeywordOnTargetFunctor* object, unsigned int flags)
{
    object->FindEffectKeywordOnTargetFunctor::~FindEffectKeywordOnTargetFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c729e0

// @f4 0x140c72a20
// MagicTarget::`scalar deleting destructor'
namespace f4m_140c72a30 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MagicTarget;

void MagicTarget_dtor(MagicTarget* object);  // MagicTarget's destructor

// src: RTTI (slot 0 of MagicTarget's vtable, .?AVMagicTarget@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MagicTarget* object, unsigned int flags)
{
    MagicTarget_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c72a30

// @f4 0x140c72a80
// MagicTarget::SpellDispelData::`scalar deleting destructor'
namespace f4m_140c72a90 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_14037c8b0 {
    void** vtable;
    volatile long refCount;
};

struct Cls_14037c8b0 {
    uint8_t unk00[0x10];
    RefCounted_14037c8b0* ref;
};

extern "C" Cls_14037c8b0* MagicTarget_SpellDispelData_scalar_deleting_destructor(Cls_14037c8b0* self, uint32_t flags)
{
    RefCounted_14037c8b0* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->vtable[0];
            reinterpret_cast<void(*)(RefCounted_14037c8b0*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140c72a90

// @f4 0x140c72af0
// BSTArray<ActiveEffect *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140c72b00 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add_2(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_140c72b00

// @f4 0x140c72b50
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140c72b60 {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*value)->refCount));
            }
        }
    }
    return index;
}
}   // namespace f4m_140c72b60

// @f4 0x140c72be0
// BSTArray<ActiveEffect *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c72bf0 {
struct ActiveEffect;  // ActiveEffect
class ScrapHeap;

// BSTArray<ActiveEffect*, BSScrapArrayAllocator>
struct ActiveEffectPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ActiveEffectPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ActiveEffect*));
}
}   // namespace f4m_140c72bf0

// @f4 0x140c72c20
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c72c30 {
struct BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140c72c30

// @f4 0x140c72c60
// BSTArray<ActiveEffect *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140c72c70 {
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
}   // namespace f4m_140c72c70

// @f4 0x140c72c90
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140c72ca0 {
// Intrusively reference-counted object (count at +8, scalar deleting destructor in slot 0).
class RefCounted_140c72ca0
{
public:
    virtual void* DeleteScalar(uint32_t flags);
    

    uint32_t refCount;              // 0x08
};

template <class T>
class SmartPointer_140c72ca0
{
public:
    ~SmartPointer_140c72ca0()
    {
        T* object = pointer;
        if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
            object->DeleteScalar(1);
    }

    T* pointer;
};

typedef SmartPointer_140c72ca0<RefCounted_140c72ca0> Pointer_140c72ca0;

class PointerArray_140c72ca0 : public BSTArrayHeapAllocator
{
public:
    void BSTArray_Clear_2(bool freeMemory);

    BSTArrayBase base;      // 0x10
};

// Releases every element, optionally frees the block, and empties the array.
void PointerArray_140c72ca0::BSTArray_Clear_2(bool freeMemory)
{
    Pointer_140c72ca0* element = (Pointer_140c72ca0*)data;
    if (element)
    {
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i)
            element[i].~Pointer_140c72ca0();
        if (freeMemory)
            Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_140c72ca0

// @f4 0x140c72d50
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140c72d60 {
// Reference-counted engine object (NiRefObject layout).
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 0x08
};

// Counted pointer (NiPointer): releasing the last reference deletes the object.
struct RefPointer
{
    NiRefObject* object;

    ~RefPointer()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
};

// BSTArray<RefPointer>: the shared heap block followed by the element count.
struct RefPointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    RefPointer* items() const { return static_cast<RefPointer*>(data); }

    void BSTArray_DestructItems(uint32_t first, uint32_t count);
};

// Destroys count elements starting at index first.
void RefPointerArray::BSTArray_DestructItems(uint32_t first, uint32_t count)
{
    RefPointer* elements = &items()[first];
    for (uint32_t index = 0; index < count; ++index)
        elements[index].~RefPointer();
}
}   // namespace f4m_140c72d60

// @f4 0x140c72db0
// MagicTarget::GetTargetStatsObject   magictarget.h:232
namespace f4m_140c72dc0 {
class MagicTarget;

int MagicTarget_GetTargetStatsObject(const MagicTarget*)
{
    return 0;
}
}   // namespace f4m_140c72dc0

// @f4 0x140c72dc0
// EffectSetting::HasConditions   effectsetting.h:463
namespace f4m_140c72dd0 {
struct Obj {
    char m_pad_0x0[0x1a8];
    void* m_value;
};

bool EffectSetting_HasConditions(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_140c72dd0

// @f4 0x140c72dd0
// BSTArray<ActiveEffect *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140c72de0 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140c72de0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140c72de0::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140c72de0

// @f4 0x140c72e10
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_140c72e20 {
// addr: 0x140c72e20
// src: PC_PDB_2019 0x140c72e20
// src: public symbol name BSTArray<BSTSmartPointer<ActiveEffect> >::Insert


// BSTArrayBase::InsertUninitialized
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

struct ActiveEffect_140c72e20
{
    void* vtable;
    long refCount;
};

struct ActiveEffectPtr_140c72e20
{
    ActiveEffectPtr_140c72e20(const ActiveEffectPtr_140c72e20& rhs)
    {
        ptr = rhs.ptr;
        ActiveEffect_140c72e20* p = rhs.ptr;
        if (p)
            _InterlockedIncrement(&p->refCount);
    }

    ActiveEffect_140c72e20* ptr;
};

struct ActiveEffectArray_140c72e20
{
    bool BSTArray_Insert(uint32_t aiIndex, const ActiveEffectPtr_140c72e20& aValue);

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

bool ActiveEffectArray_140c72e20::BSTArray_Insert(uint32_t aiIndex, const ActiveEffectPtr_140c72e20& aValue)
{
    bool inserted = BSTArrayBase_InsertUninitialized(&base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&alloc), alloc.data, alloc.capacity, aiIndex, sizeof(ActiveEffectPtr_140c72e20));
    if (inserted)
        new (&((ActiveEffectPtr_140c72e20*)alloc.data)[aiIndex]) ActiveEffectPtr_140c72e20(aValue);
    return inserted;
}
}   // namespace f4m_140c72e20

// @f4 0x140c72e90
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140c72ea0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_140c72ea0

// @f4 0x140c72ed0
// EnchantmentItem::IsExtendDuration   enchantmentitem.h:66
namespace f4m_140c72ee0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t EnchantmentItem_IsExtendDuration(char* arg0)
{
    struct Bits2 {
        uint8_t below : 2;
        uint8_t flag : 1;
    };
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[128](arg0);
    uint8_t value3 = *reinterpret_cast<uint8_t*>((result2 + 0x4));
    uint32_t value4 = reinterpret_cast<const Bits2*>((result2 + 0x4))->flag & 1;
    return value4;
}
}   // namespace f4m_140c72ee0

// @f4 0x140c72ef0
// ActiveEffectList::IsInList   magictarget.h:79
namespace f4m_140c72f00 {
struct FUN_140c72f00_Struct {
    uint64_t* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;
};

extern "C" bool ActiveEffectList_IsInList(FUN_140c72f00_Struct* self, uint64_t value)
{
    uint32_t count = self->count;
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
        if (self->data[i] == value) {
            index = i;
        }
    }
    return index < count;
}
}   // namespace f4m_140c72f00

// @f4 0x140c72f40
// MagicTarget::IsInvulnerable   magictarget.h:245
namespace f4m_140c72f50 {
class MagicTarget;

bool MagicTarget_IsInvulnerable(const MagicTarget*)
{
    return false;
}
}   // namespace f4m_140c72f50

// @f4 0x140c72f50
// MagicTarget::MagicTargetIsActor   magictarget.h:233
namespace f4m_140c72f60 {
class MagicTarget;

bool MagicTarget_MagicTargetIsActor(const MagicTarget*)
{
    return false;
}
}   // namespace f4m_140c72f60

// @f4 0x140c72f60
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140c72f70 {
struct BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140c72f70

// @f4 0x140c73030
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140c73040 {
struct RefCounted {
    virtual void* Destroy(uint32_t flags) = 0;
    uint32_t refCount;
};

struct RefArray {
    RefCounted** data;
    uint32_t capacity;
    uint32_t pad_0c;
    BSTArrayBase base;
};

static inline void Release(RefCounted* object)
{
    if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
        object->Destroy(1);
}

// Removes a run of reference-counted elements from an array, releasing them.
void BSTArray_Remove(RefArray* array, uint32_t index, uint32_t count)
{
    if (count == array->base.size) {
        RefCounted** item = array->data;
        if (item) {
            if (array->base.size != 0) {
                for (uint64_t remaining = array->base.size; remaining != 0; ++item, --remaining)
                    Release(*item);
            }
            array->base.size = 0;
        }
    } else {
        RefCounted** item = array->data + index;
        if (count != 0) {
            for (uint64_t remaining = count; remaining != 0; ++item, --remaining)
                Release(*item);
        }
        array->base.MoveItems(array->data, index, index + count, array->base.size - index - count, 8);
        array->base.size -= count;
    }
}
}   // namespace f4m_140c73040

// @f4 0x140c73120
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140c73130 {
class ActiveEffect;

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140c73130
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace f4m_140c73130

// @f4 0x140c73190
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140c731a0 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void BSTArray_RemoveFast(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 BSTArray_RemoveFast_2(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::BSTArray_RemoveFast_2(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_140c731a0

// @f4 0x140c73200
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140c73210 {
struct _140c73210_Ref {
    void* vtbl;
    volatile long refCount;
    void Delete(int d) {
        typedef void (__fastcall *Fn)(void*, int);
        (*(Fn**)this)[0](this, d);
    }
};

struct _140c73210_Ptr {
    _140c73210_Ref* p;
    ~_140c73210_Ptr() {
        _140c73210_Ref* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Delete(1);
        }
    }
};

struct _140c73210_Arr {
    _140c73210_Ptr* data;
    uint32_t pad08;
    uint32_t cap;
    uint32_t size;

    // src: reasoned name
    void __fastcall RemoveRange(uint32_t idx, uint32_t count);
};

void __fastcall _140c73210_Arr::RemoveRange(uint32_t idx, uint32_t count) {
    uint32_t tail = size - idx - count;
    uint32_t moveCnt = count;
    if (tail < count) {
        moveCnt = tail;
    }
    _140c73210_Ptr* p = &data[idx];
    if (count) {
        uint64_t i = count;
        do {
            p->~_140c73210_Ptr();
            ++p;
            --i;
        } while (i);
    }
    ((BSTArrayBase*)&size)->MoveItems(data, idx, size - moveCnt, moveCnt, 8);
    size -= count;
}
}   // namespace f4m_140c73210

// @f4 0x140c732c0
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveLast   bstarray.inl:1173
namespace f4m_140c732d0 {
class DispatchInterface140c732d0_28 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void BSTArray_RemoveLast(uint64_t arg1)
{
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value171 = *reinterpret_cast<const uint64_t*>(value91 + (static_cast<uint64_t>((value61 - 1)) * 8));
    if (!(value171 == 0)) {
        const uint32_t atomicValue261 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value171 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue261 != 0)) {
            const uint64_t value321 = *reinterpret_cast<const uint64_t*>(value171);
            reinterpret_cast<DispatchInterface140c732d0_28*>(value171)->Invoke(1);
        }
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) - 1);
}
}   // namespace f4m_140c732d0

// @f4 0x140c73390
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140c733a0 {
// The reference-count policy of BSTSmartPointer: the object carries its own count.  src: RTTI
struct BSTSmartPointerIntrusiveRefCount
{
};

// A magic effect: the array holds smart pointers to one.  src: RTTI
class ActiveEffect
{
public:
	virtual ~ActiveEffect();   // 0x00: the vtable's first entry is the deleting destructor
	long m_lRefCount;          // 0x08
};

// A pointer that keeps its object alive while it is held.  src: RTTI
template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* m_pObject;   // 0x00
};

typedef BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> ActiveEffectPtr;

// The heap allocator's two operations.  Their real names are BSTArrayHeapAllocator::Allocate and
// BSTArrayHeapAllocator::Reallocate (src: PC_PDB_2019 0x141b10ff0 and 0x141b11070); the shared header declares neither.
bool BSTArrayHeapAllocator_Allocate(void* apAllocator, uint32_t aiCount, uint32_t aiItemSize);
bool BSTArrayHeapAllocator_Reallocate(void* apAllocator, uint32_t aiNewSize, uint32_t aiOldSize, uint32_t aiShiftCount, uint32_t aiBackCount,
                   uint32_t aiItemSize);

// The engine's dynamic array over a heap block: data at 0 and capacity at 8 (BSTArrayHeapAllocator), size at 0x10
// (BSTArrayBase).
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
private:
	// Releases the items [aiStart, aiStart + aiCount).  src: PC_PDB_2019 0x140c72d60 (defined elsewhere)
	void DestructItems(uint32_t aiStart, uint32_t aiCount);

	// Installs an empty item in each of the aiCount slots that follow item aiStart.
	void ConstructItems(uint32_t aiStart, uint32_t aiCount)
	{
		T* pItem = (T*)data + aiStart;
		for (uint32_t i = 0; i < aiCount; ++i)
		{
			if (pItem)
				pItem->m_pObject = 0;
			++pItem;
		}
	}

public:
	bool SetSize(uint32_t aiNewSize);
};

// Makes the array hold aiNewSize items: the items it already has keep their objects, the ones it gains are empty
// pointers, and the ones it loses drop their reference (the last one deletes the object).
// src: PC_PDB_2019 0x140c733a0
template <>
bool BSTArray<ActiveEffectPtr, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
	bool bResult = true;
	if (!aiNewSize)
	{
		// Empty it: every item drops its reference, the block itself stays.
		if (data)
		{
			ActiveEffectPtr* pItem = (ActiveEffectPtr*)data;
			uint32_t uiCount = size;
			for (uint32_t i = 0; i < uiCount; ++i)
			{
				ActiveEffect* pEffect = pItem->m_pObject;
				if (pEffect && _InterlockedDecrement(&pEffect->m_lRefCount) == 0)
					delete pEffect;
				++pItem;
			}
			size = 0;
		}
	}
	else if (aiNewSize == size)
	{
		bResult = true;
	}
	else if (aiNewSize > capacity)
	{
		// Grow the block, then fill the items past the old count.
		if (!capacity)
			bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(ActiveEffectPtr));
		else
			bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(ActiveEffectPtr));
		if (!bResult)
			goto done;
		ConstructItems(size, aiNewSize - size);
	}
	else if (aiNewSize < size)
	{
		// The block is big enough: release the items that fall off the end.
		DestructItems(aiNewSize, size - aiNewSize);
	}
	else
	{
		// The block is big enough: fill the items the new count adds.
		ConstructItems(size, aiNewSize - size);
	}
	size = aiNewSize;
done:
	return bResult;
}
}   // namespace f4m_140c733a0

// @f4 0x142a96d50
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a96d60 {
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
}   // namespace f4m_142a96d60

// @f4 0x142a96d80
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a96d90 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a96d90

// @f4 0x142a96d90
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a96da0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a96da0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a96da0

// @f4 0x142a96de0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a96df0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a96df0

// @f4 0x142a96df0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a96e00 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a96e00

// @f4 0x142a96e00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a96e10 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a96e10

// @f4 0x142a96e10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a96e20 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a96e20

// @f4 0x142a96e20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a96e30 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a96e30

// @f4 0x142a96e30
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a96e40 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a96e40

// @f4 0x142a96e50
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a96e60 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a96e60

// @f4 0x142a96e70
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a96e80 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a96e80

// @f4 0x142a96e80
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a96e90 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a96e90

// @f4 0x142a96ea0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a96eb0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a96eb0

// @f4 0x142a96ec0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a96ed0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a96ed0

// @f4 0x142a96ee0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a96ef0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a96ef0

// @f4 0x142a96f00
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a96f10 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6aa34;
extern float DAT_145a6aa38;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6aa34 = fBS2HkScaleSC_f;
	DAT_145a6aa38 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a96f10

// @f4 0x142a96f30
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a96f40 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6aa24;
extern float DAT_145a6aa28;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6aa24 = fHk2BSScaleSC;
	DAT_145a6aa28 = fHk2BSScaleSC;
}
}   // namespace f4m_142a96f40

// @f4 0x142bd5670
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd5680 {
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
void DestroyNiPtrArray_142bd5680() {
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
}   // namespace f4m_142bd5680

// @f4 0x142bd56d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd56e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd56e0

// @f4 0x142bd56e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bd56f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd56f0

// @f4 0x142bd56f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd5700 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd5700

// @f4 0x142bd5700
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bd5710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd5710

// @f4 0x142bd5710
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd5720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bd5720
