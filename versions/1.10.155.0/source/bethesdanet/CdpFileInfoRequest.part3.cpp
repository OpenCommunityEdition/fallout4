#include "f4_common.h"
#include <memory>
#include <new>
#include <utility>
#include <vector>
#include <xmemory>
#include <intrin.h>
#include <stdint.h>
#include <type_traits>
#include <stdexcept>

// @f4 0x142699710
// ??$CopyTo@V?$FixedString@$0GA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0GA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_142699720 {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void detail_FixedString_Append(void* output, const char* bytes, unsigned int count);
size_t impl_StringUtil_UTF16toUTF8(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + impl_StringUtil_UTF16toUTF8(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        detail_FixedString_Append(output, &value, 1);
    }
}
}   // namespace f4m_142699720

// @f4 0x1426997c0
// ??$Create@VCdpFileInfoResult@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VCdpFileInfoResult@bnet@@@2@PEAVCdpFileInfoResult@2@@Z
namespace f4m_1426997d0 {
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
}   // namespace f4m_1426997d0

// @f4 0x142699800
// ??$Delete@VCdpFileInfoResult@bnet@@@Memory@_impl@bnet@@SAXPEAVCdpFileInfoResult@2@@Z
namespace f4m_142699810 {
extern void* DAT_1465a34c0;

void bnet_CdpFileInfoResult_dtor(void* apArg1);

void impl_Memory_Delete(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_CdpFileInfoResult_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142699810

// @f4 0x142699830
// ??$Deleter@VCdpFileInfoResult@bnet@@@Memory@_impl@bnet@@SAXPEAVCdpFileInfoResult@2@@Z
namespace f4m_142699840 {
extern void* DAT_1465a34c0;

void bnet_CdpFileInfoResult_dtor(void* apArg1);

void impl_Memory_Deleter(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_CdpFileInfoResult_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142699840

// @f4 0x142699860
// ??$GetElementNodeArray@V?$FixedVector@PEBVElementNode@bnet@@$00$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@@ElementNode@bnet@@QEBA?AW4ErrorCode@01@PEBDAEAV?$FixedVector@PEBVElementN
namespace f4m_142699870 {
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
struct _14269b3a0_Holder {
    void ReserveAndCopy(size_t newCap);
};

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
        inline void FixedVector<const ElementNode*, 1, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 1) {
                    reinterpret_cast<_14269b3a0_Holder*>(this)->ReserveAndCopy(newSize);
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
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 1, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 1, true, _impl::StdAllocator<const ElementNode*> >& out) const {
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
}   // namespace f4m_142699870

// @f4 0x142699a30
// ??$New@VCdpFileInfoResult@bnet@@@Memory@_impl@bnet@@SAPEAVCdpFileInfoResult@2@XZ
namespace f4m_142699a40 {
extern void* (*impl_Memory_s_allocator)(int);

void bnet_CdpFileInfoResult_ctor(void*);

void impl_Memory_New()
{
    void* result = impl_Memory_s_allocator(992);
    if (result != 0) {
        bnet_CdpFileInfoResult_ctor(result);
    }
}
}   // namespace f4m_142699a40

// @f4 0x142699a60
// ??$PlacementDelete@VCdpChunk@bnet@@@Memory@_impl@bnet@@SAXPEAVCdpChunk@2@@Z
namespace f4m_142699a70 {
extern "C" void* DAT_1465a34c0;

extern "C" void impl_Memory_PlacementDelete(void* self)
{
    if (self == nullptr) {
        return;
    }
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* ptr = *reinterpret_cast<void**>(p + 0x10);
    if (ptr != nullptr) {
        typedef void (*FreeFunc)(void*);
        FreeFunc func = reinterpret_cast<FreeFunc>(DAT_1465a34c0);
        func(ptr);
        *reinterpret_cast<void**>(p + 0x10) = nullptr;
        *reinterpret_cast<void**>(p + 0x18) = nullptr;
        *reinterpret_cast<void**>(p + 0x20) = nullptr;
    }
}
}   // namespace f4m_142699a70

// @f4 0x142699ae0
// ??$PlacementNew@VCdpChunk@bnet@@V12@@Memory@_impl@bnet@@SAPEAVCdpChunk@2@PEAX$$QEAV32@@Z
namespace f4m_142699af0 {
// Move-constructs a {key, id, 64-char bnet string} record in place (placement new) and returns it.
// src: reasoned names (ConstructRecord_142699af0, Record_142699af0, Moved_142699af0); the FixedString move constructor is from the shared map.
namespace bnet { namespace _impl { template <class T> class StdAllocator { };
namespace _detail { template <class C, int N, int A, int B, class Alloc> class FixedString {
public: FixedString(FixedString&& other); ~FixedString(); __int64 data[0x50 / 8]; }; } } }
// A string type that moves through its base's move constructor.
template <class Base> struct Moved_142699af0 : Base {
  Moved_142699af0(Moved_142699af0&& other) : Base(static_cast<Base&&>(other)) {} };
template <class T> inline T&& move_142699af0(T& v) { return static_cast<T&&>(v); }
struct Record_142699af0 {
  __int64 key;
  __int64 id;
  Moved_142699af0<bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > > text;
  Record_142699af0(Record_142699af0&& other) : key(other.key), id(other.id), text(move_142699af0(other.text)) {}
};
Record_142699af0* ConstructRecord_142699af0(void* where, Record_142699af0& value)
{
  return ::new (where) Record_142699af0(move_142699af0(value));
}
}   // namespace f4m_142699af0

// @f4 0x142699b30
// ??$SetData@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VCdpFileInfoResult@bnet@@@1@@Z
namespace f4m_142699b40 {
struct MovePair_142699b40 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_142699b40& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_142699b40 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_142699b40 pair;

    void bnet_Callback_SetData(MovePair_142699b40* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_142699b40::bnet_Callback_SetData(MovePair_142699b40* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_142699b40

// @f4 0x142699b80
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInf
namespace f4m_142699b90 {
namespace bnet {

class BaseTarget_142699b90 {};
class DerivedSource_142699b90 : public BaseTarget_142699b90 {};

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
bnet::UniquePtr<bnet::BaseTarget_142699b90> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142699b90>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142699b90*))
{
    bnet::UniquePtr<bnet::DerivedSource_142699b90> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142699b90>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142699b90>(static_cast<bnet::BaseTarget_142699b90*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142699b90

// @f4 0x142699bb0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$UniquePt
namespace f4m_142699bc0 {
struct Request142699bc0;
// The completion callback.
void impl_Memory_Deleter_2(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request142699bc0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142699bc0 {
    Request142699bc0* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_2 as its callback.
Request142699bc0* Request142699bc0::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_2, context, 0);
    return this;
}
}   // namespace f4m_142699bc0

// @f4 0x142699e60
// ??$_Fn@V?$StdAllocator@VCdpChunk@bnet@@@_impl@bnet@@VCdpChunk@3@@_Alloc_destroy@std@@SAXHAEAV?$StdAllocator@VCdpChunk@bnet@@@_impl@bnet@@PEAVCdpChunk@4@@Z
namespace f4m_142699e70 {
extern void (*DAT_1465a34c0)(void* block);
struct Object_142699e70 {
    char pad00[0x10];
    void* first;  // 10
    void* last;   // 18
    void* end;    // 20
};

// Frees the object's block at +0x10 through the function at 0x1465a34c0 and clears it.
void std_Alloc_destroy_Fn(void* a, void* b, Object_142699e70* object)
{
    if (object) {
        if (object->first) {
            DAT_1465a34c0(object->first);
            object->first = 0;
            object->last = 0;
            object->end = 0;
        }
    }
}
}   // namespace f4m_142699e70

// @f4 0x142699ea0
// ??$_Fn@V?$StdAllocator@VCdpChunk@bnet@@@_impl@bnet@@VCdpChunk@3@V43@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VCdpChunk@bnet@@@_impl@bnet@@PEAVCdpChunk@4@$$QEAV54@@Z
namespace f4m_142699eb0 {
namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {};

namespace _detail {

template <class CharT, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString();
    FixedString(const FixedString& other);
    FixedString(FixedString&& other);
    ~FixedString();
    CharT data[N];
};

} // namespace _detail
} // namespace _impl
} // namespace bnet

typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > FixedString64;

struct Wrapper
{
    uint64_t field0;
    uint64_t field8;
    FixedString64 field10;

    Wrapper(Wrapper&& other)
        : field0(other.field0), field8(other.field8),
          field10(static_cast<FixedString64&&>(((char*)&field10) ? other.field10 : other.field10))
    {
    }
};

void std_Alloc_construct_Fn(void* unused1, void* unused2, Wrapper* destination, Wrapper* source)
{
    ::new ((void*)destination) Wrapper(static_cast<Wrapper&&>(*source));
}
}   // namespace f4m_142699eb0

// @f4 0x14269a020
// ??$_Umove@PEAVCdpChunk@bnet@@@?$vector@VCdpChunk@bnet@@V?$StdAllocator@VCdpChunk@bnet@@@_impl@2@@std@@IEAAPEAVCdpChunk@bnet@@PEAV23@00@Z
namespace f4m_14269a030 {
struct Tag
{
};
void std_Uninit_move(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_14269a030

// @f4 0x14269a060
// ??$_Uninit_def_fill_n@PEAVCdpChunk@bnet@@_KV?$StdAllocator@VCdpChunk@bnet@@@_impl@2@V12@@std@@YAXPEAVCdpChunk@bnet@@_KAEAU?$_Wrap_alloc@V?$StdAllocator@VCdpChunk@bnet@@@_impl@bnet@@@0@0U_Nonscalar_ptr
namespace f4m_14269a070 {
struct NamedCountEntry;
void std_Wrap_alloc_destroy(void* apThis, NamedCountEntry* apItem);

namespace bnet
{
namespace _impl
{

template <class T>
class StdAllocator
{
public:
    template <class U>
    void construct(U* apItem)
    {
        ::new (static_cast<void*>(apItem)) U();
    }
    void destroy(T* apItem)
    {
        std_Wrap_alloc_destroy(this, apItem);
    }
};

namespace _detail
{

// The heap block a FixedString moves to once its text outgrows the local buffer.
template <class CharT>
struct HeapCharVector
{
    HeapCharVector() : pFirst(0), pLast(0), pEnd(0) {}
    ~HeapCharVector();

    void Clear() { pLast = pFirst; }

    CharT* pFirst;
    CharT* pLast;
    CharT* pEnd;
};

// A string that keeps short text in its own buffer and moves to the heap when it grows.
template <class CharT, size_t LocalSize, bool abGrow, bool abTerminate, class Allocator>
class FixedString
{
public:
    FixedString() : m_heap(), m_length(0)
    {
        m_local[0] = 0;
        m_heap.Clear();
    }

private:
    HeapCharVector<CharT> m_heap;
    size_t m_length;
    CharT m_local[LocalSize];
};

}
}
}

typedef bnet::_impl::_detail::FixedString<char, 64, true, true, bnet::_impl::StdAllocator<char> > NameString;

// A named entry with two counters ahead of its name.
struct NamedCountEntry
{
    NamedCountEntry() : uiCount(0), uiTotal(0), kName() {}
    ~NamedCountEntry();

    uint64_t uiCount;
    uint64_t uiTotal;
    NameString kName;
};

// src: reasoned name; the standard library's default-construct-n over raw storage (std::_Uninit_def_fill_n shape)
// Default-constructs aCount entries in raw storage, destroying the ones already built if a constructor throws.
void std_Uninit_def_fill_n(NamedCountEntry* apFirst, size_t aCount, bnet::_impl::StdAllocator<NamedCountEntry>& arAllocator)
{
    NamedCountEntry* pNext = apFirst;
    try
    {
        for (; 0 < aCount; --aCount, ++apFirst)
            arAllocator.construct(apFirst);
    }
    catch (...)
    {
        for (; pNext != apFirst; ++pNext)
            arAllocator.destroy(pNext);
        throw;
    }
}
}   // namespace f4m_14269a070

// @f4 0x14269a0d0
// ??$_Uninit_move@PEAVCdpChunk@bnet@@PEAV12@V?$StdAllocator@VCdpChunk@bnet@@@_impl@2@V12@@std@@YAPEAVCdpChunk@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@VCdpChunk@bnet@@@_impl@bnet@@@0@0U_Nonscala
namespace f4m_14269a0e0 {
// Destroys one element through the allocator.
void std_Wrap_alloc_destroy(void* allocator, void* element);

namespace bnet {
namespace _impl {
template <class T>
class StdAllocator : public std::allocator<T> {
public:
    StdAllocator() throw() {}
    void destroy(T* p) { std_Wrap_alloc_destroy(this, p); }
};

namespace _detail {
template <class Char, int N1, int N2, int N3, class Alloc>
class FixedString {
public:
    char pad[0x60];
    FixedString(FixedString&&);
    ~FixedString();
};
}

template <int N1, int N2, int N3, class Alloc>
class FixedString : public _detail::FixedString<char, N1, N2, N3, Alloc> {
public:
    FixedString(FixedString&& o) : _detail::FixedString<char, N1, N2, N3, Alloc>((_detail::FixedString<char, N1, N2, N3, Alloc>&&)o) {}
};
}

typedef _impl::FixedString<64, 1, 1, _impl::StdAllocator<char> > FixedString64;

class CdpChunk {
public:
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    FixedString64 unk10;
    CdpChunk(CdpChunk&& o) : unk00(o.unk00), unk08(o.unk08), unk10((FixedString64&&)o.unk10) {}
    ~CdpChunk() {}
};
}

typedef bnet::CdpChunk TargetElement;
typedef bnet::_impl::StdAllocator<TargetElement> TargetAlloc;

// src: PDB 1.10.155 0x14269a0e0

template TargetElement* std::_Uninit_move<TargetElement*, TargetElement*, TargetAlloc, TargetElement>(
    TargetElement*, TargetElement*, TargetElement*, std::_Wrap_alloc<TargetAlloc>&, TargetElement*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_14269a0e0

// @f4 0x14269a140
// ??$_Uninitialized_default_fill_n@PEAVCdpChunk@bnet@@_KU?$_Wrap_alloc@V?$StdAllocator@VCdpChunk@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVCdpChunk@bnet@@_KAEAU?$_Wrap_alloc@V?$StdAllocator@VCdpChunk@bnet@@
namespace f4m_14269a150 {
struct Tag
{
};
void std_Uninit_def_fill_n(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_default_fill_n(void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_def_fill_n(apA, apB, apC, 0, kTag);
}
}   // namespace f4m_14269a150

// @f4 0x14269a160
// ??$_Uninitialized_move@PEAVCdpChunk@bnet@@PEAV12@U?$_Wrap_alloc@V?$StdAllocator@VCdpChunk@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVCdpChunk@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@VCdpChunk@bnet@
namespace f4m_14269a170 {
// std_Uninitialized_move: passes its four arguments on to std_Uninit_move with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_14269a170 {
};

void std_Uninit_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_14269a170 a_tag);

void std_Uninitialized_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_14269a170 tag;
    std_Uninit_move(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_14269a170

// @f4 0x14269a1d0
// ??$construct@VCdpChunk@bnet@@V12@@?$_Wrap_alloc@V?$StdAllocator@VCdpChunk@bnet@@@_impl@bnet@@@std@@QEAAXPEAVCdpChunk@bnet@@$$QEAV23@@Z
namespace f4m_14269a1e0 {
class Field
{
public:
    void* m_a;
    void* m_b;
    void* m_c;
    void* m_d;
    char m_buf[64];
    Field() { }
    Field(Field&& other);
};

void detail_FixedString_ctor(void* dst, void* src);

class Obj
{
public:
    void* m_f0;
    void* m_f1;
    Field m_field;
    Obj(Obj&& other, Obj* target)
    {
        if (target)
        {
            m_f0 = other.m_f0;
            m_f1 = other.m_f1;
            void* d = &m_field;
            void* s = &other.m_field;
            detail_FixedString_ctor(d, s);
        }
    }
};

// src: PC_PDB_2019 0x14269a1e0
void std_Wrap_alloc_construct(void* self, Obj* dst, Obj& src)
{
    new (dst) Obj(static_cast<Obj&&>(src), dst);
}
}   // namespace f4m_14269a1e0

// @f4 0x14269a210
// ??$construct@VCdpChunk@bnet@@V12@@?$allocator_traits@V?$StdAllocator@VCdpChunk@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VCdpChunk@bnet@@@_impl@bnet@@PEAVCdpChunk@4@$$QEAV54@@Z
namespace f4m_14269a220 {
class Field
{
public:
    void* m_a;
    void* m_b;
    void* m_c;
    void* m_d;
    char m_buf[64];
    Field() { }
    Field(Field&& other);
};

void detail_FixedString_ctor(void* dst, void* src);

class Obj
{
public:
    void* m_f0;
    void* m_f1;
    Field m_field;
    Obj(Obj&& other, Obj* target)
    {
        if (target)
        {
            m_f0 = other.m_f0;
            m_f1 = other.m_f1;
            void* d = &m_field;
            void* s = &other.m_field;
            detail_FixedString_ctor(d, s);
        }
    }
};

// src: PC_PDB_2019 0x14269a220
void std_allocator_traits_construct(void* self, Obj* dst, Obj& src)
{
    new (dst) Obj(static_cast<Obj&&>(src), dst);
}
}   // namespace f4m_14269a220

// @f4 0x14269a250
// ??$destroy@VCdpChunk@bnet@@@?$_Wrap_alloc@V?$StdAllocator@VCdpChunk@bnet@@@_impl@bnet@@@std@@QEAAXPEAVCdpChunk@bnet@@@Z
namespace f4m_14269a260 {
extern void (*DAT_1465a34c0)(void* block);
struct Object_14269a260 {
    char pad00[0x10];
    void* first;  // 10
    void* last;   // 18
    void* end;    // 20
};

// Frees the object's block at +0x10 through the function at 0x1465a34c0 and clears it.
void std_Wrap_alloc_destroy(void* self, Object_14269a260* object)
{
    if (object) {
        if (object->first) {
            DAT_1465a34c0(object->first);
            object->first = 0;
            object->last = 0;
            object->end = 0;
        }
    }
}
}   // namespace f4m_14269a260

// @f4 0x14269a290
// ??$destroy@VCdpChunk@bnet@@@?$allocator_traits@V?$StdAllocator@VCdpChunk@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VCdpChunk@bnet@@@_impl@bnet@@PEAVCdpChunk@4@@Z
namespace f4m_14269a2a0 {
extern void (*DAT_1465a34c0)(void* block);
struct Object_14269a2a0 {
    char pad00[0x10];
    void* first;  // 10
    void* last;   // 18
    void* end;    // 20
};

// Frees the object's block at +0x10 through the function at 0x1465a34c0 and clears it.
void std_allocator_traits_destroy(void* self, Object_14269a2a0* object)
{
    if (object) {
        if (object->first) {
            DAT_1465a34c0(object->first);
            object->first = 0;
            object->last = 0;
            object->end = 0;
        }
    }
}
}   // namespace f4m_14269a2a0

// @f4 0x14269a320
// ??0?$FixedString@$0BAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_14269a330 {
void detail_FixedString_ctor_2(void* apThis);

void* impl_FixedString_ctor(void* apThis)
{
	detail_FixedString_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_14269a330

// @f4 0x14269a340
// ??0?$FixedString@$0BAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_14269a350 {
// src: PC_PDB_2019 0x14269a350
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_14269a350 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_14269a350();
};

void detail_FixedString_Append_2(void* apThis);

FixedVectorImpl2_14269a350::FixedVectorImpl2_14269a350()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append_2(this);
}
}   // namespace f4m_14269a350

// @f4 0x14269a380
// ??0?$FixedString@D$0BAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@$$QEAV0123@@Z
namespace f4m_14269a390 {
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
bnet::_impl::_detail::FixedString<char, 256, 1, 1, bnet::_impl::StdAllocator<char> >::FixedString(FixedString&& other)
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
}   // namespace f4m_14269a390

// @f4 0x14269a410
// ??0?$FixedString@D$0BAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_14269a420 {
// src: PC_PDB_2019 0x14269a420
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_14269a420 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_14269a420();
};

void detail_FixedString_Append_2(void* apThis);

FixedVectorImpl2_14269a420::FixedVectorImpl2_14269a420()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append_2(this);
}
}   // namespace f4m_14269a420

// @f4 0x14269a490
// ??0?$FixedWString@$0PNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_14269a4a0 {
// bnet wide string constructed from text: clears, then appends the text including its terminator.
unsigned __int64 impl_StringUtil_CodePointLength(const wchar_t* text); // string length

// Owns the text; its constructor leaves an empty string behind.
class WideStringBase_14269a4a0
{
public:
    struct Range
    {
        wchar_t* m_begin;
        wchar_t* m_end;
        wchar_t* m_capacity;
        Range() : m_begin(0), m_end(0), m_capacity(0) {}
        void clear() { m_end = m_begin; }
    };
    WideStringBase_14269a4a0() : m_length(0)
    {
        m_buffer[0] = 0;
        m_range.clear();
    }
    ~WideStringBase_14269a4a0();
    Range m_range;
    unsigned __int64 m_length;
    wchar_t m_buffer[16];
};

class WideString_14269a4a0 : public WideStringBase_14269a4a0
{
public:
    WideString_14269a4a0(const wchar_t* text);
    void impl_FixedWString_Set(const wchar_t* text, unsigned __int64 count); // append
};

WideString_14269a4a0::WideString_14269a4a0(const wchar_t* text)
{
    impl_FixedWString_Set(text, impl_StringUtil_CodePointLength(text) + 1);
}
}   // namespace f4m_14269a4a0

// @f4 0x14269a4f0
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@V?$UniquePtr@VCdpFile
namespace f4m_14269a500 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_14269a500;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_14269a500* self, size_t cap);
void std_vector_push_back(SmallVec_14269a500* self, const char* const* val);

struct SmallVec_14269a500 {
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
                impl_FixedVector_CopyStaticToDynamic(this, next);
                std_vector_push_back(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot_14269a500 {
    uint8_t unk00[0x18];
    ~CbSlot_14269a500();
};

struct CbBase_14269a500 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_14269a500 Clone() const;
};

struct Member215d8_14269a500;
void impl_JsonBuilder_ctor(Member215d8_14269a500* self);
struct Member215d8_14269a500 {
    uint8_t unk00[0x1070];
    Member215d8_14269a500() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_14269a500();
};

struct HttpRequestBase_14269a500;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_14269a500* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_14269a500 {
    virtual ~HttpRequestBase_14269a500();
    uint8_t unk08[0x1158];
    SmallVec_14269a500 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_14269a500(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14269af80 { void AddUserAgentHeader(const void* globalInfo); };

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
class CdpFileInfoResult;
template <class Cb>
class HttpRequest : public HttpRequestBase_14269a500 {
public:
    Member215d8_14269a500 m_215d8;
    CbSlot_14269a500 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14269a500& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::CdpFileInfoResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14269a500& cb, bool a7)
    : HttpRequestBase_14269a500(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14269af80*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_14269a500

// @f4 0x14269a5f0
// ??0?$NetString@$0PNA@$00$00@bnet@@QEAA@PEBD@Z
namespace f4m_14269a600 {
struct BufBase_14269a600
{
    char* begin;
    char* cur;
    char* end;
    char* limit;
    uint16_t flags;

    BufBase_14269a600() throw() { char** d = &begin; *d = 0; cur = 0; end = 0; limit = 0; flags = 0; cur = *d; }
    ~BufBase_14269a600();
    void impl_FixedWString_Set(const char* s, size_t n);
};

struct Buffer_14269a600 : BufBase_14269a600
{
    Buffer_14269a600(const char* s);
};

size_t impl_StringUtil_CodePointLength(const char* s);

Buffer_14269a600::Buffer_14269a600(const char* s)
{
    impl_FixedWString_Set(s, impl_StringUtil_CodePointLength(s) + 1);
}
}   // namespace f4m_14269a600

// @f4 0x14269a700
// ??0CdpChunk@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_14269a710 {
struct Source_14269a710 {
    void* a;         // 00
    void* b;         // 08
    char rest[1];    // 10
};
void detail_FixedString_ctor(void* rest, const void* other);

// Copies the two pointers, then the rest through detail_FixedString_ctor.
Source_14269a710* bnet_CdpChunk_ctor(Source_14269a710* to, const Source_14269a710* from)
{
    to->a = from->a;
    to->b = from->b;
    detail_FixedString_ctor(to->rest, from->rest);
    return to;
}
}   // namespace f4m_14269a710

// @f4 0x14269a950
// ??0CdpFileInfoResult@bnet@@QEAA@XZ
namespace f4m_14269a960 {
// bnet-style fixed string: std::vector storage + length + inline buffer (neutral stand-in names)
template <class CharT, size_t N>
struct FixedStringBase_14269a960
{
    FixedStringBase_14269a960() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
    }

    std::vector<CharT> m_data;      // 0x00
    size_t m_length;                // 0x18
    CharT m_buffer[N];              // 0x20
};

struct Object_14269a960
{
    Object_14269a960();

    uint32_t id;                                        // 0x00
    int32_t index;                                      // 0x04
    void* unk08;                                        // 0x08
    FixedStringBase_14269a960<char, 0x60> str0;         // 0x10
    FixedStringBase_14269a960<char, 0x80> str1;         // 0x90
    FixedStringBase_14269a960<char, 0x40> str2;         // 0x130
    void* unk190;                                       // 0x190
    std::vector<char> data198;                          // 0x198
};

Object_14269a960::Object_14269a960() : id(0), index(-1), unk08(0), unk190(0)
{
}
}   // namespace f4m_14269a960

// @f4 0x14269aa00
// ??1?$FixedVector@PEBVElementNode@bnet@@$00$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_14269aa10 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void impl_FixedVector_dtor(ArrayBuffer* buffer)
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
}   // namespace f4m_14269aa10

// @f4 0x14269aa50
// ??1?$FixedVector@VCdpChunk@bnet@@$04$00V?$StdAllocator@VCdpChunk@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_14269aa60 {
// A std::vector-based container (bnet): its destructor empties the vector, clears the count, then destroys the vector.
void std_vector_Tidy(void* v); // std::vector::~vector

struct Vector_14269aa60
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void std_vector_clear(); // std::vector::clear
    ~Vector_14269aa60() { std_vector_Tidy(this); }
};

struct Obj_14269aa60
{
    Vector_14269aa60 items;
    unsigned __int64 count;
    ~Obj_14269aa60();
};

void impl_FixedVector_ClearStaticBuffer(Obj_14269aa60* self);

Obj_14269aa60::~Obj_14269aa60()
{
    if (items.empty())
        impl_FixedVector_ClearStaticBuffer(this);
    else
        items.std_vector_clear();
    count = 0;
}
}   // namespace f4m_14269aa60

// @f4 0x14269aa90
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_14269aaa0 {
struct Member_14269aaa0 {
    ~Member_14269aaa0();   // 0x14260c2a0
};

struct Base_14269aaa0 {
    virtual ~Base_14269aaa0();   // 0x14260c030
};

struct HttpRequest_14269aaa0 : public Base_14269aaa0 {
    char unk08[0x215d0];
    Member_14269aaa0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14269aaa0();
};

// src: PDB 1.10.155
HttpRequest_14269aaa0::~HttpRequest_14269aaa0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14269aaa0

// @f4 0x14269aaf0
// ??1?$vector@VCdpChunk@bnet@@V?$StdAllocator@VCdpChunk@bnet@@@_impl@2@@std@@QEAA@XZ
namespace f4m_14269ab00 {
void std_vector_Tidy();

void std_vector_dtor(void)
{
    std_vector_Tidy();
    return;
}
}   // namespace f4m_14269ab00

// @f4 0x14269ab00
// ??1CdpChunk@bnet@@QEAA@XZ
namespace f4m_14269ab10 {
extern void (*DAT_1465a34c0)(void* block);
struct Object_14269ab10 {
    char pad00[0x10];
    void* block;  // 10
    void* end;    // 18
    void* limit;  // 20
};

// Frees the block through the function at 0x1465a34c0 and clears the three pointers.
void bnet_CdpChunk_dtor(Object_14269ab10* object)
{
    if (object->block) {
        DAT_1465a34c0(object->block);
        object->block = 0;
        object->end = 0;
        object->limit = 0;
    }
}
}   // namespace f4m_14269ab10

// @f4 0x14269ab30
// ??1CdpFileInfoRequest@bnet@@UEAA@XZ
namespace f4m_14269ab40 {
struct Member_14269ab40 {
    ~Member_14269ab40();   // 0x14260c2a0
};

struct Base_14269ab40 {
    virtual ~Base_14269ab40();   // 0x14260c030
};

struct HttpRequest_14269ab40 : public Base_14269ab40 {
    char unk08[0x215d0];
    Member_14269ab40 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14269ab40();
};

// src: PDB 1.10.155
HttpRequest_14269ab40::~HttpRequest_14269ab40() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14269ab40

// @f4 0x14269ab90
// ??1CdpFileInfoResult@bnet@@QEAA@XZ
namespace f4m_14269aba0 {

extern void (*DAT_1465a34c0)(void*);

// The elements: the storage part has its own cleanup, which also runs when clearing them fails.
struct ElementStorage;
void impl_FixedVector_ClearStaticBuffer(ElementStorage* range);
void std_vector_clear(ElementStorage* range);
void std_vector_Tidy(ElementStorage* range);

struct ElementStorage
{
    ~ElementStorage() { std_vector_Tidy(this); }

    void* first;
    void* last;
    void* limit;
};

struct CdpChunkVector
{
    __forceinline ~CdpChunkVector()
    {
        if (storage.first == storage.last)
            impl_FixedVector_ClearStaticBuffer(&storage);
        else
            std_vector_clear(&storage);
        size = 0;
    }

    ElementStorage storage;
    uint64_t size;
};

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
template <class T>
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    T* first;
    T* last;
    T* limit;
};

struct Url;
struct Hash;
struct Name;

struct CdpFileInfoResult
{
    ~CdpFileInfoResult();

    char gap0[0x10];
    HeapVector<Name> field10;
    char gap28[0x68];
    HeapVector<Hash> field90;
    char gapA8[0x88];
    HeapVector<Url> field130;
    char gap148[0x48];
    CdpChunkVector chunks;      // +0x190
};

CdpFileInfoResult::~CdpFileInfoResult()
{
}

}   // namespace f4m_14269aba0

// @f4 0x14269ac60
// ??4CdpChunk@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_14269ac70 {
struct Data_14269ac70
{
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    uint64_t unk18;    
    uint8_t unk20;     
};

struct Holder_14269ac70
{
    uint64_t unk00;        
    uint64_t unk08;        
    Data_14269ac70 data;   
};

extern "C" void std_vector_op_assign(Data_14269ac70* destination, Data_14269ac70* source);
extern "C" void detail_FixedString_Append_3(Data_14269ac70* destination, uint8_t* source, uint64_t length);

static inline void resetData_14269ac70(Data_14269ac70* data)
{
    data->unk18 = 0;
    (&data->unk20)[0] = 0;
    data->unk08 = data->unk00;
}

Holder_14269ac70* bnet_CdpChunk_op_assign(Holder_14269ac70* destination, Holder_14269ac70* source)
{
    Data_14269ac70* sourceData = &source->data;

    destination->unk00 = source->unk00;
    destination->unk08 = source->unk08;

    Data_14269ac70* destinationData = &destination->data;
    resetData_14269ac70(destinationData);

    if ((sourceData->unk10 - sourceData->unk00) != 0)
    {
        std_vector_op_assign(destinationData, sourceData);
        destinationData->unk18 = sourceData->unk18;
    }
    else
    {
        detail_FixedString_Append_3(destinationData, &sourceData->unk20, sourceData->unk18);
    }

    resetData_14269ac70(sourceData);

    return destination;
}
}   // namespace f4m_14269ac70

// @f4 0x14269ad90
// ??Y?$FixedString@_W$0PNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_14269ada0 {
namespace bnet
{
namespace _impl
{
namespace _detail
{

// Callee detail_FixedString_Append_4 logs "Appending FixedString with nullptr"
// and appends count wchar_t elements from data to this string.
extern "C" void detail_FixedString_Append_4(struct FixedStringW2000* apString, const wchar_t* apData, size_t uiCount);

struct FixedStringW2000
{
    wchar_t* begin;
    wchar_t* cur;
    wchar_t* end;
    size_t len;
    wchar_t inlineBuf[2000];

    size_t Capacity() const
    {
        return end - begin;
    }

    size_t Length() const
    {
        return len;
    }

    const wchar_t* Data() const
    {
        return Capacity() > 0 ? begin : inlineBuf;
    }

    // src: STRING "Appending FixedString with nullptr"
    FixedStringW2000& detail_FixedString_op_add(const FixedStringW2000& other);
};

FixedStringW2000& FixedStringW2000::detail_FixedString_op_add(const FixedStringW2000& other)
{
    detail_FixedString_Append_4(this, other.Data(), other.Length());
    return *this;
}

}  // namespace _detail
}  // namespace _impl
}  // namespace bnet
}   // namespace f4m_14269ada0

// @f4 0x14269adf0
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_14269ae00 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14269ae00 {
    ~Member_14269ae00();   // 0x14260c2a0
};

struct Base_14269ae00 {
    virtual ~Base_14269ae00();   // 0x14260c030
};

struct HttpRequest_14269ae00 : public Base_14269ae00 {
    char unk08[0x215d0];
    Member_14269ae00 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14269ae00() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14269ae00(HttpRequest_14269ae00* p, unsigned int flags) {
    p->HttpRequest_14269ae00::~HttpRequest_14269ae00();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14269ae00

// @f4 0x14269ae70
// ??_GCdpChunk@bnet@@QEAAPEAXI@Z
namespace f4m_14269ae80 {
extern void (*DAT_1465a34c0)(void* block);
struct Object_14269ae80 {
    char pad00[0x10];
    void* first;  // 10
    void* last;   // 18
    void* end;    // 20
};
void op_delete(void* memory);

// Frees the object's block (through the function at 0x1465a34c0), freeing the object when flags bit 0 is set.
Object_14269ae80* FUN_14269ae70(Object_14269ae80* object, uint32_t flags)
{
    if (object->first) {
        DAT_1465a34c0(object->first);
        object->first = 0;
        object->last = 0;
        object->end = 0;
    }
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_14269ae80

// @f4 0x14269aec0
// ??_GCdpFileInfoRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14269aed0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14269aed0 {
    ~Member_14269aed0();   // 0x14260c2a0
};

struct Base_14269aed0 {
    virtual ~Base_14269aed0();   // 0x14260c030
};

struct HttpRequest_14269aed0 : public Base_14269aed0 {
    char unk08[0x215d0];
    Member_14269aed0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14269aed0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14269aed0(HttpRequest_14269aed0* p, unsigned int flags) {
    p->HttpRequest_14269aed0::~HttpRequest_14269aed0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14269aed0

// @f4 0x14269af40
// ??_GCdpFileInfoResult@bnet@@QEAAPEAXI@Z
namespace f4m_14269af50 {
void bnet_CdpFileInfoResult_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14269af40(void* apArg1, int apArg2)
{
    bnet_CdpFileInfoResult_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14269af50

// @f4 0x14269b480
// ?CopyStaticToDynamic@?$FixedVector@VCdpChunk@bnet@@$04$00V?$StdAllocator@VCdpChunk@bnet@@@_impl@2@@_impl@bnet@@AEAAX_K@Z
namespace f4m_14269b490 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

extern void (*DAT_1465a34c0)(void*);

extern "C" void std_vector_Reallocate_2(void* self, size_t count);
extern "C" void std_vector_push_back_2(void* self, void* slot);

struct Slot_14269b490 {
    void* data00;
    void* finish00;
    void* capacity00;
};

struct Pool_14269b490 {
    void* begin;
    void* end;
    void* limit;
    size_t slotCount;
    Slot_14269b490 slots[1];
};

extern "C" void impl_FixedVector_CopyStaticToDynamic_2(Pool_14269b490* self, size_t count)
{
    size_t capacity = (static_cast<char*>(self->limit) - static_cast<char*>(self->begin)) / 0x70;
    if (capacity < count) {
        if (count > 0x249249249249249ULL)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_2(self, count);
    }

    for (size_t i = 0; i < self->slotCount; ++i)
        std_vector_push_back_2(self, reinterpret_cast<char*>(self) + 0x20 + i * 0x70);

    size_t j = 0;
    if (self->slotCount > 0) {
        Slot_14269b490* slot = reinterpret_cast<Slot_14269b490*>(reinterpret_cast<char*>(self) + 0x30);
        do {
            if (slot->data00) {
                DAT_1465a34c0(slot->data00);
                slot->data00 = 0;
                slot->finish00 = 0;
                slot->capacity00 = 0;
            }
            slot = reinterpret_cast<Slot_14269b490*>(reinterpret_cast<char*>(slot) + 0x70);
            ++j;
        } while (j < self->slotCount);
    }
}
}   // namespace f4m_14269b490

// @f4 0x14269b560
// ?ExtractChunkInfoFromChunkNode@CdpFileInfoRequest@bnet@@AEAA?AW4BNetError@2@AEBVElementNode@2@AEAVCdpChunk@2@@Z
namespace f4m_14269b570 {
extern "C" int bnet_ElementNode_GetString(void* json, const char* key, void* out);
extern "C" void bnet_JsonSubString_CopyTo_2(void* out, void* src);
extern "C" int bnet_ElementNode_GetInteger(void* json, const char* key, void* out);
extern "C" const char DAT_14306b784[];
extern "C" const char DAT_14306b788[];
extern "C" const char DAT_14306b858[];
extern "C" const char DAT_14306b868[];
extern "C" const char DAT_14306b888[];
extern "C" const char DAT_142d21438[];

struct Cls_14269b570 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30(const char* msg);
};

struct Out_14269b570 {
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" uint64_t bnet_CdpFileInfoRequest_ExtractChunkInfoFromChunkNode(Cls_14269b570* self, void* json, Out_14269b570* out)
{
    uint64_t buf[2];
    buf[0] = 0;
    buf[1] = 0;
    if (bnet_ElementNode_GetString(json, DAT_14306b784, buf) != 0) {
        self->Unk30(DAT_14306b788);
        return 0x2000000000005ULL;
    }
    bnet_JsonSubString_CopyTo_2(buf, reinterpret_cast<uint8_t*>(out) + 0x10);
    int chunkSize;
    if (bnet_ElementNode_GetInteger(json, DAT_14306b858, &chunkSize) != 0) {
        self->Unk30(DAT_14306b868);
        return 0x2000000000005ULL;
    }
    int cs = chunkSize;
    if (cs < 0) {
        self->Unk30(DAT_14306b888);
        return 0x2000000000006ULL;
    }
    out->unk00 = static_cast<uint64_t>(cs);
    int index;
    if (bnet_ElementNode_GetInteger(json, DAT_142d21438, &index) != 0) {
        self->Unk30("\"index\" not found in Json");
        return 0x2000000000005ULL;
    }
    int idx = index;
    if (idx < 0) {
        self->Unk30("Negative \"index\" found in Json");
        return 0x2000000000006ULL;
    }
    out->unk08 = static_cast<uint64_t>(idx);
    return 0;
}
}   // namespace f4m_14269b570

// @f4 0x14269bf40
// ?_Reallocate@?$vector@VCdpChunk@bnet@@V?$StdAllocator@VCdpChunk@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_14269bf50 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);

namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString {
public:
    C* first;
    C* last;
    C* limit;
    size_t size;
    C local[N];
    FixedString(FixedString&& source);

    ~FixedString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }

};
}
template<size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString : public _detail::FixedString<char,N,Grow,Terminate,Alloc> {
    typedef _detail::FixedString<char,N,Grow,Terminate,Alloc> Base;
public:
    FixedString(FixedString&& other) : Base(std::move(other)) {}
};
}}
typedef bnet::_impl::FixedString<64,true,true,bnet::_impl::StdAllocator<char> > NameString;

struct RecordWithName {
    unsigned long long field0;
    unsigned long long field8;
    NameString value;
};
typedef RecordWithName Element;
static_assert(sizeof(Element) == 112, "record stride");
namespace bnet { namespace _impl {
template<class T> class StdAllocator : public std::allocator<T> {
public:
    template<class U> struct rebind { typedef StdAllocator<U> other; };
};
}}
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<Element> > RangeAllocator;
Element* std_Uninit_move(Element* first, Element* last, Element* out,
                       RangeAllocator& alloc, Element*, std::_Nonscalar_ptr_iterator_tag);
inline Element* MoveRange(Element* first, Element* last, Element* out) {
    RangeAllocator alloc;
    std::_Nonscalar_ptr_iterator_tag tag;
    return std_Uninit_move(first, last, out, alloc, nullptr, tag);
}
struct Vector_14269bf50 {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate_2(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_14269bf50::std_vector_Reallocate_2(size_t count) {
    Element* replacement = static_cast<Element*>(impl_Memory_s_allocator(count * sizeof(Element)));
    try {
        MoveRange(first,last,replacement);
    } catch (...) {
        DAT_1465a34c0(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        DAT_1465a34c0(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace f4m_14269bf50

// @f4 0x14269c040
// ?_Reserve@?$vector@VCdpChunk@bnet@@V?$StdAllocator@VCdpChunk@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_14269c050 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_14269c050 {
    char data[0x70];
};
struct Vector_14269c050 {
    Element_14269c050* first;
    Element_14269c050* last;
    Element_14269c050* end;
};
size_t std_vector_Grow_to(Vector_14269c050* vector, size_t count);
void std_vector_Reallocate_2(Vector_14269c050* vector, size_t capacity);

// Makes room for count more 0x70-byte elements (growth from std_vector_Grow_to, reallocation by std_vector_Reallocate_2).
void std_vector_Reserve_2(Vector_14269c050* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x249249249249249 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_2(vector, std_vector_Grow_to(vector, size + count));
    }
}
}   // namespace f4m_14269c050

// @f4 0x14269c1a0
// ?_Xlen@?$vector@VCdpChunk@bnet@@V?$StdAllocator@VCdpChunk@bnet@@@_impl@2@@std@@IEBAXXZ
namespace f4m_14269c1b0 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14269c1b0

// @f4 0x14269c1e0
// ?append@?$FixedString@D$0BAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD@Z
namespace f4m_14269c1f0 {
void detail_FixedString_Append_2(void* apThis);

void* detail_FixedString_append(void* apThis)
{
	detail_FixedString_Append_2(apThis);
	return apThis;
}
}   // namespace f4m_14269c1f0

// @f4 0x14269c200
// ?append@?$FixedString@D$0BAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_14269c210 {
void detail_FixedString_Append_5(void* apThis);

void* detail_FixedString_append_2(void* apThis)
{
	detail_FixedString_Append_5(apThis);
	return apThis;
}
}   // namespace f4m_14269c210

// @f4 0x14269c220
// ?append@?$FixedString@D$0GA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_14269c230 {
void detail_FixedString_Append(void* apThis);

void* detail_FixedString_append_3(void* apThis)
{
	detail_FixedString_Append(apThis);
	return apThis;
}
}   // namespace f4m_14269c230

// @f4 0x14269c300
// ?clear@?$FixedVector@VCdpChunk@bnet@@$04$00V?$StdAllocator@VCdpChunk@bnet@@@_impl@2@@_impl@bnet@@QEAAXXZ
namespace f4m_14269c310 {
void impl_FixedVector_ClearStaticBuffer();
void std_vector_clear(void* a1);

void impl_FixedVector_clear(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        impl_FixedVector_ClearStaticBuffer();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        std_vector_clear(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}
}   // namespace f4m_14269c310

// @f4 0x14269c340
// ?clear@?$vector@VCdpChunk@bnet@@V?$StdAllocator@VCdpChunk@bnet@@@_impl@2@@std@@QEAAXXZ
namespace f4m_14269c350 {
extern void* DAT_1465a34c0;

struct PooledItem_14269c350 {
    uint64_t unk00;         
    uint64_t unk08;         
    void* handle;           
    uint64_t unk18;         
    uint64_t unk20;         
    uint64_t unk28;         
    uint64_t unk30;         
    uint64_t unk38;         
    uint64_t unk40;         
    uint64_t unk48;         
    uint64_t unk50;         
    uint64_t unk58;         
    uint64_t unk60;         
    uint64_t unk68;         
};

struct ItemPool_14269c350 {
    PooledItem_14269c350* begin;   
    PooledItem_14269c350* end;     
};

void std_vector_clear(ItemPool_14269c350* pool)
{
    PooledItem_14269c350* end = pool->end;
    PooledItem_14269c350* item = pool->begin;

    if (item != end)
    {
        do
        {
            if (item != nullptr && item->handle != nullptr)
            {
                ((void (*)(void*))DAT_1465a34c0)(item->handle);
                item->handle = nullptr;
                item->unk18 = 0;
                item->unk20 = 0;
            }
            item = (PooledItem_14269c350*)((char*)item + 0x70);
        } while (item != end);

        pool->begin = pool->begin;
    }
    pool->end = pool->begin;
}
}   // namespace f4m_14269c350

// @f4 0x14269c3c0
// ?construct@?$StdAllocator@VCdpChunk@bnet@@@_impl@bnet@@QEAAXPEAVCdpChunk@3@$$QEAV43@@Z
namespace f4m_14269c3d0 {
class FixedString
{
public:
    void* m_begin;
    void* m_end;
    void* m_cap;
    void* m_buffer;
    char m_inline[64];
    FixedString() { }
    FixedString(FixedString&& other);
};

void detail_FixedString_ctor(void* dst, void* src);

class CdpChunk
{
public:
    void* m_first;
    void* m_second;
    FixedString m_text;
    CdpChunk(CdpChunk&& other, CdpChunk* target)
    {
        if (target)
        {
            m_first = other.m_first;
            m_second = other.m_second;
            void* d = &m_text;
            void* s = &other.m_text;
            detail_FixedString_ctor(d, s);
        }
    }
};

// src: PC_PDB_2019 0x14269c3d0
void impl_StdAllocator_construct(void* self, CdpChunk* dst, CdpChunk& src)
{
    new (dst) CdpChunk(static_cast<CdpChunk&&>(src), dst);
}
}   // namespace f4m_14269c3d0

// @f4 0x14269c450
// ?destroy@?$StdAllocator@VCdpChunk@bnet@@@_impl@bnet@@QEAAXPEAVCdpChunk@3@@Z
namespace f4m_14269c460 {
extern void (*DAT_1465a34c0)(void* block);
struct Object_14269c460 {
    char pad00[0x10];
    void* first;  // 10
    void* last;   // 18
    void* end;    // 20
};

// Frees the object's block at +0x10 through the function at 0x1465a34c0 and clears it.
void impl_StdAllocator_destroy(void* self, Object_14269c460* object)
{
    if (object) {
        if (object->first) {
            DAT_1465a34c0(object->first);
            object->first = 0;
            object->last = 0;
            object->end = 0;
        }
    }
}
}   // namespace f4m_14269c460

// @f4 0x14269c590
// ?push_back@?$FixedVector@PEBVElementNode@bnet@@$00$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAAX$$QEAPEBVElementNode@3@@Z
namespace f4m_14269c5a0 {
extern void impl_FixedVector_CopyStaticToDynamic_3(void* self, uint64_t newCap);
extern void std_vector_push_back_3(void* self, const uint64_t* val);

void impl_FixedVector_push_back(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x1) {
            impl_FixedVector_CopyStaticToDynamic_3(self, nextCount);
            std_vector_push_back_3(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back_3(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace f4m_14269c5a0

// @f4 0x14269c610
// ?push_back@?$vector@VCdpChunk@bnet@@V?$StdAllocator@VCdpChunk@bnet@@@_impl@2@@std@@QEAAX$$QEAVCdpChunk@bnet@@@Z
namespace f4m_14269c620 {
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString {
public:
    C* first;
    C* last;
    C* limit;
    size_t size;
    C local[N];
    FixedString(FixedString&& source);
};
}
template<size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString : public _detail::FixedString<char,N,Grow,Terminate,Alloc> {
    typedef _detail::FixedString<char,N,Grow,Terminate,Alloc> Base;
public:
    FixedString(FixedString&& other) : Base(std::move(other)) {}
};
}}
typedef bnet::_impl::FixedString<64,true,true,bnet::_impl::StdAllocator<char> > NameString;

struct NameRecord {
    unsigned long long field0;
    unsigned long long field8;
    NameString name;
    NameRecord(NameRecord&& source)
        : field0(source.field0), field8(source.field8), name(std::move(source.name)) {}
};
static_assert(sizeof(NameRecord) == 112, "record stride");
typedef NameRecord Element;
class NameRecordVector {
public:
    Element* first;
    Element* last;
    Element* limit;

    void std_vector_Reserve_2(size_t extra);
    void std_vector_push_back_2(Element&& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void NameRecordVector::std_vector_push_back_2(Element&& entry)
{
    std::allocator<Element> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            std_vector_Reserve_2(1);
        std::allocator_traits<std::allocator<Element> >::construct(allocator, last, std::move(first[index]));
    } else {
        if (last == limit)
            std_vector_Reserve_2(1);
        std::allocator_traits<std::allocator<Element> >::construct(allocator, last, std::move(entry));
    }
    ++last;
}
}   // namespace f4m_14269c620

// @f4 0x14269c700
// ?reserve@?$FixedVector@PEBVElementNode@bnet@@$00$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAAX_K@Z
namespace f4m_14269c710 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_14269c710 {
    char data[0x8];
};
struct Vector_14269c710 {
    Element_14269c710* first;
    Element_14269c710* last;
    Element_14269c710* end;
};
void std_vector_Reallocate(Vector_14269c710* vector, size_t count);

// Reserves room for count 0x8-byte elements.
inline void Reserve_14269c710(Vector_14269c710* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, count);
    }
}

// Grows the vector when count exceeds its capacity (1 when empty).
void impl_FixedVector_reserve(Vector_14269c710* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 1;
    if (count > capacity) {
        Reserve_14269c710(vector, count);
    }
}
}   // namespace f4m_14269c710

// @f4 0x14269c760
// ?reserve@?$vector@VCdpChunk@bnet@@V?$StdAllocator@VCdpChunk@bnet@@@_impl@2@@std@@QEAAX_K@Z
namespace f4m_14269c770 {
// A 0x70-byte vector element.
struct VectorItem
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

// The three pointers of a std::vector of those elements.
struct VectorItemList
{
    VectorItem* first;
    VectorItem* last;
    VectorItem* end;

    void std_vector_Reallocate_2(size_t count);
    void std_vector_reserve(size_t count);
};

// Grows the storage to hold at least count elements (std::vector::reserve).
void VectorItemList::std_vector_reserve(size_t count)
{
    if (static_cast<size_t>(end - first) < count) {
        if (static_cast<size_t>(-1) / sizeof(VectorItem) < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_2(count);
    }
}
}   // namespace f4m_14269c770

// @f4 0x14269c7c0
// ?resize@?$FixedVector@VCdpChunk@bnet@@$04$00V?$StdAllocator@VCdpChunk@bnet@@@_impl@2@@_impl@bnet@@QEAAX_K@Z
namespace f4m_14269c7d0 {
namespace bnet
{
struct CdpChunk
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
};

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

typedef std::vector<bnet::CdpChunk, bnet::_impl::StdAllocator<bnet::CdpChunk> > ChunkVec;

struct ChunkVector : ChunkVec
{
    void std_vector_clear();
    void std_vector_Destroy(bnet::CdpChunk* first, bnet::CdpChunk* last);
    void std_vector_Reserve_2(size_t count);
    void std_vector_resize(size_t _Newsize);
};

extern void (*DAT_1465a34c0)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    DAT_1465a34c0(ptr);
}

struct FixedString64Slot
{
    std::vector<char, bnet::_impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[64];

    FixedString64Slot() : m_length(0) { m_buffer[0] = 0; m_dynamicBuffer.clear(); }
};

struct CdpChunkSlot
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    FixedString64Slot m_name;

    CdpChunkSlot() : unk00(0), unk08(0) {}
};

struct FixedChunkVector5 : ChunkVector
{
    unsigned __int64 m_size;
    unsigned char m_buffer[560];

    void impl_FixedVector_CopyStaticToDynamic_2(size_t count);
    void impl_FixedVector_resize(size_t _Newsize);
};

void FixedChunkVector5::impl_FixedVector_resize(size_t _Newsize)
{
    if (this->_Myfirst != this->_Mylast)
    {
        std_vector_resize(_Newsize);
        m_size = size();
        return;
    }
    if (_Newsize > m_size)
    {
        if (_Newsize > 5)
        {
            impl_FixedVector_CopyStaticToDynamic_2(_Newsize);
            std_vector_resize(_Newsize);
            m_size = size();
            return;
        }
        for (size_t i = m_size; i < _Newsize; ++i)
            ::new ((void*)&((CdpChunkSlot*)m_buffer)[i]) CdpChunkSlot();
        m_size = _Newsize;
    }
    else
    {
        for (size_t i = _Newsize; i < m_size; ++i)
            ((CdpChunkSlot*)m_buffer)[i].~CdpChunkSlot();
        m_size = _Newsize;
    }
}
}   // namespace f4m_14269c7d0

// @f4 0x14269c930
// ?resize@?$vector@VCdpChunk@bnet@@V?$StdAllocator@VCdpChunk@bnet@@@_impl@2@@std@@QEAAX_K@Z
namespace f4m_14269c940 {
namespace bnet
{
struct CdpChunk
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
};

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

typedef std::vector<bnet::CdpChunk, bnet::_impl::StdAllocator<bnet::CdpChunk> > ChunkVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::CdpChunk> > ChunkAlloc;

bnet::CdpChunk* std_Move(bnet::CdpChunk* first, bnet::CdpChunk* last, bnet::CdpChunk* dest,
                              std::_Nonscalar_ptr_iterator_tag tag);
void std_Uninit_def_fill_n(bnet::CdpChunk* first, size_t count, ChunkAlloc& al, bnet::CdpChunk* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

inline void UninitializedDefaultFillN(bnet::CdpChunk* first, size_t count, ChunkAlloc& al)
{
    std_Uninit_def_fill_n(first, count, al, std::_Val_type(first), std::_Ptr_cat(first, first));
}

struct ChunkVector : ChunkVec
{
    void std_vector_clear();
    void std_vector_Destroy(bnet::CdpChunk* first, bnet::CdpChunk* last);
    void std_vector_Reserve_2(size_t count);
    void std_vector_Tidy();
    void std_vector_resize(size_t _Newsize);
};

// src: reasoned (std::vector<bnet::CdpChunk, StdAllocator>::resize with _Tidy std_vector_Tidy on unwind)
void ChunkVector::std_vector_resize(size_t _Newsize)
{
    if (_Newsize < size())
    {
        bnet::CdpChunk* newLast = this->_Myfirst + _Newsize;
        if (newLast == this->_Myfirst)
            std_vector_clear();
        else if (newLast != this->_Mylast)
        {
            bnet::CdpChunk* ptr = std_Move(this->_Mylast, this->_Mylast, newLast, std::_Ptr_cat(this->_Mylast, newLast));
            std_vector_Destroy(ptr, this->_Mylast);
            this->_Mylast = ptr;
        }
    }
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        std_vector_Reserve_2(_Newsize - size());
        try
        {
            UninitializedDefaultFillN(this->_Mylast, _Newsize - size(), _Alval);
        }
        catch (...)
        {
            std_vector_Tidy();
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace f4m_14269c940
