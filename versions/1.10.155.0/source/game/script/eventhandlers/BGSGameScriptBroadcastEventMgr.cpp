#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include <atomic>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x1412e8930
// GameScript::Internal::BroadcastEventManager::BroadcastEventManager   bgsgamescriptbroadcasteventmgr.cpp:30
namespace f4m_1412e8940 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

namespace GameScript {
namespace Internal {
// Keeps the scripts registered for broadcast events.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BroadcastEventManager {
public:
    BroadcastEventManager();

    BSReadWriteLock lock;
    BSTArray events;
};

// src: modding community (Buffout 4 PDB)
BroadcastEventManager::BroadcastEventManager()
{
}
}
}
}   // namespace f4m_1412e8940

// @f4 0x1412e8a10
// GameScript::Internal::BroadcastEventManager::SaveGame   bgsgamescriptbroadcasteventmgr.cpp:45
namespace f4m_1412e8a20 {
// Acquires a thread-affine reference to the object.  src: reasoned name
extern "C" void BSSpinLock_Lock(void* object, uint32_t flags);

// Ensures the stream buffer has room for the requested write.  src: reasoned name
extern "C" int BSStorage_PrepareStreamBuffer(void* stream, uint32_t size);

// Notifies the stream listeners after a successful write.  src: reasoned name
extern "C" void BSTArray_ForEach(void* target, void* params);

// The stream's write pointer.  src: reasoned name
struct StreamBuffer {
    char pad00[0x10];
    uint8_t* writePtr;  // 0x10
};

// The stream: vtable, buffer at 0x10 and the memory-buffer flag at 0x18.  src: reasoned name
struct Stream {
    void** vtable;        // 0x00
    char pad08[8];
    StreamBuffer* buffer; // 0x10
    uint8_t flag18;       // 0x18
};

// The stream's write method at slot 5.  src: reasoned name
struct StreamVtable {
    void (*unknown00[5])();
    int (*Write)(Stream* self, uint32_t size, void* data);  // 0x28
};

// The listener notification parameters.  src: reasoned name
struct NotifyParams {
    bool* flag;    // 0x00
    void* stream;  // 0x08
    void* arg;     // 0x10
};

// A thread-affine reference-counted object with the value at 0x18.  src: reasoned name
struct ThreadRefObject {
    uint32_t threadId;         // 0x00
    volatile long refCount;    // 0x04
    char target;               // 0x08
    char pad09[0x0f];
    uint32_t value;            // 0x18
};

// Writes the object's value to the stream, notifies the listeners and releases the reference.  src: reasoned name
bool WriteAndRelease(ThreadRefObject* self, void* arg, Stream* stream)
{
    BSSpinLock_Lock(self, 0);

    uint32_t value = self->value;
    bool ok;

    int result;
    if (stream->flag18 != 0 && stream->buffer != NULL)
    {
        result = BSStorage_PrepareStreamBuffer(stream, 4);
        if (result == 0)
        {
            StreamBuffer* buffer = stream->buffer;
            *(uint32_t*)buffer->writePtr = value;
            buffer->writePtr += 4;
        }
    }
    else
    {
        result = ((StreamVtable*)*(void***)stream)->Write(stream, 4, &value);
    }
    ok = (result == 0);

    if (ok)
    {
        NotifyParams params = { &ok, stream, arg };
        BSTArray_ForEach(&self->target, &params);
    }

    bool success = ok;

    long old = self->refCount;
    long next = old - 1;
    if (next == 0)
    {
        self->threadId = next;
        _mm_mfence();
        _InterlockedCompareExchange(&self->refCount, next, old);
    }
    else
    {
        _InterlockedDecrement(&self->refCount);
    }

    return success;
}
}   // namespace f4m_1412e8a20

// @f4 0x1412e91a0
// GameScript::Internal::BroadcastEventManager::RegisterImpl   bgsgamescriptbroadcasteventmgr.cpp:182
namespace f4m_1412e91b0 {
// The engine's dynamic array (only what this unit uses).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& aItem);

    // Returns the index of the first element equal to the item, or -1.
    uint32_t GetItemIndex(const T& aItem) const {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i) {
            if (static_cast<T*>(this->data)[i] == aItem) {
                uiIndex = i;
            }
        }
        return uiIndex;
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    bool operator==(const BSTSmartPointer& aRhs) const { return pObject == aRhs.pObject; }

    T* pObject;
};

namespace BSScript {
class Object;
}

namespace GameScript {
namespace Internal {

class BroadcastEventManager {
private:
    void RegisterImpl(const BSTSmartPointer<BSScript::Object>& aspObject);

    uint64_t uiLock;
    BSTArray<BSTSmartPointer<BSScript::Object> > RegisteredObjects;
};

// Adds the object to the registered list unless it is already there.
// src: PC_PDB_2019 0x1412e91b0
void BroadcastEventManager::RegisterImpl(const BSTSmartPointer<BSScript::Object>& aspObject) {
    if (RegisteredObjects.GetItemIndex(aspObject) == (uint32_t)-1) {
        RegisteredObjects.Add(aspObject);
    }
}

}  // namespace Internal
}  // namespace GameScript
}   // namespace f4m_1412e91b0

// @f4 0x1412e9200
// GameScript::Internal::BroadcastEventManager::UnregisterImpl   bgsgamescriptbroadcasteventmgr.cpp:193
namespace f4m_1412e9210 {
namespace BSScript { class Object; }

struct ObjectSmartPtr
{
    BSScript::Object* pObject;
};

struct ObjectArray
{
    ObjectSmartPtr* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;

    uint32_t Find(const ObjectSmartPtr& arItem) const
    {
        uint32_t uiIndex = 0xFFFFFFFF;
        for (uint32_t i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (pData[i].pObject == arItem.pObject)
                uiIndex = i;
        }
        return uiIndex;
    }
};

void BSTArray_RemoveFast(ObjectArray* apArray, uint32_t auiIndex, uint32_t auiCount);

namespace GameScript { namespace Internal {
class BroadcastEventManager
{
public:
    void UnregisterImpl(const ObjectSmartPtr& apObject);

    char pad0[8];
    ObjectArray kObjects;
};

// src: PC_PDB_2019 0x1412e9210
void BroadcastEventManager::UnregisterImpl(const ObjectSmartPtr& apObject)
{
    uint32_t uiIndex = kObjects.Find(apObject);
    if (uiIndex != 0xFFFFFFFF)
        BSTArray_RemoveFast(&kObjects, uiIndex, 1);
}
}}
}   // namespace f4m_1412e9210

// @f4 0x1412e9280
// <lambda_54439b4d1d3f6dc4c3608b3e9e7cfa5a>::operator()   bgsgamescriptbroadcasteventmgr.cpp:55
namespace f4m_1412e9290 {
extern "C" int BSStorage_PrepareStreamBuffer(void* self, int a);

struct Cls_1412e9290 {
    uint8_t* unk00;
    uint8_t* unk08;
    uint8_t* unk10;
};

struct Sub_1412e9290 {
    uint8_t unk00[0x10];
    uint8_t* unk10;
    uint8_t unk18;
};

extern "C" bool lambda_54439b4d_op_call(Cls_1412e9290* self, void** value)
{
    void* rdx = *value;
    void** vtbl = *reinterpret_cast<void***>(self->unk10);
    void* rax = reinterpret_cast<void*(*)(void*, void*)>(vtbl[8])(self->unk10, rdx);
    Sub_1412e9290* rbx = reinterpret_cast<Sub_1412e9290*>(self->unk08);
    void* local = rax;
    int eax;
    if (rbx->unk18 != 0 && rbx->unk10 != nullptr) {
        eax = BSStorage_PrepareStreamBuffer(rbx, 8);
        if (eax == 0) {
            uint8_t* r8 = rbx->unk10;
            void* rcx = local;
            void** rdx2 = *reinterpret_cast<void***>(r8 + 0x10);
            *rdx2 = rcx;
            *reinterpret_cast<uint8_t**>(r8 + 0x10) += 8;
        }
    } else {
        void** vtbl2 = *reinterpret_cast<void***>(rbx);
        eax = reinterpret_cast<int(*)(void*, int, void**)>(vtbl2[5])(rbx, 8, &local);
    }
    uint8_t* rax2 = self->unk00;
    uint8_t cl = (eax == 0) ? 1 : 0;
    *rax2 = cl;
    uint8_t* rcx2 = self->unk00;
    return *rcx2 != 0;
}
}   // namespace f4m_1412e9290

// @f4 0x1412e9330
// <lambda_b98602201d38392d9a69c8e6fd471ec2>::operator()   bgsgamescriptbroadcasteventmgr.cpp:97
namespace f4m_1412e9340 {
int BSStringT_SPrintF(uint8_t *, char *, uint64_t, uint64_t, ...);
uint8_t * BSFixedString_op_shift_left(uint8_t *, char *);

void lambda_b9860220_op_call(uint64_t *a1,uint8_t *a2)
{
    char *v1;
    struct { uint8_t f0[1024]; char *f1; uint32_t f2; } m_s418;

    m_s418.f1 = (char *)0x0;
    m_s418.f2 = 0;
    BSStringT_SPrintF(m_s418.f0,"Object with save ID 0x%016I64X is missing, discarding %s event registration", *(uint64_t *)*a1,*(uint64_t *)a1[1]);
    v1 = "";
    if (m_s418.f1 != (char *)0x0) {
        v1 = m_s418.f1;
    }
    BSFixedString_op_shift_left(a2,v1);
    return;
}
}   // namespace f4m_1412e9340

// @f4 0x1412e93c0
// <lambda_0f4e478a348f945e1a786b15920c7811>::operator()   bgsgamescriptbroadcasteventmgr.cpp:139
namespace f4m_1412e93d0 {
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_0f4e478a_op_call(char* arg0, char* arg1)
{
    uint32_t value1 = etMemContextS;
    etMemContextS = 0x12;
    char* value2 = *reinterpret_cast<char**>(arg0);
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x18));
    char* value4 = *reinterpret_cast<char**>(value2);
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x10));
    char* value6 = *reinterpret_cast<char**>((arg0 + 0x8));
    (*reinterpret_cast<void (***)(char*, char*, char*, char*, char*)>(value2))[45](value2, arg1, value6, value5, value3);
    etMemContextS = value1;
    return 1;
}
}   // namespace f4m_1412e93d0

// @f4 0x1412e9460
// <lambda_e39e3f7fa691c4c48703fdd7aa7835ce>::operator()   bgsgamescriptbroadcasteventmgr.cpp:158
namespace f4m_1412e9470 {
extern "C" void* BSScript_Object_GetHandle(void* object);
extern "C" int32_t BSFixedString_QLength(void* object);
extern "C" bool BSScript_IsTypeOrParentType(void* object, void* value);
extern "C" void BSScript_ICachedErrorMessage_ctor(void* builder);
extern "C" void BSFixedString_ctor(void* message);
extern "C" void BSScript_ErrorLogger_PostCachedError(void* target, void* builder, bool flag);
extern "C" void BSFixedString_dtor(void* message);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* builder);

extern "C" uint8_t DAT_142d8e708[];

// The argument passed to the check.  src: reasoned name
struct ErrorArgument
{
    void* m_pField00;  // 0x00
};

// The object performing the check.  src: reasoned name
struct ErrorObject
{
    void* m_pField00;  // 0x00
    void* m_pField08;  // 0x08
    void* m_pField10;  // 0x10
    void* m_pField18;  // 0x18
    void* m_pField20;  // 0x20
};

// The captured values.  src: reasoned name
struct ErrorCapture
{
    ErrorArgument* m_pArgument;  // 0x00
    void* m_pField08;            // 0x08
    void* m_pField10;            // 0x10
};

// The stack error-message builder.  src: reasoned name
struct ErrorBuilder
{
    void* m_pVtable;        // 0x00
    ErrorCapture* m_pCapture; // 0x08
    void* m_kMessage;       // 0x10
    ErrorCapture m_kCapture; // 0x18
};

// src: reasoned name — reports the error if the object check fails.
int32_t lambda_e39e3f7f_op_call(ErrorObject* self, ErrorArgument* argument)
{
    if (!argument->m_pField00)
        return 1;

    if (BSScript_Object_GetHandle(argument->m_pField00) != self->m_pField10)
        return 1;

    if (BSFixedString_QLength(self->m_pField18))
    {
        if (!BSScript_IsTypeOrParentType(self->m_pField18, argument->m_pField00))
            return 1;
    }

    ErrorBuilder builder;
    builder.m_kCapture.m_pArgument = argument;
    builder.m_kCapture.m_pField08 = self->m_pField00;
    builder.m_kCapture.m_pField10 = self->m_pField08;

    void* target = self->m_pField20;
    BSScript_ICachedErrorMessage_ctor(&builder);
    builder.m_pVtable = DAT_142d8e708;
    builder.m_pCapture = &builder.m_kCapture;

    BSFixedString_ctor(&builder.m_kMessage);
    BSScript_ErrorLogger_PostCachedError(target, &builder, false);

    BSFixedString_dtor(&builder.m_kMessage);
    BSScript_ICachedErrorMessage_dtor(&builder);
    return 1;
}
}   // namespace f4m_1412e9470

// @f4 0x1412e9550
// <lambda_c45d90f3f35e188aaed57e7a51a3a7da>::operator()   bgsgamescriptbroadcasteventmgr.cpp:164
namespace f4m_1412e9560 {
// src: modding community (shared symbol map)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct Source_1412e9560
{
    void* inner;
};

struct Event_1412e9560
{
    Source_1412e9560* source;    // 0x00
    const char* name;            // 0x08
    const char* type;            // 0x10
};

struct Text_1412e9560
{
    char buffer[0x400];
    const char* result;
    int length;
};

extern const char DAT_142c4bb83[];

void BSScript_Object_CastToString(void* a, char* buf, uint32_t size, uint32_t flags);
void BSStringT_SPrintF(Text_1412e9560* out, const char* fmt, const char* a, const char* b, const char* c);

void lambda_c45d90f3_op_call(Event_1412e9560* ev, BSFixedString* out)
{
    char name[0x400];
    BSScript_Object_CastToString(*(void**)ev->source, name, 0x400, 0);
    Text_1412e9560 text;
    text.result = 0;
    text.length = 0;
    BSStringT_SPrintF(&text, "%s%s is registered for %s events", ev->name, name, ev->type);
    *out = text.result ? text.result : DAT_142c4bb83;
}
}   // namespace f4m_1412e9560

// @f4 0x1412e9600
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &>   bstarray.inl:1352
namespace f4m_1412e9610 {
namespace BSScript { class Object; }
extern void BSScript_Object_IncRef(BSScript::Object*) throw();

struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(BSScript::Object* object) { BSScript_Object_IncRef(object); }
};

template<class T, class Policy>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : ptr(other.ptr) {
        if (other.ptr)
            Policy::Acquire(other.ptr);
    }
private:
    T* ptr;
};
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x1412e9610
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<ObjectPtr, BSTArrayHeapAllocator>::ConstructItems<const ObjectPtr&>(
    unsigned, unsigned, const ObjectPtr&);
}   // namespace f4m_1412e9610

// @f4 0x1412e9660
// Find<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,ArrayEqualFunctor<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPo   bstarrayalg.h:197
namespace f4m_1412e9670 {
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
}   // namespace f4m_1412e9670

// @f4 0x1412e96b0
// Find<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> >   bstarrayalg.h:220
namespace f4m_1412e96c0 {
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
}   // namespace f4m_1412e96c0

// @f4 0x1412e97c0
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_54439b4d1d3f6dc4c3608b3e9e7cfa5a> >   bstarray.h:712
namespace f4m_1412e97d0 {
// src: PC_PDB_2019 0x1412e97d0
// BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<lambda>
// (Game/Script/EventHandlers/BGSGameScriptBroadcastEventMgr.cpp): the walk of GameScript::Internal::BroadcastEventManager::SaveGame
// (0x1412e8a20) over the registered script objects. Its closure holds {bool* bSuccess, BSStorage* storage, const IVMSaveLoadInterface* vm}:
// every object's save id is written through the storage's stream buffer and the walk stops at the first failed write.

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (BSStorageDefs::ErrorCode, BSStorageDefs::StreamBuffer; layout from the kept copies of
// BSStorage::FlushStreamBuffer (0x140455910) and BSStorage::PrepareStreamBuffer (0x140466520))
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0,
        kError = 1
    };

    class StreamBuffer
    {
    public:
        unsigned __int64 GetRemainingSize() const { return uiSize - (pCurrent - pBuffer); }
        unsigned __int64 GetUsedSize() const { return pCurrent - pBuffer; }

        unsigned __int64 uiSize;      // +0x00
        unsigned char* pBuffer;       // +0x08
        unsigned char* pCurrent;      // +0x10
    };
}

// src: PC_PDB_2019 (BSStorage; kept copies: Write<unsigned __int64> 0x1412cf070, FlushStreamBuffer 0x140455910,
// PrepareStreamBuffer 0x140466520)
class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, int aeSeekMode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiBytes, unsigned char* apBuffer) const = 0;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiBytes, const unsigned char* apBuffer) = 0;

    // Writes a value through the stream buffer when it is active, falling back to the virtual Write.
    // Q14: forced inline, as are FlushStreamBuffer and PrepareStreamBuffer below: the build that made the executable
    // inlined the three (and the closure's call operator) into the walk, and cl will not inline PrepareStreamBuffer
    // into this walk on its own.
    template <class T>
    __forceinline BSStorageDefs::ErrorCode Write(T aValue)
    {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pCurrent) = aValue;
                pBuffer->pCurrent += sizeof(T);
            }
        }
        else
        {
            eResult = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
        }
        return eResult;
    }

protected:
    // Hands the buffered bytes to the virtual Write and restarts the buffer.
    __forceinline BSStorageDefs::ErrorCode FlushStreamBuffer()
    {
        BSStorageDefs::ErrorCode eResult = BSStorageDefs::kSuccess;
        if (upStreamBuffer->GetUsedSize() != 0)
        {
            UseStreamBuffer = false;
            eResult = Write(upStreamBuffer->GetUsedSize(), upStreamBuffer->pBuffer);
            UseStreamBuffer = true;
            upStreamBuffer->pCurrent = upStreamBuffer->pBuffer;
        }
        return eResult;
    }

    // Makes room for a value of auiBytes in the stream buffer, flushing it first when it is short.
    __forceinline BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiBytes)
    {
        BSStorageDefs::ErrorCode eResult = BSStorageDefs::kSuccess;
        if (upStreamBuffer->GetRemainingSize() < auiBytes)
        {
            eResult = FlushStreamBuffer();
            if (eResult == BSStorageDefs::kSuccess && upStreamBuffer->GetRemainingSize() < auiBytes)
                eResult = BSStorageDefs::kError;
        }
        return eResult;
    }

    BSStorageDefs::StreamBuffer* upStreamBuffer;   // +0x10
    bool UseStreamBuffer;                          // +0x18
};

namespace BSScript
{
    class Object;

    // src: PC_PDB_2019 (BSScript::IVMSaveLoadInterface; only slot 8 is used here, it answers an object's save id)
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual void unresolved_vfunc_1();
        virtual void unresolved_vfunc_2();
        virtual void unresolved_vfunc_3();
        virtual void unresolved_vfunc_4();
        virtual void unresolved_vfunc_5();
        virtual void unresolved_vfunc_6();
        virtual void unresolved_vfunc_7();
        virtual unsigned __int64 GetObjectID(const Object* apObject) const;   // +0x40
    };
}

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount, BSTSmartPointer<T, RefCount>)
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ScriptObjectPointer;

// The closure of BroadcastEventManager::SaveGame, by reference: the success flag, the storage and the interface
// that ids the objects.
struct lambda_54439b4d1d3f6dc4c3608b3e9e7cfa5a
{
    bool* pbSuccess;
    BSStorage* pStorage;
    const BSScript::IVMSaveLoadInterface* pSaveLoad;

    __forceinline BSContainer::ForEachResult operator()(const ScriptObjectPointer& arObject) const
    {
        *pbSuccess = (pStorage->Write(pSaveLoad->GetObjectID(arObject.pObject)) == BSStorageDefs::kSuccess);
        return *pbSuccess ? BSContainer::kContinue : BSContainer::kStop;
    }
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U>
    class Iterator
    {
    public:
        explicit Iterator(U* apItem) : pItem(apItem) {}
        bool operator!=(const Iterator& arRhs) const { return pItem != arRhs.pItem; }
        Iterator& operator++() {
            ++pItem;
            return *this;
        }
        U& operator*() const { return *pItem; }

        U* pItem;
    };

    typedef Iterator<T> iterator;
    typedef Iterator<const T> const_iterator;

    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(data) + size); }
    const_iterator begin() const { return const_iterator(!size ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(!size ? 0 : static_cast<const T*>(data) + size); }

    template <class Func>
    BSContainer::ForEachResult ForEach(const Func& functor) const;
};

typedef BSTArray<ScriptObjectPointer, BSTArrayHeapAllocator> ScriptObjectArray;

template <>
template <>
BSContainer::ForEachResult ScriptObjectArray::ForEach<lambda_54439b4d1d3f6dc4c3608b3e9e7cfa5a>(
    const lambda_54439b4d1d3f6dc4c3608b3e9e7cfa5a& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue) {
            break;
        }
    }
    return eResult;
}
}   // namespace f4m_1412e97d0

// @f4 0x1412e9920
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_e39e3f7fa691c4c48703fdd7aa7835ce> >   bstarray.h:712
namespace f4m_1412e9930 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_e39e3f7f_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_2(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_e39e3f7f_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1412e9930

// @f4 0x1412e9990
// BSScript::ErrorLogger::PostError<<lambda_c45d90f3f35e188aaed57e7a51a3a7da> >   bsscripterrorlogger.h:236
namespace f4m_1412e99a0 {
extern char DAT_142d8e708;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8e708;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1412e99a0

// @f4 0x1412e9a10
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_b98602201d38392d9a69c8e6fd471ec2> >   bsscriptivirtualmachine.h:537
namespace f4m_1412e9a20 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8e6f0;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8e6f0;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1412e9a20

// @f4 0x1412e9a90
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1412e9aa0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412e9aa0

// @f4 0x1412e9ae0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b98602201d38392d9a69c8e6fd471ec2> >::CachedErrorMessageImpl<<lambda_b98602201d38392d9a69c8e6fd471ec2> >   bsscripterrorlogger.h:159
namespace f4m_1412e9af0 {
extern char DAT_142d8e6f0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8e6f0;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412e9af0

// @f4 0x1412e9b20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c45d90f3f35e188aaed57e7a51a3a7da> >::CachedErrorMessageImpl<<lambda_c45d90f3f35e188aaed57e7a51a3a7da> >   bsscripterrorlogger.h:159
namespace f4m_1412e9b30 {
extern char DAT_142d8e708;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_2(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8e708;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412e9b30

// @f4 0x1412e9b60
// BSScript::AutoMultiDispatchCallback::AutoMultiDispatchCallback   bsscriptstack.h:84
namespace f4m_1412e9b70 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSScript_AutoMultiDispatchCallback_ctor(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        long value3 = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x8)));
    }
    char* value4 = *reinterpret_cast<char**>(arg0);
    if (value4 != 0) {
        char* value5 = *reinterpret_cast<char**>(value4);
        (*reinterpret_cast<void (***)(char*)>(value4))[3](value4);
    }
    return arg0;
}
}   // namespace f4m_1412e9b70

// @f4 0x1412e9ba0
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1412e9bb0 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_1412e9bb0

// @f4 0x1412e9be0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b98602201d38392d9a69c8e6fd471ec2> >::~CachedErrorMessageImpl<<lambda_b98602201d38392d9a69c8e6fd471ec2> >
namespace f4m_1412e9bf0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1412e9bf0

// @f4 0x1412e9c00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c45d90f3f35e188aaed57e7a51a3a7da> >::~CachedErrorMessageImpl<<lambda_c45d90f3f35e188aaed57e7a51a3a7da> >
namespace f4m_1412e9c10 {
extern "C" void BSFixedString_dtor(void* p);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* p);

// BSScript::ICachedErrorMessage // src: PDB 1.10.155
struct CachedErrorMessageBase {
    void* vftable;
    __int64 refCount;
};

// BSScript::Internal::CachedErrorMessageImpl<lambda_c45d90f3f35e188aaed57e7a51a3a7da> // src: PDB 1.10.155
struct CachedErrorMessageImpl {
    CachedErrorMessageBase base;
    char sCachedValue[8];
};

// BSScript::Internal::CachedErrorMessageImpl<lambda_c45d90f3f35e188aaed57e7a51a3a7da>::~CachedErrorMessageImpl() // src: PDB 1.10.155
void Internal_CachedErrorMessageImpl_dtor_2(CachedErrorMessageImpl* self)
{
    BSFixedString_dtor(&self->sCachedValue);
    BSScript_ICachedErrorMessage_dtor(self);
}
}   // namespace f4m_1412e9c10

// @f4 0x1412e9c20
// BSScript::AutoMultiDispatchCallback::~AutoMultiDispatchCallback   bsscriptstack.h:93
namespace f4m_1412e9c30 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSScript_AutoMultiDispatchCallback_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*)>(value1))[4](value1);
    }
    char* value4 = *reinterpret_cast<char**>(arg0);
    if (value4 != 0) {
        long value5 = _InterlockedDecrement(reinterpret_cast<long*>((value4 + 0x8)));
        if (value5 == 0) {
            char* value6 = *reinterpret_cast<char**>(value4);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value4))[0](value4, 1);
        }
        return;
    }
}
}   // namespace f4m_1412e9c30

// @f4 0x1412e9cf0
// BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_1412e9d00 {
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_1412e9d00 {
    void* ptr;
};

extern "C" Cls_1412e9d00* BSTSmartPointer_scalar_deleting_destructor(Cls_1412e9d00* self, uint32_t flags)
{
    void* p = self->ptr;
    if (p != nullptr) {
        if (BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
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
}   // namespace f4m_1412e9d00

// @f4 0x1412e9da0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b98602201d38392d9a69c8e6fd471ec2> >::`scalar deleting destructor'
namespace f4m_1412e9db0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1412e9db0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1412e9db0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl1412e9db0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1412e9db0* CachedErrorMessageImpl1412e9db0::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1412e9db0

// @f4 0x1412e9e10
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c45d90f3f35e188aaed57e7a51a3a7da> >::`scalar deleting destructor'
namespace f4m_1412e9e20 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1412e9e20 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1412e9e20* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl1412e9e20* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1412e9e20* CachedErrorMessageImpl1412e9e20::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1412e9e20

// @f4 0x1412e9e80
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1412e9e90 {
extern "C" void BSScript_Object_IncRef(void* object);

// A refcounted pointer element.  src: reasoned name
struct RefPtr
{
    void* m_pObject;

    RefPtr& operator=(const RefPtr& rhs)
    {
        m_pObject = rhs.m_pObject;
        if (rhs.m_pObject)
            BSScript_Object_IncRef(rhs.m_pObject);
        return *this;
    }
};

// src: reasoned name — a growable array of refcounted pointers.
class PtrArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: reasoned name — appends a pointer and returns its index, or -1.
uint32_t BSTArray_Add(PtrArray* self, const RefPtr* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(self);
    uint32_t index = self->AddUninitialized(functor, self->capacity, 8);
    if (index != (uint32_t)-1)
    {
        RefPtr* slot = (RefPtr*)((char*)self->data + (size_t)index * 8);
        if (slot)
            *slot = *value;
    }
    return index;
}
}   // namespace f4m_1412e9e90

// @f4 0x1412e9f00
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1412e9f10 {
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1412e9f10

// @f4 0x1412e9f40
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1412e9f50 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSScript_Object_dtor(uint64_t);
extern uint64_t BSScript_Object_DecRef(uint64_t);

void BSTArray_Clear(int64_t *argument1,char argument2)
{
  int64_t value1;
  int value2;
  uint64_t value3;
  int64_t *value4;

  value4 = (int64_t *)*argument1;
  if (value4 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value3 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *value4;
        if ((value1 != 0) && (value2 = (int)BSScript_Object_DecRef((uint64_t)(value1)), value2 == 0)) {
          BSScript_Object_dtor((uint64_t)(value1));
          if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
          }
          MemoryManager_Deallocate((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
        }
        value4 = value4 + 1;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_1412e9f50

// @f4 0x1412ea000
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1412ea010 {
class MemoryManager {
public:
    void MemoryManager_UpdateInitState(unsigned*);
    void Deallocate(void*, bool);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;

namespace BSScript {
class Object {
public:
    unsigned BSScript_Object_DecRef();
    void BSScript_Object_dtor();

    ~Object() { BSScript_Object_dtor(); }
    static void operator delete(void* object)
    {
        if (DAT_1438cce00 != 2)
            DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
        DAT_1438cc980.Deallocate(object, false);
    }
};
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefCountPolicy>
class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && object->BSScript_Object_DecRef() == 0)
            delete object;
    }
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x1412ea010
void BSTArray<ObjectPtr, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    ObjectPtr* next = static_cast<ObjectPtr*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~ObjectPtr();
}
}   // namespace f4m_1412ea010

// @f4 0x1412ea090
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b98602201d38392d9a69c8e6fd471ec2> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1412ea0a0 {
struct BSFixedString_1412ea0a0 {
    const char* data;
    bool operator==(const BSFixedString_1412ea0a0& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_1412ea0a0 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern const char DAT_142d8e670[];
    void QEmptyString_2_destroy_empty();
    int atexit(void (*fn)());
    BSFixedString_1412ea0a0* BSFixedString_ctor_2(BSFixedString_1412ea0a0* self, const char* s);
    void BSStringT_SPrintF(void* buf, const char* fmt, const char* a, const char* b);
    BSFixedString_1412ea0a0* BSFixedString_op_shift_left(BSFixedString_1412ea0a0* self, const char* s);
    BSFixedString_1412ea0a0* BSFixedString_op_assign(BSFixedString_1412ea0a0* self, const BSFixedString_1412ea0a0& rhs);
}

struct BSStringT_1412ea0a0 {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT_1412ea0a0() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : DAT_142c4bb83; }
};

struct Pair_1412ea0a0 {
    const char** a;
    const char** b;
};

struct CachedErrorMessageImpl_1412ea0a0 {
    void* vtbl;
    Pair_1412ea0a0* pPair;
    BSFixedString_1412ea0a0 cachedMsg;
    void GetErrorMsg(BSFixedString_1412ea0a0* arMessage) const;
};

// Formats and caches the two-part error message string on first query.
// src: PC_PDB_2019 0x1412ea0a0
void CachedErrorMessageImpl_1412ea0a0::GetErrorMsg(BSFixedString_1412ea0a0* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty);
    }
    if (cachedMsg == DAT_1458d4170) {
        Pair_1412ea0a0* s = pPair;
        {
            BSStringT_1412ea0a0 b;
            BSStringT_SPrintF(&b, DAT_142d8e670, *s->a, *s->b);
            const char* c = b.CStr();
            BSFixedString_op_shift_left(const_cast<BSFixedString_1412ea0a0*>(&cachedMsg), c);
        }
    }
    BSFixedString_op_assign(arMessage, cachedMsg);
}
}   // namespace f4m_1412ea0a0

// @f4 0x1412ea170
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c45d90f3f35e188aaed57e7a51a3a7da> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1412ea180 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_c45d90f3_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_c45d90f3_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1412ea180

// @f4 0x1412ea1f0
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1412ea200 {
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1412ea200

// @f4 0x1412ea220
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1412ea230 {
extern void BSTArray_DestructItems(void* self, uint32_t index, uint32_t count);

void BSTArray_RemoveFast(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    BSTArray_DestructItems(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0x8);
    base->size -= count;
}
}   // namespace f4m_1412ea230

// @f4 0x142ad29a0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad29b0 {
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
}   // namespace f4m_142ad29b0

// @f4 0x142ad29d0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad29e0 {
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
}   // namespace f4m_142ad29e0

// @f4 0x142ad2a00
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad2a10 {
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
}   // namespace f4m_142ad2a10

// @f4 0x142ad2a30
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad2a40 {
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
}   // namespace f4m_142ad2a40

// @f4 0x142ad2a60
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad2a70 {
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
}   // namespace f4m_142ad2a70

// @f4 0x142bf70d0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf70e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf70e0

// @f4 0x142bf70e0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf70f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf70f0

// @f4 0x142bf70f0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf7100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf7100

// @f4 0x142bf7100
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf7110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf7110

// @f4 0x142bf7110
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf7120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf7120
