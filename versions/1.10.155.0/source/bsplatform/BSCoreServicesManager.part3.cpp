#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdint.h>
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <xmemory>
#include <xutility>
#include <chrono>
#include <functional>
#include <utility>

// @f4 0x1425db010
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo   callbackfactory.h:112
namespace f4m_1425db020 {
void* impl_Memory_New(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create(void* self, void* value);

void* bnet_CallbackFactory_Create(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create(self, value);
    return self;
}
}   // namespace f4m_1425db020

// @f4 0x1425db040
// bnet::_impl::UniquePtrFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesManager> >   uniqueptrfactory.h:66
namespace f4m_1425db050 {
extern "C" {
    void impl_Memory_Deleter(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425db050 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425db050(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425db050();
};

UniquePtr_1425db050 impl_UniquePtrFactory_Create_2(void* ptr) {
    return UniquePtr_1425db050(ptr, &impl_Memory_Deleter);
}
}   // namespace f4m_1425db050

// @f4 0x1425db0a0
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesManager>,bnet::CallbackBind<bnet:   callbackfactory.h:112
namespace f4m_1425db0b0 {
// src: PC_PDB_2019 0x1425db0b0
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_1430495d8;
void bnet_Callback_ctor(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return impl_Memory_s_allocator((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor(this, &source);
		vtable = &DAT_1430495d8;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr impl_UniquePtrFactory_Create_2(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_2(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return impl_UniquePtrFactory_Create_2(object);
}
}   // namespace f4m_1425db0b0

// @f4 0x1425db140
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesManager>,bnet::CallbackBind<bnet:   callbackfactory.h:112
namespace f4m_1425db150 {
void* impl_Memory_New_2(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_2(void* self, void* value);

void* bnet_CallbackFactory_Create_3(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_2(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_2(self, value);
    return self;
}
}   // namespace f4m_1425db150

// @f4 0x1425db1b0
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>::DefaultData<bnet::UniquePtr<bnet::_impl::Fixed   callback.h:198
namespace f4m_1425db1c0 {
// src: PC_PDB_2019 0x1425db1c0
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
}   // namespace f4m_1425db1c0

// @f4 0x1425db200
// bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>::DefaultData<bnet::UniquePtr<bnet::Status::ExtServerStatusResult> >   callback.h:198
namespace f4m_1425db210 {
// src: PC_PDB_2019 0x1425db210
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
}   // namespace f4m_1425db210

// @f4 0x1425db250
// bnet::_impl::Memory::Delete<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo> >   memory.h:734
namespace f4m_1425db260 {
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
}   // namespace f4m_1425db260

// @f4 0x1425db280
// bnet::_impl::Memory::Delete<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo> >   memory.h:734
namespace f4m_1425db290 {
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
}   // namespace f4m_1425db290
