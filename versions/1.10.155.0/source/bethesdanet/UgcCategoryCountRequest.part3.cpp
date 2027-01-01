#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>
#include <vector>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <type_traits>
#include <utility>
#include <stdexcept>
#include <xmemory>
#include <string.h>

// @f4 0x142624bf0
// ??$CopyTo@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_142624c00 {
struct CharRange
{
    const char* data;
    size_t      length;
};

struct OutputBuffer;

size_t impl_StringUtil_UTF16toUTF8(const char* text, uint32_t length, OutputBuffer* output); // decodes "\uXXXX", returns chars used
char   bnet_JsonSubString_GetSpecialChar(unsigned char escaped);                                      // maps an escape letter to its char
void   detail_FixedString_Append(OutputBuffer* output, const char* text, size_t length);

inline void AppendChar(OutputBuffer* output, char character)
{
    detail_FixedString_Append(output, &character, 1);
}

// Copies the text to the output, resolving backslash escapes.
void bnet_JsonSubString_CopyTo(const CharRange* text, OutputBuffer* output)
{
    bool escaped = false;
    const char* current = text->data;
    const char* end = current + text->length;
    for (; current != end; ++current)
    {
        char character;
        if (escaped)
        {
            if (*current == 'u')
            {
                current += impl_StringUtil_UTF16toUTF8(current - 1, 6, output) - 2;
                escaped = false;
                continue;
            }
            escaped = false;
            character = bnet_JsonSubString_GetSpecialChar(*current);
        }
        else
        {
            character = *current;
            if (character == '\\')
            {
                escaped = true;
                continue;
            }
        }
        AppendChar(output, character);
    }
}
}   // namespace f4m_142624c00

// @f4 0x142624ca0
// ??$Create@V?$FixedVector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@$0CI@$00V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@
namespace f4m_142624cb0 {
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
}   // namespace f4m_142624cb0

// @f4 0x142624ce0
// ??$Delete@V?$FixedVector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@$0CI@$00V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@
namespace f4m_142624cf0 {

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

struct CleanupNode
{
    __forceinline ~CleanupNode()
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

void impl_Memory_Delete(CleanupNode* node)
{
    if (!node)
        return;
    node->~CleanupNode();
    DAT_1465a34c0(node);
}

}   // namespace f4m_142624cf0

// @f4 0x142624d30
// ??$Deleter@V?$FixedVector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@$0CI@$00V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@
namespace f4m_142624d40 {
// Deletes a std::vector-based bnet container: empties the vector, clears the count, destroys it, then frees the block.
extern void (*DAT_1465a34c0)(void* p); // bnet free function

void std_vector_Tidy(void* v); // std::vector::~vector

struct Vector_142624d40
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void std_vector_clear(); // std::vector::clear
    ~Vector_142624d40() { std_vector_Tidy(this); }
};

struct Obj_142624d40
{
    Vector_142624d40 items;
    unsigned __int64 count;
    ~Obj_142624d40();
};

void impl_FixedVector_ClearStaticBuffer(Obj_142624d40* self);

inline Obj_142624d40::~Obj_142624d40()
{
    if (items.empty())
        impl_FixedVector_ClearStaticBuffer(this);
    else
        items.std_vector_clear();
    count = 0;
}

void impl_Memory_Deleter(Obj_142624d40* p)
{
    if (p)
    {
        p->~Obj_142624d40();
        DAT_1465a34c0(p);
    }
}
}   // namespace f4m_142624d40

// @f4 0x142624d80
// ??$GetElementNodeArray@V?$FixedVector@PEBVElementNode@bnet@@$0EA@$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@@ElementNode@bnet@@QEBA?AW4ErrorCode@01@PEBDAEAV?$FixedVector@PEBVElemen
namespace f4m_142624d90 {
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
struct _142626480_Holder {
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
        inline void FixedVector<const ElementNode*, 64, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 64) {
                    reinterpret_cast<_142626480_Holder*>(this)->ReserveAndCopy(newSize);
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
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 64, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 64, true, _impl::StdAllocator<const ElementNode*> >& out) const {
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
}   // namespace f4m_142624d90

// @f4 0x142624f50
// ??$New@V?$FixedVector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@$0CI@$00V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_im
namespace f4m_142624f60 {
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

// Allocates a 0x1060-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block_142692c40* impl_Memory_New()
{
    void* memory = impl_Memory_s_allocator(0x1060);
    return memory ? InitBlock_142692c40(static_cast<Block_142692c40*>(memory)) : 0;
}
}   // namespace f4m_142624f60

// @f4 0x142624fa0
// ??$PlacementDelete@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_imp
namespace f4m_142624fb0 {
struct OwnedBlock_142624fb0
{
    void* data;       
    void* unk08;      
    void* unk10;      
};

extern void (*DAT_1465a34c0)(void*);

void impl_Memory_PlacementDelete(OwnedBlock_142624fb0* block)
{
    if (block != nullptr)
    {
        if (block->data != nullptr)
        {
            DAT_1465a34c0(block->data);
            block->data = nullptr;
            block->unk08 = nullptr;
            block->unk10 = nullptr;
        }
    }
}
}   // namespace f4m_142624fb0

// @f4 0x142624ff0
// ??$PlacementNew@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_imp
namespace f4m_142625000 {
namespace bnet { namespace _impl {

template <class T> class StdAllocator {};

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(FixedString&& other);
    char data[0x60];
};

}

typedef _detail::FixedString<char, 64, 1, 1, StdAllocator<char> > Str64;

struct Entry
{
    Entry(Entry&& other) : name((Str64&&)other.name), id(other.id) {}
    Str64 name;
    uint32_t id;
};

// src: PC_PDB_2019 0x142625000
Entry* impl_Memory_PlacementNew(Entry* where, Entry& src)
{
    return ::new (where) Entry((Entry&&)src);
}

}}
}   // namespace f4m_142625000

// @f4 0x142625040
// ??$SetData@V?$UniquePtr@V?$FixedVector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@$0CI@$00V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D
namespace f4m_142625050 {
// Move-assign a payload-and-destroyer pair into this object and release the
// pair the argument was holding. src: reasoned name (34 byte-identical copies)

struct Inner142625050 {
    void* object;                 // 0x00
    void (*destroy)(void*);       // 0x08
};

struct Outer142625050 {
    uint64_t unknown0;            // 0x00
    uint64_t unknown8;            // 0x08
    bool     hasValue;            // 0x10
    uint32_t unknown14;           // 0x14
    Inner142625050 inner;         // 0x18
};

void bnet_Callback_SetData(Outer142625050* self, Inner142625050* other)
{
    self->hasValue = true;

    Inner142625050& mine = self->inner;
    void (*selfDestroy)(void*) = mine.destroy;
    void (*otherDestroy)(void*) = other->destroy;
    Inner142625050* src = other;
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
}   // namespace f4m_142625050

// @f4 0x142625090
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@V?$FixedVector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@$0CI@$00V?$StdAllocator@V?$Count@V?$Fixed
namespace f4m_1426250a0 {
namespace bnet {

class BaseTarget_1426250a0 {};
class DerivedSource_1426250a0 : public BaseTarget_1426250a0 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426250a0> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_1426250a0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426250a0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426250a0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426250a0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426250a0>(static_cast<bnet::BaseTarget_1426250a0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426250a0

// @f4 0x1426250c0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@V?$FixedVector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@$0CI@$00V?$StdAllocator@V?$Count@V?$Fixed
namespace f4m_1426250d0 {
struct Request1426250d0;
// The completion callback.
void impl_Memory_Deleter_2(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request1426250d0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426250d0 {
    Request1426250d0* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_2 as its callback.
Request1426250d0* Request1426250d0::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_2, context, 0);
    return this;
}
}   // namespace f4m_1426250d0

// @f4 0x142625390
// ??$_Fn@V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@@_impl@bnet@@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@
namespace f4m_1426253a0 {
struct ArrayBuffer
{
    void* data;
    uint64_t unknown008;
    uint64_t unknown010;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void std_Alloc_destroy_Fn(void* object, void* context, ArrayBuffer* buffer)
{
    if (buffer != NULL)
    {
        if (buffer->data != NULL)
        {
            DAT_1465a34c0(buffer->data);
            buffer->data = NULL;
            buffer->unknown008 = 0;
            buffer->unknown010 = 0;
        }
    }
}
}   // namespace f4m_1426253a0

// @f4 0x1426253c0
// ??$_Fn@V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@@_impl@bnet@@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@
namespace f4m_1426253d0 {
namespace bnet { namespace _impl {
template <class T> class StdAllocator { };
namespace _detail {
template <class C, int N, int A, int B, class Al>
class FixedString
{
public:
    FixedString(FixedString&& other);
    char buf[0x60];
};
}
}}

typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > FS;

struct W : public FS
{
    int len;
    W(W&& o) : FS(static_cast<FS&&>(o)), len(o.len) {}
};

void std_Alloc_construct_Fn(void* a, void* b, W* dest, W* src)
{
    new (dest) W(static_cast<W&&>(*src));
}
}   // namespace f4m_1426253d0

// @f4 0x142625430
// ??$_Umove@PEAPEBVElementNode@bnet@@@?$vector@PEBVElementNode@bnet@@V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@std@@IEAAPEAPEBVElementNode@bnet@@PEAPEBV23@00@Z
namespace f4m_142625440 {
struct Allocator_142625440 {};
struct NonscalarTag_142625440 {};
void** std_Uninit_move(void** first, void** last, void** dest, Allocator_142625440& al, void** valueType, NonscalarTag_142625440 tag);
struct Vector_142625440
{
    void** std_vector_Umove(void** first, void** last, void** dest);
};
// STL-style _Uninitialized_copy wrapper: stateless allocator, _Val_type null pointer and an empty iterator tag.
void** Vector_142625440::std_vector_Umove(void** first, void** last, void** dest)
{
    Allocator_142625440 al;
    return std_Uninit_move(first, last, dest, al, (void**)0, NonscalarTag_142625440());
}
}   // namespace f4m_142625440

// @f4 0x142625460
// ??$_Umove@PEAV?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@@?$vector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@V?$StdA
namespace f4m_142625470 {
struct Tag
{
};
void std_Uninit_move_2(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_2(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_2(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_142625470

// @f4 0x1426254a0
// ??$_Uninit_move@PEAPEBVElementNode@bnet@@PEAPEBV12@V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@PEBV12@@std@@YAPEAPEBVElementNode@bnet@@PEAPEBV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@PEBVElementNode@
namespace f4m_1426254b0 {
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
}   // namespace f4m_1426254b0

// @f4 0x1426254e0
// ??$_Uninit_move@PEAPEBVElementNode@bnet@@PEAPEBV12@V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@PEBV12@@std@@YAPEAPEBVElementNode@bnet@@PEAPEBV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@PEBVElementNode@
namespace f4m_1426254f0 {
struct NonscalarPtrIteratorTag {};

void* std_Uninit_move(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_1426254f0(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_1426254f0

// @f4 0x142625500
// ??$_Uninit_move@PEAV?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@PEAV12@V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@b
namespace f4m_142625510 {
// src: PC_PDB_2019 0x14258dec0
namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

namespace _detail {
template <class C, int N, bool A, bool B, class Al>
class FixedString {
public:
    __int64 data[12];
    FixedString(FixedString&& other);
    ~FixedString();
};
}

// src: PDB 1.10.155
template <int N, bool A, bool B, class Al>
class FixedString : public _detail::FixedString<char, N, A, B, Al> {
    typedef _detail::FixedString<char, N, A, B, Al> Base;
public:
    FixedString(FixedString&& other) : Base(static_cast<Base&&>(other)) {}
};
}

// src: PDB 1.10.155
template <class T>
class Count {
public:
    T value;
    int count;

    Count(Count&& other) : value(static_cast<T&&>(other.value)), count(other.count) {}
};
}

typedef bnet::_impl::FixedString<64, true, true, bnet::_impl::StdAllocator<char> > Str;
typedef bnet::Count<Str> Entry;

// src: PDB 1.10.155
namespace std {
template <class Alloc> struct _Wrap_alloc;
struct _Nonscalar_ptr_iterator_tag {};
}

typedef bnet::_impl::StdAllocator<Entry> Alloc;
typedef std::_Wrap_alloc<Alloc> EntryAllocator;

// src: reasoned from destruction of the constructed prefix
extern "C" void std_Wrap_alloc_destroy(EntryAllocator* allocator, Entry* entry);

inline void construct(Entry* where, Entry&& entry)
{
    ::new (static_cast<void*>(where)) Entry(static_cast<Entry&&>(entry));
}

// src: PDB 1.10.155
// The name std::_Uninit_move is shared by another copy of this specialization.
Entry* std_Uninit_move_2(Entry* first, Entry* last, Entry* dest, EntryAllocator& al,
                     Entry*, std::_Nonscalar_ptr_iterator_tag)
{
    Entry* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            construct(dest, static_cast<Entry&&>(*first));
    } catch (...) {
        for (; next != dest; ++next)
            std_Wrap_alloc_destroy(&al, next);
        throw;
    }
    return dest;
}
}   // namespace f4m_142625510

// @f4 0x142625570
// ??$_Uninitialized_move@PEAPEBVElementNode@bnet@@PEAPEBV12@U?$_Wrap_alloc@V?$StdAllocator@PEBVElementNode@bnet@@@_impl@bnet@@@std@@@std@@YAPEAPEBVElementNode@bnet@@PEAPEBV12@00AEAU?$_Wrap_alloc@V?$StdA
namespace f4m_142625580 {
struct Entry;
struct EntryAllocator;
struct ElementwiseCopy {};

Entry** std_Uninit_move(Entry* const* first, Entry* const* last, Entry** destination,
                      EntryAllocator& allocator, Entry** iteratorTag, ElementwiseCopy category);

Entry** std_Uninitialized_move(Entry* const* first, Entry* const* last, Entry** destination,
                      EntryAllocator& allocator)
{
    return std_Uninit_move(first, last, destination, allocator, 0, ElementwiseCopy());
}
}   // namespace f4m_142625580

// @f4 0x142625590
// ??$_Uninitialized_move@PEAV?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@PEAV12@U?$_Wrap_alloc@V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@
namespace f4m_1426255a0 {
// std_Uninitialized_move_2: passes its four arguments on to std_Uninit_move_2 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426255a0 {
};

void std_Uninit_move_2(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426255a0 a_tag);

void std_Uninitialized_move_2(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426255a0 tag;
    std_Uninit_move_2(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426255a0

// @f4 0x142625610
// ??$construct@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@V12@@?$_Wrap_alloc@V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_
namespace f4m_142625620 {
namespace bnet { namespace _impl {
template <class T> class StdAllocator { };
namespace _detail {
template <class C, int N, int A, int B, class Al>
class FixedString
{
public:
    FixedString(FixedString&& other);
    char buf[0x60];
};
}
}}

typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > FS;

struct W : public FS
{
    int len;
    W(W&& o) : FS(static_cast<FS&&>(o)), len(o.len) {}
};

void std_Wrap_alloc_construct(void* a, W* dest, W* src)
{
    new (dest) W(static_cast<W&&>(*src));
}
}   // namespace f4m_142625620

// @f4 0x142625660
// ??$construct@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@V12@@?$allocator_traits@V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bne
namespace f4m_142625670 {
namespace bnet { namespace _impl {
template <class T> class StdAllocator { char pad; };
namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString {
public:
    FixedString(FixedString&& other);
    char data[0x60];
};
} } }

typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > Str64;

struct Entry_142625670 {
    Str64 name;
    int value;
    Entry_142625670(Entry_142625670& o) : name((Str64&&)o.name), value(o.value) {}
};

void std_allocator_traits_construct(void* self, Entry_142625670* dst, Entry_142625670& src)
{
    new (dst) Entry_142625670(src);
}
}   // namespace f4m_142625670

// @f4 0x1426256d0
// ??$destroy@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@@?$_Wrap_alloc@V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@b
namespace f4m_1426256e0 {
extern void* DAT_1465a34c0;

void std_Wrap_alloc_destroy(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace f4m_1426256e0

// @f4 0x142625700
// ??$destroy@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@@?$allocator_traits@V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_i
namespace f4m_142625710 {
extern void* DAT_1465a34c0;

void std_allocator_traits_destroy(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace f4m_142625710

// @f4 0x1426257a0
// ??0?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_1426257b0 {
struct TextStorage
{
    void* buffer;
    void* cursor;
    void* capacityEnd;
    size_t length;
    char inlineText[0x40];
};

struct TextRecord : TextStorage
{
    uint32_t format;

    TextRecord* bnet_Count_ctor(TextRecord& source);
};

TextStorage* detail_FixedString_ctor(TextStorage* destination, TextStorage& source);

TextRecord* TextRecord::bnet_Count_ctor(TextRecord& source)
{
    detail_FixedString_ctor(this, source);
    format = source.format;
    return this;
}
}   // namespace f4m_1426257b0

// @f4 0x142625840
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@$0CI@$00V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$0
namespace f4m_142625850 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_142625850;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_142625850* self, size_t cap);
void std_vector_push_back(SmallVec_142625850* self, const char* const* val);

struct SmallVec_142625850 {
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

struct CbSlot_142625850 {
    uint8_t unk00[0x18];
    ~CbSlot_142625850();
};

struct CbBase_142625850 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142625850 Clone() const;
};

struct Member215d8_142625850;
void impl_JsonBuilder_ctor(Member215d8_142625850* self);
struct Member215d8_142625850 {
    uint8_t unk00[0x1070];
    Member215d8_142625850() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_142625850();
};

struct HttpRequestBase_142625850;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_142625850* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142625850 {
    virtual ~HttpRequestBase_142625850();
    uint8_t unk08[0x1158];
    SmallVec_142625850 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142625850(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142625ff0 { void AddUserAgentHeader(const void* globalInfo); };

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

template <class Cb>
class HttpRequest : public HttpRequestBase_142625850 {
public:
    Member215d8_142625850 m_215d8;
    CbSlot_142625850 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::Count<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > >, 40, 1, bnet::_impl::StdAllocator<bnet::Count<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > >> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7)
    : HttpRequestBase_142625850(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142625ff0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_142625850

// @f4 0x142625b50
// ??1?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@QEAA@XZ
namespace f4m_142625b60 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_Count_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142625b60

// @f4 0x142625b80
// ??1?$FixedVector@PEBVElementNode@bnet@@$0EA@$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_142625b90 {
struct BufferStorage
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;
    size_t size;
};

extern void (*DAT_1465a34c0)(void* buffer);

void impl_FixedVector_dtor(BufferStorage* storage)
{
    uint8_t* buffer = storage->begin;
    if (buffer != storage->end)
    {
        storage->end = buffer;
    }
    storage->size = 0;
    if (buffer)
    {
        DAT_1465a34c0(buffer);
        storage->begin = 0;
        storage->end = 0;
        storage->capacityEnd = 0;
    }
}
}   // namespace f4m_142625b90

// @f4 0x142625bd0
// ??1?$FixedVector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@$0CI@$00V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bn
namespace f4m_142625be0 {
// The heap part of a small-buffer array of 0x68-byte elements.
struct HeapPart_FUN_142626e50 {
    void* pBegin;
    void* pEnd;
    void* pCapacity;

    ~HeapPart_FUN_142626e50();
    void std_vector_clear();  // destroys the elements, keeps the storage
};

// A small-buffer array: elements live in the heap part once it is used, otherwise inline.
struct HeapHolder : HeapPart_FUN_142626e50 {
    ~HeapHolder() {}
};

struct SmallArray_FUN_142625be0 {
    HeapHolder heap;
    uint64_t uiInlineCount;

    ~SmallArray_FUN_142625be0();
    void impl_FixedVector_ClearStaticBuffer();  // destroys the inline elements
};

SmallArray_FUN_142625be0::~SmallArray_FUN_142625be0()
{
    if (heap.pBegin == heap.pEnd)
        impl_FixedVector_ClearStaticBuffer();
    else
        heap.std_vector_clear();
    uiInlineCount = 0;
}
}   // namespace f4m_142625be0

// @f4 0x142625c10
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@$0CI@$00V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$0
namespace f4m_142625c20 {
struct Member_142625c20 {
    ~Member_142625c20();   // 0x14260c2a0
};

struct Base_142625c20 {
    virtual ~Base_142625c20();   // 0x14260c030
};

struct HttpRequest_142625c20 : public Base_142625c20 {
    char unk08[0x215d0];
    Member_142625c20 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142625c20();
};

// src: PDB 1.10.155
HttpRequest_142625c20::~HttpRequest_142625c20() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142625c20

// @f4 0x142625c70
// ??1?$UniquePtr@V?$Callback@V?$UniquePtr@V?$FixedVector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@$0CI@$00V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V
namespace f4m_142625c80 {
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
}   // namespace f4m_142625c80

// @f4 0x142625cb0
// ??1?$UniquePtr@V?$FixedVector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@$0CI@$00V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bn
namespace f4m_142625cc0 {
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
}   // namespace f4m_142625cc0

// @f4 0x142625cf0
// ??1?$vector@PEBVElementNode@bnet@@V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@std@@QEAA@XZ
namespace f4m_142625d00 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142625d00

// @f4 0x142625d20
// ??1?$vector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@@_
namespace f4m_142625d30 {
void std_vector_Tidy();

void std_vector_dtor_2(void)
{
    std_vector_Tidy();
    return;
}
}   // namespace f4m_142625d30

// @f4 0x142625d30
// ??1UgcCategoryCountRequest@bnet@@UEAA@XZ
namespace f4m_142625d40 {
struct Member_142625d40 {
    ~Member_142625d40();   // 0x14260c2a0
};

struct Base_142625d40 {
    virtual ~Base_142625d40();   // 0x14260c030
};

struct HttpRequest_142625d40 : public Base_142625d40 {
    char unk08[0x215d0];
    Member_142625d40 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142625d40();
};

// src: PDB 1.10.155
HttpRequest_142625d40::~HttpRequest_142625d40() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142625d40

// @f4 0x142625d90
// ??4?$UniquePtr@V?$FixedVector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@$0CI@$00V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bn
namespace f4m_142625da0 {
struct CallbackOwnedPointer142625da0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142625da0* MoveCallbackOwnedPointer_142625da0(CallbackOwnedPointer142625da0* destination, CallbackOwnedPointer142625da0* source)
{
    const CallbackOwnedPointer142625da0::Release sourceRelease = source->release;
    const CallbackOwnedPointer142625da0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142625da0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142625da0

// @f4 0x142625e30
// ??_G?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@QEAAPEAXI@Z
namespace f4m_142625e40 {
extern "C" void op_delete(void* ptr);
extern "C" void* DAT_1465a34c0;

struct FUN_142622ef0_Struct
{
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" FUN_142622ef0_Struct* FUN_142625e30(FUN_142622ef0_Struct* self, uint32_t flags)
{
    void* ptr = self->unk00;
    if (ptr != nullptr)
    {
        typedef void (*FreeFunc)(void*);
        FreeFunc freeFunc = reinterpret_cast<FreeFunc>(DAT_1465a34c0);
        freeFunc(ptr);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    if ((flags & 1) != 0)
    {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_142625e40

// @f4 0x142625e80
// ??_G?$FixedVector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@$0CI@$00V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@b
namespace f4m_142625e90 {
extern void impl_FixedVector_ClearStaticBuffer(void*);
extern void std_vector_clear(void*);
extern void std_vector_Tidy(void*);

struct SBase {
    ~SBase() {
        std_vector_Tidy(this);
    }
};

struct S : SBase {
    void* f0;
    void* f8;
    void* f10;
    void* f18;

    ~S() {
        if (f0 == f8) {
            impl_FixedVector_ClearStaticBuffer(this);
        } else {
            std_vector_clear(this);
        }
        f18 = nullptr;
    }
};

void* FUN_142625e80(S* self, uint32_t flags) {
    self->~S();
    if (flags & 1) {
        ::operator delete(self);
    }
    return self;
}
}   // namespace f4m_142625e90

// @f4 0x142625ee0
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@$0CI@$00V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$
namespace f4m_142625ef0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142625ef0 {
    ~Member_142625ef0();   // 0x14260c2a0
};

struct Base_142625ef0 {
    virtual ~Base_142625ef0();   // 0x14260c030
};

struct HttpRequest_142625ef0 : public Base_142625ef0 {
    char unk08[0x215d0];
    Member_142625ef0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142625ef0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142625ef0(HttpRequest_142625ef0* p, unsigned int flags) {
    p->HttpRequest_142625ef0::~HttpRequest_142625ef0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142625ef0

// @f4 0x142625f60
// ??_GUgcCategoryCountRequest@bnet@@UEAAPEAXI@Z
namespace f4m_142625f70 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142625f70 {
    ~Member_142625f70();   // 0x14260c2a0
};

struct Base_142625f70 {
    virtual ~Base_142625f70();   // 0x14260c030
};

struct HttpRequest_142625f70 : public Base_142625f70 {
    char unk08[0x215d0];
    Member_142625f70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142625f70() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142625f70(HttpRequest_142625f70* p, unsigned int flags) {
    p->HttpRequest_142625f70::~HttpRequest_142625f70();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142625f70

// @f4 0x142626b50
// ?_Reallocate@?$vector@PEBVElementNode@bnet@@V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_142626b60 {
// Reallocates a vector of pointers to hold exactly the requested capacity, moving the existing elements into the
// new block through the module's allocation hooks (std::vector::_Reallocate shape).

extern "C" void* (*impl_Memory_s_allocator)(size_t byteCount); // allocation hook
extern "C" void (*DAT_1465a34c0)(void* block);       // free hook

struct PointerAllocator
{
    void** allocate(size_t count) { return (void**)impl_Memory_s_allocator(count * sizeof(void*)); }
    void deallocate(void** block, size_t) { DAT_1465a34c0(block); }
};

struct MoveIteratorTag
{
};

inline MoveIteratorTag PointerCategory(void**, void**)
{
    return MoveIteratorTag();
}

// Uninitialized move of [first, last) into dest; returns the end of the destination range.
void** std_Uninit_move(void** first, void** last, void** dest, PointerAllocator& allocator, void** valueType,
                     MoveIteratorTag category);

struct PointerVector
{
    void** first;
    void** last;
    void** end;

    void std_vector_Reallocate(size_t newCapacity);
};

void PointerVector::std_vector_Reallocate(size_t newCapacity)
{
    PointerAllocator allocator;
    void** newBlock = allocator.allocate(newCapacity);
    try
    {
        std_Uninit_move(first, last, newBlock, allocator, (void**)0, PointerCategory(first, newBlock));
    }
    catch (...)
    {
        allocator.deallocate(newBlock, newCapacity);
        throw;
    }
    size_t oldSize = last - first;
    if (first != 0)
        allocator.deallocate(first, end - first);
    end = newBlock + newCapacity;
    last = newBlock + oldSize;
    first = newBlock;
}
}   // namespace f4m_142626b60

// @f4 0x142626be0
// ?_Reallocate@?$vector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@
namespace f4m_142626bf0 {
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

namespace bnet {
template<class T> struct Count {
    T value;
    unsigned int count;
    Count(Count&& source) : value(std::move(source.value)), count(source.count) {}
};
}
typedef bnet::Count<NameString> Element;
static_assert(sizeof(Element) == 104, "counted name stride");
struct StringAllocator {};
struct MoveTag {};
Element* std_Uninit_move_2(Element* first, Element* last,
    Element* destination, StringAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    StringAllocator alloc;
    MoveTag tag;
    return std_Uninit_move_2(begin,end,out,alloc,nullptr,tag);
}
struct Vector_142626bf0 {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate_2(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_142626bf0::std_vector_Reallocate_2(size_t count) {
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
}   // namespace f4m_142626bf0

// @f4 0x142626ce0
// ?_Reserve@?$vector@PEBVElementNode@bnet@@V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_142626cf0 {
namespace std {
__declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*);
}

struct FUN_142626cf0_Vector {
    void** first;
    void** last;
    void** end;

    size_t size() const { return last - first; }
    size_t capacity() const { return end - first; }
    size_t max_size() const { return 0x1fffffffffffffff; }
    size_t unused() const { return end - last; }
    size_t grow_to(size_t count) const
    {
        size_t cap = capacity();
        cap = max_size() - cap / 2 < cap ? 0 : cap + cap / 2;
        if (cap < count) {
            cap = count;
        }
        return cap;
    }
};

void std_vector_Reallocate(FUN_142626cf0_Vector* vector, size_t capacity);

// vector::_Reserve: ensures room for count more elements, growing by half at least.
void std_vector_Reserve(FUN_142626cf0_Vector* vector, size_t count)
{
    if (vector->unused() < count) {
        if (vector->max_size() - vector->size() < count) {
            std::_Xlength_error("vector<T> too long");
        } else {
            std_vector_Reallocate(vector, vector->grow_to(vector->size() + count));
        }
    }
}
}   // namespace f4m_142626cf0

// @f4 0x142626d70
// ?_Reserve@?$vector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@b
namespace f4m_142626d80 {
// std::vector<bnet::Count<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>>,bnet::_impl::StdAllocator<bnet::Count<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>>>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector {
    // bnet::Count<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>>,bnet::_impl::StdAllocator<bnet::Count<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>>>: 104 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[104];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate_2(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_2(std_vector_Grow_to(size() + count));
    }
}
}   // namespace f4m_142626d80

// @f4 0x142626e10
// ?_Tidy@?$vector@PEBVElementNode@bnet@@V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@std@@IEAAXXZ
namespace f4m_142626e20 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_Tidy_2(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142626e20

// @f4 0x142626f00
// ?_Xlen@?$vector@PEBVElementNode@bnet@@V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@std@@IEBAXXZ
namespace f4m_142626f10 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142626f10

// @f4 0x142626f20
// ?_Xlen@?$vector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet
namespace f4m_142626f30 {
// std_vector_Xlen_2: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_2()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142626f30

// @f4 0x142626f80
// ?append@?$FixedString@D$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_142626f90 {
void detail_FixedString_Append(void* apThis);

void* detail_FixedString_append(void* apThis)
{
	detail_FixedString_Append(apThis);
	return apThis;
}
}   // namespace f4m_142626f90

// @f4 0x1426270d0
// ?clear@?$FixedVector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@$0CI@$00V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_imp
namespace f4m_1426270e0 {
struct BufferWriter
{
    char* begin;
    char* end;
    char* capacityEnd;
    size_t pendingCount;
};

void impl_FixedVector_ClearStaticBuffer(BufferWriter* writer);
void std_vector_clear(BufferWriter* writer);

void impl_FixedVector_clear(BufferWriter* writer)
{
    if (writer->begin == writer->end)
    {
        impl_FixedVector_ClearStaticBuffer(writer);
        writer->pendingCount = 0;
    }
    else
    {
        std_vector_clear(writer);
        writer->pendingCount = 0;
    }
}
}   // namespace f4m_1426270e0

// @f4 0x1426271b0
// ?construct@?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@@_impl@bnet@@QEAAXPEAV?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_i
namespace f4m_1426271c0 {
namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(FixedString&& other);
    void* buf[12];
};
}}}

typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > Str;

struct Entry_1426271c0
{
    Entry_1426271c0(Entry_1426271c0&& other) : str((Str&&)other.str), value(other.value) {}
    Str str;
    uint32_t value;
};

void impl_StdAllocator_construct(void* alloc, Entry_1426271c0* dest, Entry_1426271c0* src)
{
    new (dest) Entry_1426271c0((Entry_1426271c0&&)*src);
}
}   // namespace f4m_1426271c0

// @f4 0x142627270
// ?destroy@?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@@_impl@bnet@@QEAAXPEAV?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_imp
namespace f4m_142627280 {
extern void* DAT_1465a34c0;

void impl_StdAllocator_destroy(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace f4m_142627280

// @f4 0x142627370
// ?push_back@?$FixedVector@PEBVElementNode@bnet@@$0EA@$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAAX$$QEAPEBVElementNode@3@@Z
namespace f4m_142627380 {
extern void impl_FixedVector_CopyStaticToDynamic_2(void* self, uint64_t newCap);
extern void std_vector_push_back_2(void* self, const uint64_t* val);

void impl_FixedVector_push_back(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x40) {
            impl_FixedVector_CopyStaticToDynamic_2(self, nextCount);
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
}   // namespace f4m_142627380

// @f4 0x1426273f0
// ?push_back@?$FixedVector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@$0CI@$00V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@
namespace f4m_142627400 {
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

namespace bnet {
template<class T> struct Count {
    T value;
    unsigned int count;
    Count(Count&& source) : value(std::move(source.value)), count(source.count) {}
};
}
typedef bnet::Count<NameString> Element;
static_assert(sizeof(Element) == 104, "counted name stride");

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector {
public:
    void push_back(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class InlineCountVector {
public:
    void impl_FixedVector_CopyStaticToDynamic_3(size_t capacity);
    void impl_FixedVector_push_back_2(Element&& item);
private:
    bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[40];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void InlineCountVector::impl_FixedVector_push_back_2(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.push_back(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 40) {
            impl_FixedVector_CopyStaticToDynamic_3(required);
            dynamic.push_back(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace f4m_142627400

// @f4 0x1426274c0
// ?push_back@?$vector@PEBVElementNode@bnet@@V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@std@@QEAAX$$QEAPEBVElementNode@bnet@@@Z
namespace f4m_1426274d0 {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void std_vector_Reserve(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void std_vector_push_back_2(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            std_vector_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            std_vector_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace f4m_1426274d0

// @f4 0x142627550
// ?push_back@?$vector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@
namespace f4m_142627560 {
// src: reasoned from disassembly and VS2012 std::vector::push_back(value_type&&)

namespace bnet {
namespace _impl {
template <class T>
class StdAllocator : public std::allocator<T> {
public:
    StdAllocator() throw() {}
};

namespace _detail {
template <class Char, int N1, int N2, int N3, class Alloc>
class FixedString {
public:
    void* ptr;
    char pad[0x58];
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

template <class T>
struct Count {
    T value;
    unsigned int count;
    Count(Count&& o) : value((T&&)o.value), count(o.count) {}
};
}

typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > FixedString64;
typedef bnet::Count<FixedString64> Elem;
typedef bnet::_impl::StdAllocator<Elem> ElemAlloc;

class bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector {
public:
    Elem* _Myfirst;
    Elem* _Mylast;
    Elem* _Myend;

    void _Reserve(size_t _Count);

    bool _Inside(const Elem* _Ptr) const {
        return (_Ptr < _Mylast && _Myfirst <= _Ptr);
    }

    std::_Wrap_alloc<ElemAlloc> _Getal() const {
        return std::_Wrap_alloc<ElemAlloc>();
    }

    void push_back(Elem&& _Val);
};

void bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector::push_back(Elem&& _Val) {
    if (_Inside(&_Val)) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend)
            _Reserve(1);
        this->_Getal().construct(this->_Mylast,
            std::forward<Elem>(this->_Myfirst[_Idx]));
        ++_Mylast;
    } else {
        if (_Mylast == _Myend)
            _Reserve(1);
        this->_Getal().construct(this->_Mylast,
            std::forward<Elem>(_Val));
        ++_Mylast;
    }
}
}   // namespace f4m_142627560

// @f4 0x142627630
// ?reserve@?$FixedVector@PEBVElementNode@bnet@@$0EA@$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAAX_K@Z
namespace f4m_142627640 {
struct _142627640_Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall std_vector_Reallocate(void* v, size_t n);

struct _142627640_Vec {
    _142627640_Item* first;
    _142627640_Item* last;
    _142627640_Item* end;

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
        size_t minCap = (first != last) ? Cap() : 64;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct _142627640_Helper {
    // src: reasoned name
    static void EnsureVecCap_142627640(_142627640_Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void _142627640_Helper::EnsureVecCap_142627640(_142627640_Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace f4m_142627640

// @f4 0x142627690
// ?reserve@?$vector@PEBVElementNode@bnet@@V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@std@@QEAAX_K@Z
namespace f4m_1426276a0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector_14268a5c0 {
    void** first;
    void** last;
    void** end;
};
void std_vector_Reallocate(Vector_14268a5c0* vector, size_t count);

// Reserves room for count pointers.
void std_vector_reserve(Vector_14268a5c0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, count);
    }
}
}   // namespace f4m_1426276a0

// @f4 0x1426276d0
// ?reserve@?$vector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bn
namespace f4m_1426276e0 {
struct _1426276e0_Item {
    uint8_t data[0x68];
};

extern "C" void __fastcall std_vector_Reallocate_2(void* v, size_t n);


struct _1426276e0_Vec {
    _1426276e0_Item* first;
    _1426276e0_Item* last;
    _1426276e0_Item* end;

    // src: reasoned name
    void Reserve_1426276e0(size_t n);
};


// Reserves capacity for at least n elements if below current capacity.
void _1426276e0_Vec::Reserve_1426276e0(size_t n) {
    if (static_cast<size_t>(end - first) < n) {
        if (n > 0x276276276276276ull) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_2(this, n);
    }
}
}   // namespace f4m_1426276e0

// @f4 0x142627730
// ?reset@?$UniquePtr@V?$Callback@V?$UniquePtr@V?$FixedVector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@$0CI@$00V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00
namespace f4m_142627740 {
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
}   // namespace f4m_142627740

// @f4 0x142627770
// ?reset@?$UniquePtr@V?$FixedVector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@$0CI@$00V?$StdAllocator@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_imp
namespace f4m_142627780 {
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
}   // namespace f4m_142627780
