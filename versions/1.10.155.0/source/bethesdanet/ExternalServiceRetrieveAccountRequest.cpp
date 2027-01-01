#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include <atomic>
#include <memory>
#include <new>
#include <vector>
#include <utility>
#include <string.h>
#include <stddef.h>
#include <algorithm>
#include <cstring>
#include <xutility>
#include <stdexcept>

// @f4 0x1426629c0
// ??$CopyTo@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_1426629d0 {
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
}   // namespace f4m_1426629d0

// @f4 0x142662a70
// ??$CopyTo@V?$FixedString@$0EA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0EA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_142662a80 {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void detail_FixedString_Append_2(void* output, const char* bytes, unsigned int count);
size_t impl_StringUtil_UTF16toUTF8_2(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_2(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + impl_StringUtil_UTF16toUTF8_2(current - 1, 6, output);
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
        detail_FixedString_Append_2(output, &value, 1);
    }
}
}   // namespace f4m_142662a80

// @f4 0x142662b20
// ??$Create@V?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@_impl@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$FixedVector@VExternalId
namespace f4m_142662b30 {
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
}   // namespace f4m_142662b30

// @f4 0x142662b60
// ??$Delete@V?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@_impl@bnet@@@Memory@_impl@bnet@@SAXPEAV?$FixedVector@VExternalIdAccountInfo@bnet@@$03
namespace f4m_142662b70 {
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
}   // namespace f4m_142662b70

// @f4 0x142662b90
// ??$Deleter@V?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@_impl@bnet@@@Memory@_impl@bnet@@SAXPEAV?$FixedVector@VExternalIdAccountInfo@bnet@@$0
namespace f4m_142662ba0 {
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
}   // namespace f4m_142662ba0

// @f4 0x142662bc0
// ??$GetElementNodeArray@V?$FixedVector@PEBVElementNode@bnet@@$0CA@$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@@ElementNode@bnet@@QEBA?AW4ErrorCode@01@PEBDAEAV?$FixedVector@PEBVElemen
namespace f4m_142662bd0 {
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
struct _142666220_Holder {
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
        inline void FixedVector<const ElementNode*, 32, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 32) {
                    reinterpret_cast<_142666220_Holder*>(this)->ReserveAndCopy(newSize);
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
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 32, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 32, true, _impl::StdAllocator<const ElementNode*> >& out) const {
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
}   // namespace f4m_142662bd0

// @f4 0x142662d90
// ??$New@V?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@_impl@bnet@@_K@Memory@_impl@bnet@@SAPEAV?$FixedVector@VExternalIdAccountInfo@bnet@@$03$0
namespace f4m_142662da0 {
extern "C" { extern void* (*impl_Memory_s_allocator)(unsigned int); }
void impl_FixedVector_resize(void* apDst, void* apSrc);

struct Wrapper
{
    void* data;
};

struct NodeStorage
{
    NodeStorage() : f0(0), f1(0), f2(0) {}
    ~NodeStorage();

    void* f0;
    void* f1;
    void* f2;
};
struct Node : NodeStorage
{
    Node(void* src) : f3(0) { impl_FixedVector_resize(this, src); }
    void* f3;
    char remainder[0x2a0];
};

// src: PC_PDB_2019 0x142662da0
Node* impl_Memory_New(Wrapper* apSource)
{
    void* memory = impl_Memory_s_allocator(0x2c0);
    return new (memory) Node(apSource->data);
}
}   // namespace f4m_142662da0

// @f4 0x142662eb0
// ??$PlacementNew@VExternalIdAccountInfo@bnet@@V12@@Memory@_impl@bnet@@SAPEAVExternalIdAccountInfo@2@PEAX$$QEAV32@@Z
namespace f4m_142662ec0 {
namespace bnet_ExternalIdAccountInfo_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_ExternalIdAccountInfo_ctor::Entitlement* impl_Memory_PlacementNew(void* ptr, const bnet_ExternalIdAccountInfo_ctor::Entitlement& value)
{
    return ::new (ptr) bnet_ExternalIdAccountInfo_ctor::Entitlement(value);
}
}   // namespace f4m_142662ec0

// @f4 0x142662ee0
// ??$SetData@V?$UniquePtr@V?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@_impl@bnet@@@bnet@@@?$Callback@V?$UniquePtr@V?$FixedVector@VExternalIdA
namespace f4m_142662ef0 {
struct MovePair_142662ef0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_142662ef0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_142662ef0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_142662ef0 pair;

    void bnet_Callback_SetData(MovePair_142662ef0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_142662ef0::bnet_Callback_SetData(MovePair_142662ef0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_142662ef0

// @f4 0x142662fa0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@V?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo
namespace f4m_142662fb0 {
namespace bnet {

class BaseTarget_142662fb0 {};
class DerivedSource_142662fb0 : public BaseTarget_142662fb0 {};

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
bnet::UniquePtr<bnet::BaseTarget_142662fb0> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142662fb0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142662fb0*))
{
    bnet::UniquePtr<bnet::DerivedSource_142662fb0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142662fb0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142662fb0>(static_cast<bnet::BaseTarget_142662fb0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142662fb0

// @f4 0x142662fd0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@V?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo
namespace f4m_142662fe0 {
extern const char impl_Memory_Deleter_2[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_2, key, 0);
    return self;
}
}   // namespace f4m_142662fe0

// @f4 0x142663000
// ??$UTF16toUTF8@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@StringUtil@_impl@bnet@@SA_KQEBD_KAEAV?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@12@@Z
namespace f4m_142663010 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142663010

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void detail_FixedString_Append(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t impl_StringUtil_UTF16toUTF8(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                detail_FixedString_Append(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                detail_FixedString_Append(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                detail_FixedString_Append(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            detail_FixedString_Append(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_142663010

// @f4 0x142663180
// ??$UTF16toUTF8@V?$FixedString@$0EA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@StringUtil@_impl@bnet@@SA_KQEBD_KAEAV?$FixedString@$0EA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@12@@Z
namespace f4m_142663190 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142663190

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void detail_FixedString_Append_2(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t impl_StringUtil_UTF16toUTF8_2(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                detail_FixedString_Append_2(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                detail_FixedString_Append_2(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                detail_FixedString_Append_2(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            detail_FixedString_Append_2(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_142663190

// @f4 0x142663300
// ??$_Adjust_heap@PEAVExternalIdAccountInfo@bnet@@_JV12@@std@@YAXPEAVExternalIdAccountInfo@bnet@@_J1$$QEAV12@@Z
namespace f4m_142663310 {
// bnet heap free hook (StdAllocator::deallocate)
extern void (*DAT_1465a34c0)(void* ptr);

namespace bnet
{
	template <class T>
	class StdAllocator : public std::allocator<T>
	{
	public:
		template <class U> struct rebind { typedef StdAllocator<U> other; };
		StdAllocator() {}
		template <class U> StdAllocator(const StdAllocator<U>&) {}
		void deallocate(T* ptr, size_t) { DAT_1465a34c0(ptr); }
	};
}

// bnet::DynFixedString<40>: heap vector, length, inline buffer (0x48 bytes); Append is detail_FixedString_Append.
class DynFixedString_1425ab850
{
public:
	DynFixedString_1425ab850(const DynFixedString_1425ab850& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		detail_FixedString_Append(rhs.c_str(), rhs.size());
	}

	DynFixedString_1425ab850& operator=(const DynFixedString_1425ab850& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		detail_FixedString_Append(rhs.c_str(), rhs.size());
		return *this;
	}

	void detail_FixedString_Append(const char* text, size_t length);   // Append

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[40];                                      // 20
};

// bnet::DynFixedString<64> (0x60 bytes).
class DynFixedString_142665bb0
{
public:
	DynFixedString_142665bb0(const DynFixedString_142665bb0& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
	}

	DynFixedString_142665bb0& operator=(const DynFixedString_142665bb0& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
		return *this;
	}

	void Append(const char* text, size_t length);

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[64];                                      // 20
};

int impl_StringUtil_Compare(const char* lhs, const char* rhs);   // string compare

// Element of the heap (0xa8 bytes): two strings, ordered by the second.
struct StringPair_142663960
{
	bool operator<(const StringPair_142663960& rhs) const
	{
		return impl_StringUtil_Compare(second.c_str(), rhs.second.c_str()) < 0;
	}

	DynFixedString_1425ab850 first;     // 00
	DynFixedString_142665bb0 second;    // 48
};

// std::_Push_heap<StringPair*, ptrdiff_t, StringPair>
void std_Push_heap(StringPair_142663960* _First, ptrdiff_t _Hole, ptrdiff_t _Top, StringPair_142663960&& _Val);

// std::_Adjust_heap<StringPair*, ptrdiff_t, StringPair>: percolate _Hole to _Bottom, then push _Val, using operator<
void std_Adjust_heap(StringPair_142663960* _First, ptrdiff_t _Hole, ptrdiff_t _Bottom, StringPair_142663960&& _Val)
{
	ptrdiff_t _Top = _Hole;
	ptrdiff_t _Idx = 2 * _Hole + 2;

	for (; _Idx < _Bottom; _Idx = 2 * _Idx + 2)
	{	// move _Hole down to larger child
		if (*(_First + _Idx) < *(_First + (_Idx - 1)))
			--_Idx;
		*(_First + _Hole) = std::move(*(_First + _Idx)), _Hole = _Idx;
	}

	if (_Idx == _Bottom)
	{	// only child at bottom, move _Hole down to it
		*(_First + _Hole) = std::move(*(_First + (_Bottom - 1)));
		_Hole = _Bottom - 1;
	}
	std_Push_heap(_First, _Hole, _Top, std::move(_Val));
}
}   // namespace f4m_142663310

// @f4 0x142663600
// ??$_Fn@V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@bnet@@VExternalIdAccountInfo@3@V43@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@bnet@@PEAVExternalIdAcco
namespace f4m_142663610 {
// The element type; its constructor from another element is bnet_ExternalIdAccountInfo_ctor.
struct Element_142663610;

Element_142663610* bnet_ExternalIdAccountInfo_ctor(Element_142663610* a_this, Element_142663610& a_source);

struct Element_142663610
{
    void* m_unk00;

    Element_142663610(Element_142663610&& a_source) { bnet_ExternalIdAccountInfo_ctor(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator_142663610
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn(std::_Wrap_int, ElementAllocator_142663610&, Element_142663610* a_where, Element_142663610&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element_142663610(std::forward<Element_142663610>(a_value));
}
}   // namespace f4m_142663610

// @f4 0x142663b00
// ??$_Med3@PEAVExternalIdAccountInfo@bnet@@@std@@YAXPEAVExternalIdAccountInfo@bnet@@00@Z
namespace f4m_142663b10 {
uint64_t impl_StringUtil_Compare(uint64_t, uint64_t);
void std_swap(uint64_t, uint64_t);

void std_Med3(int64_t argument1,int64_t argument2,int64_t argument3)

{
  int value1;
  int64_t value2;
  int64_t value3;
  
  value3 = *(int64_t *)(argument1 + 0x48);
  if (*(int64_t *)(argument1 + 0x58) == value3) {
    value3 = argument1 + 0x68;
  }
  value2 = *(int64_t *)(argument2 + 0x48);
  if (*(int64_t *)(argument2 + 0x58) == value2) {
    value2 = argument2 + 0x68;
  }
  value1 = (int)(impl_StringUtil_Compare((uint64_t)(value2),(uint64_t)(value3)));
  if (value1 < 0) {
    std_swap((uint64_t)(argument2),(uint64_t)(argument1));
  }
  value3 = *(int64_t *)(argument2 + 0x48);
  if (*(int64_t *)(argument2 + 0x58) == value3) {
    value3 = argument2 + 0x68;
  }
  value2 = *(int64_t *)(argument3 + 0x48);
  if (*(int64_t *)(argument3 + 0x58) == value2) {
    value2 = argument3 + 0x68;
  }
  value1 = (int)(impl_StringUtil_Compare((uint64_t)(value2),(uint64_t)(value3)));
  if (value1 < 0) {
    std_swap((uint64_t)(argument3),(uint64_t)(argument2));
    value3 = *(int64_t *)(argument1 + 0x48);
    if (*(int64_t *)(argument1 + 0x58) == value3) {
      value3 = argument1 + 0x68;
    }
    value2 = *(int64_t *)(argument2 + 0x48);
    if (*(int64_t *)(argument2 + 0x58) == value2) {
      value2 = argument2 + 0x68;
    }
    value1 = (int)(impl_StringUtil_Compare((uint64_t)(value2),(uint64_t)(value3)));
    if (value1 < 0) {
      std_swap((uint64_t)(argument2),(uint64_t)(argument1));
    }
  }
  return;
}
}   // namespace f4m_142663b10

// @f4 0x142663ea0
// ??$_Pop_heap@PEAVExternalIdAccountInfo@bnet@@_JV12@@std@@YAXPEAVExternalIdAccountInfo@bnet@@00$$QEAV12@PEA_J@Z
namespace f4m_142663eb0 {
struct ElemA8 {
    uint8_t data[0xa8];
};

extern void bnet_ExternalIdAccountInfo_op_assign(void* a3, ElemA8* a1);
extern void std_Adjust_heap(ElemA8* a1, uint64_t zero, int64_t idx, void* a4);

void insert_a8(ElemA8* a1, ElemA8* a2, void* a3, void* a4) {
    bnet_ExternalIdAccountInfo_op_assign(a3, a1);
    std_Adjust_heap(a1, 0, a2 - a1, a4);
}
}   // namespace f4m_142663eb0

// @f4 0x142664070
// ??$_Push_heap@PEAVExternalIdAccountInfo@bnet@@_JV12@@std@@YAXPEAVExternalIdAccountInfo@bnet@@_J1$$QEAV12@@Z
namespace f4m_142664080 {
// bnet heap free hook (StdAllocator::deallocate)
extern void (*DAT_1465a34c0)(void* ptr);

namespace bnet
{
	template <class T>
	class StdAllocator : public std::allocator<T>
	{
	public:
		template <class U> struct rebind { typedef StdAllocator<U> other; };
		StdAllocator() {}
		template <class U> StdAllocator(const StdAllocator<U>&) {}
		void deallocate(T* ptr, size_t) { DAT_1465a34c0(ptr); }
	};
}

// bnet::DynFixedString<40>: heap vector, length, inline buffer (0x48 bytes); Append is detail_FixedString_Append.
class DynFixedString_1425ab850
{
public:
	DynFixedString_1425ab850(const DynFixedString_1425ab850& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		detail_FixedString_Append(rhs.c_str(), rhs.size());
	}

	DynFixedString_1425ab850& operator=(const DynFixedString_1425ab850& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		detail_FixedString_Append(rhs.c_str(), rhs.size());
		return *this;
	}

	void detail_FixedString_Append(const char* text, size_t length);   // Append

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[40];                                      // 20
};

// bnet::DynFixedString<64> (0x60 bytes).
class DynFixedString_142665bb0
{
public:
	DynFixedString_142665bb0(const DynFixedString_142665bb0& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
	}

	DynFixedString_142665bb0& operator=(const DynFixedString_142665bb0& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
		return *this;
	}

	void Append(const char* text, size_t length);

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[64];                                      // 20
};

int impl_StringUtil_Compare(const char* lhs, const char* rhs);   // string compare

// Element of the heap (0xa8 bytes): two strings, ordered by the second.
struct StringPair_142663960
{
	bool operator<(const StringPair_142663960& rhs) const
	{
		return impl_StringUtil_Compare(second.c_str(), rhs.second.c_str()) < 0;
	}

	DynFixedString_1425ab850 first;     // 00
	DynFixedString_142665bb0 second;    // 48
};

// std::_Push_heap<StringPair*, ptrdiff_t, StringPair>: percolate _Hole to _Top or where _Val belongs, using operator<
void std_Push_heap(StringPair_142663960* _First, ptrdiff_t _Hole, ptrdiff_t _Top, StringPair_142663960&& _Val)
{
	for (ptrdiff_t _Idx = (_Hole - 1) / 2;
		_Top < _Hole && *(_First + _Idx) < _Val;
		_Idx = (_Hole - 1) / 2)
	{	// move _Hole up to parent
		*(_First + _Hole) = std::move(*(_First + _Idx));
		_Hole = _Idx;
	}

	*(_First + _Hole) = std::move(_Val);
}
}   // namespace f4m_142664080

// @f4 0x1426641f0
// ??$_Sort@PEAVExternalIdAccountInfo@bnet@@_J@std@@YAXPEAVExternalIdAccountInfo@bnet@@0_J@Z
namespace f4m_142664200 {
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

struct FixedString40
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[40];
};

struct FixedString64
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[64];
};

struct ExternalIdAccountInfo
{
    FixedString40 m_accountId;
    FixedString64 m_externalId;
};
}

typedef bnet::ExternalIdAccountInfo AccountInfoT;

std::pair<AccountInfoT*, AccountInfoT*> std_Unguarded_partition(AccountInfoT* apFirst, AccountInfoT* apLast);
void std_Make_heap(AccountInfoT* apFirst, AccountInfoT* apLast, __int64* apDiff, AccountInfoT* apValue);
void std_Sort_heap(AccountInfoT* apFirst, AccountInfoT* apLast);
void std_Insertion_sort1(AccountInfoT* apFirst, AccountInfoT* apLast, AccountInfoT* apValue);

void std_Sort(AccountInfoT* apFirst, AccountInfoT* apLast, __int64 aiIdeal)
{
    __int64 iCount;
    for (; 32 < (iCount = apLast - apFirst) && 0 < aiIdeal;) {
        std::pair<AccountInfoT*, AccountInfoT*> kMid = std_Unguarded_partition(apFirst, apLast);
        aiIdeal /= 2;
        aiIdeal += aiIdeal / 2;
        if (kMid.first - apFirst < apLast - kMid.second) {
            std_Sort(apFirst, kMid.first, aiIdeal);
            apFirst = kMid.second;
        } else {
            std_Sort(kMid.second, apLast, aiIdeal);
            apLast = kMid.first;
        }
    }
    if (32 < iCount) {
        if (1 < apLast - apFirst)
            std_Make_heap(apFirst, apLast, 0, 0);
        std_Sort_heap(apFirst, apLast);
    } else if (1 < iCount) {
        std_Insertion_sort1(apFirst, apLast, 0);
    }
}
}   // namespace f4m_142664200

// @f4 0x142664390
// ??$_Sort_heap@PEAVExternalIdAccountInfo@bnet@@@std@@YAXPEAVExternalIdAccountInfo@bnet@@0@Z
namespace f4m_1426643a0 {
extern "C" void std_Pop_heap_0(void* a, void* b, uint32_t c);

extern "C" void std_Sort_heap(uint8_t* self, uint8_t* end)
{
    uint8_t* rbx = end;
    uint8_t* rsi = self;
    int64_t count = (int64_t)((end - self) / 0xa8);
    if (count > 1) {
        int64_t rdi = -static_cast<int64_t>(reinterpret_cast<uintptr_t>(self));
        do {
            std_Pop_heap_0(rsi, rbx, 0);
            rbx -= 0xa8;
            int64_t c2 = (static_cast<int64_t>(reinterpret_cast<uintptr_t>(rbx)) + rdi) / 0xa8;
            if (c2 <= 1) {
                break;
            }
        } while (true);
    }
}
}   // namespace f4m_1426643a0

// @f4 0x142664430
// ??$_Umove@PEAVExternalIdAccountInfo@bnet@@@?$vector@VExternalIdAccountInfo@bnet@@V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@std@@IEAAPEAVExternalIdAccountInfo@bnet@@PEAV23@00@Z
namespace f4m_142664440 {
struct Tag
{
};
void std_Uninit_move(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_142664440

// @f4 0x1426647c0
// ??$_Uninit_def_fill_n@PEAVExternalIdAccountInfo@bnet@@_KV?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@V12@@std@@YAXPEAVExternalIdAccountInfo@bnet@@_KAEAU?$_Wrap_alloc@V?$StdAllocator@VExternal
namespace f4m_1426647d0 {
extern void (*DAT_1465a34c0)(char*);

namespace bnet
{
    // Local names for the string storage and its fields are inferred.
    struct CharVector
    {
        char* pBegin;
        char* pEnd;
        char* pCapacityEnd;

        CharVector() : pBegin(0), pEnd(0), pCapacityEnd(0) {}
        ~CharVector()
        {
            if (pBegin)
            {
                DAT_1465a34c0(pBegin);
                pBegin = 0;
                pEnd = 0;
                pCapacityEnd = 0;
            }
        }
    };

    template <size_t Capacity>
    struct DynFixedString
    {
        CharVector storage;
        size_t uiLength;
        char acInline[Capacity];  // Inline string storage including the terminator.

        DynFixedString() : uiLength(0)
        {
            acInline[0] = '\0';
            storage.pEnd = storage.pBegin;
        }
    };

    // Name from RTTI (FixedVector<bnet::ExternalIdAccountInfo>); its vector code steps 0xa8 bytes per element.
    struct ExternalIdAccountInfo
    {
        DynFixedString<40> first;
        DynFixedString<64> second;
    };
}

void FUN_1426649e0(void* pAllocator, bnet::ExternalIdAccountInfo* pElement);

// src: reasoned name 0x1426647d0
void ConstructExternalIdAccountInfos(bnet::ExternalIdAccountInfo* pElement, size_t count,
                                     void* pAllocator)
{
    bnet::ExternalIdAccountInfo* pFirst = pElement;
    try
    {
        for (; count; --count, ++pElement)
            new (pElement) bnet::ExternalIdAccountInfo;
    }
    catch (...)
    {
        for (; pFirst != pElement; ++pFirst)
            FUN_1426649e0(pAllocator, pFirst);
        throw;
    }
}
}   // namespace f4m_1426647d0

// @f4 0x142664850
// ??$_Uninit_move@PEAVExternalIdAccountInfo@bnet@@PEAV12@V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@V12@@std@@YAPEAVExternalIdAccountInfo@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@VExt
namespace f4m_142664860 {
// src: PDB 1.10.155
namespace bnet {
    class ExternalIdAccountInfo {
        // src: reasoned from the account record stride and pointer alignment
        std::aligned_storage<0xa8, 8>::type storage;

    public:
        ExternalIdAccountInfo(const ExternalIdAccountInfo& other);
        ~ExternalIdAccountInfo();
    };

    namespace _impl {
        template <class T>
        class StdAllocator : public std::allocator<T> {
        public:
            template <class U>
            struct rebind {
                typedef StdAllocator<U> other;
            };

            void destroy(T* element) { FUN_1426649e0(this, element); }
        };
    }
}

using bnet::ExternalIdAccountInfo;
typedef bnet::_impl::StdAllocator<ExternalIdAccountInfo> AccountAllocator;

void bnet_ExternalIdAccountInfo_ctor(ExternalIdAccountInfo* dst, const ExternalIdAccountInfo* src);
void FUN_1426649e0(AccountAllocator* allocator, ExternalIdAccountInfo* element);

inline bnet::ExternalIdAccountInfo::ExternalIdAccountInfo(const ExternalIdAccountInfo& other)
{
    bnet_ExternalIdAccountInfo_ctor(this, &other);
}

// src: PDB 1.10.155
template ExternalIdAccountInfo* std::_Uninit_move<ExternalIdAccountInfo*, ExternalIdAccountInfo*,
    AccountAllocator, ExternalIdAccountInfo>(ExternalIdAccountInfo*, ExternalIdAccountInfo*,
    ExternalIdAccountInfo*, std::_Wrap_alloc<AccountAllocator>&, ExternalIdAccountInfo*,
    std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_142664860

// @f4 0x1426648c0
// ??$_Uninitialized_default_fill_n@PEAVExternalIdAccountInfo@bnet@@_KU?$_Wrap_alloc@V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVExternalIdAccountInfo@bnet@@_KAEAU?$_Wrap
namespace f4m_1426648d0 {
struct Tag
{
};
void std_Uninit_def_fill_n(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_default_fill_n(void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_def_fill_n(apA, apB, apC, 0, kTag);
}
}   // namespace f4m_1426648d0

// @f4 0x1426648e0
// ??$_Uninitialized_move@PEAVExternalIdAccountInfo@bnet@@PEAV12@U?$_Wrap_alloc@V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVExternalIdAccountInfo@bnet@@PEAV12@00AEAU?$_Wra
namespace f4m_1426648f0 {
// std_Uninitialized_move: passes its four arguments on to std_Uninit_move with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426648f0 {
};

void std_Uninit_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426648f0 a_tag);

void std_Uninitialized_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426648f0 tag;
    std_Uninit_move(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426648f0

// @f4 0x142664970
// ??$construct@VExternalIdAccountInfo@bnet@@V12@@?$_Wrap_alloc@V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@bnet@@@std@@QEAAXPEAVExternalIdAccountInfo@bnet@@$$QEAV23@@Z
namespace f4m_142664980 {
// src: PC_PDB_2019 0x142664980 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_ExternalIdAccountInfo_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_ExternalIdAccountInfo_ctor(this, &other); }
};

void std_Wrap_alloc_construct(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_142664980

// @f4 0x1426649a0
// ??$construct@VExternalIdAccountInfo@bnet@@V12@@?$allocator_traits@V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@bnet@@PEAVEx
namespace f4m_1426649b0 {
// std_allocator_traits_construct: constructs one value in storage the caller provides, the way
// an allocator's construct does: if the destination is non-null, placement-new
// a copy of the value there. The copy constructor is out of line at
// 0x142665030.
struct _FUN_142665030
{
    unsigned char mBytes[0x90];

    _FUN_142665030(const _FUN_142665030 &arOther);
};

void std_allocator_traits_construct(void *apAlloc, _FUN_142665030 *apPtr, const _FUN_142665030 &arValue)
{
    new (apPtr) _FUN_142665030(arValue);
}
}   // namespace f4m_1426649b0

// @f4 0x142664d10
// ??0?$FixedString@$0EA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_142664d20 {
// Copy constructor of a bnet dynamic string (unnamed in the symbol map): clears, then appends the source text.
class DynFixedString_142665bb0
{
public:
    DynFixedString_142665bb0(const DynFixedString_142665bb0& other);
    const char* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
    void Append(const char* text, unsigned __int64 length);
    std::vector<char> m_heap;
    volatile unsigned __int64 m_length;
    char m_inline[16];
};

DynFixedString_142665bb0::DynFixedString_142665bb0(const DynFixedString_142665bb0& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    Append(other.c_str(), length);
}
}   // namespace f4m_142664d20

// @f4 0x142664d90
// ??0?$FixedString@D$0EA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_142664da0 {
extern void (*DAT_1465a34c0)(void*);

struct Storage_142664da0
{
    Storage_142664da0() { memset(this, 0, offsetof(Storage_142664da0, local) + sizeof(local)); current = begin; }
    ~Storage_142664da0()
    {
        if (begin)
            DAT_1465a34c0(begin);
    }

    char* begin;        // 0x00
    char* current;      // 0x08
    char* limit;        // 0x10
    size_t length;      // 0x18
    char local[1];      // 0x20
};

struct DynFixedString_142665bb0 : Storage_142664da0
{
    DynFixedString_142665bb0(const DynFixedString_142665bb0& other);
    void Append(const char* text, size_t length);

    size_t size() const { return length; }
    size_t capacity() const { return limit - begin; }
    const char& operator[](size_t pos) const { return begin[pos]; }
    const char* c_str() const { return capacity() ? &(*this)[0] : local; }
};

DynFixedString_142665bb0::DynFixedString_142665bb0(const DynFixedString_142665bb0& other)
{
    length = 0;
    local[0] = 0;
    current = begin;
    Append(other.c_str(), other.size());
}
}   // namespace f4m_142664da0

// @f4 0x142664e30
// ??0?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@_impl@bnet@@QEAA@_K@Z
namespace f4m_142664e40 {
// src: PC_PDB_2019 0x142664e40
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_142664e40 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_142664e40(void* apFirst, void* apLast);
};

void impl_FixedVector_resize(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_142664e40::FixedVectorImpl_142664e40(void* apFirst, void* apLast)
{
	m_p3 = 0;
	impl_FixedVector_resize(this, apFirst, apLast);
}
}   // namespace f4m_142664e40

// @f4 0x142664e70
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@
namespace f4m_142664e80 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_142664e80;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_142664e80* self, size_t cap);
void std_vector_push_back(SmallVec_142664e80* self, const char* const* val);

struct SmallVec_142664e80 {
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

struct CbSlot_142664e80 {
    uint8_t unk00[0x18];
    ~CbSlot_142664e80();
};

struct CbBase_142664e80 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142664e80 Clone() const;
};

struct Member215d8_142664e80;
void impl_JsonBuilder_ctor(Member215d8_142664e80* self);
struct Member215d8_142664e80 {
    uint8_t unk00[0x1070];
    Member215d8_142664e80() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_142664e80();
};

struct HttpRequestBase_142664e80;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_142664e80* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142664e80 {
    virtual ~HttpRequestBase_142664e80();
    uint8_t unk08[0x1158];
    SmallVec_142664e80 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142664e80(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142665ad0 { void AddUserAgentHeader(const void* globalInfo); };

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
class ExternalIdAccountInfo;
template <class Cb>
class HttpRequest : public HttpRequestBase_142664e80 {
public:
    Member215d8_142664e80 m_215d8;
    CbSlot_142664e80 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142664e80& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::ExternalIdAccountInfo, 4, 1, bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142664e80& cb, bool a7)
    : HttpRequestBase_142664e80(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142665ad0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_142664e80

// @f4 0x142665020
// ??0ExternalIdAccountInfo@bnet@@QEAA@AEBV01@@Z
namespace f4m_142665030 {
// Bethesda.net client: copy constructor of a record holding two fixed-capacity strings (bnet::_impl::FixedString:
// heap overflow vector, length, local buffer). Each string starts empty and appends the other's text.
// The record type is unknown.

// src: reasoned (bnet fixed string whose Append is detail_FixedString_Append)
class DynFixedString_1425ab850
{
public:
    DynFixedString_1425ab850(const DynFixedString_1425ab850& arOther) : m_uiLength(0)
    {
        m_acBuffer[0] = 0;
        m_kHeap.clear();
        detail_FixedString_Append(arOther.c_str(), arOther.m_uiLength);
    }
    ~DynFixedString_1425ab850();

    const char* c_str() const { return m_kHeap.capacity() != 0 ? &m_kHeap[0] : m_acBuffer; }

    void detail_FixedString_Append(const char* apText, size_t auiLength);   // Append

    std::vector<char> m_kHeap;      // 00
    uint64_t m_uiLength;            // 18
    char m_acBuffer[0x28];          // 20
};

// src: reasoned (bnet fixed string whose Append is detail_FixedString_Append_3)
class DynFixedString_142665bb0
{
public:
    DynFixedString_142665bb0(const DynFixedString_142665bb0& arOther) : m_uiLength(0)
    {
        m_acBuffer[0] = 0;
        m_kHeap.clear();
        size_t uiLength = arOther.m_uiLength;
        Append(arOther.c_str(), uiLength);
    }
    ~DynFixedString_142665bb0();

    const char* c_str() const { return m_kHeap.capacity() != 0 ? &m_kHeap[0] : m_acBuffer; }

    void Append(const char* apText, size_t auiLength);

    std::vector<char> m_kHeap;      // 00
    uint64_t m_uiLength;            // 18
    char m_acBuffer[0x28];          // 20
};

// src: reasoned (the record; its copy constructor is the target, 0x14268ed30)
struct StringPair_142665030
{
    StringPair_142665030(const StringPair_142665030& arOther);

    DynFixedString_1425ab850 kFirst;     // 00
    DynFixedString_142665bb0 kSecond;    // 48
};

StringPair_142665030::StringPair_142665030(const StringPair_142665030& arOther) :
    kFirst(arOther.kFirst),
    kSecond(arOther.kSecond)
{
}
}   // namespace f4m_142665030

// @f4 0x142665360
// ??1?$FixedString@$0EA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_142665370 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_FixedString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142665370

// @f4 0x142665390
// ??1?$FixedString@D$0EA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_1426653a0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void detail_FixedString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426653a0

// @f4 0x1426653c0
// ??1?$FixedVector@PEBVElementNode@bnet@@$0CA@$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_1426653d0 {
struct OwnedBlock
{
    void* data;       
    void* end;        
    void* unk10;      
    void* capacity;   
};

extern void (*DAT_1465a34c0)(void*);

void impl_FixedVector_dtor_2(OwnedBlock* block)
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
}   // namespace f4m_1426653d0

// @f4 0x142665410
// ??1?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_142665420 {

extern void (*DAT_1465a34c0)(void*);

struct HeapVector;
// impl_FixedVector_dtor: destroy the live element range, then release the backing block.
// The catch keeps a cleared state if element destruction throws.
// src: the RTTI-named DestroyRange_14260f460 callee and the field layout of its element stride.
struct Elem_14260f460;
void impl_FixedVector_ClearStaticBuffer(HeapVector* self);
void std_vector_Destroy(HeapVector* self, Elem_14260f460* first, Elem_14260f460* last);

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            std_vector_Destroy(this, first, last);
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    Elem_14260f460* first;
    Elem_14260f460* last;
    Elem_14260f460* limit;
};

struct VectorState_14260bba0
{
    __forceinline ~VectorState_14260bba0()
    {
        Elem_14260f460* first = heap.first;
        Elem_14260f460* last = heap.last;
        if (first == last)
            impl_FixedVector_ClearStaticBuffer(&heap);
        else
        {
            std_vector_Destroy(&heap, first, last);
            heap.last = heap.first;
        }
        count = 0;
    }

    HeapVector heap;
    uint64_t count;
};

void impl_FixedVector_dtor(VectorState_14260bba0* self)
{
    self->~VectorState_14260bba0();
}

}   // namespace f4m_142665420

// @f4 0x142665490
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@
namespace f4m_1426654a0 {
extern void bnet_BaseHttpRequest_dtor(void* self);
extern void impl_JsonBuilder_dtor(void* member);

struct __declspec(novtable) HttpRequestBase {
    virtual void vfn0();
    ~HttpRequestBase() {
        bnet_BaseHttpRequest_dtor(this);
    }
    uint8_t pad08[0x215d0];
};

struct HttpRequestMember {
    ~HttpRequestMember() {
        impl_JsonBuilder_dtor(this);
    }
    uint8_t pad00[0x1070];
};

namespace bnet {
class ExternalIdAccountInfo;
class HttpResponseInfo;

namespace _impl {
template <typename T>
class StdAllocator {};

template <typename T, int N, int M, typename Alloc>
class FixedVector {};
} // namespace _impl

template <typename T>
class UniquePtr {};

template <typename T1, typename T2>
class Callback {};

template <typename CallbackT>
class HttpRequest : public HttpRequestBase {
public:
    HttpRequestMember member;
    void* callbackCtx;
    void (*callbackDestroy)(void*);

    virtual ~HttpRequest();
};
} // namespace bnet

// src: RTTI (vtable at 0x1426654b6)
template <>
bnet::HttpRequest<
    bnet::Callback<
        bnet::UniquePtr<
            bnet::_impl::FixedVector<
                bnet::ExternalIdAccountInfo,
                4,
                1,
                bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo>
            >
        >,
        bnet::HttpResponseInfo
    >
>::~HttpRequest() {
    if (callbackDestroy != 0) {
        callbackDestroy(callbackCtx);
    }
    callbackCtx = 0;
}
}   // namespace f4m_1426654a0

// @f4 0x1426654f0
// ??1?$UniquePtr@V?$Callback@V?$UniquePtr@V?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QE
namespace f4m_142665500 {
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
}   // namespace f4m_142665500

// @f4 0x142665530
// ??1?$UniquePtr@V?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@_impl@bnet@@@bnet@@QEAA@XZ
namespace f4m_142665540 {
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
}   // namespace f4m_142665540

// @f4 0x142665570
// ??1?$vector@VExternalIdAccountInfo@bnet@@V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@std@@QEAA@XZ
namespace f4m_142665580 {
extern void (*DAT_1465a34c0)(void* apMemory);
void std_vector_Destroy(void* apThis, void* apFirst, void* apLast);

void std_vector_dtor(void** apThis)
{
	if (apThis[0])
	{
		std_vector_Destroy(apThis, apThis[0], apThis[1]);
		DAT_1465a34c0(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace f4m_142665580

// @f4 0x1426655b0
// ??1ExternalIdAccountInfo@bnet@@QEAA@XZ
namespace f4m_1426655c0 {
extern void (*DAT_1465a34c0)(void*);

struct Object
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
    uint8_t unknown018[0x30];
    void* unknown048;
    void* unknown050;
    void* unknown058;
};

void bnet_ExternalIdAccountInfo_dtor(Object* object)
{
    void* first = object->unknown048;
    if (first)
    {
        DAT_1465a34c0(first);
        object->unknown048 = nullptr;
        object->unknown050 = nullptr;
        object->unknown058 = nullptr;
    }
    void* second = object->unknown000;
    if (second)
    {
        DAT_1465a34c0(second);
        object->unknown000 = nullptr;
        object->unknown008 = nullptr;
        object->unknown010 = nullptr;
    }
}
}   // namespace f4m_1426655c0

// @f4 0x142665600
// ??1ExternalServiceRetrieveAccountRequest@bnet@@UEAA@XZ
namespace f4m_142665610 {
struct Member_142665610 {
    ~Member_142665610();   // 0x14260c2a0
};

struct Base_142665610 {
    virtual ~Base_142665610();   // 0x14260c030
};

struct HttpRequest_142665610 : public Base_142665610 {
    char unk08[0x215d0];
    Member_142665610 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142665610();
};

// src: PDB 1.10.155
HttpRequest_142665610::~HttpRequest_142665610() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142665610

// @f4 0x142665660
// ??4?$FixedString@$0EA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_142665670 {
// A text buffer with 64 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_142665670
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[64];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void detail_FixedString_Append_2(const char* a_text, unsigned long long a_length);
	TextBuffer_142665670* impl_FixedString_op_assign(const TextBuffer_142665670& a_other);
};

TextBuffer_142665670* TextBuffer_142665670::impl_FixedString_op_assign(const TextBuffer_142665670& a_other)
{
	Clear();
	detail_FixedString_Append_2(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_142665670

// @f4 0x1426656b0
// ??4?$FixedString@D$0EA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_1426656c0 {
// A text buffer with 64 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_1426656c0
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[64];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void detail_FixedString_Append_2(const char* a_text, unsigned long long a_length);
	TextBuffer_1426656c0* detail_FixedString_op_assign(const TextBuffer_1426656c0& a_other);
};

TextBuffer_1426656c0* TextBuffer_1426656c0::detail_FixedString_op_assign(const TextBuffer_1426656c0& a_other)
{
	Clear();
	detail_FixedString_Append_2(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_1426656c0

// @f4 0x142665700
// ??4?$UniquePtr@V?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@_impl@bnet@@@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_142665710 {
struct CallbackOwnedPointer142665710 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142665710* MoveCallbackOwnedPointer_142665710(CallbackOwnedPointer142665710* destination, CallbackOwnedPointer142665710* source)
{
    const CallbackOwnedPointer142665710::Release sourceRelease = source->release;
    const CallbackOwnedPointer142665710::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142665710::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142665710

// @f4 0x142665770
// ??4ExternalIdAccountInfo@bnet@@QEAAAEAV01@AEBV01@@Z
namespace f4m_142665780 {
// String with a fixed inline buffer that may spill to the heap.
struct InlineString_142665780 {
    char* pBegin;
    char* pEnd;
    char* pInline;
    size_t uLength;
    char acBuffer[0x28];
};

void detail_FixedString_Append(InlineString_142665780*, const char*, size_t);

struct DynFixedString_142665bb0 {
    char* pBegin;
    char* pEnd;
    char* pInline;
    size_t uLength;
    char acBuffer[0x40];

    void Append(const char* apText, size_t auLength);

    void Assign(const DynFixedString_142665bb0& arOther)
    {
        pEnd = pBegin;
        // Two calls, one per buffer: this keeps the length load ahead of the inline-buffer test.
        if (arOther.pInline == arOther.pBegin)
            Append(arOther.acBuffer, arOther.uLength);
        else
            Append(arOther.pBegin, arOther.uLength);
    }
};

// Pair of strings copied together.
struct StringPair_142665780 {
    InlineString_142665780 First;
    DynFixedString_142665bb0 Second;
};

StringPair_142665780* bnet_ExternalIdAccountInfo_op_assign(StringPair_142665780* apThis, const StringPair_142665780* apOther)
{
    apThis->First.uLength = 0;
    apThis->First.acBuffer[0] = 0;
    apThis->First.pEnd = apThis->First.pBegin;
    detail_FixedString_Append(&apThis->First,
                  apOther->First.pInline == apOther->First.pBegin ? apOther->First.acBuffer : apOther->First.pBegin,
                  apOther->First.uLength);
    apThis->Second.uLength = 0;
    apThis->Second.acBuffer[0] = 0;
    apThis->Second.Assign(apOther->Second);
    return apThis;
}
}   // namespace f4m_142665780

// @f4 0x1426658c0
// ??Mbnet@@YA_NAEBVExternalIdAccountInfo@0@0@Z
namespace f4m_1426658d0 {
// src: PC_PDB_2019 0x1426658d0 (declaration types; members are read and written at byte offsets)

int impl_StringUtil_Compare(const char*, const char*);

struct DynFixedString1426658d0
{
    char* m_dynBegin;
    uint64_t m_size;
    char* m_dynEnd;
    uint64_t m_reserved;
    char m_fixed[8];

    const char* c_str() const { return m_dynEnd - m_dynBegin == 0 ? m_fixed : m_dynBegin; }
};

struct Entry1426658d0
{
    uint8_t pad0[0x48];
    DynFixedString1426658d0 m_name;
};

bool bnet_op_less(const Entry1426658d0* a, const Entry1426658d0* b)
{
    return impl_StringUtil_Compare(a->m_name.c_str(), b->m_name.c_str()) < 0;
}
}   // namespace f4m_1426658d0

// @f4 0x142665920
// ??_G?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@_impl@bnet@@QEAAPEAXI@Z
namespace f4m_142665930 {
void impl_FixedVector_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142665920(void* apArg1, int apArg2)
{
    impl_FixedVector_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142665930

// @f4 0x142665950
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@
namespace f4m_142665960 {
void FreeDefaultAlignedAllocation(void* memory);

namespace bnet {

// The request state shared by every HTTP request type (destroyed out of line).
struct BaseHttpRequestState {
    virtual ~BaseHttpRequestState();

    uint8_t requestData[0x215d0]; // +0x08
};

// The parsed response (destroyed out of line).
struct HttpResponseState_FUN_14260c2a0 {
    ~HttpResponseState_FUN_14260c2a0();

    uint8_t responseData[0x1070]; // +0x00
};

struct HttpRequestExternalIdAccounts : BaseHttpRequestState {
    virtual ~HttpRequestExternalIdAccounts() {
        if (release) {
            release(userData);
        }
        userData = 0;
    }
    void* FUN_142665950(unsigned int flags);

    HttpResponseState_FUN_14260c2a0 response;       // +0x215D8
    void* userData;                   // +0x22648
    void (*release)(void* data);      // +0x22650, called with the user data when the request goes away
};

// Scalar deleting destructor.
void* HttpRequestExternalIdAccounts::FUN_142665950(unsigned int flags)
{
    this->HttpRequestExternalIdAccounts::~HttpRequestExternalIdAccounts();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(this);
    }
    return this;
}

} // namespace bnet
}   // namespace f4m_142665960

// @f4 0x1426659d0
// ??_GExternalIdAccountInfo@bnet@@QEAAPEAXI@Z
namespace f4m_1426659e0 {
extern "C" void op_delete(void* ptr);
extern "C" void* DAT_1465a34c0;

struct Cls_1426659e0 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
    void* unk50;
    void* unk58;
};

extern "C" Cls_1426659e0* FUN_1426659d0(Cls_1426659e0* self, uint32_t flags)
{
    void* p48 = self->unk48;
    if (p48 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p48);
        self->unk48 = nullptr;
        self->unk50 = nullptr;
        self->unk58 = nullptr;
    }
    void* p00 = self->unk00;
    if (p00 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p00);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    if ((flags & 1) != 0) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1426659e0

// @f4 0x142665a40
// ??_GExternalServiceRetrieveAccountRequest@bnet@@UEAAPEAXI@Z
namespace f4m_142665a50 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142665a50 {
    ~Member_142665a50();   // 0x14260c2a0
};

struct Base_142665a50 {
    virtual ~Base_142665a50();   // 0x14260c030
};

struct HttpRequest_142665a50 : public Base_142665a50 {
    char unk08[0x215d0];
    Member_142665a50 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142665a50() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142665a50(HttpRequest_142665a50* p, unsigned int flags) {
    p->HttpRequest_142665a50::~HttpRequest_142665a50();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142665a50

// @f4 0x142665ba0
// ?Append@?$FixedString@D$0EA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEBD_K@Z
namespace f4m_142665bb0 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char DAT_1430383c0[];
extern void bnet_Logger_Log(int32_t level, const char* tag, const char* msg);

struct DynFixedString_142665bb0 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x40];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x3f);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void std_vector_resize(DynFixedString_142665bb0* self, size_t needed);

void DynFixedString_142665bb0::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            std_vector_resize(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace f4m_142665bb0

// @f4 0x1426660e0
// ?BuildUrl@?A0xebb2c1e6@bnet@@YA?AVUrl@2@W4AuthScheme@2@@Z
namespace f4m_1426660f0 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
enum AuthScheme
{
    AuthScheme_Xb1,
    AuthScheme_Ps4,
    AuthScheme_Steam,
    AuthScheme_Google
};
}

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace SecondaryIdsFile
{
// src: PDB 1.10.155 0x1426660f0
Url BuildUrl(AuthScheme scheme)
{
    Url url("/accounts/external_service/scheme");
    const char* name;
    switch (scheme)
    {
    case AuthScheme_Xb1: name = "xb1"; break;
    case AuthScheme_Ps4: name = "ps4"; break;
    case AuthScheme_Steam: name = "steam"; break;
    case AuthScheme_Google: name = "google"; break;
    default: name = ""; break;
    }
    bnet_Url_AppendPath(&url, name);
    bnet_Url_AppendPath(&url, "secondary_ids");
    return url;
}
}
}
}   // namespace f4m_1426660f0

// @f4 0x142666920
// ?_Reallocate@?$vector@VExternalIdAccountInfo@bnet@@V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_142666930 {
// src: reasoned (VS2012 std::vector<T>::_Reallocate for a 0xA8-byte element, inlined into a bnet translation unit)
// Grows the storage: moves the elements into a new block from the unit's allocation hook, destroys the old ones and
// frees the old block.

extern void* (*impl_Memory_s_allocator)(size_t aSize);   // the unit's allocation hook
extern void (*DAT_1465a34c0)(void* apBlock);    // the unit's free hook

// The 0xA8-byte element of the vector (layout not needed here).
struct _Elem_1426667f0
{
    char bytes[0xa8];
};

// Destroys [first, last) of the vector (the vector's _Destroy member).
void DestroyRange_1426667f0(void* apVector, _Elem_1426667f0* apFirst, _Elem_1426667f0* apLast);

struct _Nonscalar_ptr_iterator_tag
{
};

// The allocator of the vector, forwarding to the hooks.
struct ElemA8Allocator
{
    _Elem_1426667f0* allocate(size_t aCount) { return (_Elem_1426667f0*)impl_Memory_s_allocator(aCount * sizeof(_Elem_1426667f0)); }
    void deallocate(_Elem_1426667f0* apBlock, size_t) { DAT_1465a34c0(apBlock); }
};

inline _Nonscalar_ptr_iterator_tag _Ptr_cat(_Elem_1426667f0*&, _Elem_1426667f0*&)
{
    _Nonscalar_ptr_iterator_tag _Cat;
    return _Cat;
}

// std::_Uninit_move<_Elem*, _Elem*, ElemA8Allocator, _Elem>
_Elem_1426667f0* std_Uninit_move(_Elem_1426667f0* _First, _Elem_1426667f0* _Last, _Elem_1426667f0* _Dest,
                               ElemA8Allocator& _Al, _Elem_1426667f0* _Valty, _Nonscalar_ptr_iterator_tag _Tag);

class ElemA8Vector
{
public:
    void _Reallocate(size_t _Count);
    _Elem_1426667f0* _Umove(_Elem_1426667f0* _First, _Elem_1426667f0* _Last, _Elem_1426667f0* _Dest)
    {
        ElemA8Allocator _Al;
        return std_Uninit_move(_First, _Last, _Dest, _Al, (_Elem_1426667f0*)0, _Ptr_cat(_First, _Dest));
    }

    _Elem_1426667f0* _Myfirst;   // 00
    _Elem_1426667f0* _Mylast;    // 08
    _Elem_1426667f0* _Myend;     // 10
};

void ElemA8Vector::_Reallocate(size_t _Count)
{
    ElemA8Allocator _Al;
    _Elem_1426667f0* _Ptr = _Al.allocate(_Count);

    try {
        _Umove(_Myfirst, _Mylast, _Ptr);
    } catch (...) {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }

    size_t _Size = _Mylast - _Myfirst;
    if (_Myfirst != 0) {
        DestroyRange_1426667f0(this, _Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }

    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace f4m_142666930

// @f4 0x1426669f0
// ?_Reserve@?$vector@VExternalIdAccountInfo@bnet@@V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_142666a00 {
// std::vector<bnet::ExternalIdAccountInfo,bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_ExternalIdAccountInfo_bnet_impl_StdAllocator_bnet_ExternalIdAccountInfo_Vector {
    // bnet::ExternalIdAccountInfo,bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo>: 168 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[168];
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
void bnet_ExternalIdAccountInfo_bnet_impl_StdAllocator_bnet_ExternalIdAccountInfo_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_2(std_vector_Grow_to(size() + count));
    }
}
}   // namespace f4m_142666a00

// @f4 0x142666a90
// ?_Tidy@?$vector@VExternalIdAccountInfo@bnet@@V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@std@@IEAAXXZ
namespace f4m_142666aa0 {
extern void (*DAT_1465a34c0)(void* apMemory);
void std_vector_Destroy(void* apThis, void* apFirst, void* apLast);

void std_vector_Tidy(void** apThis)
{
	if (apThis[0])
	{
		std_vector_Destroy(apThis, apThis[0], apThis[1]);
		DAT_1465a34c0(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace f4m_142666aa0

// @f4 0x142666b00
// ?_Xlen@?$vector@VExternalIdAccountInfo@bnet@@V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@std@@IEBAXXZ
namespace f4m_142666b10 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142666b10

// @f4 0x142666b60
// ?append@?$FixedString@D$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_142666b70 {
void detail_FixedString_Append(void* apThis);

void* detail_FixedString_append(void* apThis)
{
	detail_FixedString_Append(apThis);
	return apThis;
}
}   // namespace f4m_142666b70

// @f4 0x142666b80
// ?append@?$FixedString@D$0EA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_142666b90 {
void detail_FixedString_Append_2(void* apThis);

void* detail_FixedString_append_2(void* apThis)
{
	detail_FixedString_Append_2(apThis);
	return apThis;
}
}   // namespace f4m_142666b90

// @f4 0x142666ca0
// ?clear@?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@_impl@bnet@@QEAAXXZ
namespace f4m_142666cb0 {
struct Vector_14268cf40 {
    void* first;
    void* last;
    void* end;
    void* extra;
};
void impl_FixedVector_ClearStaticBuffer(Vector_14268cf40* vector, void* first, void* last);
void std_vector_Destroy(Vector_14268cf40* vector, void* first, void* last);

// Clears the container: impl_FixedVector_ClearStaticBuffer when empty, else std_vector_Destroy and a reset end; +0x18 is cleared.
void impl_FixedVector_clear(Vector_14268cf40* vector)
{
    void* first = vector->first;
    void* last = vector->last;
    if (first == last) {
        impl_FixedVector_ClearStaticBuffer(vector, first, last);
        vector->extra = 0;
        return;
    }
    std_vector_Destroy(vector, first, last);
    vector->extra = 0;
    vector->last = vector->first;
}
}   // namespace f4m_142666cb0

// @f4 0x142666cf0
// ?clear@?$vector@VExternalIdAccountInfo@bnet@@V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@std@@QEAAXXZ
namespace f4m_142666d00 {
extern "C" {
    void std_vector_Destroy(void* param1, void* param2, void* param3);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void std_vector_clear(TargetObject* self, void* unk_arg1) {
    void* arg_r8 = self->unk_field_1;
    void* arg_rdx = self->unk_field_0;
    
    std_vector_Destroy(self, arg_rdx, arg_r8);
    
    self->unk_field_0 = self->unk_field_0; 
    
    
    
    
    self->unk_field_1 = self->unk_field_0;
}
}   // namespace f4m_142666d00

// @f4 0x142666d20
// ?construct@?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@bnet@@QEAAXPEAVExternalIdAccountInfo@3@$$QEAV43@@Z
namespace f4m_142666d30 {
// src: placeholder name impl_StdAllocator_construct (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_ExternalIdAccountInfo_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_ExternalIdAccountInfo_ctor(this, &other); }
};

void impl_StdAllocator_construct(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_142666d30

// @f4 0x142666f70
// ?push_back@?$FixedVector@PEBVElementNode@bnet@@$0CA@$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAAX$$QEAPEBVElementNode@3@@Z
namespace f4m_142666f80 {
extern void impl_FixedVector_CopyStaticToDynamic_2(void* self, uint64_t newCap);
extern void std_vector_push_back_2(void* self, const uint64_t* val);

void impl_FixedVector_push_back(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x20) {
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
}   // namespace f4m_142666f80

// @f4 0x142666ff0
// ?push_back@?$vector@VExternalIdAccountInfo@bnet@@V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@std@@QEAAX$$QEAVExternalIdAccountInfo@bnet@@@Z
namespace f4m_142667000 {
// src: PDB 1.10.155

struct Item_142667000;
void bnet_ExternalIdAccountInfo_ctor(Item_142667000* dst, const Item_142667000* src);

struct Item_142667000 {
    uint8_t unk00[0xa8];
    Item_142667000(const Item_142667000& o) { bnet_ExternalIdAccountInfo_ctor(this, &o); }
};

struct bnet_ExternalIdAccountInfo_bnet_impl_StdAllocator_bnet_ExternalIdAccountInfo_Vector {
    Item_142667000* _Myfirst;
    Item_142667000* _Mylast;
    Item_142667000* _Myend;
    void _Reserve(size_t _Count);
    void construct(Item_142667000* _Ptr, const Item_142667000& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_142667000(_Val);
    }
    void push_back(const Item_142667000& _Val);
};

void bnet_ExternalIdAccountInfo_bnet_impl_StdAllocator_bnet_ExternalIdAccountInfo_Vector::push_back(const Item_142667000& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        const Item_142667000& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace f4m_142667000

// @f4 0x1426670d0
// ?reserve@?$FixedVector@PEBVElementNode@bnet@@$0CA@$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426670e0 {
struct _1426670e0_Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall std_vector_Reallocate(void* v, size_t n);

struct _1426670e0_Vec {
    _1426670e0_Item* first;
    _1426670e0_Item* last;
    _1426670e0_Item* end;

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
        size_t minCap = (first != last) ? Cap() : 32;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct _1426670e0_Helper {
    // src: reasoned name
    static void EnsureVecCap_1426670e0(_1426670e0_Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void _1426670e0_Helper::EnsureVecCap_1426670e0(_1426670e0_Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace f4m_1426670e0

// @f4 0x142667130
// ?reserve@?$vector@VExternalIdAccountInfo@bnet@@V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@std@@QEAAX_K@Z
namespace f4m_142667140 {
extern "C" void std_vector_Reallocate_2(void* a_array, unsigned long long a_capacity);

// A reserve helper for an array of 168-byte records kept in three pointers: the
// first record, the end of the used range, and the end of the allocation.
struct RecordArray_142667140
{
	unsigned char* m_first;
	unsigned char* m_last;
	unsigned char* m_end;

	void std_vector_reserve(unsigned long long a_capacity);
};

// Ensure room for a_capacity records; the caller builds the new storage.
void RecordArray_142667140::std_vector_reserve(unsigned long long a_capacity)
{
	unsigned long long used = (m_end - m_first) / 168;
	if (used >= a_capacity)
		return;
	if (a_capacity > 0x186186186186186ULL)
		std::_Xlength_error("vector<T> too long");
	std_vector_Reallocate_2(this, a_capacity);
}
}   // namespace f4m_142667140

// @f4 0x142667190
// ?reset@?$UniquePtr@V?$Callback@V?$UniquePtr@V?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet
namespace f4m_1426671a0 {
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
}   // namespace f4m_1426671a0

// @f4 0x1426671d0
// ?reset@?$UniquePtr@V?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@_impl@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426671e0 {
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
}   // namespace f4m_1426671e0

// @f4 0x142667210
// ?resize@?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@_impl@bnet@@QEAAX_K@Z
namespace f4m_142667220 {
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

struct FixedString40
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[40];
};

struct FixedString64
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[64];
};

struct ExternalIdAccountInfo
{
    FixedString40 m_accountId;
    FixedString64 m_externalId;
};
}

typedef std::vector<bnet::ExternalIdAccountInfo, bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo> > AccountVec;

struct AccountVectorBase : AccountVec
{
    void impl_FixedVector_CopyStaticToDynamic_3(size_t count);
    void std_vector_resize_2(size_t _Newsize);
};

extern void (*DAT_1465a34c0)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    DAT_1465a34c0(ptr);
}

struct FixedString40Slot
{
    std::vector<char, bnet::_impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[40];

    FixedString40Slot() : m_length(0) { m_buffer[0] = 0; m_dynamicBuffer.clear(); }
};

struct FixedString64Slot
{
    std::vector<char, bnet::_impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[64];

    FixedString64Slot() : m_length(0) { m_buffer[0] = 0; m_dynamicBuffer.clear(); }
};

struct AccountInfoSlot
{
    FixedString40Slot m_accountId;
    FixedString64Slot m_externalId;
};

struct AccountFixedVector4 : AccountVectorBase
{
    unsigned __int64 m_size;
    unsigned char m_buffer[672];

    void impl_FixedVector_resize(size_t _Newsize);
};

void AccountFixedVector4::impl_FixedVector_resize(size_t _Newsize)
{
    if (this->_Myfirst != this->_Mylast)
    {
        std_vector_resize_2(_Newsize);
        m_size = size();
        return;
    }
    if (_Newsize > m_size)
    {
        if (_Newsize > 4)
        {
            impl_FixedVector_CopyStaticToDynamic_3(_Newsize);
            std_vector_resize_2(_Newsize);
            m_size = size();
            return;
        }
        for (size_t i = m_size; i < _Newsize; ++i)
            ::new ((void*)&((AccountInfoSlot*)m_buffer)[i]) AccountInfoSlot();
        m_size = _Newsize;
    }
    else
    {
        for (size_t i = _Newsize; i < m_size; ++i)
            ((AccountInfoSlot*)m_buffer)[i].~AccountInfoSlot();
        m_size = _Newsize;
    }
}
}   // namespace f4m_142667220

// @f4 0x1426673d0
// ?resize@?$vector@VExternalIdAccountInfo@bnet@@V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@std@@QEAAX_K@Z
namespace f4m_1426673e0 {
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

    void construct(T* ptr, const T& value) { new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}

struct FixedString40
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[40];
};

struct FixedString64
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[64];
};

struct ExternalIdAccountInfo
{
    FixedString40 m_accountId;
    FixedString64 m_externalId;
};
}

typedef std::vector<bnet::ExternalIdAccountInfo, bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo> > AccountVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo> > AccountAlloc;

void std_Uninit_def_fill_n(bnet::ExternalIdAccountInfo* first, size_t count, AccountAlloc& al, bnet::ExternalIdAccountInfo* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

inline void UninitializedDefaultFillN(bnet::ExternalIdAccountInfo* first, size_t count, AccountAlloc& al)
{
    std_Uninit_def_fill_n(first, count, al, std::_Val_type(first), std::_Ptr_cat(first, first));
}

struct AccountVector : AccountVec
{
    iterator std_vector_erase(const_iterator first, const_iterator last);
    void std_vector_Reserve_2(size_t count);
    void std_vector_Tidy();
    void std_vector_resize_2(size_t _Newsize);
};

void AccountVector::std_vector_resize_2(size_t _Newsize)
{
    if (_Newsize < size())
        std_vector_erase(begin() + _Newsize, end());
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
}   // namespace f4m_1426673e0
