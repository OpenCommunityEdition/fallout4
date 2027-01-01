#include "f4_common.h"
#include <intrin.h>
#include <winsock2.h>
#include <new>
#include <memory>
#include <vector>
#include <string.h>

// @f4 0x1425f2000
// ??1?$ScopedMutex@VMutex@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_1425f2010 {
struct FUN_1425f2010_Object;
void impl_Mutex_unlock(FUN_1425f2010_Object* object); // releases a reference

// Reasoned: a smart pointer's release (destructor).
struct FUN_1425f2010_Ptr
{
    FUN_1425f2010_Object* object;
    void impl_ScopedMutex_dtor();
};

void FUN_1425f2010_Ptr::impl_ScopedMutex_dtor()
{
    if (object)
        impl_Mutex_unlock(object);
}
}   // namespace f4m_1425f2010

// @f4 0x1425f2010
// ??1?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_9399aef1f3d23d97f9f1ddcffcd7a809>@@@bnet@@@bnet@@QEAA@XZ
namespace f4m_1425f2020 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425f2020

// @f4 0x1425f2050
// ??1?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_d7c73fab7dc6a0b97bfa0a1cf0071488>@@@bnet@@@bnet@@QEAA@XZ
namespace f4m_1425f2060 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_2(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425f2060

// @f4 0x1425f2090
// ??1?$UniquePtr@VHttpTransport@bnet@@@bnet@@QEAA@XZ
namespace f4m_1425f20a0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_3(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425f20a0

// @f4 0x1425f21b0
// ??1?$vector@VBNetErrorResult@bnet@@V?$StdAllocator@VBNetErrorResult@bnet@@@_impl@2@@std@@QEAA@XZ
namespace f4m_1425f21c0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425f21c0

// @f4 0x1425f21e0
// ??1?$vector@_KV?$StdAllocator@_K@_impl@bnet@@@std@@QEAA@XZ
namespace f4m_1425f21f0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_dtor_2(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425f21f0

// @f4 0x1425f2210
// ??1?$weak_ptr@PEAUHINSTANCE__@@@std@@QEAA@XZ
namespace f4m_1425f2220 {
struct RefCounted {
  virtual void Unknown00();
  virtual void Unknown08();
};

struct Holder {
  void *unk00;
  RefCounted *object;
};

void std_weak_ptr_dtor(Holder *holder) {
  RefCounted *object = holder->object;
  if (object) {
    long *count =
        reinterpret_cast<long *>(reinterpret_cast<char *>(object) + 0xc);
    if (_InterlockedDecrement(count) == 0) {
      object->Unknown08();
    }
  }
}
}   // namespace f4m_1425f2220

// @f4 0x1425f2230
// ??1AcquirableFreeLessHeap@bnet@@UEAA@XZ
namespace f4m_1425f2240 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

void bnet_FreeLessHeap_dtor(void* object);

namespace bnet
{

class IHeap
{
public:
    virtual ~IHeap() {}
};

}

struct Member
{
    ~Member()
    {
        bnet_FreeLessHeap_dtor(this);
    }
};

struct Object
{
    bnet::IHeap unknown000;
    Member unknown008;
};

void bnet_AcquirableFreeLessHeap_dtor(Object* object)
{
    object->~Object();
}
}   // namespace f4m_1425f2240

// @f4 0x1425f2260
// ??1ConnectionInfo@bnet@@QEAA@XZ
namespace f4m_1425f2270 {
void ConnectionInfo_Server_dtor();
void eh_vector_destructor_iterator(void*, int, int, void (*)());

void bnet_ConnectionInfo_dtor(void* apArg1)
{
    eh_vector_destructor_iterator(apArg1, 0xa68, 0x14, ConnectionInfo_Server_dtor);
}
}   // namespace f4m_1425f2270

// @f4 0x1425f2280
// ??1IHeap@bnet@@MEAA@XZ
namespace f4m_1425f2290 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14304caf8[];
}

void bnet_IHeap_dtor(void* self)
{
    *(void**)self = DAT_14304caf8;
}
}   // namespace f4m_1425f2290

// @f4 0x1425f2290
// ??1IHttpConnectionProvider@bnet@@MEAA@XZ
namespace f4m_1425f22a0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14304cb18[];
}

void bnet_IHttpConnectionProvider_dtor(void* self)
{
    *(void**)self = DAT_14304cb18;
}
}   // namespace f4m_1425f22a0

// @f4 0x1425f24a0
// ??1NetworkLoopArrayAllocator@Network@bnet@@QEAA@XZ
namespace f4m_1425f24b0 {
void ConnectionInfo_Server_dtor();
void eh_vector_destructor_iterator(void*, int, int, void (*)());

void Network_NetworkLoopArrayAllocator_dtor(void* apArg1)
{
    eh_vector_destructor_iterator(apArg1, 0xa68, 0x14, ConnectionInfo_Server_dtor);
}
}   // namespace f4m_1425f24b0

// @f4 0x1425f24c0
// ??1PlatformNetworkHandler@Network@bnet@@QEAA@XZ
namespace f4m_1425f24d0 {
extern "C" __declspec(dllimport) int __stdcall WSACleanup();

// Keeps Winsock started for the lifetime of the network object.
struct WinsockSession {
    bool started;  // 00

    void Network_PlatformNetworkHandler_dtor();
};

// Shuts Winsock down again if it was started.
void WinsockSession::Network_PlatformNetworkHandler_dtor()
{
    if (started) {
        WSACleanup();
        started = false;
    }
}
}   // namespace f4m_1425f24d0

// @f4 0x1425f24e0
// ??1Server@ConnectionInfo@bnet@@QEAA@XZ
namespace f4m_1425f24f0 {
extern "C" void (*DAT_1465a34c0)(void*);

struct FUN_1425f24f0_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[0x108];
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint8_t unk138[0x110];
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
};

extern "C" void ConnectionInfo_Server_dtor(FUN_1425f24f0_Struct* self)
{
    uint64_t* p248 = &self->unk248;
    if (*p248 != 0) {
        DAT_1465a34c0(reinterpret_cast<void*>(*p248));
        self->unk248 = 0;
        self->unk250 = 0;
        self->unk258 = 0;
    }
    uint64_t* p120 = &self->unk120;
    if (*p120 != 0) {
        DAT_1465a34c0(reinterpret_cast<void*>(*p120));
        self->unk120 = 0;
        self->unk128 = 0;
        self->unk130 = 0;
    }
    uint64_t* p00 = &self->unk00;
    if (*p00 != 0) {
        DAT_1465a34c0(reinterpret_cast<void*>(*p00));
        self->unk00 = 0;
        self->unk08 = 0;
        self->unk10 = 0;
    }
}
}   // namespace f4m_1425f24f0

// @f4 0x1425f2570
// ??1ThreadAllocator@ThreadContainer@Network@bnet@@QEAA@XZ
namespace f4m_1425f2580 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void ThreadContainer_ThreadOptions_dtor(void*);

void ThreadContainer_ThreadAllocator_dtor(Object* apArg1)
{
    ThreadContainer_ThreadOptions_dtor(&apArg1->m10);
}
}   // namespace f4m_1425f2580

// @f4 0x1425f2580
// ??1ThreadContainer@Network@bnet@@QEAA@XZ
namespace f4m_1425f2590 {
extern void Network_ThreadContainer_Join(void*);

struct Holder_1425f1c60 {
    ~Holder_1425f1c60();
};

struct Network_ThreadContainer_dtor : Holder_1425f1c60 {
    ~Network_ThreadContainer_dtor();
};

Network_ThreadContainer_dtor::~Network_ThreadContainer_dtor()
{
    Network_ThreadContainer_Join(this);
}
}   // namespace f4m_1425f2590

// @f4 0x1425f25b0
// ??1ThreadOptions@ThreadContainer@Network@bnet@@QEAA@XZ
namespace f4m_1425f25c0 {
// ThreadContainer_ThreadOptions_dtor is the compiler's destructor for the small-value pair that Network_ThreadContainer_ctor builds on
// its stack (ThreadContainer_ThreadOptions_ctor constructs it, this frees it).  src: reasoned name (caller/copy constructors)
//
// Each member is a small vector: begin/end/capacityEnd pointers for a heap block, a 64-bit element
// count, and an inline buffer that is used while begin == end.  The destructor drops the heap block
// through the engine's global block free.  src: reasoned name (the copy routines' inline/heap test)
extern void (*DAT_1465a34c0)(void*);

struct Vec8 {
    void* begin;
    void* end;
    void* cap;
    uint64_t count;
    uint64_t items[4];

    ~Vec8() {
        if (begin != end)
            end = begin;
        count = 0;
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            cap = 0;
        }
    }
};

struct Vec4 {
    void* begin;
    void* end;
    void* cap;
    uint64_t count;
    uint32_t items[8];

    ~Vec4() {
        if (begin != end)
            end = begin;
        count = 0;
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            cap = 0;
        }
    }
};

struct SmallVecPair {
    Vec8 a;
    Vec4 b;
    ~SmallVecPair();
};

SmallVecPair::~SmallVecPair()
{
}
}   // namespace f4m_1425f25c0

// @f4 0x1425f2630
// ??1_Ref_count_base@std@@UEAA@XZ
namespace f4m_1425f2640 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14304caa8[];
}

void std_Ref_count_base_dtor(void* self)
{
    *(void**)self = DAT_14304caa8;
}
}   // namespace f4m_1425f2640

// @f4 0x1425f2640
// ??1__QueueInternal_ThreadSafe@?$ProducerConsumerQueue@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@QEAA@XZ
namespace f4m_1425f2650 {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void std_vector_Tidy(Object* obj);
void impl_Mutex_dtor(Object* obj);

void ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor(Object* obj)
{
    std_vector_Tidy(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    impl_Mutex_dtor(obj);
}
}   // namespace f4m_1425f2650

// @f4 0x1425f2670
// ??4?$FixedVector@H$03$00V?$StdAllocator@H@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_1425f2680 {
// src: reasoned name unknown; kept as the placeholder.
// Assignment of a small-buffer array of 32-bit values: the heap part is copied by std_vector_op_assign, and when the source
// keeps its values inline those are copied element by element.

struct SmallArray1425f2680
{
    uint32_t* first;
    uint32_t* last;
    uint32_t* end;
    size_t count;
    uint32_t local[1];

    void std_vector_op_assign(const SmallArray1425f2680& other);
    SmallArray1425f2680& impl_FixedVector_op_assign(const SmallArray1425f2680& other);
};

SmallArray1425f2680& SmallArray1425f2680::impl_FixedVector_op_assign(const SmallArray1425f2680& other)
{
    if (first != last)
        last = first;
    count = 0;
    std_vector_op_assign(other);
    if (other.first == other.last)
    {
        for (size_t i = 0; i < other.count; ++i)
            new (&local[i]) uint32_t(other.local[i]);
    }
    count = other.count;
    return *this;
}
}   // namespace f4m_1425f2680

// @f4 0x1425f26f0
// ??4?$FixedVector@_K$03$00V?$StdAllocator@_K@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_1425f2700 {
// Element block that lives inside the owning object.
struct InlineArray {
    void* data;           // 0x00
    void* storage;        // 0x08
    uint32_t capacity;    // 0x10
    uint32_t unused;      // 0x14
    uint64_t count;       // 0x18
    uint64_t items[1];    // 0x20
};

void std_vector_op_assign_2(InlineArray* self, const InlineArray* src);

InlineArray* impl_FixedVector_op_assign_2(InlineArray* self, const InlineArray* src)
{
    if (self->data != self->storage)
        self->storage = self->data;
    self->count = 0;
    std_vector_op_assign_2(self, src);
    if (src->data == src->storage) {
        for (uint64_t i = 0; i < src->count; ++i)
            new (&self->items[i]) uint64_t(src->items[i]);
    }
    self->count = src->count;
    return self;
}
}   // namespace f4m_1425f2700

// @f4 0x1425f2770
// ??4?$UniquePtr@VBaseCallback@bnet@@@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1425f2780 {
struct CallbackOwnedPointer1425f2780 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425f2780* MoveCallbackOwnedPointer_1425f2780(CallbackOwnedPointer1425f2780* destination, CallbackOwnedPointer1425f2780* source)
{
    const CallbackOwnedPointer1425f2780::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425f2780::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425f2780::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425f2780

// @f4 0x1425f2890
// ??4?$vector@HV?$StdAllocator@H@_impl@bnet@@@std@@QEAAAEAV01@AEBV01@@Z
namespace f4m_1425f28a0 {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}
}

extern void* (*impl_Memory_s_allocator)(unsigned long long a_size);
extern void (*DAT_1465a34c0)(void* a_ptr);

template <>
inline void bnet::_impl::StdAllocator<int>::deallocate(int* ptr, size_t)
{
    DAT_1465a34c0(ptr);
}

typedef std::vector<int, bnet::_impl::StdAllocator<int> > IntVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<int> > IntAlloc;

int* std_Copy_impl(int* first, int* last, int* dest);
int* std_Uninit_copy(int* first, int* last, int* dest, IntAlloc& al,
                             std::_Scalar_ptr_iterator_tag tag);

inline int* _Uninit_copy(int* first, int* last, int* dest, IntAlloc& al,
                                   std::_Scalar_ptr_iterator_tag tag)
{
    return std_Uninit_copy(first, last, dest, al, tag);
}

struct IntVectorAssign : IntVec
{
    bool std_vector_Buy(size_t count);
    IntVectorAssign& std_vector_op_assign(const IntVectorAssign& _Right);
};

IntVectorAssign& IntVectorAssign::std_vector_op_assign(const IntVectorAssign& _Right)
{
    if (this != &_Right)
    {
        if (_Right.empty())
        {
            clear();
        }
        else if (_Right.size() <= size())
        {
            std::_Copy_impl(_Right._Myfirst, _Right._Mylast, this->_Myfirst, std::_Ptr_cat(_Right._Myfirst, this->_Myfirst));
            this->_Mylast = this->_Myfirst + _Right.size();
        }
        else if (_Right.size() <= capacity())
        {
            int* _Ptr = _Right._Myfirst + size();
            std_Copy_impl(_Right._Myfirst, _Ptr, this->_Myfirst);
            _Alty _Alval(this->_Getal());
            this->_Mylast = _Uninit_copy(_Ptr, _Right._Mylast, this->_Mylast, _Alval, std::_Scalar_ptr_iterator_tag());
        }
        else
        {
            if (this->_Myfirst != 0)
            {
                _Alty _Alval(this->_Getal());
                _Alval.deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
            }
            if (std_vector_Buy(_Right.size()))
            {
                _Alty _Alval(this->_Getal());
                try
                {
                    this->_Mylast = _Uninit_copy(_Right._Myfirst, _Right._Mylast, this->_Myfirst, _Alval, std::_Scalar_ptr_iterator_tag());
                }
                catch (...)
                {
                    _Tidy();
                    throw;
                }
            }
        }
    }
    return *this;
}
}   // namespace f4m_1425f28a0

// @f4 0x1425f29c0
// ??4?$vector@_KV?$StdAllocator@_K@_impl@bnet@@@std@@QEAAAEAV01@AEBV01@@Z
namespace f4m_1425f29d0 {
extern "C" {
    extern void (*DAT_1465a34c0)(void*);
}

typedef struct BnetPtrTag {} BnetPtrTag;
typedef struct BnetPtrAlloc {} BnetPtrAlloc;
struct BnetPtrVector;

extern "C" void** std_Copy_impl_2(void**, void**, void**) throw(...);
extern "C" void** std_Uninit_copy_2(void**, void**, void**, const BnetPtrAlloc&, BnetPtrTag) throw(...);
extern "C" bool std_vector_Buy_2(BnetPtrVector*, size_t) throw(...);
extern "C" void std_vector_Tidy_2(BnetPtrVector*) throw();

inline void** copy_impl(void** _First, void** _Last, void** _Dest) {
    ptrdiff_t _Count = _Last - _First;
    memmove(_Dest, _First, _Count * sizeof(void*));
    return _Dest + _Count;
}

typedef struct BnetPtrVector {
    void** _Myfirst;
    void** _Mylast;
    void** _Myend;

    BnetPtrAlloc _Getal() const {
        return BnetPtrAlloc();
    }

    size_t size() const {
        return (size_t)(_Mylast - _Myfirst);
    }

    size_t capacity() const {
        return (size_t)(_Myend - _Myfirst);
    }

    bool empty() const {
        return _Myfirst == _Mylast;
    }

    void clear() {
        _Mylast = _Myfirst;
    }
} BnetPtrVector;

// src: reasoned (std::vector<void*, bnet::_impl::StdAllocator<void*>>::operator= via "vector<T> too long" in std_vector_Buy_2 and DAT_1465a34c0)
BnetPtrVector& std_vector_op_assign_2(BnetPtrVector* self, const BnetPtrVector& _Right) {
    if (self != &_Right) {
        if (_Right.empty()) {
            self->clear();
        } else {
            size_t rsize = _Right.size();
            if (rsize <= self->size()) {
                copy_impl(_Right._Myfirst, _Right._Mylast, self->_Myfirst);
                self->_Mylast = self->_Myfirst + _Right.size();
            } else if (rsize <= self->capacity()) {
                void** _Ptr = _Right._Myfirst + self->size();
                std_Copy_impl_2(_Right._Myfirst, _Ptr, self->_Myfirst);
                self->_Mylast = std_Uninit_copy_2(_Ptr, _Right._Mylast, self->_Mylast, self->_Getal(), BnetPtrTag());
            } else {
                if (self->_Myfirst != 0) {
                    DAT_1465a34c0(self->_Myfirst);
                }
                if (std_vector_Buy_2(self, _Right.size())) {
                    try {
                        self->_Mylast = std_Uninit_copy_2(_Right._Myfirst, _Right._Mylast, self->_Myfirst, self->_Getal(), BnetPtrTag());
                    } catch (...) {
                        std_vector_Tidy_2(self);
                        throw;
                    }
                }
            }
        }
    }
    return *self;
}
}   // namespace f4m_1425f29d0
