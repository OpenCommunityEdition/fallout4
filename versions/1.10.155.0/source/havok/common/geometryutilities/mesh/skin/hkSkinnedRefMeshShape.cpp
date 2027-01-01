#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141f63320
// hkSkinnedRefMeshShape::hkSkinnedRefMeshShape   hkskinnedrefmeshshape.cpp:20
namespace f4m_141f63330 {
struct Ref { virtual void Delete(unsigned);virtual void slot1();virtual void slot2();virtual void Release();
 union {long refs;struct {unsigned short count,flags;};};unsigned unk0c;
 void Add(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old+1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);}}
 void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}
};

extern void* DAT_142ea42e8[];extern char hkContainerHeapAllocator_s_alloc[];
struct Vector{__m128 value;};
struct Bones{short* data;int size,capacity;void Init(){data=0;size=0;capacity=0x80000000;}void hkArrayBase_append(void*,const short*,int);};struct Vectors{Vector* data;int size,capacity;void Init(){data=0;size=0;capacity=0x80000000;}};struct Name{const char* text;void hkStringPtr_ctor(const char*);};void hkArrayUtil_reserve(int*,void*,void*,int,int);
struct Object{void** vtable;unsigned refs,unk0c;Ref* skin;Bones bones;Vectors transforms;Name name;Object* hkSkinnedRefMeshShape_ctor(Ref*,const short*,const Vector*,int);};
// src: PC_PDB_2019 0x141f63330
Object* Object::hkSkinnedRefMeshShape_ctor(Ref* full,const short* boneIds,const Vector* values,int count){refs=0xffff0001;vtable=DAT_142ea42e8;if(full)full->Add();skin=full;bones.Init();transforms.Init();name.hkStringPtr_ctor(0);bones.hkArrayBase_append(hkContainerHeapAllocator_s_alloc,boneIds,count);int added=count*2;int old=transforms.size;int next=old+added;int cap=transforms.capacity&0x3fffffff;if(cap<next){int twice=cap*2;int requested=next<twice?twice:next;int status;hkArrayUtil_reserve(&status,hkContainerHeapAllocator_s_alloc,&transforms,requested,16);}transforms.size+=added;Vector* dst=transforms.data+old;if(added>0){size_t remaining=(unsigned)added;do{Vector* item=dst++;item->value=values++->value;}while(--remaining);}return this;}
}   // namespace f4m_141f63330

// @f4 0x141f63470
// hkSkinnedRefMeshShape::hkSkinnedRefMeshShape   hkskinnedrefmeshshape.cpp:38
namespace f4m_141f63480 {
struct Tag {};
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
    void* m28; // +0x28
    int m30; // +0x30
    unsigned int m34; // +0x34
    unsigned char m38; // +0x38
};


extern unsigned char DAT_142ea42e8[];
void hkStringPtr_ctor(void*, int, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* hkSkinnedRefMeshShape_ctor_2(Object* apArg1, void* apArg2, Tag)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142ea42e8;
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    (&apArg1->m10)[0] = apArg2;
    apArg1->m24 = 0x80000000;
    apArg1->m18 = 0;
    (&apArg1->m20)[0] = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    apArg1->m34 = 0x80000000;
    hkStringPtr_ctor(&apArg1->m38, 0, apArg2);
    return apArg1;
}
}   // namespace f4m_141f63480

// @f4 0x141f63500
// hkSkinnedRefMeshShape::hkSkinnedRefMeshShape   hkskinnedrefmeshshape.cpp:49
namespace f4m_141f63510 {
struct Member38
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x30];
	Member38 k38;
};
extern void* DAT_142ea42e8[];
void hkStringPtr_ctor_2(void* apThis);

Object* hkSkinnedRefMeshShape_ctor_3(Object* apThis)
{
	apThis->pVtable = DAT_142ea42e8;
	hkStringPtr_ctor_2(&apThis->k38);
	return apThis;
}
}   // namespace f4m_141f63510

// @f4 0x141f638d0
// hkSkinnedRefMeshShape::getNumSections   hkskinnedrefmeshshape.cpp:121
namespace f4m_141f638e0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkSkinnedRefMeshShape_getNumSections();
};

int BGSActionData::hkSkinnedRefMeshShape_getNumSections() {
    return 0;
}
}   // namespace f4m_141f638e0

// @f4 0x141f638e0
// hkSkinnedRefMeshShape::lockSection   hkskinnedrefmeshshape.cpp:130
namespace f4m_141f638f0 {
// Empty stub: returns immediately without touching any state.
void hkSkinnedRefMeshShape_lockSection() {
}
}   // namespace f4m_141f638f0

// @f4 0x141f638f0
// hkSkinnedRefMeshShape::unlockSection   hkskinnedrefmeshshape.cpp:140
namespace f4m_141f63900 {
// Empty stub: returns immediately without touching any state.
void hkSkinnedRefMeshShape_unlockSection() {
}
}   // namespace f4m_141f63900

// @f4 0x141f63900
// hkSkinnedRefMeshShape::getName   hkskinnedrefmeshshape.cpp:149
namespace f4m_141f63910 {
// A Havok string: a pointer to the text, with the low bit telling owned text from static text.
class hkStringPtr
{
public:
    const char* GetText() const { return (const char*)((uintptr_t)m_stringAndFlag & ~(uintptr_t)1); }

private:
    uintptr_t m_stringAndFlag;      // 0x00
};

// A shape that refers to a skinned mesh instead of owning one.
class hkSkinnedRefMeshShape
{
public:
    uintptr_t hkSkinnedRefMeshShape_getName() const;

private:
    uint8_t     Storage[0x38];      // the shape state; not touched by this getter
    hkStringPtr Name;               // 0x38
};

// src: RTTI (hkSkinnedRefMeshShape, virtual function slot 7)
uintptr_t hkSkinnedRefMeshShape::hkSkinnedRefMeshShape_getName() const
{
    return (uintptr_t)Name.GetText();
}
}   // namespace f4m_141f63910

// @f4 0x141f63910
// hkSkinnedRefMeshShape::setName   hkskinnedrefmeshshape.cpp:157
namespace f4m_141f63920 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};

void hkStringPtr_op_assign(void*);

void hkSkinnedRefMeshShape_setName(Object* apArg1)
{
    hkStringPtr_op_assign(&apArg1->m38);
}
}   // namespace f4m_141f63920

// @f4 0x141f63920
// hkSkinnedRefMeshShape::getClassType   hkskinnedrefmeshshape.cpp:165
namespace f4m_141f63930 {
extern unsigned char hkSkinnedRefMeshShapeClass[];

void* hkSkinnedRefMeshShape_getClassType()
{
    return hkSkinnedRefMeshShapeClass;
}
}   // namespace f4m_141f63930

// @f4 0x141f63930
// hkRefPtr<hkSkinnedMeshShape>::hkRefPtr<hkSkinnedMeshShape>   hkrefptr.inl:49
namespace f4m_141f63940 {
struct Target
{
    unsigned __int64 m_data;
    unsigned short m_low;
    unsigned short m_state;
};

struct RefPtr
{
    Target* m_ptr;
};

// src: PC_PDB_2019 0x141f63940
RefPtr* hkRefPtr_ctor(RefPtr* self, Target* value)
{
    RefPtr* result = self;
    if (value && value->m_state != 0)
    {
        long* counter = (long*)&value->m_low;
        unsigned long expected;
        unsigned long desired;
        do
        {
            expected = *(unsigned long*)counter;
            unsigned long mixed = (expected + 1) ^ expected;
            desired = (mixed & 0xffff) ^ expected;
        } while (_InterlockedCompareExchange(counter, (long)desired, (long)expected) != (long)expected);
        result->m_ptr = value;
        return result;
    }
    self->m_ptr = value;
    return result;
}
}   // namespace f4m_141f63940

// @f4 0x141f63980
// hkRefPtr<hkSkinnedMeshShape>::hkRefPtr<hkSkinnedMeshShape>   hkrefptr.inl:15
namespace f4m_141f63990 {
struct Obj_141f63990
{
    void* hkRefPtr_ctor_2();
};

void* Obj_141f63990::hkRefPtr_ctor_2()
{
    return this;
}
}   // namespace f4m_141f63990

// @f4 0x141f63990
// hkRefPtr<hkSkinnedMeshShape>::~hkRefPtr<hkSkinnedMeshShape>   hkrefptr.inl:61
namespace f4m_141f639a0 {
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

struct hkRefPtr_141f639a0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141f639a0();
};

hkRefPtr_141f639a0::~hkRefPtr_141f639a0() {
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
}   // namespace f4m_141f639a0

// @f4 0x141f639f0
// hkSkinnedRefMeshShape::operator new   hkskinnedrefmeshshape.h:24
namespace f4m_141f63a00 {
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

void hkSkinnedRefMeshShape_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f63a00

// @f4 0x141f63a20
// hkSkinnedRefMeshShape::operator delete   hkskinnedrefmeshshape.h:24
namespace f4m_141f63a30 {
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

void hkSkinnedRefMeshShape_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f63a30

// @f4 0x141f63a70
// hkRefPtr<hkSkinnedMeshShape>::operator=   hkrefptr.inl:109
namespace f4m_141f63a80 {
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

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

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

class Obj_141f63a80 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f63a80
template <>
void hkRefPtr<Obj_141f63a80>::operator=(Obj_141f63a80* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f63a80

// @f4 0x141f63b10
// hkSkinnedRefMeshShape::`scalar deleting destructor'
namespace f4m_141f63b20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkSkinnedRefMeshShape_dtor(void* self);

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

hkObj* target_141f63b20(hkObj* self, uint32_t flags) {
    hkSkinnedRefMeshShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f63b20
