#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x1423f47e0
// Scaleform::Render::DICommandQueue::DICommandQueue   render_drawableimage_queue.cpp:213
namespace f4m_1423f47f0 {
// src: reasoned, reference-counted object dispatch tables
struct VTable;
extern const VTable DAT_142d274a0;
extern const VTable DAT_142f0f908;
extern const VTable DAT_142f0f8f8;

namespace Scaleform
{
// src: RTTI
class RefCountImplCore
{
public:
    RefCountImplCore() throw() : pVTable(&DAT_142d274a0), RefCount(1) {}
    ~RefCountImplCore() throw();

protected:
    const VTable* pVTable;

private:
    volatile int RefCount;
};

// src: PC_PDB_2019 0x1423f47f0
template <class T, int Stat>
class RefCountBase : public RefCountImplCore
{
protected:
    RefCountBase(const VTable& table) throw()
    {
        pVTable = &table;
    }
};

template <class T>
struct ListNode
{
    ListNode<T>* pPrev;
    ListNode<T>* pNext;
};

template <class T, class Node>
class List
{
public:
    List() throw()
    {
        Root.pPrev = &Root;
        Root.pNext = &Root;
    }

private:
    ListNode<Node> Root;
};

template <class T>
class Ptr
{
public:
    Ptr(T* ptr = 0) throw() : pObject(ptr) {}

private:
    T* pObject;
};

// src: PC_PDB_2019 0x14203b420
class Waitable : public RefCountImplCore
{
    class HandlerArray;
    HandlerArray* pHandlers;
};

// src: RTTI
class AcquireInterface
{
    const VTable* pAcquireVTable;
};

// src: PC_PDB_2019 0x14203e9b0
class Mutex : public Waitable, public AcquireInterface
{
public:
    Mutex(bool recursive, bool initiallyLocked) throw();
    ~Mutex() throw();

private:
    class MutexImpl;
    MutexImpl* pImpl;
};

// src: PC_PDB_2019 0x14203ed20
class WaitCondition
{
public:
    WaitCondition() throw();
    ~WaitCondition() throw();

private:
    class WaitConditionImpl;
    WaitConditionImpl* pImpl;
};

// src: PC_PDB_2019 0x14211e2e0
class Lock
{
public:
    Lock(unsigned int spinCount) throw();
    ~Lock() throw();

private:
    // src: reasoned, native critical section layout
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uintptr_t SpinCount;
};

// src: PC_PDB_2019 0x14203b1e0
class Event : public Waitable, public AcquireInterface
{
public:
    Event(bool state, bool manualReset) throw();

private:
    Mutex StateMutex;
    WaitCondition StateWaitCondition;
    bool State;
    bool Temporary;
};

// src: reasoned, allocation interface
struct AllocInfo;
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* AllocSysDirect(size_t size);
    virtual void FreeSysDirect(void* ptr, size_t size);
    virtual MemoryHeap* GetAllocHeap(const void* ptr);
    virtual void* Realloc(void* oldPtr, size_t size);
    virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) throw();
    virtual void* Alloc(size_t size, const AllocInfo* info) throw();
};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
namespace Render
{
class DICommandSet;
struct DIQueuePage;
class DrawableImage;
class ThreadCommandQueue;

namespace ContextImpl
{
class Context;

// src: PC_PDB_2019 0x1423f47f0
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
    const VTable* pNotifyVTable;
    Context* pContext;
};
}

// src: PC_PDB_2019 0x1423f47f0
class DrawableImageContext : public RefCountBase<DrawableImageContext, 2>,
                             public ContextImpl::ContextCaptureNotify
{
    ContextImpl::Context* RContext;
    char RContextBacking[272];
    ContextImpl::Context* pControlContext;

public:
    ThreadCommandQueue* pRTCommandQueue;
};

// src: PC_PDB_2019 0x142138c40
class ThreadCommand : public RefCountBase<ThreadCommand, 2>
{
protected:
    ThreadCommand(const VTable& table) throw() : RefCountBase(table) {}
};

// src: PC_PDB_2019 0x1423f47f0
class DICommandQueue : public RefCountBase<DICommandQueue, 2>, public ListNode<DICommandQueue>
{
public:
    DICommandQueue(DrawableImageContext* dicontext) throw();

private:
    // src: PC_PDB_2019 0x1423f4950
    class ExecuteCommand : public ThreadCommand
    {
    public:
        ExecuteCommand(DICommandQueue* queue) throw()
            : ThreadCommand(DAT_142f0f8f8), pQueue(queue), CompletionEvent(false, false)
        {
        }

        static void* operator new(size_t size) throw()
        {
            return Scaleform_Memory_pGlobalHeap->Alloc(size, 0);
        }

    private:
        DICommandQueue* pQueue;
        Event CompletionEvent;
    };

    Mutex CommandSetMutex;
    WaitCondition CommandSetWC;
    DICommandSet* pRTCommands;
    Ptr<DrawableImage> pCPUModifiedImageList;
    Ptr<DrawableImage> pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock QueueLock;
    Ptr<ExecuteCommand> ExecuteCmd;
    List<DIQueuePage, DIQueuePage> Queues[4];
    unsigned int CaptureFrameId;
    unsigned int FreePageCount;
    unsigned int AllocPageCount;
};

// src: PC_PDB_2019 0x1423f47f0
DICommandQueue::DICommandQueue(DrawableImageContext* dicontext) throw()
    : RefCountBase(DAT_142f0f908),
      CommandSetMutex(true, false),
      pRTCommands(0),
      pRTCommandQueue(dicontext->pRTCommandQueue),
      QueueLock(0),
      ExecuteCmd(new ExecuteCommand(this)),
      CaptureFrameId(0),
      FreePageCount(0),
      AllocPageCount(0)
{
}
}
}
}   // namespace f4m_1423f47f0

// @f4 0x1423f4b60
// Scaleform::Render::DICommandQueue::`scalar deleting destructor'
namespace f4m_1423f4b70 {
class MemoryHeap
{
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
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Render_DICommandQueue_dtor(void* apThis);

void* Render_DICommandQueue_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Render_DICommandQueue_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423f4b70

// @f4 0x1423f4fd0
// Scaleform::Render::DICommandQueue::ExecuteCommandsAndWait   render_drawableimage_queue.cpp:442
namespace f4m_1423f4fe0 {
extern "C" void Scaleform_RefCountImpl_AddRef(void* self);
extern "C" void Scaleform_Event_Wait(void* self, int value);
extern "C" void Scaleform_Event_ResetEvent(void* self);

struct Cls_1423f4fe0 {
    uint8_t unk00[0x68];
    void* ptr68;
    uint8_t unk70[0x28];
    void* ptr98;
};

extern "C" void Render_DICommandQueue_ExecuteCommandsAndWait(Cls_1423f4fe0* self)
{
    Scaleform_RefCountImpl_AddRef(self);
    Scaleform_RefCountImpl_AddRef(self->ptr98);
    void* obj = self->ptr68;
    void* arg = self->ptr98;
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[1])(obj, arg);
    void* p = self->ptr98;
    Scaleform_Event_Wait(reinterpret_cast<uint8_t*>(p) + 0x18, -1);
    Scaleform_Event_ResetEvent(reinterpret_cast<uint8_t*>(p) + 0x18);
}
}   // namespace f4m_1423f4fe0

// @f4 0x1423f5930
// Scaleform::Render::DICommand::ExecuteRT   render_drawableimage_queue.cpp:122
namespace f4m_1423f5940 {
typedef uint64_t vfunc_t(...);

namespace Scaleform {
namespace Render {
class DICommand;
struct DICommandContext;
class DICommandQueue;
struct DISourceImages;
class DrawableImage;
}
}
namespace Scaleform {
namespace Render {
class DICommand {
public:
    void ExecuteRT(Scaleform::Render::DICommandContext & context) const;
protected:
    bool executeSWHelper(Scaleform::Render::DICommandContext &, Scaleform::Render::DrawableImage *, Scaleform::Render::DISourceImages &, unsigned int) const;
};
class DICommandQueue {
    friend class Scaleform::Render::DICommand;
protected:
    void updateCPUModifiedImagesRT();
    void updateGPUModifiedImagesRT();
};
class DrawableImage {
    friend class Scaleform::Render::DICommand;
protected:
    void addToGPUModifiedListRT();
    bool isMapped() const;
    bool mapTextureRT(bool);
    void unmapTextureRT();
};
}
}

// src: PC_PDB_2019 0x1423f5940
void Scaleform::Render::DICommand::ExecuteRT(Scaleform::Render::DICommandContext & context) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&context;
    uint8_t *v1;
    uint8_t v2;
    bool v3;
    uint32_t v4;
    uint32_t v5;

    v2 = (uint8_t)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x18)))(self));
    if ((v2 & 5) == 1) {
        struct { uint64_t f0; uint64_t f1; } m_s18;
        ((Scaleform::Render::DICommandQueue *)(*(uint8_t **)(*(int64_t *)(self + 8) + 0x50)))->updateGPUModifiedImagesRT();
        m_s18.f0 = 0;
        m_s18.f1 = 0;
        v4 = (*(uint32_t (**)(uint8_t *, uint64_t *))(*(int64_t *)self + 0x28))(self,&m_s18.f0);
        v3 = ((Scaleform::Render::DrawableImage *)(*(uint8_t **)(self + 8)))->isMapped();
        if (!v3) {
            v1 = *(uint8_t **)(self + 8);
            v5 = (*(uint32_t (**)(uint8_t *))(*(int64_t *)self + 0x18))(self);
            v3 = ((Scaleform::Render::DrawableImage *)(v1))->mapTextureRT((bool)((uint8_t)(v5 >> 5) & 1));
            if (!v3) {
                return;
            }
        }
        ((Scaleform::Render::DICommand *)(self))->executeSWHelper(*(Scaleform::Render::DICommandContext *)(a1), (Scaleform::Render::DrawableImage *)(*(uint8_t **)(self + 8)), *(Scaleform::Render::DISourceImages *)((uint8_t *)&m_s18.f0), v4);
    }
    else {
        ((Scaleform::Render::DICommandQueue *)(*(uint8_t **)(*(int64_t *)(self + 8) + 0x50)))->updateCPUModifiedImagesRT();
        v1 = *(uint8_t **)(self + 8);
        ((Scaleform::Render::DrawableImage *)(v1))->unmapTextureRT();
        (*(void (**)(uint8_t *, uint8_t *))(*(int64_t *)self + 0x30))(self,a1);
        v2 = (*(uint8_t (**)(uint8_t *))(*(int64_t *)self + 0x18))(self);
        if ((v2 & 10) == 2) {
            ((Scaleform::Render::DrawableImage *)(v1))->addToGPUModifiedListRT();
            return;
        }
    }
    return;
}
}   // namespace f4m_1423f5940

// @f4 0x1423f5cc0
// Scaleform::Render::DICommandQueue::OnCapture   render_drawableimage_queue.cpp:375
namespace f4m_1423f5cd0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* apSection);

namespace Scaleform {

template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

template <class T, class B = T>
class List
{
public:
    ListNode<B> Root;

    bool IsEmpty() const { return Root.pNext == static_cast<const T*>(&Root); }
    T* GetFirst() { return Root.pNext; }
    T* GetLast() { return Root.pPrev; }
    void Clear() { Root.pNext = Root.pPrev = static_cast<T*>(&Root); }
    void PushListBack(List<T, B>& list)
    {
        if (!list.IsEmpty())
        {
            T* first = list.GetFirst();
            T* last = list.GetLast();
            list.Clear();
            last->pNext = static_cast<T*>(&Root);
            first->pPrev = Root.pPrev;
            Root.pPrev->pNext = first;
            Root.pPrev = last;
        }
    }
};

class Mutex
{
public:
    void DoLock() throw();
    void Unlock() throw();

    struct Locker
    {
        explicit Locker(Mutex* pmutex) throw() { pM = pmutex; pM->DoLock(); }
        ~Locker() throw() { pM->Unlock(); }
        Mutex* pM;
    };
    char data[0x28];
};

class WaitCondition
{
public:
    bool Wait(Mutex* pmutex, unsigned delay = 0xFFFFFFFF) throw();
    void* pImpl;
};

class Lock
{
public:
    void DoLock() { EnterCriticalSection(this); }
    void Unlock() { LeaveCriticalSection(this); }

    struct Locker
    {
        explicit Locker(Lock* plock) throw() { pLock = plock; pLock->DoLock(); }
        ~Locker() throw() { pLock->Unlock(); }
        Lock* pLock;
    };
    char cs[0x28];
};

namespace Render {

class DIQueuePage : public ListNode<DIQueuePage> {};
class DICommandSet;

class DICommandQueue
{
public:
    void OnCapture();

    char pad00[0x20];
    Mutex CommandSetMutex;                      // 0x20
    WaitCondition CommandSetWC;                 // 0x48
    DICommandSet* pRTCommands;                  // 0x50
    char pad58[0x70 - 0x58];
    Lock QueueLock;                             // 0x70
    char pad98[0xa0 - 0x98];
    List<DIQueuePage, DIQueuePage> Queues[4];   // 0xa0
};

// src: PC_PDB_2019 0x1423f5cd0
void DICommandQueue::OnCapture()
{
    Mutex::Locker lock(&CommandSetMutex);
    while (pRTCommands)
        CommandSetWC.Wait(&CommandSetMutex);

    Lock::Locker queueLock(&QueueLock);
    Queues[1].PushListBack(Queues[0]);
}

}
}
}   // namespace f4m_1423f5cd0

// @f4 0x1423f5eb0
// Scaleform::Render::DICommandQueue::allocCommandFromPage   render_drawableimage_queue.cpp:256
namespace f4m_1423f5ec0 {
namespace Scaleform {

class Lock {
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    CRITICAL_SECTION cs;
};

namespace Render {

struct DIQueuePage {
    enum {
        BufferSize = 0x1f0
    };

    DIQueuePage* pPrev;
    DIQueuePage* pNext;
    uint8_t Buffer[BufferSize];
    uint32_t DataSize;

    uint32_t GetFreeSize() const {
        return BufferSize - DataSize;
    }

    void* Alloc(unsigned int size) {
        if (size > GetFreeSize()) {
            return nullptr;
        }
        void* p = Buffer + DataSize;
        DataSize += size;
        return p;
    }
};

struct DIQueuePageList {
    DIQueuePage* pPrev;
    DIQueuePage* pNext;

    DIQueuePage* GetLast() const { return pPrev; }
    bool IsNull(const DIQueuePage* p) const {
        return p == reinterpret_cast<const DIQueuePage*>(this);
    }
};

class DICommandQueue {
public:
    void ExecuteCommandsAndWait();

protected:
    DIQueuePage* allocPage();
    void* allocCommandFromPage(unsigned int size, Scaleform::Lock* locked);

    uint8_t pad00[0xa0];
    DIQueuePageList Queues[4];
    uint32_t CaptureFrameId;
    uint32_t FreePageCount;
    uint32_t AllocPageCount;
};

// src: PC_PDB_2019 0x1423f5ec0
void* DICommandQueue::allocCommandFromPage(unsigned int size, Scaleform::Lock* locked) {
    DIQueuePage* page = Queues[0].GetLast();
    if (Queues[0].IsNull(page) || size > page->GetFreeSize()) {
        if (FreePageCount == 0 && AllocPageCount >= 16) {
            locked->Unlock();
            ExecuteCommandsAndWait();
            locked->DoLock();
        }
        page = allocPage();
    }

    if (!page) {
        return nullptr;
    }
    return page->Alloc(size);
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423f5ec0

// @f4 0x1423f5f60
// Scaleform::Render::DICommandQueue::allocPage   render_drawableimage_queue.cpp:278
namespace f4m_1423f5f70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;

struct Object
{
    uint8_t pad0[0xa0];
    unsigned char ma0;
    uint8_t pada1[0x2f];
    unsigned char md0;
    uint8_t padd1[0x7];
    Object3* md8;
    uint8_t pade0[0x4];
    int me4;
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object3
{
    Object4* m0;
    Object5* m8;
};

struct Object4
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object5
{
    void* m0;
};

struct Object6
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
    virtual void vf12();
    virtual void vf13();
    virtual Object7* vf14(Object*, int, void*);
};

struct Object7
{
    uint8_t pad0[0x200];
    void* m200;
};

struct Object8
{
    Object10* m0;
};

struct Object9
{
    void* m0;
    void* m8;
};

struct Object10
{
    uint8_t pad0[0x8];
    void* m8;
};

extern Object6* Scaleform_Memory_pGlobalHeap;

void* Render_DICommandQueue_allocPage(Object* apArg1)
{
    int tmp;
    Object2* sub = (Object2*)&apArg1->md0;
    Object9* value7;
    if ((void*)sub->m8 != (void*)sub)
    {
        Object3* value2 = apArg1->md8;
        apArg1->md8->m0->m8 = apArg1->md8->m8;
        value2->m8->m0 = value2->m0;
        (*(__int64*)&value2->m0) = -1;
        (*(__int64*)&value2->m8) = -1;
        --apArg1->me4;
        value7 = (Object9*)value2;
    }
    else
    {
        tmp = 2;
        Object7* result = (Object7*)(Scaleform_Memory_pGlobalHeap->vf14(apArg1, 0x208, &tmp));
        if (result != 0)
        {
            result->m200 = 0;
            value7 = (Object9*)result;
        }
        else
        {
            value7 = 0;
        }
    }
    Object9* result = value7;
    if (result != 0)
    {
        Object8* sub2 = (Object8*)&apArg1->ma0;
        void* value10 = sub2->m0;
        result->m8 = sub2;
        result->m0 = value10;
        sub2->m0->m8 = result;
        (&sub2->m0)[0] = (Object10*)result;
    }
    return result;
}
}   // namespace f4m_1423f5f70

// @f4 0x1423f6070
// Scaleform::Render::DICommand::executeHWHelper   render_drawableimage_queue.cpp:190
namespace f4m_1423f6080 {
uint64_t Render_DrawableImage_unmapTextureRT(uint64_t);
class DispatchInterface1423f6080_29 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1423f6080_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t Render_DrawableImage_addToGPUModifiedListRT(uint64_t);

uint8_t Render_DICommand_executeHWHelper(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    Render_DrawableImage_unmapTextureRT(arg3);
    reinterpret_cast<DispatchInterface1423f6080_29*>(arg1)->Invoke(arg2);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface1423f6080_32*>(arg1)->Invoke();
    if ((static_cast<uint8_t>(callResult3) & 10) != 2) {
        return 1;
    }
    Render_DrawableImage_addToGPUModifiedListRT(arg3);
    return 1;
}
}   // namespace f4m_1423f6080

// @f4 0x1423f6350
// Scaleform::Render::DICommandQueue::isQueueEmpty_NTS   render_drawableimage_queue.cpp:236
namespace f4m_1423f6360 {
struct Cls_1423f6360 {
    uint8_t unk00[0xa0];
    uint8_t unk_a0[0x10];
    uint8_t unk_b0[0x10];
    uint8_t unk_c0[0x10];
};

extern "C" bool Render_DICommandQueue_isQueueEmpty_NTS(Cls_1423f6360* self)
{
    uint8_t* a = self->unk_c0;
    if (*reinterpret_cast<uint8_t**>(a + 8) != a) {
        goto fail;
    }
    {
        uint8_t* b = self->unk_b0;
        if (*reinterpret_cast<uint8_t**>(b + 8) != b) {
            goto fail;
        }
    }
    {
        uint8_t* c = self->unk_a0;
        if (*reinterpret_cast<uint8_t**>(c + 8) != c) {
            goto fail;
        }
    }
    return true;
fail:
    return false;
}
}   // namespace f4m_1423f6360

// @f4 0x142b36520
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142b36530 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b36530()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b36530
