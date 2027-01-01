#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1419b0550
// hkbExpressionCondition::hkbExpressionCondition   hkbexpressioncondition.cpp:18
namespace f4m_1419b0560 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
};

extern unsigned char DAT_142de4428[];
void hkStringPtr_ctor(void*);

void* hkbExpressionCondition_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142de4428;
    hkStringPtr_ctor(&apArg1->m10);
    apArg1->m18 = 0;
    return apArg1;
}
}   // namespace f4m_1419b0560

// @f4 0x1419b0680
// hkbExpressionCondition::compile   hkbexpressioncondition.cpp:27
namespace f4m_1419b0690 {
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
inline hkMemoryAllocator &getTempAllocator() throw() { return hkContainerTempAllocator_s_alloc; }
extern const char DAT_142c4bb83[], DAT_142ca0304[], DAT_142c55330[];

class StrBuf;
extern void hkStringBuf_ctor(StrBuf *self, const hkStringPtr &s) throw();
extern unsigned int hkStringBuf_replace(StrBuf *self, const char *from, const char *to, int rtype) throw();
class StrBuf {
public:
  StrBuf() throw() {
    m_data = m_inplace;
    m_capacityAndFlags = 0x80000080;
    m_size = 1;
    m_inplace[0] = 0;
  }
  explicit StrBuf(const hkStringPtr &s) throw() { hkStringBuf_ctor(this, s); }
  ~StrBuf() throw() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
  }
  const char *cString() const throw() { return m_data; }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};

struct hkStringMapOperations {};
template <class Ops, class A> class hkCachedHashMap {
public:
  hkCachedHashMap(Ops ops) throw();
  ~hkCachedHashMap() throw();
  void insert(hkUlong key, hkUlong val) throw();
  hkUlong m_pad[3];
};
template <class V, class A> class hkStringMap {
public:
  hkStringMap() throw() : m_map(hkStringMapOperations()) {}
  void insert(const char *key, V val) throw() { m_map.insert((hkUlong)key, (hkUlong)val); }
  hkCachedHashMap<hkStringMapOperations, A> m_map;
};

extern bool hkbCompiledExpressionSet_addExpression(void *self, const char *expression, void *varNameToIdMap, void *characterPropertyNameToIdMap,
                          StrBuf &errorStr) throw();

class hkbCompiledExpressionSet : public hkReferencedObject {
public:
  __forceinline void *operator new(hk_size_t nbytes) throw() {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
  }
  hkbCompiledExpressionSet() throw();
  bool addExpression(const char *expression, hkStringMap<int, hkContainerHeapAllocator> *varNameToIdMap,
                     hkStringMap<int, hkContainerHeapAllocator> *characterPropertyNameToIdMap, StrBuf &errorStr) throw() {
    return hkbCompiledExpressionSet_addExpression(this, expression, varNameToIdMap, characterPropertyNameToIdMap, errorStr);
  }
  char m_pad[0x38 - 0x10];
};

struct hkbBehaviorGraphStringData {
  char m_pad[0x30];
  hkArray<hkStringPtr> m_variableNames;
  hkArray<hkStringPtr> m_characterPropertyNames;
};
struct hkbBehaviorGraphData {
  char m_pad[0x68];
  hkbBehaviorGraphStringData *m_stringData;
};
class hkbBehaviorGraph {
public:
  char m_pad[0xc8];
  hkbBehaviorGraphData *m_data;
};
class hkbContext {
public:
  char m_pad[0x10];
  hkbBehaviorGraph *m_behavior;
};

class hkbExpressionCondition : public hkReferencedObject {
public:
  void compile(const hkbContext &context) throw();
  hkStringPtr m_expression;
  hkRefPtr<hkbCompiledExpressionSet> m_compiledExpressionSet;
};

// src: PC_PDB_2019 0x1419b0690
void hkbExpressionCondition::compile(const hkbContext &context) throw() {
  if (m_compiledExpressionSet == 0) {
    m_compiledExpressionSet.setAndDontIncrementRefCount(new hkbCompiledExpressionSet());
    hkStringMap<int, hkContainerHeapAllocator> variableNameToIdMap;
    hkStringMap<int, hkContainerHeapAllocator> characterPropertyNameToIdMap;
    const hkbBehaviorGraphData *data = context.m_behavior->m_data;
    if (data) {
      const hkbBehaviorGraphStringData *stringData = data->m_stringData;
      const int numVariables = stringData->m_variableNames.getSize();
      for (int i = 0; i < numVariables; i++)
        variableNameToIdMap.insert(stringData->m_variableNames[i].cString(), i);
      const int numProperties = stringData->m_characterPropertyNames.getSize();
      for (int i = 0; i < numProperties; i++)
        characterPropertyNameToIdMap.insert(stringData->m_characterPropertyNames[i].cString(), i);
    }
    StrBuf expression(m_expression);
    hkStringBuf_replace(&expression, DAT_142ca0304, DAT_142c4bb83, 1);
    hkStringBuf_replace(&expression, DAT_142c55330, DAT_142c4bb83, 1);
    StrBuf errorStr;
    m_compiledExpressionSet->addExpression(expression.cString(), &variableNameToIdMap, &characterPropertyNameToIdMap,
                                           errorStr);
  }
}
}   // namespace f4m_1419b0690

// @f4 0x1419b0960
// hkRefPtr<hkbCompiledExpressionSet>::~hkRefPtr<hkbCompiledExpressionSet>   hkrefptr.inl:61
namespace f4m_1419b0970 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1419b0970 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1419b0970();
};

hkRefPtr_1419b0970::~hkRefPtr_1419b0970() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1419b0970

// @f4 0x1419b09d0
// hkbCompiledExpressionSet::operator new   hkbcompiledexpressionset.h:32
namespace f4m_1419b09e0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbCompiledExpressionSet_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1419b09e0

// @f4 0x1419b0a00
// hkbCondition::operator delete   hkbcondition.h:25
namespace f4m_1419b0a10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbCondition_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419b0a10

// @f4 0x1419b0a50
// hkbExpressionCondition::operator delete   hkbexpressioncondition.h:25
namespace f4m_1419b0a60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbExpressionCondition_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419b0a60

// @f4 0x1419b0ac0
// hkbCondition::`scalar deleting destructor'
namespace f4m_1419b0ad0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1419b0ad0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419b0ad0

// @f4 0x1419b0b20
// hkbExpressionCondition::`scalar deleting destructor'
namespace f4m_1419b0b30 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void hkbExpressionCondition_dtor(hkReferencedObject* self);

void* hkbExpressionCondition_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    hkbExpressionCondition_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_1419b0b30

// @f4 0x1419b0b80
// hkbCondition::requiresLua   hkbcondition.h:37
namespace f4m_1419b0b90 {
struct Obj_1419b0b90
{
    bool hkbCondition_requiresLua();
};

bool Obj_1419b0b90::hkbCondition_requiresLua()
{
    return false;
}
}   // namespace f4m_1419b0b90

// @f4 0x1419b0b90
// hkRefPtr<hkbCompiledExpressionSet>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1419b0ba0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_1419b0ba0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x1419b0ba0
template <>
void hkRefPtr<Obj_1419b0ba0>::setAndDontIncrementRefCount(Obj_1419b0ba0* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1419b0ba0
