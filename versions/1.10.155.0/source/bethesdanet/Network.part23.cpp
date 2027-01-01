#include "f4_common.h"
#include <new>
#include <memory>
#include <windows.h>
#include <intrin.h>
#include <vector>

// @f4 0x1425ef090
// ??$_Fn@V?$StdAllocator@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@@_impl@bnet@@V?$UniquePtr@VBaseCallback@bnet@@@3@@_Alloc_destroy@std@@SAXHAEAV?$StdAllocator@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@@_im
namespace f4m_1425ef0a0 {
// A pointer together with the function that releases it.
struct OwnedPointer
{
    void* pointer;
    void (*release)(void* pointer);
};

// Releases the held pointer, if a release function is set, and clears it.
void std_Alloc_destroy_Fn(void* unused1, void* unused2, OwnedPointer* owned)
{
    if (owned)
    {
        if (owned->release)
            owned->release(owned->pointer);
        owned->pointer = NULL;
    }
}
}   // namespace f4m_1425ef0a0

// @f4 0x1425ef100
// ??$_Fn@V?$StdAllocator@VBNetErrorResult@bnet@@@_impl@bnet@@VBNetErrorResult@3@AEAV43@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VBNetErrorResult@bnet@@@_impl@bnet@@PEAVBNetErrorResult@4@AEAV54@@Z
namespace f4m_1425ef110 {
namespace bnet { namespace _impl {

template <class T> class StdAllocator {};

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const FixedString& other)
    {
        length = 0;
        buffer[0] = 0;
        Append(other.buffer, other.length);
    }
private:
    void Append(const C* data, size_t count);
public:
    uint64_t field00;
    size_t length;          // 0x08
    C buffer[N];            // 0x10
};

} } }

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > Str_1425ef110;

struct Elem_1425ef110
{
    Elem_1425ef110(const Elem_1425ef110& other) : key(other.key), str(other.str) {}
    uint64_t key;           // 0x00
    Str_1425ef110 str;      // 0x08
};

void std_Alloc_construct_Fn(void* unused0, void* unused1, Elem_1425ef110* dest, const Elem_1425ef110* src)
{
    new (dest) Elem_1425ef110(*src);
}
}   // namespace f4m_1425ef110

// @f4 0x1425ef150
// ??$_Fn@V?$StdAllocator@VBNetErrorResult@bnet@@@_impl@bnet@@VBNetErrorResult@3@AEBV43@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VBNetErrorResult@bnet@@@_impl@bnet@@PEAVBNetErrorResult@4@AEBV54@@Z
namespace f4m_1425ef160 {
namespace bnet { namespace _impl {
template <class T> class StdAllocator { };
namespace _detail {
template <class C, int N, int A, int B, class Al>
class FixedString
{
public:
    FixedString(const FixedString& other) : len(0)
    {
        buf[0] = 0;
        Append(other.buf, other.len);
    }
private:
    void Append(const char* p, unsigned long long n);
    unsigned long long unk00;
    unsigned long long len;
    char buf[N];
};
}
}}

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > FS;

struct W
{
    unsigned long long first;
    FS fs;
    W(const W& o) : first(o.first), fs(o.fs) {}
};

void std_Alloc_construct_Fn_2(void* a, void* b, W* dest, const W* src)
{
    new (dest) W(*src);
}
}   // namespace f4m_1425ef160

// @f4 0x1425ef410
// ??$_Reset@PEAUHINSTANCE__@@@?$_Ptr_base@PEAUHINSTANCE__@@@std@@QEAAXAEBV01@_N@Z
namespace f4m_1425ef420 {
struct Obj_1425ef420;

struct RefBase_1425ef420
{
    void* vtable;
    volatile long uses;         // 0x08
};

struct PtrBase_1425ef420
{
    void std_Ptr_base_Reset(const PtrBase_1425ef420& other, bool doThrow);
    void std_Ptr_base_Reset0(Obj_1425ef420* ptr, RefBase_1425ef420* rep);

    Obj_1425ef420* ptr;
    RefBase_1425ef420* rep;
};

void PtrBase_1425ef420::std_Ptr_base_Reset(const PtrBase_1425ef420& other, bool doThrow)
{
    Obj_1425ef420* otherPtr = other.ptr;
    RefBase_1425ef420* otherRep = other.rep;
    if (otherRep)
    {
        long count = otherRep->uses;
        while (count != 0)
        {
            if (_InterlockedCompareExchange(&otherRep->uses, count + 1, count) == count)
            {
                std_Ptr_base_Reset0(otherPtr, otherRep);
                return;
            }
            count = otherRep->uses;
        }
    }
    if (doThrow)
        throw std::bad_weak_ptr();
}
}   // namespace f4m_1425ef420

// @f4 0x1425ef4b0
// ??$_Resetp@$$CBU_SECURITY_FUNCTION_TABLE_A@@U?$MemoryDeleter@$$CBU_SECURITY_FUNCTION_TABLE_A@@@_impl@bnet@@V?$StdAllocator@X@34@@?$shared_ptr@$$CBU_SECURITY_FUNCTION_TABLE_A@@@std@@AEAAXPEBU_SECURITY_
namespace f4m_1425ef4c0 {
extern "C" {
    extern void* (*impl_Memory_s_allocator)(size_t);
    extern void (*DAT_1465a34c0)(void*);
}

struct _SECURITY_FUNCTION_TABLE_A { unsigned char reserved[0x10]; };

namespace bnet { namespace _impl {
template <class T> struct MemoryDeleter {
    void operator()(T* p) const {
        if (p)
            DAT_1465a34c0(const_cast<void*>(static_cast<const void*>(p)));
    }
};
template <class T> class StdAllocator {
public:
    typedef T value_type;
    StdAllocator() {}
    StdAllocator(const StdAllocator&) {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}
    template <class U> struct rebind { typedef StdAllocator<U> other; };
    T* allocate(size_t n) { return static_cast<T*>(impl_Memory_s_allocator(n * sizeof(T))); }
    void deallocate(T* p, size_t) { DAT_1465a34c0(p); }
    void destroy(T* p) { p->~T(); }
};
} }

typedef std::shared_ptr<const _SECURITY_FUNCTION_TABLE_A> SPT_1425ef4c0;
typedef bnet::_impl::MemoryDeleter<const _SECURITY_FUNCTION_TABLE_A> DEL_1425ef4c0;
typedef bnet::_impl::StdAllocator<void> ALL_1425ef4c0;
extern "C" void std_Ptr_base_Reset0_2(void* out, const void* ptr, void* ctrl);

void std_shared_ptr_Resetp(SPT_1425ef4c0* out, const _SECURITY_FUNCTION_TABLE_A* ptr)
{
    typedef std::_Ref_count_del_alloc<const _SECURITY_FUNCTION_TABLE_A, DEL_1425ef4c0, ALL_1425ef4c0> CB;
    try {
        ALL_1425ef4c0 ax;
        bnet::_impl::StdAllocator<CB> al(ax);
        CB* cb = al.allocate(1);
        ::new (cb) CB(ptr, DEL_1425ef4c0(), al);
        std_Ptr_base_Reset0_2(out, ptr, cb);
    } catch (...) {
        DEL_1425ef4c0()(ptr);
        throw;
    }
}
}   // namespace f4m_1425ef4c0

// @f4 0x1425ef520
// ??$_Resetp@PEAUHINSTANCE__@@@?$shared_ptr@PEAUHINSTANCE__@@@std@@AEAAXPEAPEAUHINSTANCE__@@@Z
namespace f4m_1425ef530 {
extern const unsigned char DAT_14304cf50[];

void* AllocateDefaultAlignedBytes(size_t size);
void std_Ptr_base_Reset0(void* obj, void* ptr, void* refCount);
void op_delete(void* ptr);

// Reference-count block installed by _Resetp. // src: PDB 1.10.155
struct RefCount {
    const void* vtable;
    int32_t refs;
    int32_t weak;
    void* ptr;
};

// std::shared_ptr<HINSTANCE__*>::_Resetp<HINSTANCE__*>  // src: PDB 1.10.155
void std_shared_ptr_Resetp_2(void* obj, void* ptr)
{
    try {
        RefCount* refCount = (RefCount*)AllocateDefaultAlignedBytes(0x18);
        if (refCount) {
            refCount->refs = 1;
            refCount->weak = 1;
            refCount->vtable = DAT_14304cf50;
            refCount->ptr = ptr;
        }
        std_Ptr_base_Reset0(obj, ptr, refCount);
    } catch (...) {
        op_delete(ptr);
        throw;
    }
}
}   // namespace f4m_1425ef530

// @f4 0x1425ef590
// ??$_Resetp@PEAUHINSTANCE__@@U?$MemoryDeleter@PEAUHINSTANCE__@@@_impl@bnet@@V?$StdAllocator@X@34@@?$shared_ptr@PEAUHINSTANCE__@@@std@@AEAAXPEAPEAUHINSTANCE__@@U?$MemoryDeleter@PEAUHINSTANCE__@@@_impl@b
namespace f4m_1425ef5a0 {
extern "C" {
    extern void* (*impl_Memory_s_allocator)(size_t);
    extern void (*DAT_1465a34c0)(void*);
}

typedef HINSTANCE__* PINST_1425ef5a0;

namespace bnet { namespace _impl {
template <class T> struct MemoryDeleter {
    void operator()(T* p) const {
        if (p)
            DAT_1465a34c0(const_cast<void*>(static_cast<const void*>(p)));
    }
};
template <class T> class StdAllocator {
public:
    typedef T value_type;
    StdAllocator() {}
    StdAllocator(const StdAllocator&) {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}
    template <class U> struct rebind { typedef StdAllocator<U> other; };
    T* allocate(size_t n) { return static_cast<T*>(impl_Memory_s_allocator(n * sizeof(T))); }
    void deallocate(T* p, size_t) { DAT_1465a34c0(p); }
    void destroy(T* p) { p->~T(); }
};
} }

typedef bnet::_impl::MemoryDeleter<PINST_1425ef5a0> DEL_1425ef5a0;
typedef bnet::_impl::StdAllocator<void> ALL_1425ef5a0;
extern "C" void std_Ptr_base_Reset0(void* out, PINST_1425ef5a0* ptr, void* ctrl);

void std_shared_ptr_Resetp_3(void* out, PINST_1425ef5a0* ptr)
{
    typedef std::_Ref_count_del_alloc<PINST_1425ef5a0, DEL_1425ef5a0, ALL_1425ef5a0> CB;
    try {
        ALL_1425ef5a0 ax;
        bnet::_impl::StdAllocator<CB> al(ax);
        CB* cb = al.allocate(1);
        ::new (cb) CB(ptr, DEL_1425ef5a0(), al);
        std_Ptr_base_Reset0(out, ptr, cb);
    } catch (...) {
        DEL_1425ef5a0()(ptr);
        throw;
    }
}
}   // namespace f4m_1425ef5a0

// @f4 0x1425ef600
// ??$_Resetp@PEAUHINSTANCE__@@UModuleDeleter@?A0xd063909a@bnet@@V?$StdAllocator@X@_impl@4@@?$shared_ptr@PEAUHINSTANCE__@@@std@@AEAAXPEAPEAUHINSTANCE__@@UModuleDeleter@?A0xd063909a@bnet@@V?$StdAllocator@
namespace f4m_1425ef610 {
extern "C" {
    extern void* (*impl_Memory_s_allocator)(size_t);
    extern void (*DAT_1465a34c0)(void*);
    void std_Ptr_base_Reset0(void* out, HMODULE* ptr, void* ctrl);
}

namespace DAT_14304cfa0 { extern char vft[]; }

struct ControlBlock_1425ef610 {
    void* vftable;
    long uses;
    long weaks;
    HMODULE* ptr;
    char storage[8];
};

struct ModuleDeleter_1425ef610 {
    void operator()(HMODULE* p) const {
        if (p) {
            FreeLibrary(*p);
            DAT_1465a34c0(p);
        }
    }
};

void FUN_1425ef600(void* out, HMODULE* ptr)
{
    void* ctrl = 0;
    try
    {
        ctrl = (*impl_Memory_s_allocator)(0x20);
        if (ctrl)
        {
            ControlBlock_1425ef610* block = (ControlBlock_1425ef610*)ctrl;
            block->uses = 1;
            block->weaks = 1;
            block->vftable = DAT_14304cfa0::vft;
            block->ptr = ptr;
        }
        std_Ptr_base_Reset0(out, ptr, ctrl);
    }
    catch (...)
    {
        ModuleDeleter_1425ef610()(ptr);
        throw;
    }
}
}   // namespace f4m_1425ef610

// @f4 0x1425ef670
// ??$_Resetw@PEAUHINSTANCE__@@@?$_Ptr_base@PEAUHINSTANCE__@@@std@@QEAAXAEBV01@@Z
namespace f4m_1425ef680 {
class Control_1425ef680
{
public:
    virtual void v00();
    virtual void Dispose();                 // 0x08

    uint32_t pad08;
    volatile long refCount;                 // 0x0c
};

struct SharedPtr_1425ef680
{
    void* object;                           // 0x00
    Control_1425ef680* control;             // 0x08

    void std_Ptr_base_Resetw(const SharedPtr_1425ef680& other);
};

void SharedPtr_1425ef680::std_Ptr_base_Resetw(const SharedPtr_1425ef680& other)
{
    void* newObject = other.object;
    Control_1425ef680* newControl = other.control;
    if (newControl)
        _InterlockedIncrement(&newControl->refCount);
    Control_1425ef680* old = control;
    if (old && _InterlockedDecrement(&old->refCount) == 0)
        old->Dispose();
    object = newObject;
    control = newControl;
}
}   // namespace f4m_1425ef680

// @f4 0x1425ef6c0
// ??$_Resetw@PEAUHINSTANCE__@@@?$_Ptr_base@PEAUHINSTANCE__@@@std@@QEAAXPEAPEAUHINSTANCE__@@PEAV_Ref_count_base@1@@Z
namespace f4m_1425ef6d0 {
typedef void (*FUN_VTABLE_DTOR_1425ef6d0)(void*);

struct RefCounted_1425ef6d0 {
    void** vtable;
    uint32_t unk08;
    volatile long refCount;
};

struct Holder_1425ef6d0 {
    void* ptr;
    RefCounted_1425ef6d0* ref;
};

extern "C" void std_Ptr_base_Resetw_2(Holder_1425ef6d0* self, void* ptr, RefCounted_1425ef6d0* ref)
{
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->refCount);
    }
    RefCounted_1425ef6d0* old = self->ref;
    if (old != nullptr) {
        if (_InterlockedDecrement(&old->refCount) == 0) {
            FUN_VTABLE_DTOR_1425ef6d0 dtor =
                reinterpret_cast<FUN_VTABLE_DTOR_1425ef6d0>(old->vtable[1]);
            dtor(old);
        }
    }
    self->ref = ref;
    self->ptr = ptr;
}
}   // namespace f4m_1425ef6d0

// @f4 0x1425ef7b0
// ??$_Ucopy@PEAH@?$vector@HV?$StdAllocator@H@_impl@bnet@@@std@@IEAAPEAHPEAH00@Z
namespace f4m_1425ef7c0 {
// The result block the callee fills in; this caller does not read it.
struct Resultef7c0
{
	void* m_first;   // 00
	void* m_second;  // 08
};

// An empty tag passed by value.
struct Tagef7c0
{
};

int std_Uninit_copy(void* a_first, void* a_second, void* a_third, Resultef7c0* a_result, Tagef7c0 a_tag);

// Drops its first argument and calls std_Uninit_copy with the other three, a local result block and a tag.
int std_vector_Ucopy(void* a_context, void* a_first, void* a_second, void* a_third)
{
	Resultef7c0 result;
	return std_Uninit_copy(a_first, a_second, a_third, &result, Tagef7c0());
}
}   // namespace f4m_1425ef7c0

// @f4 0x1425ef7e0
// ??$_Ucopy@PEA_K@?$vector@_KV?$StdAllocator@_K@_impl@bnet@@@std@@IEAAPEA_KPEA_K00@Z
namespace f4m_1425ef7f0 {
// The result block the callee fills in; this caller does not read it.
struct Resultef7f0
{
	void* m_first;   // 00
	void* m_second;  // 08
};

// An empty tag passed by value.
struct Tagef7f0
{
};

int std_Uninit_copy_2(void* a_first, void* a_second, void* a_third, Resultef7f0* a_result, Tagef7f0 a_tag);

// Drops its first argument and calls std_Uninit_copy_2 with the other three, a local result block and a tag.
int std_vector_Ucopy_2(void* a_context, void* a_first, void* a_second, void* a_third)
{
	Resultef7f0 result;
	return std_Uninit_copy_2(a_first, a_second, a_third, &result, Tagef7f0());
}
}   // namespace f4m_1425ef7f0

// @f4 0x1425ef810
// ??$_Umove@PEAPEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@@?$vector@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@V?$StdAllocator@PEAV?$OneToManyObserver@VConfigurat
namespace f4m_1425ef820 {
struct NonscalarPtrIteratorTag {};
struct WrappedAllocator {};

void* std_Uninit_move(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

// A std::vector instantiation (element type not recoverable from the copy).
class Vector_1425ef820
{
public:
    void* Ucopy(void* first, void* last, void* dest);
};

// src: reasoned name (std::vector::_Ucopy: uninitialized copy of [first, last) to dest with the vector's allocator)
void* Vector_1425ef820::Ucopy(void* first, void* last, void* dest)
{
    WrappedAllocator allocator;
    return std_Uninit_move(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_1425ef820

// @f4 0x1425ef840
// ??$_Umove@PEAV?$UniquePtr@VBaseCallback@bnet@@@bnet@@@?$vector@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@V?$StdAllocator@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@@_impl@2@@std@@IEAAPEAV?$UniquePtr@VBaseC
namespace f4m_1425ef850 {
struct Tag
{
};
void std_Uninit_move_2(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_2(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1425ef850

// @f4 0x1425ef880
// ??$_Umove@PEAVBNetErrorResult@bnet@@@?$vector@VBNetErrorResult@bnet@@V?$StdAllocator@VBNetErrorResult@bnet@@@_impl@2@@std@@IEAAPEAVBNetErrorResult@bnet@@PEAV23@00@Z
namespace f4m_1425ef890 {
struct Tag
{
};
void std_Uninit_move_3(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_2(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_3(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1425ef890

// @f4 0x1425ef8c0
// ??$_Umove@PEA_K@?$vector@_KV?$StdAllocator@_K@_impl@bnet@@@std@@IEAAPEA_KPEA_K00@Z
namespace f4m_1425ef8d0 {
struct NonscalarPtrIteratorTag {};
struct WrappedAllocator {};

void* std_Uninit_move_4(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

// A std::vector instantiation (element type not recoverable from the copy).
class Vector_1425ef8d0
{
public:
    void* Ucopy(void* first, void* last, void* dest);
};

// src: reasoned name (std::vector::_Ucopy: uninitialized copy of [first, last) to dest with the vector's allocator)
void* Vector_1425ef8d0::Ucopy(void* first, void* last, void* dest)
{
    WrappedAllocator allocator;
    return std_Uninit_move_4(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_1425ef8d0

// @f4 0x1425ef920
// ??$_Uninit_copy@PEAHPEAHV?$StdAllocator@H@_impl@bnet@@@std@@YAPEAHPEAH00AEAU?$_Wrap_alloc@V?$StdAllocator@H@_impl@bnet@@@0@U_Nonscalar_ptr_iterator_tag@0@@Z
namespace f4m_1425ef930 {
unsigned int* std_Uninit_copy(const unsigned int* first, const unsigned int* last, unsigned int* dest)
{
    unsigned int* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
            ::new ((void*)dest) unsigned int(*first);
    }
    catch (...)
    {
        throw;
    }
    return dest;
}
}   // namespace f4m_1425ef930

// @f4 0x1425ef960
// ??$_Uninit_copy@PEAHPEAHV?$StdAllocator@H@_impl@bnet@@@std@@YAPEAHPEAH00AEAU?$_Wrap_alloc@V?$StdAllocator@H@_impl@bnet@@@0@U_Scalar_ptr_iterator_tag@0@@Z
namespace f4m_1425ef970 {
struct Tag
{
};
void std_Uninit_copy(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninit_copy_3(void* apA, void* apB, void* apC, void* apD)
{
	std_Uninit_copy(apA, apB, apC, apD, Tag());
}
}   // namespace f4m_1425ef970

// @f4 0x1425ef980
// ??$_Uninit_copy@PEA_KPEA_KV?$StdAllocator@_K@_impl@bnet@@@std@@YAPEA_KPEA_K00AEAU?$_Wrap_alloc@V?$StdAllocator@_K@_impl@bnet@@@0@U_Nonscalar_ptr_iterator_tag@0@@Z
namespace f4m_1425ef990 {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* std_Uninit_copy_2(const uint64_t* begin, const uint64_t* end, uint64_t* output)
{
    try {
        if (begin != end) {
            do {
                if (output != nullptr) {
                    *output = *begin;
                }
                output++;
                begin++;
            } while (begin != end);
        }
    } catch (...) {
        throw;
    }
    return output;
}
}   // namespace f4m_1425ef990

// @f4 0x1425ef9c0
// ??$_Uninit_copy@PEA_KPEA_KV?$StdAllocator@_K@_impl@bnet@@@std@@YAPEA_KPEA_K00AEAU?$_Wrap_alloc@V?$StdAllocator@_K@_impl@bnet@@@0@U_Scalar_ptr_iterator_tag@0@@Z
namespace f4m_1425ef9d0 {
struct Tag
{
};
void std_Uninit_copy_2(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninit_copy_4(void* apA, void* apB, void* apC, void* apD)
{
	std_Uninit_copy_2(apA, apB, apC, apD, Tag());
}
}   // namespace f4m_1425ef9d0

// @f4 0x1425ef9e0
// ??$_Uninit_move@PEAPEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@PEAPEAV123@V?$StdAllocator@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@@23@PEAV123@@std@@YAPEAPEAV?
namespace f4m_1425ef9f0 {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* std_Uninit_move(const uint64_t* begin, const uint64_t* end, uint64_t* output)
{
    try {
        if (begin != end) {
            do {
                if (output != nullptr) {
                    *output = *begin;
                }
                output++;
                begin++;
            } while (begin != end);
        }
    } catch (...) {
        throw;
    }
    return output;
}
}   // namespace f4m_1425ef9f0

// @f4 0x1425efa20
// ??$_Uninit_move@PEAPEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@PEAPEAV123@V?$StdAllocator@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@@23@PEAV123@@std@@YAPEAPEAV?
namespace f4m_1425efa30 {
struct NonscalarPtrIteratorTag {};

void* std_Uninit_move(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_1425efa30(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_1425efa30

// @f4 0x1425efa40
// ??$_Uninit_move@PEAV?$UniquePtr@VBaseCallback@bnet@@@bnet@@PEAV12@V?$StdAllocator@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@@_impl@2@V12@@std@@YAPEAV?$UniquePtr@VBaseCallback@bnet@@@bnet@@PEAV12@00AEAU?
namespace f4m_1425efa50 {
struct MoveElement_1425efa50 {
    void* value;
    void (*release)(void*);
};

MoveElement_1425efa50* std_Uninit_move_2(MoveElement_1425efa50* first, MoveElement_1425efa50* last, MoveElement_1425efa50* dest)
{
    MoveElement_1425efa50* constructed = dest;
    try {
        while (first != last) {
            if (dest != nullptr) {
                dest->value = first->value;
                dest->release = first->release;
                first->value = nullptr;
                first->release = nullptr;
            }
            ++dest;
            ++first;
        }
    } catch (...) {
        for (MoveElement_1425efa50* item = constructed; item != dest; ++item) {
            if (item != nullptr) {
                if (item->release != nullptr)
                    item->release(item->value);
                item->value = nullptr;
            }
        }
        throw;
    }
    return dest;
}
}   // namespace f4m_1425efa50

// @f4 0x1425efaa0
// ??$_Uninit_move@PEAVBNetErrorResult@bnet@@PEAV12@V?$StdAllocator@VBNetErrorResult@bnet@@@_impl@2@V12@@std@@YAPEAVBNetErrorResult@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@VBNetErrorResult@bnet@
namespace f4m_1425efab0 {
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
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

namespace _detail {

// FixedString<char,256,0,0>: inline-buffer-only variant (layout as in work/0x1425ef2e0 / 0x142579b60).
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(FixedString&& that) : m_length(0)
    {
        m_buffer[0] = 0;
        Append(that.m_buffer, that.m_length);
        that.m_length = 0;
        that.m_buffer[0] = 0;
    }

private:
    void Append(const C* ptr, size_t len);

    uint64_t m_unknown00;   // 0x00 (not touched here)
    size_t m_length;        // 0x08
    C m_buffer[N];          // 0x10
};

}
}
}

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > Str_1425efab0;

struct Elem_1425efab0
{
    Elem_1425efab0(Elem_1425efab0&& that) : key(that.key), str(std::move(that.str)) {}

    uint64_t key;           // 0x00
    Str_1425efab0 str;      // 0x08
};

typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<Elem_1425efab0> > Alloc_1425efab0;

// std::_Uninit_move<Elem*, Elem*, StdAllocator<Elem>, Elem>(..., _Nonscalar_ptr_iterator_tag):
// verbatim VS2012 <xmemory> body.
Elem_1425efab0* std_Uninit_move_3(Elem_1425efab0* _First, Elem_1425efab0* _Last, Elem_1425efab0* _Dest, Alloc_1425efab0& _Al)
{
    Elem_1425efab0* _Next = _Dest;

    try
    {
        for (; _First != _Last; ++_Dest, ++_First)
            _Al.construct(_Dest, (Elem_1425efab0&&)*_First);
    }
    catch (...)
    {
        for (; _Next != _Dest; ++_Next)
            _Al.destroy(_Next);
        throw;
    }
    return _Dest;
}
}   // namespace f4m_1425efab0

// @f4 0x1425efb40
// ??$_Uninit_move@PEA_KPEA_KV?$StdAllocator@_K@_impl@bnet@@_K@std@@YAPEA_KPEA_K00AEAU?$_Wrap_alloc@V?$StdAllocator@_K@_impl@bnet@@@0@0U_Nonscalar_ptr_iterator_tag@0@@Z
namespace f4m_1425efb50 {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* std_Uninit_move_4(const uint64_t* begin, const uint64_t* end, uint64_t* output)
{
    try {
        if (begin != end) {
            do {
                if (output != nullptr) {
                    *output = *begin;
                }
                output++;
                begin++;
            } while (begin != end);
        }
    } catch (...) {
        throw;
    }
    return output;
}
}   // namespace f4m_1425efb50

// @f4 0x1425efb80
// ??$_Uninit_move@PEA_KPEA_KV?$StdAllocator@_K@_impl@bnet@@_K@std@@YAPEA_KPEA_K00AEAU?$_Wrap_alloc@V?$StdAllocator@_K@_impl@bnet@@@0@0U_Scalar_ptr_iterator_tag@0@@Z
namespace f4m_1425efb90 {
struct Entry;
struct EntryAllocator;
struct ElementwiseCopy {};

Entry** std_Uninit_move_4(Entry* const* first, Entry* const* last, Entry** destination,
                      EntryAllocator& allocator, Entry** iteratorTag, ElementwiseCopy category);

Entry** std_Uninit_move_5(Entry* const* first, Entry* const* last, Entry** destination,
                      EntryAllocator& allocator)
{
    return std_Uninit_move_4(first, last, destination, allocator, 0, ElementwiseCopy());
}
}   // namespace f4m_1425efb90

// @f4 0x1425efba0
// ??$_Uninitialized_copy@PEAHPEAHU?$_Wrap_alloc@V?$StdAllocator@H@_impl@bnet@@@std@@@std@@YAPEAHPEAH00AEAU?$_Wrap_alloc@V?$StdAllocator@H@_impl@bnet@@@0@@Z
namespace f4m_1425efbb0 {
struct Tag
{
};
void std_Uninit_copy(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy(void* apA, void* apB, void* apC, void* apD)
{
	std_Uninit_copy(apA, apB, apC, apD, Tag());
}
}   // namespace f4m_1425efbb0

// @f4 0x1425efbc0
// ??$_Uninitialized_copy@PEA_KPEA_KU?$_Wrap_alloc@V?$StdAllocator@_K@_impl@bnet@@@std@@@std@@YAPEA_KPEA_K00AEAU?$_Wrap_alloc@V?$StdAllocator@_K@_impl@bnet@@@0@@Z
namespace f4m_1425efbd0 {
struct Tag
{
};
void std_Uninit_copy_2(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_2(void* apA, void* apB, void* apC, void* apD)
{
	std_Uninit_copy_2(apA, apB, apC, apD, Tag());
}
}   // namespace f4m_1425efbd0

// @f4 0x1425efbe0
// ??$_Uninitialized_move@PEAPEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@PEAPEAV123@U?$_Wrap_alloc@V?$StdAllocator@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@@_impl
namespace f4m_1425efbf0 {
struct NonscalarPtrIteratorTag {};

void* std_Uninit_move(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_1425efbf0(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_1425efbf0

// @f4 0x1425efc00
// ??$_Uninitialized_move@PEAV?$UniquePtr@VBaseCallback@bnet@@@bnet@@PEAV12@U?$_Wrap_alloc@V?$StdAllocator@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@@_impl@bnet@@@std@@@std@@YAPEAV?$UniquePtr@VBaseCallback
namespace f4m_1425efc10 {
// std_Uninitialized_move: passes its four arguments on to std_Uninit_move_2 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1425efc10 {
};

void std_Uninit_move_2(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1425efc10 a_tag);

void std_Uninitialized_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1425efc10 tag;
    std_Uninit_move_2(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1425efc10

// @f4 0x1425efc20
// ??$_Uninitialized_move@PEAVBNetErrorResult@bnet@@PEAV12@U?$_Wrap_alloc@V?$StdAllocator@VBNetErrorResult@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVBNetErrorResult@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllo
namespace f4m_1425efc30 {
// std_Uninitialized_move_2: passes its four arguments on to std_Uninit_move_3 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1425efc30 {
};

void std_Uninit_move_3(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1425efc30 a_tag);

void std_Uninitialized_move_2(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1425efc30 tag;
    std_Uninit_move_3(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1425efc30

// @f4 0x1425efc40
// ??$_Uninitialized_move@PEA_KPEA_KU?$_Wrap_alloc@V?$StdAllocator@_K@_impl@bnet@@@std@@@std@@YAPEA_KPEA_K00AEAU?$_Wrap_alloc@V?$StdAllocator@_K@_impl@bnet@@@0@@Z
namespace f4m_1425efc50 {
struct NonscalarPtrIteratorTag {};

void* std_Uninit_move_4(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_1425efc50(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move_4(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_1425efc50

// @f4 0x1425efdb0
// ??$construct@VBNetErrorResult@bnet@@AEAV12@@?$_Wrap_alloc@V?$StdAllocator@VBNetErrorResult@bnet@@@_impl@bnet@@@std@@QEAAXPEAVBNetErrorResult@bnet@@AEAV23@@Z
namespace f4m_1425efdc0 {
void detail_FixedString_Append(void* self, const char* text, size_t count);

struct FixedString256_1425efdc0 {
    unsigned __int64 m_head;
    unsigned __int64 m_length;
    char m_buffer[256];

    FixedString256_1425efdc0(const FixedString256_1425efdc0& other) : m_length(0) {
        m_buffer[0] = 0;
        detail_FixedString_Append(this, other.m_buffer, other.m_length);
    }
};

struct NamedValue_1425efdc0 {
    unsigned __int64 m_id;
    FixedString256_1425efdc0 m_name;
};

void std_Wrap_alloc_construct(void*, NamedValue_1425efdc0* dest, const NamedValue_1425efdc0* src) {
    ::new (static_cast<void*>(dest)) NamedValue_1425efdc0(*src);
}
}   // namespace f4m_1425efdc0

// @f4 0x1425efe00
// ??$construct@VBNetErrorResult@bnet@@AEAV12@@?$allocator_traits@V?$StdAllocator@VBNetErrorResult@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VBNetErrorResult@bnet@@@_impl@bnet@@PEAVBNetErrorResult@4
namespace f4m_1425efe10 {
namespace bnet { namespace _impl {
template <class T> class StdAllocator { };
namespace _detail {
template <class C, int N, int A, int B, class Al>
class FixedString
{
public:
    FixedString(const FixedString& other) : len(0)
    {
        buf[0] = 0;
        Append(other.buf, other.len);
    }
private:
    void Append(const char* p, unsigned long long n);
    unsigned long long unk00;
    unsigned long long len;
    char buf[N];
};
}
}}

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > FS;

struct W
{
    unsigned long long first;
    FS fs;
    W(const W& o) : first(o.first), fs(o.fs) {}
};

void std_allocator_traits_construct(void* a, W* dest, const W* src)
{
    new (dest) W(*src);
}
}   // namespace f4m_1425efe10

// @f4 0x1425efe50
// ??$construct@VBNetErrorResult@bnet@@AEBV12@@?$_Wrap_alloc@V?$StdAllocator@VBNetErrorResult@bnet@@@_impl@bnet@@@std@@QEAAXPEAVBNetErrorResult@bnet@@AEBV23@@Z
namespace f4m_1425efe60 {
struct Str_1425efe60 {
    Str_1425efe60(const Str_1425efe60& other);
    void* unknown00;
    size_t length;      // 0x08
    char buffer[1];     // 0x10
};

void detail_FixedString_Append(Str_1425efe60* dest, const char* source, size_t length);

Str_1425efe60::Str_1425efe60(const Str_1425efe60& other)
{
    length = 0;
    buffer[0] = 0;
    detail_FixedString_Append(this, other.buffer, other.length);
}

struct Pair_1425efe60 {
    Pair_1425efe60(const Pair_1425efe60& other) : key(other.key), str(other.str) {}
    uint64_t key;
    Str_1425efe60 str;
};

struct Alloc_1425efe60 {
    void std_Wrap_alloc_construct_2(Pair_1425efe60* p, const Pair_1425efe60& v);
};

void Alloc_1425efe60::std_Wrap_alloc_construct_2(Pair_1425efe60* p, const Pair_1425efe60& v)
{
    ::new((void*)p) Pair_1425efe60(v);
}
}   // namespace f4m_1425efe60

// @f4 0x1425efea0
// ??$construct@VBNetErrorResult@bnet@@AEBV12@@?$allocator_traits@V?$StdAllocator@VBNetErrorResult@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VBNetErrorResult@bnet@@@_impl@bnet@@PEAVBNetErrorResult@4
namespace f4m_1425efeb0 {
namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const FixedString& other);

private:
    void Append(const C* text, size_t count);

public:
    void* pad0;
    size_t length;
    C buffer[N];
};

}
}
}

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > String_1425efeb0;

struct Entry_1425efeb0
{
    Entry_1425efeb0(const Entry_1425efeb0& other) : key(other.key), text(other.text) {}
    uint64_t key;
    String_1425efeb0 text;
};

template <class C, int N, int A, int B, class Alloc>
bnet::_impl::_detail::FixedString<C, N, A, B, Alloc>::FixedString(const FixedString& other)
{
    length = 0;
    buffer[0] = 0;
    Append(other.buffer, other.length);
}

void std_allocator_traits_construct_2(void* allocator, Entry_1425efeb0* where, const Entry_1425efeb0& src)
{
    ::new (where) Entry_1425efeb0(src);
}
}   // namespace f4m_1425efeb0

// @f4 0x1425effa0
// ??$destroy@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@@?$_Wrap_alloc@V?$StdAllocator@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@@_impl@bnet@@@std@@QEAAXPEAV?$UniquePtr@VBaseCallback@bnet@@@bnet@@@Z
namespace f4m_1425effb0 {
// A held resource and the routine that releases it.
struct ReleasableResource
{
	void* m_data;
	void (*m_release)(void* a_data);
};

struct ResourceOwner
{
	void std_Wrap_alloc_destroy(ReleasableResource* a_resource);
};

// Releases the resource through its own routine, when it has one, and clears it.
void ResourceOwner::std_Wrap_alloc_destroy(ReleasableResource* a_resource)
{
	if (a_resource)
	{
		if (a_resource->m_release)
			a_resource->m_release(a_resource->m_data);
		a_resource->m_data = 0;
	}
}
}   // namespace f4m_1425effb0

// @f4 0x1425effd0
// ??$destroy@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@@?$allocator_traits@V?$StdAllocator@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@V?$UniquePtr@VBaseCallback@bnet@
namespace f4m_1425effe0 {
struct CleanupObject
{
    void* pointer;
    void (*release)(void*);
};

void std_allocator_traits_destroy(void* context, CleanupObject* object)
{
    if (object == NULL)
        return;
    void (*release)(void*) = object->release;
    if (release != NULL)
        release(object->pointer);
    object->pointer = NULL;
}
}   // namespace f4m_1425effe0

// @f4 0x1425f02e0
// ??$make_checked_array_iterator@PEAVBNetErrorResult@bnet@@@stdext@@YA?AV?$checked_array_iterator@PEAVBNetErrorResult@bnet@@@0@PEAVBNetErrorResult@bnet@@_K1@Z
namespace f4m_1425f02f0 {
struct Triplet_1425f02f0 {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

Triplet_1425f02f0* stdext_make_checked_array_iterator(Triplet_1425f02f0* result, uint64_t first, uint64_t second, uint64_t third)
{
    result->first = first;
    result->second = second;
    result->third = third;

    if (third > second)
        _invalid_parameter_noinfo_noreturn();

    return result;
}
}   // namespace f4m_1425f02f0

// @f4 0x1425f03d0
// ??$move@PEAVBNetErrorResult@bnet@@V?$checked_array_iterator@PEAVBNetErrorResult@bnet@@@stdext@@@std@@YA?AV?$checked_array_iterator@PEAVBNetErrorResult@bnet@@@stdext@@PEAVBNetErrorResult@bnet@@0V12@@Z
namespace f4m_1425f03e0 {
struct Elem
{
    uint8_t pad[0x118];
};

struct _Range_checked_iterator_tag
{
};

struct CIter
{
    Elem* _Myarray;
    uint64_t _Mysize;
    uint64_t _Myindex;
};

extern "C" Elem* std_Move(Elem* first, Elem* last, Elem* dest, _Range_checked_iterator_tag tag);

static inline Elem* _Unchecked(CIter it)
{
    return it._Myarray + it._Myindex;
}

static inline CIter& _Rechecked(CIter& it, Elem* ptr)
{
    it._Myindex = (uint64_t)(ptr - it._Myarray);
    return it;
}

CIter std_move(Elem* first, Elem* last, CIter dest)
{
    _Range_checked_iterator_tag tag;
    return _Rechecked(dest, std_Move(first, last, _Unchecked(dest), tag));
}
}   // namespace f4m_1425f03e0

// @f4 0x1425f0580
// ??0?$Array@VNetworkLoop@bnet@@VNetworkLoopArrayAllocator@Network@2@@_impl@bnet@@QEAA@_KAEBVNetworkLoopArrayAllocator@Network@2@@Z
namespace f4m_1425f0590 {
class Base_FUN_142643d80
{
public:
    Base_FUN_142643d80(const Base_FUN_142643d80& other);
    ~Base_FUN_142643d80();
    char pad[0xd028];
};

struct Header_1425f0590 : Base_FUN_142643d80
{
    uint32_t a;         // 0xd028
    uint32_t b;         // 0xd02c
    uint64_t c;         // 0xd030
    uint64_t d;         // 0xd038
    uint64_t e;         // 0xd040
};

class Object_1425f0590 : public Header_1425f0590
{
public:
    Object_1425f0590(void* owner, const Object_1425f0590& other);

    void* owner;        // 0xd048
    void* handle;       // 0xd050
};

void* Network_NetworkLoopArrayAllocator_NewArray(Object_1425f0590* self, void* owner);

Object_1425f0590::Object_1425f0590(void* o, const Object_1425f0590& other)
    : Header_1425f0590(other), owner(o)
{
    handle = Network_NetworkLoopArrayAllocator_NewArray(this, o);
}
}   // namespace f4m_1425f0590

// @f4 0x1425f0620
// ??0?$Array@VThread@bnet@@VThreadAllocator@ThreadContainer@Network@2@@_impl@bnet@@QEAA@_KAEBVThreadAllocator@ThreadContainer@Network@2@@Z
namespace f4m_1425f0630 {
extern void* ThreadContainer_ThreadAllocator_NewArray(void*,void*);
extern "C" void ThreadContainer_ThreadOptions_ctor(void*,const void*);
struct MemberStore {  unsigned __int64 field00; unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; ~MemberStore(); };
struct EntryBase { unsigned __int64 field00,field08; MemberStore member; unsigned __int64 field80;
    EntryBase(const EntryBase& other) : field00(other.field00), field08(other.field08)
    {
        ThreadContainer_ThreadOptions_ctor(&member, &other.member);
        field80 = other.field80;
    }
    ~EntryBase();
};
class impl_Array_ctor : public EntryBase { public: void* owner; void* field90;
    impl_Array_ctor(void* owner, const impl_Array_ctor& other);
};
impl_Array_ctor::impl_Array_ctor(void* sourceOwner, const impl_Array_ctor& other) : EntryBase(other), owner(sourceOwner)
{
    field90 = ThreadContainer_ThreadAllocator_NewArray(this, sourceOwner);
}
}   // namespace f4m_1425f0630

// @f4 0x1425f0890
// ??0?$ConfigurationVariable@H@bnet@@QEAA@PEBDH@Z
namespace f4m_1425f08a0 {
// src: RTTI ConfigurationVariable<int> (vtable ??_7?$ConfigurationVariable@H@bnet@@6B@) and the assert text of ConfigurationVariable.h

// Stand-in declarations for the types this function needs; include/ does not define them yet.

extern "C" __declspec(dllimport) void __cdecl _wassert(const wchar_t* apMessage, const wchar_t* apFile, unsigned auiLine);

namespace bnet
{
// The shared count an entry hands to the observers that watch it.
struct SharedCount
{
    void* pVtbl;
    long iCount;   // 0x08
};

class ConfigurationEntry;

namespace _impl
{
template <class Subject>
class OneToManyObserver
{
public:
    explicit OneToManyObserver(Subject* apSubject);
    virtual ~OneToManyObserver();

    Subject* pSubject;       // 0x08
    SharedCount* pCount;     // 0x10
};
}

class ConfigurationEntry
{
public:
    virtual ~ConfigurationEntry();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual int GetIntValue(bool& arSuccess);   // 0x38

    unsigned char pad08[0x70];
    SharedCount* pCount;     // 0x78
};

void impl_OneToManyObservable_AddObserver(ConfigurationEntry* apEntry, _impl::OneToManyObserver<ConfigurationEntry>* apObserver);

class Configuration
{
public:
    static Configuration* bnet_Configuration_GetInstance();
    ConfigurationEntry* FindEntry(const char* apName);
    ConfigurationEntry* GetEntry(const char* apName, int aiDefault, _impl::OneToManyObserver<ConfigurationEntry>* apObserver);

    unsigned char pad00[0x168];
    unsigned char kEntries;  // 0x168
};

ConfigurationEntry* bnet_ConfigurationEntryPool_New(void* apEntries, const char* apName, int aiDefault);
void bnet_Configuration_Insert(Configuration* apConfiguration, ConfigurationEntry* apEntry);

// The entry of a name; made with the default value when the configuration has none.
inline ConfigurationEntry* Configuration::GetEntry(const char* apName, int aiDefault, _impl::OneToManyObserver<ConfigurationEntry>* apObserver)
{
    ConfigurationEntry* pEntry = FindEntry(apName);
    if (!pEntry)
    {
        pEntry = bnet_ConfigurationEntryPool_New(&kEntries, apName, aiDefault);
        impl_OneToManyObservable_AddObserver(pEntry, apObserver);
        bnet_Configuration_Insert(this, pEntry);
    }
    return pEntry;
}

namespace _impl
{
template <class Subject>
inline OneToManyObserver<Subject>::OneToManyObserver(Subject* apSubject) : pSubject(apSubject), pCount(apSubject->pCount)
{
    impl_OneToManyObservable_AddObserver(pSubject, this);
    _InterlockedExchangeAdd(&pCount->iCount, 1);
}
}

template <class T>
class ConfigurationVariable : public _impl::OneToManyObserver<ConfigurationEntry>
{
public:
    ConfigurationVariable(const char* apName, T aDefault);
    virtual ~ConfigurationVariable();

    const char* pName;   // 0x18
    T value;             // 0x20
};

template <>
ConfigurationVariable<int>::ConfigurationVariable(const char* apName, int aDefault)
    : _impl::OneToManyObserver<ConfigurationEntry>(Configuration::bnet_Configuration_GetInstance()->GetEntry(apName, aDefault, this)), pName(apName)
{
    bool success;
    value = Configuration::bnet_Configuration_GetInstance()->GetEntry(apName, aDefault, this)->GetIntValue(success);
    if (!(success && "type conversion not supported"))
        _wassert(L"success && \"type conversion not supported\"",
                 L"c:\\projects\\tools\\bethesdanet\\current\\bnet-sdk-cpp\\src\\network\\../configuration/ConfigurationVariable.h", 26);
}
}
}   // namespace f4m_1425f08a0

// @f4 0x1425f09d0
// ??0?$FixedString@$0BAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_1425f09e0 {
struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
};

void detail_FixedString_Append(Object* object, uint8_t* data, uint64_t value);

Object* impl_FixedString_ctor(Object* object, Object* source)
{
    object->unknown008 = 0;
    object->unknown010 = 0;
    detail_FixedString_Append(object, &source->unknown010, source->unknown008);
    return object;
}
}   // namespace f4m_1425f09e0

// @f4 0x1425f0a00
// ??0?$FixedString@$0BAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_1425f0a10 {
struct impl_FixedString_ctor_2;
void detail_FixedString_Append_2(impl_FixedString_ctor_2* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct impl_FixedString_ctor_2
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	impl_FixedString_ctor_2();
};

impl_FixedString_ctor_2::impl_FixedString_ctor_2() :
	bFlag(false)
{
	detail_FixedString_Append_2(this);
}
}   // namespace f4m_1425f0a10

// @f4 0x1425f0a30
// ??0?$FixedString@$0BAB@$0A@$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_1425f0a40 {
struct impl_FixedString_ctor_3;
void detail_FixedString_Append_3(impl_FixedString_ctor_3* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct impl_FixedString_ctor_3
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	impl_FixedString_ctor_3();
};

impl_FixedString_ctor_3::impl_FixedString_ctor_3() :
	bFlag(false)
{
	detail_FixedString_Append_3(this);
}
}   // namespace f4m_1425f0a40

// @f4 0x1425f0a60
// ??0?$FixedString@D$0BAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_1425f0a70 {
void detail_FixedString_Append(void*, void*, void*);

void* detail_FixedString_ctor(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    detail_FixedString_Append(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_1425f0a70

// @f4 0x1425f0a90
// ??0?$FixedString@D$0BAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_1425f0aa0 {
struct detail_FixedString_ctor_2;
void detail_FixedString_Append_2(detail_FixedString_ctor_2* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct detail_FixedString_ctor_2
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	detail_FixedString_ctor_2();
};

detail_FixedString_ctor_2::detail_FixedString_ctor_2() :
	bFlag(false)
{
	detail_FixedString_Append_2(this);
}
}   // namespace f4m_1425f0aa0

// @f4 0x1425f0ac0
// ??0?$FixedString@D$0BAB@$0A@$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_1425f0ad0 {
struct detail_FixedString_ctor_3;
void detail_FixedString_Append_3(detail_FixedString_ctor_3* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct detail_FixedString_ctor_3
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	detail_FixedString_ctor_3();
};

detail_FixedString_ctor_3::detail_FixedString_ctor_3() :
	bFlag(false)
{
	detail_FixedString_Append_3(this);
}
}   // namespace f4m_1425f0ad0

// @f4 0x1425f0af0
// ??0?$FixedVector@H$03$00V?$StdAllocator@H@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_1425f0b00 {
// src: PC_PDB_2019 0x1425f0b00
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1425f0b00 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1425f0b00(void* apFirst, void* apLast);
};

void impl_FixedVector_op_assign(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1425f0b00::FixedVectorImpl_1425f0b00(void* apFirst, void* apLast)
{
	m_p3 = 0;
	impl_FixedVector_op_assign(this, apFirst, apLast);
}
}   // namespace f4m_1425f0b00

// @f4 0x1425f0b70
// ??0?$FixedVector@_K$03$00V?$StdAllocator@_K@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_1425f0b80 {
// src: PC_PDB_2019 0x1425f0b80
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1425f0b80 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1425f0b80(void* apFirst, void* apLast);
};

void impl_FixedVector_op_assign_2(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1425f0b80::FixedVectorImpl_1425f0b80(void* apFirst, void* apLast)
{
	m_p3 = 0;
	impl_FixedVector_op_assign_2(this, apFirst, apLast);
}
}   // namespace f4m_1425f0b80

// @f4 0x1425f0c00
// ??0?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@IEAA@PEAVConfigurationEntry@2@@Z
namespace f4m_1425f0c10 {
struct ObserverCounter
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct ConfigurationEntry
{
    uint8_t unk00[0x78];
    ObserverCounter* counter;
};

struct OneToManyObserver
{
    const void* const* vtable;
    ConfigurationEntry* source;
    ObserverCounter* counter;
};

extern const void* const DAT_14304cae0[];

void impl_OneToManyObservable_AddObserver(ConfigurationEntry* source, OneToManyObserver* observer);

OneToManyObserver* impl_OneToManyObserver_ctor(OneToManyObserver* self, ConfigurationEntry* source)
{
    self->source = source;
    self->vtable = DAT_14304cae0;
    self->counter = source->counter;

    impl_OneToManyObservable_AddObserver(source, self);
    _InterlockedExchangeAdd(&self->counter->refCount, 1);
    return self;
}
}   // namespace f4m_1425f0c10

// @f4 0x1425f0cd0
// ??0?$ProducerConsumerQueue@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@QEAA@XZ
namespace f4m_1425f0ce0 {
// Constructs count elements of the given size in place, destroying the built ones if a constructor throws.
void eh_vector_constructor_iterator(void* apArray, size_t auiSize, int aiCount, void (*apConstructor)(void*), void (*apDestructor)(void*));

// Constructor and destructor of one 64-byte job slot.
void ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor(void* apSlot);
void ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor(void* apSlot);

// Vtable of bnet::ProducerConsumerQueue<bnet::UniquePtr<bnet::Job>, bnet::ta::ThreadSafe>.
extern const void* DAT_14304cb88[];

struct JobSlot {
    uint64_t unk00[8];
};

struct JobQueueBase {
    const void* const* vtable;

    JobQueueBase() {}
    ~JobQueueBase();
};

namespace bnet_ProducerConsumerQueue_ctor {

struct JobQueue : JobQueueBase {
    uint32_t uiCount;
    JobSlot Slots[2];

    JobQueue();
};

// Thread-safe job queue constructor: empty, with both slots constructed.
JobQueue::JobQueue()
{
    vtable = DAT_14304cb88;
    uiCount = 0;
    eh_vector_constructor_iterator(Slots, sizeof(JobSlot), 2, ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor, ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor);
}

}
}   // namespace f4m_1425f0ce0

// @f4 0x1425f0d30
// ??0?$ProducerConsumerQueue@V?$UniquePtr@VJob@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@QEAA@XZ
namespace f4m_1425f0d40 {
// Constructs count elements of the given size in place, destroying the built ones if a constructor throws.
void eh_vector_constructor_iterator(void* apArray, size_t auiSize, int aiCount, void (*apConstructor)(void*), void (*apDestructor)(void*));

// Constructor and destructor of one 64-byte job slot.
void ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor_2(void* apSlot);
void ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_2(void* apSlot);

// Vtable of bnet::ProducerConsumerQueue<bnet::UniquePtr<bnet::Job>, bnet::ta::ThreadSafe>.
extern const void* DAT_14304cbc0[];

struct JobSlot {
    uint64_t unk00[8];
};

struct JobQueueBase {
    const void* const* vtable;

    JobQueueBase() {}
    ~JobQueueBase();
};

namespace bnet_ProducerConsumerQueue_ctor_2 {

struct JobQueue : JobQueueBase {
    uint32_t uiCount;
    JobSlot Slots[2];

    JobQueue();
};

// Thread-safe job queue constructor: empty, with both slots constructed.
JobQueue::JobQueue()
{
    vtable = DAT_14304cbc0;
    uiCount = 0;
    eh_vector_constructor_iterator(Slots, sizeof(JobSlot), 2, ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor_2, ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_2);
}

}
}   // namespace f4m_1425f0d40

// @f4 0x1425f0d90
// ??0?$ScopedMutex@VMutex@_impl@bnet@@@_impl@bnet@@QEAA@PEAVMutex@12@@Z
namespace f4m_1425f0da0 {
extern "C" {
    void impl_Mutex_lock(void* param);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* impl_ScopedMutex_ctor(TargetObject* self, void* value) {
    self->unk_field_0 = value;
    if (value != nullptr) {
        impl_Mutex_lock(value);
    }
    return self;
}
}   // namespace f4m_1425f0da0
