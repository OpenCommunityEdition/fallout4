#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <string.h>
#include <stdlib.h>
#include <intrin.h>
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x1426fd2e0
// BSScript::BoundScript::SimpleValue::SimpleValue   bsscriptboundscript.cpp:120
namespace f4m_1426fd2f0 {
extern "C" void* BSFixedString_QEmptyString();
extern "C" void BSFixedString_ctor(void* self, void* ptr);

struct Cls_1426fd2f0 {
    uint16_t unk00;
    uint16_t unk02;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

extern "C" Cls_1426fd2f0* BoundScript_SimpleValue_ctor(Cls_1426fd2f0* self, uint32_t mode)
{
    self->unk00 = static_cast<uint16_t>(mode);
    self->unk02 = 1;
    if (mode == 2) {
        void** slot = &self->unk08;
        if (slot != nullptr) {
            void* p = BSFixedString_QEmptyString();
            BSFixedString_ctor(slot, p);
        }
    } else {
        self->unk10 = nullptr;
        self->unk08 = nullptr;
    }
    return self;
}
}   // namespace f4m_1426fd2f0

// @f4 0x1426fd340
// BSScript::BoundScript::SimpleValue::~SimpleValue   bsscriptboundscript.cpp:136
namespace f4m_1426fd350 {
// src: PC_PDB_2019 0x1426fd350
namespace BSScript
{
    class BoundScript
    {
    public:
        enum DiffType : unsigned int;

        class SimpleValue
        {
        public:
            ~SimpleValue();

        private:
            void DestructValue();

            unsigned int eType : 16;
            DiffType eDiffType : 16;
            __int64 data[2];
        };
    };
}

// src: PC_PDB_2019 0x1426fd350
BSScript::BoundScript::SimpleValue::~SimpleValue()
{
    DestructValue();
}
}   // namespace f4m_1426fd350

// @f4 0x1426fd5e0
// BSScript::BoundScript::SimpleValue::operator=   bsscriptboundscript.cpp:216
namespace f4m_1426fd5f0 {
void BoundScript_SimpleValue_ctor_2(void*, void*);
void BoundScript_SimpleValue_DestructValue(void*, void*);

void* BoundScript_SimpleValue_op_assign(void* apArg1, void* apArg2)
{
    if (apArg2 != apArg1)
    {
        BoundScript_SimpleValue_DestructValue(apArg1, apArg2);
        if (apArg1 != 0)
        {
            BoundScript_SimpleValue_ctor_2(apArg1, apArg2);
        }
    }
    return apArg1;
}
}   // namespace f4m_1426fd5f0

// @f4 0x1426fd670
// BSScript::BoundScript::SimpleValue::FromNone   bsscriptboundscript.cpp:246
namespace f4m_1426fd680 {
struct Object_1426fd680 {
    uint16_t kind;  // 00
};
void BoundScript_SimpleValue_DestructValue(Object_1426fd680* object);

// Releases the contents (BoundScript_SimpleValue_DestructValue) and resets the kind to 0.
void BoundScript_SimpleValue_FromNone(Object_1426fd680* object)
{
    BoundScript_SimpleValue_DestructValue(object);
    object->kind = 0;
}
}   // namespace f4m_1426fd680

// @f4 0x1426fd690
// BSScript::BoundScript::SimpleValue::FromObjectHandle   bsscriptboundscript.cpp:254
namespace f4m_1426fd6a0 {
extern "C" {
    void BoundScript_SimpleValue_DestructValue(void* self, void* arg);
}

struct TargetObject_1426fd6a0 {
    uint16_t flags;
    uint8_t unk02[6];
    void* volatile unk08;
};

void BoundScript_SimpleValue_FromObjectHandle(TargetObject_1426fd6a0* self, void* arg_rdx) {
    void* rdi = arg_rdx;
    TargetObject_1426fd6a0* rbx = self;

    BoundScript_SimpleValue_DestructValue(rbx, rdi);

    rbx->flags = 1;
    rbx->unk08 = rdi;
}
}   // namespace f4m_1426fd6a0

// @f4 0x1426fd6d0
// BSScript::BoundScript::SimpleValue::FromInt   bsscriptboundscript.cpp:269
namespace f4m_1426fd6e0 {
namespace BSScript
{
    class Variable
    {
    public:
        uint16_t type;
        uint16_t unk02;
        uint32_t unk04;
        union
        {
            int32_t i;
            uint32_t u;
            float f;
            bool b;
            void* p;
        } value;

        void BoundScript_SimpleValue_DestructValue();

        void BoundScript_SimpleValue_FromInt(int32_t newValue);
    };
}

// Releases the current contents, then holds an integer.
void BSScript::Variable::BoundScript_SimpleValue_FromInt(int32_t newValue)
{
    BoundScript_SimpleValue_DestructValue();
    type = 3;
    value.i = newValue;
}
}   // namespace f4m_1426fd6e0

// @f4 0x1426fd700
// BSScript::BoundScript::SimpleValue::FromFloat   bsscriptboundscript.cpp:278
namespace f4m_1426fd710 {
struct Object;

struct Object
{
	unsigned short u0;
	char pad02[0x6];
	float f8;
};

void BoundScript_SimpleValue_DestructValue();

void BoundScript_SimpleValue_FromFloat(Object* apThis, float afArg1)
{
	BoundScript_SimpleValue_DestructValue();
	apThis->f8 = afArg1;
	apThis->u0 = 4;
}
}   // namespace f4m_1426fd710

// @f4 0x1426fd740
// BSScript::BoundScript::SimpleValue::FromString   bsscriptboundscript.cpp:287
namespace f4m_1426fd750 {
// A pointer-sized slot holding an intrusive reference-counted object.
struct RefHandleSlot {
    void* object;
};

void BSFixedString_op_assign(RefHandleSlot* dst, RefHandleSlot* src);
void BSFixedString_ctor(RefHandleSlot* dst, RefHandleSlot* src);
void BoundScript_SimpleValue_DestructValue(void* value);

// A tagged value whose type-2 alternative is a reference-counted handle.
struct TaggedValue {
    uint16_t type;
    uint16_t unk02;
    uint32_t unk04;
    RefHandleSlot handle;

    // src: reasoned - assigns the type-2 handle alternative of a tagged value.
    void SetHandle(RefHandleSlot* src);
};

void TaggedValue::SetHandle(RefHandleSlot* src) {
    if (this->type == 2) {
        BSFixedString_op_assign(&this->handle, src);
    } else {
        BoundScript_SimpleValue_DestructValue(this);
        RefHandleSlot* slot = &this->handle;
        if (slot) {
            BSFixedString_ctor(slot, src);
        }
    }
    this->type = 2;
}
}   // namespace f4m_1426fd750

// @f4 0x1426fd7b0
// BSScript::BoundScript::SimpleValue::FromBool   bsscriptboundscript.cpp:301
namespace f4m_1426fd7c0 {
// BoundScript_SimpleValue_FromBool: 44 bytes.
// Tagged object initializer: runs the base initializer
// BoundScript_SimpleValue_DestructValue on the object, then stamps the tag word at
// offset 0 with 5 and records the caller's flag byte at
// offset 8. Only the fields written are modelled; the shared
// headers do not define the enclosing class yet.

struct TaggedObject
{
    unsigned short tag;
    char reserved[6];
    unsigned char flagByte;
};

void BoundScript_SimpleValue_DestructValue(TaggedObject* object);

void BoundScript_SimpleValue_FromBool(TaggedObject* object, unsigned char flag)
{
    BoundScript_SimpleValue_DestructValue(object);
    object->tag = 5;
    object->flagByte = flag;
}
}   // namespace f4m_1426fd7c0

// @f4 0x1426fdc20
// BSScript::BoundScript::SimpleValue::AsObjectHandle   bsscriptboundscript.cpp:431
namespace f4m_1426fdc30 {
struct Variant_1426fdc30 {
    uint16_t type;  // 00
    char pad02[6];
    void* value;    // 08
};

// The pointer when the variant holds type 1, otherwise null.
void BoundScript_SimpleValue_AsObjectHandle(const Variant_1426fdc30* variant, void** result)
{
    if (variant->type == 1) {
        *result = variant->value;
        return;
    }
    *result = 0;
}
}   // namespace f4m_1426fdc30

// @f4 0x1426fdc40
// BSScript::BoundScript::SimpleValue::AsInt   bsscriptboundscript.cpp:449
namespace f4m_1426fdc50 {
struct Variant_1426fdc50 {
    uint16_t type;   // 00
    char pad02[6];
    uint32_t value;  // 08
};

// The value when the variant holds type 3, otherwise 0.
void BoundScript_SimpleValue_AsInt(const Variant_1426fdc50* variant, uint32_t* result)
{
    if (variant->type == 3) {
        *result = variant->value;
        return;
    }
    *result = 0;
}
}   // namespace f4m_1426fdc50

// @f4 0x1426fdc60
// BSScript::BoundScript::SimpleValue::AsFloat   bsscriptboundscript.cpp:456
namespace f4m_1426fdc70 {
// Reasoned: a typed value (16-bit type at 0x00); reads its float payload (0 unless the type is 4).
struct FUN_1426fdc70_Value
{
    void BoundScript_SimpleValue_AsFloat(float* out) const;

    uint16_t type;   // 0x00
    uint8_t  unk02[6];
    float    value;  // 0x08
};

void FUN_1426fdc70_Value::BoundScript_SimpleValue_AsFloat(float* out) const
{
    *out = type == 4 ? value : 0.0f;
}
}   // namespace f4m_1426fdc70

// @f4 0x1426fdc80
// BSScript::BoundScript::SimpleValue::AsString   bsscriptboundscript.cpp:463
namespace f4m_1426fdc90 {
extern uint64_t DAT_1458d4170;
extern int DAT_1458d4178;
extern char QEmptyString_2_destroy_empty;
extern void BSFixedString_ctor_2(uint64_t*, const char*);
extern void atexit_f(char*);
extern void* BSFixedString_op_assign(void*, void*);

// Stand-in for the cache owner (Q5 flagged until include/ has the class).
class Cache1426fdc90 {
public:
    uint16_t w00;      // +0x00
    uint16_t unk02;    // +0x02
    uint32_t unk04;    // +0x04
    void* slot08;      // +0x08

    void* BoundScript_SimpleValue_AsString(void* a2);
};

void* Cache1426fdc90::BoundScript_SimpleValue_AsString(void* a2)
{
    void* p;
    if (w00 == 2) {
        p = &slot08;
    } else {
        unsigned g = DAT_1458d4178;
        p = &DAT_1458d4170;
        if ((g & 1) == 0) {
            DAT_1458d4178 = g | 1;
            BSFixedString_ctor_2(&DAT_1458d4170, "");
            atexit_f(&QEmptyString_2_destroy_empty);
        }
    }
    return BSFixedString_op_assign(a2, p);
}
}   // namespace f4m_1426fdc90

// @f4 0x1426fdcf0
// BSScript::BoundScript::SimpleValue::AsBool   bsscriptboundscript.cpp:470
namespace f4m_1426fdd00 {
struct Variant_1426fdd00 {
    uint16_t type;  // 00
    char pad02[6];
    bool value;     // 08
};

// True when the variant holds type 5 with a set flag.
void BoundScript_SimpleValue_AsBool(const Variant_1426fdd00* variant, bool* result)
{
    if (variant->type == 5 && variant->value) {
        *result = true;
        return;
    }
    *result = false;
}
}   // namespace f4m_1426fdd00

// @f4 0x1426fdf60
// BSScript::BoundScript::SimpleValue::AsStruct   bsscriptboundscript.cpp:524
namespace f4m_1426fdf70 {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* pData;
};

class ScrapHeap
{
public:
    void Deallocate(void* apMem);
};

struct BSTScatterTableDefaultKVStorage;
template <class K> struct BSTScatterTableDefaultHashPolicy;

template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class E>
class BSTScatterTableScrapAllocator;

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

template <class K, class V>
struct BSTTuple
{
    K first;
    V second;
};

void BSTScatterTableKernel_NoOpFunctor(void* apKey, void* apValue);

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

protected:
    void ReserveImpl(unsigned int auiCount);
    bool SetAtImpl(const key_type& aKey, const mapped_type& aValue);

public:
    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    entry_type* pEndOfList;
    ScrapHeap* pScrapHeap;
    entry_type* pEntries;
};

template <class Traits>
class BSTHashMapBase : public BSTScatterTableBase<Traits>
{
public:
    void reserve(unsigned int auiCount) { this->ReserveImpl(auiCount); }
    bool insert(const typename Traits::key_type& aKey, const typename Traits::mapped_type& aValue) { return this->SetAtImpl(aKey, aValue); }
};

template <class K, class V>
class BSTScrapHashMap
{
public:
    void* pPad00;
    BSTHashMapBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

namespace BSScript
{
    namespace BoundScript
    {
        enum DiffType { kDiffNone };

        class SimpleValue
        {
        public:
            ~SimpleValue() { DestructValue(); }

            void AsStruct(BSTScrapHashMap<BSFixedString, SimpleValue>& arValue) const;

        private:
            void DestructValue();

        public:
            unsigned int eType : 16;
            DiffType eDiffType : 16;
            __int64 data[2];
        };
    }
}

// src: PC_PDB_2019 0x1426fdf70
void BSScript::BoundScript::SimpleValue::AsStruct(BSTScrapHashMap<BSFixedString, SimpleValue>& arValue) const
{
    BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, SimpleValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, SimpleValue, BSTScatterTableDefaultKVStorage> >, 8> >& kTable = arValue.Table;
    if (kTable.pEntries)
    {
        BSTScatterTableEntry<BSFixedString, SimpleValue, BSTScatterTableDefaultKVStorage>* pEntry = kTable.pEntries;
        for (uint32_t i = kTable.uiCapacity; i != 0;)
        {
            --i;
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor(&pEntry->key, &pEntry->value);
                pEntry->pNext = 0;
                pEntry->value.~SimpleValue();
                pEntry->key.~BSFixedString();
            }
            ++pEntry;
        }
        kTable.pScrapHeap->Deallocate(kTable.pEntries);
        kTable.pEntries = 0;
        kTable.uiCapacity = 0;
    }
    else
    {
        kTable.uiCapacity = 0;
    }
    kTable.uiFree = 0;
    kTable.uiLastFree = 0;
    if (eType == 7)
    {
        const BSTTuple<BSFixedString, SimpleValue>* pMembers = reinterpret_cast<const BSTTuple<BSFixedString, SimpleValue>*>(data[1]);
        if (pMembers)
        {
            uint32_t uiCount = static_cast<uint32_t>(data[0]);
            arValue.Table.reserve(uiCount);
            for (uint32_t i = 0; i < uiCount; ++i)
            {
                const BSTTuple<BSFixedString, SimpleValue>* pCur = reinterpret_cast<const BSTTuple<BSFixedString, SimpleValue>*>(data[1]);
                arValue.Table.insert(pCur[i].first, pCur[i].second);
            }
        }
    }
}
}   // namespace f4m_1426fdf70

// @f4 0x1426fea60
// BSScript::BoundScript::Create   bsscriptboundscript.cpp:752
namespace f4m_1426fea70 {
extern "C" long _InterlockedIncrement(long volatile *);
extern "C" long _InterlockedDecrement(long volatile *);

extern __declspec(thread) int etMemContextS;
extern uint32_t DAT_1438cce00;
class MemoryManager;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager *, uint32_t *) throw();
extern void *BSScript_BoundScript_scalar_deleting_destructor(void *, unsigned) throw();

class MemoryManager {
public:
  static MemoryManager &Instance() throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
  }
  void *Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class BSFixedString {
public:
  const char *data;
  BSFixedString() throw();
  BSFixedString(const BSFixedString &) throw();
  BSFixedString &operator=(const BSFixedString &) throw();
};

namespace BSScript {
class BoundScript {
public:
  enum DiffType { Unchanged, Modified, Inherited, Added };
  class SimpleValue {
  public:
    unsigned eType : 16;
    unsigned eDiffType : 16;
    __int64 data[2];
    __forceinline SimpleValue() throw() : eType(0), eDiffType(1) {
      data[1] = 0;
      data[0] = 0;
    }
    SimpleValue(const SimpleValue &arOther) throw();
    __forceinline SimpleValue &operator=(const SimpleValue &rhs) throw() {
      if (&rhs != this) {
        DestructValue();
        new (this) SimpleValue(rhs);
      }
      return *this;
    }

  private:
    void DestructValue() throw();
  };
  struct PropertySetting {
    BSFixedString name;
    SimpleValue value;
  };
  volatile long refCount;
  BSFixedString sType;
  DiffType eDiffType : 3;
  unsigned uiPropertyCount : 29;

  __forceinline BoundScript(const BSFixedString &asType, DiffType aeDiff,
                            unsigned count) throw()
      : refCount(0), sType(asType), eDiffType(aeDiff), uiPropertyCount(count) {
    for (unsigned i = 0; i < uiPropertyCount; ++i)
      new (&properties()[i]) PropertySetting();
  }
  __forceinline PropertySetting *properties() throw() {
    return reinterpret_cast<PropertySetting *>(this + 1);
  }
  static void Create(struct BoundScriptPtr &arOutResult,
                     const BSFixedString &asType, DiffType aeDiffType,
                     const struct ScrapMap &arMap) throw();
};

struct BoundScriptPtr {
  BoundScript *p;
};

struct MapEntry {
  BSFixedString key;
  BoundScript::SimpleValue value;
  void *next;
};
struct ScrapMap {
  void *vtable;
  unsigned policy, capacity, freeSlots, freeIndex;
  void *sentinel, *heap;
  MapEntry *entries;
};

static __forceinline bool IsEmpty(const MapEntry *cur, const MapEntry *end) throw() {
  return cur < end && cur->next == 0;
}

struct MemoryContext {
  __forceinline explicit MemoryContext(int c) throw() : saved(etMemContextS) {
    etMemContextS = c;
  }
  __forceinline ~MemoryContext() throw() { etMemContextS = saved; }
  int saved;
};

// src: PC_PDB_2019 0x1426fea70
void BoundScript::Create(BoundScriptPtr &arOutResult, const BSFixedString &asType,
                         DiffType aeDiffType, const ScrapMap &arMap) throw() {
  MemoryContext scope(0x16);
  unsigned count = arMap.capacity - arMap.freeSlots;
  void *mem = MemoryManager::Instance().Allocate(((unsigned __int64)count << 5) + 0x18, 0, false);
  BoundScript *script = mem ? new (mem) BoundScript(asType, aeDiffType, count) : 0;
  BoundScript *old = arOutResult.p;
  if (script != old) {
    if (script)
      _InterlockedIncrement(&script->refCount);
    arOutResult.p = script;
    if (old && _InterlockedDecrement(&old->refCount) == 0)
      BSScript_BoundScript_scalar_deleting_destructor(old, 1);
  }
  MapEntry *it = 0, *last = 0;
  if (arMap.entries) {
    it = arMap.entries;
    last = it + arMap.capacity;
    while (IsEmpty(it, last))
      ++it;
  }
  MapEntry *end = arMap.entries ? arMap.entries + arMap.capacity : 0;
  unsigned idx = 0;
  while (it != end) {
    PropertySetting &dst = *reinterpret_cast<PropertySetting *>(
        reinterpret_cast<char *>(arOutResult.p) + (((unsigned __int64)idx++ << 5) + 0x18));
    SimpleValue &value = dst.value;
    if (it) {
      dst.name = it->key;
      value = it->value;
    }
    do {
      ++it;
    } while (it < last && !it->next);
  }
}
}
}   // namespace f4m_1426fea70

// @f4 0x1426ff030
// BSScript::BoundScript::operator==   bsscriptboundscript.cpp:819
namespace f4m_1426ff040 {
namespace BSScript {
class BoundScript : public BSIntrusiveRefCounted {
public:
    enum DiffType { TypeOnly = 3 };
    class SimpleValue {
    public:
        unsigned eType : 16;
        DiffType eDiffType : 16;
        __int64 data[2];
        bool operator==(const SimpleValue& arOther) const;
    };
    struct PropertySetting {
        BSFixedString name;
        SimpleValue value;
    };

    BSFixedString sType;
    DiffType eDiffType : 3;
    unsigned uiPropertyCount : 29;

    const PropertySetting* properties() const {
        return reinterpret_cast<const PropertySetting*>(this + 1);
    }
    bool operator==(const BoundScript& arOther) const;
};

// src: PC_PDB_2019 0x1426ff040
bool BoundScript::operator==(const BoundScript& arOther) const
{
    bool skipValues = false;
    bool equal = sType.pData == arOther.sType.pData && uiPropertyCount == arOther.uiPropertyCount;
    if (equal && eDiffType != arOther.eDiffType) {
        equal = eDiffType != TypeOnly && arOther.eDiffType != TypeOnly;
    } else if (equal && eDiffType == TypeOnly) {
        skipValues = true;
    }

    if (!skipValues) {
        const unsigned count = uiPropertyCount;
        for (unsigned i = 0; equal && i < count; ++i) {
            bool found = false;
            const PropertySetting& property = properties()[i];
            for (unsigned j = 0; !found && j < count; ++j) {
                const PropertySetting& other = arOther.properties()[j];
                if (property.name.pData == other.name.pData) {
                    found = true;
                    equal = property.value == other.value;
                }
            }
            if (!found)
                equal = false;
        }
    }
    return equal;
}
}
}   // namespace f4m_1426ff040

// @f4 0x1426ff160
// BSScript::BoundScript::RemoveProperty   bsscriptboundscript.cpp:898
namespace f4m_1426ff170 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
    uint8_t pad19[0x7];
    unsigned char m20;
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18;
    uint8_t pad19[0x7];
    unsigned char m20;
};

struct Object3
{
    uint8_t pad0[0x18];
    unsigned char m18;
    uint8_t pad19[0x7];
    unsigned char m20;
};

void* BSFixedString_dtor(void*);
void* BSFixedString_op_assign(void*, void*, int);
void* BoundScript_SimpleValue_ctor_2(void*, void*);
void* BoundScript_SimpleValue_DestructValue(void*);

void BSScript_BoundScript_RemoveProperty(Object* apArg1, int apArg2)
{
    if ((unsigned int)apArg2 < ((unsigned int)((unsigned int)apArg1->m10 >> 3)))
    {
        if (((unsigned int)(apArg2 + 1)) < ((unsigned int)((unsigned int)apArg1->m10 >> 3)))
        {
            Object2* sub = (Object2*)((uint8_t*)apArg1 + (((unsigned __int64)(unsigned int)(((unsigned int)apArg1->m10 >> 3) - 1)) << 5));
            Object3* sub2 = (Object3*)((uint8_t*)apArg1 + (((unsigned __int64)(unsigned int)apArg2) << 5));
            BSFixedString_op_assign(&sub2->m18, &sub->m18, apArg2);
            void* p1 = &sub->m20;
            void* p2 = &sub2->m20;
            if (p1 != p2)
            {
                BoundScript_SimpleValue_DestructValue(p2);
                if (p2 != 0)
                {
                    BoundScript_SimpleValue_ctor_2(p2, p1);
                }
            }
            unsigned __int64 value6 = ((unsigned __int64)(((unsigned int)apArg1->m10 >> 3) - 1)) << 5;
            BoundScript_SimpleValue_DestructValue((uint8_t*)&apArg1->m20 + (((unsigned __int64)(((unsigned int)apArg1->m10 >> 3) - 1)) << 5));
            BSFixedString_dtor((uint8_t*)&apArg1->m18 + value6);
        }
        apArg1->m10 = (((unsigned int)apArg1->m10 >> 3) * 8 - 8) | (apArg1->m10 & 7);
    }
}
}   // namespace f4m_1426ff170

// @f4 0x1426ff230
// BSScript::BoundScript::ReplaceProperty   bsscriptboundscript.cpp:916
namespace f4m_1426ff240 {
struct BoundScript;
struct Object2;
struct Object3;

struct BoundScript
{
    uint8_t pad0[0x10];
    int m10;
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18;
    uint8_t pad19[0x7];
    unsigned short m20;
    short m22;
    uint8_t pad24[0x4];
    void* m28;
    void* m30;
};

struct Object3
{
    unsigned short m0;
    unsigned short m2;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
};

void BSFixedString_op_assign(void*, void*, void*, void*);
void BoundScript_SimpleValue_DestructValue(void*);

unsigned char BSScript_BoundScript_ReplaceProperty(BoundScript* apThis, int auiPropToReplaceIndex, void* asNewPropName, Object3* aNewPropValue)
{
    bool value10 = ((unsigned int)auiPropToReplaceIndex < ((unsigned int)((unsigned int)apThis->m10 >> 3)));
    if (value10 != 0)
    {
        Object2* sub = (Object2*)((uint8_t*)apThis + (((unsigned __int64)(unsigned int)auiPropToReplaceIndex) << 5));
        BSFixedString_op_assign(&sub->m18, asNewPropName, asNewPropName, aNewPropValue);
        int value3 = sub->m20;
        sub->m20 = aNewPropValue->m0;
        int value4 = aNewPropValue->m2;
        aNewPropValue->m0 = value3;
        int value5 = sub->m22;
        sub->m22 = value4;
        aNewPropValue->m2 = value5;
        void* value6 = (&aNewPropValue->m8)[0];
        aNewPropValue->m8 = sub->m28;
        sub->m28 = value6;
        void* value8 = aNewPropValue->m10;
        aNewPropValue->m10 = (&sub->m30)[0];
        sub->m30 = value8;
    }
    BoundScript_SimpleValue_DestructValue(aNewPropValue);
    return value10;
}
}   // namespace f4m_1426ff240

// @f4 0x1426ff310
// BSScript::BoundScript::ClearProperties   bsscriptboundscript.cpp:944
namespace f4m_1426ff320 {
// src: reasoned name. Destroys the named entries stored inline after the header (count in the upper 29 bits of the
// word at +0x10) and sets the count to zero, keeping the low flag bits.

class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

struct EntryValue1426ff320;
void BoundScript_SimpleValue_DestructValue(EntryValue1426ff320* value) throw();   // value destructor

struct EntryValue1426ff320
{
    ~EntryValue1426ff320() { BoundScript_SimpleValue_DestructValue(this); }

    void* data;
};

struct NamedEntry1426ff320
{
    BSFixedString name;          // 00
    EntryValue1426ff320 value;   // 08
    char unk10[0x20 - 0x10];
};

struct NamedEntryList1426ff320
{
    void Clear();

    char unk00[0x10];
    uint32_t flags : 3;          // 10
    uint32_t count : 29;
    uint32_t pad14;
    NamedEntry1426ff320 entries[1];   // 18
};

void NamedEntryList1426ff320::Clear()
{
    uint32_t n = count;
    for (uint32_t i = 0; i < n; ++i)
        entries[i].~NamedEntry1426ff320();
    count = 0;
}
}   // namespace f4m_1426ff320

// @f4 0x1426ff380
// BSScript::BoundScript::GetProperties   bsscriptboundscript.cpp:954
namespace f4m_1426ff390 {
struct TargetDetail_1426ff390
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t ref;   
};

struct TargetEntry_1426ff390
{
    uint64_t unk00; 
    TargetDetail_1426ff390 detail; 
};

struct TargetArray_1426ff390
{
    uint32_t unk00; 
    uint32_t count; 
    uint32_t unk08; 
    uint32_t unk0c; 
    uint64_t unk10; 
    uint64_t unk18; 
    TargetEntry_1426ff390* data; 
};

struct Target_1426ff390
{
    uint64_t unk00; 
    TargetArray_1426ff390 array; 
};

struct SourceDetail_1426ff390
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
};

struct SourceElement_1426ff390
{
    void* text; 
    SourceDetail_1426ff390 detail; 
};

struct Source_1426ff390
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint32_t count; 
    uint32_t unk14; 
    SourceElement_1426ff390 elements[1]; 
};

struct KeyLocal_1426ff390
{
    uint32_t hash; 
};

struct LookupResult_1426ff390
{
    uint64_t value; 
};

struct NoOpFunctor_1426ff390
{
};

void BSTScatterTableKernel_NoOpFunctor(TargetEntry_1426ff390* entry, TargetDetail_1426ff390* detail);
void BoundScript_SimpleValue_DestructValue(TargetDetail_1426ff390* detail);
void BSFixedString_dtor(void* object);
void BSCRC32_GenerateCRC(uint32_t* hash, void* text, uint32_t flags);
bool BSTScatterTableKernel_SetAt(TargetArray_1426ff390* array, TargetEntry_1426ff390* data, uint32_t hash, SourceElement_1426ff390* element, SourceDetail_1426ff390* detail, NoOpFunctor_1426ff390* functor);
void BSTScatterTableBase_Rehash(TargetArray_1426ff390* array);

void BSScript_BoundScript_GetProperties(Source_1426ff390* source, Target_1426ff390* target, bool clear)
{
    if (clear)
    {
        TargetEntry_1426ff390* entry = target->array.data;
        if (entry != 0)
        {
            uint32_t remaining = target->array.count;
            if (remaining != 0)
            {
                while (remaining--)
                {
                    TargetDetail_1426ff390* detail = &entry->detail;
                    uint64_t zero = 0;
                    if (detail->ref != zero)
                    {
                        BSTScatterTableKernel_NoOpFunctor(entry, detail);
                        detail->ref = zero;
                        BoundScript_SimpleValue_DestructValue(detail);
                        BSFixedString_dtor(entry);
                    }
                    ++entry;
                }
            }
        }
        else
        {
            target->array.count = 0;
        }
        target->array.unk08 = target->array.count;
        target->array.unk0c = target->array.count;
    }

    uint32_t count = source->count >> 3;
    if (count != 0)
    {
        TargetArray_1426ff390* array = &target->array;
        NoOpFunctor_1426ff390 functor;
        KeyLocal_1426ff390 key;
        for (uint32_t i = 0; i < count; ++i)
        {
            SourceElement_1426ff390* element = &source->elements[i];
            BSCRC32_GenerateCRC(&key.hash, element->text, 0);
            uint32_t hash = key.hash;
            while (!BSTScatterTableKernel_SetAt(array, array->data, hash, element, &element->detail, &functor))
            {
                BSTScatterTableBase_Rehash(array);
            }
        }
    }
}
}   // namespace f4m_1426ff390

// @f4 0x1426ff4b0
// BSScript::BoundScript::BoundScript   bsscriptboundscript.cpp:731
namespace f4m_1426ff4c0 {
extern "C" {
void BSFixedString_ctor_3(void* dst);
void BSFixedString_ctor(void* dst, const void* src);
void BoundScript_SimpleValue_ctor_2(void* dst, const void* src);
}

// A 32-byte record: a shared handle followed by a value and two spare slots.
struct Record {
    void* handle;
    uint32_t kind;
    uint32_t padding0C;
    uint64_t slot10;
    uint64_t slot18;
};

struct EntryList {
    uint32_t first;
    uint32_t padding04;
    void* handle08;
    uint32_t flags : 3;
    uint32_t count : 29;
    Record records[1];
};

EntryList* BSScript_BoundScript_ctor(EntryList* self, const void* source, uint32_t flags, uint32_t count, Record* copyFrom)
{
    self->first = 0;
    BSFixedString_ctor(&self->handle08, source);
    self->flags = flags;
    self->count = count;

    if (copyFrom) {
        for (uint32_t i = 0; i < self->count; ++i) {
            Record* record = &self->records[i];
            if (record) {
                BSFixedString_ctor(record, &copyFrom[i]);
                BoundScript_SimpleValue_ctor_2(&record->kind, &copyFrom[i].kind);
            }
        }
    } else {
        for (uint32_t i = 0; i < self->count; ++i) {
            Record* record = &self->records[i];
            if (record) {
                BSFixedString_ctor_3(record);
                record->kind = 0x10000;
                record->slot18 = 0;
                record->slot10 = 0;
            }
        }
    }
    return self;
}
}   // namespace f4m_1426ff4c0

// @f4 0x1426ff5c0
// BSScript::MergedBoundScript::GetType   bsscriptboundscript.cpp:967
namespace f4m_1426ff5d0 {
struct TargetObject
{
    void* vtable;
    void* unk08;
};

extern "C" void* BSFixedString_QEmptyString(void* self);

extern "C" void* BSScript_MergedBoundScript_GetType(TargetObject* self)
{
    void* vtable = self->vtable;

    if (vtable != nullptr)
    {
        return (void*)((uintptr_t)vtable + 8);
    }

    if (self->unk08 != nullptr)
    {
        return (void*)((uintptr_t)self->unk08 + 8);
    }

    return BSFixedString_QEmptyString(self);
}
}   // namespace f4m_1426ff5d0

// @f4 0x1426ff5f0
// BSScript::MergedBoundScript::GetDiffType   bsscriptboundscript.cpp:978
namespace f4m_1426ff600 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint32_t flags;
};

struct Container
{
    Entry* first;
    Entry* second;
};

int32_t BSScript_MergedBoundScript_GetDiffType(Container* object)
{
    Entry* first = object->first;
    int32_t result = 3;
    if (first != NULL && object->second != NULL)
    {
        return (int32_t)(first->flags << 29) >> 29;
    }
    Entry* second = object->second;
    if (second != NULL)
    {
        if ((second->flags & 7) != result)
            return 2;
    }
    else if (first != NULL)
    {
        if (((uint8_t)first->flags & 7) != result)
            result = 0;
    }
    return result;
}
}   // namespace f4m_1426ff600

// @f4 0x1426ff650
// BSScript::MergedBoundScript::GetProperties   bsscriptboundscript.cpp:1000
namespace f4m_1426ff660 {
struct Object_1426ff660 {
    void* first;   // 00
    void* second;  // 08
};
void BSScript_MergeScripts(void* first, void* second, void* argument);

// Calls BSScript_MergeScripts with the object's two pointers and the argument.
void BSScript_MergedBoundScript_GetProperties(Object_1426ff660* object, void* argument)
{
    BSScript_MergeScripts(object->first, object->second, argument);
}
}   // namespace f4m_1426ff660

// @f4 0x1426ff670
// BSScript::MergedBoundScript::GetPropertyCount   bsscriptboundscript.cpp:1007
namespace f4m_1426ff680 {
// src: reasoned names based on the two inline tables and the temporary search tree
struct ScriptTableEntry {
    const char* name;
    const void* type;
    uint64_t value;
    uint64_t flags;
};

struct ScriptEntryTable {
    const void* owner;
    const void* metadata;
    uint32_t unitCount;
    // First entry in the trailing storage.
    ScriptTableEntry entries[1];
};

struct ScriptEntryTables {
    const ScriptEntryTable* base;
    const ScriptEntryTable* overrides;
};

struct ScriptSearchNode {
    BSFixedString keys[6];
    ScriptSearchNode* next;
    const void* values[6];
    uint32_t count;
};

struct ScriptSearchTree {
    void* allocator;
    uint32_t count;
    uint32_t capacity;
    ScriptSearchNode* head;
    ScriptSearchNode* freeNodes;
};

struct ScriptStringMatch {
    BSFixedString name;
    const void* value;
};

struct ScriptMatchList {
    uint16_t* indices;
    uint32_t count;
};

void BSTObjectArenaScrapAllocBase_ctor(ScriptSearchTree* tree);
void BSFixedString_ctor_3(BSFixedString* string);
void BSFixedString_ctor(BSFixedString* string, const BSFixedString& source);
void BSFixedString_dtor(BSFixedString* string);
ScriptSearchNode* BSTObjectArenaScrapAlloc_Allocate(ScriptSearchTree* tree, size_t size);
void BSTBTreePolicy_SetAtImpl(ScriptSearchTree* tree, const ScriptTableEntry* first, const ScriptTableEntry* last);
void BSTBTreePolicy_InsertEntry(ScriptSearchTree* tree, ScriptSearchNode* node, uint32_t* addNode,
                  ScriptStringMatch* match, const ScriptTableEntry* first, const ScriptTableEntry* last,
                  ScriptMatchList* matches, bool includeExisting);
void BSTBTreePolicy_dtor(ScriptSearchTree* tree);

// src: reasoned name from the table traversal and accumulated match count
uint32_t CountScriptEntryMatches(const ScriptEntryTables* tables)
{
    ScriptSearchTree tree;
    BSTObjectArenaScrapAllocBase_ctor(&tree);
    tree.count = 0;
    tree.capacity = 6;
    tree.head = nullptr;
    tree.freeNodes = nullptr;

    ScriptSearchNode* root = BSTObjectArenaScrapAlloc_Allocate(&tree, 0x80);
    root->count = 0;
    root->next = nullptr;
    tree.head = root;

    if (tables->base) {
        for (uint32_t index = 0; index < (tables->base->unitCount >> 3); ++index) {
            const ScriptTableEntry* entry = &tables->base->entries[index];
            BSTBTreePolicy_SetAtImpl(&tree, entry, entry);
        }
    }

    if (tables->overrides) {
        for (uint32_t index = 0; index < (tables->overrides->unitCount >> 3); ++index) {
            const ScriptTableEntry* entry = &tables->overrides->entries[index];
            if (!tree.head) {
                ScriptSearchNode* node = tree.freeNodes;
                if (node) {
                    tree.freeNodes = node->next;
                } else {
                    node = BSTObjectArenaScrapAlloc_Allocate(&tree, 0x80);
                    tree.capacity += 6;
                }
                node->count = 0;
                tree.head = node;
                node->next = nullptr;
            }

            ScriptStringMatch match;
            BSFixedString_ctor_3(&match.name);
            match.value = nullptr;
            uint32_t addNode = 0;
            uint16_t matchIndex;
            ScriptMatchList matches;
            matches.indices = &matchIndex;
            matches.count = 1;
            ScriptSearchNode* head = tree.head;
            BSTBTreePolicy_InsertEntry(&tree, head, &addNode, &match, entry, entry, &matches, false);

            if (addNode) {
                ScriptSearchNode* node = tree.freeNodes;
                if (node) {
                    tree.freeNodes = node->next;
                } else {
                    node = BSTObjectArenaScrapAlloc_Allocate(&tree, 0x80);
                    tree.capacity += 6;
                }
                node->count = 1;
                node->next = head;
                BSFixedString_ctor(&node->keys[0], match.name);
                node->values[0] = match.value;
                tree.head = node;
            }
            tree.count += matches.count;
            BSFixedString_dtor(&match.name);
        }
    }

    const uint32_t count = tree.count;
    BSTBTreePolicy_dtor(&tree);
    return count;
}
}   // namespace f4m_1426ff680

// @f4 0x1426ff880
// BSScript::MergedBoundScript::GetMaxPropertyCount   bsscriptboundscript.cpp:1025
namespace f4m_1426ff890 {
struct Part_1426ff890 {
    char pad00[0x10];
    uint32_t bits;  // 10
};
struct Pair_1426ff890 {
    Part_1426ff890* first;
    Part_1426ff890* second;
};

// The combined size in bytes (bits / 8) of both parts.
uint32_t BSScript_MergedBoundScript_GetMaxPropertyCount(const Pair_1426ff890* pair)
{
    uint32_t first = pair->first ? pair->first->bits >> 3 : 0;
    uint32_t second = pair->second ? pair->second->bits >> 3 : 0;
    return second + first;
}
}   // namespace f4m_1426ff890

// @f4 0x1426ffc90
// <lambda_ed52ef639a81ab429eb20fc90f4a2884>::operator()   bsscriptboundscript.cpp:420
namespace f4m_1426ffca0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct BSFixedString26ff
{
    void* data;
};

struct Entry26ff
{
    BSFixedString26ff name;   // +0x00
    unsigned char value[16];  // +0x08
};

void BSFixedString_ctor(void*, void*, void*);
void BSFixedString_ctor_4(void*, void*);
void BSFixedString_dtor(void*);
void BSFixedString_op_assign_2(void*, void*);
void BoundScript_SimpleValue_ctor_2(void*, void*);
void BoundScript_SimpleValue_DestructValue(void*);
void BSSwap_f(void*, void*);

int lambda_ed52ef63_op_call(Object* apArg1, void* apArg2, void* apArg3)
{
    Entry26ff entry;
    BSFixedString_ctor(&entry.name, apArg2, apArg3);
    BoundScript_SimpleValue_ctor_2(entry.value, apArg3);
    Object4* value = (Object4*)((uint8_t*)apArg1->m0->m0 + (((unsigned __int64)(unsigned int)apArg1->m8->m0) << 5));
    BSFixedString26ff tmp3;
    BSFixedString_ctor_4(&tmp3, &entry.name);
    BSFixedString_op_assign_2(&entry.name, value);
    BSFixedString_op_assign_2(value, &tmp3);
    BSFixedString_dtor(&tmp3);
    BSSwap_f(&value->m8, entry.value);
    BoundScript_SimpleValue_DestructValue(entry.value);
    BSFixedString_dtor(&entry.name);
    ++apArg1->m8->m0;
    return 1;
}
}   // namespace f4m_1426ffca0

// @f4 0x1426ffd50
// BSSwap<BSFixedString>   bscoreutils.h:112
namespace f4m_1426ffd60 {
uint64_t BSFixedString_ctor_4(uint64_t);
uint64_t BSFixedString_op_assign_2(uint64_t, uint64_t);
uint64_t BSFixedString_dtor(uint64_t);

uint64_t BSSwap_2(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    BSFixedString_ctor_4(reinterpret_cast<uintptr_t>(&outputValue1));
    BSFixedString_op_assign_2(arg2, arg1);
    BSFixedString_op_assign_2(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t callResult4 = BSFixedString_dtor(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult4;
}
}   // namespace f4m_1426ffd60

// @f4 0x1426ffda0
// BSSwap<BSScript::BoundScript::SimpleValue>   bscoreutils.h:112
namespace f4m_1426ffdb0 {
// src: PC_PDB_2019 0x1426ffdb0

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (BSSwap with its parameters); the body of the primary template is ours
template <class T>
void BSSwap(T& at1, T& at2)
{
    T temp = at1;
    at1 = at2;
    at2 = temp;
}

namespace BSScript
{
namespace BoundScript
{
// src: PDB 1.10.155 (the enumeration; the value used is the one the move constructor leaves behind)
enum DiffType
{
    DIFF_TYPE_ZERO = 0,
    DIFF_TYPE_ONE = 1
};

// src: PDB 1.10.155 (members, the move constructor, the destructor and the move assignment with their parameters); the
// bodies are ours, written from the game's own copies (0x1426fd5b0, 0x1426fd350, 0x1426fd630): the move constructor
// takes the type, the diff type and the data (element by element) and leaves the source empty, the move assignment
// exchanges them, and the destructor destructs the value through the private DestructValue
class SimpleValue
{
public:
    SimpleValue(SimpleValue&& aValue) : eType(aValue.eType), eDiffType(aValue.eDiffType)
    {
        aValue.eType = 0;
        aValue.eDiffType = DIFF_TYPE_ONE;
        data[0] = aValue.data[0];
        aValue.data[0] = 0;
        data[1] = aValue.data[1];
        aValue.data[1] = 0;
    }

    ~SimpleValue() { DestructValue(); }

    SimpleValue& operator=(SimpleValue&& aValue)
    {
        unsigned int uiType = eType;
        eType = aValue.eType;
        aValue.eType = uiType;
        DiffType eDiff = eDiffType;
        eDiffType = aValue.eDiffType;
        aValue.eDiffType = eDiff;
        BSSwap(aValue.data[0], data[0]);
        BSSwap(aValue.data[1], data[1]);
        return *this;
    }

private:
    void DestructValue();

    unsigned int eType : 16;
    DiffType eDiffType : 16;
    __int64 data[2];
};
}
}

// src: PDB 1.10.155
template <>
void BSSwap<BSScript::BoundScript::SimpleValue>(BSScript::BoundScript::SimpleValue& at1, BSScript::BoundScript::SimpleValue& at2)
{
    BSScript::BoundScript::SimpleValue temp(static_cast<BSScript::BoundScript::SimpleValue&&>(at2));
    at2 = static_cast<BSScript::BoundScript::SimpleValue&&>(at1);
    at1 = static_cast<BSScript::BoundScript::SimpleValue&&>(temp);
}
}   // namespace f4m_1426ffdb0

// @f4 0x1426ffe80
// BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearEachImpl<BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry   bstbtree.h:359
namespace f4m_1426ffe90 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1426ffe90

// @f4 0x1426ffee0
// BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearNode<BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BST   bstbtree.h:1145
namespace f4m_1426ffef0 {
void BSFixedString_dtor(BSFixedString* name);

struct TreeNode
{
    BSFixedString keys[6];       // +0x00
    TreeNode* children[7];       // +0x30
    uint32_t count;              // +0x68
};

struct NodeTree
{
    void* allocator;             // +0x00
    uint32_t unk08;              // +0x08
    uint32_t freeCount;          // +0x0C
    void* unk10;                 // +0x10
    TreeNode* freeList;          // +0x18

    void BSTObjectArenaScrapAlloc_Deallocate(TreeNode* node);
    void BSTBTreePolicy_ClearNode(TreeNode** slot, void* context, bool release);
};

// Releases a node and its whole subtree: each child before its key, then the last child; the node
// itself is either freed or pushed onto the tree's free list. The slot is cleared afterwards.
void NodeTree::BSTBTreePolicy_ClearNode(TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node)
    {
        uint32_t count = node->count;
        if (count)
        {
            BSFixedString* key = node->keys;
            TreeNode** child = node->children;
            do
            {
                BSTBTreePolicy_ClearNode(child, context, release);
                BSFixedString_dtor(key);
                ++child;
                ++key;
            } while (--count);
            BSTBTreePolicy_ClearNode(child, context, release);
        }
        if (release)
        {
            BSTObjectArenaScrapAlloc_Deallocate(node);
            freeCount -= 6;
        }
        else
        {
            node->children[0] = freeList;
            node->count = 0;
            freeList = node;
        }
    }
    *slot = 0;
}
}   // namespace f4m_1426ffef0

// @f4 0x1426fffd0
// BSTArray<BSScript::BoundScript::PropertySetting,BSScrapArrayAllocator>::ConstructItems<BSScript::BoundScript::PropertySetting const &>   bstarray.inl:1352
namespace f4m_1426fffe0 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();

    const char* data;
};

void BoundScript_SimpleValue_ctor_2(void* dst, const void* src) throw();

struct Value_1426fffe0
{
    char data[0x18];
};

struct Entry_1426fffe0
{
    Entry_1426fffe0(const Entry_1426fffe0& other) throw() : name(other.name)
    {
        BoundScript_SimpleValue_ctor_2(&value, &other.value);
    }

    BSFixedString name;     // 0x00
    Value_1426fffe0 value;  // 0x08
};

struct EntryArray_1426fffe0
{
    void* unknown00;
    Entry_1426fffe0* data;  // 0x08
};

void BSTArray_ConstructItems(EntryArray_1426fffe0* array, uint32_t index, uint32_t count, const Entry_1426fffe0* source)
{
    Entry_1426fffe0* dest = array->data + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        new (dest) Entry_1426fffe0(*source);
        ++dest;
    }
}
}   // namespace f4m_1426fffe0

// @f4 0x142700140
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator   bstscattertable.h:1505
namespace f4m_142700150 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace BSScript {
// A script bound to an object.  src: modding community (Buffout 4 PDB, name)
class BoundScript {
public:
    // A property value.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (0x18 bytes)
    struct SimpleValue {
        uint64_t data[3];
    };
};
}

// A hash table: property names to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class PropertyTable {
public:
    struct Entry {
        BSFixedString key;
        BSScript::BoundScript::SimpleValue value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_ed52ef639a81ab429eb20fc90f4a2884_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_ed52ef639a81ab429eb20fc90f4a2884_: the work done on each property (its type has no name in C++).
struct Worked52ef63 {
    // _lambda_ed52ef639a81ab429eb20fc90f4a2884_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_ed52ef63_op_call(BSFixedString& key, BSScript::BoundScript::SimpleValue& value);

    BSContainer::ForEachResult operator()(BSFixedString& key, BSScript::BoundScript::SimpleValue& value) { return lambda_ed52ef63_op_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void PropertyTable::BSTScatterTableBase_ForEachImpl<Worked52ef63>(Worked52ef63& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_142700150

// @f4 0x142700660
// BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::E   bstbtree.h:507
namespace f4m_142700670 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_2(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_2(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_142700670

// @f4 0x142700700
// BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl<BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BST   bstbtree.h:251
namespace f4m_142700710 {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_2(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot(a, b, c, d, false);
}
}   // namespace f4m_142700710

// @f4 0x142700750
// BSScrapArray<BSScript::BoundScript::PropertySetting>::BSScrapArray<BSScript::BoundScript::PropertySetting>   bsscraparray.inl:35
namespace f4m_142700760 {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* BSTArrayBase_ctor(uint32_t* size);
bool BSTArrayBase_InitialReserve(uint32_t* size, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

// An array of 32-byte records taken from a scrap heap.
class RecordScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for the requested number of items and returns it.
RecordScrapArray* BSScrapArray_ctor(RecordScrapArray* array, uint32_t capacity)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    BSTArrayBase_ctor(&array->size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    BSTArrayBase_InitialReserve(&array->size, &functor, capacity, 0x20);
    return array;
}
}   // namespace f4m_142700760

// @f4 0x1427007c0
// BSTArray<BSScript::BoundScript::PropertySetting,BSScrapArrayAllocator>::BSTArray<BSScript::BoundScript::PropertySetting,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1427007d0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator>
class BSScript_BoundScript_PropertySettingScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSScript_BoundScript_PropertySettingScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSScript_BoundScript_PropertySettingScrapBSTArray* BSScript_BoundScript_PropertySettingScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 32  /* sizeof(BSScript::BoundScript::PropertySetting) */);
    return this;
}
}   // namespace f4m_1427007d0

// @f4 0x142700830
// BSTBTree<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,   bstbtree.h:1212
namespace f4m_142700840 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_142700840

// @f4 0x142700880
// BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectAren   bstbtree.h:212
namespace f4m_142700890 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_142700890

// @f4 0x1427008d0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSFixedString,BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::BSTHashMapBase<BSTHashMapT   bsthashmap.h:151
namespace f4m_1427008e0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1427008e0

// @f4 0x142700920
// BSTScrapSet<BSFixedString>::BSTScrapSet<BSFixedString>   bstscrapset.h:48
namespace f4m_142700930 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_142700930

// @f4 0x142700980
// BSTScrapSet<BSFixedString>::Entry::Entry   bstscrapset.h:30
namespace f4m_142700990 {
void BSFixedString_ctor(void* apThis);

void* BSTScrapSet_Entry_ctor(void* apThis)
{
	BSFixedString_ctor(apThis);
	return apThis;
}
}   // namespace f4m_142700990

// @f4 0x1427009a0
// BSTScrapSet<BSFixedString>::Entry::Entry   bstscrapset.h:24
namespace f4m_1427009b0 {
void BSFixedString_ctor_3(void* apThis);

void* BSTScrapSet_Entry_ctor_2(void* apThis)
{
	BSFixedString_ctor_3(apThis);
	return apThis;
}
}   // namespace f4m_1427009b0

// @f4 0x1427009c0
// BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::EntryAccum   bstbtree.h:135
namespace f4m_1427009d0 {
void BSFixedString_ctor_3(void*);

void* BSTBTreePolicy_EntryAccum_ctor(void* apArg1)
{
    BSFixedString_ctor_3(apArg1);
    *reinterpret_cast<uintptr_t*>(reinterpret_cast<uint8_t*>(apArg1) + 8) = 0;
    return apArg1;
}
}   // namespace f4m_1427009d0

// @f4 0x1427009e0
// BSScript::BoundScript::PropertySetting::PropertySetting
namespace f4m_1427009f0 {
struct Object_142700a50 {
    char head[8];
    char value[1];  // 08
};
void BSFixedString_ctor(Object_142700a50* object);
void BoundScript_SimpleValue_ctor_2(void* value, void* source);

// Copy-constructs the object: its head through BSFixedString_ctor, its value at +8 through BoundScript_SimpleValue_ctor_2.
Object_142700a50* BoundScript_PropertySetting_ctor(Object_142700a50* object, Object_142700a50* other)
{
    BSFixedString_ctor(object);
    BoundScript_SimpleValue_ctor_2(object->value, other->value);
    return object;
}
}   // namespace f4m_1427009f0

// @f4 0x142700a10
// BSScript::BoundScript::PropertySetting::PropertySetting
namespace f4m_142700a20 {
// Stand-in for the leading string member; its default constructor is BSFixedString_ctor_3.
class Name_FUN_141b41ca0
{
public:
    Name_FUN_141b41ca0();

    const char* data;
};

class Entry_142700a20 : public Name_FUN_141b41ca0
{
public:
    Entry_142700a20();

    uint16_t low;              // 0x08
    uint16_t high;             // 0x0a
    void* first;               // 0x10
    void* second;              // 0x18
};

Entry_142700a20::Entry_142700a20()
{
    low = 0;
    high = 1;
    second = 0;
    first = 0;
}
}   // namespace f4m_142700a20

// @f4 0x142700a40
// BSScript::`anonymous namespace'::StructElement::StructElement   bsscriptboundscript.cpp:77
namespace f4m_142700a50 {
struct Object_142700a50 {
    char head[8];
    char value[1];  // 08
};
void BSFixedString_ctor(Object_142700a50* object);
void BoundScript_SimpleValue_ctor_2(void* value, void* source);

// Constructs the object (BSFixedString_ctor) with its value at +8 built from the source.
Object_142700a50* BSScript_StructElement_ctor(Object_142700a50* object, void* unused, void* source)
{
    BSFixedString_ctor(object);
    BoundScript_SimpleValue_ctor_2(object->value, source);
    return object;
}
}   // namespace f4m_142700a50

// @f4 0x142700a70
// BSScript::`anonymous namespace'::StructElement::StructElement   bsscriptboundscript.cpp:76
namespace f4m_142700a80 {
struct Object
{
    uint8_t unknown000[0x8];
    uint16_t unknown008;
    uint16_t unknown00a;
    uint8_t unknown00c[0x4];
    void* unknown010;
    void* unknown018;
};

void BSFixedString_ctor_3(Object* object);

Object* BSScript_StructElement_ctor_2(Object* object)
{
    BSFixedString_ctor_3(object);
    object->unknown008 = 0;
    object->unknown00a = 1;
    object->unknown018 = nullptr;
    object->unknown010 = nullptr;
    return object;
}
}   // namespace f4m_142700a80

// @f4 0x142700ab0
// BSTArray<BSScript::BoundScript::PropertySetting,BSScrapArrayAllocator>::~BSTArray<BSScript::BoundScript::PropertySetting,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_142700ac0 {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

void BSTArrayBase_dtor(BSTArrayBase*) throw();

struct Value_142700ac0 {
    uint8_t bytes[0x18];
};
void BoundScript_SimpleValue_DestructValue(Value_142700ac0*) throw();

struct Element_142700ac0 {
    BSFixedString name;             // 0x00
    Value_142700ac0 value;          // 0x08
};

struct Array_142700ac0 : BSScrapArrayAllocator {
    BSTArrayBase base;              // 0x18

    void BSTArray_dtor() throw();
};

void Array_142700ac0::BSTArray_dtor() throw()
{
    Element_142700ac0* e = (Element_142700ac0*)data;
    if (e) {
        uint32_t n = base.size;
        if (n != 0) {
            uint64_t i = n;
            do {
                BoundScript_SimpleValue_DestructValue(&e->value);
                e->name.~BSFixedString();
                ++e;
                --i;
            } while (i != 0);
        }
        Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_142700ac0

// @f4 0x142700b30
// BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::~BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectAre   bstbtree.h:237
namespace f4m_142700b40 {
class BSFixedString {
public:
    ~BSFixedString() throw();

    const char* pData;
};

template <class T>
class BSTScrapSet {
public:
    struct Entry {
        T key;
    };
};

struct BSTObjectArenaScrapAllocBase {
    ~BSTObjectArenaScrapAllocBase() throw();

    void* pAllocator;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    void Deallocate(void* pBlock) const throw();
};

template <class Key, class Value, class Entry, class Allocator, uint32_t AllocSize, uint32_t MinSize>
class BSTBTreePolicy : public Allocator {
public:
    struct NoOpFunctor {};

    struct Node {
        Entry aEntries[6];
        Node* pChildren[7];
        uint32_t uiEntryCount;
    };

    ~BSTBTreePolicy();

private:
    template <class Functor>
    void ClearNode(Node** ppNode, Functor& rFunctor, bool bFree) throw();

    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

// src: PC_PDB_2019 0x142700b40
template <>
BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy() {
    Node** ppRoot = &pRoot;
    Node* pNode = *ppRoot;
    if (pNode) {
        uint32_t uiCount = pNode->uiEntryCount;
        if (uiCount > 0) {
            NoOpFunctor kFunctor;
            Node** ppChild = pNode->pChildren;
            BSTScrapSet<BSFixedString>::Entry* pEntry = pNode->aEntries;
            do {
                ClearNode(ppChild, kFunctor, true);
                pEntry->key.~BSFixedString();
                ++ppChild;
                ++pEntry;
                --uiCount;
            } while (uiCount != 0);
            ClearNode(ppChild, kFunctor, true);
        }
        BSTObjectArenaScrapAlloc::Deallocate(pNode);
        uiAllocatedSize -= 6;
    }
    *ppRoot = 0;
    for (Node* pAvail = pAvailNodes; pAvail; ) {
        Node* pCur = pAvail;
        pAvail = pAvail->pChildren[0];
        BSTObjectArenaScrapAlloc::Deallocate(pCur);
    }
    uiActiveEntry = 0;
}
}   // namespace f4m_142700b40

// @f4 0x142700c30
// BSScript::BoundScript::PropertySetting::~PropertySetting
namespace f4m_142700c40 {
struct FixedString142700c40 {
    const char* data;
};
// BSFixedString destructor.
void BSFixedString_dtor(FixedString142700c40* string);
// Destructor of the member at +8.
void BoundScript_SimpleValue_DestructValue(void* member);

// A named entry: the name, then its data.
struct NamedEntry142700c40 {
    FixedString142700c40 name;  // 00
    char data[8];               // 08

    void BoundScript_PropertySetting_dtor();
};

// Destructor: destroy the data, then the name.
void NamedEntry142700c40::BoundScript_PropertySetting_dtor()
{
    BoundScript_SimpleValue_DestructValue(data);
    BSFixedString_dtor(&name);
}
}   // namespace f4m_142700c40

// @f4 0x142700c50
// BSScript::`anonymous namespace'::StructElement::~StructElement   bsscriptboundscript.cpp:78
namespace f4m_142700c60 {
struct FixedString142700c60 {
    const char* data;
};
// BSFixedString destructor.
void BSFixedString_dtor(FixedString142700c60* string);
// Destructor of the member at +8.
void BoundScript_SimpleValue_DestructValue(void* member);

// A named entry: the name, then its data.
struct NamedEntry142700c60 {
    FixedString142700c60 name;  // 00
    char data[8];               // 08

    void BSScript_StructElement_dtor();
};

// Destructor: destroy the data, then the name.
void NamedEntry142700c60::BSScript_StructElement_dtor()
{
    BoundScript_SimpleValue_DestructValue(data);
    BSFixedString_dtor(&name);
}
}   // namespace f4m_142700c60

// @f4 0x142700c70
// BSScript::BoundScript::operator new   bsscriptboundscript.h:220
namespace f4m_142700c80 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)

// Allocates base + count 32-byte entries on the engine heap.
void* BSScript_BoundScript_op_new(size_t base, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, base + (static_cast<size_t>(count) << 5), 0, false);
}
}   // namespace f4m_142700c80

// @f4 0x142700ce0
// BSTScrapSet<BSFixedString>::Entry::operator=   bstscrapset.h:33
namespace f4m_142700cf0 {
void BSFixedString_op_assign(void* apThis);

void* BSTScrapSet_Entry_op_assign(void* apThis)
{
	BSFixedString_op_assign(apThis);
	return apThis;
}
}   // namespace f4m_142700cf0

// @f4 0x142700d00
// BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::operator=   bstbtree.h:144
namespace f4m_142700d10 {
void BSFixedString_op_assign(void*);
void* BSTBTreePolicy_EntryAccum_op_assign(void* apArg1, void* apArg2)
{
    BSFixedString_op_assign(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_142700d10

// @f4 0x142700d40
// BSScript::BoundScript::PropertySetting::operator=
namespace f4m_142700d50 {
struct BSFixedString
{
    uint8_t data[8];
};

namespace BSScript {
namespace BoundScript {

struct SimpleValue
{
};

struct PropertySetting
{
    BSFixedString name;
    SimpleValue value;

    PropertySetting& operator=(const PropertySetting& __that);
};

}
}

extern "C" BSFixedString& BSFixedString_op_assign(BSFixedString* thisObj, const BSFixedString* other);
extern "C" void BoundScript_SimpleValue_DestructValue(BSScript::BoundScript::SimpleValue* value);
extern "C" BSScript::BoundScript::SimpleValue* BoundScript_SimpleValue_ctor_2(BSScript::BoundScript::SimpleValue* thisObj, const BSScript::BoundScript::SimpleValue* other);

// src: PC_PDB_2019 0x142700d50
BSScript::BoundScript::PropertySetting& BSScript::BoundScript::PropertySetting::operator=(BSScript::BoundScript::PropertySetting const& __that)
{
    BSFixedString_op_assign(&name, &__that.name);
    const BSScript::BoundScript::SimpleValue* otherValuePtr = (const BSScript::BoundScript::SimpleValue*)((uint8_t*)&__that + 8);
    BSScript::BoundScript::SimpleValue* valuePtr = &value;
    if (otherValuePtr != valuePtr) {
        BoundScript_SimpleValue_DestructValue(valuePtr);
        if (valuePtr) {
            BoundScript_SimpleValue_ctor_2(valuePtr, otherValuePtr);
        }
    }
    return *this;
}
}   // namespace f4m_142700d50

// @f4 0x142700da0
// BSScript::`anonymous namespace'::StructElement::operator=   bsscriptboundscript.cpp:96
namespace f4m_142700db0 {
uint64_t BSFixedString_ctor_4(uint64_t);
uint64_t BSFixedString_op_assign_2(uint64_t, uint64_t);
uint64_t BSFixedString_dtor(uint64_t);
uint64_t BSSwap_f(uint64_t, uint64_t);

uint64_t BSScript_StructElement_op_assign(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    BSFixedString_ctor_4(reinterpret_cast<uintptr_t>(&outputValue1));
    BSFixedString_op_assign_2(arg2, arg1);
    BSFixedString_op_assign_2(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    BSFixedString_dtor(reinterpret_cast<uintptr_t>(&outputValue1));
    BSSwap_f(arg1 + 0x8, arg2 + 0x8);
    return arg1;
}
}   // namespace f4m_142700db0

// @f4 0x142700e00
// BSScript::`anonymous namespace'::StructElement::operator=   bsscriptboundscript.cpp:90
namespace f4m_142700e10 {
// Stand-ins for the engine types; the shared headers do not define them yet.
struct NameString {
    unsigned char bytes[8];
};

struct SimpleValue {
    unsigned char bytes[8];
};

void BSFixedString_op_assign(NameString* self, const NameString* other);
void BoundScript_SimpleValue_DestructValue(SimpleValue* self);
void BoundScript_SimpleValue_ctor_2(SimpleValue* self, const SimpleValue* other);

namespace BSScript {
namespace {
struct StructElement {
    NameString name;
    SimpleValue value;
    StructElement& operator=(const StructElement& other);
};

// src: PC_PDB_2019 0x142700e10
StructElement& StructElement::operator=(const StructElement& other) {
    BSFixedString_op_assign(&name, &other.name);
    SimpleValue* src = const_cast<SimpleValue*>(&other.value);
    SimpleValue* dst = &value;
    if (src != dst) {
        BoundScript_SimpleValue_DestructValue(dst);
        if (dst != nullptr)
            BoundScript_SimpleValue_ctor_2(dst, src);
    }
    return *this;
}
} // namespace
} // namespace BSScript
}   // namespace f4m_142700e10

// @f4 0x142700e60
// BSScript::`anonymous namespace'::StructElement::operator==   bsscriptboundscript.cpp:104
namespace f4m_142700e70 {
struct Key_142700e70 {
    void* type;     // 00
    char rest[1];   // 08
};
bool BoundScript_SimpleValue_op_equals(void* a, void* b);

// True when both keys have the same type and BoundScript_SimpleValue_op_equals says their rests are equal.
bool BSScript_StructElement_op_equals(Key_142700e70* a, Key_142700e70* b)
{
    if (a->type == b->type && BoundScript_SimpleValue_op_equals(a->rest, b->rest)) {
        return true;
    }
    return false;
}
}   // namespace f4m_142700e70

// @f4 0x142700ec0
// BSScript::BoundScript::SimpleValue::`vector deleting destructor'
namespace f4m_142700ed0 {
// src: PC_PDB_2019 0x140042ca0
// Shared/ExtraData/BGSObjectInstanceExtra.cpp: SimpleValue::`vector deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class TESForm;
struct ContainerItemExtra;

namespace BSScript {
namespace BoundScript {
struct SimpleValue
{
public:
    static void Destroy(SimpleValue* p) { p->DestructValue(); }
private:
    void DestructValue();
public:

    TESForm* pForm;
    ContainerItemExtra* pItemExtra;
    unsigned short sCount;
    unsigned short sLevel;
    unsigned char cChanceNone;
};

// Destroys one SimpleValue, or (flag 2) an array of them whose element count is stored just before the first.
void* BoundScript_SimpleValue_vector_deleting_destructor(SimpleValue* pObject, unsigned int uiFlags)
{
    if (uiFlags & 2)
    {
        unsigned __int64* puiBlock = reinterpret_cast<unsigned __int64*>(pObject) - 1;
        int iCount = *reinterpret_cast<int*>(puiBlock);
        SimpleValue* pElement = pObject + iCount;
        while (--iCount >= 0)
            SimpleValue::Destroy(--pElement);
        if (uiFlags & 1)
            MemoryManager::GetSingleton().Deallocate(puiBlock, false);
        return puiBlock;
    }

    SimpleValue::Destroy(pObject);
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pObject, false);
    return pObject;
}
}
}
}   // namespace f4m_142700ed0

// @f4 0x142700fa0
// BSScript::`anonymous namespace'::StructElement::`vector deleting destructor'
namespace f4m_142700fb0 {
struct Scratch;

struct StringSlot_142700fb0 {
    void* unk00;   
};

struct Element_142700fb0 {
    StringSlot_142700fb0 unk00;   
    StringSlot_142700fb0 unk08;   
    uint64_t unk10;               
    uint64_t unk18;               
};

struct CountHeader_142700fb0 {
    int32_t count;   
    int32_t unk04;   
};

void BoundScript_SimpleValue_DestructValue(StringSlot_142700fb0* slot);
void BSFixedString_dtor(Scratch*);
void MemoryManager_Deallocate(void*,void*,bool);
void MemoryManager_UpdateInitState(void*,int*);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

static inline void releaseBlock_142700fb0(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState((void*)(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), &DAT_1438cce00);
    MemoryManager_Deallocate((void*)(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), block, 0);
}

void* BSScript_StructElement_vector_deleting_destructor(Element_142700fb0* data, int flags)
{
    if (flags & 2)
    {
        int32_t remaining = reinterpret_cast<const CountHeader_142700fb0*>(data)[-1].count;
        Element_142700fb0* end = data + remaining;
        while (--remaining >= 0)
        {
            --end;
            BoundScript_SimpleValue_DestructValue(&end->unk08);
            BSFixedString_dtor((Scratch*)&end->unk00);
        }
        if (flags & 1)
            releaseBlock_142700fb0(reinterpret_cast<CountHeader_142700fb0*>(data) - 1);
        return reinterpret_cast<CountHeader_142700fb0*>(data) - 1;
    }
    BoundScript_SimpleValue_DestructValue(&data->unk08);
    BSFixedString_dtor((Scratch*)&data->unk00);
    if (flags & 1)
        releaseBlock_142700fb0(data);
    return data;
}
}   // namespace f4m_142700fb0

// @f4 0x1427010a0
// BSTScrapSet<BSFixedString>::Entry::`scalar deleting destructor'
namespace f4m_1427010b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScrapSet_Entry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_1427010b0

// @f4 0x142701100
// BSScript::BoundScript::PropertySetting::`scalar deleting destructor'
namespace f4m_142701110 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BoundScript_SimpleValue_DestructValue(void*, int);
void BSFixedString_dtor(void*);

void* BoundScript_PropertySetting_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BoundScript_SimpleValue_DestructValue((char*)apArg1 + 8, apArg2);
    BSFixedString_dtor(apArg1);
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
}   // namespace f4m_142701110

// @f4 0x142701170
// BSScript::`anonymous namespace'::StructElement::`scalar deleting destructor'
namespace f4m_142701180 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BoundScript_SimpleValue_DestructValue(void*, int);
void BSFixedString_dtor(void*);

void* BSScript_StructElement_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BoundScript_SimpleValue_DestructValue((char*)apArg1 + 8, apArg2);
    BSFixedString_dtor(apArg1);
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
}   // namespace f4m_142701180

// @f4 0x1427012a0
// BSTArray<BSScript::BoundScript::PropertySetting,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1427012b0 {
struct BSScript_BoundScript_PropertySetting;  // BSScript::BoundScript::PropertySetting
class ScrapHeap;

// BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator>
struct BSScript_BoundScript_PropertySettingArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_BoundScript_PropertySettingArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSScript::BoundScript::PropertySetting) */);
}
}   // namespace f4m_1427012b0

// @f4 0x1427012e0
// BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_1427012f0 {
class BSFixedString
{
public:
    ~BSFixedString();
    uint8_t unknown000[8];
};

struct Entry
{
    BSFixedString name;
    uint64_t value;
};

struct Source
{
    BSFixedString names[6];
    uint64_t values[1];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Entry* entry, Source* source, uint32_t index)
{
    entry->name.~BSFixedString();
    const size_t size = sizeof(BSFixedString);
    memcpy_s(&entry->name, size, &source->names[index], size);
    entry->value = source->values[index + 1];
}
}   // namespace f4m_1427012f0

// @f4 0x142701370
// BSTArray<BSScript::BoundScript::PropertySetting,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_142701380 {
// src: Bethesda's BSFixedString (destructor is an import)
class BSFixedString
{
public:
    ~BSFixedString();
    void* data;
};

struct FUN_142701380_Value
{
    void BoundScript_SimpleValue_DestructValue(); // destructor
    uint8_t data[0x18];
};

// A named value (32 bytes).
struct FUN_142701380_Entry
{
    BSFixedString       name;  // 0x00
    FUN_142701380_Value value; // 0x08
};

// Reasoned: a BSTArray of named values.
struct FUN_142701380_Array
{
    void BSScrapArrayAllocator_Deallocate(); // frees the storage
    void BSTArray_Clear(bool freeMemory);

    uint64_t             unk00;
    FUN_142701380_Entry* data;     // 0x08
    uint32_t             capacity; // 0x10
    uint32_t             unk14;
    uint32_t             size;     // 0x18
};

// Destroys the entries; frees the storage too when asked.
void FUN_142701380_Array::BSTArray_Clear(bool freeMemory)
{
    FUN_142701380_Entry* entry = data;
    if (entry)
    {
        if (size)
        {
            uint64_t remaining = size;
            do
            {
                entry->value.BoundScript_SimpleValue_DestructValue();
                entry->name.~BSFixedString();
                ++entry;
            } while (--remaining);
        }
        if (freeMemory)
            BSScrapArrayAllocator_Deallocate();
        size = 0;
    }
}
}   // namespace f4m_142701380

// @f4 0x142701410
// BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_142701420 {
class BSFixedString;

// A scrap-set entry container.  src: PC_PDB_2019
template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        char m_pad000[0x20];
    };
};

// A scrap-arena allocator base.  src: PC_PDB_2019
struct BSTObjectArenaScrapAlloc
{
public:
    void Deallocate(void* apMemory) const;
    char m_pad000[8];
};

// The B-tree policy of a scrap set.  src: PC_PDB_2019
template <class Key, class Value, class Entry, class Alloc, int N, int M>
class BSTBTreePolicy : public Alloc
{
public:
    struct Node
    {
        char m_pad000[0x30];
        Node* m_pNext;   // 0x30
    };

    struct NoOpFunctor
    {
    };

    uint32_t uiActiveEntry;      // 0x08
    uint32_t uiAllocatedSize;    // 0x0c
    Node* pRoot;                 // 0x10
    Node* pAvailNodes;           // 0x18

    template <class F>
    void ClearNode(Node** appNode, F& aFunctor, bool abFreeMemory);

    void ClearImpl(bool abFreeMemory);
};

typedef BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry,
                       BSTObjectArenaScrapAlloc, 128, 0> Policy;

extern "C" void BSTBTreePolicy_ClearNode(void* apThis, void** appNode, void* apFunctor, bool abFreeMemory);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(const void* apThis, void* apMemory);

// src: PC_PDB_2019 0x142701420
template <class Key, class Value, class Entry, class Alloc, int N, int M>
void BSTBTreePolicy<Key, Value, Entry, Alloc, N, M>::ClearImpl(bool abFreeMemory)
{
    NoOpFunctor kFunctor;
    BSTBTreePolicy_ClearNode(this, (void**)&pRoot, &kFunctor, abFreeMemory);

    if (abFreeMemory)
    {
        Node* pNode = pAvailNodes;
        while (pNode != NULL)
        {
            Node* pCur = pNode;
            pNode = pCur->m_pNext;
            BSTObjectArenaScrapAlloc_Deallocate(this, pCur);
        }
    }
    uiActiveEntry = 0;
}

template void Policy::ClearImpl(bool abFreeMemory);
}   // namespace f4m_142701420

// @f4 0x142701480
// BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::DeleteNode   bstbtree.h:1122
namespace f4m_142701490 {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_142701490

// @f4 0x1427014c0
// BSTArray<BSScript::BoundScript::PropertySetting,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1427014d0 {
class BSFixedString { const void* entry; };

namespace BSScript {
    class BoundScript {
    public:
        struct PropertySetting {
            BSFixedString name;
            struct Value {
                unsigned short type;
                unsigned char payload[22];
            } value;
        };
    };
}

class ScrapHeap;
extern void BoundScript_SimpleValue_DestructValue(BSScript::BoundScript::PropertySetting::Value* value);
extern void BSFixedString_dtor(BSFixedString* string);

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator>
    : public BSScrapArrayAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1427014d0
void BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSScript::BoundScript::PropertySetting Element;
    Element* first = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        BoundScript_SimpleValue_DestructValue(&first[i].value);
        BSFixedString_dtor(&first[i].name);
    }
}
}   // namespace f4m_1427014d0

// @f4 0x142701540
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTDefaultScrapScatterTable<BSFixedString,BSScript::BoundScript::SimpleValue> > >::GetAt   bsthashmap.h:388
namespace f4m_142701550 {
uint64_t BSFixedString_op_assign(uint64_t, uint64_t);
uint64_t BoundScript_SimpleValue_DestructValue(uint64_t);
uint64_t BoundScript_SimpleValue_ctor_2(uint64_t, uint64_t);

void BSTHashMapBase_GetAt(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return;
    }
    BSFixedString_op_assign(arg3, value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    if ((value3 + 8) == arg4) {
        return;
    }
    BoundScript_SimpleValue_DestructValue(arg4);
    if (arg4 == 0) {
        return;
    }
    BoundScript_SimpleValue_ctor_2(arg4, (value3 + 8));
    return;
}
}   // namespace f4m_142701550

// @f4 0x142701590
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator   bstscattertable.h:1406
namespace f4m_1427015a0 {
uint64_t BSFixedString_op_assign(uint64_t, uint64_t);
uint64_t BoundScript_SimpleValue_DestructValue(uint64_t);
uint64_t BoundScript_SimpleValue_ctor_2(uint64_t, uint64_t);

void BSTScatterTableBase_GetAtImpl(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return;
    }
    BSFixedString_op_assign(arg3, value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    if ((value3 + 8) == arg4) {
        return;
    }
    BoundScript_SimpleValue_DestructValue(arg4);
    if (arg4 == 0) {
        return;
    }
    BoundScript_SimpleValue_ctor_2(arg4, (value3 + 8));
    return;
}
}   // namespace f4m_1427015a0

// @f4 0x1427015e0
// BSTArray<BSScript::BoundScript::PropertySetting,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1427015f0 {
// BSTArray_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 32-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1427015f0 {
    void BSTArray_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_1427015f0::BSTArray_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 32);
}
}   // namespace f4m_1427015f0

// @f4 0x142701620
// BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_142701630 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_142701630

// @f4 0x1427016a0
// BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_1427016b0 {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_1427016b0

// @f4 0x142701780
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator   bstscattertable.h:1030
namespace f4m_142701790 {
struct Heap;
struct Entry
{
    uint64_t key;
    uint64_t value;
    uint64_t hash;
    uint64_t state;
    Entry* next;
};

struct HashTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t available;
    uint32_t freeHint;
    Entry* sentinel;
    Heap* heap;
    Entry* entries;
};

void* ScrapHeap_Allocate(Heap* heap, size_t bytes, uint32_t alignment);

void BSTScatterTableBase_ReserveImpl(HashTable* table, uint32_t requestedCapacity)
{
    if (requestedCapacity == 0)
        return;
    if (table->entries == 0 && table->capacity == 0)
    {
        uint32_t capacity = 1;
        uint32_t steps = 31;
        while (capacity < requestedCapacity && steps--)
            capacity *= 2;

        table->entries = static_cast<Entry*>(ScrapHeap_Allocate(table->heap, sizeof(Entry) * capacity, 16));
        if (table->entries)
        {
            table->capacity = capacity;
            table->available = capacity;
            table->freeHint = capacity;
            Entry* entry = table->entries;
            for (; capacity != 0; --capacity, ++entry)
                entry->next = 0;
        }
    }
}
}   // namespace f4m_142701790

// @f4 0x142701840
// BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl   bstbtree.h:259
namespace f4m_142701850 {
// BSTBTreePolicy_SetAtImpl: inserts a key and its value into a block-based map: when the map has no root block yet, one is taken
// from the spare chain or allocated (BSTObjectArenaScrapAlloc_Allocate, 0x80 bytes, counting 6 more units), emptied and made the root;
// then BSTBTreePolicy_InsertEntry_2 inserts from the root. The map and its blocks are private stand-ins in own words.

struct MapBlock
{
    uint8_t unknown000[0x30];
    MapBlock* next;
    uint8_t unknown038[0x30];
    uint32_t count;
    uint8_t unknown06c[0x14];
};

struct InsertResult;

struct BlockMap
{
    void BSTBTreePolicy_SetAtImpl(void* key, void* value);
    MapBlock* BSTObjectArenaScrapAlloc_Allocate(uint32_t size);   // allocates a block
    void BSTBTreePolicy_InsertEntry_2(MapBlock** root, void* key, void* value, InsertResult** result, bool replace);

    uint8_t unknown000[0xc];
    int32_t units;
    MapBlock* root;
    MapBlock* spare;
};

void BlockMap::BSTBTreePolicy_SetAtImpl(void* key, void* value)
{
    if (!root)
    {
        MapBlock* block = spare;
        if (block)
        {
            spare = block->next;
        }
        else
        {
            block = BSTObjectArenaScrapAlloc_Allocate(sizeof(MapBlock));
            units += 6;
        }
        block->count = 0;
        root = block;
        block->next = 0;
    }
    InsertResult* result;
    BSTBTreePolicy_InsertEntry_2(&root, key, value, &result, false);
}
}   // namespace f4m_142701850

// @f4 0x1427018d0
// BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::Node::SetFromAccum   bstbtree.h:188
namespace f4m_1427018e0 {
void BSFixedString_ctor(uint64_t, uint64_t);

void BSTBTreePolicy_Node_SetFromAccum(int64_t argument1,uint32_t argument2,int64_t argument3)

{
  int64_t value1;
  
  value1 = argument1 + (uint64_t)argument2 * 8;
  if (value1 != 0) {
    BSFixedString_ctor((uint64_t)(value1),(uint64_t)(argument3));
  }
  *(uint64_t *)(argument1 + 0x30 + (uint64_t)(argument2 + 1) * 8) = *(uint64_t *)(argument3 + 8);
  return;
}
}   // namespace f4m_1427018e0

// @f4 0x142701950
// BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_142701960 {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace f4m_142701960

// @f4 0x142b47ad0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142b47ae0 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_2(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142b47ae0

// @f4 0x142b47b00
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142b47b10 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_2(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142b47b10

// @f4 0x142b47b30
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142b47b40 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_2(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142b47b40

// @f4 0x142b47b60
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142b47b70 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_2(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142b47b70

// @f4 0x142b47b90
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142b47ba0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_2(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142b47ba0

// @f4 0x142c07480
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142c07490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142c07490

// @f4 0x142c07490
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142c074a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142c074a0

// @f4 0x142c074a0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142c074b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142c074b0

// @f4 0x142c074b0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142c074c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142c074c0

// @f4 0x142c074c0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142c074d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142c074d0
