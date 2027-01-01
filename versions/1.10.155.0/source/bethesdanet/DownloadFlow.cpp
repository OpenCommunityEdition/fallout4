#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdarg.h>
#include <cstdarg>
#include <memory>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <vector>
#include <utility>
#include <atomic>
#include <cstdint>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <stdexcept>
#include <xutility>

// @f4 0x142618de0
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VDownloadFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_st
namespace f4m_142618df0 {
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
}   // namespace f4m_142618df0

// @f4 0x142618e10
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VDownloadFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_st
namespace f4m_142618e20 {
extern void* (*impl_Memory_s_allocator)(size_t size);

namespace bnet_std
{
    struct void_t
    {
    };
}

namespace bnet
{
    class HttpResponseInfo;
    class DownloadFlow;

    template <class R, class A>
    class Callback
    {
    public:
        static void* operator new(size_t size) { return impl_Memory_s_allocator(size); }
        static void operator delete(void* ptr);

        Callback(const Callback& other) :
            unk08(other.unk08),
            unk10(other.unk10),
            unk18(0),
            unk20(-1),
            unk30(0)
        {
            buffer38[0] = 0;
            unk240 = 0;
            buffer248[0] = 0;
        }
        virtual ~Callback();
        virtual R Invoke(const A& arg) = 0;

        uint64_t unk08;
        uint8_t unk10;
        uint64_t unk18;
        int64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        char buffer38[0x208];
        uint64_t unk240;
        char buffer248[0x200];
    };

    template <class Base, class T>
    class CallbackBind : public Base
    {
    public:
        virtual bnet_std::void_t Invoke(const HttpResponseInfo& arg);

        T* object;
        uint64_t method;
        uint64_t methodAdjust;
    };

    typedef Callback<bnet_std::void_t, HttpResponseInfo> HttpResponseCallback;
    typedef CallbackBind<HttpResponseCallback, DownloadFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle_142618e20
{
    ~CallbackHandle_142618e20();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle_142618e20 impl_UniquePtrFactory_Create(bnet::HttpResponseCallback* callback);

// Copies a bound DownloadFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle_142618e20 bnet_CallbackFactory_Create(const bnet::ChunkedUploadCallback& callback)
{
    return impl_UniquePtrFactory_Create(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace f4m_142618e20

// @f4 0x142618ed0
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VDownloadFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@
namespace f4m_142618ee0 {
void* impl_Memory_New(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create(void* self, void* value);

void* bnet_CallbackFactory_Create_2(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create(self, value);
    return self;
}
}   // namespace f4m_142618ee0

// @f4 0x142618f00
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$C
namespace f4m_142618f10 {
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
}   // namespace f4m_142618f10

// @f4 0x142618f30
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$C
namespace f4m_142618f40 {
void* impl_Memory_New_2(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_2(void* self, void* value);

void* bnet_CallbackFactory_Create_3(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_2(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_2(self, value);
    return self;
}
}   // namespace f4m_142618f40

// @f4 0x142618f60
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Call
namespace f4m_142618f70 {
void* impl_Memory_New_3(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_2(void* self, void* value);

void* bnet_CallbackFactory_Create_4(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_3(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_2(self, value);
    return self;
}
}   // namespace f4m_142618f70

// @f4 0x142618f90
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callba
namespace f4m_142618fa0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter_3(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create_3(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter_3);
}
}   // namespace f4m_142618fa0

// @f4 0x142618fc0
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callba
namespace f4m_142618fd0 {
void* impl_Memory_New_4(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_3(void* self, void* value);

void* bnet_CallbackFactory_Create_5(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_4(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_3(self, value);
    return self;
}
}   // namespace f4m_142618fd0

// @f4 0x142618ff0
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@
namespace f4m_142619000 {
void* impl_Memory_New_5(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_3(void* self, void* value);

void* bnet_CallbackFactory_Create_6(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_5(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_3(self, value);
    return self;
}
}   // namespace f4m_142619000

// @f4 0x142619020
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@
namespace f4m_142619030 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter_4(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create_4(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter_4);
}
}   // namespace f4m_142619030

// @f4 0x142619050
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@
namespace f4m_142619060 {
void* impl_Memory_New_6(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_4(void* self, void* value);

void* bnet_CallbackFactory_Create_7(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_6(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_4(self, value);
    return self;
}
}   // namespace f4m_142619060

// @f4 0x142619080
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@V?$
namespace f4m_142619090 {
void* impl_Memory_New_7(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_4(void* self, void* value);

void* bnet_CallbackFactory_Create_8(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_7(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_4(self, value);
    return self;
}
}   // namespace f4m_142619090

// @f4 0x1426190b0
// ??$Create@VFileChunk@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VFileChunk@bnet@@@2@PEAVFileChunk@2@@Z
namespace f4m_1426190c0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter_5(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create_5(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter_5);
}
}   // namespace f4m_1426190c0

// @f4 0x142619150
// ??$DefaultData@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@AEAAXXZ
namespace f4m_142619160 {
// src: placeholder name bnet_Callback_DefaultData (no PDB entry for this address)
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_142619160

// @f4 0x1426191a0
// ??$DefaultData@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@AEAAXXZ
namespace f4m_1426191b0 {
// src: placeholder name bnet_Callback_DefaultData_2 (no PDB entry for this address)
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData_2(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_1426191b0

// @f4 0x1426191f0
// ??$Delete@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@
namespace f4m_142619200 {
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
}   // namespace f4m_142619200

// @f4 0x142619220
// ??$Delete@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_142619230 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_2(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142619230

// @f4 0x142619250
// ??$Delete@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VDownloadFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@
namespace f4m_142619260 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_3(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142619260

// @f4 0x142619280
// ??$Delete@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@V?$UniquePtr@
namespace f4m_142619290 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_4(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142619290

// @f4 0x1426192b0
// ??$Delete@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpK
namespace f4m_1426192c0 {
struct HeapObject
{
    virtual void Destroy(uint32_t deleteFlags);
};

extern void (*DAT_1465a34c0)(void* memory);

void impl_Memory_Delete_5(HeapObject* object)
{
    if (object)
    {
        object->Destroy(0);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426192c0

// @f4 0x1426192e0
// ??$Delete@V?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChu
namespace f4m_1426192f0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_6(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426192f0

// @f4 0x142619310
// ??$Delete@VFileChunk@bnet@@@Memory@_impl@bnet@@SAXPEAVFileChunk@2@@Z
namespace f4m_142619320 {
extern void* DAT_1465a34c0;

void bnet_FileChunk_dtor(void* apArg1);

void impl_Memory_Delete_7(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_FileChunk_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142619320

// @f4 0x142619340
// ??$Deleter@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@2
namespace f4m_142619350 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_6(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142619350

// @f4 0x142619370
// ??$Deleter@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_142619380 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_7(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142619380

// @f4 0x1426193a0
// ??$Deleter@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VDownloadFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo
namespace f4m_1426193b0 {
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
}   // namespace f4m_1426193b0

// @f4 0x1426193d0
// ??$Deleter@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@V?$UniquePtr
namespace f4m_1426193e0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_2(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426193e0

// @f4 0x142619400
// ??$Deleter@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@V?$UniquePtr@VCdp
namespace f4m_142619410 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_3(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142619410

// @f4 0x142619430
// ??$Deleter@V?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@V?$UniquePtr@VFileCh
namespace f4m_142619440 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_4(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142619440

// @f4 0x142619460
// ??$Deleter@VFileChunk@bnet@@@Memory@_impl@bnet@@SAXPEAVFileChunk@2@@Z
namespace f4m_142619470 {
extern void* DAT_1465a34c0;

void bnet_FileChunk_dtor(void* apArg1);

void impl_Memory_Deleter_5(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_FileChunk_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142619470

// @f4 0x142619490
// ??$Log@VBdkTestLogT@bnet@@@Logger@bnet@@SAXW4LoggerSeverity@1@PEBDZZ
namespace f4m_1426194a0 {
extern bool bnet_BdkTestLogT_s_isEnabled;
extern uint32_t bnet_BdkTestLogT_s_channel;

void bnet_Logger_Log(void* context, uint32_t channel, const char* tag, const char* format, va_list args);

void bnet_Logger_Log_2(void* context, const char* format, ...)
{
    if (bnet_BdkTestLogT_s_isEnabled)
    {
        va_list args;
        va_start(args, format);
        bnet_Logger_Log(context, bnet_BdkTestLogT_s_channel, "BDK Test", format, args);
    }
}
}   // namespace f4m_1426194a0

// @f4 0x1426194d0
// ??$New@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VDownloadFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseIn
namespace f4m_1426194e0 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*impl_Memory_s_allocator)(size_t size);

inline void* operator new(size_t, void* where) throw()
{
    return where;
}
inline void operator delete(void*, void*) throw()
{
}

namespace bnet_std {
struct void_t {
};
}  // namespace bnet_std

namespace bnet {

// A request handle that starts out empty.  src: reasoned name
struct RequestHandle {
    RequestHandle() : pointer(0) {}
    void* pointer;
};

// A pending request: its handle and id.  src: reasoned name
struct PendingRequest {
    PendingRequest() : id(-1) {}
    RequestHandle handle;
    int64_t id;
};

class HttpResponseInfo;
class DownloadFlow;

// A completion callback with its pending result.  src: RTTI bnet::Callback
template <class Result, class Info>
class Callback {
public:
    Callback(const Callback& other) : owner(other.owner), enabled(other.enabled), response(0), hasResponse(false), info(0), hasInfo(false)
    {
    }
    virtual ~Callback();

    void* owner;
    bool enabled;
    Result result;
    PendingRequest request;
    char unknown010[8];
    void* response;
    bool hasResponse;
    char unknown021[0x207];
    void* info;
    bool hasInfo;
    char unknown231[0x1ff];
};

// A callback bound to a flow's member function.  src: RTTI bnet::CallbackBind
template <class Base, class Flow>
class CallbackBind : public Base {
public:
    CallbackBind(const CallbackBind& other) : Base(other), flow(other.flow), method(other.method), adjust(other.adjust)
    {
    }

    Flow* flow;
    void* method;
    void* adjust;
};

}  // namespace bnet

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::DownloadFlow> BoundCallback;

// Makes a fresh copy of the bound callback.
BoundCallback* impl_Memory_New_8(const BoundCallback* callback)
{
    return new (impl_Memory_s_allocator(sizeof(BoundCallback))) BoundCallback(*callback);
}
}   // namespace f4m_1426194e0

// @f4 0x142619570
// ??$New@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VDownloadFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@
namespace f4m_142619580 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14303b2f8[];
    extern void* DAT_143052288[];
}

struct _142619580_Sub1 {
    uint64_t m00;
    _142619580_Sub1() : m00((uint64_t)-1) {}
};

struct _142619580_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142619580_Sub2() : m00(0), m08(0) {}
};

struct _142619580_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    _142619580_Sub1 s1;
    uint8_t pad28[8];
    _142619580_Sub2 s2;
    uint8_t pad40[0x200];
    _142619580_Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _142619580_Base(_142619580_Base& o)
        : vtbl(DAT_14303b2f8), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct _142619580_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142619580_CallbackBind : public _142619580_Base {
    _142619580_Tail tail;

    _142619580_CallbackBind(_142619580_CallbackBind& o)
        : _142619580_Base(o)
    {
        vtbl = DAT_143052288;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142619580_CallbackBind* Clone_142619580();
};

_142619580_CallbackBind* _142619580_CallbackBind::Clone_142619580() {
    return new _142619580_CallbackBind(*this);
}
}   // namespace f4m_142619580

// @f4 0x142619620
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@V?$UniqueP
namespace f4m_142619630 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_143052170[];
    extern void* DAT_1430521a8[];
}

struct _142619630_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _142619630_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _142619630_Sub1 {
    uint64_t m00;
    _142619630_Sub1() : m00((uint64_t)-1) {}
};

struct _142619630_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142619630_Sub2() : m00(0), m08(0) {}
};

struct _142619630_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142619630_Zero3 z;
    _142619630_Sub1 s1;
    uint8_t pad38[8];
    _142619630_Sub2 s2;
    uint8_t pad50[0x200];
    _142619630_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _142619630_Base(const _142619630_Base& o)
        : vtbl(DAT_143052170), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _142619630_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142619630_CallbackBind : public _142619630_Base {
    _142619630_Tail tail;

    _142619630_CallbackBind(const _142619630_CallbackBind& o)
        : _142619630_Base(o)
    {
        vtbl = DAT_1430521a8;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142619630_CallbackBind* Clone();
};

_142619630_CallbackBind* _142619630_CallbackBind::Clone() {
    return new _142619630_CallbackBind(*this);
}
}   // namespace f4m_142619630

// @f4 0x1426196d0
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@V?$UniquePtr@
namespace f4m_1426196e0 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_143052170[];
    extern void* DAT_1430521a8[];
}

struct _1426196e0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1426196e0_MovePair(_1426196e0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1426196e0_Sub1 {
    uint64_t m00;
    _1426196e0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426196e0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426196e0_Sub2() : m00(0), m08(0) {}
};

struct _1426196e0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426196e0_MovePair mp;
    uint64_t p28;
    _1426196e0_Sub1 s1;
    uint8_t pad38[8];
    _1426196e0_Sub2 s2;
    uint8_t pad50[0x200];
    _1426196e0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _1426196e0_Base(_1426196e0_Base& o)
        : vtbl(DAT_143052170), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1426196e0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426196e0_CallbackBind : public _1426196e0_Base {
    _1426196e0_Tail tail;

    _1426196e0_CallbackBind(_1426196e0_CallbackBind& o)
        : _1426196e0_Base(o)
    {
        vtbl = DAT_1430521a8;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426196e0_CallbackBind* MoveClone();
};

_1426196e0_CallbackBind* _1426196e0_CallbackBind::MoveClone() {
    return new _1426196e0_CallbackBind(*this);
}
}   // namespace f4m_1426196e0

// @f4 0x142619790
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@V?$UniquePtr@VC
namespace f4m_1426197a0 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_1430521e0[];
    extern void* DAT_143052218[];
}

struct _1426197a0_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _1426197a0_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _1426197a0_Sub1 {
    uint64_t m00;
    _1426197a0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426197a0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426197a0_Sub2() : m00(0), m08(0) {}
};

struct _1426197a0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426197a0_Zero3 z;
    _1426197a0_Sub1 s1;
    uint8_t pad38[8];
    _1426197a0_Sub2 s2;
    uint8_t pad50[0x200];
    _1426197a0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _1426197a0_Base(const _1426197a0_Base& o)
        : vtbl(DAT_1430521e0), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _1426197a0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426197a0_CallbackBind : public _1426197a0_Base {
    _1426197a0_Tail tail;

    _1426197a0_CallbackBind(const _1426197a0_CallbackBind& o)
        : _1426197a0_Base(o)
    {
        vtbl = DAT_143052218;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426197a0_CallbackBind* Clone();
};

_1426197a0_CallbackBind* _1426197a0_CallbackBind::Clone() {
    return new _1426197a0_CallbackBind(*this);
}
}   // namespace f4m_1426197a0

// @f4 0x142619840
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpK
namespace f4m_142619850 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_1430521e0[];
    extern void* DAT_143052218[];
}

struct _142619850_MovePair {
    uint64_t p18;
    uint64_t p20;
    _142619850_MovePair(_142619850_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _142619850_Sub1 {
    uint64_t m00;
    _142619850_Sub1() : m00((uint64_t)-1) {}
};

struct _142619850_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142619850_Sub2() : m00(0), m08(0) {}
};

struct _142619850_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142619850_MovePair mp;
    uint64_t p28;
    _142619850_Sub1 s1;
    uint8_t pad38[8];
    _142619850_Sub2 s2;
    uint8_t pad50[0x200];
    _142619850_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _142619850_Base(_142619850_Base& o)
        : vtbl(DAT_1430521e0), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _142619850_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142619850_CallbackBind : public _142619850_Base {
    _142619850_Tail tail;

    _142619850_CallbackBind(_142619850_CallbackBind& o)
        : _142619850_Base(o)
    {
        vtbl = DAT_143052218;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142619850_CallbackBind* MoveClone();
};

_142619850_CallbackBind* _142619850_CallbackBind::MoveClone() {
    return new _142619850_CallbackBind(*this);
}
}   // namespace f4m_142619850

// @f4 0x142619900
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@V?$UniquePtr@VFile
namespace f4m_142619910 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14303b4d8[];
    extern void* DAT_143052250[];
}

struct _142619910_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _142619910_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _142619910_Sub1 {
    uint64_t m00;
    _142619910_Sub1() : m00((uint64_t)-1) {}
};

struct _142619910_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142619910_Sub2() : m00(0), m08(0) {}
};

struct _142619910_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142619910_Zero3 z;
    _142619910_Sub1 s1;
    uint8_t pad38[8];
    _142619910_Sub2 s2;
    uint8_t pad50[0x200];
    _142619910_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _142619910_Base(const _142619910_Base& o)
        : vtbl(DAT_14303b4d8), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _142619910_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142619910_CallbackBind : public _142619910_Base {
    _142619910_Tail tail;

    _142619910_CallbackBind(const _142619910_CallbackBind& o)
        : _142619910_Base(o)
    {
        vtbl = DAT_143052250;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142619910_CallbackBind* Clone();
};

_142619910_CallbackBind* _142619910_CallbackBind::Clone() {
    return new _142619910_CallbackBind(*this);
}
}   // namespace f4m_142619910

// @f4 0x1426199b0
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChu
namespace f4m_1426199c0 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14303b4d8[];
    extern void* DAT_143052250[];
}

struct _1426199c0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1426199c0_MovePair(_1426199c0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1426199c0_Sub1 {
    uint64_t m00;
    _1426199c0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426199c0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426199c0_Sub2() : m00(0), m08(0) {}
};

struct _1426199c0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426199c0_MovePair mp;
    uint64_t p28;
    _1426199c0_Sub1 s1;
    uint8_t pad38[8];
    _1426199c0_Sub2 s2;
    uint8_t pad50[0x200];
    _1426199c0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _1426199c0_Base(_1426199c0_Base& o)
        : vtbl(DAT_14303b4d8), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1426199c0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426199c0_CallbackBind : public _1426199c0_Base {
    _1426199c0_Tail tail;

    _1426199c0_CallbackBind(_1426199c0_CallbackBind& o)
        : _1426199c0_Base(o)
    {
        vtbl = DAT_143052250;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426199c0_CallbackBind* MoveClone();
};

_1426199c0_CallbackBind* _1426199c0_CallbackBind::MoveClone() {
    return new _1426199c0_CallbackBind(*this);
}
}   // namespace f4m_1426199c0

// @f4 0x142619a70
// ??$New@VCdpFileInfoRequest@bnet@@AEBVGlobalInfo@2@AEBVUser@2@AEAVCdpFileLocation@2@AEAW4Platform@2@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V
namespace f4m_142619a80 {
class Obj_FUN_14269a770
{
public:
    Obj_FUN_14269a770(void* a1, void* a2, void* a3, uint32_t a4, void* a5);
    char storage[0x22668];
};

extern void* (*impl_Memory_s_allocator)(size_t);

Obj_FUN_14269a770* impl_Memory_New_9(void* a1, void* a2, void* a3, const uint32_t& a4, void* a5)
{
    return new (impl_Memory_s_allocator(sizeof(Obj_FUN_14269a770))) Obj_FUN_14269a770(a1, a2, a3, a4, a5);
}
}   // namespace f4m_142619a80

// @f4 0x142619b00
// ??$New@VCdpKeyRequest@bnet@@AEAVGlobalInfo@2@AEAVInternalUser@2@AEAVCdpFileLocation@2@AEAW4Platform@2@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDo
namespace f4m_142619b10 {
typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
extern "C" AllocateFn impl_Memory_s_allocator;

inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

namespace bnet_CdpKeyRequest_ctor {
struct Request {
    char storage[0x22668];
    Request(__int64 globalInfo, __int64 internalUser, __int64 fileLocation,
            unsigned int platform, __int64 callback);
};
}

namespace bnet { namespace _impl { namespace Memory {
// New<CdpKeyRequest, GlobalInfo&, InternalUser&, CdpFileLocation&, Platform&, CallbackBind&&>  // src: PDB 1.10.155
__int64 New(__int64 globalInfo, __int64 internalUser, __int64 fileLocation,
            const unsigned int* platform, __int64 callback)
{
    void* memory = (void*)impl_Memory_s_allocator(0x22668);
    return (__int64)new (memory) bnet_CdpKeyRequest_ctor::Request(
        globalInfo, internalUser, fileLocation, *platform, callback);
}
}}}
}   // namespace f4m_142619b10

// @f4 0x142619b90
// ??$New@VFileChunk@bnet@@QEAVDownloadFlow@2@AEAPEAEAEA_KAEA_KAEAPEAVSharedMutex@_impl@2@@Memory@_impl@bnet@@SAPEAVFileChunk@2@$$QEBQEAVDownloadFlow@2@AEAPEAEAEA_K2AEAPEAVSharedMutex@12@@Z
namespace f4m_142619ba0 {
extern void* (*impl_Memory_s_allocator)(size_t);
struct ContextPrefix {  unsigned __int64 field000; unsigned __int64 field008; unsigned __int64 field010; unsigned __int64 field018; unsigned __int64 field020; unsigned __int64 field028; unsigned __int64 field030; unsigned __int64 field038; unsigned __int64 field040; unsigned __int64 field048; unsigned __int64 field050; unsigned __int64 field058; unsigned __int64 field060; unsigned __int64 field068; unsigned __int64 field070; unsigned __int64 field078; unsigned __int64 field080; unsigned __int64 field088; unsigned __int64 field090; unsigned __int64 field098; unsigned __int64 field0a0; unsigned __int64 field0a8; unsigned __int64 field0b0; unsigned __int64 field0b8; unsigned __int64 field0c0; unsigned __int64 field0c8; unsigned __int64 field0d0; unsigned __int64 field0d8; unsigned __int64 field0e0; unsigned __int64 field0e8; unsigned __int64 field0f0; unsigned __int64 field0f8; unsigned __int64 field100; unsigned __int64 field108; unsigned __int64 field110; unsigned __int64 field118; unsigned __int64 field120; unsigned __int64 field128; unsigned __int64 field130; unsigned __int64 field138; unsigned __int64 field140; unsigned __int64 field148; unsigned __int64 field150; unsigned __int64 field158; unsigned __int64 field160; unsigned __int64 field168; unsigned __int64 field170; unsigned __int64 field178; unsigned __int64 field180; unsigned __int64 field188; unsigned __int64 field190; unsigned __int64 field198; };
struct AllocationInterface { unsigned __int64 field00; };
struct FactoryContext:public ContextPrefix,public AllocationInterface {};
class _FUN_1425de040 { public: _FUN_1425de040(AllocationInterface*,void*,void*,void*,void*); };
_FUN_1425de040* impl_Memory_New_10(FactoryContext* const& first,void* const& second,void* const& third,void* const& fourth,void* const& fifth) {
 return new(impl_Memory_s_allocator(0x30)) _FUN_1425de040(static_cast<AllocationInterface*>(first),second,third,fourth,fifth);
}
}   // namespace f4m_142619ba0

// @f4 0x142619c30
// ??$New@VFileDownloader@bnet@@PEBDPEAEAEB_K_KV?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@2@VOnOperationCompleted@2@AEBUPlatformInfo@Conn
namespace f4m_142619c40 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook
extern void (*DAT_1465a34c0)(void* p);                   // bnet free hook

namespace bnet
{
    // The 0x408-byte object this factory builds; its constructor is unnamed in the symbol map.
    namespace bnet_FileDownloader_ctor
    {
        struct Object
        {
            Object(void* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, void* apArg7);


            char data[0x408];
        };
    }
    using bnet_FileDownloader_ctor::Object;

    // Allocates the object through the bnet allocation hook and constructs it from the arguments. Real name unknown.
    Object* impl_Memory_New_11(void* const& arArg1, void* const& arArg2, void* const& arArg3, void* const& arArg4,
                          void* apArg5, void* apArg6, void* apArg7)
    {
        Object* pObject = new (impl_Memory_s_allocator(sizeof(Object))) Object(arArg1, arArg2, arArg3, arArg4, apArg5, apArg6, apArg7);
        return pObject;
    }
}
}   // namespace f4m_142619c40

// @f4 0x142619ce0
// ??$New@VUgcArgLessRequest@bnet@@AEAVInternalUser@2@AEAVGlobalInfo@2@PEBDAEAY0CB@$$CBDW4HttpMethod@2@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VDownloadFlow@2@@2@@Mem
namespace f4m_142619cf0 {
// src: reasoned -- allocator + out-of-line constructor family
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

namespace bnet_UgcArgLessRequest_ctor {
struct Obj {
    Obj(void* a, void* b, void* c, void* d, unsigned int e, void* f);
};
}

void* impl_Memory_New_12(void* p1, void* p2, void** p3, void* p4, int* p5, void* p6)
{
    return new (impl_Memory_s_allocator(0x22668))
        bnet_UgcArgLessRequest_ctor::Obj(p1, p2, *p3, p4, (unsigned int)*p5, p6);
}
}   // namespace f4m_142619cf0

// @f4 0x142619dd0
// ??$SetData@V?$UniquePtr@VFileChunk@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VFileChunk@bnet@@@1@@Z
namespace f4m_142619de0 {
// Move-assign a payload-and-destroyer pair into this object and release the
// pair the argument was holding. src: reasoned name (34 byte-identical copies)

struct Inner142619de0 {
    void* object;                 // 0x00
    void (*destroy)(void*);       // 0x08
};

struct Outer142619de0 {
    uint64_t unknown0;            // 0x00
    uint64_t unknown8;            // 0x08
    bool     hasValue;            // 0x10
    uint32_t unknown14;           // 0x14
    Inner142619de0 inner;         // 0x18
};

void bnet_Callback_SetData(Outer142619de0* self, Inner142619de0* other)
{
    self->hasValue = true;

    Inner142619de0& mine = self->inner;
    void (*selfDestroy)(void*) = mine.destroy;
    void (*otherDestroy)(void*) = other->destroy;
    Inner142619de0* src = other;
    mine.destroy = otherDestroy;
    src->destroy = selfDestroy;

    void* selfObject = mine.object;
    void* otherObject = src->object;
    mine.object = otherObject;
    src->object = selfObject;

    if (src->destroy)
        src->destroy(src->object);
    src->object = 0;
}
}   // namespace f4m_142619de0

// @f4 0x142619e20
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VDownloadFlow@2@@2@@?$UniquePtr@V?$CallbackBind@
namespace f4m_142619e30 {
namespace bnet {

class BaseTarget_142619e30 {};
class DerivedSource_142619e30 : public BaseTarget_142619e30 {};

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
bnet::UniquePtr<bnet::BaseTarget_142619e30> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142619e30>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142619e30*))
{
    bnet::UniquePtr<bnet::DerivedSource_142619e30> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142619e30>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142619e30>(static_cast<bnet::BaseTarget_142619e30*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142619e30

// @f4 0x142619e50
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VDownloadFlow@2@@2@@UniquePtrFactory@_impl@bnet@
namespace f4m_142619e60 {
extern const char impl_Memory_Deleter_8[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_8, key, 0);
    return self;
}
}   // namespace f4m_142619e60

// @f4 0x142619e80
// ??$StaticCast@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VD
namespace f4m_142619e90 {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace bnet {

class TargetObject;

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace bnet

bnet::UniquePtr<bnet::TargetObject> bnet_UniquePtr_StaticCast_2(
    bnet::UniquePtr<bnet::TargetObject>&& ptr,
    void (*newDeleter)(bnet::TargetObject*))
{
    return bnet::UniquePtr<bnet::TargetObject>(bnet::UniquePtr<bnet::TargetObject>(ptr.Release(), newDeleter));
}
}   // namespace f4m_142619e90

// @f4 0x142619eb0
// ??$StaticCast@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VD
namespace f4m_142619ec0 {
struct Request142619ec0;
// The completion callback.
void impl_Memory_Deleter_6(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_2(Request142619ec0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142619ec0 {
    Request142619ec0* impl_UniquePtrFactory_StaticCast_2(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_6 as its callback.
Request142619ec0* Request142619ec0::impl_UniquePtrFactory_StaticCast_2(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_2(this, name, impl_Memory_Deleter_6, context, 0);
    return this;
}
}   // namespace f4m_142619ec0

// @f4 0x142619ee0
// ??$StaticCast@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlo
namespace f4m_142619ef0 {
namespace bnet {

class BaseTarget_142619ef0 {};
class DerivedSource_142619ef0 : public BaseTarget_142619ef0 {};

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
bnet::UniquePtr<bnet::BaseTarget_142619ef0> bnet_UniquePtr_StaticCast_3(
    bnet::UniquePtr<bnet::DerivedSource_142619ef0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142619ef0*))
{
    bnet::UniquePtr<bnet::DerivedSource_142619ef0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142619ef0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142619ef0>(static_cast<bnet::BaseTarget_142619ef0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142619ef0

// @f4 0x142619f10
// ??$StaticCast@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlo
namespace f4m_142619f20 {
struct Request142619f20;
// The completion callback.
void impl_Memory_Deleter_7(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_3(Request142619f20* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142619f20 {
    Request142619f20* impl_UniquePtrFactory_StaticCast_3(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_7 as its callback.
Request142619f20* Request142619f20::impl_UniquePtrFactory_StaticCast_3(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_3(this, name, impl_Memory_Deleter_7, context, 0);
    return this;
}
}   // namespace f4m_142619f20

// @f4 0x142619f40
// ??$StaticCast@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@2
namespace f4m_142619f50 {
namespace bnet {

class BaseTarget_142619f50 {};
class DerivedSource_142619f50 : public BaseTarget_142619f50 {};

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
bnet::UniquePtr<bnet::BaseTarget_142619f50> bnet_UniquePtr_StaticCast_4(
    bnet::UniquePtr<bnet::DerivedSource_142619f50>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142619f50*))
{
    bnet::UniquePtr<bnet::DerivedSource_142619f50> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142619f50>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142619f50>(static_cast<bnet::BaseTarget_142619f50*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142619f50

// @f4 0x142619f70
// ??$StaticCast@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@2
namespace f4m_142619f80 {
struct Request142619f80;
// The completion callback.
void impl_Memory_Deleter_9(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_4(Request142619f80* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142619f80 {
    Request142619f80* impl_UniquePtrFactory_StaticCast_4(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_9 as its callback.
Request142619f80* Request142619f80::impl_UniquePtrFactory_StaticCast_4(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_4(this, name, impl_Memory_Deleter_9, context, 0);
    return this;
}
}   // namespace f4m_142619f80

// @f4 0x142619fa0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet
namespace f4m_142619fb0 {
namespace bnet {

class BaseTarget_142619fb0 {};
class DerivedSource_142619fb0 : public BaseTarget_142619fb0 {};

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
bnet::UniquePtr<bnet::BaseTarget_142619fb0> bnet_UniquePtr_StaticCast_5(
    bnet::UniquePtr<bnet::DerivedSource_142619fb0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142619fb0*))
{
    bnet::UniquePtr<bnet::DerivedSource_142619fb0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142619fb0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142619fb0>(static_cast<bnet::BaseTarget_142619fb0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142619fb0

// @f4 0x142619fd0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$UniquePtr@V?$Cal
namespace f4m_142619fe0 {
void impl_Memory_Deleter_10();

class Object_142619fe0
{
public:
    Object_142619fe0* impl_UniquePtrFactory_StaticCast_5(void* arg, void* unused, void* c);
    void bnet_UniquePtr_StaticCast_5(void* arg, void (*callback)(), void* c, int flags);
};

Object_142619fe0* Object_142619fe0::impl_UniquePtrFactory_StaticCast_5(void* arg, void* unused, void* c)
{
    bnet_UniquePtr_StaticCast_5(arg, impl_Memory_Deleter_10, c, 0);
    return this;
}
}   // namespace f4m_142619fe0

// @f4 0x14261a000
// ??$_Copy_impl@PEAEPEAE@std@@YAPEAEPEAE00@Z
namespace f4m_14261a010 {
extern "C" void* imp_memmove;

extern "C" void* std_Copy_impl(void* dst, void* src, void* end)
{
    size_t count = reinterpret_cast<uint8_t*>(src) - reinterpret_cast<uint8_t*>(dst);
    void* result = reinterpret_cast<uint8_t*>(end) + count;
    memmove(end, dst, count);
    return result;
}
}   // namespace f4m_14261a010

// @f4 0x14261a040
// ??$_Copy_impl@PEAEPEAE@std@@YAPEAEPEAE00U_Scalar_ptr_iterator_tag@0@@Z
namespace f4m_14261a050 {
// Copies the half-open byte range [a1, a2) to the destination a3 and returns
// the address just past the end of the copied destination range.
char* std_Copy_impl_2(char* a1, char* a2, char* a3) {
    size_t n = static_cast<size_t>(a2 - a1);
    memmove(a3, a1, n);
    return a3 + n;
}
}   // namespace f4m_14261a050

// @f4 0x14261a0f0
// ??$_Move@PEAEPEAE@std@@YAPEAEPEAE00@Z
namespace f4m_14261a100 {
extern "C" void* imp_memmove;

extern "C" void* std_Move(void* dst, void* src, void* end)
{
    size_t count = reinterpret_cast<uint8_t*>(src) - reinterpret_cast<uint8_t*>(dst);
    void* result = reinterpret_cast<uint8_t*>(end) + count;
    memmove(end, dst, count);
    return result;
}
}   // namespace f4m_14261a100

// @f4 0x14261a130
// ??$_Move@PEAEPEAE@std@@YAPEAEPEAE00U_Scalar_ptr_iterator_tag@0@@Z
namespace f4m_14261a140 {
extern "C" void* imp_memmove;

extern "C" void* std_Move_2(void* dst, void* src, void* end)
{
    size_t count = reinterpret_cast<uint8_t*>(src) - reinterpret_cast<uint8_t*>(dst);
    void* result = reinterpret_cast<uint8_t*>(end) + count;
    memmove(end, dst, count);
    return result;
}
}   // namespace f4m_14261a140

// @f4 0x14261a170
// ??$_Ucopy@PEAE@?$vector@EV?$StdAllocator@E@_impl@bnet@@@std@@IEAAPEAEPEAE00@Z
namespace f4m_14261a180 {
// The result block the callee fills in; this caller does not read it.
struct Result1a180
{
	void* m_first;   // 00
	void* m_second;  // 08
};

// An empty tag passed by value.
struct Tag1a180
{
};

int std_Uninit_copy(void* a_first, void* a_second, void* a_third, Result1a180* a_result, Tag1a180 a_tag);

// Drops its first argument and calls std_Uninit_copy with the other three, a local result block and a tag.
int std_vector_Ucopy(void* a_context, void* a_first, void* a_second, void* a_third)
{
	Result1a180 result;
	return std_Uninit_copy(a_first, a_second, a_third, &result, Tag1a180());
}
}   // namespace f4m_14261a180

// @f4 0x14261a1a0
// ??$_Umove@PEAE@?$vector@EV?$StdAllocator@E@_impl@bnet@@@std@@IEAAPEAEPEAE00@Z
namespace f4m_14261a1b0 {
struct NonscalarPtrIteratorTag {};
struct WrappedAllocator {};

void* std_Uninit_move(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

// A std::vector instantiation (element type not recoverable from the copy).
class Vector_14261a1b0
{
public:
    void* Ucopy(void* first, void* last, void* dest);
};

// src: reasoned name (std::vector::_Ucopy: uninitialized copy of [first, last) to dest with the vector's allocator)
void* Vector_14261a1b0::Ucopy(void* first, void* last, void* dest)
{
    WrappedAllocator allocator;
    return std_Uninit_move(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_14261a1b0

// @f4 0x14261a1d0
// ??$_Uninit_copy@PEAEPEAEV?$StdAllocator@E@_impl@bnet@@@std@@YAPEAEPEAE00AEAU?$_Wrap_alloc@V?$StdAllocator@E@_impl@bnet@@@0@U_Nonscalar_ptr_iterator_tag@0@@Z
namespace f4m_14261a1e0 {
unsigned char* std_Uninit_copy(const unsigned char* first, const unsigned char* last, unsigned char* dest)
{
    unsigned char* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
            ::new ((void*)dest) unsigned char(*first);
    }
    catch (...)
    {
        throw;
    }
    return dest;
}
}   // namespace f4m_14261a1e0

// @f4 0x14261a200
// ??$_Uninit_copy@PEAEPEAEV?$StdAllocator@E@_impl@bnet@@@std@@YAPEAEPEAE00AEAU?$_Wrap_alloc@V?$StdAllocator@E@_impl@bnet@@@0@U_Scalar_ptr_iterator_tag@0@@Z
namespace f4m_14261a210 {
struct Tag
{
};
void std_Uninit_copy(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninit_copy_2(void* apA, void* apB, void* apC, void* apD)
{
	std_Uninit_copy(apA, apB, apC, apD, Tag());
}
}   // namespace f4m_14261a210

// @f4 0x14261a220
// ??$_Uninit_def_fill_n@PEAE_KV?$StdAllocator@E@_impl@bnet@@E@std@@YAXPEAE_KAEAU?$_Wrap_alloc@V?$StdAllocator@E@_impl@bnet@@@0@0U_Nonscalar_ptr_iterator_tag@0@@Z
namespace f4m_14261a230 {
// std_Uninit_def_fill_n: clears n bytes at p, ignoring a null pointer.
void std_Uninit_def_fill_n(unsigned char *p, unsigned long long n)
{
    try
    {
        while (n)
        {
            if (p)
                *p = 0;
            ++p;
            --n;
        }
    }
    catch (...)
    {
        throw;
    }
}
}   // namespace f4m_14261a230

// @f4 0x14261a250
// ??$_Uninit_def_fill_n@PEAE_KV?$StdAllocator@E@_impl@bnet@@E@std@@YAXPEAE_KAEAU?$_Wrap_alloc@V?$StdAllocator@E@_impl@bnet@@@0@0U_Scalar_ptr_iterator_tag@0@@Z
namespace f4m_14261a260 {
struct Tag
{
};
void std_Uninit_def_fill_n(void* apA, void* apB, void* apC, int aiD, Tag aTag);

void std_Uninit_def_fill_n_2(void* apA, void* apB, void* apC)
{
	std_Uninit_def_fill_n(apA, apB, apC, 0, Tag());
}
}   // namespace f4m_14261a260

// @f4 0x14261a270
// ??$_Uninit_move@PEAEPEAEV?$StdAllocator@E@_impl@bnet@@E@std@@YAPEAEPEAE00AEAU?$_Wrap_alloc@V?$StdAllocator@E@_impl@bnet@@@0@0U_Nonscalar_ptr_iterator_tag@0@@Z
namespace f4m_14261a280 {
unsigned char* std_Uninit_move(const unsigned char* first, const unsigned char* last, unsigned char* dest)
{
    unsigned char* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
            ::new ((void*)dest) unsigned char(*first);
    }
    catch (...)
    {
        throw;
    }
    return dest;
}
}   // namespace f4m_14261a280

// @f4 0x14261a2a0
// ??$_Uninit_move@PEAEPEAEV?$StdAllocator@E@_impl@bnet@@E@std@@YAPEAEPEAE00AEAU?$_Wrap_alloc@V?$StdAllocator@E@_impl@bnet@@@0@0U_Scalar_ptr_iterator_tag@0@@Z
namespace f4m_14261a2b0 {
struct NonscalarPtrIteratorTag {};

void* std_Uninit_move(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_14261a2b0(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_14261a2b0

// @f4 0x14261a2c0
// ??$_Uninitialized_copy@PEAEPEAEU?$_Wrap_alloc@V?$StdAllocator@E@_impl@bnet@@@std@@@std@@YAPEAEPEAE00AEAU?$_Wrap_alloc@V?$StdAllocator@E@_impl@bnet@@@0@@Z
namespace f4m_14261a2d0 {
struct Tag
{
};
void std_Uninit_copy(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy(void* apA, void* apB, void* apC, void* apD)
{
	std_Uninit_copy(apA, apB, apC, apD, Tag());
}
}   // namespace f4m_14261a2d0

// @f4 0x14261a2e0
// ??$_Uninitialized_default_fill_n@PEAE_KU?$_Wrap_alloc@V?$StdAllocator@E@_impl@bnet@@@std@@@std@@YAXPEAE_KAEAU?$_Wrap_alloc@V?$StdAllocator@E@_impl@bnet@@@0@@Z
namespace f4m_14261a2f0 {
struct Tag
{
};
void std_Uninit_def_fill_n(void* apA, void* apB, void* apC, int aiD, Tag aTag);

void std_Uninitialized_default_fill_n(void* apA, void* apB, void* apC)
{
	std_Uninit_def_fill_n(apA, apB, apC, 0, Tag());
}
}   // namespace f4m_14261a2f0

// @f4 0x14261a300
// ??$_Uninitialized_move@PEAEPEAEU?$_Wrap_alloc@V?$StdAllocator@E@_impl@bnet@@@std@@@std@@YAPEAEPEAE00AEAU?$_Wrap_alloc@V?$StdAllocator@E@_impl@bnet@@@0@@Z
namespace f4m_14261a310 {
struct NonscalarPtrIteratorTag {};

void* std_Uninit_move(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_14261a310(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_14261a310

// @f4 0x14261ad60
// ??0?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_14261ad70 {

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { last = first; }

    char* first;
    char* last;
    char* end;
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

template <int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const FixedString& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(other.c_str(), other.length());
    }
    size_t capacity() const { return m_data.end - m_data.first; }
    const char* c_str() const { return capacity() ? &m_data.first[0] : m_buffer; }
    uint64_t length() const { return m_length; }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<10, 1, 1, StdAllocator<char>>::FixedString(const FixedString<10, 1, 1, StdAllocator<char>>&);
}  // namespace _impl
}  // namespace bnet

}   // namespace f4m_14261ad70

// @f4 0x14261adc0
// ??0?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_14261add0 {
void detail_FixedString_ctor(void* apThis);

void* impl_FixedString_ctor(void* apThis)
{
	detail_FixedString_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14261add0

// @f4 0x14261ade0
// ??0?$FixedString@D$09$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_14261adf0 {
// src: PC_PDB_2019 0x142594330 (Append) -- copy constructor of the bnet fixed string: clears, then appends the source text.
namespace bnet { namespace _impl {
template <class T> class StdAllocator;
namespace _detail {
template <class T, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const FixedString& other);
    const T* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
private:
    void Append(const T* text, unsigned __int64 length);
    std::vector<T> m_heap;
    volatile unsigned __int64 m_length;
    T m_inline[N];
};

template <class T, int N, int A, int B, class Alloc>
FixedString<T, N, A, B, Alloc>::FixedString(const FixedString& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    Append(other.c_str(), length);
}

template FixedString<char, 10, 1, 1, StdAllocator<char> >::FixedString(const FixedString<char, 10, 1, 1, StdAllocator<char> >&);
} } }
}   // namespace f4m_14261adf0

// @f4 0x14261ae40
// ??0?$FixedString@D$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@$$QEAV0123@@Z
namespace f4m_14261ae50 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

namespace bnet { namespace _impl { namespace _detail {
template <class CharT, int N, int A, int B, class Alloc>
class FixedString {
public:
    std::vector<CharT, Alloc> heap;
    size_t len;
    CharT buf[N + 1];

    FixedString(FixedString&& other);
private:
    void Append(const CharT* s, size_t n);
};
}}}

template <>
bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        Append(other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_14261ae50

// @f4 0x14261aef0
// ??0?$FixedVector@E$0CA@$00V?$StdAllocator@E@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_14261af00 {
// src: PC_PDB_2019 0x14261af00
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_14261af00 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_14261af00(void* apFirst, void* apLast);
};

void impl_FixedVector_op_assign(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_14261af00::FixedVectorImpl_14261af00(void* apFirst, void* apLast)
{
	m_p3 = 0;
	impl_FixedVector_op_assign(this, apFirst, apLast);
}
}   // namespace f4m_14261af00

// @f4 0x14261b0d0
// ??0CdpFileLocation@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_14261b0e0 {
// The heap half of the string.
struct CharBlock
{
    CharBlock() : first(0), last(0), limit(0) {}
    ~CharBlock();

    void clear() { last = first; }
    size_t capacity() const { return limit - first; }

    char* first;
    char* last;
    char* limit;
};

namespace bnet {
namespace _impl {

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

    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer allocate(size_type n);
    void deallocate(pointer p, size_type n);
    void construct(pointer p, const T& v) { ::new ((void*)p) T(v); }
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U> bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U> bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

template <int N, int A, int B, class Alloc> class FixedString;

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
    friend class bnet::_impl::FixedString<N, A, B, Alloc>;

    FixedString() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
    }
    FixedString(const FixedString& that) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
        Append(that.c_str(), that.length());
    }

    void Append(const C* ptr, size_t len);
    const C* c_str() const { return m_data.capacity() ? m_data.first : m_buffer; }
    size_t length() const { return m_length; }

    CharBlock m_data;   // 0x00
    size_t m_length;                // 0x18
    C m_buffer[N];                  // 0x20
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
public:
    FixedString() {}
    ~FixedString();
    FixedString(const FixedString& that) : _detail::FixedString<char, N, A, B, Alloc>(that)
    {
    }
};

}

}


// Stand-in for bnet::_impl::_detail::FixedString<char,32,1,1,StdAllocator<char> > (0x40 bytes):
// detail_FixedString_ctor is its out-of-line move ctor (swaps the heap vector or appends the inline buffer,
// then empties the source); the symbol map has the same move ctor for N = 64/1024, not for 32.
class FixedStringBase32_FUN_14261ae50
{
public:
    FixedStringBase32_FUN_14261ae50(FixedStringBase32_FUN_14261ae50&& that);
    ~FixedStringBase32_FUN_14261ae50();
    char data[0x40];
};

// bnet::_impl::FixedString<32,...>: derives from the _detail base (as in PC_PDB_2019 0x1425dc310)
// and forwards its move ctor inline.
class FixedString32_14261b0e0 : public FixedStringBase32_FUN_14261ae50
{
public:
    FixedString32_14261b0e0(FixedString32_14261b0e0&& that)
        : FixedStringBase32_FUN_14261ae50(std::move(that))
    {
    }
};

struct Record_14261b0e0
{
    Record_14261b0e0(Record_14261b0e0&& other);

    bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > name;  // 0x00
    FixedString32_14261b0e0 a;                                                  // 0x30
    FixedString32_14261b0e0 b;                                                  // 0x70
};

Record_14261b0e0::Record_14261b0e0(Record_14261b0e0&& other)
    : name(other.name), a(std::move(other.a)), b(std::move(other.b))
{
}
}   // namespace f4m_14261b0e0

// @f4 0x14261b560
// ??1?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAA@XZ
namespace f4m_14261b570 {
struct CallbackBase_14261b570 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_14261b570() {}
};

struct Callback_14261b570 : public CallbackBase_14261b570 {
    virtual ~Callback_14261b570();
};

// src: PDB 1.10.155
Callback_14261b570::~Callback_14261b570() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_14261b570

// @f4 0x14261b5b0
// ??1?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAA@XZ
namespace f4m_14261b5c0 {
struct CallbackBase_14261b5c0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_14261b5c0() {}
};

struct Callback_14261b5c0 : public CallbackBase_14261b5c0 {
    virtual ~Callback_14261b5c0();
};

// src: PDB 1.10.155
Callback_14261b5c0::~Callback_14261b5c0() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_14261b5c0

// @f4 0x14261b600
// ??1?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VDownloadFlow@2@@bnet@@UEAA@XZ
namespace f4m_14261b610 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_CallbackBind_dtor(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_14261b610

// @f4 0x14261b610
// ??1?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@UEAA@XZ
namespace f4m_14261b620 {
struct CallbackBase_14261b620 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_14261b620() {}
};

struct Callback_14261b620 : public CallbackBase_14261b620 {
    virtual ~Callback_14261b620();
};

// src: PDB 1.10.155
Callback_14261b620::~Callback_14261b620() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_14261b620

// @f4 0x14261b660
// ??1?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@UEAA@XZ
namespace f4m_14261b670 {
struct CallbackBase_14261b670 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_14261b670() {}
};

struct Callback_14261b670 : public CallbackBase_14261b670 {
    virtual ~Callback_14261b670();
};

// src: PDB 1.10.155
Callback_14261b670::~Callback_14261b670() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_14261b670

// @f4 0x14261b6b0
// ??1?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@UEAA@XZ
namespace f4m_14261b6c0 {
struct CallbackBase_14261b6c0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_14261b6c0() {}
};

struct Callback_14261b6c0 : public CallbackBase_14261b6c0 {
    virtual ~Callback_14261b6c0();
};

// src: PDB 1.10.155
Callback_14261b6c0::~Callback_14261b6c0() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_14261b6c0

// @f4 0x14261b700
// ??1?$FixedVector@E$0BAAEAA@$00V?$StdAllocator@E@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_14261b710 {
struct OwnedBlock
{
    void* data;       
    void* end;        
    void* unk10;      
    void* capacity;   
};

extern void (*DAT_1465a34c0)(void*);

void impl_FixedVector_dtor(OwnedBlock* block)
{
    if (block->data != block->end)
        block->end = block->data;
    block->capacity = nullptr;
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->end = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_14261b710

// @f4 0x14261b750
// ??1?$FixedVector@E$0CA@$00V?$StdAllocator@E@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_14261b760 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void impl_FixedVector_dtor_2(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        DAT_1465a34c0(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace f4m_14261b760

// @f4 0x14261b7a0
// ??1?$UniquePtr@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14261b7b0 {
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
}   // namespace f4m_14261b7b0

// @f4 0x14261b7e0
// ??1?$UniquePtr@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14261b7f0 {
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
}   // namespace f4m_14261b7f0

// @f4 0x14261b820
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VDownloadFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14261b830 {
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
}   // namespace f4m_14261b830

// @f4 0x14261b860
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14261b870 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_4(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261b870

// @f4 0x14261b8a0
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14261b8b0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_5(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261b8b0

// @f4 0x14261b8e0
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14261b8f0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_6(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261b8f0

// @f4 0x14261b920
// ??1?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@QEAA@XZ
namespace f4m_14261b930 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_7(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261b930

// @f4 0x14261b960
// ??1?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@QEAA@XZ
namespace f4m_14261b970 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_8(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261b970

// @f4 0x14261b9a0
// ??1?$vector@EV?$StdAllocator@E@_impl@bnet@@@std@@QEAA@XZ
namespace f4m_14261b9b0 {
extern void (*DAT_1465a34c0)(void* buffer);

struct Buffer
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;

    void std_vector_dtor();
};

void Buffer::std_vector_dtor()
{
    if (begin)
    {
        DAT_1465a34c0(begin);
        begin = 0;
        end = 0;
        capacityEnd = 0;
    }
}
}   // namespace f4m_14261b9b0

// @f4 0x14261b9d0
// ??1DownloadFlow@bnet@@UEAA@XZ
namespace f4m_14261b9e0 {
extern void (*DAT_1465a34c0)(void *);
struct BufferHolder {
  char buffers[0x40];
};
extern void ReleaseBlocks(BufferHolder *);
namespace bnet {
class Job {
public:
  virtual ~Job();
  std::atomic<long long> jobId;
  void *parent;
};
class IJobCollection {
public:
  virtual ~IJobCollection();
};
namespace _detail {
class Composite : public Job, public IJobCollection {
public:
  char compositeState[0xe8 - 0x20];
  virtual ~Composite();
};
} // namespace _detail
template <class T> class UniquePtr {
public:
  T *ptr;
  void (*release)(T *);
  ~UniquePtr() {
    if (release)
      release(ptr);
    ptr = 0;
  }
};
template <class T> class IProducerConsumerQueue {
public:
  virtual ~IProducerConsumerQueue() {}
};
class QueueBuffer_FUN_1425afd50 {
  char elements[0x40];

public:
  ~QueueBuffer_FUN_1425afd50();
};
class JobQueue : public IProducerConsumerQueue<UniquePtr<Job>> {
  size_t cursor;
  QueueBuffer_FUN_1425afd50 buffers[2];
};
enum BNetError { success };
namespace _impl {
class AsyncOperation {
public:
  virtual ~AsyncOperation() {}
  char operationState[0x18];
  long long operationId;
};
template <class T, class E> class Observable : public T {
public:
  void notify() { impl_Observable_Destroy(); }
  void impl_Observable_Destroy();
  virtual ~Observable() { notify(); }
};
} // namespace _impl
class IDownloader {
public:
  virtual ~IDownloader() {}
};
struct RefControl {
  virtual void Dispose() = 0;
  virtual void Release() = 0;
  long owners, weakOwners;
};
struct WeakConnection {
  void *connection;
  RefControl *control;
  ~WeakConnection() {
    RefControl *owner = control;
    if (owner && !_InterlockedDecrement(&owner->weakOwners))
      owner->Release();
  }
};
struct DownloadContext_FUN_1425e29f0 {
  char state[0xd8];
  ~DownloadContext_FUN_1425e29f0();
};
struct DownloadBuffer {
  char storage[0x100400];
  bool inUse;
};
struct ScopedBuffer : BufferHolder {
  ~ScopedBuffer() { ReleaseBlocks(this); }
};
struct OwnerLock {
  virtual ~OwnerLock();
  long refs;
  char lockState[4];
  char mutex[8];
};
extern void impl_Mutex_lock(void *);
extern void impl_Mutex_unlock(void *);
class TransferBuffer {
  unsigned char *first, *last, *limit;

public:
  void clear() {
    if (first - last)
      last = first;
  }
  ~TransferBuffer() {
    if (first) {
      DAT_1465a34c0(first);
      first = 0;
      last = 0;
      limit = 0;
    }
  }
};
class QueuedComposite : public _detail::Composite {
  JobQueue queue;
};
class DownloadFlow : public QueuedComposite,
                     public _impl::Observable<_impl::AsyncOperation, BNetError>,
                     public IDownloader {
public:
  char downloaderState[8];
  DownloadBuffer *buffer;
  bool ownsBuffer;
  char streamState[15];
  WeakConnection connection;
  DownloadContext_FUN_1425e29f0 context;
  UniquePtr<void> request;
  char requestState[8];
  UniquePtr<void> stream;
  char streamInfo[8];
  UniquePtr<void> response;
  char fileState[0x14b0 - 0x2f0];
  UniquePtr<void> file;
  ScopedBuffer blocks;
  void **activeDownload;
  TransferBuffer pending;
  size_t offset;
  char transferStorage[0x101930 - 0x1528];
  OwnerLock *owner;
  virtual ~DownloadFlow();
};
// src: RTTI bnet::DownloadFlow
DownloadFlow::~DownloadFlow() {
  operationId = jobId.load();
  notify();
  OwnerLock *lock = owner;
  if (lock)
    impl_Mutex_lock(lock->mutex);
  if (activeDownload)
    *activeDownload = 0;
  if (lock)
    impl_Mutex_unlock(lock->mutex);
  lock = owner;
  if (_InterlockedDecrement(&lock->refs) <= 0 && lock) {
    lock->~OwnerLock();
    DAT_1465a34c0(lock);
  }
  if (ownsBuffer)
    buffer->inUse = false;
  pending.clear();
  offset = 0;
}
} // namespace bnet
}   // namespace f4m_14261b9e0

// @f4 0x14261bc20
// ??1IDownloader@bnet@@IEAA@XZ
namespace f4m_14261bc30 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430520b8[];
}

void bnet_IDownloader_dtor(void* self)
{
    *(void**)self = DAT_1430520b8;
}
}   // namespace f4m_14261bc30

// @f4 0x14261bc30
// ??4?$FixedVector@E$0CA@$00V?$StdAllocator@E@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_14261bc40 {
extern "C" void std_vector_op_assign(void* self);

struct Cls_14261bc40 {
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20[1];
};

extern "C" Cls_14261bc40* impl_FixedVector_op_assign(Cls_14261bc40* self, Cls_14261bc40* other)
{
    void* rax = self->unk00;
    if (rax != self->unk08) {
        self->unk08 = rax;
    }
    self->unk18 = 0;
    std_vector_op_assign(self);
    if (other->unk00 == other->unk08 && other->unk18 > 0) {
        uint64_t i = 0;
        do {
            uint8_t* dest = self->unk20 + i;
            if (dest != nullptr) {
                *dest = other->unk20[i];
            }
            ++i;
        } while (i < other->unk18);
    }
    self->unk18 = other->unk18;
    return self;
}
}   // namespace f4m_14261bc40

// @f4 0x14261bcb0
// ??4?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_14261bcc0 {
struct CallbackOwnedPointer14261bcc0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer14261bcc0* MoveCallbackOwnedPointer_14261bcc0(CallbackOwnedPointer14261bcc0* destination, CallbackOwnedPointer14261bcc0* source)
{
    const CallbackOwnedPointer14261bcc0::Release sourceRelease = source->release;
    const CallbackOwnedPointer14261bcc0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer14261bcc0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_14261bcc0

// @f4 0x14261bd20
// ??4?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_14261bd30 {
struct CallbackOwnedPointer14261bd30 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer14261bd30* MoveCallbackOwnedPointer_14261bd30(CallbackOwnedPointer14261bd30* destination, CallbackOwnedPointer14261bd30* source)
{
    const CallbackOwnedPointer14261bd30::Release sourceRelease = source->release;
    const CallbackOwnedPointer14261bd30::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer14261bd30::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_14261bd30

// @f4 0x14261bd90
// ??4?$vector@EV?$StdAllocator@E@_impl@bnet@@@std@@QEAAAEAV01@AEBV01@@Z
namespace f4m_14261bda0 {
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
inline unsigned char* bnet::_impl::StdAllocator<unsigned char>::allocate(size_t count)
{
    return (unsigned char*)impl_Memory_s_allocator(count);
}
template <>
inline void bnet::_impl::StdAllocator<unsigned char>::deallocate(unsigned char* ptr, size_t)
{
    DAT_1465a34c0(ptr);
}

typedef std::vector<unsigned char, bnet::_impl::StdAllocator<unsigned char> > BytesVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<unsigned char> > BytesAlloc;

unsigned char* std_Uninit_move(unsigned char* first, unsigned char* last, unsigned char* dest, BytesAlloc& al,
                             unsigned char* val, std::_Nonscalar_ptr_iterator_tag tag);

inline unsigned char* _Uninit_move(unsigned char* first, unsigned char* last, unsigned char* dest, BytesAlloc& al,
                                   unsigned char* val, std::_Scalar_ptr_iterator_tag)
{
    return std_Uninit_move(first, last, dest, al, val, std::_Nonscalar_ptr_iterator_tag());
}

unsigned char* std_Copy_impl(unsigned char* first, unsigned char* last, unsigned char* dest);
unsigned char* std_Uninit_copy(unsigned char* first, unsigned char* last, unsigned char* dest, BytesAlloc& al,
                             std::_Scalar_ptr_iterator_tag tag);

inline unsigned char* _Uninit_copy(unsigned char* first, unsigned char* last, unsigned char* dest, BytesAlloc& al,
                                   std::_Scalar_ptr_iterator_tag tag)
{
    return std_Uninit_copy(first, last, dest, al, tag);
}

struct BytesVectorAssign : BytesVec
{
    bool std_vector_Buy(size_t count);
    BytesVectorAssign& std_vector_op_assign(const BytesVectorAssign& _Right);
};

BytesVectorAssign& BytesVectorAssign::std_vector_op_assign(const BytesVectorAssign& _Right)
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
            unsigned char* _Ptr = _Right._Myfirst + size();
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
}   // namespace f4m_14261bda0

// @f4 0x14261bf50
// ??Y?$FixedString@D$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@PEBD@Z
namespace f4m_14261bf60 {
void detail_FixedString_Append(void* apThis);

void* detail_FixedString_op_add(void* apThis)
{
	detail_FixedString_Append(apThis);
	return apThis;
}
}   // namespace f4m_14261bf60

// @f4 0x14261bfa0
// ??_G?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAAPEAXI@Z
namespace f4m_14261bfb0 {
// src: PDB 1.10.155 ??_G?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAAPEAXI@Z

void FreeDefaultAlignedAllocation(void* memory);

namespace bnet {

class CdpFileInfoResult;
class HttpResponseInfo;

// Holds one object and the release function that frees it.
template <class T>
class UniquePtr {
public:
    T* m_ptr;
    void (*m_release)(T*);

    ~UniquePtr() {
        if (m_release)
            m_release(m_ptr);
        m_ptr = 0;
    }
};

class BaseCallback {
public:
    virtual ~BaseCallback() {}

    static void operator delete(void* memory) { FreeDefaultAlignedAllocation(memory); }
};

template <class Result, class Response>
class Callback : public BaseCallback {
public:
    uint64_t m_unknown08;
    uint64_t m_unknown10;
    UniquePtr<CdpFileInfoResult> m_result;

    virtual ~Callback() {}
};

}  // namespace bnet

template class bnet::Callback<bnet::UniquePtr<bnet::CdpFileInfoResult>, bnet::HttpResponseInfo>;
}   // namespace f4m_14261bfb0

// @f4 0x14261c010
// ??_G?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAAPEAXI@Z
namespace f4m_14261c020 {
namespace bnet {

// src: PDB 1.10.155
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    char pad[0x10];
};

class CdpKeyResult;
class HttpResponseInfo;
template <class T> class UniquePtr;

template <class T, class U>
class Callback : public BaseCallback {
public:
    virtual ~Callback()
    {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
    void* m_ctx;                 // src: reasoned
    void (*m_fn)(void*);         // src: reasoned
};

template class Callback<UniquePtr<CdpKeyResult>, HttpResponseInfo>;

}
}   // namespace f4m_14261c020

// @f4 0x14261c080
// ??_G?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VDownloadFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_14261c090 {
extern const void* const DAT_143038348[];
void op_delete(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetDownloadFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetDownloadFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_14261c090

// @f4 0x14261c0b0
// ??_G?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_14261c0c0 {
// src: placeholder name FUN_14261c0b0 (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x14261c0c0)
// Store the Callback vtable, run the bound function once if one is set and clear its argument, store the
// BaseCallback vtable, and free the object when the delete flag is set.
extern void *DAT_143052170;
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

void *FUN_14261c0b0(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_143052170;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_14261c0c0

// @f4 0x14261c120
// ??_G?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_14261c130 {
namespace bnet {

class CdpKeyResult;
class HttpResponseInfo;

template <class T>
class UniquePtr
{
public:
    ~UniquePtr()
    {
        if (deleter)
            deleter(ptr);
        ptr = 0;
    }

    T* ptr;                 // 0x00
    void (*deleter)(T*);    // 0x08
};

class BaseCallback
{
public:
    virtual ~BaseCallback() {}

    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}

    void* FUN_14261c120(uint32_t flags);

    R m_data;                   // 0x18
};

template class Callback<UniquePtr<CdpKeyResult>, HttpResponseInfo>;

}

// src: PC_PDB_2019 0x14261c130
template <class R, class A>
void* bnet::Callback<R, A>::FUN_14261c120(uint32_t flags)
{
    this->Callback<R, A>::~Callback();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_14261c130

// @f4 0x14261c190
// ??_G?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_14261c1a0 {
// FUN_14261c190: scalar deleting destructor for bnet::Callback.  // src: reasoned

namespace bnet {

class FileChunk {};
class HttpResponseInfo {};

template<class T> class UniquePtr {
    T* m_ptr;
public:
    ~UniquePtr() {}
};

class BaseCallback {
public:
    virtual ~BaseCallback() {}
};

template<class T, class U> class Callback : public BaseCallback {
    char m_pad[0x10];
    void* m_arg;
    void (*m_fn)(void*);
protected:
    virtual ~Callback();
};

} // namespace bnet

void FreeDefaultAlignedAllocation(void*);

template<class T, class U>
bnet::Callback<T, U>::~Callback()
{
    if (m_fn)
        m_fn(m_arg);
    m_arg = 0;
}

// Force instantiation of the concrete destructor
template bnet::Callback<bnet::UniquePtr<bnet::FileChunk>, bnet::HttpResponseInfo>::~Callback();
}   // namespace f4m_14261c1a0

// @f4 0x14261c200
// ??_GDownloadFlow@bnet@@UEAAPEAXI@Z
namespace f4m_14261c210 {
void bnet_DownloadFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14261c200(void* apArg1, int apArg2)
{
    bnet_DownloadFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14261c210

// @f4 0x14261c230
// ??_GFileChunk@bnet@@QEAAPEAXI@Z
namespace f4m_14261c240 {
void __fastcall bnet_FileChunk_dtor(void *thisPtr);
void __fastcall op_delete(void *ptr);

void *__fastcall FUN_14261c230(void *thisPtr, int flags)
{
	bnet_FileChunk_dtor(thisPtr);
	if (flags & 1)
	{
		op_delete(thisPtr);
	}
	return thisPtr;
}
}   // namespace f4m_14261c240

// @f4 0x14261c280
// ?BaseClone@?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEBA?AV?$UniquePtr@VBaseCallback@bnet@@@2@XZ
namespace f4m_14261c290 {
// src: PC_PDB_2019 0x14261c290

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_14261c290 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_14261c290> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_14261c290::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_14261c290

// @f4 0x14261c2f0
// ?BaseClone@?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEBA?AV?$UniquePtr@VBaseCallback@bnet@@@2@XZ
namespace f4m_14261c300 {
// src: PC_PDB_2019 0x14261c300

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_14261c300 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_14261c300> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_14261c300::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_14261c300

// @f4 0x14261c360
// ?Call@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VDownloadFlow@2@@bnet@@UEAAXXZ
namespace f4m_14261c370 {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void bnet_CallbackBind_Call(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace f4m_14261c370

// @f4 0x14261c3a0
// ?Call@?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@UEAAXXZ
namespace f4m_14261c3b0 {
// src: PDB 1.10.155

struct UniquePtr_14261c3b0 {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr_14261c3b0() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr_14261c3b0& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr_14261c3b0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_14261c3b0 {
    uint8_t data[0x428];
};

struct BaseA_14261c3b0 { int a; };
struct BaseB_14261c3b0 { int b; };
struct TargetObj_14261c3b0 : BaseA_14261c3b0, BaseB_14261c3b0 {};

struct CallbackBind_14261c3b0 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_14261c3b0 up;
    void* arg2;
    Arg3_14261c3b0 arg3;
    TargetObj_14261c3b0* obj;
    void (TargetObj_14261c3b0::*fn)(void*, UniquePtr_14261c3b0&, void*, const Arg3_14261c3b0&);

    void Call();
};

void CallbackBind_14261c3b0::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_14261c3b0 tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_14261c3b0

// @f4 0x14261c430
// ?Call@?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@UEAAXXZ
namespace f4m_14261c440 {
// src: PDB 1.10.155

struct UniquePtr_14261c440 {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr_14261c440() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr_14261c440& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr_14261c440() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_14261c440 {
    uint8_t data[0x428];
};

struct BaseA_14261c440 { int a; };
struct BaseB_14261c440 { int b; };
struct TargetObj_14261c440 : BaseA_14261c440, BaseB_14261c440 {};

struct CallbackBind_14261c440 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_14261c440 up;
    void* arg2;
    Arg3_14261c440 arg3;
    TargetObj_14261c440* obj;
    void (TargetObj_14261c440::*fn)(void*, UniquePtr_14261c440&, void*, const Arg3_14261c440&);

    void Call();
};

void CallbackBind_14261c440::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_14261c440 tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_14261c440

// @f4 0x14261c4c0
// ?Call@?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@UEAAXXZ
namespace f4m_14261c4d0 {
// src: PDB 1.10.155

struct UniquePtr_14261c4d0 {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr_14261c4d0() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr_14261c4d0& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr_14261c4d0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_14261c4d0 {
    uint8_t data[0x428];
};

struct BaseA_14261c4d0 { int a; };
struct BaseB_14261c4d0 { int b; };
struct TargetObj_14261c4d0 : BaseA_14261c4d0, BaseB_14261c4d0 {};

struct CallbackBind_14261c4d0 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_14261c4d0 up;
    void* arg2;
    Arg3_14261c4d0 arg3;
    TargetObj_14261c4d0* obj;
    void (TargetObj_14261c4d0::*fn)(void*, UniquePtr_14261c4d0&, void*, const Arg3_14261c4d0&);

    void Call();
};

void CallbackBind_14261c4d0::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_14261c4d0 tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_14261c4d0

// @f4 0x14261c550
// ?Cancel@DownloadFlow@bnet@@UEAAXXZ
namespace f4m_14261c560 {
void impl_Mutex_lock(uint8_t *);
void impl_Mutex_unlock(uint8_t *);

void bnet_DownloadFlow_Cancel(int64_t a1)
{
    struct { int64_t v; } w_v1;

    w_v1.v = *(int64_t *)(a1 + 0x1017b8);
    if (w_v1.v != 0) {
        impl_Mutex_lock((uint8_t *)(w_v1.v + 0x10));
    }
    if (*(uint64_t **)(a1 + 5000) != (uint64_t *)0x0) {
        **(uint64_t **)(a1 + 5000) = 0;
        *(uint64_t *)(a1 + 5000) = 0;
    }
    if (w_v1.v != 0) {
        impl_Mutex_unlock((uint8_t *)(w_v1.v + 0x10));
    }
    if (1 < *(int *)(a1 + 0x148) - 2U) {
        *(uint32_t *)(a1 + 0x148) = 3;
        *(uint8_t *)(a1 + 0x1017c0) = 1;
    }
    return;
}
}   // namespace f4m_14261c560

// @f4 0x14261c5f0
// ?Clone@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VDownloadFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@@2@XZ
namespace f4m_14261c600 {
class CallbackBind_14261c600;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_9
{
public:
    ~bnet_UniquePtr_dtor_9();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14261c600Ptr
{
public:
    ~CallbackBind_14261c600Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14261c600* m_ptr;
    void (*m_deleter)(CallbackBind_14261c600*);
};

CallbackBind_14261c600Ptr bnet_CallbackFactory_Create(const CallbackBind_14261c600& source);
bnet_UniquePtr_dtor_9 impl_UniquePtrFactory_StaticCast(CallbackBind_14261c600Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14261c600.
class CallbackBind_14261c600
{
public:
    virtual bnet_UniquePtr_dtor_9 Clone() const;
};

// src: PDB 1.10.155 0x14261c600
bnet_UniquePtr_dtor_9 CallbackBind_14261c600::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_14261c600

// @f4 0x14261c650
// ?Clone@?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@b
namespace f4m_14261c660 {
class CallbackBind_14261c660;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    ~bnet_UniquePtr_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14261c660Ptr
{
public:
    ~CallbackBind_14261c660Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14261c660* m_ptr;
    void (*m_deleter)(CallbackBind_14261c660*);
};

CallbackBind_14261c660Ptr bnet_CallbackFactory_Create_3(const CallbackBind_14261c660& source);
bnet_UniquePtr_dtor impl_UniquePtrFactory_StaticCast_2(CallbackBind_14261c660Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14261c660.
class CallbackBind_14261c660
{
public:
    virtual bnet_UniquePtr_dtor Clone() const;
};

// src: PDB 1.10.155 0x14261c660
bnet_UniquePtr_dtor CallbackBind_14261c660::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_3(*this));
}
}   // namespace f4m_14261c660

// @f4 0x14261c6b0
// ?Clone@?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttp
namespace f4m_14261c6c0 {
class CallbackBind_14261c6c0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14261c6c0Ptr
{
public:
    ~CallbackBind_14261c6c0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14261c6c0* m_ptr;
    void (*m_deleter)(CallbackBind_14261c6c0*);
};

CallbackBind_14261c6c0Ptr bnet_CallbackFactory_Create_5(const CallbackBind_14261c6c0& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast_3(CallbackBind_14261c6c0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14261c6c0.
class CallbackBind_14261c6c0
{
public:
    virtual bnet_UniquePtr_dtor_2 Clone() const;
};

// src: PDB 1.10.155 0x14261c6c0
bnet_UniquePtr_dtor_2 CallbackBind_14261c6c0::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_3(bnet_CallbackFactory_Create_5(*this));
}
}   // namespace f4m_14261c6c0

// @f4 0x14261c710
// ?Clone@?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpRespon
namespace f4m_14261c720 {
class CallbackBind_14261c720;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_10
{
public:
    ~bnet_UniquePtr_dtor_10();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14261c720Ptr
{
public:
    ~CallbackBind_14261c720Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14261c720* m_ptr;
    void (*m_deleter)(CallbackBind_14261c720*);
};

CallbackBind_14261c720Ptr bnet_CallbackFactory_Create_7(const CallbackBind_14261c720& source);
bnet_UniquePtr_dtor_10 impl_UniquePtrFactory_StaticCast_4(CallbackBind_14261c720Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14261c720.
class CallbackBind_14261c720
{
public:
    virtual bnet_UniquePtr_dtor_10 Clone() const;
};

// src: PDB 1.10.155 0x14261c720
bnet_UniquePtr_dtor_10 CallbackBind_14261c720::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_4(bnet_CallbackFactory_Create_7(*this));
}
}   // namespace f4m_14261c720

// @f4 0x14261c770
// ?CompleteWithError@DownloadFlow@bnet@@AEAAXW4BNetError@2@AEBVHttpResponseInfo@2@@Z
namespace f4m_14261c780 {
// bnet_DownloadFlow_CompleteWithError: builds a download-flow record from its source descriptor.

struct FixedString {
    void Clear() {
        length = 0;
        chars[0] = 0;
    }

    uint64_t reserved;
    uint64_t length;
    char chars[0x200];
};

struct Owned {
    void* object;
    void (*destroy)(void*);

    ~Owned() {
        if (destroy)
            destroy(object);
    }
};

void detail_FixedString_Append_2(FixedString* target, const char* source, uint64_t count);
// The same handle, seen through its base type.
struct OwnedBase {
    void* object;
    void (*destroy)(void*);
    ~OwnedBase() {
        if (destroy)
            destroy(object);
    }
};
OwnedBase impl_UniquePtrFactory_StaticCast_5(Owned& source);

struct Provider {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual Owned Create() = 0;
};

struct Created {
    virtual void slot0() = 0;
    virtual void Complete() = 0;

    uint8_t reserved0[0x20];
    void* key;
    int firstValue;
    int secondValue;
    FixedString primary;
    FixedString secondary;
};

struct Hook {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void Invoke(const OwnedBase& owned) = 0;
};

inline void Deliver(Hook* const& hook, const OwnedBase& owned) {
    if (hook)
        hook->Invoke(owned);
    else
        static_cast<Created*>(owned.object)->Complete();
}
struct Source {
    int firstValue;
    int secondValue;
    FixedString primary;
    FixedString secondary;
};

struct Context {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void Register(void* key) = 0;

    uint8_t reserved0[0x2a0];
    Hook* hook;
    Provider* provider;
    uint8_t reserved1[8];
    int state;

    void bnet_DownloadFlow_CompleteWithError(void* key, const Source* source);
};

void Context::bnet_DownloadFlow_CompleteWithError(void* key, const Source* source) {
        Owned owned = provider->Create();

        static_cast<Created*>(owned.object)->key = key;
        Created* record = static_cast<Created*>(owned.object);
        record->firstValue = source->firstValue;
        record->secondValue = source->secondValue;

        record->primary.Clear();
        detail_FixedString_Append_2(&record->primary, source->primary.chars, source->primary.length);

        record->secondary.Clear();
        detail_FixedString_Append_2(&record->secondary, source->secondary.chars, source->secondary.length);

        Register(key);
        state = 3;

        Deliver(hook, impl_UniquePtrFactory_StaticCast_5(owned));
}
}   // namespace f4m_14261c780

// @f4 0x14261c890
// ?CopyFromOverflow@DownloadFlow@bnet@@AEAA_KPEAE_K@Z
namespace f4m_14261c8a0 {
uint64_t bnet_DownloadFlow_CopyFromOverflow(int64_t a1,uint8_t *a2,uint64_t a3)
{
    uint64_t v1;
    int64_t v2;
    uint64_t _MaxCount;

    v1 = *(int64_t *)(a1 + 0x1520) - *(int64_t *)(a1 + 0x101928);
    if (v1 == 0) {
        return 0;
    }
    _MaxCount = a3;
    if (a3 > v1) {
        _MaxCount = v1;
    }
    v2 = *(int64_t *)(a1 + 0x1508);
    if (v2 == *(int64_t *)(a1 + 0x1510)) {
        v2 = a1 + 0x1528;
    }
    memcpy_s(a2,a3,(uint8_t *)(*(int64_t *)(a1 + 0x101928) + v2),_MaxCount);
    *(int64_t *)(a1 + 0x101928) = *(int64_t *)(a1 + 0x101928) + _MaxCount;
    return _MaxCount;
}
}   // namespace f4m_14261c8a0

// @f4 0x14261c910
// ?CopyStaticToDynamic@?$FixedVector@E$0BAAEAA@$00V?$StdAllocator@E@_impl@bnet@@@_impl@bnet@@AEAAX_K@Z
namespace f4m_14261c920 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

typedef char Elem_14261c920;

struct DynArray_14261c920;
extern void std_vector_Reallocate(DynArray_14261c920* self, size_t count);
extern void std_vector_Reserve(DynArray_14261c920* self, size_t count);

static inline void Construct_14261c920(Elem_14261c920* dst, const Elem_14261c920& src) { if (dst) *dst = src; }

struct DynArray_14261c920 {
    Elem_14261c920* m_first;
    Elem_14261c920* m_last;
    Elem_14261c920* m_end;
    size_t m_inlineSize;
    Elem_14261c920 m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_14261c920::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xffffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem_14261c920& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                std_vector_Reserve(this, 1);
            }
            Construct_14261c920(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                std_vector_Reserve(this, 1);
            }
            Construct_14261c920(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace f4m_14261c920

// @f4 0x14261c9f0
// ?CopyToOverflow@DownloadFlow@bnet@@AEAAXPEAE_K@Z
namespace f4m_14261ca00 {
// src: PDB 1.10.155
namespace bnet {
    namespace _impl {
        struct FixedVector {
            unsigned char* _Myfirst;
            unsigned char* _Mylast;
            unsigned char* _Myend;
            size_t m_size;
            unsigned char m_buffer[1049600];

            unsigned char* data() {
                return (_Myfirst == _Mylast) ? m_buffer : _Myfirst;
            }
        };
    }

    struct DownloadFlow {
        char pad1508[0x1508];
        _impl::FixedVector m_overflow;

        // src: PDB 1.10.155
        errno_t CopyToOverflow(const void* buffer, size_t count);
    };
}

extern void impl_FixedVector_resize(void* vector, size_t newSize); // src: PDB 1.10.155 bnet::_impl::FixedVector<uchar,1049600,1,bnet::_impl::StdAllocator<uchar>>::resize

// bnet::DownloadFlow::CopyToOverflow // src: PDB 1.10.155
errno_t bnet::DownloadFlow::CopyToOverflow(const void* buffer, size_t count)
{
    size_t oldSize = m_overflow.m_size;
    impl_FixedVector_resize(&m_overflow, oldSize + count);
    return memcpy_s(m_overflow.data() + oldSize, count, buffer, count);
}
}   // namespace f4m_14261ca00

// @f4 0x14261cc20
// ?Decrypt@DownloadFlow@bnet@@AEAA?AW4BNetError@2@PEAE_K@Z
namespace f4m_14261cc30 {
extern "C" uint32_t CryptLibrary_Encryptor_UpdateDecrypt(void* self, void* a, void* b);

extern "C" uint64_t bnet_DownloadFlow_Decrypt(void* self, void* a, void* b)
{
    uint32_t result = CryptLibrary_Encryptor_UpdateDecrypt(a, b, reinterpret_cast<uint8_t*>(self) + 0x2F0);
    uint64_t mask = (result != 0) ? 0x15000000000000ULL : 0ULL;
    return mask;
}
}   // namespace f4m_14261cc30

// @f4 0x14261cc60
// ?DetachLastChunkSent@DownloadFlow@bnet@@AEAAXXZ
namespace f4m_14261cc70 {
uint64_t impl_Mutex_unlock(uint64_t);
uint64_t impl_Mutex_lock(uint64_t);

uint64_t bnet_DownloadFlow_DetachLastChunkSent(uint64_t arg1)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x101930);
    if (!(value101 == 0)) {
        impl_Mutex_lock(value101 + 0x10);
    }
    const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1500);
    if (!(value341 == 0)) {
        *reinterpret_cast<uint64_t*>(value341) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x1500) = static_cast<uint64_t>(0);
    }
    if (value101 == 0) {
        return value341;
    } else {
        const uint64_t callResult671 = impl_Mutex_unlock(value101 + 0x10);
        return callResult671;
    }
}
}   // namespace f4m_14261cc70

// @f4 0x14261ccc0
// ?DoIsCompleted@DownloadFlow@bnet@@MEBA_NXZ
namespace f4m_14261ccd0 {
struct Guard;
struct Record { unsigned __int64 fields[88]; unsigned int state; };
extern void detail_implComposite_JobSharedLock(Record*,Guard*);
extern bool detail_Composite_DoIsCompleted(Record*);
extern void impl_WinSRWMutex_unlock_shared(void*);
struct Guard { void* lock; Guard(Record* object) { detail_implComposite_JobSharedLock(object,this); } ~Guard() { if(lock) impl_WinSRWMutex_unlock_shared(lock); } };
bool bnet_DownloadFlow_DoIsCompleted(Record* object) {
 bool result;
 { Guard guard(object); result=detail_Composite_DoIsCompleted(object); }
 return result && object->state == 3;
}
}   // namespace f4m_14261ccd0

// @f4 0x14261d6a0
// ?MakePtr@?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@2@XZ
namespace f4m_14261d6b0 {
// A 16-byte result returned through memory.
struct Result_14261d6b0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object_14261d6b0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual Result_14261d6b0 Query(uint64_t a, uint64_t b, uint32_t flags); // slot 4

    Result_14261d6b0 bnet_Callback_MakePtr(uint64_t a, uint64_t b);
};

// Queries with no flags.
Result_14261d6b0 Object_14261d6b0::bnet_Callback_MakePtr(uint64_t a, uint64_t b)
{
    return Query(a, b, 0);
}
}   // namespace f4m_14261d6b0

// @f4 0x14261d6c0
// ?MakePtr@?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@2@XZ
namespace f4m_14261d6d0 {
// bnet_Callback_MakePtr_2: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_14261d6d0 {
    Result_14261d6d0();
    Result_14261d6d0(const Result_14261d6d0& a_other);

    uint64_t unk00;  // 00
};

class Object_14261d6d0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_14261d6d0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_14261d6d0 bnet_Callback_MakePtr_2(void* a_arg1, void* a_arg2);
};

Result_14261d6d0 Object_14261d6d0::bnet_Callback_MakePtr_2(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_14261d6d0

// @f4 0x14261d6e0
// ?MakePtr@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VDownloadFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@@2@XZ
namespace f4m_14261d6f0 {
class CallbackBind_14261d6f0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_9
{
public:
    ~bnet_UniquePtr_dtor_9();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14261d6f0Ptr
{
public:
    ~CallbackBind_14261d6f0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14261d6f0* m_ptr;
    void (*m_deleter)(CallbackBind_14261d6f0*);
};

CallbackBind_14261d6f0Ptr bnet_CallbackFactory_Create_2(CallbackBind_14261d6f0& source);
bnet_UniquePtr_dtor_9 impl_UniquePtrFactory_StaticCast(CallbackBind_14261d6f0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14261d6f0.
class CallbackBind_14261d6f0
{
public:
    virtual bnet_UniquePtr_dtor_9 MakePtr();
};

// src: PDB 1.10.155 0x14261d6f0
bnet_UniquePtr_dtor_9 CallbackBind_14261d6f0::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_14261d6f0

// @f4 0x14261d740
// ?MakePtr@?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@
namespace f4m_14261d750 {
class CallbackBind_14261d750;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    ~bnet_UniquePtr_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14261d750Ptr
{
public:
    ~CallbackBind_14261d750Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14261d750* m_ptr;
    void (*m_deleter)(CallbackBind_14261d750*);
};

CallbackBind_14261d750Ptr bnet_CallbackFactory_Create_4(CallbackBind_14261d750& source);
bnet_UniquePtr_dtor impl_UniquePtrFactory_StaticCast_2(CallbackBind_14261d750Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14261d750.
class CallbackBind_14261d750
{
public:
    virtual bnet_UniquePtr_dtor MakePtr();
};

// src: PDB 1.10.155 0x14261d750
bnet_UniquePtr_dtor CallbackBind_14261d750::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_4(*this));
}
}   // namespace f4m_14261d750

// @f4 0x14261d7a0
// ?MakePtr@?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHt
namespace f4m_14261d7b0 {
class CallbackBind;

// bnet::UniquePtr<bnet::Callback<...>>, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* ptr;
    void (*deleter)(void*);
};
typedef bnet_UniquePtr_dtor_2 CallbackPtr;

// bnet::UniquePtr of the concrete callback.
class BindPtr
{
public:
    ~BindPtr()
    {
        if (deleter)
            deleter(ptr);
    }

    CallbackBind* ptr;
    void (*deleter)(CallbackBind*);
};

BindPtr bnet_CallbackFactory_Create_6(CallbackBind& source);
CallbackPtr impl_UniquePtrFactory_StaticCast_3(BindPtr&& source);

// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::CdpKeyResult>, bnet::HttpResponseInfo>, bnet::DownloadFlow>
class CallbackBind
{
public:
    virtual CallbackPtr MakePtr();
};

// src: PDB 1.10.155 0x14261d7b0
CallbackPtr CallbackBind::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_3(bnet_CallbackFactory_Create_6(*this));
}
}   // namespace f4m_14261d7b0

// @f4 0x14261d800
// ?MakePtr@?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResp
namespace f4m_14261d810 {
class CallbackBind_14261d810;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_10
{
public:
    ~bnet_UniquePtr_dtor_10();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14261d810Ptr
{
public:
    ~CallbackBind_14261d810Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14261d810* m_ptr;
    void (*m_deleter)(CallbackBind_14261d810*);
};

CallbackBind_14261d810Ptr bnet_CallbackFactory_Create_8(CallbackBind_14261d810& source);
bnet_UniquePtr_dtor_10 impl_UniquePtrFactory_StaticCast_4(CallbackBind_14261d810Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14261d810.
class CallbackBind_14261d810
{
public:
    virtual bnet_UniquePtr_dtor_10 MakePtr();
};

// src: PDB 1.10.155 0x14261d810
bnet_UniquePtr_dtor_10 CallbackBind_14261d810::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_4(bnet_CallbackFactory_Create_8(*this));
}
}   // namespace f4m_14261d810

// @f4 0x14261d860
// ?MoveData@?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAA$$QEAV?$UniquePtr@VCdpFileInfoResult@bnet@@@2@XZ
namespace f4m_14261d870 {
typedef void (*CallbackFn)(void*);

struct Callback_14261d870 {
	void*      data;
	CallbackFn fn;
	Callback_14261d870() : data(0), fn(0) {}
	__forceinline void Take(Callback_14261d870& o)
	{
		auto takenDeleter = o.fn;
		o.fn = 0;
		fn = takenDeleter;
		auto takenPtr = o.data;
		o.data = 0;
		data = takenPtr;
	}
	~Callback_14261d870() { if (fn) fn(0); }
};

struct Owner_14261d870 {
	char              pad[0x10];
	bool              done;
	char              pad2[7];
	Callback_14261d870 cb;
};

Callback_14261d870* bnet_Callback_MoveData(Owner_14261d870* self)
{
	if (!self->done) {
		Callback_14261d870 moved;
		moved.Take(self->cb);
		if (moved.fn)
			moved.fn(moved.data);
	}
	return &self->cb;
}
}   // namespace f4m_14261d870

// @f4 0x14261d8c0
// ?MoveData@?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAA$$QEAV?$UniquePtr@VCdpKeyResult@bnet@@@2@XZ
namespace f4m_14261d8d0 {
// src: placeholder name bnet_Callback_MoveData_2 (no PDB entry for this address)
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData_2(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_14261d8d0

// @f4 0x14261d920
// ?OnCdpChunkDownloaded@DownloadFlow@bnet@@AEAAX_K$$QEAV?$UniquePtr@VFileChunk@bnet@@@2@W4BNetError@2@AEBVHttpResponseInfo@2@@Z
namespace f4m_14261d930 {
extern void* bnet_FileChunk_UNKNOWN_SIZE;

struct Node_14261d930
{
    uint8_t unk000[0x18];       
    void* cell;                 
    void* type;                 
};

struct CountSource_14261d930
{
    uint8_t unk000[0x1a8];      
    uint64_t count;             
};

typedef void (*Callback_14261d930)(void*);

struct Record_14261d930
{
    void* first;                   
    Callback_14261d930 second;     
};

struct Block_14261d930
{
    void* node;                    
    Callback_14261d930 callback;   
};

struct Object_14261d930
{
    uint8_t unk000[0x1b0];                  
    void* manager;                          
    uint8_t unk1b8[0xe0];                   
    uint64_t threshold;                     
    uint64_t position;                      
    uint8_t unk2a8[0x18];                   
    uint32_t mode;                          
    uint8_t unk2c4[4];                      
    CountSource_14261d930* countSource;     
    uint8_t unk2d0[0x20];                   
    uint8_t workState[0x11b8];              
    uint64_t counter;                       
    Record_14261d930 pending;                 
    uint8_t cleanup[0x60];                  
    uint64_t flag1520;                      
};

void bnet_DownloadFlow_CompleteWithError(Object_14261d930* object, uint64_t code, void* argument);
uint32_t CryptLibrary_Encryptor_UpdateDecrypt(void* manager, void* cell, uint8_t* workState);
uint64_t bnet_DownloadFlow_Decompress(Object_14261d930* object, void* manager, void* cell);
uint32_t CryptLibrary_Encryptor_CloseDecrypt(uint8_t* workState);
void CryptLibrary_CompressorStream_Reset(uint8_t* cleanup);
void bnet_UniquePtr_reset(Record_14261d930* pending);
void bnet_DownloadFlow_SetFileTransferCompleted(Object_14261d930* object);
void bnet_DownloadFlow_SendChunk(Object_14261d930* object);
void bnet_DownloadFlow_DownloadCdpChunk(Object_14261d930* object);
void bnet_FileChunk_GetNextChunk(Node_14261d930* node, void* manager, uint32_t flags);

void bnet_DownloadFlow_OnCdpChunkDownloaded(Object_14261d930* object, void* unused, Block_14261d930* entry, uint64_t code, void* argument)
{
    if (code)
        return bnet_DownloadFlow_CompleteWithError(object, code, argument);

    Record_14261d930* pending = &object->pending;
    Callback_14261d930 saved = pending->second;
    pending->second = entry->callback;
    entry->callback = saved;
    void* previous = pending->first;
    pending->first = entry->node;
    entry->node = previous;
    if (entry->callback)
        entry->callback(previous);
    entry->node = 0;

    Node_14261d930* firstNode = static_cast<Node_14261d930*>(pending->first);
    void* cell = firstNode->cell;
    uint64_t result = CryptLibrary_Encryptor_UpdateDecrypt(object->manager, cell, object->workState)
        ? 0x15000000000000ull : 0ull;
    if (result)
        return bnet_DownloadFlow_CompleteWithError(object, result, argument);

    void* sharedCell = static_cast<Node_14261d930*>(pending->first)->cell;
    uint64_t check = bnet_DownloadFlow_Decompress(object, object->manager, sharedCell);
    if (check)
        return bnet_DownloadFlow_CompleteWithError(object, check, argument);

    Node_14261d930* checkNode = static_cast<Node_14261d930*>(pending->first);
    bool empty = (checkNode->type == bnet_FileChunk_UNKNOWN_SIZE)
        ? (checkNode->cell == 0) : (checkNode->type == 0);
    if (empty)
    {
        uint64_t result2 = CryptLibrary_Encryptor_CloseDecrypt(object->workState)
            ? 0x15000000000000ull : 0ull;
        if (result2)
            return bnet_DownloadFlow_CompleteWithError(object, result2, argument);

        CryptLibrary_CompressorStream_Reset(object->cleanup);
        if (object->counter == object->countSource->count - 1)
        {
            if (!object->flag1520)
                bnet_DownloadFlow_SetFileTransferCompleted(object);
            object->mode = 2;
            bnet_DownloadFlow_SendChunk(object);
        }
        else
        {
            if (object->position >= object->threshold)
            {
                bnet_UniquePtr_reset(pending);
                ++object->counter;
                object->mode = 0;
                bnet_DownloadFlow_SendChunk(object);
            }
            else
            {
                bnet_UniquePtr_reset(pending);
                ++object->counter;
                bnet_DownloadFlow_DownloadCdpChunk(object);
            }
        }
    }
    else
    {
        if (object->position >= object->threshold)
        {
            object->mode = 0;
            bnet_DownloadFlow_SendChunk(object);
        }
        else
        {
            bnet_FileChunk_GetNextChunk(checkNode, object->manager, 0x100400);
        }
    }
}
}   // namespace f4m_14261d930

// @f4 0x14261db20
// ?OnChunkDestruction@DownloadFlow@bnet@@UEAAXPEBVFileChunk@2@@Z
namespace f4m_14261db30 {
struct StateObject_14261db30
{
    uint8_t unk00[0x120];              
    uint32_t state;                    
    uint8_t unk124[0x1360 - 0x124];    
    void* activeHandle;                
    uint8_t unk1368[0x101798 - 0x1368]; 
    uint8_t flag;                      
};

void bnet_DownloadFlow_OnChunkDestruction(StateObject_14261db30* object, void* handle)
{
    if (handle != object->activeHandle)
        return;

    uint32_t state = object->state;
    object->activeHandle = 0;

    uint32_t adjusted = state - 2;
    if (adjusted <= 1)
        return;

    object->state = 3;
    object->flag = 1;
}
}   // namespace f4m_14261db30

// @f4 0x14261db60
// ?OnDownloadStatIncremented@DownloadFlow@bnet@@AEAAX_K$$QEAUvoid_t@bnet_std@@W4BNetError@2@AEBVHttpResponseInfo@2@@Z
namespace f4m_14261db70 {
extern unsigned char DAT_1430522e0[];
extern unsigned char bnet_Logger_s_minSeverity[];
extern unsigned char bnet_Logger_s_maxDetail[];
extern bool bnet_Logger_s_logFct[];
void bnet_Logger_Log_2(int, __int64, __int64, __int64) throw();
__forceinline void Help_1(__int64& v1002, unsigned int& v1003, __int64& v1004, __int64 v1001)
{
    v1002 = (__int64)((__int64)DAT_1430522e0);
    v1003 = (unsigned int)((int)1);
    v1004 = (__int64)(v1001 + (__int64)552);
}

static __forceinline void Help_2(unsigned int& v1003, __int64& v1002, __int64& v1005, __int64& v1004)
{
    bnet_Logger_Log_2((int)((int)(v1003)), (__int64)(v1002), (__int64)(v1005), (__int64)(v1004));
}

static __forceinline void Help_3(__int64& v1001, __int64& a4, __int64& v1002, unsigned int& v1003, __int64& v1004)
{
    v1001 = (__int64)((__int64)(a4));
    Help_1(v1002, v1003, v1004, v1001);
}

void bnet_DownloadFlow_OnDownloadStatIncremented(__int64 a0, __int64 a1, __int64 a2, __int64 a3, __int64 a4)
{
    
    {
      
      unsigned int v1003;
    
      __int64 v1002;
      {
        
      
        
        *(int*)((char*)((__int64)(a0)) + 704) = (int)((int)3);
        __int64 v1001;
        if ((__int64)(a3) != (__int64)0) {
            __int64 v1005;
            __int64 v1004;
            if ((__int64)(*(__int64*)bnet_Logger_s_logFct) != (__int64)0) {
                if ((int)(*(int*)bnet_Logger_s_minSeverity) <= (int)1) {
                    if ((int)(*(int*)bnet_Logger_s_maxDetail) >= (int)0) {
                        Help_3(v1001, a4, v1002, v1003, v1004);
                        v1005 = (__int64)(v1001 + (__int64)24);
                        {
                            unsigned int& v1003_in1 = v1003;
                            __int64& v1002_in1 = v1002;
                            __int64& v1005_in1 = v1005;
                            __int64& v1004_in1 = v1004;
                            bnet_Logger_Log_2((int)((int)(v1003_in1)), (__int64)(v1002_in1), (__int64)(v1005_in1), (__int64)(v1004_in1));
                        }
                        return;
                    }
                }
            }
        }
      }
    }
    return;
}
}   // namespace f4m_14261db70

// @f4 0x14261df30
// ?ResetOverflow@DownloadFlow@bnet@@AEAAXXZ
namespace f4m_14261df40 {
struct Range1508_14261df40 {
    uint64_t begin;  
    uint64_t end;    
    uint64_t unk10;  
    uint64_t length; 
};

struct Owner14261df40_14261df40 {
    uint8_t unk0000[0x1508];          
    Range1508_14261df40 range;        
    uint8_t unk1528[0x101928 - 0x1528]; 
    uint64_t counter;                 
};

void std_vector_resize(Range1508_14261df40* range, int flags);

void bnet_DownloadFlow_ResetOverflow(Owner14261df40_14261df40* owner)
{
    Range1508_14261df40* range = &owner->range;

    if (range->begin != range->end)
    {
        std_vector_resize(range, 0);
        range->length = range->end - range->begin;
        owner->counter = 0;
        return;
    }

    range->length = 0;
    owner->counter = 0;
}
}   // namespace f4m_14261df40

// @f4 0x14261e3f0
// ?SetStatus@?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAXAEBVHttpResponseInfo@2@@Z
namespace f4m_14261e400 {
namespace bnet
{
    // Fixed-capacity string of the Bethesda.net client ("Appending FixedString with nullptr" in the executable).
    template <uint64_t N>
    class FixedString
    {
    public:
        virtual ~FixedString();

        FixedString& operator=(const FixedString& rhs)
        {
            Clear();
            detail_FixedString_Append_2(this, rhs.buffer, rhs.length);
            return *this;
        }

        void Clear()
        {
            length = 0;
            buffer[0] = '\0';
        }

        static void detail_FixedString_Append_2(FixedString* str, const char* text, uint64_t count);

        uint64_t length;    // 08
        char     buffer[N]; // 10
    };
}

// A pair of ids and two fixed strings, copied as a whole.
struct BnetEntryInfo
{
    uint32_t                id;     // 00
    uint32_t                type;   // 04
    bnet::FixedString<512>  name;   // 08
    bnet::FixedString<512>  value;  // 218
};

class BnetEntryOwner
{
public:
    void SetEntryInfo(const BnetEntryInfo& entryInfo);

    char          header[0x30];
    BnetEntryInfo info;  // 30
};

// src: reasoned name (the whole body is one assignment of the info record).
void BnetEntryOwner::SetEntryInfo(const BnetEntryInfo& entryInfo)
{
    info = entryInfo;
}
}   // namespace f4m_14261e400

// @f4 0x14261e5e0
// ?_Buy@?$vector@EV?$StdAllocator@E@_impl@bnet@@@std@@IEAA_N_K@Z
namespace f4m_14261e5f0 {
extern void* (*impl_Memory_s_allocator)(size_t bytes);

template<class Element>
struct GameAllocator : std::allocator<Element>
{
    template<class Other>
    struct rebind
    {
        typedef GameAllocator<Other> other;
    };

    Element* allocate(size_t count)
    {
        return static_cast<Element*>(impl_Memory_s_allocator(count * sizeof(Element)));
    }
};

struct ByteVector : std::vector<uint8_t, GameAllocator<uint8_t> >
{
    bool std_vector_Buy(size_t capacity);
};

bool ByteVector::std_vector_Buy(size_t capacity)
{
    return _Buy(capacity);
}
}   // namespace f4m_14261e5f0

// @f4 0x14261e700
// ?_Reallocate@?$vector@EV?$StdAllocator@E@_impl@bnet@@@std@@IEAAX_K@Z
namespace f4m_14261e710 {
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
inline unsigned char* bnet::_impl::StdAllocator<unsigned char>::allocate(size_t count)
{
    return (unsigned char*)impl_Memory_s_allocator(count);
}
template <>
inline void bnet::_impl::StdAllocator<unsigned char>::deallocate(unsigned char* ptr, size_t)
{
    DAT_1465a34c0(ptr);
}

typedef std::vector<unsigned char, bnet::_impl::StdAllocator<unsigned char> > BytesVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<unsigned char> > BytesAlloc;

unsigned char* std_Uninit_move(unsigned char* first, unsigned char* last, unsigned char* dest, BytesAlloc& al,
                             unsigned char* val, std::_Nonscalar_ptr_iterator_tag tag);

inline unsigned char* _Uninit_move(unsigned char* first, unsigned char* last, unsigned char* dest, BytesAlloc& al,
                                   unsigned char* val, std::_Scalar_ptr_iterator_tag)
{
    return std_Uninit_move(first, last, dest, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct BytesVector : BytesVec
{
    void std_vector_Reallocate(size_t count);
};

void BytesVector::std_vector_Reallocate(size_t count)
{
    _Alty _Alval(this->_Getal());
    pointer _Ptr = _Alval.allocate(count);
    try
    {
        _Uninit_move(this->_Myfirst, this->_Mylast, _Ptr, _Alval, std::_Val_type(this->_Myfirst), std::_Ptr_cat(this->_Myfirst, _Ptr));
    }
    catch (...)
    {
        _Alval.deallocate(_Ptr, count);
        throw;
    }
    size_type _Size = size();
    if (this->_Myfirst != 0)
    {
        _Destroy(this->_Myfirst, this->_Mylast);
        _Alval.deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
    }
    this->_Myend = _Ptr + count;
    this->_Mylast = _Ptr + _Size;
    this->_Myfirst = _Ptr;
}
}   // namespace f4m_14261e710

// @f4 0x14261e790
// ?_Reserve@?$vector@EV?$StdAllocator@E@_impl@bnet@@@std@@IEAAX_K@Z
namespace f4m_14261e7a0 {
// std::vector<uchar,bnet::_impl::StdAllocator<uchar>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct uchar_bnet_impl_StdAllocator_uchar_Vector {
    // uchar,bnet::_impl::StdAllocator<uchar>: 1 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[1];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // Grows by half, or at least to count.  src: modding community (Buffout 4 PDB)
    size_t _Grow_to(size_t count) const
    {
        size_t newCapacity = capacity();
        newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
        if (newCapacity < count)
            newCapacity = count;
        return newCapacity;
    }
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void uchar_bnet_impl_StdAllocator_uchar_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate(_Grow_to(size() + count));
    }
}
}   // namespace f4m_14261e7a0

// @f4 0x14261e810
// ?_Tidy@?$vector@EV?$StdAllocator@E@_impl@bnet@@@std@@IEAAXXZ
namespace f4m_14261e820 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_Tidy(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14261e820

// @f4 0x14261e850
// ?_Xlen@?$vector@EV?$StdAllocator@E@_impl@bnet@@@std@@IEBAXXZ
namespace f4m_14261e860 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14261e860

// @f4 0x14261e890
// ?append@?$FixedString@D$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_14261e8a0 {
void detail_FixedString_Append_3(void* apThis);

void* detail_FixedString_append(void* apThis)
{
	detail_FixedString_Append_3(apThis);
	return apThis;
}
}   // namespace f4m_14261e8a0

// @f4 0x14261eb20
// ?push_back@?$vector@EV?$StdAllocator@E@_impl@bnet@@@std@@QEAAX$$QEAE@Z
namespace f4m_14261eb30 {
extern "C" void std_vector_Reserve(void* self, uint32_t count);

struct Buffer_14261eb30 {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

extern "C" void std_vector_push_back(Buffer_14261eb30* self, uint8_t* pos)
{
    uint8_t* end = self->end;
    if (pos < end && self->begin <= pos) {
        uint64_t offset = (uint64_t)(pos - self->begin);
        if (end == self->capacity) {
            std_vector_Reserve(self, 1);
        }
        uint8_t* write = self->end;
        if (write == nullptr) {
            goto tail;
        }
        *write = *(self->begin + offset);
        ++self->end;
        return;
    }
    if (end == self->capacity) {
        std_vector_Reserve(self, 1);
    }
    uint8_t* write = self->end;
    if (write == nullptr) {
        goto tail;
    }
    *write = *pos;
tail:
    ++self->end;
}
}   // namespace f4m_14261eb30

// @f4 0x14261ebb0
// ?reserve@?$vector@EV?$StdAllocator@E@_impl@bnet@@@std@@QEAAX_K@Z
namespace f4m_14261ebc0 {
uint64_t std_vector_Reallocate();

extern unsigned char DAT_142c67f50[];

uint64_t std_vector_reserve(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!((value1 - value2) >= arg2)) {
        if (!(arg2 <= 0xffffffffffffffffULL)) {
            std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(DAT_142c67f50)));
        }
        return std_vector_Reallocate();
    }
    return (value1 - value2);
}
}   // namespace f4m_14261ebc0

// @f4 0x14261ebf0
// ?reset@?$UniquePtr@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14261ec00 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_2(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261ec00

// @f4 0x14261ec30
// ?reset@?$UniquePtr@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14261ec40 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_3(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261ec40

// @f4 0x14261ec70
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VDownloadFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14261ec80 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_4(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261ec80

// @f4 0x14261ecb0
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14261ecc0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_5(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261ecc0

// @f4 0x14261ecf0
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14261ed00 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_6(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261ed00

// @f4 0x14261ed30
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VDownloadFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14261ed40 {
struct ReleasableHandle14261ed40 {
    void* object;
    void (*release)(void* object);
};

// src: reasoned name (calls the stored release callback on the object, then clears it)
void ReleasableHandle14261ed40_Release(ReleasableHandle14261ed40* handle)
{
    if (handle->release)
        handle->release(handle->object);
    handle->object = 0;
}
}   // namespace f4m_14261ed40

// @f4 0x14261ed70
// ?reset@?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@QEAAXXZ
namespace f4m_14261ed80 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_7(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261ed80

// @f4 0x14261edb0
// ?reset@?$UniquePtr@VCdpKeyResult@bnet@@@bnet@@QEAAXXZ
namespace f4m_14261edc0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_8(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14261edc0

// @f4 0x14261edf0
// ?resize@?$FixedVector@E$0BAAEAA@$00V?$StdAllocator@E@_impl@bnet@@@_impl@bnet@@QEAAX_K@Z
namespace f4m_14261ee00 {
// impl_FixedVector_resize: 148 bytes.  // src: reasoned (DynArray family; siblings 0x14261c920/0x14261eea0)

class DynArray_14261c920 {
public:
    void MigrateToDynamic(unsigned __int64);
};

extern "C" void std_vector_resize(void* self, unsigned __int64 n);

typedef struct {
    char* begin;
    char* end;
    char* cap;
    unsigned __int64 size;
    char inlineData[0x100400];
} DynArrayT;

// impl_FixedVector_resize
void impl_FixedVector_resize(DynArrayT* self, unsigned __int64 n)
{
    if (self->begin != self->end) {
        std_vector_resize(self, n);
        self->size = self->end - self->begin;
        return;
    }
    unsigned __int64 sz = self->size;
    if (n > sz) {
        if (n > 0x100400) {
            ((DynArray_14261c920*)self)->MigrateToDynamic(n);
        } else {
            for (unsigned __int64 i = sz; i < n; ++i) {
                char* p = &self->inlineData[i];
                if (p) *p = 0;
            }
            self->size = n;
            return;
        }
    } else {
        self->size = n;
        return;
    }
    std_vector_resize(self, n);
    self->size = self->end - self->begin;
}
}   // namespace f4m_14261ee00

// @f4 0x14261ee90
// ?resize@?$vector@EV?$StdAllocator@E@_impl@bnet@@@std@@QEAAX_K@Z
namespace f4m_14261eea0 {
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

typedef std::vector<unsigned char, bnet::_impl::StdAllocator<unsigned char> > ByteVec;

void std_Uninit_def_fill_n(unsigned char* first, size_t count, std::_Wrap_alloc<bnet::_impl::StdAllocator<unsigned char> >& al, unsigned char* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<unsigned char> > ByteAlloc;

inline void UninitDefFillN(unsigned char* first, size_t count, ByteAlloc& al, unsigned char* val, std::_Scalar_ptr_iterator_tag)
{
    std_Uninit_def_fill_n(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct ByteVector : ByteVec
{
    void std_vector_Reallocate(size_t count);
    void std_vector_Tidy();
    void std_vector_resize(size_t _Newsize);
};

// src: reasoned from std::vector<unsigned char, bnet::_impl::StdAllocator<unsigned char>> resize
void ByteVector::std_vector_resize(size_t _Newsize)
{
    if (_Newsize < size())
        erase(begin() + _Newsize, end());
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        size_t _Count = _Newsize - size();
        if (_Unused_capacity() < _Count)
        {
            if (max_size() - size() < _Count)
                _Xlen();
            size_t wanted = size() + _Count;
            size_t capacity = this->capacity();
            capacity = max_size() - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
            if (capacity < wanted)
                capacity = wanted;
            std_vector_Reallocate(capacity);
        }
        try
        {
            UninitDefFillN(this->_Mylast, _Newsize - size(), _Alval, std::_Val_type(this->_Mylast), std::_Ptr_cat(this->_Mylast, this->_Mylast));
        }
        catch (...)
        {
            std_vector_Tidy();
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace f4m_14261eea0
