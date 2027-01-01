#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14203af40
// Scaleform::Array<Scaleform::Waitable::HandlerStruct,2,Scaleform::ArrayConstPolicy<0,16,1> >::Array<Scaleform::Waitable::HandlerStruct,2,Scaleform::ArrayConstPolicy<0,16,1> >   sf_array.h:806
namespace f4m_14203af50 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_ArrayData_Append(Object*, void*, void*);

void* Scaleform_Array_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    Scaleform_ArrayData_Append(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace f4m_14203af50

// @f4 0x14203af90
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Waitable::HandlerStruct,Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct,2>,Scaleform::ArrayConstPolicy<0,16,1> > >::ArrayBase<Scaleform::   sf_array.h:434
namespace f4m_14203afa0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_ArrayData_Append(Object*, void*, void*);

void* Scaleform_ArrayBase_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    Scaleform_ArrayData_Append(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace f4m_14203afa0

// @f4 0x14203b000
// Scaleform::ArrayData<Scaleform::Waitable::HandlerStruct,Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct,2>,Scaleform::ArrayConstPolicy<0,16,1> >::ArrayData<Scaleform::Waitable::HandlerStruct   sf_array.h:225
namespace f4m_14203b010 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_ArrayData_Append(Object*, void*, void*);

void* Scaleform_ArrayData_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    Scaleform_ArrayData_Append(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace f4m_14203b010

// @f4 0x14203b110
// Scaleform::AcquireInterface_AcquireList::AcquireInterface_AcquireList   sf_threads.cpp:286
namespace f4m_14203b120 {
namespace Scaleform
{
	typedef size_t UPInt;

	struct AllocInfo;
	struct HeapDesc;
	class SysAllocPaged;

	// src: Scaleform 4 SDK (virtual function order)
	class MemoryHeap
	{
	public:
		class LimitHandler;

		virtual ~MemoryHeap();
		virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc);
		virtual void DestroyArena(UPInt arena);
		virtual bool ArenaIsEmpty(UPInt arena);
		virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
		virtual void SetLimitHandler(LimitHandler* handler);
		virtual void SetLimit(UPInt newLimit);
		virtual void AddRef();
		virtual void Release();
		virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
		virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
	};

	extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

	class AcquireInterface;

	class Waitable
	{
	public:
		virtual ~Waitable();
		virtual bool IsSignaled() const;
		virtual AcquireInterface* GetAcquireInterface();
	};

	class AcquireInterface_AcquireList
	{
	public:
		AcquireInterface_AcquireList(Waitable** pwaitList, unsigned waitCount);

		AcquireInterface** pList;
		AcquireInterface* StaticList[32];
	};

	// src: PC_PDB_2019 0x14203b120
	AcquireInterface_AcquireList::AcquireInterface_AcquireList(Waitable** pwaitList, unsigned waitCount)
	{
		pList = (waitCount > 32) ? (AcquireInterface**)Scaleform_Memory_pGlobalHeap->Alloc(sizeof(AcquireInterface*) * waitCount) : StaticList;
		for (unsigned i = 0; i < waitCount; i++)
			pList[i] = pwaitList[i]->GetAcquireInterface();
	}
}
}   // namespace f4m_14203b120

// @f4 0x14203b1d0
// Scaleform::Event::Event   sf_threads.cpp:529
namespace f4m_14203b1e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    unsigned char m20; // +0x20
    unsigned char m21; // +0x21
    uint8_t pad22[0x6];
    unsigned char m28; // +0x28
    uint8_t pad29[0x27];
    unsigned char m50; // +0x50
};

extern unsigned char DAT_142eae530[];
extern unsigned char DAT_142eae548[];
void Scaleform_Waitable_ctor(void*, int, unsigned char);
void Scaleform_Mutex_ctor(void*, unsigned char, int);
void Scaleform_WaitCondition_ctor(void*);

void* Scaleform_Event_ctor(Object* apArg1, unsigned char apArg2, unsigned char apArg3)
{
    Scaleform_Waitable_ctor(apArg1, apArg3, apArg3);
    apArg1->m0 = DAT_142eae530;
    apArg1->m18 = DAT_142eae548;
    Scaleform_Mutex_ctor(&apArg1->m28, 1, 0);
    Scaleform_WaitCondition_ctor(&apArg1->m50);
    apArg1->m20 = apArg2;
    apArg1->m21 = 0;
    return apArg1;
}
}   // namespace f4m_14203b1e0

// @f4 0x14203b240
// Scaleform::Waitable::HandlerArray::HandlerArray   sf_threads.h:366
namespace f4m_14203b250 {
// addr: 0x14203b250
// src: reasoned lock initialization

struct Object_14203b250 {
    volatile unsigned int state;           
    unsigned int unk04;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
};

extern "C" void Scaleform_Lock_ctor(void *data, unsigned int value);

Object_14203b250* Waitable_HandlerArray_ctor(Object_14203b250 *object) {
    object->state;
    object->state;
    object->unk08 = 0;
    object->unk10 = 0;
    (object ? object : object)->unk18 = 0;
    Scaleform_Lock_ctor(&object->unk20, 0);
    object->state = 1;
    return object;
}
}   // namespace f4m_14203b250

// @f4 0x14203b2c0
// Scaleform::Mutex::Locker::Locker   sf_threads.h:482
namespace f4m_14203b2d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_Mutex_DoLock(void*, void*);

void* Mutex_Locker_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m0 = apArg2;
    Scaleform_Mutex_DoLock(apArg2, apArg2);
    return apArg1;
}
}   // namespace f4m_14203b2d0

// @f4 0x14203b2e0
// Scaleform::Semaphore::Semaphore   sf_threads.cpp:653
namespace f4m_14203b2f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
    unsigned char m28; // +0x28
    uint8_t pad29[0x27];
    unsigned char m50; // +0x50
};

extern unsigned char DAT_142eae570[];
extern unsigned char DAT_142eae588[];
void Scaleform_Waitable_ctor(void*, int, unsigned char);
void Scaleform_Mutex_ctor(void*, unsigned char, int);
void Scaleform_WaitCondition_ctor(void*);

void* Scaleform_Semaphore_ctor(Object* apArg1, int apArg2, unsigned char apArg3)
{
    Scaleform_Waitable_ctor(apArg1, apArg3, apArg3);
    apArg1->m0 = DAT_142eae570;
    apArg1->m18 = DAT_142eae588;
    Scaleform_Mutex_ctor(&apArg1->m28, 1, 0);
    Scaleform_WaitCondition_ctor(&apArg1->m50);
    apArg1->m20 = apArg2;
    apArg1->m24 = 0;
    return apArg1;
}
}   // namespace f4m_14203b2f0

// @f4 0x14203b340
// Scaleform::SemaphoreWaitableIncrement::SemaphoreWaitableIncrement   sf_threads.cpp:881
namespace f4m_14203b350 {
struct Semaphore;

struct WaitBlock {
    volatile int refCount;
    void* p8;
    void* p10;
    void* p18;
    unsigned char lockbody[0x20];
};

struct Dispatcher {
    virtual void* f0();
    virtual void* f1();
    virtual void* f2();
    virtual void* f3();
    virtual void* f4();
    virtual void* f5();
    virtual void* f6();
    virtual void* f7();
    virtual void* f8();
    virtual void* f9();
    virtual void* alloc(int size, int flags);
};

struct SemaphoreWaitableIncrement {
    volatile void* vfptr;
    volatile int refCount;
    WaitBlock* pLock;
    void* acquireVtbl;
    Semaphore* pSemaphore;
    int Count;
};

extern unsigned char Scaleform_SemaphoreWaitableIncrement_SemaphoreWaitHandler[];
extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eae518[];
extern unsigned char DAT_142eae5b0[];
extern unsigned char DAT_142eae5d8[];
extern Dispatcher* Scaleform_Memory_pGlobalHeap;

void Scaleform_Waitable_AddWaitHandler(void*, void*, void*);
void Scaleform_Lock_ctor(void*, int);

SemaphoreWaitableIncrement* Scaleform_SemaphoreWaitableIncrement_ctor(SemaphoreWaitableIncrement* self, Semaphore* psemaphore, int count)
{
    self->vfptr = (void*)DAT_142d274a0;
    self->refCount = 1;
    self->vfptr = (void*)DAT_142eae518;

    Dispatcher* heap = Scaleform_Memory_pGlobalHeap;
    void* raw = heap->alloc(0x48, 0);
    WaitBlock* lk = (WaitBlock*)raw;
    if (raw != 0) {
        (void)lk->refCount;
        (void)lk->refCount;
        lk->p8 = 0;
        (&lk->p10)[0] = 0;
        lk->p18 = 0;
        Scaleform_Lock_ctor((void*)lk->lockbody, 0);
        lk->refCount = 1;
    } else {
        lk = (WaitBlock*)raw;
    }

    self->vfptr = (void*)DAT_142eae5b0;
    self->pLock = lk;
    self->pSemaphore = psemaphore;
    self->Count = count;
    self->acquireVtbl = (void*)DAT_142eae5d8;
    Scaleform_Waitable_AddWaitHandler((void*)psemaphore, (void*)Scaleform_SemaphoreWaitableIncrement_SemaphoreWaitHandler, (void*)self);
    return self;
}
}   // namespace f4m_14203b350

// @f4 0x14203b410
// Scaleform::Waitable::Waitable   sf_threads.cpp:32
namespace f4m_14203b420 {
struct Object;
struct Object2;
struct HandlerArray;

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual HandlerArray* vf10(int size, int param);
};

struct HandlerArray
{
    volatile uint32_t m0;
    uint8_t pad4[0x4];
    uint64_t m8;
    uint64_t m10;
    uint64_t m18;
    unsigned char m20;
};

struct Waitable
{
    void* volatile vtable;
    uint32_t volatile refCount;
    uint8_t padc[0x4];
    HandlerArray* pHandlers;
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eae518[];
extern "C" void Scaleform_Lock_ctor(void*, int);

extern "C" Waitable* Scaleform_Waitable_ctor(Waitable* p, bool enable);

Waitable* Scaleform_Waitable_ctor(Waitable* p, bool enable)
{
    p->vtable = DAT_142d274a0;
    p->refCount = 1;
    p->vtable = DAT_142eae518;
    if (enable)
    {
        HandlerArray* handlers = Scaleform_Memory_pGlobalHeap->vf10(0x48, 0);
        if (handlers)
        {
            handlers->m0;
            handlers->m0;
            handlers->m8 = 0;
            handlers->m10 = 0;
            handlers->m18 = 0;
            Scaleform_Lock_ctor(&handlers->m20, 0);
            handlers->m0 = 1;
            p->pHandlers = handlers;
            return p;
        }
        p->pHandlers = 0;
        return p;
    }
    p->pHandlers = 0;
    return p;
}
}   // namespace f4m_14203b420

// @f4 0x14203b550
// Scaleform::Ptr<Scaleform::Waitable::HandlerArray>::~Ptr<Scaleform::Waitable::HandlerArray>   sf_refcount.h:422
namespace f4m_14203b560 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};


extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_Lock_dtor(void*);

void Scaleform_Ptr_dtor(Object* apArg1)
{
    void* value4 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m0) == 0 && value != 0)
        {
            Scaleform_Lock_dtor(&value->m20);
            if (value->m8 != 0)
            {
                Scaleform_Memory_pGlobalHeap->vf12(value->m8);
            }
            Scaleform_Memory_pGlobalHeap->vf12(value);
            return;
        }
        value4 = value;
    }
}
}   // namespace f4m_14203b560

// @f4 0x14203b5e0
// Scaleform::Waitable::CallableHandlers::~CallableHandlers
namespace f4m_14203b5f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};


extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_Lock_dtor(void*);

void Waitable_CallableHandlers_dtor(Object* apArg1)
{
    void* value4 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m0) == 0 && value != 0)
        {
            Scaleform_Lock_dtor(&value->m20);
            if (value->m8 != 0)
            {
                Scaleform_Memory_pGlobalHeap->vf12(value->m8);
            }
            Scaleform_Memory_pGlobalHeap->vf12(value);
            return;
        }
        value4 = value;
    }
}
}   // namespace f4m_14203b5f0

// @f4 0x14203b640
// Scaleform::Event::~Event   sf_threads.cpp:536
namespace f4m_14203b650 {
struct Holder_14203f030;

extern uint8_t DAT_142eae530;
extern uint8_t DAT_142eae548;
extern void* DAT_142c54d40;
void Scaleform_WaitCondition_dtor(Holder_14203f030*);
void Scaleform_Mutex_dtor(void* p);
void Scaleform_Waitable_dtor(void* p);

struct Object_14203b650 {
    uint8_t unk00[0x18];   
    void* vtable18;        
    uint8_t unk20[0x08];   
    uint8_t unk28[0x28];   
};

void Scaleform_Event_dtor(Object_14203b650* obj)
{
    uint8_t* base = (uint8_t*)obj;
    *(void**)(base + 0x00) = &DAT_142eae530;
    *(void**)(base + 0x18) = &DAT_142eae548;
    Scaleform_WaitCondition_dtor(reinterpret_cast<Holder_14203f030*>(base + 0x50));
    Scaleform_Mutex_dtor(base + 0x28);
    *(void**)(base + 0x18) = reinterpret_cast<uint8_t*>(&DAT_142c54d40);
    Scaleform_Waitable_dtor(obj);
}
}   // namespace f4m_14203b650

// @f4 0x14203b690
// Scaleform::Waitable::HandlerArray::~HandlerArray
namespace f4m_14203b6a0 {
struct Object_14203b6a0
{
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Manager_14203b6a0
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
    virtual void unk60(void* ptr);
};

extern Manager_14203b6a0* Scaleform_Memory_pGlobalHeap;

void Scaleform_Lock_dtor(void* ptr);

void Waitable_HandlerArray_dtor(Object_14203b6a0* object)
{
    Scaleform_Lock_dtor((char*)object + 0x20);

    void* ptr = object->unk08;
    if (ptr != 0)
        Scaleform_Memory_pGlobalHeap->unk60(ptr);
}
}   // namespace f4m_14203b6a0

// @f4 0x14203b6e0
// Scaleform::Semaphore::~Semaphore   sf_threads.cpp:660
namespace f4m_14203b6f0 {
struct Holder_14203f030;

extern uint8_t DAT_142eae570;
extern uint8_t DAT_142eae588;
extern void* DAT_142c54d40;
void Scaleform_WaitCondition_dtor(Holder_14203f030*);
void Scaleform_Mutex_dtor(void* p);
void Scaleform_Waitable_dtor(void* p);

struct Object_14203b6f0 {
    uint8_t unk00[0x18];   
    void* vtable18;        
    uint8_t unk20[0x08];   
    uint8_t unk28[0x28];   
};

void Scaleform_Semaphore_dtor(Object_14203b6f0* obj)
{
    uint8_t* base = (uint8_t*)obj;
    *(void**)(base + 0x00) = &DAT_142eae570;
    *(void**)(base + 0x18) = &DAT_142eae588;
    Scaleform_WaitCondition_dtor(reinterpret_cast<Holder_14203f030*>(base + 0x50));
    Scaleform_Mutex_dtor(base + 0x28);
    *(void**)(base + 0x18) = reinterpret_cast<uint8_t*>(&DAT_142c54d40);
    Scaleform_Waitable_dtor(obj);
}
}   // namespace f4m_14203b6f0

// @f4 0x14203b730
// Scaleform::SemaphoreWaitableIncrement::~SemaphoreWaitableIncrement   sf_threads.cpp:888
namespace f4m_14203b740 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
};

extern unsigned char DAT_142c54d40[];
extern unsigned char DAT_142eae5b0[];
extern unsigned char DAT_142eae5d8[];
void Scaleform_Waitable_dtor(void*);
void Scaleform_Waitable_RemoveWaitHandler(void*, void (*)(), void*);
void Scaleform_SemaphoreWaitableIncrement_SemaphoreWaitHandler_2();

void Scaleform_SemaphoreWaitableIncrement_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142eae5b0;
    apArg1->m18 = DAT_142eae5d8;
    Scaleform_Waitable_RemoveWaitHandler(apArg1->m20, Scaleform_SemaphoreWaitableIncrement_SemaphoreWaitHandler_2, apArg1);
    apArg1->m18 = DAT_142c54d40;
    Scaleform_Waitable_dtor(apArg1);
}
}   // namespace f4m_14203b740

// @f4 0x14203b780
// Scaleform::Waitable::~Waitable   sf_threads.cpp:41
namespace f4m_14203b790 {
extern "C" const unsigned char DAT_142eae518[];
extern "C" unsigned __int64 Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_Lock_dtor(void* lock);
extern "C" void Scaleform_RefCountImplCore_dtor(void* obj);

struct HandlerArray
{
    long refCount;
    unsigned int pad04;
    void* handlers;
    unsigned __int64 pad10;
    unsigned __int64 pad18;
    unsigned char lock[0x20];
};

struct MemoryHeap
{
    void** vtable;
};

namespace Scaleform
{
    class Waitable
    {
    public:
        virtual ~Waitable();

    private:
        unsigned __int64 refCountBase; // src: PDB 1.10.155 (RefCountBase<Waitable,2>)
        HandlerArray* handlers; // src: PDB 1.10.155
    };
}

// src: PC_PDB_2019 0x14203b790
Scaleform::Waitable::~Waitable()
{
    HandlerArray* handlersToRelease = handlers;
    *(const void**)this = DAT_142eae518;
    if (handlersToRelease && _InterlockedDecrement(&handlersToRelease->refCount) == 0)
    {
        if ((unsigned __int64)handlersToRelease > 0)
        {
            Scaleform_Lock_dtor(&handlersToRelease->lock);
            if (handlersToRelease->handlers)
            {
                MemoryHeap* heap = (MemoryHeap*)Scaleform_Memory_pGlobalHeap;
                ((void (__fastcall*)(MemoryHeap*, void*))heap->vtable[0x60 / 8])(heap, handlersToRelease->handlers);
            }
            MemoryHeap* heap = (MemoryHeap*)Scaleform_Memory_pGlobalHeap;
            ((void (__fastcall*)(MemoryHeap*, void*))heap->vtable[0x60 / 8])(heap, handlersToRelease);
        }
    }
    Scaleform_RefCountImplCore_dtor(this);
}
}   // namespace f4m_14203b790

// @f4 0x14203bbc0
// Scaleform::RefCountBase<Scaleform::Waitable,2>::`scalar deleting destructor'
namespace f4m_14203bbd0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14203bbd0

// @f4 0x14203bc00
// Scaleform::AcquireInterface::`scalar deleting destructor'
namespace f4m_14203bc10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c54d40[];
void op_delete(Object*, unsigned char);

void* Scaleform_AcquireInterface_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142c54d40;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14203bc10

// @f4 0x14203bc30
// Scaleform::DefaultAcquireInterface::`scalar deleting destructor'
namespace f4m_14203bc40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c54d40[];
void op_delete(Object*, unsigned char);

void* Scaleform_DefaultAcquireInterface_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142c54d40;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14203bc40

// @f4 0x14203bc60
// Scaleform::Event::`scalar deleting destructor'
namespace f4m_14203bc70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    unsigned char m28; // +0x28
    uint8_t pad29[0x27];
    unsigned char m50; // +0x50
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142c54d40[];
extern unsigned char DAT_142eae530[];
extern unsigned char DAT_142eae548[];
void* Scaleform_Waitable_dtor(void*);
void* Scaleform_Mutex_dtor(void*);
void* Scaleform_WaitCondition_dtor(void*, int);

void* Scaleform_Event_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eae530;
    apArg1->m18 = DAT_142eae548;
    Scaleform_WaitCondition_dtor(&apArg1->m50, apArg2);
    Scaleform_Mutex_dtor(&apArg1->m28);
    apArg1->m18 = DAT_142c54d40;
    Scaleform_Waitable_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14203bc70

// @f4 0x14203bcd0
// Scaleform::Waitable::HandlerArray::`scalar deleting destructor'
namespace f4m_14203bce0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    unsigned char m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_Lock_dtor(void*, int);

void* Waitable_HandlerArray_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    Scaleform_Lock_dtor(&apArg1->m20, apArg2);
    if (apArg1->m8 != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1->m8);
    }
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14203bce0

// @f4 0x14203bd30
// Scaleform::RefCountImplCore::`scalar deleting destructor'
namespace f4m_14203bd40 {
void op_delete(void*);
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountImplCore_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14203bd40

// @f4 0x14203bd60
// Scaleform::Semaphore::`scalar deleting destructor'
namespace f4m_14203bd70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    unsigned char m28; // +0x28
    uint8_t pad29[0x27];
    unsigned char m50; // +0x50
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142c54d40[];
extern unsigned char DAT_142eae570[];
extern unsigned char DAT_142eae588[];
void Scaleform_Waitable_dtor(void*);
void Scaleform_Mutex_dtor(void*);
void Scaleform_WaitCondition_dtor(void*, int);

void* Scaleform_Semaphore_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eae570;
    apArg1->m18 = DAT_142eae588;
    Scaleform_WaitCondition_dtor(&apArg1->m50, apArg2);
    Scaleform_Mutex_dtor(&apArg1->m28);
    apArg1->m18 = DAT_142c54d40;
    Scaleform_Waitable_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14203bd70

// @f4 0x14203bdd0
// Scaleform::SemaphoreWaitableIncrement::`scalar deleting destructor'
namespace f4m_14203bde0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142c54d40[];
extern unsigned char DAT_142eae5b0[];
extern unsigned char DAT_142eae5d8[];
void Scaleform_Waitable_dtor(void*);
void Scaleform_Waitable_RemoveWaitHandler(void*, void (*)(), void*);
void Scaleform_SemaphoreWaitableIncrement_SemaphoreWaitHandler_2();

void* Scaleform_SemaphoreWaitableIncrement_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eae5b0;
    apArg1->m18 = DAT_142eae5d8;
    Scaleform_Waitable_RemoveWaitHandler(apArg1->m20, Scaleform_SemaphoreWaitableIncrement_SemaphoreWaitHandler_2, apArg1);
    apArg1->m18 = DAT_142c54d40;
    Scaleform_Waitable_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14203bde0

// @f4 0x14203be40
// Scaleform::Waitable::`scalar deleting destructor'
namespace f4m_14203be50 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_Waitable_dtor(void*, int);

void* Scaleform_Waitable_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_Waitable_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14203be50

// @f4 0x14203c630
// Scaleform::AcquireInterface_TryAcquireAll   sf_threads.cpp:341
namespace f4m_14203c640 {
namespace Scaleform {

class AcquireInterface
{
public:
    virtual ~AcquireInterface();
    virtual void Slot1();
    virtual bool CanAcquire();      // 0x10
    virtual void Acquire();         // 0x18
    virtual void CancelAcquire();   // 0x20
};

// src: PC_PDB_2019 0x14203c640
bool AcquireInterface_TryAcquireAll(AcquireInterface** pacquireList, unsigned int waitCount)
{
    unsigned int i = 0;
    for (; i < waitCount; i++)
    {
        if (!pacquireList[i]->CanAcquire())
            break;
    }
    if (i == waitCount)
    {
        for (i = 0; i < waitCount; i++)
            pacquireList[i]->Acquire();
        return true;
    }
    while (i > 0)
    {
        i--;
        pacquireList[i]->CancelAcquire();
    }
    return false;
}

}
}   // namespace f4m_14203c640

// @f4 0x14203c6e0
// Scaleform::AcquireInterface_TryAcquireOne   sf_threads.cpp:444
namespace f4m_14203c6f0 {
// src: PC_PDB_2019 0x14203c6f0
// Attempts to acquire the first ready Waitable in pwaitList and returns its index, or -1 if none.

namespace Scaleform
{
    class AcquireInterface
    {
    public:
        virtual ~AcquireInterface();
        virtual void OnReserved();
        virtual bool CanAcquire();
        virtual bool TryAcquire();
    };

    class Waitable
    {
    public:
        virtual ~Waitable();
        virtual void OnReserved();
        virtual AcquireInterface* GetAcquireInterface();
    };

    int AcquireInterface_TryAcquireOne(Waitable** pwaitList, unsigned int waitCount)
    {
        for (unsigned int i = 0; i < waitCount; ++i)
        {
            AcquireInterface* pi = pwaitList[i]->GetAcquireInterface();
            if (pi->CanAcquire())
            {
                pi->TryAcquire();
                return static_cast<int>(i);
            }
        }
        return -1;
    }
}
}   // namespace f4m_14203c6f0

// @f4 0x14203d0a0
// Scaleform::AcquireInterface_AcquireDesc::AddHandlers   sf_threads.cpp:305
namespace f4m_14203d0b0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Threads.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14203d0b0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class C>
class AtomicOps
{
};
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
public:
    typedef void (*WaitHandler)(void* pdata);
protected:
    class   HandlerStruct
    {
    };
public:
     bool          AddWaitHandler(WaitHandler handler, void*  pdata);
     bool          RemoveWaitHandler(WaitHandler handler, void*  pdata);
};
class Event : public Waitable, public AcquireInterface
{
};
}
namespace Scaleform {
struct AcquireInterface_AcquireDesc
{
    Waitable**              pWaitList;
    unsigned                WaitCount;
    bool    AddHandlers(Waitable::WaitHandler handler);
};
bool    AcquireInterface_AcquireDesc::AddHandlers(Waitable::WaitHandler handler)
{
    for(unsigned i=0; i<WaitCount; i++)
    {
        if (!pWaitList[i]->AddWaitHandler(handler, this))
        {
            while(i > 0)
                pWaitList[--i]->RemoveWaitHandler(handler, this);
            return 0;
        }
    }
    return 1;
}
}
}   // namespace f4m_14203d0b0

// @f4 0x14203d150
// Scaleform::SemaphoreWaitableIncrement::AddRef   sf_threads.cpp:868
namespace f4m_14203d160 {
// Empty stub: returns immediately without touching any state.
void Scaleform_SemaphoreWaitableIncrement_AddRef() {
}
}   // namespace f4m_14203d160

// @f4 0x14203d220
// Scaleform::AllocatorBaseGH<2>::Alloc   sf_allocator.h:242
namespace f4m_14203d230 {
// src: PC_PDB_2019 0x14203d230
// Scaleform::AllocatorBaseGH<2>::Alloc
// Routes the allocation through the global allocator with this class's flag value.

namespace Scaleform
{

// The allocator interface the flag value is handed to.
class Allocator
{
public:
	virtual void* s0();
	virtual void* s1();
	virtual void* s2();
	virtual void* s3();
	virtual void* s4();
	virtual void* s5();
	virtual void* s6();
	virtual void* s7();
	virtual void* s8();
	virtual void* s9();
	virtual void* Alloc(unsigned __int64 size, int* pFlags, unsigned int line);   // 0x50
};

// The global allocator instance.
extern Allocator* Scaleform_Memory_pGlobalHeap;

template <unsigned int N>
class AllocatorBaseGH
{
public:
	static void* Alloc(void const* p, unsigned __int64 size, char const* file, unsigned int line);
};

template <unsigned int N>
void* AllocatorBaseGH<N>::Alloc(void const* p, unsigned __int64 size, char const* file, unsigned int line)
{
	int flags = N;
	return Scaleform_Memory_pGlobalHeap->Alloc(size, &flags, line);
}

}   // namespace Scaleform

template void* Scaleform::AllocatorBaseGH<2>::Alloc(void const* p, unsigned __int64 size, char const* file, unsigned int line);
}   // namespace f4m_14203d230

// @f4 0x14203d270
// Scaleform::ArrayData<Scaleform::Waitable::HandlerStruct,Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct,2>,Scaleform::ArrayConstPolicy<0,16,1> >::Append   sf_array.h:256
namespace f4m_14203d280 {
namespace Scaleform {

template<class T, int N> struct AllocatorGH {};

template <int MinCap, int Gran, int NoShrink>
struct ArrayConstPolicy
{
    uint64_t Capacity;
    uint64_t GetMinCapacity() const { return MinCap; }
    uint64_t GetCapacity() const { return Capacity; }
};

class Waitable
{
public:
    class HandlerStruct
    {
    public:
        void* Handler;
        void* pUserData;
        static void* operator new(size_t, void* p) { return p; }
        static void operator delete(void*, void*) {}
    };
};

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity);
    T* Data;
    uint64_t Size;
    P Policy;
};

template<class T, class A, class P>
struct ArrayData : ArrayDataBase<T, A, P>
{
    typedef ArrayDataBase<T, A, P> Base;

    void Append(const T* const other, uint64_t count);
};

// src: PC_PDB_2019 0x14203d280
template <>
void ArrayData<Waitable::HandlerStruct, AllocatorGH<Waitable::HandlerStruct, 2>, ArrayConstPolicy<0, 16, 1> >::Append(const Waitable::HandlerStruct* const other, uint64_t count)
{
    if (count == 0)
        return;
    uint64_t oldSize = Size;
    uint64_t newSize = oldSize + count;
    if (newSize < oldSize)
    {
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(this, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(this, newSize + (newSize >> 2));
    }
    Size = newSize;
    Waitable::HandlerStruct* p = Data + oldSize;
    const Waitable::HandlerStruct* src = other;
    for (uint64_t i = 0; i < count; ++i, ++src, ++p)
        new (p) Waitable::HandlerStruct(*src);
}

}
}   // namespace f4m_14203d280

// @f4 0x14203d3f0
// Scaleform::Waitable::CallWaitHandlers   sf_threads.cpp:120
namespace f4m_14203d400 {
struct Object_14203d400 {
    char pad00[0x10];
    void* pTarget;
};

void Waitable_HandlerArray_CallWaitHandlers(void* target);

void Scaleform_Waitable_CallWaitHandlers(Object_14203d400* object)
{
    void* target = object->pTarget;
    if (target != 0)
        Waitable_HandlerArray_CallWaitHandlers(target);
}
}   // namespace f4m_14203d400

// @f4 0x14203d400
// Scaleform::AcquireInterface::CanAcquire   sf_threads.cpp:232
namespace f4m_14203d410 {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_AcquireInterface_CanAcquire()
{
    return true;
}
}   // namespace f4m_14203d410

// @f4 0x14203d410
// Scaleform::Event::CanAcquire   sf_threads.cpp:625
namespace f4m_14203d420 {
typedef void (*Callback1V)(uint64_t);

void Scaleform_Event_CanAcquire(int64_t argument1)
{
                     ((Callback1V)(*(uint64_t *)(*(int64_t *)(argument1 + -0x18) + 8)))((uint64_t)(argument1 + -0x18));
  return;
}
}   // namespace f4m_14203d420

// @f4 0x14203d420
// Scaleform::Semaphore::CanAcquire   sf_threads.cpp:824
namespace f4m_14203d430 {
namespace Scaleform
{

class Semaphore
{
public:
    virtual bool CanAcquire();

private:
    int m_iMax;             // +0x08
    volatile int m_iValue;  // +0x0C
};

bool Semaphore::CanAcquire()
{
    if (m_iMax - m_iValue > 0)
        return true;

    return false;
}

}  // namespace Scaleform
}   // namespace f4m_14203d430

// @f4 0x14203d430
// Scaleform::SemaphoreWaitableIncrement::CanAcquire   sf_threads.cpp:894
namespace f4m_14203d440 {
namespace Scaleform {

class Semaphore
{
public:
    char pad[0x20];
    int MaxValue;
    volatile int Value;
    int GetAvailable() const { return MaxValue - Value; }
};

class AcquireInterface
{
public:
    virtual bool CanAcquire() = 0;
};

class SemaphoreWaitableIncrement : public AcquireInterface
{
public:
    virtual bool CanAcquire();
    Semaphore* pSemaphore;
    int Count;
};

// src: PC_PDB_2019 0x14203d440
bool SemaphoreWaitableIncrement::CanAcquire()
{
    if (!pSemaphore) return false;
    return pSemaphore->GetAvailable() >= Count;
}

}
}   // namespace f4m_14203d440

// @f4 0x14203d460
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Waitable::HandlerStruct,Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct,2>,Scaleform::ArrayConstPolicy<0,16,1> > >::Clear   sf_array.h:457
namespace f4m_14203d470 {
// Resizes an ArrayData to the given number of elements.
void Scaleform_ArrayData_Resize(void* arrayData, size_t count);

// Empties the array by resizing its data to zero elements.
void Scaleform_ArrayBase_Clear(void* self)
{
    Scaleform_ArrayData_Resize(self, 0);
}
}   // namespace f4m_14203d470

// @f4 0x14203d470
// Scaleform::ConstructorMov<Scaleform::Waitable::HandlerStruct>::Construct   sf_allocator.h:321
namespace f4m_14203d480 {
void Scaleform_ConstructorMov_Construct(uint64_t* object)
{
    if (object != nullptr)
    {
        object[0] = 0;
        object[1] = 0;
    }
}
}   // namespace f4m_14203d480

// @f4 0x14203d480
// Scaleform::ConstructorMov<Scaleform::Waitable::HandlerStruct>::Construct   sf_allocator.h:326
namespace f4m_14203d490 {
void Scaleform_ConstructorMov_Construct_2(uint64_t *argument1,uint64_t *argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    *argument1 = *argument2;
    argument1[1] = argument2[1];
  }
  return;
}
}   // namespace f4m_14203d490

// @f4 0x14203d4a0
// Scaleform::ConstructorMov<Scaleform::Waitable::HandlerStruct>::ConstructArray   sf_allocator.h:338
namespace f4m_14203d4b0 {
void Scaleform_ConstructorMov_ConstructArray(uint64_t *argument1,int64_t argument2)
{
  for (; argument2 != 0; argument2 = argument2 + -1) {
    if (argument1 != (uint64_t *)0x0) {
      *argument1 = 0;
      argument1[1] = 0;
    }
    argument1 = argument1 + 2;
  }
  return;
}
}   // namespace f4m_14203d4b0

// @f4 0x14203d4c0
// Scaleform::ConstructorMov<Scaleform::Waitable::HandlerStruct>::ConstructArray   sf_allocator.h:352
namespace f4m_14203d4d0 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template<class T>
    struct ConstructorMov
    {
        // src: PC_PDB_2019 0x14203d4d0
        static void ConstructArray(void* p, UPInt count, const T* psource)
        {
            T* pdata = (T*)p;
            for (UPInt i = 0; i < count; ++i)
                Construct<T>(pdata + i, psource[i]);
        }
    };

    class Waitable
    {
    public:
        typedef void (*WaitHandler)(void* pdata);

        class HandlerStruct
        {
        public:
            WaitHandler Handler;
            void*       pUserData;
        };
    };

    template struct ConstructorMov<Waitable::HandlerStruct>;
}
}   // namespace f4m_14203d4d0

// @f4 0x14203d4f0
// Scaleform::ConstructorMov<Scaleform::Waitable::HandlerStruct>::CopyArrayForward   sf_allocator.h:372
namespace f4m_14203d500 {
void memmove_f(void* dest, const void* src, size_t count);

void Scaleform_ConstructorMov_CopyArrayForward(void* dest, const void* src, size_t count)
{
    memmove_f(dest, src, count << 4);
}
}   // namespace f4m_14203d500

// @f4 0x14203d500
// Scaleform::Semaphore::CreateWaitableIncrement   sf_threads.cpp:927
namespace f4m_14203d510 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(int, int);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void* Scaleform_SemaphoreWaitableIncrement_ctor(void*, void*, int);

void* Scaleform_Semaphore_CreateWaitableIncrement(void* apArg1, int apArg2)
{
    void* result = Scaleform_Memory_pGlobalHeap->vf10(0 + 0x30, 0);
    if (result != 0)
    {
        return Scaleform_SemaphoreWaitableIncrement_ctor(result, apArg1, apArg2);
    }
    return result;
}
}   // namespace f4m_14203d510

// @f4 0x14203d5b0
// Scaleform::Event::GetAcquireInterface   sf_threads.cpp:619
namespace f4m_14203d5c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};


void* Scaleform_Event_GetAcquireInterface(Object* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m18;
    }
    return 0;
}
}   // namespace f4m_14203d5c0

// @f4 0x14203d5c0
// Scaleform::Semaphore::GetAcquireInterface   sf_threads.cpp:837
namespace f4m_14203d5d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};


void* Scaleform_Semaphore_GetAcquireInterface(Object* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m18;
    }
    return 0;
}
}   // namespace f4m_14203d5d0

// @f4 0x14203d5d0
// Scaleform::SemaphoreWaitableIncrement::GetAcquireInterface   sf_threads.cpp:919
namespace f4m_14203d5e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};


void* Scaleform_SemaphoreWaitableIncrement_GetAcquireInterface(Object* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m18;
    }
    return 0;
}
}   // namespace f4m_14203d5e0

// @f4 0x14203d5e0
// Scaleform::Waitable::GetAcquireInterface   sf_threads.cpp:215
namespace f4m_14203d5f0 {
extern int DAT_146577488;
extern unsigned char DAT_142eae4e8[];
extern void* di_f;
void atexit_f(void (*)());
void GetDefaultAcquireInterface_2_destroy_di();

void* Scaleform_Waitable_GetAcquireInterface()
{
    if ((DAT_146577488 & 1) == 0)
    {
        DAT_146577488 = DAT_146577488 | 1;
        di_f = DAT_142eae4e8;
        atexit_f(GetDefaultAcquireInterface_2_destroy_di);
    }
    return &di_f;
}
}   // namespace f4m_14203d5f0

// @f4 0x14203d630
// Scaleform::Waitable::GetCallableHandlers   sf_threads.h:408
namespace f4m_14203d640 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};


extern Object5* Scaleform_Memory_pGlobalHeap;
void Scaleform_Lock_dtor(void*, Object3*);

void Scaleform_Waitable_GetCallableHandlers(Object* apArg1, Object3* apArg2)
{
    void* value8 = apArg1->m10;
    if (apArg1->m10 != 0)
    {
        void* value = apArg1->m10;
        _InterlockedExchangeAdd((long*)&apArg1->m10->m0, 1);
        void* value7 = apArg2->m0;
        if (apArg2->m0 != 0)
        {
            Object4* value3 = apArg2->m0;
            if (_InterlockedDecrement((long*)&apArg2->m0->m0) == 0 && value3 != 0)
            {
                Scaleform_Lock_dtor(&value3->m20, apArg2);
                if (value3->m8 != 0)
                {
                    Scaleform_Memory_pGlobalHeap->vf12(value3->m8);
                }
                Scaleform_Memory_pGlobalHeap->vf12(value3);
            }
            value7 = value3;
        }
        apArg2->m0 = (Object4*)value;
        value8 = value;
    }
}
}   // namespace f4m_14203d640

// @f4 0x14203d6d0
// Scaleform::DefaultAcquireInterface::GetDefaultAcquireInterface   sf_threads.cpp:225
namespace f4m_14203d6e0 {
extern int DAT_146577488;
extern unsigned char DAT_142eae4e8[];
extern void* di_f;
void atexit_f(void (*)());
void GetDefaultAcquireInterface_2_destroy_di();

void* Scaleform_DefaultAcquireInterface_GetDefaultAcquireInterface()
{
    if ((DAT_146577488 & 1) == 0)
    {
        DAT_146577488 = DAT_146577488 | 1;
        di_f = DAT_142eae4e8;
        atexit_f(GetDefaultAcquireInterface_2_destroy_di);
    }
    return &di_f;
}
}   // namespace f4m_14203d6e0

// @f4 0x14203d770
// Scaleform::Event::IsSignaled   sf_threads.cpp:613
namespace f4m_14203d780 {
namespace Scaleform {
class Event {
public:
    virtual bool IsSignaled() const;
};
}

bool Scaleform::Event::IsSignaled() const
{
    return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(this) + 0x20);
}
}   // namespace f4m_14203d780

// @f4 0x14203d780
// Scaleform::Semaphore::IsSignaled   sf_threads.cpp:835
namespace f4m_14203d790 {
// src: PC_PDB_2019 0x14203d790

namespace Scaleform
{
class Semaphore
{
public:
    virtual bool IsSignaled() const;

private:
    // The queue header is not described by the shared headers; the counters the
    // state is derived from sit behind it. They are read by other threads.
    unsigned char m_queueHeader[0x18];
    volatile int m_count;
    volatile int m_limit;
};
}

bool Scaleform::Semaphore::IsSignaled() const
{
    return m_count - m_limit > 0;
}
}   // namespace f4m_14203d790

// @f4 0x14203d790
// Scaleform::SemaphoreWaitableIncrement::IsSignaled   sf_threads.cpp:916
namespace f4m_14203d7a0 {
namespace Scaleform
{

// Stand-ins for the Scaleform::Kernel types that are not in the shared headers
// (Q5 debt).  The sizes follow the 2019-10-20 symbols: Waitable occupies 24
// bytes and AcquireInterface 8, so the derived fields land at 0x20 and 0x28.
class AcquireInterface
{
public:
    virtual ~AcquireInterface();
};

class Waitable
{
public:
    virtual ~Waitable();

    // Returns 1 if the object is currently signaled.
    virtual bool IsSignaled() const;

protected:
    void* pHandlers;      // HandlerArray*, only allocated for multi-wait objects
    int   aiWaitState[2]; // wait bookkeeping the symbols do not name
};

class Semaphore : public Waitable, public AcquireInterface
{
protected:
    int MaxValue;
    volatile int Value;
    // the value mutex and wait condition follow, not read here

public:
    int GetMaxValue() const;
    int GetValue() const;
    int GetAvailable() const { return MaxValue - Value; }
};

// Waitable increment semaphore acquire interface: can be used to acquire
// multiple values of a semaphore at the same time.
class SemaphoreWaitableIncrement : public Waitable, public AcquireInterface
{
    Semaphore* pSemaphore;
    int Count;

public:
    // Acquire interface implementation
    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();

    // Waitable implementation
    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();
};

// src: PC_PDB_2019 0x14203d7a0
bool SemaphoreWaitableIncrement::IsSignaled() const
{
    if (!pSemaphore) {
        return 0;
    }

    return pSemaphore->GetAvailable() >= Count;
}

}
}   // namespace f4m_14203d7a0

// @f4 0x14203d7c0
// Scaleform::Waitable::IsSignaled   sf_threads.cpp:209
namespace f4m_14203d7d0 {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Waitable_IsSignaled()
{
    return true;
}
}   // namespace f4m_14203d7d0

// @f4 0x14203d7d0
// Scaleform::ArrayConstPolicy<0,16,1>::NeverShrinking   sf_array.h:66
namespace f4m_14203d7e0 {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ArrayConstPolicy_NeverShrinking()
{
    return true;
}
}   // namespace f4m_14203d7e0

// @f4 0x14203d9a0
// Scaleform::ArrayData<Scaleform::Waitable::HandlerStruct,Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct,2>,Scaleform::ArrayConstPolicy<0,16,1> >::PushBack   sf_array.h:242
namespace f4m_14203d9b0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

class function;

namespace Scaleform {
class Waitable
{
public:
    class HandlerStruct
    {
    public:
        function* Handler;
        void* pUserData;
    };
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14203d9b0
template <>
void ArrayData<Scaleform::Waitable::HandlerStruct, AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, ArrayConstPolicy<0, 16, true>>::PushBack(Scaleform::Waitable::HandlerStruct const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace f4m_14203d9b0

// @f4 0x14203da60
// Scaleform::Waitable::HandlerArray::Release   sf_threads.cpp:89
namespace f4m_14203da70 {
struct Manager_14203f030;

extern Manager_14203f030* Scaleform_Memory_pGlobalHeap;

void Scaleform_Lock_dtor(void* object);

struct Recycler_14203da70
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

struct CountedObject_14203da70
{
    long refCount;
    void* next;
};

void Waitable_HandlerArray_Release(CountedObject_14203da70* object)
{
    if (_InterlockedDecrement(&object->refCount) != 0 || object == 0)
        return;

    Scaleform_Lock_dtor((uint8_t*)object + 0x20);

    void* next = object->next;
    if (next != 0)
    {
        Recycler_14203da70* recycler = (Recycler_14203da70*)Scaleform_Memory_pGlobalHeap;
        recycler->unk60(next);
    }

    Recycler_14203da70* recycler = (Recycler_14203da70*)Scaleform_Memory_pGlobalHeap;
    recycler->unk60(object);
}
}   // namespace f4m_14203da70

// @f4 0x14203dab0
// Scaleform::SemaphoreWaitableIncrement::Release   sf_threads.cpp:869
namespace f4m_14203dac0 {
// Empty stub: returns immediately without touching any state.
void Scaleform_SemaphoreWaitableIncrement_Release() {
}
}   // namespace f4m_14203dac0

// @f4 0x14203dba0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Waitable::HandlerStruct,Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct,2>,Scaleform::ArrayConstPolicy<0,16,1> > >::RemoveAt   sf_array.h:578
namespace f4m_14203dbb0 {
namespace Scaleform {
namespace Waitable {
struct HandlerStruct_03dbb0 {
    uint8_t data[16];
};
}

template <class T, int N>
struct AllocatorGH_03dbb0 {
};

template <uint32_t A, uint32_t B, bool C>
struct ArrayConstPolicy_03dbb0 {
};

template <class T, class A, class P>
struct ArrayData_03dbb0 {
    T* data;
    uint64_t size;
};

template <class D>
struct ArrayBase {
    D Data;

    void RemoveAt(unsigned __int64 index);
};
}

void Scaleform_ArrayData_Resize(Scaleform::ArrayData_03dbb0<Scaleform::Waitable::HandlerStruct_03dbb0, Scaleform::AllocatorGH_03dbb0<Scaleform::Waitable::HandlerStruct_03dbb0, 2>, Scaleform::ArrayConstPolicy_03dbb0<0, 16, true> >* data, uint64_t count);
void memmove_f(void* dest, const void* src, size_t count);

// src: PC_PDB_2019 0x14203dbb0
void Scaleform::ArrayBase<Scaleform::ArrayData_03dbb0<Scaleform::Waitable::HandlerStruct_03dbb0, Scaleform::AllocatorGH_03dbb0<Scaleform::Waitable::HandlerStruct_03dbb0, 2>, Scaleform::ArrayConstPolicy_03dbb0<0, 16, true> > >::RemoveAt(unsigned __int64 index)
{
    uint64_t remaining = Data.size;
    if (remaining == 1) {
        Scaleform_ArrayData_Resize(&Data, 0);
        return;
    }
    uint8_t* dest = reinterpret_cast<uint8_t*>(Data.data) + (index << 4);
    remaining = remaining - index - 1;
    memmove_f(dest, dest + 16, remaining << 4);
    --Data.size;
}
}   // namespace f4m_14203dbb0

// @f4 0x14203dd10
// Scaleform::Waitable::RemoveWaitHandler   sf_threads.cpp:68
namespace f4m_14203dd20 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* criticalSection);

// In-image C runtime memmove.
extern "C" void* memmove_f(void* destination, const void* source, size_t byteCount);

namespace Scaleform
{
class Waitable;
}
extern "C" void Scaleform_ArrayData_Resize(void* handlerArrayData, uint64_t newSize);

namespace Scaleform
{
class Lock
{
public:
    void* pDebugInfo;
    int32_t iLockCount;
    int32_t iRecursionCount;
    void* hOwningThread;
    void* hLockSemaphore;
    uint64_t uiSpinCount;

    void DoLock() { EnterCriticalSection(this); }
    void Unlock() { LeaveCriticalSection(this); }

    class Locker
    {
    public:
        Lock* pLock;

        Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

class Waitable
{
public:
    typedef void (*WaitHandler)(void*);

    struct HandlerStruct
    {
        WaitHandler Handler;
        void* pUserData;

        bool Matches(WaitHandler handler, void* pdata) const { return Handler == handler && pUserData == pdata; }
    };

    struct HandlerArrayData
    {
        HandlerStruct* Data;
        uint64_t Size;
        uint64_t Capacity;

        uint64_t GetSize() const { return Size; }
        void RemoveAt(uint64_t index)
        {
            if (Size == 1)
            {
                Scaleform_ArrayData_Resize(this, 0);
            }
            else
            {
                memmove_f(Data + index, Data + index + 1, (Size - 1 - index) * sizeof(HandlerStruct));
                --Size;
            }
        }
    };

    struct HandlerArray
    {
        void* pVtable;
        HandlerArrayData Handlers;
        Lock HandlersLock;
    };

    void* pVtable;
    int32_t iRefCount;
    HandlerArray* pHandlers;

    bool RemoveWaitHandler(WaitHandler handler, void* pdata);
};
}

// src: PC_PDB_2019 0x14203dd20
bool Scaleform::Waitable::RemoveWaitHandler(WaitHandler handler, void* pdata)
{
    if (!pHandlers)
        return false;

    bool removed = false;
    Lock::Locker locker(&pHandlers->HandlersLock);

    for (uint32_t i = 0; i < pHandlers->Handlers.GetSize(); i++)
    {
        if (pHandlers->Handlers.Data[i].Matches(handler, pdata))
        {
            pHandlers->Handlers.RemoveAt(i);
            removed = true;
            break;
        }
    }
    return removed;
}
}   // namespace f4m_14203dd20

// @f4 0x14203ddf0
// Scaleform::ArrayDataBase<Scaleform::Waitable::HandlerStruct,Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct,2>,Scaleform::ArrayConstPolicy<0,16,1> >::Reserve   sf_array.h:114
namespace f4m_14203de00 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

class function;

namespace Scaleform {
class Waitable
{
public:
    class HandlerStruct
    {
    public:
        function* Handler;
        void* pUserData;
    };
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14203de00
template <>
void ArrayDataBase<Scaleform::Waitable::HandlerStruct, AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, ArrayConstPolicy<0, 16, true>>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Waitable::HandlerStruct, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity < Policy.GetMinCapacity())
        newCapacity = Policy.GetMinCapacity();
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Waitable::HandlerStruct*)Allocator::Realloc(Data, sizeof(Scaleform::Waitable::HandlerStruct) * newCapacity);
        } else {
            Data = (Scaleform::Waitable::HandlerStruct*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Waitable::HandlerStruct) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_14203de00

// @f4 0x14203dea0
// Scaleform::Event::ResetEvent   sf_threads.cpp:589
namespace f4m_14203deb0 {
struct Object;

struct Object
{
    bool pad0[0x20];
    volatile bool State;
    volatile bool Temporary;
    bool pad22[0x6];
    unsigned char m28;
};

extern "C" void Scaleform_Mutex_DoLock(void*);
extern "C" void Scaleform_Mutex_Unlock(void*);

void Scaleform_Event_ResetEvent(Object* apArg1)
{
    Scaleform_Mutex_DoLock((uint8_t*)apArg1 + 0x28);
    apArg1->State = false;
    apArg1->Temporary = false;
    Scaleform_Mutex_Unlock((uint8_t*)apArg1 + 0x28);
}
}   // namespace f4m_14203deb0

// @f4 0x14203dee0
// Scaleform::ArrayData<Scaleform::Waitable::HandlerStruct,Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct,2>,Scaleform::ArrayConstPolicy<0,16,1> >::Resize   sf_array.h:234
namespace f4m_14203def0 {
struct Element_14203def0 {
    uint64_t unk00;                  
    uint64_t unk08;                  
};

struct Object_14203def0 {
    Element_14203def0* data;         
    uint64_t size;                   
    uint64_t capacity;               
};

void Scaleform_ArrayDataBase_Reserve(Object_14203def0* array, Object_14203def0* context, uint64_t capacity);

void Scaleform_ArrayData_Resize(Object_14203def0* array, uint64_t newSize)
{
    uint64_t oldSize = array->size;

    if (newSize < oldSize)
    {
        if (newSize < array->capacity / 2)
            Scaleform_ArrayDataBase_Reserve(array, array, newSize);
    }
    else
    {
        if (newSize > array->capacity)
            Scaleform_ArrayDataBase_Reserve(array, array, newSize + newSize / 4);
    }

    array->size = newSize;

    if (newSize > oldSize)
    {
        Element_14203def0* element = array->data + oldSize;
        uint64_t count = newSize - oldSize;
        for (; count != 0; --count)
        {
            if (element)
            {
                element->unk00 = 0;
                element->unk08 = 0;
            }
            ++element;
        }
    }
}
}   // namespace f4m_14203def0

// @f4 0x14203df70
// Scaleform::ArrayDataBase<Scaleform::Waitable::HandlerStruct,Scaleform::AllocatorGH<Scaleform::Waitable::HandlerStruct,2>,Scaleform::ArrayConstPolicy<0,16,1> >::ResizeNoConstruct   sf_array.h:176
namespace f4m_14203df80 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve(ArrData* self, void* heap, uint64_t newCap);

// src: PC_PDB_2019 0x14203df80
void target_14203df80(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_14203df80

// @f4 0x14203dfd0
// Scaleform::SemaphoreWaitableIncrement_SemaphoreWaitHandler   sf_threads.cpp:874
namespace f4m_14203dfe0 {
// Same code as 0x142730650 (matched). Original name unknown.

void Waitable_HandlerArray_CallWaitHandlers(void* apObject);

void Scaleform_SemaphoreWaitableIncrement_SemaphoreWaitHandler_2(char* apThis)
{
	void* pObject = *reinterpret_cast<void**>(apThis + 0x10);
	if (pObject)
		Waitable_HandlerArray_CallWaitHandlers(pObject);
}
}   // namespace f4m_14203dfe0

// @f4 0x14203e0a0
// Scaleform::AcquireInterface::TryAcquire   sf_threads.cpp:239
namespace f4m_14203e0b0 {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_AcquireInterface_TryAcquire()
{
    return true;
}
}   // namespace f4m_14203e0b0

// @f4 0x14203e0b0
// Scaleform::Event::TryAcquire   sf_threads.cpp:629
namespace f4m_14203e0c0 {
// Scaleform::Event::TryAcquire  // src: PC_PDB_2019 0x14203e0c0
// Event inherits from Waitable (offset 0) and AcquireInterface (offset 24).
// This function dispatches to the AcquireInterface base's TryAcquire virtual.
bool __fastcall Scaleform_Event_TryAcquire(void* thisPtr)
{
    void* vtbl = *(void**)((char*)thisPtr - 24);
    return ((bool(*)(void*))((void**)vtbl)[1])((char*)thisPtr - 24);
}
}   // namespace f4m_14203e0c0

// @f4 0x14203e1a0
// Scaleform::AcquireInterface::TryAcquireCancel   sf_threads.cpp:250
namespace f4m_14203e1b0 {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_AcquireInterface_TryAcquireCancel()
{
    return true;
}
}   // namespace f4m_14203e1b0

// @f4 0x14203e1b0
// Scaleform::Event::TryAcquireCancel   sf_threads.cpp:643
namespace f4m_14203e1c0 {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Event_TryAcquireCancel()
{
    return true;
}
}   // namespace f4m_14203e1c0

// @f4 0x14203e280
// Scaleform::SemaphoreWaitableIncrement::TryAcquireCancel   sf_threads.cpp:909
namespace f4m_14203e290 {
// src: PC_PDB_2019 0x14203e290
// Scaleform::SemaphoreWaitableIncrement::TryAcquireCancel

namespace Scaleform {

class Semaphore
{
public:
    bool ReleaseSemaphore(int count);
};

class SemaphoreWaitableIncrement
{
public:
    virtual void reservedSlot();
    virtual bool TryAcquireCancel();

private:
    Semaphore* m_pSemaphore;    // 0x08
    int m_count;                // 0x10
};

bool SemaphoreWaitableIncrement::TryAcquireCancel()
{
    if (!m_pSemaphore)
        return false;
    return m_pSemaphore->ReleaseSemaphore(m_count);
}

} // namespace Scaleform
}   // namespace f4m_14203e290

// @f4 0x14203e2a0
// Scaleform::AcquireInterface::TryAcquireCommit   sf_threads.cpp:245
namespace f4m_14203e2b0 {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_AcquireInterface_TryAcquireCommit()
{
    return true;
}
}   // namespace f4m_14203e2b0

// @f4 0x14203e2b0
// Scaleform::Event::TryAcquireCommit   sf_threads.cpp:633
namespace f4m_14203e2c0 {
namespace Scaleform
{

// Reference-counted base of the Scaleform waitable objects.
class RefCountBase
{
public:
    virtual ~RefCountBase();

protected:
    int RefCount;
};

class HandlerArray;

// Two-stage acquisition interface shared by the waitable objects.
class AcquireInterface
{
public:
    virtual ~AcquireInterface() { }

    // Test if an object can be acquired
    virtual bool CanAcquire();
    // Capture the resource; TryAcquireCommit confirms the ownership
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};

class Waitable : public RefCountBase
{
public:
    typedef void (*WaitHandler)(void* pdata);

protected:
    // Handler array, only allocated if multiWait was requested
    HandlerArray* pHandlers;

public:
    Waitable(bool enable);
    virtual ~Waitable();

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();
};

class MutexImpl;

class Mutex : public Waitable, public AcquireInterface
{
    MutexImpl* pImpl;

public:
    Mutex(bool recursive = 1, bool multiWait = 0);
    ~Mutex();

    void DoLock();
    bool TryLock();
    void Unlock();
    bool IsLockedByAnotherThread();

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();

    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();

    // Locker class: used for automatic locking of a mutex
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* pmutex)
            { pMutex = pmutex; pMutex->DoLock(); }
        ~Locker()
            { pMutex->Unlock(); }
    };
};

class WaitConditionImpl;

class WaitCondition
{
    WaitConditionImpl* pImpl;

public:
    WaitCondition();
    ~WaitCondition();

    bool Wait(Mutex* pmutex, unsigned delay);
    void Notify();
    void NotifyAll();
};

// An event is signaled once it is set; the wait condition is notified under
// the state mutex.
class Event : public Waitable, public AcquireInterface
{
    // Event state, its mutex and the wait condition
    volatile bool   State;
    volatile bool   Temporary;
    mutable Mutex   StateMutex;
    WaitCondition   StateWaitCondition;

public:
    Event(bool setInitially = 0, bool multiWait = 0);
    ~Event();

    bool Wait(unsigned delay);
    void SetEvent();
    void ResetEvent();
    void PulseEvent();

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();

    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};

// src: PC_PDB_2019 0x14203e2c0
bool Event::TryAcquireCommit()
{
    Mutex::Locker lock(&StateMutex);
    if (Temporary)
    {
        Temporary   = 0;
        State       = 0;
    }
    return 1;
}

}
}   // namespace f4m_14203e2c0

// @f4 0x14203e2f0
// Scaleform::Semaphore::TryAcquireCommit   sf_threads.cpp:828
namespace f4m_14203e300 {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Semaphore_TryAcquireCommit()
{
    return true;
}
}   // namespace f4m_14203e300

// @f4 0x14203e300
// Scaleform::SemaphoreWaitableIncrement::TryAcquireCommit   sf_threads.cpp:904
namespace f4m_14203e310 {
namespace Scaleform
{
    class Semaphore;
    class HandlerArray;

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class Waitable : public RefCountImplCore
    {
    public:
        HandlerArray* pHandlers;
    };

    class AcquireInterface
    {
    public:
        virtual ~AcquireInterface();
        virtual bool CanAcquire();
        virtual bool TryAcquire();
        virtual bool TryAcquireCommit();
        virtual bool TryAcquireCancel();
    };

    class SemaphoreWaitableIncrement : public Waitable, public AcquireInterface
    {
    public:
        virtual bool TryAcquireCommit();

        Semaphore* pSemaphore;
        int        Count;
    };

    // src: PC_PDB_2019 0x14203e310
    bool SemaphoreWaitableIncrement::TryAcquireCommit()
    {
        return pSemaphore ? true : false;
    }
}
}   // namespace f4m_14203e310

// @f4 0x14203e650
// Scaleform::Waitable_SingleWaitHandler   sf_threads.cpp:145
namespace f4m_14203e660 {
struct Inner_14203e660
{
    virtual void unk00();
    virtual bool unk08();
};

struct Outer_14203e660
{
    Inner_14203e660* inner;   
    void* other;              
};

void Scaleform_Event_PulseEvent(void* other);

void Scaleform_Waitable_SingleWaitHandler(Outer_14203e660* self)
{
    if (self->inner->unk08())
        Scaleform_Event_PulseEvent(self->other);
}
}   // namespace f4m_14203e660

// @f4 0x142c00ab0
// `Scaleform::DefaultAcquireInterface::GetDefaultAcquireInterface'::`2'::`dynamic atexit destructor for 'di''
namespace f4m_142c00ac0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c54d40;
extern void* di_f;

void GetDefaultAcquireInterface_2_destroy_di()
{
    di_f = &DAT_142c54d40;
}
}   // namespace f4m_142c00ac0
