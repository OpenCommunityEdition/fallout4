#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <algorithm>
#include <vector>
#include <xutility>

// @f4 0x1425f3030
// ??RModuleDeleter@?A0xd063909a@bnet@@QEAAXPEAPEAUHINSTANCE__@@@Z
namespace f4m_1425f3040 {
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(void* module);

struct LoadedModule {
    void* handle;
};

extern void (*DAT_1465a34c0)(LoadedModule* module);  // the matching release function

// FUN_1425f3030: unloads a loaded module and releases its record.  src: reasoned name (placeholder kept)
void FUN_1425f3030(void* unused, LoadedModule* module)
{
    if (module) {
        FreeLibrary(module->handle);
        DAT_1465a34c0(module);
    }
}
}   // namespace f4m_1425f3040

// @f4 0x1425f30e0
// ??_G?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_9399aef1f3d23d97f9f1ddcffcd7a809>@@@bnet@@UEAAPEAXI@Z
namespace f4m_1425f30f0 {
struct CallbackWrapper
{
    const void* dispatch;
};

extern const void* DAT_143038348[];
void op_delete(void* storage);

CallbackWrapper* FUN_1425f30e0(CallbackWrapper* callback, uint32_t deletionFlags)
{
    callback->dispatch = DAT_143038348;
    if (deletionFlags & 1)
        op_delete(callback);
    return callback;
}
}   // namespace f4m_1425f30f0

// @f4 0x1425f3110
// ??_G?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_d7c73fab7dc6a0b97bfa0a1cf0071488>@@@bnet@@UEAAPEAXI@Z
namespace f4m_1425f3120 {
void op_delete(void *object);

extern void *DAT_143038348;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1425f3110(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_143038348;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_1425f3120

// @f4 0x1425f3140
// ??_G?$Caller@P6AXPEAVNetworkLoop@bnet@@@ZPEAV12@@bnet@@UEAAPEAXI@Z
namespace f4m_1425f3150 {
extern const void* const DAT_143038348[];
void op_delete(void* storage);

// src: RTTI BnetCallerVoidCdeclBnetNetworkLoopBnetNetworkLoop; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallerVoidCdeclBnetNetworkLoopBnetNetworkLoop(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_1425f3150

// @f4 0x1425f3170
// ??_G?$ConfigurationVariable@H@bnet@@UEAAPEAXI@Z
namespace f4m_1425f3180 {
void impl_OneToManyObserver_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1425f3170(void* apArg1, int apArg2)
{
    impl_OneToManyObserver_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1425f3180

// @f4 0x1425f31a0
// ??_G?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@MEAAPEAXI@Z
namespace f4m_1425f31b0 {
namespace bnet
{
    class ConfigurationEntry;

    namespace _impl
    {
        template<class Entry> class OneToManyObserver;
    }
}

typedef bnet::_impl::OneToManyObserver<bnet::ConfigurationEntry> ConfigurationObserver;

void impl_OneToManyObserver_dtor(ConfigurationObserver* observer);
void op_delete(void* storage);

ConfigurationObserver* FUN_1425f31a0(ConfigurationObserver* observer, uint32_t flags)
{
    impl_OneToManyObserver_dtor(observer);
    if (flags & 1)
    {
        op_delete(observer);
    }
    return observer;
}
}   // namespace f4m_1425f31b0

// @f4 0x1425f31d0
// ??_G?$UniquePtr@VBaseCallback@bnet@@@bnet@@QEAAPEAXI@Z
namespace f4m_1425f31e0 {
extern "C" void op_delete(void* ptr);

struct Cls_1425f31e0 {
    void* unk00;
    void (*unk08)(void*);
};

extern "C" Cls_1425f31e0* FUN_1425f31d0(Cls_1425f31e0* self, uint32_t flags)
{
    void (*fn)(void*) = self->unk08;
    if (fn != nullptr) {
        fn(self->unk00);
    }
    self->unk00 = nullptr;
    if (flags & 1) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1425f31e0

// @f4 0x1425f3210
// ??_G?$_Ref_count@PEAUHINSTANCE__@@@std@@UEAAPEAXI@Z
namespace f4m_1425f3220 {
struct DispatchReleaser1425f3220 { const void* dispatch; };
extern const char DAT_14304caa8[];
void op_delete(DispatchReleaser1425f3220* self);

DispatchReleaser1425f3220* FUN_1425f3210(DispatchReleaser1425f3220* self, uint32_t flags)
{
    self->dispatch = DAT_14304caa8;
    if ((flags & 1) != 0) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1425f3220

// @f4 0x1425f3240
// ??_G?$_Ref_count_del_alloc@$$CBU_SECURITY_FUNCTION_TABLE_A@@U?$MemoryDeleter@$$CBU_SECURITY_FUNCTION_TABLE_A@@@_impl@bnet@@V?$StdAllocator@X@34@@std@@UEAAPEAXI@Z
namespace f4m_1425f3250 {
struct DispatchReleaser1425f3250 { const void* dispatch; };
extern const char DAT_14304caa8[];
void op_delete(DispatchReleaser1425f3250* self);

DispatchReleaser1425f3250* FUN_1425f3240(DispatchReleaser1425f3250* self, uint32_t flags)
{
    self->dispatch = DAT_14304caa8;
    if ((flags & 1) != 0) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1425f3250

// @f4 0x1425f3270
// ??_G?$_Ref_count_del_alloc@PEAUHINSTANCE__@@U?$MemoryDeleter@PEAUHINSTANCE__@@@_impl@bnet@@V?$StdAllocator@X@34@@std@@UEAAPEAXI@Z
namespace f4m_1425f3280 {
struct DispatchReleaser1425f3280 { const void* dispatch; };
extern const char DAT_14304caa8[];
void op_delete(DispatchReleaser1425f3280* self);

DispatchReleaser1425f3280* FUN_1425f3270(DispatchReleaser1425f3280* self, uint32_t flags)
{
    self->dispatch = DAT_14304caa8;
    if ((flags & 1) != 0) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1425f3280

// @f4 0x1425f32a0
// ??_G?$_Ref_count_del_alloc@PEAUHINSTANCE__@@UModuleDeleter@?A0xd063909a@bnet@@V?$StdAllocator@X@_impl@4@@std@@UEAAPEAXI@Z
namespace f4m_1425f32b0 {
struct DispatchReleaser1425f32b0 { const void* dispatch; };
extern const char DAT_14304caa8[];
void op_delete(DispatchReleaser1425f32b0* self);

DispatchReleaser1425f32b0* FUN_1425f32a0(DispatchReleaser1425f32b0* self, uint32_t flags)
{
    self->dispatch = DAT_14304caa8;
    if ((flags & 1) != 0) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1425f32b0

// @f4 0x1425f32d0
// ??_GIHeap@bnet@@MEAAPEAXI@Z
namespace f4m_1425f32e0 {
struct DispatchReleaser1425f32e0 { const void* dispatch; };
extern const char DAT_14304caf8[];
void op_delete(DispatchReleaser1425f32e0* self);

DispatchReleaser1425f32e0* FUN_1425f32d0(DispatchReleaser1425f32e0* self, uint32_t flags)
{
    self->dispatch = DAT_14304caf8;
    if ((flags & 1) != 0) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1425f32e0

// @f4 0x1425f3300
// ??_GIHttpConnectionProvider@bnet@@MEAAPEAXI@Z
namespace f4m_1425f3310 {
struct DispatchReleaser1425f3310 { const void* dispatch; };
extern const char DAT_14304cb18[];
void op_delete(DispatchReleaser1425f3310* self);

DispatchReleaser1425f3310* FUN_1425f3300(DispatchReleaser1425f3310* self, uint32_t flags)
{
    self->dispatch = DAT_14304cb18;
    if ((flags & 1) != 0) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1425f3310

// @f4 0x1425f3330
// ??_GNetwork@bnet@@UEAAPEAXI@Z
namespace f4m_1425f3340 {
void bnet_Network_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1425f3330(void* apArg1, int apArg2)
{
    bnet_Network_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1425f3340

// @f4 0x1425f3360
// ??_GThread@bnet@@QEAAPEAXI@Z
namespace f4m_1425f3370 {
void bnet_Thread_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1425f3360(void* apArg1, int apArg2)
{
    bnet_Thread_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1425f3370

// @f4 0x1425f3390
// ??_G_Ref_count_base@std@@UEAAPEAXI@Z
namespace f4m_1425f33a0 {
struct DispatchReleaser1425f33a0 { const void* dispatch; };
extern const char DAT_14304caa8[];
void op_delete(DispatchReleaser1425f33a0* self);

DispatchReleaser1425f33a0* FUN_1425f3390(DispatchReleaser1425f33a0* self, uint32_t flags)
{
    self->dispatch = DAT_14304caa8;
    if ((flags & 1) != 0) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1425f33a0

// @f4 0x1425f33c0
// ??_Gbad_weak_ptr@std@@UEAAPEAXI@Z
namespace f4m_1425f33d0 {
// The CRT exception destructor's import slot.  src: symbol (__imp_??1exception@std@@UEAA@XZ)
extern "C" void* DAT_142c17b10;

// Returns the block to the engine heap.  src: symbol (?FreeDefaultAlignedAllocation@@YAXPEAX@Z)
void FreeDefaultAlignedAllocation(void* aBlock);

// Destroys the base sub-object and frees the block when the flag asks for it.
// src: reasoned name
void* FUN_1425f33c0(void* self, unsigned int aFlags)
{
    ((void (*)(void*))DAT_142c17b10)(self);
    if (aFlags & 1)
        FreeDefaultAlignedAllocation(self);
    return self;
}
}   // namespace f4m_1425f33d0

// @f4 0x1425f33f0
// ?AddObserver@?$OneToManyObservable@VConfigurationEntry@bnet@@@_impl@bnet@@QEAAXPEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@23@@Z
namespace f4m_1425f3400 {
struct LockState_1425f3400
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void impl_Mutex_lock(void* apLock);
void impl_Mutex_unlock(void* apLock);

struct ScopedLock_1425f3400
{
    LockState_1425f3400* pLock;

    ScopedLock_1425f3400(LockState_1425f3400* apLock) : pLock(apLock)
    {
        if (pLock)
            impl_Mutex_lock(&pLock->unk10);
    }

    ~ScopedLock_1425f3400()
    {
        if (pLock)
            impl_Mutex_unlock(&pLock->unk10);
    }
};

struct Holder_1425f3400;

void std_vector_Reserve(Holder_1425f3400* holder, uint64_t growBy);
void impl_FixedVector_CopyStaticToDynamic(Holder_1425f3400* holder, uint64_t newCount);
void std_vector_push_back(Holder_1425f3400* holder, void* const* value);

struct Holder_1425f3400
{
    void** first;
    void** last;
    void** capacityEnd;
    uint64_t count;
    void* inlineSlots[10];

    bool IsHeap() const { return first != last; }

    void** Begin() { return IsHeap() ? first : inlineSlots; }
    void** End() { return IsHeap() ? (first + count) : (inlineSlots + count); }

    uint64_t Capacity() const
    {
        return IsHeap() ? static_cast<uint64_t>(capacityEnd - first) : 10;
    }

    static void Construct(void** dst, void* const& src)
    {
        if (dst)
            *dst = src;
    }
};

struct Container_1425f3400
{
    uint64_t unk00;
    Holder_1425f3400 holder;
    LockState_1425f3400* lock;
};

void impl_OneToManyObservable_AddObserver(Container_1425f3400* container, void* value)
{
    void* item = value;
    ScopedLock_1425f3400 guard(container->lock);

    Holder_1425f3400& holder = container->holder;
    struct EndRef { void** p; void* dummy; };
    void** it = holder.Begin();
    EndRef end = { holder.End(), 0 };
    for (; it != end.p; ++it)
    {
        if (*it == item)
            return;
    }

    if (holder.IsHeap())
    {
        if (&value < holder.last && holder.first <= &value)
        {
            uint64_t index = &value - holder.first;
            if (holder.last == holder.capacityEnd)
                std_vector_Reserve(&holder, 1);
            Holder_1425f3400::Construct(holder.last, holder.first[index]);
            ++holder.last;
        }
        else
        {
            if (holder.last == holder.capacityEnd)
                std_vector_Reserve(&holder, 1);
            Holder_1425f3400::Construct(holder.last, item);
            ++holder.last;
        }
        holder.count = holder.last - holder.first;
    }
    else
    {
        Holder_1425f3400* h2 = &container->holder;
        uint64_t newCount = h2->count + 1;
        uint64_t capacity = (h2->first != h2->last) ? (uint64_t)(h2->capacityEnd - h2->first) : 10;
        if (newCount > capacity)
        {
            impl_FixedVector_CopyStaticToDynamic(&holder, newCount);
            std_vector_push_back(&holder, &value);
            holder.count = holder.last - holder.first;
        }
        else
        {
            Holder_1425f3400::Construct(&holder.inlineSlots[newCount - 1], item);
            ++holder.count;
        }
    }
}
}   // namespace f4m_1425f3400

// @f4 0x1425f35a0
// ?Append@?$FixedString@D$0BAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEBD@Z
namespace f4m_1425f35b0 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
size_t impl_StringUtil_CodePointLength(const char* str);
void detail_FixedString_Append(void* self, const char* src, size_t count);
}

void detail_FixedString_Append_2(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = impl_StringUtil_CodePointLength(src);
    detail_FixedString_Append(self, src, len);
}
}   // namespace f4m_1425f35b0

// @f4 0x1425f3610
// ?Append@?$FixedString@D$0BAB@$0A@$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEBD@Z
namespace f4m_1425f3620 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
size_t impl_StringUtil_CodePointLength(const char* str);
void detail_FixedString_Append_3(void* self, const char* src, size_t count);
}

void detail_FixedString_Append_4(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = impl_StringUtil_CodePointLength(src);
    detail_FixedString_Append_3(self, src, len);
}
}   // namespace f4m_1425f3620

// @f4 0x1425f37c0
// ?BaseClone@?$Caller@P6AXPEAVNetworkLoop@bnet@@@ZPEAV12@@bnet@@UEBA?AV?$UniquePtr@VBaseCallback@bnet@@@2@XZ
namespace f4m_1425f37d0 {
struct UniquePtr
{
    uint64_t m_pObject;
    uint64_t m_pDeleter;
};

struct Local
{
    volatile uint32_t value;
    uint32_t a;
    uint64_t b;
};

struct Caller
{
    UniquePtr bnet_Caller_BaseClone() const;
};

UniquePtr Caller::bnet_Caller_BaseClone() const
{
    Local local;
    local.value = 0;

    UniquePtr result;
    result.m_pObject = 0;
    result.m_pDeleter = 0;
    return result;
}
}   // namespace f4m_1425f37d0

// @f4 0x1425f37e0
// ?Call@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_9399aef1f3d23d97f9f1ddcffcd7a809>@@@bnet@@UEAAXXZ
namespace f4m_1425f37f0 {
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call()
{
}
}   // namespace f4m_1425f37f0

// @f4 0x1425f37f0
// ?Call@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_d7c73fab7dc6a0b97bfa0a1cf0071488>@@@bnet@@UEAAXXZ
namespace f4m_1425f3800 {
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call_2()
{
}
}   // namespace f4m_1425f3800

// @f4 0x1425f3800
// ?Call@?$Caller@P6AXPEAVNetworkLoop@bnet@@@ZPEAV12@@bnet@@UEAAXXZ
namespace f4m_1425f3810 {
struct Caller {
  void *unk00;
  void (*callback)(void *context);
  void *context;
};

void bnet_Caller_Call(Caller *caller) { caller->callback(caller->context); }
}   // namespace f4m_1425f3810

// @f4 0x1425f3810
// ?Call@SDKInternalErrorCB@bnet@@QEAAX$$QEAVBNetErrorResult@2@@Z
namespace f4m_1425f3820 {
// A pending value: a handle, a length and an inline byte buffer.
struct PendingResult {
    void* handle;
    uint64_t field_08;
    uint64_t length;
    uint8_t buffer;
};

struct ResultText {
    uint64_t field_00;
    uint64_t length;
    uint8_t terminator;
};

struct ResultTarget {
    virtual ~ResultTarget();
    virtual void Release();

    uint64_t field_08;
    uint8_t ready;
    void* handle;
    ResultText text;
    uint8_t field_38[0xF8];
    void* sourceHandle;
};

struct ResultOwner {
    ResultTarget* target;
};

void detail_FixedString_Append(ResultText* text, uint8_t* buffer, uint64_t length);

void bnet_SDKInternalErrorCB_Call(ResultOwner* owner, PendingResult* result)
{
    if (owner->target) {
        owner->target->sourceHandle = result->handle;
        ResultTarget* target = owner->target;
        target->ready = 1;
        target->handle = result->handle;
        ResultText* text = &target->text;
        text->length = 0;
        text->terminator = 0;
        detail_FixedString_Append(text, &result->buffer, result->length);
        result->length = 0;
        result->buffer = 0;
        owner->target->Release();
    }
}
}   // namespace f4m_1425f3820

// @f4 0x1425f3a10
// ?Clone@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_9399aef1f3d23d97f9f1ddcffcd7a809>@@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseI
namespace f4m_1425f3a20 {
class CallbackWrapper_1425f3a20;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    ~bnet_UniquePtr_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1425f3a20Ptr
{
public:
    ~CallbackWrapper_1425f3a20Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1425f3a20* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425f3a20*);
};

CallbackWrapper_1425f3a20Ptr bnet_CallbackFactory_Create(const CallbackWrapper_1425f3a20& source);
bnet_UniquePtr_dtor impl_UniquePtrFactory_StaticCast(CallbackWrapper_1425f3a20Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425f3a20.
class CallbackWrapper_1425f3a20
{
public:
    virtual bnet_UniquePtr_dtor Clone() const;
};

// src: PDB 1.10.155 0x1425f3a20
bnet_UniquePtr_dtor CallbackWrapper_1425f3a20::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_1425f3a20

// @f4 0x1425f3a70
// ?Clone@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_d7c73fab7dc6a0b97bfa0a1cf0071488>@@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseI
namespace f4m_1425f3a80 {
class CallbackWrapper_1425f3a80;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    ~bnet_UniquePtr_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1425f3a80Ptr
{
public:
    ~CallbackWrapper_1425f3a80Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1425f3a80* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425f3a80*);
};

CallbackWrapper_1425f3a80Ptr bnet_CallbackFactory_Create_2(const CallbackWrapper_1425f3a80& source);
bnet_UniquePtr_dtor impl_UniquePtrFactory_StaticCast_2(CallbackWrapper_1425f3a80Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425f3a80.
class CallbackWrapper_1425f3a80
{
public:
    virtual bnet_UniquePtr_dtor Clone() const;
};

// src: PDB 1.10.155 0x1425f3a80
bnet_UniquePtr_dtor CallbackWrapper_1425f3a80::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_1425f3a80

// @f4 0x1425f3ad0
// ?Close@PlatformNetworkHandler@Network@bnet@@QEAA?AW4BNetError@3@XZ
namespace f4m_1425f3ae0 {
extern "C" __declspec(dllimport) int __stdcall WSACleanup();

// Reasoned: shuts down sockets if they were started.
struct FUN_1425f3ae0_Network
{
    int32_t Network_PlatformNetworkHandler_Close();

    bool started; // 0x00
};

int32_t FUN_1425f3ae0_Network::Network_PlatformNetworkHandler_Close()
{
    if (started)
    {
        WSACleanup();
        started = false;
    }
    return 0;
}
}   // namespace f4m_1425f3ae0

// @f4 0x1425f3f20
// ?Enqueue@?$ProducerConsumerQueue@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@UEAAX$$QEAV?$UniquePtr@VBaseCallback@bnet@@@2@@Z
namespace f4m_1425f3f30 {
extern "C" void impl_Mutex_lock(void* self);
extern "C" void impl_Mutex_unlock(void* self);
extern "C" void ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue(void* self, void* arg);

extern "C" void bnet_ProducerConsumerQueue_Enqueue(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    impl_Mutex_lock(p + 0x10);
    impl_Mutex_lock(p + 0x50);
    int64_t index = *reinterpret_cast<int32_t*>(p + 8);
    ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue(p + 0x10 + (index << 6), arg);
    impl_Mutex_unlock(p + 0x50);
    impl_Mutex_unlock(p + 0x10);
}
}   // namespace f4m_1425f3f30

// @f4 0x1425f3f90
// ?Enqueue@?$ProducerConsumerQueue@V?$UniquePtr@VJob@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@UEAAX$$QEAV?$UniquePtr@VJob@bnet@@@2@@Z
namespace f4m_1425f3fa0 {
// src: reasoned (a 64-byte lockable slot)
struct Slot_1425f3fa0
{
    uint8_t data[0x40];
};

void impl_Mutex_lock(Slot_1425f3fa0* slot);                // lock
void impl_Mutex_unlock(Slot_1425f3fa0* slot);                // unlock
void ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_2(Slot_1425f3fa0* slot, void* job);     // pushes the job

// src: RTTI (bnet::ProducerConsumerQueue<bnet::UniquePtr<bnet::Job>, ThreadSafe>)
struct ProducerConsumerQueue_1425f3fa0
{
    void bnet_ProducerConsumerQueue_Enqueue_2(void* job);

    void*          vtable;
    int32_t        current;  // 0x08
    uint32_t       unk0C;
    Slot_1425f3fa0 slots[2]; // 0x10
};

// Virtual slot 3: pushes the job into the current slot with both slots locked.
void ProducerConsumerQueue_1425f3fa0::bnet_ProducerConsumerQueue_Enqueue_2(void* job)
{
    impl_Mutex_lock(&slots[0]);
    impl_Mutex_lock(&slots[1]);
    ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_2(&slots[current], job);
    impl_Mutex_unlock(&slots[1]);
    impl_Mutex_unlock(&slots[0]);
}
}   // namespace f4m_1425f3fa0
