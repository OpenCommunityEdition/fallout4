#include "f4_common.h"
#include <new>
#include <memory>
#include <utility>
#include <vector>
#include <stdexcept>
#include <stdarg.h>
#include <stdint.h>

// @f4 0x142692820
// ??$?RV?$FixedVector@VMessage@CMS@bnet@@$04$00V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@@_impl@bnet@@@ConvertArrayT@ConversionUtil@bnet@@QEBA_NPEBDP6A_NAEBVElementNode@2@AEAVMessage@CMS@2@AEAW4BNetEr
namespace f4m_142692830 {
struct Arg;
void ConversionUtil_ConvertArrayT_operator(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void ConversionUtil_ConvertArrayT_operator_2(Arg* a, Arg* b, Arg* c, Arg* d)
{
    ConversionUtil_ConvertArrayT_operator(a, b, c, d, false);
}
}   // namespace f4m_142692830

// @f4 0x1426929c0
// ??$Create@V?$FixedVector@VMessage@CMS@bnet@@$04$00V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@@_impl@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$FixedVector@VMessage@CMS@bnet@@$04$00V?$Std
namespace f4m_1426929d0 {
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
}   // namespace f4m_1426929d0

// @f4 0x142692a00
// ??$Delete@V?$FixedVector@VMessage@CMS@bnet@@$04$00V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@@_impl@bnet@@@Memory@_impl@bnet@@SAXPEAV?$FixedVector@VMessage@CMS@bnet@@$04$00V?$StdAllocator@VMessage@CM
namespace f4m_142692a10 {
extern void* DAT_1465a34c0;

void impl_FixedVector_dtor(void* apArg1);

void impl_Memory_Delete(void* apArg1)
{
    if (apArg1 != 0)
    {
        impl_FixedVector_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142692a10

// @f4 0x142692a30
// ??$Deleter@V?$FixedVector@VMessage@CMS@bnet@@$04$00V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@@_impl@bnet@@@Memory@_impl@bnet@@SAXPEAV?$FixedVector@VMessage@CMS@bnet@@$04$00V?$StdAllocator@VMessage@C
namespace f4m_142692a40 {
extern void* DAT_1465a34c0;

void impl_FixedVector_dtor(void* apArg1);

void impl_Memory_Deleter(void* apArg1)
{
    if (apArg1 != 0)
    {
        impl_FixedVector_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142692a40

// @f4 0x142692a60
// ??$GetElementNodeArray@V?$FixedVector@PEBVElementNode@bnet@@$04$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@@ElementNode@bnet@@QEBA?AW4ErrorCode@01@PEBDAEAV?$FixedVector@PEBVElementN
namespace f4m_142692a70 {
extern void std_vector_Reallocate(void* self, size_t newCap);
extern void std_vector_Reserve(void* self, size_t count);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

    template <class T, class Alloc>
    class vector {
    public:
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;

        void clear() {
            if (_Myfirst != _Mylast) {
                _Mylast = _Myfirst;
            }
        }
        bool empty() const { return _Myfirst == _Mylast; }
        size_t size() const { return static_cast<size_t>(_Mylast - _Myfirst); }
        size_t capacity() const { return static_cast<size_t>(_Myend - _Myfirst); }

        void reserve(size_t count) {
            if (capacity() < count) {
                if (count > static_cast<size_t>(0x1fffffffffffffffULL)) {
                    _Xlength_error("vector<T> too long");
                }
                std_vector_Reallocate(this, count);
            }
        }

        void push_back(const T& val) {
            if (&val < _Mylast && _Myfirst <= &val) {
                size_t idx = static_cast<size_t>(&val - _Myfirst);
                if (_Mylast == _Myend) {
                    std_vector_Reserve(this, 1);
                }
                new (_Mylast) T(_Myfirst[idx]);
                ++_Mylast;
            } else {
                if (_Mylast == _Myend) {
                    std_vector_Reserve(this, 1);
                }
                new (_Mylast) T(val);
                ++_Mylast;
            }
        }
    };
}

namespace bnet {
    class ElementNode;
    template <class T> class CustomArrayAllocator { void* unk00; };
}

extern int bnet_ElementNode_GetNodeReference(const bnet::ElementNode* self, const char* path, const bnet::ElementNode** outNode, int expectedType);
extern void impl_FixedVector_CopyStaticToDynamic(void* self, size_t newCap);

namespace bnet {
    namespace _impl {
        template <class T> class StdAllocator {};

        template <class T, class Alloc>
        class Array {
        public:
            Alloc m_alloc;
            size_t m_size;
            T* m_data;

            size_t Size() const { return m_size; }
            const T* Begin() const { return m_data; }
            const T* End() const { return m_data + m_size; }
        };

        template <class T, size_t N, bool B, class Alloc>
        class FixedVector {
        public:
            std::vector<T, Alloc> m_vec;
            size_t m_size;
            T m_inlineBuf[N];

            void Clear() {
                m_vec.clear();
                m_size = 0;
            }

            size_t Capacity() const {
                return !m_vec.empty() ? m_vec.capacity() : N;
            }

            void Reserve(size_t count) {
                if (count > Capacity()) {
                    m_vec.reserve(count);
                }
            }

            void PushBack(const T& val);
        };

        template <>
        inline void FixedVector<const ElementNode*, 5, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 5) {
                    impl_FixedVector_CopyStaticToDynamic(this, newSize);
                    m_vec.push_back(val);
                    m_size = m_vec.size();
                } else {
                    new (&m_inlineBuf[newSize - 1]) (const ElementNode*)(val);
                    ++m_size;
                }
            }
        }
    }

    class ElementNode {
    public:
        enum ErrorCode {
            kOk = 0
        };

        uint8_t unk00[0x28];
        _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> > m_children;
        uint8_t unk40[0x08];

        const _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> >& GetChildren() const {
            return m_children;
        }

        template <class VecT>
        ErrorCode GetElementNodeArray(const char* path, VecT& out) const;
    };

    // src: PDB 1.10.155
    template <>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 5, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 5, true, _impl::StdAllocator<const ElementNode*> >& out) const {
        out.Clear();
        const ElementNode* arrNode;
        ErrorCode err = static_cast<ErrorCode>(bnet_ElementNode_GetNodeReference(this, path, &arrNode, 2));
        if (err == kOk) {
            const ElementNode* it = arrNode->GetChildren().Begin();
            out.Reserve(arrNode->GetChildren().Size());
            for (; it != arrNode->GetChildren().End(); ++it) {
                out.PushBack(it);
            }
        }
        return err;
    }
}
}   // namespace f4m_142692a70

// @f4 0x142692c30
// ??$New@V?$FixedVector@VMessage@CMS@bnet@@$04$00V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@@_impl@bnet@@@Memory@_impl@bnet@@SAPEAV?$FixedVector@VMessage@CMS@bnet@@$04$00V?$StdAllocator@VMessage@CMS@bn
namespace f4m_142692c40 {
extern void* (*impl_Memory_s_allocator)(size_t size);
struct Block_142692c40 {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x1568];
};

// Clears the block's first four pointers.
inline Block_142692c40* InitBlock_142692c40(Block_142692c40* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0x1588-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block_142692c40* impl_Memory_New()
{
    void* memory = impl_Memory_s_allocator(0x1588);
    return memory ? InitBlock_142692c40(static_cast<Block_142692c40*>(memory)) : 0;
}
}   // namespace f4m_142692c40

// @f4 0x142692c90
// ??$PlacementNew@VMessage@CMS@bnet@@V123@@Memory@_impl@bnet@@SAPEAVMessage@CMS@2@PEAX$$QEAV342@@Z
namespace f4m_142692ca0 {
class Object_FUN_142693360
{
public:
    Object_FUN_142693360();
    char data[8];
};

Object_FUN_142693360* impl_Memory_PlacementNew(void* memory, void* unused)
{
    return new (memory) Object_FUN_142693360;
}
}   // namespace f4m_142692ca0

// @f4 0x142692cd0
// ??$SetData@V?$UniquePtr@V?$FixedVector@VMessage@CMS@bnet@@$04$00V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@@_impl@bnet@@@bnet@@@?$Callback@V?$UniquePtr@V?$FixedVector@VMessage@CMS@bnet@@$04$00V?$StdA
namespace f4m_142692ce0 {
struct MovePair_142692ce0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_142692ce0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_142692ce0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_142692ce0 pair;

    void bnet_Callback_SetData(MovePair_142692ce0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_142692ce0::bnet_Callback_SetData(MovePair_142692ce0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_142692ce0

// @f4 0x142692d20
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@V?$FixedVector@VMessage@CMS@bnet@@$04$00V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V
namespace f4m_142692d30 {
namespace bnet {

class BaseTarget_142692d30 {};
class DerivedSource_142692d30 : public BaseTarget_142692d30 {};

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
bnet::UniquePtr<bnet::BaseTarget_142692d30> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142692d30>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142692d30*))
{
    bnet::UniquePtr<bnet::DerivedSource_142692d30> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142692d30>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142692d30>(static_cast<bnet::BaseTarget_142692d30*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142692d30

// @f4 0x142692d50
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@V?$FixedVector@VMessage@CMS@bnet@@$04$00V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFact
namespace f4m_142692d60 {
struct Request142692d60;
// The completion callback.
void impl_Memory_Deleter_2(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request142692d60* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142692d60 {
    Request142692d60* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_2 as its callback.
Request142692d60* Request142692d60::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_2, context, 0);
    return this;
}
}   // namespace f4m_142692d60

// @f4 0x142692d80
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@VMessage@CMS@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVMessage@CMS@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@VMessage@CMS@bnet@@@_impl@bnet@@@0@@Z
namespace f4m_142692d90 {
typedef uint8_t SlotStorage448[0x448];
extern void CMS_Message_dtor(SlotStorage448*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride448(SlotStorage448* begin, SlotStorage448* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            CMS_Message_dtor(begin);
        }
    }
}
}   // namespace f4m_142692d90

// @f4 0x142692dc0
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@VMessage@CMS@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVMessage@CMS@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@VMessage@CMS@bnet@@@_impl@bnet@@@0@U_Nonscalar_
namespace f4m_142692dd0 {
typedef uint8_t SlotStorage448[0x448];
extern void CMS_Message_dtor(SlotStorage448*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride448_142692dd0(SlotStorage448* begin, SlotStorage448* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            CMS_Message_dtor(begin);
        }
    }
}
}   // namespace f4m_142692dd0

// @f4 0x142692e10
// ??$_Fn@V?$StdAllocator@VMessage@CMS@bnet@@@_impl@bnet@@VMessage@CMS@3@@_Alloc_construct@std@@SAXU_Wrap_int@1@AEAV?$StdAllocator@VMessage@CMS@bnet@@@_impl@bnet@@PEAVMessage@CMS@5@@Z
namespace f4m_142692e20 {
struct Empty {};

void CMS_Message_ctor(void*);

void std_Alloc_construct_Fn(void* a, void* b, void* c, Empty d)
{
    if (c != 0)
    {
        CMS_Message_ctor(c);
    }
}
}   // namespace f4m_142692e20

// @f4 0x142692e40
// ??$_Fn@V?$StdAllocator@VMessage@CMS@bnet@@@_impl@bnet@@VMessage@CMS@3@V453@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VMessage@CMS@bnet@@@_impl@bnet@@PEAVMessage@CMS@4@$$QEAV564@@Z
namespace f4m_142692e50 {
// The element type; its constructor from another element is CMS_Message_ctor_2.
struct Element_142692e50;

Element_142692e50* CMS_Message_ctor_2(Element_142692e50* a_this, Element_142692e50& a_source);

struct Element_142692e50
{
    void* m_unk00;

    Element_142692e50(Element_142692e50&& a_source) { CMS_Message_ctor_2(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator_142692e50
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_2(std::_Wrap_int, ElementAllocator_142692e50&, Element_142692e50* a_where, Element_142692e50&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element_142692e50(std::forward<Element_142692e50>(a_value));
}
}   // namespace f4m_142692e50

// @f4 0x142692e80
// ??$_Umove@PEAVMessage@CMS@bnet@@@?$vector@VMessage@CMS@bnet@@V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@@std@@IEAAPEAVMessage@CMS@bnet@@PEAV234@00@Z
namespace f4m_142692e90 {
struct Tag
{
};
void std_Uninit_move(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_142692e90

// @f4 0x142692ec0
// ??$_Uninit_move@PEAVMessage@CMS@bnet@@PEAV123@V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@V123@@std@@YAPEAVMessage@CMS@bnet@@PEAV123@00AEAU?$_Wrap_alloc@V?$StdAllocator@VMessage@CMS@bnet@@@_impl@bnet@
namespace f4m_142692ed0 {
// src: PDB 1.10.155

struct Elem_142692ed0 {
    uint8_t unk00[0x448];
    __forceinline Elem_142692ed0(Elem_142692ed0& o);
    ~Elem_142692ed0();
};
void CMS_Message_ctor_2(Elem_142692ed0* dst, Elem_142692ed0* src);
inline Elem_142692ed0::Elem_142692ed0(Elem_142692ed0& o) { CMS_Message_ctor_2(this, &o); }

// src: exception rollback destroys a constructed element only when its slot is non-null.
void DestroyElement_FUN_142693960(Elem_142692ed0* element);

struct Alloc_142692ed0 {
    void destroy(Elem_142692ed0* p) { if (p) DestroyElement_FUN_142693960(p); }
};

Elem_142692ed0* UninitMove_142692ed0(Elem_142692ed0* _First, Elem_142692ed0* _Last, Elem_142692ed0* _Dest, Alloc_142692ed0& _Al) {
    Elem_142692ed0* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) Elem_142692ed0(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            _Al.destroy(_Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace f4m_142692ed0

// @f4 0x142692f20
// ??$_Uninitialized_move@PEAVMessage@CMS@bnet@@PEAV123@U?$_Wrap_alloc@V?$StdAllocator@VMessage@CMS@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVMessage@CMS@bnet@@PEAV123@00AEAU?$_Wrap_alloc@V?$StdAllocator@VMes
namespace f4m_142692f30 {
// std_Uninitialized_move: passes its four arguments on to std_Uninit_move with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_142692f30 {
};

void std_Uninit_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_142692f30 a_tag);

void std_Uninitialized_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_142692f30 tag;
    std_Uninit_move(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_142692f30

// @f4 0x142692f70
// ??$construct@VMessage@CMS@bnet@@V123@@?$_Wrap_alloc@V?$StdAllocator@VMessage@CMS@bnet@@@_impl@bnet@@@std@@QEAAXPEAVMessage@CMS@bnet@@$$QEAV234@@Z
namespace f4m_142692f80 {
// src: placeholder name std_Wrap_alloc_construct (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void CMS_Message_ctor_2(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { CMS_Message_ctor_2(this, &other); }
};

void std_Wrap_alloc_construct(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_142692f80

// @f4 0x142692fa0
// ??$construct@VMessage@CMS@bnet@@V123@@?$allocator_traits@V?$StdAllocator@VMessage@CMS@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VMessage@CMS@bnet@@@_impl@bnet@@PEAVMessage@CMS@4@$$QEAV564@@Z
namespace f4m_142692fb0 {
// src: PC_PDB_2019 0x142692fb0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void CMS_Message_ctor_2(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { CMS_Message_ctor_2(this, &other); }
};

void std_allocator_traits_construct(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_142692fb0

// @f4 0x142693060
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VMessage@CMS@bnet@@$04$00V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@
namespace f4m_142693070 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_142693070;
void impl_FixedVector_CopyStaticToDynamic_2(SmallVec_142693070* self, size_t cap);
void std_vector_push_back(SmallVec_142693070* self, const char* const* val);

struct SmallVec_142693070 {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_push_back(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                impl_FixedVector_CopyStaticToDynamic_2(this, next);
                std_vector_push_back(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot_142693070 {
    uint8_t unk00[0x18];
    ~CbSlot_142693070();
};

struct CbBase_142693070 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142693070 Clone() const;
};

struct Member215d8_142693070;
void impl_JsonBuilder_ctor(Member215d8_142693070* self);
struct Member215d8_142693070 {
    uint8_t unk00[0x1070];
    Member215d8_142693070() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_142693070();
};

struct HttpRequestBase_142693070;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_142693070* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142693070 {
    virtual ~HttpRequestBase_142693070();
    uint8_t unk08[0x1158];
    SmallVec_142693070 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142693070(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142693ca0 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
namespace CMS { class Message; }
template <class Cb>
class HttpRequest : public HttpRequestBase_142693070 {
public:
    Member215d8_142693070 m_215d8;
    CbSlot_142693070 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142693070& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142693070& cb, bool a7)
    : HttpRequestBase_142693070(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142693ca0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_142693070

// @f4 0x142693230
// ??0ListMessagesRequest@CMS@bnet@@QEAA@AEBVGlobalInfo@2@W4Platform@2@W4ProductId@12@W4TypeId@12@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VMessage@CMS@bnet@@$04$00V?$StdAllocator@VMessage@CMS@bnet@@@_
namespace f4m_142693240 {
extern const char DAT_1430501f8[];
extern const char DAT_143069e70[];
extern const unsigned char DAT_14306a208[];
extern const char DAT_14306a298[];
extern const char DAT_14306a2a8[];
extern const char DAT_14306a2b8[];
extern const char DAT_14306a2c8[];

void bnet_BaseHttpRequest_AddBNETKey(void*);
void bnet_BaseHttpRequest_AddFingerprint(void*);
void bnet_BaseHttpRequest_AddContentType(void*, const char*);
void impl_JsonBuilder_ObjectBegin(void*);
void impl_JsonBuilder_AddKeyValue(void*, const char*, int);
int bnet_GlobalInfo_GetLanguage(void*);
const char* bnet_LanguageEnumToString(int);
void impl_JsonBuilder_AddKeyValue_2(void*, const char*, const char*);
void impl_JsonBuilder_ObjectEnd(void*);

struct _FUN_142693070
{
    const unsigned char* vftable;
    char pad[0x215D0];
    char json[8];

    _FUN_142693070(int, void*, const char*, int, void*, char);
    ~_FUN_142693070();
};

struct CmsListMessagesRequest : _FUN_142693070
{
    CmsListMessagesRequest(void*, int, int, int, void*);  // src: PDB 1.10.155
};

CmsListMessagesRequest::CmsListMessagesRequest(void* info, int platform,
                                               int productId, int typeId,
                                               void* callback)
    : _FUN_142693070(15, info, DAT_143069e70, 1, callback, 0)
{
    vftable = DAT_14306a208;
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddContentType(this, DAT_1430501f8);
    char* j = &json[0];
    impl_JsonBuilder_ObjectBegin(j);
    impl_JsonBuilder_AddKeyValue(j, DAT_14306a298, productId);
    impl_JsonBuilder_AddKeyValue(j, DAT_14306a2a8, typeId);
    int cmsPlatform = 0;
    switch (platform) { case 3: cmsPlatform = 0; break; case 2: --platform; cmsPlatform = 0; break; case 1: --platform; cmsPlatform = 0; break; case 0: cmsPlatform = 0; break; default: cmsPlatform = 0; break; }
    impl_JsonBuilder_AddKeyValue(j, DAT_14306a2b8, cmsPlatform);
    const char* lang = bnet_LanguageEnumToString(bnet_GlobalInfo_GetLanguage(info));
    impl_JsonBuilder_AddKeyValue_2(j, DAT_14306a2c8, lang);
    impl_JsonBuilder_ObjectEnd(j);
}
}   // namespace f4m_142693240

// @f4 0x142693350
// ??0Message@CMS@bnet@@QEAA@AEBV012@@Z
namespace f4m_142693360 {
extern void detail_FixedString_Append(void *, const char *, size_t);
extern void detail_FixedString_Append_2(void *, const char *, size_t);

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {
public:
  typedef T value_type;
  typedef T *pointer;
  typedef const T *const_pointer;
  typedef T &reference;
  typedef const T &const_reference;
  typedef size_t size_type;
  typedef ptrdiff_t difference_type;
  template <class U> struct rebind {
    typedef StdAllocator<U> other;
  };
  StdAllocator() {}
  template <class U> StdAllocator(const StdAllocator<U> &) {}
  T *allocate(size_t count);
  void deallocate(T *data, size_t count);
};
namespace _detail {
template <class Char, unsigned N, int Resize = 1, int Terminate = 1,
          class Alloc = StdAllocator<Char>>
class FixedString {
  std::vector<Char, Alloc> m_dynamicBuffer;
  size_t m_length;
  Char m_buffer[N];
  void Append(const char *, size_t);

public:
  FixedString(const FixedString &source) : m_length(0) {
    m_buffer[0] = 0;
    m_dynamicBuffer.clear();
    const size_t length = source.m_length;
    const Char *data = source.m_dynamicBuffer.capacity()
                           ? source.m_dynamicBuffer.data()
                           : source.m_buffer;
    Append(data, length);
  }
};
template <>
inline void FixedString<char, 500>::Append(const char *src, size_t count) {
  detail_FixedString_Append(this, src, count);
}
template <>
inline void FixedString<char, 33>::Append(const char *src, size_t count) {
  detail_FixedString_Append_2(this, src, count);
}
} // namespace _detail
template <unsigned N, int Grow = 1, int Terminate = 1,
          class Alloc = StdAllocator<char>>
class FixedString
    : public _detail::FixedString<char, N, Grow, Terminate, Alloc> {};
} // namespace _impl
using _impl::FixedString;
enum Language : unsigned;
namespace CMS {
enum TypeId : unsigned;
enum MessageId : unsigned;
class Message {
  TypeId m_typeId;
  MessageId m_messageId;
  Language m_language;
  FixedString<64> m_title;
  FixedString<500> m_content;
  FixedString<32> m_version;
  FixedString<33> m_creationDate;
  FixedString<64> m_author;
  FixedString<33> m_modificationDate;
  FixedString<64> m_lastEditor;
  FixedString<10> m_languageCode;

public:
  Message(const Message &other);
};
// src: PC_PDB_2019 0x142693360
Message::Message(const Message &other)
    : m_typeId(other.m_typeId), m_messageId(other.m_messageId),
      m_language(other.m_language), m_title(other.m_title),
      m_content(other.m_content), m_version(other.m_version),
      m_creationDate(other.m_creationDate), m_author(other.m_author),
      m_modificationDate(other.m_modificationDate),
      m_lastEditor(other.m_lastEditor), m_languageCode(other.m_languageCode) {}
} // namespace CMS
} // namespace bnet
}   // namespace f4m_142693360

// @f4 0x1426935e0
// ??0Message@CMS@bnet@@QEAA@XZ
namespace f4m_1426935f0 {
// src: reasoned
struct RangeBuf {
    volatile uint64_t pBegin, pCur; uint64_t pEnd, pCap;
    volatile uint8_t bFlag;
    void Init() { pBegin = 0; pCur = 0; pEnd = 0; pCap = 0; bFlag = 0; pCur = pBegin; }
};
// src: reasoned
struct Small { uint64_t v; uint8_t f; void Init() { v = 0; f = 0; } };
// src: reasoned
struct Quad { uint64_t a, b, c, d; void Init() { a = 0; b = 0; c = 0; d = 0; } };
// src: reasoned
struct Triple { uint64_t a, b, c; void Init() { a = 0; b = 0; c = 0; } };
// src: reasoned
struct Head { uint64_t a; uint32_t b; void Init() { a = (uint64_t)-1; b = 0xf; } };
struct Holder {
    Head m0;
    RangeBuf m1;
    char pad2[0x38];
    RangeBuf m2;
    char pad3[0x1f0];
    RangeBuf m3;
    char pad4[0x18];
    RangeBuf m4;
    char pad5[0x20];
    RangeBuf m5;
    char pad6[0x38];
    RangeBuf m6;
    char pad7[0x20];
    RangeBuf m7;
    char pad8[0x38];
    RangeBuf m8;
};
Holder* CMS_Message_ctor(Holder* self) {
    self->m0.Init();
    self->m1.Init();
    self->m2.Init();
    self->m3.Init();
    self->m4.Init();
    self->m5.Init();
    self->m6.Init();
    self->m7.Init();
    self->m8.Init();
    return self;
}
}   // namespace f4m_1426935f0

// @f4 0x142693760
// ??1?$FixedVector@PEBVElementNode@bnet@@$04$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_142693770 {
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
}   // namespace f4m_142693770

// @f4 0x1426937b0
// ??1?$FixedVector@VMessage@CMS@bnet@@$04$00V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@@_impl@bnet@@QEAA@XZ
namespace f4m_1426937c0 {
extern "C" void impl_FixedVector_clear(void* self);
extern "C" void CMS_Message_dtor(void* self);
extern "C" void* DAT_1465a34c0;

struct Cls_1426937c0 {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* unk10;
};

extern "C" void impl_FixedVector_dtor(Cls_1426937c0* self)
{
    impl_FixedVector_clear(self);
    uint8_t* rbx = self->begin;
    if (rbx != nullptr) {
        uint8_t* rsi = self->end;
        if (rbx != rsi) {
            do {
                if (rbx != nullptr) {
                    CMS_Message_dtor(rbx);
                }
                rbx += 0x448;
            } while (rbx != rsi);
        }
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->unk10 = nullptr;
    }
}
}   // namespace f4m_1426937c0

// @f4 0x142693820
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VMessage@CMS@bnet@@$04$00V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_142693830 {
struct Member_142693830 {
    ~Member_142693830();   // 0x14260c2a0
};

struct Base_142693830 {
    virtual ~Base_142693830();   // 0x14260c030
};

struct HttpRequest_142693830 : public Base_142693830 {
    char unk08[0x215d0];
    Member_142693830 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142693830();
};

// src: PDB 1.10.155
HttpRequest_142693830::~HttpRequest_142693830() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142693830

// @f4 0x142693880
// ??1?$vector@VMessage@CMS@bnet@@V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@@std@@QEAA@XZ
namespace f4m_142693890 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_142693890 {
    uint64_t raw[0x448 / 8];
};

struct Vec_142693890 {
    Elem_142693890* first;
    Elem_142693890* last;
    Elem_142693890* end;

    void std_vector_dtor();
};

void CMS_Message_dtor(Elem_142693890* p);

// src: reasoned name (destroy and free element range)
void Vec_142693890::std_vector_dtor() {
    Elem_142693890* p = first;
    if (p) {
        for (Elem_142693890* q = last; p != q; ++p) {
            if (p) {
                CMS_Message_dtor(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_142693890

// @f4 0x1426938f0
// ??1ListMessagesRequest@CMS@bnet@@UEAA@XZ
namespace f4m_142693900 {
struct Member_142693900 {
    ~Member_142693900();   // 0x14260c2a0
};

struct Base_142693900 {
    virtual ~Base_142693900();   // 0x14260c030
};

struct HttpRequest_142693900 : public Base_142693900 {
    char unk08[0x215d0];
    Member_142693900 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142693900();
};

// src: PDB 1.10.155
HttpRequest_142693900::~HttpRequest_142693900() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142693900

// @f4 0x142693950
// ??1Message@CMS@bnet@@QEAA@XZ
namespace f4m_142693960 {
extern void (*DAT_1465a34c0)(void*);

struct Holder_142693960 {
    uint8_t unk00[0x10];
    void* block10;   
    void* block18;
    void* block20;
    uint8_t unk28[0x48];
    void* block70;   
    void* block78;
    void* block80;
    uint8_t unk88[0x200];
    void* block288;  
    void* block290;
    void* block298;
    uint8_t unk2a0[0x28];
    void* block2c8;  
    void* block2d0;
    void* block2d8;
    uint8_t unk2e0[0x30];
    void* block310;  
    void* block318;
    void* block320;
    uint8_t unk328[0x48];
    void* block370;  
    void* block378;
    void* block380;
    uint8_t unk388[0x30];
    void* block3b8;  
    void* block3c0;
    void* block3c8;
    uint8_t unk3d0[0x48];
    void* block418;  
    void* block420;
    void* block428;
};

void CMS_Message_dtor(Holder_142693960* holder)
{
    if (holder->block418) {
        DAT_1465a34c0(holder->block418);
        holder->block418 = 0;
        holder->block420 = 0;
        holder->block428 = 0;
    }
    if (holder->block3b8) {
        DAT_1465a34c0(holder->block3b8);
        holder->block3b8 = 0;
        holder->block3c0 = 0;
        holder->block3c8 = 0;
    }
    if (holder->block370) {
        DAT_1465a34c0(holder->block370);
        holder->block370 = 0;
        holder->block378 = 0;
        holder->block380 = 0;
    }
    if (holder->block310) {
        DAT_1465a34c0(holder->block310);
        holder->block310 = 0;
        holder->block318 = 0;
        holder->block320 = 0;
    }
    if (holder->block2c8) {
        DAT_1465a34c0(holder->block2c8);
        holder->block2c8 = 0;
        holder->block2d0 = 0;
        holder->block2d8 = 0;
    }
    if (holder->block288) {
        DAT_1465a34c0(holder->block288);
        holder->block288 = 0;
        holder->block290 = 0;
        holder->block298 = 0;
    }
    if (holder->block70) {
        DAT_1465a34c0(holder->block70);
        holder->block70 = 0;
        holder->block78 = 0;
        holder->block80 = 0;
    }
    if (holder->block10) {
        DAT_1465a34c0(holder->block10);
        holder->block10 = 0;
        holder->block18 = 0;
        holder->block20 = 0;
    }
}
}   // namespace f4m_142693960

// @f4 0x142693b30
// ??_G?$FixedVector@VMessage@CMS@bnet@@$04$00V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@@_impl@bnet@@QEAAPEAXI@Z
namespace f4m_142693b40 {
void impl_FixedVector_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142693b30(void* apArg1, int apArg2)
{
    impl_FixedVector_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142693b40

// @f4 0x142693b60
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VMessage@CMS@bnet@@$04$00V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_142693b70 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142693b70 {
    ~Member_142693b70();   // 0x14260c2a0
};

struct Base_142693b70 {
    virtual ~Base_142693b70();   // 0x14260c030
};

struct HttpRequest_142693b70 : public Base_142693b70 {
    char unk08[0x215d0];
    Member_142693b70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142693b70() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142693b70(HttpRequest_142693b70* p, unsigned int flags) {
    p->HttpRequest_142693b70::~HttpRequest_142693b70();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142693b70

// @f4 0x142693be0
// ??_GListMessagesRequest@CMS@bnet@@UEAAPEAXI@Z
namespace f4m_142693bf0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142693bf0 {
    ~Member_142693bf0();   // 0x14260c2a0
};

struct Base_142693bf0 {
    virtual ~Base_142693bf0();   // 0x14260c030
};

struct HttpRequest_142693bf0 : public Base_142693bf0 {
    char unk08[0x215d0];
    Member_142693bf0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142693bf0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142693bf0(HttpRequest_142693bf0* p, unsigned int flags) {
    p->HttpRequest_142693bf0::~HttpRequest_142693bf0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142693bf0

// @f4 0x142693c60
// ??_GMessage@CMS@bnet@@QEAAPEAXI@Z
namespace f4m_142693c70 {
void CMS_Message_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142693c60(void* apArg1, int apArg2)
{
    CMS_Message_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142693c70

// @f4 0x1426949a0
// ?clear@?$vector@VMessage@CMS@bnet@@V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@@std@@QEAAXXZ
namespace f4m_1426949b0 {
struct Elem_142693960
{
    uint8_t data[0x448];
    void CMS_Message_dtor();
};

struct ElemVector_1426949b0
{
    Elem_142693960* first;  // 0x00
    Elem_142693960* last;   // 0x08

    void std_vector_clear();
};

void ElemVector_1426949b0::std_vector_clear()
{
    Elem_142693960* end = last;
    for (Elem_142693960* p = first; p != end; ++p)
    {
        if (p)
            p->CMS_Message_dtor();
    }
    last = first;
}
}   // namespace f4m_1426949b0

// @f4 0x142694a10
// ?construct@?$StdAllocator@VMessage@CMS@bnet@@@_impl@bnet@@QEAAXPEAVMessage@CMS@3@$$QEAV453@@Z
namespace f4m_142694a20 {
// src: placeholder name impl_StdAllocator_construct (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void CMS_Message_ctor_2(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { CMS_Message_ctor_2(this, &other); }
};

void impl_StdAllocator_construct(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_142694a20

// @f4 0x142694a90
// ?emplace_back@?$FixedVector@VMessage@CMS@bnet@@$04$00V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@@_impl@bnet@@QEAAAEAVMessage@CMS@3@XZ
namespace f4m_142694aa0 {
struct Elem_142694aa0
{
    char data[0x448];
};

Elem_142694aa0* CMS_Message_ctor(Elem_142694aa0* elem);

class DynArray_1426940c0
{
public:
    void MigrateToDynamic(unsigned __int64 newCount);

    Elem_142694aa0* pBegin;     // 0x00
    Elem_142694aa0* pCurrent;   // 0x08
    Elem_142694aa0* pEnd;       // 0x10
    unsigned __int64 count;     // 0x18
    Elem_142694aa0 inlineData[5];   // 0x20
};

void std_vector_Reserve_2(DynArray_1426940c0* self, unsigned int n);

Elem_142694aa0* impl_FixedVector_emplace_back(DynArray_1426940c0* self)
{
    if (self->pBegin != self->pCurrent)
    {
        if (self->pCurrent == self->pEnd)
            std_vector_Reserve_2(self, 1);
        if (self->pCurrent)
            CMS_Message_ctor(self->pCurrent);
        self->pCurrent += 1;
        self->count = self->pCurrent - self->pBegin;
        return self->pCurrent - 1;
    }
    unsigned __int64 n = self->count;
    ++n;
    if (n > 5)
    {
        self->MigrateToDynamic(n);
        if (self->pCurrent == self->pEnd)
            std_vector_Reserve_2(self, 1);
        if (self->pCurrent)
            CMS_Message_ctor(self->pCurrent);
        self->pCurrent += 1;
        self->count = self->pCurrent - self->pBegin;
        return self->pCurrent - 1;
    }
    Elem_142694aa0* p = &self->inlineData[n - 1];
    Elem_142694aa0* result;
    if (p)
        result = CMS_Message_ctor(p);
    else
        result = 0;
    ++self->count;
    return result;
}
}   // namespace f4m_142694aa0

// @f4 0x142694b60
// ?emplace_back@?$vector@VMessage@CMS@bnet@@V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@@std@@QEAAXXZ
namespace f4m_142694b70 {
extern "C" void std_vector_Reserve_2(void* self, int flag);
extern "C" void CMS_Message_ctor(void* self);

struct Container_142694b70 {
    uint64_t unk00;
    uint8_t* current;
    uint8_t* end;
};

extern "C" void std_vector_emplace_back(Container_142694b70* self)
{
    if (self->current == self->end) {
        std_vector_Reserve_2(self, 1);
    }
    if (self->current != nullptr) {
        CMS_Message_ctor(self->current);
    }
    self->current += 0x448;
}
}   // namespace f4m_142694b70

// @f4 0x142694bb0
// ?format@?$FixedString@D$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBDZZ
namespace f4m_142694bc0 {
void detail_FixedString_vFormat(void* apThis, const char* apFormat, va_list aArgs);

void* detail_FixedString_format(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	detail_FixedString_vFormat(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_142694bc0

// @f4 0x142694c30
// ?push_back@?$FixedVector@PEBVElementNode@bnet@@$04$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAAX$$QEAPEBVElementNode@3@@Z
namespace f4m_142694c40 {
extern void impl_FixedVector_CopyStaticToDynamic(void* self, uint64_t newCap);
extern void std_vector_push_back_2(void* self, const uint64_t* val);

void impl_FixedVector_push_back(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x5) {
            impl_FixedVector_CopyStaticToDynamic(self, nextCount);
            std_vector_push_back_2(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back_2(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace f4m_142694c40

// @f4 0x142694cb0
// ?push_back@?$vector@VMessage@CMS@bnet@@V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@@std@@QEAAX$$QEAVMessage@CMS@bnet@@@Z
namespace f4m_142694cc0 {
// 0x448-byte element; CMS_Message_ctor_2 is its copy ctor.
class Elem_FUN_142693360
{
public:
    Elem_FUN_142693360(const Elem_FUN_142693360& other);
    char data[0x448];
};

// Stand-in for the std::vector<Elem> instantiation (MSVC 2012 <vector> layout): its _Reserve
// (std_vector_Reserve_2) is not in the symbol map, so the real <vector> push_back cannot bind it.
// push_back is the verbatim VS2012 <vector> body.
class Vec_142694cc0
{
public:
    typedef Elem_FUN_142693360 value_type;

    void std_vector_push_back_3(const value_type& _Val);     // push_back
    void std_vector_Reserve_2(size_t _Count);              // _Reserve

private:
    bool _Inside(const value_type* _Ptr) const
    {
        return (_Ptr < _Mylast && _Myfirst <= _Ptr);
    }
    std::_Wrap_alloc<std::allocator<value_type> > _Getal() const
    {
        return std::_Wrap_alloc<std::allocator<value_type> >();
    }

    value_type* _Myfirst;       // 0x00
    value_type* _Mylast;        // 0x08
    value_type* _Myend;         // 0x10
};

void Vec_142694cc0::std_vector_push_back_3(const value_type& _Val)
{
    if (_Inside(&_Val))
    {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend)
            std_vector_Reserve_2(1);
        _Getal().construct(_Mylast, _Myfirst[_Idx]);
        ++_Mylast;
    }
    else
    {
        if (_Mylast == _Myend)
            std_vector_Reserve_2(1);
        _Getal().construct(_Mylast, _Val);
        ++_Mylast;
    }
}
}   // namespace f4m_142694cc0

// @f4 0x142694da0
// ?reserve@?$FixedVector@PEBVElementNode@bnet@@$04$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAAX_K@Z
namespace f4m_142694db0 {
struct _142694db0_Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall std_vector_Reallocate(void* v, size_t n);

struct _142694db0_Vec {
    _142694db0_Item* first;
    _142694db0_Item* last;
    _142694db0_Item* end;

    size_t Cap() const { return static_cast<size_t>(end - first); }
    void Reserve(size_t n) {
        if (Cap() < n) {
            if (n > 0x1fffffffffffffffull) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate(this, n);
        }
    }
    void EnsureCap(size_t n) {
        size_t minCap = (first != last) ? Cap() : 5;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct _142694db0_Helper {
    // src: reasoned name
    static void EnsureVecCap_142694db0(_142694db0_Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void _142694db0_Helper::EnsureVecCap_142694db0(_142694db0_Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace f4m_142694db0

// @f4 0x142694e50
// ?reserve@?$vector@VMessage@CMS@bnet@@V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@@std@@QEAAX_K@Z
namespace f4m_142694e60 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_142694e60 {
    char data[0x448];
};
struct Vector_142694e60 {
    Element_142694e60* first;
    Element_142694e60* last;
    Element_142694e60* end;
};
void std_vector_Reallocate_2(Vector_142694e60* vector, size_t count);

// Reserves room for count 0x448-byte elements.
void std_vector_reserve(Vector_142694e60* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x3BCBADC7F10D14) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_2(vector, count);
    }
}
}   // namespace f4m_142694e60

// @f4 0x142694f00
// ?vFormat@?$FixedString@D$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAHPEBDPEAD@Z
namespace f4m_142694f10 {
int impl_StringUtil_vsnprintf(char* buffer, uint64_t size, const char* format, void* args);

class FormatBuffer_142694f10
{
public:
    int detail_FixedString_vFormat(const char* format, void* args);

    uint64_t unknown00;     // 0x00
    uint64_t length;        // 0x08
    char text[0x200];       // 0x10
};

int FormatBuffer_142694f10::detail_FixedString_vFormat(const char* format, void* args)
{
    int count = impl_StringUtil_vsnprintf(0, 0, format, args);
    if (count < 0)
        return count;
    count = impl_StringUtil_vsnprintf(text, sizeof(text), format, args);
    if (count >= 0)
    {
        uint64_t written = count;
        if (written <= 0x1ff)
        {
            length = written;
            return count;
        }
    }
    length = 0x1ff;
    return -1;
}
}   // namespace f4m_142694f10
