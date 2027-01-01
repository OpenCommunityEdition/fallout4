#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <vector>
#include <new>

// @f4 0x1426ba550
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VLegalDocument@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback
namespace f4m_1426ba560 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter);
}
}   // namespace f4m_1426ba560

// @f4 0x1426ba580
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VLegalDocument@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback
namespace f4m_1426ba590 {
extern "C" void* (*impl_Memory_s_allocator)(size_t);
extern "C" void impl_UniquePtrFactory_Create(void* dst, void* ptr);

namespace bnet {

class FileChunk;
class HttpResponseInfo;
class LegalDocument;

template <class T>
class UniquePtr {
public:
    T* ptr;
    UniquePtr(T* p);
    ~UniquePtr();
};

struct SubStruct {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t pad[0x1ff];

    SubStruct() : unk00(0), unk08(0) {}
};

struct TimerStruct {
    uint64_t unk18;  // +0x18
    uint64_t unk20;  // +0x20
    uint64_t unk28;  // +0x28
    int64_t unk30;   // +0x30
    uint64_t pad38;

    TimerStruct() : unk18(0), unk20(0), unk28(0), unk30(-1) {}
};

template <class R, class Arg>
class Callback {
public:
    virtual ~Callback() {}

    uint64_t unk08;  // +0x08
    uint8_t unk10;   // +0x10
    uint8_t pad11[7];
    TimerStruct timer; // +0x18
    SubStruct sub1;  // +0x40
    uint64_t pad248;
    SubStruct sub2;  // +0x250

    Callback(const Callback& other)
        : unk08(other.unk08),
          unk10(other.unk10) {}
};

template <class Base, class T>
class CallbackBind : public Base {
public:
    uint64_t unk458; // +0x458
    uint64_t unk460; // +0x460

    CallbackBind(const CallbackBind& other)
        : Base(other), unk458(other.unk458), unk460(other.unk460) {}

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }
    void operator delete(void*) {}
};

} // namespace bnet

typedef bnet::Callback<bnet::UniquePtr<bnet::FileChunk>, bnet::HttpResponseInfo> CallbackType;
typedef bnet::CallbackBind<CallbackType, bnet::LegalDocument> CallbackBindType;

template <>
bnet::UniquePtr<CallbackType>::UniquePtr(CallbackType* p) {
    impl_UniquePtrFactory_Create(this, p);
}

// src: placeholder (unknown symbol)
bnet::UniquePtr<CallbackType> bnet_CallbackFactory_Create(const CallbackBindType* src) {
    return bnet::UniquePtr<CallbackType>(new CallbackBindType(*src));
}
}   // namespace f4m_1426ba590

// @f4 0x1426ba640
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VLegalDocument@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@V?
namespace f4m_1426ba650 {
void* impl_Memory_New(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create(void* self, void* value);

void* bnet_CallbackFactory_Create_2(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create(self, value);
    return self;
}
}   // namespace f4m_1426ba650

// @f4 0x1426ba670
// ??$Create@VLegalDocumentContent@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VLegalDocumentContent@bnet@@@2@PEAVLegalDocumentContent@2@@Z
namespace f4m_1426ba680 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter_2(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create_2(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter_2);
}
}   // namespace f4m_1426ba680

// @f4 0x1426ba6c0
// ??$Delete@V?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VLegalDocument@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@V?$UniquePtr@VFileCh
namespace f4m_1426ba6d0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426ba6d0

// @f4 0x1426ba6f0
// ??$Delete@VLegalDocumentContent@bnet@@@Memory@_impl@bnet@@SAXPEAVLegalDocumentContent@2@@Z
namespace f4m_1426ba700 {
extern void* DAT_1465a34c0;

void impl_PooledBuffer_clear(void* apArg1);

void impl_Memory_Delete_2(void* apArg1)
{
    if (apArg1 != 0)
    {
        impl_PooledBuffer_clear(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426ba700

// @f4 0x1426ba720
// ??$Deleter@V?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VLegalDocument@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@V?$UniquePtr@VFileC
namespace f4m_1426ba730 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426ba730

// @f4 0x1426ba750
// ??$Deleter@VLegalDocumentContent@bnet@@@Memory@_impl@bnet@@SAXPEAVLegalDocumentContent@2@@Z
namespace f4m_1426ba760 {
extern void* DAT_1465a34c0;

void impl_PooledBuffer_clear(void* apArg1);

void impl_Memory_Deleter_2(void* apArg1)
{
    if (apArg1 != 0)
    {
        impl_PooledBuffer_clear(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426ba760

// @f4 0x1426ba780
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VLegalDocument@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@V?$UniquePtr@VFil
namespace f4m_1426ba790 {
extern "C" void* (*impl_Memory_s_allocator)(size_t size);

namespace bnet {

template <class T> class UniquePtr;
class FileChunk;
class HttpResponseInfo;
class LegalDocument;

// src: PDB 1.10.155
template <class Result, class Info>
class Callback
{
public:
    struct RequestSlot
    {
        RequestSlot() : token(0), id(-1) {}
        void* token;    // 0x28
        int64_t id;     // 0x30
    };

    Callback(const Callback& other)
        : m_target(other.m_target), m_ownsTarget(other.m_ownsTarget),
          m_requestChunk(0), m_requestOwner(0),
          m_responseData(0), m_responseReady(false),
          m_responseSize(0), m_responseComplete(false) {}
    virtual ~Callback();
    virtual void Invoke(Info& info);

private:
    void* m_target;                 // 0x08
    bool m_ownsTarget;              // 0x10
    void* m_requestChunk;           // 0x18
    void* m_requestOwner;           // 0x20
    RequestSlot m_slot;             // 0x28
    int32_t m_queueSlot;            // 0x38
    void* m_responseData;           // 0x40
    bool m_responseReady;           // 0x48
    char m_requestBuffer[0x200];    // 0x50
    size_t m_responseSize;          // 0x250
    bool m_responseComplete;        // 0x258
    char m_responseBuffer[0x1f8];   // 0x260
};

// src: PDB 1.10.155
template <class Bound, class Bind>
class CallbackBind : public Bound
{
public:
    CallbackBind(const CallbackBind& other)
        : Bound(other), m_boundObject(other.m_boundObject), m_boundHandler(other.m_boundHandler) {}
    virtual ~CallbackBind();

    static void* operator new(size_t bytes) throw() { return impl_Memory_s_allocator(bytes); }
    static void operator delete(void* memory) {}

private:
    void* m_boundObject;    // 0x458
    void* m_boundHandler;   // 0x460
};

namespace _impl {

class Memory
{
public:
    template <class T>
    static T* New(const T& value);
};

template <class T>
T* Memory::New(const T& value)
{
    return new T(value);
}

} // namespace _impl
} // namespace bnet

typedef bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>, bnet::HttpResponseInfo>, bnet::LegalDocument> LegalDocumentCallback;

template LegalDocumentCallback* bnet::_impl::Memory::New<LegalDocumentCallback>(const LegalDocumentCallback& value);
}   // namespace f4m_1426ba790

// @f4 0x1426ba820
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VLegalDocument@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@V?$UniquePtr@VFileCh
namespace f4m_1426ba830 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14303b4d8[];
    extern void* DAT_14306f3a0[];
}

struct _1426ba830_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1426ba830_MovePair(_1426ba830_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1426ba830_Sub1 {
    uint64_t m00;
    _1426ba830_Sub1() : m00((uint64_t)-1) {}
};

struct _1426ba830_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426ba830_Sub2() : m00(0), m08(0) {}
};

struct _1426ba830_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426ba830_MovePair mp;
    uint64_t p28;
    _1426ba830_Sub1 s1;
    uint8_t pad38[8];
    _1426ba830_Sub2 s2;
    uint8_t pad50[0x200];
    _1426ba830_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _1426ba830_Base(_1426ba830_Base& o)
        : vtbl(DAT_14303b4d8), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1426ba830_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _1426ba830_CallbackWrapper : public _1426ba830_Base {
    _1426ba830_Tail tail;

    _1426ba830_CallbackWrapper(_1426ba830_CallbackWrapper& o)
        : _1426ba830_Base(o)
    {
        vtbl = DAT_14306f3a0;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _1426ba830_CallbackWrapper* MoveClone();
};

_1426ba830_CallbackWrapper* _1426ba830_CallbackWrapper::MoveClone() {
    return new _1426ba830_CallbackWrapper(*this);
}
}   // namespace f4m_1426ba830

// @f4 0x1426ba8d0
// ??$New@VFileDownloader@bnet@@PEBDPEAEAEB_KV?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VLegalDocument@2@@2@VOnOperationCompleted@2@AEBUPlatformInfo@Conne
namespace f4m_1426ba8e0 {
typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
extern AllocateFn impl_Memory_s_allocator;

inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

namespace bnet_FileDownloader_ctor {
struct Downloader {
    char storage[0x408];
    Downloader(__int64 first, __int64 second, __int64 third, __int64 fourth, __int64 fifth, __int64 sixth);
};
}

__int64 impl_Memory_New_2(__int64* firstArg, __int64* secondArg, __int64* thirdArg, __int64 fourthArg, __int64 fifthArg, __int64 sixthArg)
{
    void* memory = (void*)impl_Memory_s_allocator(0x408);
    return (__int64)new (memory) bnet_FileDownloader_ctor::Downloader(*firstArg, *secondArg, *thirdArg, fourthArg, fifthArg, sixthArg);
}
}   // namespace f4m_1426ba8e0

// @f4 0x1426ba970
// ??$New@VLegalDocumentContent@bnet@@@Memory@_impl@bnet@@SAPEAVLegalDocumentContent@2@XZ
namespace f4m_1426ba980 {
extern void* (*impl_Memory_s_allocator)(size_t size);
extern char bnet_LegalDocumentContent_s_fixedPool[];
struct Block_1426ba980 {
    void* type;  // 00
    void* a;     // 08
    void* b;     // 10
    void* c;     // 18
    bool flag;   // 20
};

// Sets up the block for the type at 0x1466a4cf0.
inline Block_1426ba980* InitBlock_1426ba980(Block_1426ba980* block)
{
    block->type = bnet_LegalDocumentContent_s_fixedPool;
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->flag = false;
    return block;
}

// Allocates a block for the type at 0x1466a4cf0 through the function at 0x1465a34b8.
Block_1426ba980* impl_Memory_New_3()
{
    void* memory = impl_Memory_s_allocator(0x28);
    return memory ? InitBlock_1426ba980(static_cast<Block_1426ba980*>(memory)) : 0;
}
}   // namespace f4m_1426ba980

// @f4 0x1426ba9b0
// ??$StaticCast@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VLegalDocument@2@@
namespace f4m_1426ba9c0 {
namespace bnet {

class BaseTarget_1426ba9c0 {};
class DerivedSource_1426ba9c0 : public BaseTarget_1426ba9c0 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_1426ba9c0> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_1426ba9c0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426ba9c0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426ba9c0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426ba9c0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426ba9c0>(static_cast<bnet::BaseTarget_1426ba9c0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426ba9c0

// @f4 0x1426ba9e0
// ??$StaticCast@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VLegalDocument@2@@
namespace f4m_1426ba9f0 {
struct Request1426ba9f0;
// The completion callback.
void impl_Memory_Deleter_3(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request1426ba9f0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426ba9f0 {
    Request1426ba9f0* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_3 as its callback.
Request1426ba9f0* Request1426ba9f0::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_3, context, 0);
    return this;
}
}   // namespace f4m_1426ba9f0

// @f4 0x1426bac10
// ??1?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VLegalDocument@2@@bnet@@UEAA@XZ
namespace f4m_1426bac20 {
struct CallbackBase_1426bac20 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1426bac20() {}
};

struct Callback_1426bac20 : public CallbackBase_1426bac20 {
    virtual ~Callback_1426bac20();
};

// src: PDB 1.10.155
Callback_1426bac20::~Callback_1426bac20() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1426bac20

// @f4 0x1426bac60
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VLegalDocument@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_1426bac70 {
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
}   // namespace f4m_1426bac70

// @f4 0x1426bacc0
// ??4?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1426bacd0 {
struct CallbackOwnedPointer1426bacd0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1426bacd0* MoveCallbackOwnedPointer_1426bacd0(CallbackOwnedPointer1426bacd0* destination, CallbackOwnedPointer1426bacd0* source)
{
    const CallbackOwnedPointer1426bacd0::Release sourceRelease = source->release;
    const CallbackOwnedPointer1426bacd0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1426bacd0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1426bacd0

// @f4 0x1426bad30
// ??4?$UniquePtr@VLegalDocumentContent@bnet@@@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1426bad40 {
struct CallbackOwnedPointer1426bad40 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1426bad40* MoveCallbackOwnedPointer_1426bad40(CallbackOwnedPointer1426bad40* destination, CallbackOwnedPointer1426bad40* source)
{
    const CallbackOwnedPointer1426bad40::Release sourceRelease = source->release;
    const CallbackOwnedPointer1426bad40::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1426bad40::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1426bad40

// @f4 0x1426badb0
// ??_G?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VLegalDocument@2@@bnet@@UEAAPEAXI@Z
namespace f4m_1426badc0 {
// src: placeholder name FUN_1426badb0 (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x1426badc0)
// Store the Callback vtable, run the bound function once if one is set and clear its argument, store the
// BaseCallback vtable, and free the object when the delete flag is set.
extern void *DAT_14303b4d8;
extern void *DAT_143038348;
void FreeDefaultAlignedAllocation(void *memory);

struct BoundFunction {
	void *argument;
	void (*function)(void *argument);
	~BoundFunction()
	{
		if (function)
			function(argument);
		argument = 0;
	}
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &DAT_143038348; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundFunction bound;
};

void *FUN_1426badb0(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14303b4d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_1426badc0

// @f4 0x1426bae20
// ??_GLegalDocumentContent@bnet@@QEAAPEAXI@Z
namespace f4m_1426bae30 {
void impl_PooledBuffer_clear(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426bae20(void* apArg1, int apArg2)
{
    impl_PooledBuffer_clear(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426bae30

// @f4 0x1426bae50
// ?Call@?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VLegalDocument@2@@bnet@@UEAAXXZ
namespace f4m_1426bae60 {
typedef void (*ChunkDeleter)(void* chunk);

struct FileChunkPtr
{
    void* chunk;
    ChunkDeleter deleter;

    FileChunkPtr() : chunk(0), deleter(0) {}
    __forceinline void Take(FileChunkPtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.chunk;
        other.chunk = 0;
        chunk = takenPtr;
    }
    ~FileChunkPtr()
    {
        if (deleter)
            deleter(chunk);
    }
    void Reset()
    {
        if (deleter)
            deleter(chunk);
        chunk = 0;
    }
};

typedef void (*ResultHandler)(void* context, void* request, FileChunkPtr* chunk, void* responseInfo, void* document);

struct LegalDocumentCallbackBind
{
    void* vtable;
    void* request;
    bool cancelled;
    FileChunkPtr chunk;
    void* responseInfo;
    char document[0x428];
    void* handlerContext;
    ResultHandler handler;

    void bnet_CallbackBind_Call();
};

void LegalDocumentCallbackBind::bnet_CallbackBind_Call()
{
    void* info = responseInfo;
    if (!cancelled)
    {
        FileChunkPtr discarded;
        discarded.Take(chunk);
        discarded.Reset();
    }
    handler(handlerContext, request, &chunk, info, document);
}
}   // namespace f4m_1426bae60

// @f4 0x1426baee0
// ?Clone@?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VLegalDocument@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpRespo
namespace f4m_1426baef0 {
class CallbackBind_1426baef0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426baef0Ptr
{
public:
    ~CallbackBind_1426baef0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426baef0* m_ptr;
    void (*m_deleter)(CallbackBind_1426baef0*);
};

CallbackBind_1426baef0Ptr bnet_CallbackFactory_Create(const CallbackBind_1426baef0& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_1426baef0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426baef0.
class CallbackBind_1426baef0
{
public:
    virtual bnet_UniquePtr_dtor_2 Clone() const;
};

// src: PDB 1.10.155 0x1426baef0
bnet_UniquePtr_dtor_2 CallbackBind_1426baef0::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_1426baef0

// @f4 0x1426bb1c0
// ?DownloadContent@LegalDocument@bnet@@QEAA?AVAsyncOperationProxy@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_1426bb1d0 {
struct Delegate { void* pValue; void* pCallback; };
struct Event { int iCode; Delegate kDelegate; };
class EventSink { public: virtual void Process(Delegate* apDelegate); };
struct ManagerBase { char unk00[0x10]; EventSink kSink; };
struct Source { char unk00[0x120]; char kField[1]; };
extern ManagerBase* bnet_g_bnet;
Source* bnet_LegalDocument_CreateDownloader(void* a, void* b) throw();
Delegate* impl_UniquePtrFactory_Create_3(Delegate* apDelegate, void* aValue) throw();
void bnet_AsyncOperationProxy_ctor(void* a, void* b) throw();
// src: PC_PDB_2019 0x1426bb1d0
void* bnet_LegalDocument_DownloadContent(void* a, void* b, void* c)
{
    Event e;
    e.iCode = 0;
    Source* p = bnet_LegalDocument_CreateDownloader(a, c);
    ManagerBase* m = bnet_g_bnet;
    Delegate* d = impl_UniquePtrFactory_Create_3(&e.kDelegate, p);
    m->kSink.Process(d);
    bnet_AsyncOperationProxy_ctor(b, p ? (void*)p->kField : 0);
    return b;
}
}   // namespace f4m_1426bb1d0

// @f4 0x1426bb250
// ?MakePtr@?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VLegalDocument@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpRes
namespace f4m_1426bb260 {
class CallbackBind_1426bb260;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426bb260Ptr
{
public:
    ~CallbackBind_1426bb260Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426bb260* m_ptr;
    void (*m_deleter)(CallbackBind_1426bb260*);
};

CallbackBind_1426bb260Ptr bnet_CallbackFactory_Create_2(CallbackBind_1426bb260& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_1426bb260Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426bb260.
class CallbackBind_1426bb260
{
public:
    virtual bnet_UniquePtr_dtor_2 MakePtr();
};

// src: PDB 1.10.155 0x1426bb260
bnet_UniquePtr_dtor_2 CallbackBind_1426bb260::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_1426bb260

// @f4 0x1426bb2b0
// ?OnChunkDownloaded@LegalDocument@bnet@@AEAAX_K$$QEAV?$UniquePtr@VFileChunk@bnet@@@2@W4BNetError@2@AEBVHttpResponseInfo@2@@Z
namespace f4m_1426bb2c0 {
extern const unsigned __int64 bnet_FileChunk_UNKNOWN_SIZE;

namespace bnet_std
{
struct void_t
{
};
}

namespace bnet
{
// The callback passes the error on as a 64-bit value.  // src: PDB 1.10.155
enum BNetError : __int64;

struct HttpResponseInfo
{
    int m_status;
    int m_code;
    char m_serverMessage[544];
    char m_additionalInformation[544];
};

template<class T> class UniquePtr
{
public:
    UniquePtr(UniquePtr&& kOther) : pObject(kOther.pObject), pDeleter(kOther.pDeleter)
    {
        kOther.pObject = 0;
        kOther.pDeleter = 0;
    }
    ~UniquePtr()
    {
        if (pDeleter)
            pDeleter(pObject);
        pObject = 0;
    }
    T* operator->() const { return pObject; }

    T* pObject;
    void (*pDeleter)(T*);
};

// Slots from the callback base vtable (slot 1 is the call entry point).
class BaseCallback
{
public:
    virtual ~BaseCallback();
    virtual void Call();
};

template<class Result, class Info> class Callback : public BaseCallback
{
public:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    BNetError m_error;
    Info m_status;
};

namespace ta { struct ThreadSafe; }

template<class T> class IProducerConsumerQueue
{
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void Enqueue(T&& kItem);
};

template<class T, class Policy> class ProducerConsumerQueue : public IProducerConsumerQueue<T> {};

namespace _impl
{
template<class T> class StdAllocator
{
};

struct IPool;
struct SharedMutex;

struct PooledBuffer
{
    IPool* m_pool;
    unsigned char* m_buffer;
    unsigned __int64 m_size;
    unsigned __int64 m_allocatedSize;
    bool m_usingPool;

    void impl_PooledBuffer_resize(unsigned __int64 uiNewSize);
};

namespace _detail
{
template<class Char, unsigned Capacity, bool Overflow, bool Terminate, class Allocator> class FixedString
{
public:
    std::vector<Char> m_dynamicBuffer;
    unsigned __int64 m_length;
    Char m_buffer[Capacity];
};
}

template<unsigned Capacity, bool Overflow, bool Terminate, class Allocator>
class FixedString : public _detail::FixedString<char, Capacity, Overflow, Terminate, Allocator>
{
};
}

class IDownloader;

struct FileChunk
{
    IDownloader* m_fileDownloader;
    _impl::SharedMutex* m_fileDownloaderMutex;
    unsigned char* m_buffer;
    unsigned __int64 m_bytesRead;
    unsigned __int64 m_bytesToRead;
    bool m_chunkRequested;

    bool IsDownloadCompleted() const
    {
        if (m_bytesToRead == bnet_FileChunk_UNKNOWN_SIZE)
            return m_bytesRead == 0;
        return m_bytesToRead == 0;
    }

    BNetError bnet_FileChunk_GetNextChunk(unsigned char* pucBuffer, unsigned __int64 uiSize);
};

struct LegalDocumentContent
{
    _impl::PooledBuffer m_buffer;
};

// src: PDB 1.10.155 bnet::Network: the callback queue is at 0x3b0.
class Network
{
public:
    char m_unknown000[0x3b0];
    ProducerConsumerQueue<UniquePtr<BaseCallback>, ta::ThreadSafe> callbacks;
};

// src: PDB 1.10.155 bnet::Network instance
extern Network* bnet_g_bnet;

// src: PDB 1.10.155
class LegalDocument
{
    int m_id;
    _impl::FixedString<70, 1, 1, _impl::StdAllocator<char> > m_url;
    _impl::FixedString<32, 1, 1, _impl::StdAllocator<char> > m_type;
    _impl::FixedString<40, 1, 1, _impl::StdAllocator<char> > m_name;
    UniquePtr<LegalDocumentContent> m_docContent;
    bool m_contentDownloaded;
    UniquePtr<Callback<bnet_std::void_t, HttpResponseInfo> > m_contentDownloadCB;
    unsigned __int64 m_totalBytesDownloaded;

public:
    void OnChunkDownloaded(unsigned __int64 uiOperationId, UniquePtr<FileChunk>&& chunk, BNetError error,
        HttpResponseInfo& responseInfo);
};

// src: PDB 1.10.155 0x1426bb2c0 bnet::LegalDocument::OnChunkDownloaded
void LegalDocument::OnChunkDownloaded(unsigned __int64 uiOperationId, UniquePtr<FileChunk>&& chunk,
    BNetError error, HttpResponseInfo& responseInfo)
{
    if (error == BNetError(0))
    {
        m_totalBytesDownloaded += chunk.pObject->m_bytesRead;
        if (chunk->IsDownloadCompleted())
        {
            m_docContent->m_buffer.m_buffer[m_totalBytesDownloaded] = 0;
            m_contentDownloaded = true;
            {
                UniquePtr<BaseCallback> pPosted(
                    reinterpret_cast<UniquePtr<BaseCallback>&&>(m_contentDownloadCB));
                // Q14: the queue address goes through a temporary so the null test is on the address itself.
                struct QRef { IProducerConsumerQueue<UniquePtr<BaseCallback> >* p; } q = { &bnet_g_bnet->callbacks };
                if (q.p)
                    q.p->Enqueue(static_cast<UniquePtr<BaseCallback>&&>(pPosted));
                else
                    pPosted->Call();
            }
        }
        else
        {
            m_docContent->m_buffer.impl_PooledBuffer_resize(m_totalBytesDownloaded + 51201);
            chunk->bnet_FileChunk_GetNextChunk(m_docContent->m_buffer.m_buffer + m_totalBytesDownloaded, 51200);
        }
    }
    else
    {
        m_contentDownloadCB->m_error = error;
        {
            UniquePtr<BaseCallback> pPosted(
                reinterpret_cast<UniquePtr<BaseCallback>&&>(m_contentDownloadCB));
            // Q14: the queue address goes through a temporary so the null test is on the address itself.
            struct QRef { IProducerConsumerQueue<UniquePtr<BaseCallback> >* p; } q = { &bnet_g_bnet->callbacks };
            if (q.p)
                q.p->Enqueue(static_cast<UniquePtr<BaseCallback>&&>(pPosted));
            else
                pPosted->Call();
        }
    }
}
}
}   // namespace f4m_1426bb2c0

// @f4 0x1426bb420
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VLegalDocument@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426bb430 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426bb430
