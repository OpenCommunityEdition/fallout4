#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSFixedString.h"
#include <intrin.h>
#include <new>

// @f4 0x1425dad30
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)><<lambda_b868380e375d6a4b1a942c   functional:673
namespace f4m_1425dad40 {
// src: PC_PDB_2019 0x1425cb270
// Self-contained minimal MATCH source for the library claim (our own code only).
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_143049698[];

struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { ~FuncBase(); uint8_t pad[0x18]; FuncImpl* impl; };
struct Func : FuncBase { __forceinline Func(const void* lambda); };

Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_143049698;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}

Func* Construct_1425dad40(Func* self, const void* lambda) {
    self->Func::Func(lambda);
    return self;
}
}   // namespace f4m_1425dad40

// @f4 0x1425dae00
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const &)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSPlatform:   functional:673
namespace f4m_1425dae10 {
// src: PC_PDB_2019 0x1425cb270
// Self-contained minimal MATCH source for the library claim (our own code only).
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_1430496d8[];

struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { ~FuncBase(); uint8_t pad[0x18]; FuncImpl* impl; };
struct Func : FuncBase { __forceinline Func(const void* lambda); };

Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_1430496d8;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}

Func* Construct_1425dae10(Func* self, const void* lambda) {
    self->Func::Func(lambda);
    return self;
}
}   // namespace f4m_1425dae10

// @f4 0x1425daf10
// bnet::_impl::UniquePtrFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResp   uniqueptrfactory.h:66
namespace f4m_1425daf20 {
extern "C" {
    void impl_Memory_Deleter(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425daf20 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425daf20(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425daf20();
};

UniquePtr_1425daf20 impl_UniquePtrFactory_Create(void* ptr) {
    return UniquePtr_1425daf20(ptr, &impl_Memory_Deleter);
}
}   // namespace f4m_1425daf20

// @f4 0x1425daf70
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo   callbackfactory.h:112
namespace f4m_1425daf80 {
// src: PC_PDB_2019 0x1425daf80
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_143049550;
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
		vtable = &DAT_143049550;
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

UniquePtr impl_UniquePtrFactory_Create(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return impl_UniquePtrFactory_Create(object);
}
}   // namespace f4m_1425daf80
