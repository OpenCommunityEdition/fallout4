#include "f4_common.h"
#include <new>
#include <memory>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1426dcc80
// ??$Create@VUser@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VUser@bnet@@@2@PEAVUser@2@@Z
namespace f4m_1426dcc90 {
struct BNetOwnedObject
{
    virtual void* Destroy(unsigned int flags) = 0;
};

void impl_Memory_Deleter(BNetOwnedObject* object);

// src: reasoned name (bnet object pointer wrapped with its delete function)
std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)> MakeBNetUniquePtr_1426dcc90(BNetOwnedObject* object)
{
    return std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)>(object, impl_Memory_Deleter);
}
}   // namespace f4m_1426dcc90

// @f4 0x1426dccc0
// ??$Delete@VUser@bnet@@@Memory@_impl@bnet@@SAXPEAVUser@2@@Z
namespace f4m_1426dccd0 {
extern void* DAT_1465a34c0;

void bnet_User_dtor(void* apArg1);

void impl_Memory_Delete(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_User_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426dccd0

// @f4 0x1426dccf0
// ??$Deleter@VUser@bnet@@@Memory@_impl@bnet@@SAXPEAVUser@2@@Z
namespace f4m_1426dcd00 {
extern void* DAT_1465a34c0;

void bnet_User_dtor(void* apArg1);

void impl_Memory_Deleter(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_User_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426dcd00

// @f4 0x1426dcd20
// ??$New@VUser@bnet@@@Memory@_impl@bnet@@SAPEAVUser@2@XZ
namespace f4m_1426dcd30 {
extern void* (*impl_Memory_s_allocator)(size_t);
class _FUN_1425df270 { public: _FUN_1425df270(); };
_FUN_1425df270* impl_Memory_New() { return new(impl_Memory_s_allocator(0x10)) _FUN_1425df270; }
}   // namespace f4m_1426dcd30

// @f4 0x1426dcd70
// ??$_Do_enable@VInternalUser@bnet@@V12@@std@@YAXPEAVInternalUser@bnet@@PEAV?$enable_shared_from_this@VInternalUser@bnet@@@0@PEAV_Ref_count_base@0@@Z
namespace f4m_1426dcd80 {
// src: reasoned name bnet::InternalUser::_Do_enable (std::_Do_enable)

typedef struct {
    char pad[4];
    volatile long weaks;

    virtual void Destroy();
    virtual void DeleteThis();

    void IncWeak() {
        _InterlockedIncrement(&weaks);
    }

    void DecWeak() {
        if (_InterlockedDecrement(&weaks) == 0) {
            DeleteThis();
        }
    }
} RefCount;

typedef struct {
    void* ptr;
    RefCount* rep;
} WeakPtr;

void _Do_enable(void* ptr, WeakPtr* es, RefCount* refptr) {
    if (refptr) {
        refptr->IncWeak();
    }
    if (es->rep) {
        es->rep->DecWeak();
    }
    es->rep = refptr;
    es->ptr = ptr;
}
}   // namespace f4m_1426dcd80

// @f4 0x1426dce10
// ??$_Resetp0@VInternalUser@bnet@@@?$shared_ptr@VInternalUser@bnet@@@std@@QEAAXPEAVInternalUser@bnet@@PEAV_Ref_count_base@1@@Z
namespace f4m_1426dce20 {
void std_Ptr_base_Reset0(void*, void*, void*);
void std_Do_enable(void*, void*, void*);

void std_shared_ptr_Resetp0(void* apArg1, void* apArg2, void* apArg3)
{
    std_Ptr_base_Reset0(apArg1, apArg2, apArg3);
    if (apArg2 != 0)
    {
        std_Do_enable(apArg2, apArg2, apArg3);
    }
}
}   // namespace f4m_1426dce20

// @f4 0x1426dce50
// ??$allocate_shared@VInternalUser@bnet@@V?$StdAllocator@X@_impl@2@@std@@YA?AV?$shared_ptr@VInternalUser@bnet@@@0@AEBV?$StdAllocator@X@_impl@bnet@@@Z
namespace f4m_1426dce60 {
extern void* (*impl_Memory_s_allocator)(size_t size);
extern void (*DAT_1465a34c0)(void* p);

struct WeakPtr;
struct RefCount;
void _Do_enable(void* apObject, WeakPtr* apWeak, RefCount* apRefCount);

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

			StdAllocator() throw() {}
			template <class U>
			StdAllocator(const StdAllocator<U>&) throw() {}

			pointer allocate(size_type n)
			{
				return static_cast<pointer>(impl_Memory_s_allocator(n * sizeof(T)));
			}

			void deallocate(pointer p, size_type)
			{
				DAT_1465a34c0(p);
			}

			void construct(pointer p, const T& val)
			{
				::new (static_cast<void*>(p)) T(val);
			}

			void destroy(pointer p)
			{
				p->~T();
			}

			size_type max_size() const throw()
			{
				return static_cast<size_type>(-1) / sizeof(T);
			}
		};

		template <>
		class StdAllocator<void>
		{
		public:
			typedef void value_type;
			typedef void* pointer;
			typedef const void* const_pointer;

			template <class U>
			struct rebind
			{
				typedef StdAllocator<U> other;
			};

			StdAllocator() throw() {}
			template <class U>
			StdAllocator(const StdAllocator<U>&) throw() {}
		};
	}

	struct Block64
	{
		uint64_t q0, q1, q2, q3, q4, q5, q6, q7;
	};

	struct Block512
	{
		Block64 b0, b1, b2, b3, b4, b5, b6, b7;
	};


	class InternalUser
	{
	public:
		InternalUser();

		Block512 f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10;
		uint64_t h0, h1, h2, h3, h4, h5;
	};
}

// std::allocate_shared<bnet::InternalUser, bnet::_impl::StdAllocator<void> > (body of the VC11 <memory> template; enable_shared_from_this hook written out)
std::shared_ptr<bnet::InternalUser> std_allocate_shared(const bnet::_impl::StdAllocator<void>& _Al_arg)
{
	typedef std::_Ref_count_obj_alloc<bnet::InternalUser, bnet::_impl::StdAllocator<void> > _Refoa;
	bnet::_impl::StdAllocator<void>::rebind<_Refoa>::other _Alref = _Al_arg;
	_Refoa* _Rx = _Alref.allocate(1);
	try
	{
		::new (_Rx) _Refoa(_Al_arg);
	}
	catch (...)
	{
		_Alref.deallocate(_Rx, 1);
		throw;
	}
	std::shared_ptr<bnet::InternalUser> _Ret;
	bnet::InternalUser* pObj = _Rx->_Getptr();
	_Ret._Resetp0(pObj, _Rx);
	if (pObj)
		_Do_enable(pObj, (WeakPtr*)pObj, (RefCount*)_Rx);
	return (_Ret);
}
}   // namespace f4m_1426dce60

// @f4 0x1426dd000
// ??0?$_Ref_count_obj_alloc@VInternalUser@bnet@@V?$StdAllocator@X@_impl@2@@std@@QEAA@V?$StdAllocator@V?$_Ref_count_obj_alloc@VInternalUser@bnet@@V?$StdAllocator@X@_impl@2@@std@@@_impl@bnet@@@Z
namespace f4m_1426dd010 {
// src: RTTI — vftable ??_7?$_Ref_count_obj_alloc@VInternalUser@bnet@@V?$StdAllocator@X@_impl@2@@std@@6B@
// and the bnet::InternalUser constructor decoration both appear in the development-build symbol map.
namespace bnet {
class InternalUser {
public:
    InternalUser();
};
namespace _impl {
template <class T> class StdAllocator {};
}
}

namespace std {
class _Ref_count_base {
public:
    _Ref_count_base() : m_uses(1), m_weaks(1) {}
    virtual ~_Ref_count_base();
    long m_uses;
    long m_weaks;
};

template <class T, class A>
class _Ref_count_obj_alloc : public _Ref_count_base {
public:
    virtual ~_Ref_count_obj_alloc();
    // The forwarded construction argument is unused for InternalUser's nullary ctor,
    // but its presence reproduces the game's home-slot layout.
    _Ref_count_obj_alloc(int reserved);
private:
    unsigned char m_storage[sizeof(T)];
};

template <class T, class A>
_Ref_count_obj_alloc<T, A>::_Ref_count_obj_alloc(int reserved)
{
    ::new ((void*)m_storage) T();
}

template std::_Ref_count_obj_alloc<bnet::InternalUser, bnet::_impl::StdAllocator<void> >::_Ref_count_obj_alloc(int);

} // namespace std
}   // namespace f4m_1426dd010

// @f4 0x1426dd090
// ??1InternalUser@bnet@@QEAA@XZ
namespace f4m_1426dd0a0 {
// generated by the f4d team's rule-based decompiler (v46), checked by kylechoidev; no PDB entry for this address, so the placeholder name stays
struct Object_1426dd0a0;
struct Object2_1426dd0a0;

struct Object_1426dd0a0
{
    uint8_t pad0[0x8];
    Object2_1426dd0a0* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x30];
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    uint8_t pad70[0x30];
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    void* mb0; // +0xb0
    uint8_t padb8[0x48];
    void* m100; // +0x100
    void* m108; // +0x108
    void* m110; // +0x110
    uint8_t pad118[0x460];
    void* m578; // +0x578
    void* m580; // +0x580
    void* m588; // +0x588
    uint8_t pad590[0x7e8];
    unsigned char md78; // +0xd78
    uint8_t padd79[0x12f];
    void* mea8; // +0xea8
    void* meb0; // +0xeb0
    void* meb8; // +0xeb8
    uint8_t padec0[0x720];
    void* m15e0; // +0x15e0
    void* m15e8; // +0x15e8
    void* m15f0; // +0x15f0
};

struct Object2_1426dd0a0
{
    virtual void vf0();
    virtual void* vf1();
    uint8_t pad8[0x4];
    int mc; // +0xc
};


extern void* (*DAT_1465a34c0)(void*);
void* bnet_SessionExternalAccountInfo_dtor(void*);

void bnet_InternalUser_dtor(Object_1426dd0a0* apArg1)
{
    if (apArg1->m15e0 != 0)
    {
        DAT_1465a34c0(apArg1->m15e0);
        apArg1->m15e0 = 0;
        apArg1->m15e8 = 0;
        apArg1->m15f0 = 0;
    }
    if (apArg1->mea8 != 0)
    {
        DAT_1465a34c0(apArg1->mea8);
        apArg1->mea8 = 0;
        apArg1->meb0 = 0;
        apArg1->meb8 = 0;
    }
    bnet_SessionExternalAccountInfo_dtor(&apArg1->md78);
    if (apArg1->m578 != 0)
    {
        DAT_1465a34c0(apArg1->m578);
        apArg1->m578 = 0;
        apArg1->m580 = 0;
        apArg1->m588 = 0;
    }
    if (apArg1->m100 != 0)
    {
        DAT_1465a34c0(apArg1->m100);
        apArg1->m100 = 0;
        apArg1->m108 = 0;
        apArg1->m110 = 0;
    }
    if (apArg1->ma0 != 0)
    {
        DAT_1465a34c0(apArg1->ma0);
        apArg1->ma0 = 0;
        apArg1->ma8 = 0;
        apArg1->mb0 = 0;
    }
    if (apArg1->m58 != 0)
    {
        DAT_1465a34c0(apArg1->m58);
        apArg1->m58 = 0;
        apArg1->m60 = 0;
        apArg1->m68 = 0;
    }
    if (apArg1->m10 != 0)
    {
        DAT_1465a34c0(apArg1->m10);
        apArg1->m10 = 0;
        apArg1->m18 = 0;
        apArg1->m20 = 0;
    }
    if (apArg1->m8 != 0)
    {
        Object2_1426dd0a0* value9 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->mc) == 0)
        {
            value9->vf1();
        }
    }
}
}   // namespace f4m_1426dd0a0

// @f4 0x1426dd1d0
// ??4?$shared_ptr@VInternalUser@bnet@@@std@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1426dd1e0 {
struct Foo { int x; };

typedef std::shared_ptr<Foo> FooPtr;

FooPtr& std_shared_ptr_op_assign(FooPtr& left, FooPtr&& right)
{
    left = std::move(right);
    return left;
}
}   // namespace f4m_1426dd1e0

// @f4 0x1426dd270
// ??_G?$_Ref_count_obj_alloc@VInternalUser@bnet@@V?$StdAllocator@X@_impl@2@@std@@UEAAPEAXI@Z
namespace f4m_1426dd280 {
struct DispatchReleaser1426dd280 { const void* dispatch; };
extern const char DAT_14304caa8[];
void op_delete(DispatchReleaser1426dd280* self);

DispatchReleaser1426dd280* FUN_1426dd270(DispatchReleaser1426dd280* self, uint32_t flags)
{
    self->dispatch = DAT_14304caa8;
    if ((flags & 1) != 0) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1426dd280

// @f4 0x1426dd2a0
// ??_GInternalUser@bnet@@QEAAPEAXI@Z
namespace f4m_1426dd2b0 {
void bnet_InternalUser_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426dd2a0(void* apArg1, int apArg2)
{
    bnet_InternalUser_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426dd2b0

// @f4 0x1426dd2d0
// ??_GUser@bnet@@QEAAPEAXI@Z
namespace f4m_1426dd2e0 {
void bnet_User_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426dd2d0(void* apArg1, int apArg2)
{
    bnet_User_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426dd2e0

// @f4 0x1426dd300
// ?Create@UserFactory@bnet@@SA?AV?$UniquePtr@VUser@bnet@@@2@XZ
namespace f4m_1426dd310 {
struct BNetOwnedObject {};

// bnet::UniquePtr<bnet::User>, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    ~bnet_UniquePtr_dtor();
    BNetOwnedObject* get() const { return m_ptr; }

    BNetOwnedObject* m_ptr;
    void (*m_deleter)(BNetOwnedObject*);
};
typedef bnet_UniquePtr_dtor BNetUniquePtr;

BNetUniquePtr impl_UniquePtrFactory_Create(BNetOwnedObject* a_object);

extern void* (*impl_Memory_s_allocator)(size_t);

// bnet::User, named after its constructor's address
struct bnet_User_ctor : public BNetOwnedObject
{
    bnet_User_ctor();

    char data[0x10];
};

struct UserHandle;

std::shared_ptr<UserHandle> std_allocate_shared(void*& a_memory);
void std_shared_ptr_op_assign(BNetOwnedObject* a_user, const std::shared_ptr<UserHandle>& a_handle) throw();  // Q14: no unwind state around this call

struct UserRegistry;
extern UserRegistry* bnet_g_bnet;
void bnet_InternalBNet_AddUser(UserRegistry* a_registry, BNetOwnedObject* a_user);

namespace bnet
{
    struct UserFactory
    {
        static BNetUniquePtr Create();
    };
}

// src: PDB 1.10.155 0x1426dd310
BNetUniquePtr bnet::UserFactory::Create()
{
    void* memory = impl_Memory_s_allocator(sizeof(bnet_User_ctor));  // Q14: raw block kept as its own local
    bnet_User_ctor* object = new (memory) bnet_User_ctor;
    BNetUniquePtr user = impl_UniquePtrFactory_Create(object);
    std_shared_ptr_op_assign(user.get(), std_allocate_shared(memory));
    bnet_InternalBNet_AddUser(bnet_g_bnet, user.get());
    return user;
}
}   // namespace f4m_1426dd310

// @f4 0x1426dd3e0
// ?_Delete_this@?$_Ref_count_obj_alloc@VInternalUser@bnet@@V?$StdAllocator@X@_impl@2@@std@@EEAAXXZ
namespace f4m_1426dd3f0 {
struct Obj_1426dd3f0
{
    virtual void v0();
    virtual void v1();
    virtual void v2(uint32_t flags);
};

extern void (*DAT_1465a34c0)(void* p);

struct Holder_1426dd3f0
{
    void std_Ref_count_obj_alloc_Delete_this();
    Obj_1426dd3f0* ptr;
};

void std_Ref_count_obj_alloc_Delete_this(Obj_1426dd3f0* p)
{
    if (p)
        p->v2(0);
    DAT_1465a34c0(p);
}
}   // namespace f4m_1426dd3f0

// @f4 0x1426dd410
// ?_Destroy@?$_Ref_count_obj_alloc@VInternalUser@bnet@@V?$StdAllocator@X@_impl@2@@std@@EEAAXXZ
namespace f4m_1426dd420 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void bnet_InternalUser_dtor(void*);

void std_Ref_count_obj_alloc_Destroy(Object* apArg1)
{
    bnet_InternalUser_dtor(&apArg1->m10);
}
}   // namespace f4m_1426dd420

// @f4 0x1426dd420
// ?_Getptr@?$_Ref_count_obj_alloc@VInternalUser@bnet@@V?$StdAllocator@X@_impl@2@@std@@QEBAPEAVInternalUser@bnet@@XZ
namespace f4m_1426dd430 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* std_Ref_count_obj_alloc_Getptr(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1426dd430

// @f4 0x1426dd430
// ?_Swap@?$_Ptr_base@VInternalUser@bnet@@@std@@QEAAXAEAV12@@Z
namespace f4m_1426dd440 {
// src: reasoned name. Swaps two 16-byte values made of two pointers, second word first.
struct PointerPair_1426dd440 {
    void* first;
    void* second;
};

template <class T> inline void Swap(T& x, T& y)
{
    T t = x;
    x = y;
    y = t;
}

void std_Ptr_base_Swap(PointerPair_1426dd440* a, PointerPair_1426dd440* b)
{
    Swap(a->second, b->second);
    Swap(a->first, b->first);
}
}   // namespace f4m_1426dd440

// @f4 0x1426dd450
// ?allocate@?$StdAllocator@V?$_Ref_count_obj_alloc@VInternalUser@bnet@@V?$StdAllocator@X@_impl@2@@std@@@_impl@bnet@@QEAAPEAV?$_Ref_count_obj_alloc@VInternalUser@bnet@@V?$StdAllocator@X@_impl@2@@std@@_K@
namespace f4m_1426dd460 {
struct Record_1426dd460 {
    char data[0x1648];
};
extern void (*impl_Memory_s_allocator)(size_t size);

// Calls the hook at 0x1465a34b8 with the size of count records.
void impl_StdAllocator_allocate(void* context, size_t count)
{
    impl_Memory_s_allocator(count * sizeof(Record_1426dd460));
}
}   // namespace f4m_1426dd460

// @f4 0x1426dd470
// ?deallocate@?$StdAllocator@V?$_Ref_count_obj_alloc@VInternalUser@bnet@@V?$StdAllocator@X@_impl@2@@std@@@_impl@bnet@@QEAAXPEAV?$_Ref_count_obj_alloc@VInternalUser@bnet@@V?$StdAllocator@X@_impl@2@@std@@
namespace f4m_1426dd480 {
extern void (*DAT_1465a34c0)(void* argument);  // a function pointer set at run time

// Calls the hook at 0x1465a34c0 with the second argument.
void impl_StdAllocator_deallocate(void* context, void* argument)
{
    DAT_1465a34c0(argument);
}
}   // namespace f4m_1426dd480

// @f4 0x1426dd480
// ?destroy@?$StdAllocator@V?$_Ref_count_obj_alloc@VInternalUser@bnet@@V?$StdAllocator@X@_impl@2@@std@@@_impl@bnet@@QEAAXPEAV?$_Ref_count_obj_alloc@VInternalUser@bnet@@V?$StdAllocator@X@_impl@2@@std@@@Z
namespace f4m_1426dd490 {
class Object_1426dd490 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Release(void* argument);  // slot 2
};

// Calls slot 2 of the object (if any) with null.
void impl_StdAllocator_destroy(void* context, Object_1426dd490* object)
{
    if (object) {
        object->Release(0);
    }
}
}   // namespace f4m_1426dd490

// @f4 0x1426dd4a0
// ?swap@?$shared_ptr@VInternalUser@bnet@@@std@@QEAAXAEAV12@@Z
namespace f4m_1426dd4b0 {
struct Pair_1426dd4b0 {
    void* first;
    void* second;
};
template <class T> inline void Swap(T& x, T& y)
{
    T t = x;
    x = y;
    y = t;
}

// Swaps two pairs, second word first.
void std_shared_ptr_swap(Pair_1426dd4b0* a, Pair_1426dd4b0* b)
{
    Swap(a->second, b->second);
    Swap(a->first, b->first);
}
}   // namespace f4m_1426dd4b0
