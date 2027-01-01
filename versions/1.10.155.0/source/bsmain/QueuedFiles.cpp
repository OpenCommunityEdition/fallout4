#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <Windows.h>
#include <stdint.h>
#include <atomic>
#include <DirectXMath.h>
#include <emmintrin.h>

// @f4 0x141ca7cf0
// QueuedFile::GetChildCount   queuedfiles.cpp:159
namespace f4m_141ca7d00 {
struct Obj {
    char m_pad_0x0[0x50];
    char* m_value;
};

int QueuedFile_GetChildCount(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x38) : 0; }
}   // namespace f4m_141ca7d00

// @f4 0x141ca7d10
// QueuedFile::GetAllChildrenFinished   queuedfiles.cpp:168
namespace f4m_141ca7d20 {
struct QueuedChildren
{
    volatile unsigned int completed;
    unsigned int reserved[13];
    volatile unsigned int total;
};
class QueuedFile
{
public:
    unsigned __int64 reserved[10];
    QueuedChildren* pChildren;
    bool GetAllChildrenFinished() const;
};

// src: PC_PDB_2019 0x141ca7d20
bool QueuedFile::GetAllChildrenFinished() const
{
    QueuedChildren* children = pChildren;
    if (children)
    {
        unsigned int total = children->total;
        unsigned int completed = children->completed;
        return static_cast<unsigned char>(total == completed);
    }
    return true;
}
}   // namespace f4m_141ca7d20

// @f4 0x141ca7d30
// QueuedFile::QQueueing   queuedfiles.cpp:172
namespace f4m_141ca7d40 {
// An object whose state is shared: other code claims and releases it while users are still reading
// it, so the state word is written by operations that must not lose an update. Only that one word
// is looked at here.
struct SharedState {
    uint8_t unknown00[0x58];   // +0x00  the rest of the object, untouched here
    volatile uint32_t state;   // +0x58  the state itself, changed while readers are looking
};

// Whether the object is currently in the one state this question is about. The state takes more
// than one value; anything else, including a change that lands between the read and the answer,
// counts as no.
bool QueuedFile_QQueueing(SharedState* self)
{
    return self->state == 1;
}
}   // namespace f4m_141ca7d40

// @f4 0x141ca7d40
// QueuedFile::QueueMe   queuedfiles.cpp:104
namespace f4m_141ca7d50 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: PC_PDB_2019 0x141ca7d50 (QueuedFile, fields read only)
struct QueuedFile_141ca7d50 {
    virtual void Slot0();  virtual void Slot1();  virtual void Slot2();  virtual void Slot3();
    virtual void Slot4();  virtual void Slot5();  virtual void Slot6();  virtual void Slot7();
    virtual void Slot8();  virtual void Slot9();
    virtual void Slot10();  // src: reasoned
    uint8_t pad[0x58 - 8];             // src: reasoned
    volatile long uiState;             // src: PC_PDB_2019 0x141ca7d50
    void QueuedFile_QueueMe();
};

void QueuedFile_CheckFinished(QueuedFile_141ca7d50* file);  // src: PC_PDB_2019 QueuedFile::CheckFinished

// src: PC_PDB_2019 0x141ca7d50 (QueuedFile::QueueMe)
void QueuedFile_141ca7d50::QueuedFile_QueueMe() {
    long current = uiState;
    for (;;) {
        long expected;
        switch (current) {
        case 0:
            expected = 0;
            break;
        case 1:
            expected = 1;
            break;
        default:
            return;
        }
        long previous = _InterlockedCompareExchange(&uiState, 2, expected);
        if (previous == expected) {
            break;
        }
        current = previous;
    }
    Slot10();
    uiState = 3;
    QueuedFile_CheckFinished(this);
}
}   // namespace f4m_141ca7d50

// @f4 0x141ca7da0
// QueuedFile::CheckFinished   queuedfiles.cpp:181
namespace f4m_141ca7db0 {
enum MEM_CONTEXT {
    MEM_CONTEXT_DEFAULT = 0
};

class IOTask {
public:
    virtual ~IOTask() throw();
    virtual void V1() throw();
    virtual void V2() throw();
    virtual void V3() throw();
    virtual void V4() throw();
    virtual void V5() throw();
    virtual void V6() throw();
    virtual void V7() throw();
    virtual void V8() throw();
    virtual void V9() throw();
    virtual void V10() throw();
    virtual void V11() throw();
    virtual void V12() throw();

    void IncRefCount() throw() {
        _InterlockedIncrement(&m_uiRefCount);
    }
    void DecRefCount() throw() {
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0) {
            delete this;
        }
    }

    char pad08[0x28];
    volatile long m_uiRefCount;
    long m_iState;
    char pad38[0x08];
};

template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) throw() : m_pObject(p) {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer() throw() {
        if (m_pObject) m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* p) throw() {
        if (m_pObject != p) {
            if (p) p->IncRefCount();
            T* old = m_pObject;
            m_pObject = p;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    operator T*() const throw() { return m_pObject; }
    T* operator->() const throw() { return m_pObject; }

    T* m_pObject;
};

struct QueuedChildren {
    volatile long lFinishedCount;
    char pad04[0x34];
    uint32_t uiCount;
};

class QueuedFile : public IOTask {
public:
    uint32_t GetChildCount() const throw() {
        return pChildren ? pChildren->uiCount : 0;
    }
    bool GetAllChildrenFinished() const throw() {
        return !pChildren || GetChildCount() == (uint32_t)pChildren->lFinishedCount;
    }
    void CheckFinished() throw();

    MEM_CONTEXT eContext;
    NiPointer<QueuedFile> spParent;
    QueuedChildren* pChildren;
    volatile long lState;
};

// src: PC_PDB_2019 0x141ca7db0
void QueuedFile::CheckFinished() throw()
{
    uint32_t uistateWitness = (uint32_t)lState;
    while (GetAllChildrenFinished()) {
        switch (uistateWitness) {
        case 0:
            if (_InterlockedCompareExchange(&lState, 5, 0) != 0)
                return;
            uistateWitness = (uint32_t)lState;
            break;
        case 1:
        case 2:
        case 4:
        case 6:
            return;
        case 3:
            if (_InterlockedCompareExchange(&lState, 4, 3) != 3)
                return;
            V11();
            uistateWitness = 5;
            lState = 5;
            break;
        case 5:
            if (m_iState < 4)
                return;
            if (_InterlockedCompareExchange(&lState, 6, 5) != 5)
                return;
            V12();
            if (spParent) {
                NiPointer<QueuedFile> spThis(this);
                QueuedFile* pParent = spParent;
                _InterlockedIncrement(&pParent->pChildren->lFinishedCount);
                pParent->CheckFinished();
                spParent = 0;
            }
            return;
        }
    }
}
}   // namespace f4m_141ca7db0

// @f4 0x141ca7ed0
// QueuedFile::Run   queuedfiles.cpp:83
namespace f4m_141ca7ee0 {
// Does nothing (an empty override or callback).
void QueuedFile_Run()
{
}
}   // namespace f4m_141ca7ee0

// @f4 0x141ca7ee0
// QueuedFile::Finish   queuedfiles.cpp:145
namespace f4m_141ca7ef0 {
void QueuedFile_CheckFinished();

void QueuedFile_Finish(void)
{
    QueuedFile_CheckFinished();
    return;
}
}   // namespace f4m_141ca7ef0

// @f4 0x141ca7ef0
// QueuedFile::Requeue   queuedfiles.cpp:269
namespace f4m_141ca7f00 {
typedef uint64_t code_t(...);


extern uint64_t pIOManager;
void IOManager_RequeueTask(uint64_t, uint64_t, int) throw();
void QueuedFile_Requeue(int64_t a1,uint32_t a2)
{
  int64_t * __restrict pl3;
  uint64_t u6;
  int64_t l4;
  uint32_t u1;
  int64_t l2;
  int32_t l5;
  
  if ((*(int64_t *)(a1 + 0x50) != 0) && (u1 = *(uint32_t *)(*(int64_t *)(a1 + 0x50) + 0x38), 0 != u1)) {
    u6 = (uint64_t)u1;
    l5 = 0;
    do {
      l2 = *(int64_t *)(0x50 + a1);
      l4 = 0x10 + l2;
      if ((*(uint32_t *)(l2 + 8) & 0x80000000) == 0) {
        l4 = *(int64_t *)(0x10 + (*(int64_t *)(a1 + 0x50)));
      }
      pl3 = *(int64_t **)(l4 + l5);
      if (pl3 != (int64_t *)0x0) {
        (**(code_t **)(*pl3 + 0x38))(pl3,a2);
      }
      l5 = l5 + 8;
      u6 = u6 - 1;
    } while (u6);
  }
  IOManager_RequeueTask(pIOManager,a1,a2);
  return;
}
}   // namespace f4m_141ca7f00

// @f4 0x141ca7f80
// QueuedFile::Cancel   queuedfiles.cpp:287
namespace f4m_141ca7f90 {
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}

enum BS_TASK_STATE { BS_TASK_STATE_DUMMY };

class IOTask
{
public:
    virtual ~IOTask();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Cancel(BS_TASK_STATE aePreviousState, void* apTaskOwner);

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (AtomicDecrement(&refCount) == 0)
            delete this;
    }

    char pad[0x28];
    volatile long refCount;     // 0x30
    volatile long eState;       // 0x34
    char pad2[8];
};

class QueuedFile;

struct QueuedChildren
{
    uint64_t pad0;
    uint32_t capacity;              // 0x08 (top bit: local storage)
    uint32_t pad1;
    union
    {
        QueuedFile** heap;          // 0x10
        QueuedFile* local[5];
    };
    uint32_t size;                  // 0x38

    QueuedFile* const* Data() const
    {
        if (capacity & 0x80000000)
            return local;
        return heap;
    }
};

class IOManager
{
public:
    bool AddTask(IOTask* apTask);
    void CancelTask(IOTask* apTask, void* apTaskOwner);
};

extern IOManager* pIOManager;

class QueuedFile : public IOTask
{
public:
    uint32_t eContext;              // 0x40
    QueuedFile* spParent;           // 0x48
    QueuedChildren* pChildren;      // 0x50
    volatile uint32_t uiState;      // 0x58

    virtual void Cancel(BS_TASK_STATE aePreviousState, void* apTaskOwner);
};

// src: PC_PDB_2019 0x141ca7f90
void QueuedFile::Cancel(BS_TASK_STATE aePreviousState, void* apTaskOwner)
{
    IncRef();
    QueuedFile* parent = spParent;
    if (!apTaskOwner || parent == apTaskOwner)
    {
        if (parent)
        {
            spParent = 0;
            parent->DecRef();
        }
    }
    if (spParent)
    {
        if (aePreviousState == 1)
            pIOManager->AddTask(this);
        else
            _InterlockedCompareExchange(&eState, aePreviousState, eState);
    }
    else if (pChildren)
    {
        uint32_t count = pChildren->size;
        for (uint32_t i = 0; i < count; ++i)
        {
            QueuedFile* child = (QueuedFile*)pChildren->Data()[i];
            if (child)
                pIOManager->CancelTask(child, this);
        }
    }
    DecRef();
}
}   // namespace f4m_141ca7f90

// @f4 0x141ca8070
// QueuedFile::AddChild   queuedfiles.cpp:151
namespace f4m_141ca8080 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    unsigned int m8;
    uint8_t padc[0x2c];
    unsigned char m38;
};

struct Object3
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30;
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
Object2* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArrayBase_ctor(void*);
void BSTArray_Add(void*, void*);

void QueuedFile_AddChild(Object* apArg1, Object3* apArg2)
{
    void* tmp;
    if (apArg1->m50 == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        Object2* result2 = (Object2*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x40, 0, 0));
        Object2* value5;
        if (result2 != 0)
        {
            result2->m0 = 0;
            (&result2->m8)[0] = 0x80000000;
            BSTArrayBase_ctor(&result2->m38);
            value5 = result2;
        }
        else
        {
            value5 = 0;
        }
        apArg1->m50 = (Object4*)value5;
    }
    tmp = apArg2;
    if (apArg2 != 0)
    {
        _InterlockedIncrement((long*)&apArg2->m30);
        BSTArray_Add(&apArg1->m50->m8, &tmp);
        if (_InterlockedDecrement((long*)&apArg2->m30) == 0)
        {
            apArg2->vf0(1);
        }
    }
}
}   // namespace f4m_141ca8080

// @f4 0x141ca8130
// QueuedFile::BeginQueuing   queuedfiles.cpp:92
namespace f4m_141ca8140 {
// An object with a 32-bit lock word at +0x58.
struct LockWord_141ca8140
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	volatile long m_lock;  // 58

	long QueuedFile_BeginQueuing();
};

// Sets the lock word from 0 to 1 atomically; returns the value it held.
long LockWord_141ca8140::QueuedFile_BeginQueuing()
{
	return _InterlockedCompareExchange(&m_lock, 1, 0);
}
}   // namespace f4m_141ca8140

// @f4 0x141ca8150
// QueuedFile::NotifyChildFinished   queuedfiles.cpp:327
namespace f4m_141ca8160 {
struct Counter_141ca8160 {
    volatile long count;  // 00
};

struct Object_141ca8160 {
    char unk00[0x50];
    Counter_141ca8160* counter;  // 50
};

void QueuedFile_CheckFinished(Object_141ca8160* object);

// src: reasoned; counts one more job, then QueuedFile_CheckFinished. Name unknown.
void QueuedFile_NotifyChildFinished(Object_141ca8160* object)
{
    _InterlockedIncrement(&object->counter->count);
    QueuedFile_CheckFinished(object);
}
}   // namespace f4m_141ca8160

// @f4 0x141ca8170
// QueuedFile::GetChildCountFinished   queuedfiles.cpp:163
namespace f4m_141ca8180 {
struct Counter_141ca8180 {
    unsigned int count;  // 00
};

struct Object_141ca8180 {
    char unk00[0x50];
    Counter_141ca8180* counter;  // 50
};

// src: reasoned; the counter value, or 0 without a counter. Name unknown.
unsigned int QueuedFile_GetChildCountFinished(const Object_141ca8180* object)
{
    Counter_141ca8180* counter = object->counter;
    if (counter) {
        return counter->count;
    }
    return 0;
}
}   // namespace f4m_141ca8180

// @f4 0x141ca8190
// QueuedFile::DoOnQueueMe   queuedfiles.cpp:332
namespace f4m_141ca81a0 {
class AddCellGrassTask;

void QueuedFile_DoOnQueueMe(AddCellGrassTask*)
{
}
}   // namespace f4m_141ca81a0

// @f4 0x141ca81a0
// QueuedFile::DoOnChildrenFinished   queuedfiles.cpp:333
namespace f4m_141ca81b0 {
class AddCellGrassTask;

void QueuedFile_DoOnChildrenFinished(AddCellGrassTask*)
{
}
}   // namespace f4m_141ca81b0

// @f4 0x141ca81b0
// QueuedFile::DoOnTaskFinished   queuedfiles.cpp:334
namespace f4m_141ca81c0 {
class AddCellGrassTask;

void QueuedFile_DoOnTaskFinished(AddCellGrassTask*)
{
}
}   // namespace f4m_141ca81c0

// @f4 0x141ca81c0
// QueuedNamedFile::~QueuedNamedFile   queuedfiles.cpp:339
namespace f4m_141ca81d0 {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t QueuedFile_dtor(uint64_t);

extern unsigned char DAT_142e2e558[];

uint64_t QueuedNamedFile_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x60) - 0x60) = reinterpret_cast<uintptr_t>(DAT_142e2e558);
    BSFixedString_dtor((arg1 + 0x60));
    return QueuedFile_dtor(arg1);
}
}   // namespace f4m_141ca81d0

// @f4 0x141ca8210
// QueuedNamedFile::GetDescription   queuedfiles.cpp:355
namespace f4m_141ca8220 {
// QueuedNamedFile, virtual function slot 1.  src: RTTI
class QueuedNamedFile {
public:
    bool GetName(char* aDest, uint32_t aBufferSize);
};

extern "C" const char* BSFixedString_QString(void* aObj);

bool QueuedNamedFile::GetName(char* aDest, uint32_t aBufferSize)
{
    bool named = true;
    const char* name = BSFixedString_QString((char*)this + 0x60);
    if (!name) {
        name = "Unnamed QueuedNamedFile";
        named = false;
    }
    strncpy_s(aDest, (size_t)aBufferSize + 1, name, aBufferSize);
    return named;
}
}   // namespace f4m_141ca8220

// @f4 0x141ca82c0
// BSTArray<NiPointer<QueuedFile>,BSTSmallArrayHeapAllocator<40> >::BSTArray<NiPointer<QueuedFile>,BSTSmallArrayHeapAllocator<40> >   bstarray.inl:43
namespace f4m_141ca82d0 {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* BSTArray_ctor(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0x30);
    return self;
}
}   // namespace f4m_141ca82d0

// @f4 0x141ca82f0
// BSTSmallArray<NiPointer<QueuedFile>,5>::BSTSmallArray<NiPointer<QueuedFile>,5>   bstsmallarray.inl:129
namespace f4m_141ca8300 {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* BSTSmallArray_ctor(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0x30);
    return self;
}
}   // namespace f4m_141ca8300

// @f4 0x141ca8320
// QueuedChildren::QueuedChildren   queuedfiles.cpp:36
namespace f4m_141ca8330 {
void BSTArrayBase_ctor(uint32_t* count);

struct InlineArray
{
    uint32_t capacityAndFlags;
    union
    {
        void* allocation;
        uint8_t inlineEntries[40];
    };
    uint32_t count;

    InlineArray() : capacityAndFlags(0x80000000u)
    {
        BSTArrayBase_ctor(&count);
    }
};

struct ArrayOwner
{
    uint32_t state;
    InlineArray array;

    ArrayOwner() : state(0) {}
    ArrayOwner* QueuedChildren_ctor();
};

ArrayOwner* ArrayOwner::QueuedChildren_ctor()
{
    this->ArrayOwner::ArrayOwner();
    return this;
}
}   // namespace f4m_141ca8330

// @f4 0x141ca8350
// BSTArray<NiPointer<QueuedFile>,BSTSmallArrayHeapAllocator<40> >::~BSTArray<NiPointer<QueuedFile>,BSTSmallArrayHeapAllocator<40> >   bstarray.inl:155
namespace f4m_141ca8360 {
// src: PC_PDB_2019 0x141ca8360
// BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40> >::~BSTArray() (BSMain/QueuedFiles.cpp): releases
// the queued files, frees the storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (QueuedFile, reduced: reference count at +0x30)
class QueuedFile
{
public:
    virtual ~QueuedFile();

    char unk08[0x30 - 0x08];
    volatile long uiRefCount;   // 30
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object) {
            long count = _InterlockedDecrement(&object->uiRefCount);
            if (count == 0)
                delete object;
        }
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40> >;
}   // namespace f4m_141ca8360

// @f4 0x141ca8400
// QueuedChildren::`scalar deleting destructor'
namespace f4m_141ca8410 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArray_dtor(void*, int);

void* QueuedChildren_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTArray_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_141ca8410

// @f4 0x141ca8460
// QueuedFile::`scalar deleting destructor'
namespace f4m_141ca8470 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void QueuedFile_dtor(void*, int);

void* QueuedFile_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    QueuedFile_dtor(apArg1, apArg2);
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
}   // namespace f4m_141ca8470

// @f4 0x141ca84c0
// QueuedNamedFile::`scalar deleting destructor'
namespace f4m_141ca84d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e2e558[];
void BSFixedString_dtor(void* ptr);
void QueuedFile_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* QueuedNamedFile_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142e2e558;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 96);
    QueuedFile_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141ca84d0

// @f4 0x141ca8530
// BSTArray<NiPointer<QueuedFile>,BSTSmallArrayHeapAllocator<40> >::Add   bstarray.inl:584
namespace f4m_141ca8540 {
extern void* DAT_142c54408;
extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

struct Functor_141ca8540 {
    void* m_o0;
    void* m_o8;
};

uint32_t BSTArray_Add(void* pThis, void** a2) {
    Functor_141ca8540 functor;
    functor.m_o0 = &DAT_142c54408;
    functor.m_o8 = pThis;
    uint32_t cap = *(uint32_t*)pThis & 0x7FFFFFFFU;
    uint32_t idx = BSTArrayBase_AddUninitialized((char*)pThis + 0x30, &functor, cap, 8);
    if (idx != 0xFFFFFFFFU) {
        void** arr = (*(uint32_t*)pThis & 0x80000000U) ? (void**)((char*)pThis + 8) : *(void***)((char*)pThis + 8);
        void** slot = &arr[idx];
        if (slot) {
            *slot = *a2;
            void* obj = *a2;
            if (obj) {
                _InterlockedIncrement((long*)((char*)obj + 0x30));
            }
            *slot = obj;
        }
    }
    return idx;
}
}   // namespace f4m_141ca8540

// @f4 0x141ca85c0
// QueuedChildren::Add   queuedfiles.cpp:39
namespace f4m_141ca85d0 {
extern "C" void BSTArray_Add(void* self);

struct RefCounted_141ca85d0 {
    virtual void Release(uint32_t flags);
    uint8_t unk08[0x28];
    volatile long refCount;
};

extern "C" void QueuedChildren_Add(void* self, RefCounted_141ca85d0** slot)
{
    if (*slot != nullptr) {
        BSTArray_Add(reinterpret_cast<uint8_t*>(self) + 8);
    }
    RefCounted_141ca85d0* obj = *slot;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            obj->Release(1);
        }
    }
}
}   // namespace f4m_141ca85d0

// @f4 0x141ca8610
// BSTArray<NiPointer<QueuedFile>,BSTSmallArrayHeapAllocator<40> >::AddUninitialized   bstarray.inl:731
namespace f4m_141ca8620 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x28>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x28> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_141ca8620

// @f4 0x141ca8650
// BSTArray<NiPointer<QueuedFile>,BSTSmallArrayHeapAllocator<40> >::Clear   bstarray.inl:1188
namespace f4m_141ca8660 {
// src: PC_PDB_2019 0x141ca8660
// void BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40> >::Clear(bool abFreeMemory)
// (BSMain/QueuedFiles.cpp): releases the queued files and, when asked, frees the storage.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (QueuedFile, reduced: reference count at +0x30)
class QueuedFile
{
public:
    virtual ~QueuedFile();

    char unk08[0x30 - 0x08];
    volatile long uiRefCount;   // 30
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object) {
            long count = _InterlockedDecrement(&object->uiRefCount);
            if (count == 0)
                delete object;
        }
    }

    T* m_pObject;
};

template void BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40> >::Clear(bool abFreeMemory);
}   // namespace f4m_141ca8660

// @f4 0x141ca86e0
// BSTArray<NiPointer<QueuedFile>,BSTSmallArrayHeapAllocator<40> >::DestructItems   bstarray.inl:1452
namespace f4m_141ca86f0 {
struct RefCountedObject
{
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

struct RefHandleArray_141ca86f0
{
    uint32_t flags;
    RefHandleArray_141ca86f0* unk04;
    RefCountedObject** items;
};

void BSTArray_DestructItems(RefHandleArray_141ca86f0* array, uint32_t startIndex, uint32_t count)
{
    RefHandleArray_141ca86f0* storage = (array->flags & 0x80000000) ? (RefHandleArray_141ca86f0*)&array->unk04 : array->unk04;
    RefCountedObject** slot = (RefCountedObject**)((char*)storage + 0) + startIndex;
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedObject* object = slot[i];
        if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
            object->unk00(1);
    }
}
}   // namespace f4m_141ca86f0

// @f4 0x141ca87b0
// QueuedFile::SetParent   queuedfiles.cpp:55
namespace f4m_141ca87c0 {
struct Counted141ca87c0 {
    virtual ~Counted141ca87c0();

    uint8_t unk08[0x28];
    volatile long refCount;
};

struct Owner141ca87c0 {
    uint8_t unk00[0x48];
    Counted141ca87c0* object;
};

void QueuedFile_AddChild(Counted141ca87c0* object, Owner141ca87c0* owner);

// Replaces the owner's counted object and attaches the new one to the owner.
void QueuedFile_SetParent(Owner141ca87c0* owner, Counted141ca87c0* object)
{
    Counted141ca87c0* old = owner->object;
    if (old != object) {
        if (object)
            _InterlockedIncrement(&object->refCount);
        owner->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    if (owner->object)
        QueuedFile_AddChild(owner->object, owner);
}
}   // namespace f4m_141ca87c0
