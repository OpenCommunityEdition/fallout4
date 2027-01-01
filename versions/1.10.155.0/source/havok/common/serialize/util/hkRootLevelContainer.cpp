#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141748c40
// hkRootLevelContainer::hkRootLevelContainer   hkrootlevelcontainer.cpp:28
namespace f4m_141748c50 {
// Same code as 0x1400d9fc0 (matched). Original name unknown.
void* hkRootLevelContainer_ctor(void* value)
{
    return value;
}
}   // namespace f4m_141748c50

// @f4 0x141748c50
// hkRootLevelContainer::NamedVariant::NamedVariant   hkrootlevelcontainer.cpp:13
namespace f4m_141748c60 {
struct ParseNode_141748c60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void hkStringPtr_ctor(void* node);
void hkStringPtr_op_assign(void* node, void* value);
void hkRefVariant_set(void* node, void* text, void* context);
void* hkRefVariant_getClass(void* node);
void* hkClass_getName(void* value);

ParseNode_141748c60* hkRootLevelContainer_NamedVariant_ctor(ParseNode_141748c60* node, void* first, void* text, void* context)
{
    hkStringPtr_ctor(node);
    hkStringPtr_ctor(&node->unk08);
    node->unk10 = 0;
    hkStringPtr_op_assign(node, first);
    hkRefVariant_set(&node->unk10, text, context);
    void* parsed = hkRefVariant_getClass(&node->unk10);
    void* converted = 0;
    if (parsed != 0) {
        converted = hkClass_getName(hkRefVariant_getClass(&node->unk10));
    }
    hkStringPtr_op_assign(&node->unk08, converted);
    return node;
}
}   // namespace f4m_141748c60

// @f4 0x141748ea0
// hkRootLevelContainer::findObjectByType   hkrootlevelcontainer.cpp:32
namespace f4m_141748eb0 {
class hkClass;
class hkRootLevelContainer;
namespace hkString { int strCmp(char const *, char const *); }
class hkClass {
public:
    char const * getName() const;
};
class hkRootLevelContainer {
public:
    void * findObjectByType(char const * typeName, void const * prevObject) const;
};

uint8_t * hkRefVariant_getClass(uint8_t *);

// src: PC_PDB_2019 0x141748eb0
void * hkRootLevelContainer::findObjectByType(char const * typeName, void const * prevObject) const
{
    uint8_t *self = (uint8_t *)this;
    char * a1 = (char *)typeName;
    uint8_t * a2 = (uint8_t *)prevObject;
    int v1;
    uint8_t *v2;
    char *v3;
    int64_t v4;
    int v5;
    int64_t v6;

    v5 = 0;
    v6 = 0;
    do {
        if ((a2 == (uint8_t *)0x0) || (v5 >= *(int *)(self + 8))) break;
        v5 = v5 + 1;
        v4 = *(int64_t *)self + v6;
        v6 = v6 + 0x18;
    } while (*(uint8_t **)(v4 + 0x10) != a2);
    for (; v5 < *(int *)(self + 8); v5 = v5 + 1) {
        v6 = (int64_t)v5 * 0x18;
        v4 = *(int64_t *)self;
        v2 = hkRefVariant_getClass((uint8_t *)(v4 + 0x10 + v6));
        if (v2 != (uint8_t *)0x0) {
            v2 = hkRefVariant_getClass((uint8_t *)(v4 + 0x10 + v6));
            v3 = ((char *)(((hkClass *)(v2))->getName()));
        }
        else {
            v3 = (char *)(*(uint64_t *)(v4 + 8 + v6) & 0xfffffffffffffffe);
        }
        if (v3 != (char *)0x0) {
            v4 = *(int64_t *)self;
            v2 = hkRefVariant_getClass((uint8_t *)(v4 + 0x10 + v6));
            if (v2 != (uint8_t *)0x0) {
                v2 = hkRefVariant_getClass((uint8_t *)(v4 + 0x10 + v6));
                v3 = ((char *)(((hkClass *)(v2))->getName()));
            }
            else {
                v3 = (char *)(*(uint64_t *)(v4 + 8 + v6) & 0xfffffffffffffffe);
            }
            v1 = hkString::strCmp((char const *)(a1), (char const *)(v3));
            if (v1 == 0) {
                return (void *)(*(uint8_t **)(*(int64_t *)self + 0x10 + (int64_t)v5 * 0x18));
            }
        }
    }
    return (void *)((uint8_t *)0x0);
}
}   // namespace f4m_141748eb0

// @f4 0x141748fc0
// hkRootLevelContainer::findObjectByName   hkrootlevelcontainer.cpp:48
namespace f4m_141748fd0 {
namespace hkString { int strCmp(const char* a, const char* b); }

struct hkContainerHeapAllocator {};

template <typename T, typename A>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkStringPtr
{
    const char* getCString() const { return (const char*)((uintptr_t)m_stringAndFlag & ~(uintptr_t)1); }
    const char* m_stringAndFlag;
};

class hkRootLevelContainer
{
public:
    struct NamedVariant
    {
        hkStringPtr m_name;         // 0x00
        hkStringPtr m_className;    // 0x08
        void* m_variant;            // 0x10
    };

    void* findObjectByName(const char* objectName, const void* prevObject) const;

    hkArray<NamedVariant, hkContainerHeapAllocator> m_namedVariants;
};

// src: PC_PDB_2019 0x141748fd0
void* hkRootLevelContainer::findObjectByName(const char* objectName, const void* prevObject) const
{
    int i = 0;
    bool done = false;
    while (!done)
    {
        if (!prevObject || i >= m_namedVariants.m_size)
            done = true;
        else
        {
            const NamedVariant& nv = m_namedVariants.m_data[i];
            i++;
            if (nv.m_variant == prevObject)
                done = true;
        }
    }
    for (; i < m_namedVariants.m_size; i++)
    {
        const char* name = m_namedVariants.m_data[i].m_name.getCString();
        if (name && hkString::strCmp(objectName, name) == 0)
            return m_namedVariants.m_data[i].m_variant;
    }
    return 0;
}
}   // namespace f4m_141748fd0

// @f4 0x141749070
// `anonymous namespace'::hasRootLevelContainer   hkrootlevelcontainer.cpp:68
namespace f4m_141749080 {
extern uint64_t hkClass_getName(uint64_t);
extern uint64_t hkString_strCmp(uint64_t, uint64_t);

bool hasRootLevelContainer_f(int64_t argument1)
{
  uint64_t value1;
  int value2;

  value1 = hkClass_getName((uint64_t)(*(uint64_t *)(argument1 + 8)));
  value2 = (int)hkString_strCmp((uint64_t)(value1), (uint64_t)("hkRootLevelContainer"));
  return value2 == 0;
}
}   // namespace f4m_141749080

// @f4 0x141749290
// hkRootLevelContainer::NamedVariant::~NamedVariant
namespace f4m_1417492a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};


void hkStringPtr_dtor(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkRootLevelContainer_NamedVariant_dtor(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    hkStringPtr_dtor(&apArg1->m8);
    hkStringPtr_dtor(apArg1);
}
}   // namespace f4m_1417492a0

// @f4 0x141749300
// hkRootLevelContainer::NamedVariant::operator delete   hkrootlevelcontainer.h:47
namespace f4m_141749310 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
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
    uint32_t m_refObjLocalStore;
};

void hkRootLevelContainer_NamedVariant_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141749310

// @f4 0x141749340
// hkRefVariant::operator=   hkrefvariant.inl:29
namespace f4m_141749350 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void addReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
        }
    }

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a
};

template <class T>
class hkRefPtr
{
public:
    T* m_pntr;
};

class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
public:
    void operator=(const hkRefVariant& other);
};

// src: PC_PDB_2019 0x141749350
void hkRefVariant::operator=(const hkRefVariant& other)
{
    if (this != &other)
    {
        hkReferencedObject* newObject = other.m_pntr;
        if (newObject)
            newObject->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = newObject;
    }
}
}   // namespace f4m_141749350

// @f4 0x1417493f0
// hkRootLevelContainer::NamedVariant::`scalar deleting destructor'
namespace f4m_141749400 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};


extern int hkMemoryRouter_s_memoryRouter;
void hkStringPtr_dtor(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object* hkRootLevelContainer_NamedVariant_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    hkStringPtr_dtor(&apArg1->m8);
    hkStringPtr_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Object2* result3 = (Object2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result3->m58->vf2(apArg1, 0x18);
    }
    return apArg1;
}
}   // namespace f4m_141749400

// @f4 0x141749770
// hkRootLevelContainer::NamedVariant::getTypeName   hkrootlevelcontainer.inl:51
namespace f4m_141749780 {
void* hkRefVariant_getClass(void* arg);
void* hkClass_getName(void* arg);

struct State_141749780 {
    uint64_t unk00;
    uint64_t flags;
    uint64_t unk10;
};

void* hkRootLevelContainer_NamedVariant_getTypeName(State_141749780* state)
{
    if (hkRefVariant_getClass(&state->unk10) != 0) {
        void* result = hkRefVariant_getClass(&state->unk10);
        return hkClass_getName(result);
    }
    return (void*)(state->flags & 0xfffffffffffffffeULL);
}
}   // namespace f4m_141749780

// @f4 0x1417498f0
// hkRootLevelContainer::NamedVariant::set   hkrootlevelcontainer.inl:37
namespace f4m_141749900 {
void hkStringPtr_op_assign(void* self, void* arg);
void hkRefVariant_set(void* self, void* a, void* b);
void* hkRefVariant_getClass(void* self);
void* hkClass_getName(void* self);

struct Obj_141749900 {
    void* unk00;
    void* unk08;
    char unk10[0x10];
};

void hkRootLevelContainer_NamedVariant_set(Obj_141749900* self, void* a, void* b, void* c)
{
    hkStringPtr_op_assign(self, a);
    hkRefVariant_set(&self->unk10, b, c);
    void* result = hkRefVariant_getClass(&self->unk10);
    if (result != 0) {
        result = hkClass_getName(hkRefVariant_getClass(&self->unk10));
    }
    hkStringPtr_op_assign(&self->unk08, result);
}
}   // namespace f4m_141749900

// @f4 0x142ae17e0
// `dynamic initializer for 'register_hasRootLevelContainer''   hkrootlevelcontainer.cpp:73
namespace f4m_142ae17f0 {
extern unsigned char register_hasRootLevelContainer_f[];
void hasRootLevelContainer_f();
void hkContentPredicate_ctor(void*, int, const char*, void (*)());

void init_register_hasRootLevelContainer()
{
    hkContentPredicate_ctor(register_hasRootLevelContainer_f, 0x14, "hasRootLevelContainer", hasRootLevelContainer_f);
}
}   // namespace f4m_142ae17f0
