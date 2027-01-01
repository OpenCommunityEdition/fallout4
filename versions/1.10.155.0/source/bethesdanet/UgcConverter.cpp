#include "f4_common.h"
#include <new>
#include <stddef.h>
#include <vector>
#include <stdexcept>
#include <utility>
#include <memory>
#include <iterator>
#include <type_traits>
#include <stdint.h>
#include <algorithm>
#include <stdarg.h>
#include <cstdarg>

// @f4 0x1426a0e50
// ??$CopyTo@V?$FixedString@$0BAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0BAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_1426a0e60 {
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
}   // namespace f4m_1426a0e60

// @f4 0x1426a0f00
// ??$CopyTo@V?$FixedString@$0BE@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0BE@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_1426a0f10 {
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
}   // namespace f4m_1426a0f10

// @f4 0x1426a0fb0
// ??$CopyTo@V?$FixedString@$0CAA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0CAA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_1426a0fc0 {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void detail_FixedString_Append_3(void* output, const char* bytes, unsigned int count);
size_t impl_StringUtil_UTF16toUTF8_3(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_3(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + impl_StringUtil_UTF16toUTF8_3(current - 1, 6, output);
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
        detail_FixedString_Append_3(output, &value, 1);
    }
}
}   // namespace f4m_1426a0fc0

// @f4 0x1426a1060
// ??$CopyTo@V?$FixedString@$0CB@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0CB@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_1426a1070 {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void detail_FixedString_Append_4(void* output, const char* bytes, unsigned int count);
size_t impl_StringUtil_UTF16toUTF8_4(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_4(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + impl_StringUtil_UTF16toUTF8_4(current - 1, 6, output);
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
        detail_FixedString_Append_4(output, &value, 1);
    }
}
}   // namespace f4m_1426a1070

// @f4 0x1426a1110
// ??$CopyTo@V?$FixedString@$0DC@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0DC@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_1426a1120 {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void detail_FixedString_Append_5(void* output, const char* bytes, unsigned int count);
size_t impl_StringUtil_UTF16toUTF8_5(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_5(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + impl_StringUtil_UTF16toUTF8_5(current - 1, 6, output);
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
        detail_FixedString_Append_5(output, &value, 1);
    }
}
}   // namespace f4m_1426a1120

// @f4 0x1426a11c0
// ??$CopyTo@V?$FixedString@$0EB@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0EB@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_1426a11d0 {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void detail_FixedString_Append_6(void* output, const char* bytes, unsigned int count);
size_t impl_StringUtil_UTF16toUTF8_6(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_6(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + impl_StringUtil_UTF16toUTF8_6(current - 1, 6, output);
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
        detail_FixedString_Append_6(output, &value, 1);
    }
}
}   // namespace f4m_1426a11d0

// @f4 0x1426a1270
// ??$CopyTo@V?$FixedString@$0O@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0O@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_1426a1280 {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void detail_FixedString_Append_7(void* output, const char* bytes, unsigned int count);
size_t impl_StringUtil_UTF16toUTF8_7(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_7(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + impl_StringUtil_UTF16toUTF8_7(current - 1, 6, output);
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
        detail_FixedString_Append_7(output, &value, 1);
    }
}
}   // namespace f4m_1426a1280

// @f4 0x1426a1320
// ??$GetElementNodeArray@V?$FixedVector@PEBVElementNode@bnet@@$09$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@@ElementNode@bnet@@QEBA?AW4ErrorCode@01@PEBDAEAV?$FixedVector@PEBVElementN
namespace f4m_1426a1330 {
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
        inline void FixedVector<const ElementNode*, 10, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 10) {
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
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 10, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 10, true, _impl::StdAllocator<const ElementNode*> >& out) const {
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
}   // namespace f4m_1426a1330

// @f4 0x1426a14f0
// ??$GetElementNodeArray@V?$FixedVector@PEBVElementNode@bnet@@$0BA@$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@@ElementNode@bnet@@QEBA?AW4ErrorCode@01@PEBDAEAV?$FixedVector@PEBVElemen
namespace f4m_1426a1500 {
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
struct _1426afcd0_Holder {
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
        inline void FixedVector<const ElementNode*, 16, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 16) {
                    reinterpret_cast<_1426afcd0_Holder*>(this)->ReserveAndCopy(newSize);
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
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 16, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 16, true, _impl::StdAllocator<const ElementNode*> >& out) const {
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
}   // namespace f4m_1426a1500

// @f4 0x1426a16c0
// ??$GetElementNodeArray@V?$FixedVector@PEBVElementNode@bnet@@$0BE@$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@@ElementNode@bnet@@QEBA?AW4ErrorCode@01@PEBDAEAV?$FixedVector@PEBVElemen
namespace f4m_1426a16d0 {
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
struct _1426afdc0_Holder {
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
        inline void FixedVector<const ElementNode*, 20, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 20) {
                    reinterpret_cast<_1426afdc0_Holder*>(this)->ReserveAndCopy(newSize);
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
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 20, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 20, true, _impl::StdAllocator<const ElementNode*> >& out) const {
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
}   // namespace f4m_1426a16d0

// @f4 0x1426a1890
// ??$GetElementNodeArray@V?$FixedVector@PEBVElementNode@bnet@@$0BJ@$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@@ElementNode@bnet@@QEBA?AW4ErrorCode@01@PEBDAEAV?$FixedVector@PEBVElemen
namespace f4m_1426a18a0 {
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
struct _1426afeb0_Holder {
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
        inline void FixedVector<const ElementNode*, 25, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 25) {
                    reinterpret_cast<_1426afeb0_Holder*>(this)->ReserveAndCopy(newSize);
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
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 25, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 25, true, _impl::StdAllocator<const ElementNode*> >& out) const {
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
}   // namespace f4m_1426a18a0

// @f4 0x1426a1a60
// ??$GetSubStringArray@V?$FixedVector@VJsonSubString@bnet@@$09$00V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@_impl@bnet@@@ElementNode@bnet@@QEBA?AW4ErrorCode@01@PEBDAEAV?$FixedVector@VJsonSubString@b
namespace f4m_1426a1a70 {
struct StringView {
  const char *text;
  size_t length;
};
struct ResponseValue {
  unsigned type;
  char metadata[20];
  StringView string;
  char children[32];
};
struct ArrayElements {
  size_t count;
  ResponseValue *items;
  ResponseValue *begin() const { return items; }
  ResponseValue *end() const { return items + count; }
};
struct ResponseNode {
  char header[48];
  ArrayElements elements;
};
int bnet_ElementNode_GetNodeReference(const ResponseNode *, const char *, const ResponseNode **,
                  unsigned);

struct TenResponseStrings {
  StringView *first, *last, *limit;
  size_t count;
  StringView fixed[10];
  void std_vector_Reallocate_2(size_t capacity);
  void std_vector_Reserve_2(size_t additional);
  void impl_FixedVector_CopyStaticToDynamic_2(size_t needed);

  void reserve(size_t size) {
    if (size > (first != last ? size_t(limit - first) : 10) &&
        size_t(limit - first) < size) {
      if (size > size_t(-1) / sizeof(StringView))
        std::_Xlength_error("vector<T> too long");
      std_vector_Reallocate_2(size);
    }
  }
  void appendDynamic(const StringView &value) {
    if (&value < last && first <= &value) {
      const size_t index = &value - first;
      if (last == limit)
        std_vector_Reserve_2(1);
      const StringView &existing = first[index];
      new (last) StringView(existing);
    } else {
      if (last == limit)
        std_vector_Reserve_2(1);
      new (last) StringView(value);
    }
    ++last;
    count = last - first;
  }
  void push(const StringView &value) {
    if (first != last) {
      appendDynamic(value);
    } else {
      const size_t next = count + 1;
      if (next > 10) {
        impl_FixedVector_CopyStaticToDynamic_2(next);
        appendDynamic(value);
      } else {
        new (fixed + (next - 1)) StringView(value);
        ++count;
      }
    }
  }
};
int bnet_ElementNode_GetSubStringArray(const ResponseNode *root, const char *key,
                  TenResponseStrings *output) {
  if (output->first != output->last)
    output->last = output->first;
  output->count = 0;
  const ResponseNode *array;
  int result = bnet_ElementNode_GetNodeReference(root, key, &array, 2);
  if (result == 0) {
    ResponseValue *item = array->elements.begin();
    output->reserve(array->elements.count);
    for (; item != array->elements.end(); ++item) {
      if (item->type != 3)
        return 26;
      StringView value = item->string;
      output->push(value);
    }
  }
  return result;
}
}   // namespace f4m_1426a1a70

// @f4 0x1426a1c80
// ??$PlacementNew@VMediaImage@bnet@@V12@@Memory@_impl@bnet@@SAPEAVMediaImage@2@PEAX$$QEAV32@@Z
namespace f4m_1426a1c90 {
struct Base_FUN_1426a9130
{
    Base_FUN_1426a9130();
    ~Base_FUN_1426a9130();
    char data[0x68];
};

struct MemberBase_1426a1c90
{
    MemberBase_1426a1c90() : a(0), b(0), c(0) {}
    ~MemberBase_1426a1c90();
    unsigned long long a, b, c;
};

struct Member_1426a1c90 : MemberBase_1426a1c90
{
    Member_1426a1c90(const Member_1426a1c90& o) : d(0) { impl_FixedVector_op_assign(o); }
    void impl_FixedVector_op_assign(const Member_1426a1c90& o);
    unsigned long long d;
};

struct Elem_1426a1c90 : Base_FUN_1426a9130
{
    Elem_1426a1c90(const Elem_1426a1c90& src) : m68(src.m68) {}
    Member_1426a1c90 m68;
};

Elem_1426a1c90* impl_Memory_PlacementNew(void* where, const Elem_1426a1c90& src)
{
    return new (where) Elem_1426a1c90(src);
}
}   // namespace f4m_1426a1c90

// @f4 0x1426a1cf0
// ??$PlacementNew@VMediaImageFile@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAVMediaImageFile@2@PEAXAEBV32@@Z
namespace f4m_1426a1d00 {
class Obj_FUN_1426a98b0
{
public:
    Obj_FUN_1426a98b0(const Obj_FUN_1426a98b0& other);
    char data[8];
};

Obj_FUN_1426a98b0* impl_Memory_PlacementNew_2(void* where, const Obj_FUN_1426a98b0& src)
{
    return ::new (where) Obj_FUN_1426a98b0(src);
}
}   // namespace f4m_1426a1d00

// @f4 0x1426a1d20
// ??$PlacementNew@VMediaImageFile@bnet@@V12@@Memory@_impl@bnet@@SAPEAVMediaImageFile@2@PEAX$$QEAV32@@Z
namespace f4m_1426a1d30 {
namespace bnet_MediaImageFile_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_MediaImageFile_ctor::Entitlement* impl_Memory_PlacementNew_3(void* ptr, const bnet_MediaImageFile_ctor::Entitlement& value)
{
    return ::new (ptr) bnet_MediaImageFile_ctor::Entitlement(value);
}
}   // namespace f4m_1426a1d30

// @f4 0x1426a1d50
// ??$PlacementNew@VMediaLink@bnet@@V12@@Memory@_impl@bnet@@SAPEAVMediaLink@2@PEAX$$QEAV32@@Z
namespace f4m_1426a1d60 {
// Move-constructs an entry in place (placement new) and returns it.
// src: reasoned names (ConstructEntry_1426a1d60, Entry_1426a1d60, Moved_1426a1d60); the string move constructors are from the shared map.
struct FixedString_1426a9130 { __int64 data[0x68 / 8]; FixedString_1426a9130(FixedString_1426a9130&& other); ~FixedString_1426a9130(); };
struct FixedString_1426a8e00 { __int64 text; FixedString_1426a8e00(FixedString_1426a8e00&& other); ~FixedString_1426a8e00(); };
// A string type that moves through its base's move constructor.
template <class Base> struct Moved_1426a1d60 : Base {
  Moved_1426a1d60(Moved_1426a1d60&& other) : Base(static_cast<Base&&>(other)) {} };
template <class T> inline T&& move_1426a1d60(T& v) { return static_cast<T&&>(v); }
struct Entry_1426a1d60 {
  Moved_1426a1d60<FixedString_1426a9130> name;
  int value;
  Moved_1426a1d60<FixedString_1426a8e00> text;
  Entry_1426a1d60(Entry_1426a1d60&& other) : name(move_1426a1d60(other.name)), value(other.value), text(move_1426a1d60(other.text)) {}
};
Entry_1426a1d60* ConstructEntry_1426a1d60(void* where, Entry_1426a1d60& value)
{
  return ::new (where) Entry_1426a1d60(move_1426a1d60(value));
}
}   // namespace f4m_1426a1d60

// @f4 0x1426a1db0
// ??$PlacementNew@VPrice@VCCS@bnet@@V123@@Memory@_impl@bnet@@SAPEAVPrice@VCCS@2@PEAX$$QEAV342@@Z
namespace f4m_1426a1dc0 {
namespace VCCS_Price_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

VCCS_Price_ctor::Entitlement* impl_Memory_PlacementNew_4(void* ptr, const VCCS_Price_ctor::Entitlement& value)
{
    return ::new (ptr) VCCS_Price_ctor::Entitlement(value);
}
}   // namespace f4m_1426a1dc0

// @f4 0x1426a1de0
// ??$PlacementNew@VUgcAuthor@bnet@@V12@@Memory@_impl@bnet@@SAPEAVUgcAuthor@2@PEAX$$QEAV32@@Z
namespace f4m_1426a1df0 {
// A bnet fixed-buffer string; its move constructor is detail_FixedString_ctor.
struct FixedString_1426a1df0;

FixedString_1426a1df0* detail_FixedString_ctor(FixedString_1426a1df0* a_this, FixedString_1426a1df0& a_source);

struct FixedString_1426a1df0 {
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;
    uint64_t m_size;
    char m_buffer;

    FixedString_1426a1df0(FixedString_1426a1df0&& a_source) { detail_FixedString_ctor(this, a_source); }
};

// Move-constructs a string into the memory at a_memory; returns it, or null when a_memory is null.
FixedString_1426a1df0* impl_Memory_PlacementNew_5(void* a_memory, FixedString_1426a1df0&& a_source)
{
    return new (a_memory) FixedString_1426a1df0(static_cast<FixedString_1426a1df0&&>(a_source));
}
}   // namespace f4m_1426a1df0

// @f4 0x1426a1e20
// ??$PlacementNew@VUgcComment@bnet@@V12@@Memory@_impl@bnet@@SAPEAVUgcComment@2@PEAX$$QEAV32@@Z
namespace f4m_1426a1e30 {
namespace bnet_UgcComment_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_UgcComment_ctor::Entitlement* impl_Memory_PlacementNew_6(void* ptr, const bnet_UgcComment_ctor::Entitlement& value)
{
    return ::new (ptr) bnet_UgcComment_ctor::Entitlement(value);
}
}   // namespace f4m_1426a1e30

// @f4 0x1426a1e50
// ??$PlacementNew@VUgcContent@bnet@@V12@@Memory@_impl@bnet@@SAPEAVUgcContent@2@PEAX$$QEAV32@@Z
namespace f4m_1426a1e60 {
namespace bnet_UgcContent_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_UgcContent_ctor::Entitlement* impl_Memory_PlacementNew_7(void* ptr, const bnet_UgcContent_ctor::Entitlement& value)
{
    return ::new (ptr) bnet_UgcContent_ctor::Entitlement(value);
}
}   // namespace f4m_1426a1e60

// @f4 0x1426a1e80
// ??$PlacementNew@VUgcNotification@bnet@@V12@@Memory@_impl@bnet@@SAPEAVUgcNotification@2@PEAX$$QEAV32@@Z
namespace f4m_1426a1e90 {
namespace bnet_UgcNotification_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_UgcNotification_ctor::Entitlement* impl_Memory_PlacementNew_8(void* ptr, const bnet_UgcNotification_ctor::Entitlement& value)
{
    return ::new (ptr) bnet_UgcNotification_ctor::Entitlement(value);
}
}   // namespace f4m_1426a1e90

// @f4 0x1426a1eb0
// ??$PlacementNew@VUgcReleaseNote@bnet@@V12@@Memory@_impl@bnet@@SAPEAVUgcReleaseNote@2@PEAX$$QEAV32@@Z
namespace f4m_1426a1ec0 {
namespace bnet_UgcReleaseNote_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_UgcReleaseNote_ctor::Entitlement* impl_Memory_PlacementNew_9(void* ptr, const bnet_UgcReleaseNote_ctor::Entitlement& value)
{
    return ::new (ptr) bnet_UgcReleaseNote_ctor::Entitlement(value);
}
}   // namespace f4m_1426a1ec0

// @f4 0x1426a2ac0
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@VUgcComment@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVUgcComment@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@VUgcComment@bnet@@@_impl@bnet@@@0@@Z
namespace f4m_1426a2ad0 {
typedef uint8_t SlotStorage4A0[0x4a0];
extern void bnet_UgcComment_dtor(SlotStorage4A0*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride4A0(SlotStorage4A0* begin, SlotStorage4A0* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_UgcComment_dtor(begin);
        }
    }
}
}   // namespace f4m_1426a2ad0

// @f4 0x1426a2b00
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@VUgcComment@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVUgcComment@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@VUgcComment@bnet@@@_impl@bnet@@@0@U_Nonscalar_ptr
namespace f4m_1426a2b10 {
typedef uint8_t SlotStorage4A0[0x4a0];
extern void bnet_UgcComment_dtor(SlotStorage4A0*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride4A0_1426a2b10(SlotStorage4A0* begin, SlotStorage4A0* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_UgcComment_dtor(begin);
        }
    }
}
}   // namespace f4m_1426a2b10

// @f4 0x1426a30f0
// ??$_Fn@V?$StdAllocator@VMediaImage@bnet@@@_impl@bnet@@VMediaImage@3@V43@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VMediaImage@bnet@@@_impl@bnet@@PEAVMediaImage@4@$$QEAV54@@Z
namespace f4m_1426a3100 {
// std_Alloc_construct_Fn: allocator construct of a (FixedString, vector) pair by move
struct FixedString_1426a9130
{
    FixedString_1426a9130(FixedString_1426a9130&& arOther);
    ~FixedString_1426a9130();
    char data[0x68];
};

struct VectorVal_1426a3100
{
    VectorVal_1426a3100() : pAlloc(0), pFirst(0), pLast(0) {}
    ~VectorVal_1426a3100();
    void* pAlloc;
    void* pFirst;
    void* pLast;
};

struct Vector_1426a3100 : VectorVal_1426a3100
{
    Vector_1426a3100(Vector_1426a3100&& arOther) : pEnd(0)
    {
        impl_FixedVector_op_assign(arOther);
    }
    void impl_FixedVector_op_assign(Vector_1426a3100& arOther); // _Assign_rv

    void* pEnd;
};

struct Pair_1426a3100
{
    Pair_1426a3100(Pair_1426a3100&& arOther) : first(std::move(arOther.first)), second(std::move(arOther.second)) {}
    FixedString_1426a9130 first;   // +0x00
    Vector_1426a3100 second;       // +0x68
};

struct Allocator_1426a3100
{
    void std_Alloc_construct_Fn(void* apUnused, Pair_1426a3100* apWhere, Pair_1426a3100&& arValue);
};

void Allocator_1426a3100::std_Alloc_construct_Fn(void* apUnused, Pair_1426a3100* apWhere, Pair_1426a3100&& arValue)
{
    ::new ((void*)apWhere) Pair_1426a3100(std::move(arValue));
}
}   // namespace f4m_1426a3100

// @f4 0x1426a3170
// ??$_Fn@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@bnet@@VMediaImageFile@3@AEAV43@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VMediaImageFile@bnet@@@_impl@bnet@@PEAVMediaImageFile@4@AEAV54@@Z
namespace f4m_1426a3180 {
// The element type; its constructor from another element is bnet_MediaImageFile_ctor_2.
struct Element_1426a3180;

Element_1426a3180* bnet_MediaImageFile_ctor_2(Element_1426a3180* a_this, Element_1426a3180& a_source);

struct Element_1426a3180
{
    void* m_unk00;

    Element_1426a3180(Element_1426a3180&& a_source) { bnet_MediaImageFile_ctor_2(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator_1426a3180
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_2(std::_Wrap_int, ElementAllocator_1426a3180&, Element_1426a3180* a_where, Element_1426a3180&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element_1426a3180(std::forward<Element_1426a3180>(a_value));
}
}   // namespace f4m_1426a3180

// @f4 0x1426a31a0
// ??$_Fn@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@bnet@@VMediaImageFile@3@V43@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VMediaImageFile@bnet@@@_impl@bnet@@PEAVMediaImageFile@4@$$QEAV54@@Z
namespace f4m_1426a31b0 {
// The element type; its constructor from another element is bnet_MediaImageFile_ctor.
struct Element_1426a31b0;

Element_1426a31b0* bnet_MediaImageFile_ctor(Element_1426a31b0* a_this, Element_1426a31b0& a_source);

struct Element_1426a31b0
{
    void* m_unk00;

    Element_1426a31b0(Element_1426a31b0&& a_source) { bnet_MediaImageFile_ctor(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator_1426a31b0
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_3(std::_Wrap_int, ElementAllocator_1426a31b0&, Element_1426a31b0* a_where, Element_1426a31b0&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element_1426a31b0(std::forward<Element_1426a31b0>(a_value));
}
}   // namespace f4m_1426a31b0

// @f4 0x1426a31e0
// ??$_Fn@V?$StdAllocator@VMediaLink@bnet@@@_impl@bnet@@VMediaLink@3@V43@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VMediaLink@bnet@@@_impl@bnet@@PEAVMediaLink@4@$$QEAV54@@Z
namespace f4m_1426a31f0 {
struct Base_FUN_1426a9130
{
    Base_FUN_1426a9130(const Base_FUN_1426a9130& src);
    ~Base_FUN_1426a9130();
    char data[0x68];
};

struct Member_1426a31f0;
void detail_FixedString_ctor_2(Member_1426a31f0* self, const Member_1426a31f0& src);

struct Member_1426a31f0
{
    char data[0x80];
};

struct Elem_1426a31f0 : Base_FUN_1426a9130
{
    Elem_1426a31f0(const Elem_1426a31f0& src) : Base_FUN_1426a9130(src), a68(src.a68)
    {
        Member_1426a31f0* d = &m70;
        const Member_1426a31f0* s = &src.m70;
        detail_FixedString_ctor_2(d, *s);
    }

    int a68;
    char pad6c[4];
    Member_1426a31f0 m70;
};

struct Allocator_1426a31f0
{
    void std_Alloc_construct_Fn_4(void* unused, Elem_1426a31f0* where, const Elem_1426a31f0& src);
};

void Allocator_1426a31f0::std_Alloc_construct_Fn_4(void* unused, Elem_1426a31f0* where, const Elem_1426a31f0& src)
{
    new ((void*)where) Elem_1426a31f0(src);
}
}   // namespace f4m_1426a31f0

// @f4 0x1426a3240
// ??$_Fn@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@bnet@@VPrice@VCCS@3@V453@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VPrice@VCCS@bnet@@@_impl@bnet@@PEAVPrice@VCCS@4@$$QEAV564@@Z
namespace f4m_1426a3250 {
// std_Alloc_construct_Fn_5: placement copy-constructs an object into storage the caller
// provides. The copy constructor is out of line at 0x14268f600.
struct _FUN_14268f600
{
    int unk00;

    _FUN_14268f600(const _FUN_14268f600& src);
};

void std_Alloc_construct_Fn_5(void* unused, void* unused2, _FUN_14268f600* dest, const _FUN_14268f600* src)
{
    new (dest) _FUN_14268f600(*src);
}
}   // namespace f4m_1426a3250

// @f4 0x1426a3280
// ??$_Fn@V?$StdAllocator@VUgcAuthor@bnet@@@_impl@bnet@@VUgcAuthor@3@V43@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VUgcAuthor@bnet@@@_impl@bnet@@PEAVUgcAuthor@4@$$QEAV54@@Z
namespace f4m_1426a3290 {
// A bnet fixed-buffer string; its move constructor is detail_FixedString_ctor.
struct FixedString_1426a1df0;

FixedString_1426a1df0* detail_FixedString_ctor(FixedString_1426a1df0* a_this, FixedString_1426a1df0& a_source);

struct FixedString_1426a1df0 {
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;
    uint64_t m_size;
    char m_buffer;

    FixedString_1426a1df0(FixedString_1426a1df0&& a_source) { detail_FixedString_ctor(this, a_source); }
};

// The string's allocator (stateless, without a construct member of its own).
struct StringAllocator_1426a3290
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the string at
// a_where, moved from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_6(std::_Wrap_int, StringAllocator_1426a3290&, FixedString_1426a1df0* a_where, FixedString_1426a1df0&& a_value)
{
    ::new (static_cast<void*>(a_where)) FixedString_1426a1df0(std::forward<FixedString_1426a1df0>(a_value));
}
}   // namespace f4m_1426a3290

// @f4 0x1426a32d0
// ??$_Fn@V?$StdAllocator@VUgcComment@bnet@@@_impl@bnet@@VUgcComment@3@V43@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VUgcComment@bnet@@@_impl@bnet@@PEAVUgcComment@4@$$QEAV54@@Z
namespace f4m_1426a32e0 {
// The element type; its constructor from another element is bnet_UgcComment_ctor.
struct Element_1426a32e0;

Element_1426a32e0* bnet_UgcComment_ctor(Element_1426a32e0* a_this, Element_1426a32e0& a_source);

struct Element_1426a32e0
{
    void* m_unk00;

    Element_1426a32e0(Element_1426a32e0&& a_source) { bnet_UgcComment_ctor(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator_1426a32e0
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_7(std::_Wrap_int, ElementAllocator_1426a32e0&, Element_1426a32e0* a_where, Element_1426a32e0&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element_1426a32e0(std::forward<Element_1426a32e0>(a_value));
}
}   // namespace f4m_1426a32e0

// @f4 0x1426a3310
// ??$_Fn@V?$StdAllocator@VUgcContent@bnet@@@_impl@bnet@@VUgcContent@3@V43@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VUgcContent@bnet@@@_impl@bnet@@PEAVUgcContent@4@$$QEAV54@@Z
namespace f4m_1426a3320 {
// The element type; its constructor from another element is bnet_UgcContent_ctor.
struct Element_1426a3320;

Element_1426a3320* bnet_UgcContent_ctor(Element_1426a3320* a_this, Element_1426a3320& a_source);

struct Element_1426a3320
{
    void* m_unk00;

    Element_1426a3320(Element_1426a3320&& a_source) { bnet_UgcContent_ctor(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator_1426a3320
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_8(std::_Wrap_int, ElementAllocator_1426a3320&, Element_1426a3320* a_where, Element_1426a3320&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element_1426a3320(std::forward<Element_1426a3320>(a_value));
}
}   // namespace f4m_1426a3320

// @f4 0x1426a3350
// ??$_Fn@V?$StdAllocator@VUgcNotification@bnet@@@_impl@bnet@@VUgcNotification@3@V43@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VUgcNotification@bnet@@@_impl@bnet@@PEAVUgcNotification@4@$$QEAV54@@Z
namespace f4m_1426a3360 {
// src: placeholder name std_Alloc_construct_Fn_9 (no PDB entry for this address)
// Construct one element in place (placement new, so the slot is null-tested).
void bnet_UgcNotification_ctor(void *dst, void *src);

struct Element {
	Element(Element &other) { bnet_UgcNotification_ctor(this, &other); }
};

void std_Alloc_construct_Fn_9(void *allocator, void *unused, Element *ptr, Element *value)
{
	::new (static_cast<void *>(ptr)) Element(*value);
}
}   // namespace f4m_1426a3360

// @f4 0x1426a3390
// ??$_Fn@V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@bnet@@VUgcReleaseNote@3@V43@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@bnet@@PEAVUgcReleaseNote@4@$$QEAV54@@Z
namespace f4m_1426a33a0 {
// src: placeholder name std_Alloc_construct_Fn_10 (no PDB entry for this address)
// Construct one element in place (placement new, so the slot is null-tested).
void bnet_UgcReleaseNote_ctor(void *dst, void *src);

struct Element {
	Element(Element &other) { bnet_UgcReleaseNote_ctor(this, &other); }
};

void std_Alloc_construct_Fn_10(void *allocator, void *unused, Element *ptr, Element *value)
{
	::new (static_cast<void *>(ptr)) Element(*value);
}
}   // namespace f4m_1426a33a0

// @f4 0x1426a33c0
// ??$_Insert@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@@std@@@std@@@std@@@?$vector@V?$FixedString@$09$
namespace f4m_1426a33d0 {
// src: reasoned - VC11 std::vector<bnet::_impl::element (48 bytes)>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[48]; };  // src: reasoned (element stride 48)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);

size_t std_vector_Grow_to(FixedStringVector* self, size_t count);
FixedString64* std_Uninit_move(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* std_Uninit_copy(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void std_rotate(FixedString64* first, FixedString64* mid, FixedString64* last);
void std_vector_Destroy(FixedStringVector* self, FixedString64* first, FixedString64* last);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void std_vector_Insert(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x555555555555555ull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = std_vector_Grow_to(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)impl_Memory_s_allocator(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    try
    {
      FixedStringAlloc al;
      ptr = std_Uninit_move(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = std_Uninit_copy(first, last, ptr, al, PtrCat(first.ptr, ptr));
      std_Uninit_move(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      std_vector_Destroy(self, newvec, ptr);
      DAT_1465a34c0(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      std_vector_Destroy(self, self->first, self->last);
      DAT_1465a34c0(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    std_Uninit_copy(first, last, self->last, al, PtrCat(first.ptr, self->last));
    std_rotate(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace f4m_1426a33d0

// @f4 0x1426a35e0
// ??$_Insert@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@@std@@@std@@@std@@@?$vector@V?$FixedString@$0
namespace f4m_1426a35f0 {
// src: reasoned - VC11 std::vector<bnet::_impl::FixedString<64,1,1,StdAllocator<char>>>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[96]; };  // src: reasoned (element stride 96)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);

size_t std_vector_Grow_to_2(FixedStringVector* self, size_t count);
FixedString64* std_Uninit_move_2(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* std_Uninit_copy_2(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void std_rotate_2(FixedString64* first, FixedString64* mid, FixedString64* last);
void std_vector_Destroy_2(FixedStringVector* self, FixedString64* first, FixedString64* last);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void std_vector_Insert_2(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x2aaaaaaaaaaaaaaull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = std_vector_Grow_to_2(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)impl_Memory_s_allocator(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    try
    {
      FixedStringAlloc al;
      ptr = std_Uninit_move_2(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = std_Uninit_copy_2(first, last, ptr, al, PtrCat(first.ptr, ptr));
      std_Uninit_move_2(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      std_vector_Destroy_2(self, newvec, ptr);
      DAT_1465a34c0(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      std_vector_Destroy_2(self, self->first, self->last);
      DAT_1465a34c0(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    std_Uninit_copy_2(first, last, self->last, al, PtrCat(first.ptr, self->last));
    std_rotate_2(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace f4m_1426a35f0

// @f4 0x1426a3800
// ??$_Insert@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@@std@@@std@@@std@@@?$vector@V?$FixedString@$0
namespace f4m_1426a3810 {
// src: reasoned - VC11 std::vector<bnet::_impl::FixedString<128,1,1,StdAllocator<char>>>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[160]; };  // src: reasoned (element stride 160)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);

size_t std_vector_Grow_to_3(FixedStringVector* self, size_t count);
FixedString64* std_Uninit_move_3(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* std_Uninit_copy_3(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void std_rotate_3(FixedString64* first, FixedString64* mid, FixedString64* last);
void std_vector_Destroy_3(FixedStringVector* self, FixedString64* first, FixedString64* last);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void std_vector_Insert_3(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x199999999999999ull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = std_vector_Grow_to_3(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)impl_Memory_s_allocator(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    try
    {
      FixedStringAlloc al;
      ptr = std_Uninit_move_3(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = std_Uninit_copy_3(first, last, ptr, al, PtrCat(first.ptr, ptr));
      std_Uninit_move_3(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      std_vector_Destroy_3(self, newvec, ptr);
      DAT_1465a34c0(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      std_vector_Destroy_3(self, self->first, self->last);
      DAT_1465a34c0(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    std_Uninit_copy_3(first, last, self->last, al, PtrCat(first.ptr, self->last));
    std_rotate_3(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace f4m_1426a3810

// @f4 0x1426a3a20
// ??$_Insert@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VMediaImage@bnet@@@std@@@std@@@std@@@std@@@?$vector@VMediaImage@bnet@@V?$StdAllocator@VMediaImage@bnet@@@_impl@2@@std@@Q
namespace f4m_1426a3a30 {
// src: reasoned - VC11 std::vector<bnet::_impl::element (1264 bytes)>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[1264]; };  // src: reasoned (element stride 1264)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);

size_t std_vector_Grow_to_4(FixedStringVector* self, size_t count);
FixedString64* std_Uninit_move_4(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* std_Uninit_copy_4(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void std_rotate_4(FixedString64* first, FixedString64* mid, FixedString64* last);
void std_Destroy_range(FixedString64* first, FixedString64* last, FixedStringAlloc& al, NonscalarPtrTag tag);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void std_vector_Insert_4(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x33d91d2a2067b2ull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = std_vector_Grow_to_4(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)impl_Memory_s_allocator(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    FixedStringAlloc al;
    try
    {
      ptr = std_Uninit_move_4(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = std_Uninit_copy_4(first, last, ptr, al, PtrCat(first.ptr, ptr));
      std_Uninit_move_4(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      std_Destroy_range(newvec, ptr, al, PtrCat(newvec, ptr));
      DAT_1465a34c0(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      std_Destroy_range(self->first, self->last, al, PtrCat(self->first, self->last));
      DAT_1465a34c0(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    std_Uninit_copy_4(first, last, self->last, al, PtrCat(first.ptr, self->last));
    std_rotate_4(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace f4m_1426a3a30

// @f4 0x1426a3c40
// ??$_Insert@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VMediaImageFile@bnet@@@std@@@std@@@std@@@std@@@?$vector@VMediaImageFile@bnet@@V?$StdAllocator@VMediaImageFile@bnet@@@_im
namespace f4m_1426a3c50 {
// src: reasoned - VC11 std::vector<bnet::_impl::element (376 bytes)>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[376]; };  // src: reasoned (element stride 376)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);

size_t std_vector_Grow_to_5(FixedStringVector* self, size_t count);
FixedString64* std_Uninit_move_5(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* std_Uninit_copy_5(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void std_rotate_5(FixedString64* first, FixedString64* mid, FixedString64* last);
void std_vector_Destroy_4(FixedStringVector* self, FixedString64* first, FixedString64* last);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void std_vector_Insert_5(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0xae4c415c9882b9ull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = std_vector_Grow_to_5(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)impl_Memory_s_allocator(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    try
    {
      FixedStringAlloc al;
      ptr = std_Uninit_move_5(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = std_Uninit_copy_5(first, last, ptr, al, PtrCat(first.ptr, ptr));
      std_Uninit_move_5(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      std_vector_Destroy_4(self, newvec, ptr);
      DAT_1465a34c0(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      std_vector_Destroy_4(self, self->first, self->last);
      DAT_1465a34c0(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    std_Uninit_copy_5(first, last, self->last, al, PtrCat(first.ptr, self->last));
    std_rotate_5(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace f4m_1426a3c50

// @f4 0x1426a3e60
// ??$_Insert@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VMediaLink@bnet@@@std@@@std@@@std@@@std@@@?$vector@VMediaLink@bnet@@V?$StdAllocator@VMediaLink@bnet@@@_impl@2@@std@@QEAA
namespace f4m_1426a3e70 {
// src: reasoned - VC11 std::vector<bnet::_impl::element (448 bytes)>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[448]; };  // src: reasoned (element stride 448)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);

size_t std_vector_Grow_to_6(FixedStringVector* self, size_t count);
FixedString64* std_Uninit_move_6(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* std_Uninit_copy_6(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void std_rotate_6(FixedString64* first, FixedString64* mid, FixedString64* last);
void std_vector_Destroy_5(FixedStringVector* self, FixedString64* first, FixedString64* last);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void std_vector_Insert_6(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x92492492492492ull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = std_vector_Grow_to_6(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)impl_Memory_s_allocator(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    try
    {
      FixedStringAlloc al;
      ptr = std_Uninit_move_6(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = std_Uninit_copy_6(first, last, ptr, al, PtrCat(first.ptr, ptr));
      std_Uninit_move_6(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      std_vector_Destroy_5(self, newvec, ptr);
      DAT_1465a34c0(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      std_vector_Destroy_5(self, self->first, self->last);
      DAT_1465a34c0(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    std_Uninit_copy_6(first, last, self->last, al, PtrCat(first.ptr, self->last));
    std_rotate_6(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace f4m_1426a3e70

// @f4 0x1426a4080
// ??$_Insert@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VPrice@VCCS@bnet@@@std@@@std@@@std@@@std@@@?$vector@VPrice@VCCS@bnet@@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@std@@Q
namespace f4m_1426a4090 {
// src: reasoned - VC11 std::vector<bnet::_impl::element (1808 bytes)>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[1808]; };  // src: reasoned (element stride 1808)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);

size_t std_vector_Grow_to_7(FixedStringVector* self, size_t count);
FixedString64* std_Uninit_move_7(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* std_Uninit_copy_7(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void std_rotate_7(FixedString64* first, FixedString64* mid, FixedString64* last);
void std_Destroy_range_2(FixedString64* first, FixedString64* last, FixedStringAlloc& al, NonscalarPtrTag tag);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void std_vector_Insert_7(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x243f6f0243f6f0ull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = std_vector_Grow_to_7(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)impl_Memory_s_allocator(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    FixedStringAlloc al;
    try
    {
      ptr = std_Uninit_move_7(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = std_Uninit_copy_7(first, last, ptr, al, PtrCat(first.ptr, ptr));
      std_Uninit_move_7(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      std_Destroy_range_2(newvec, ptr, al, PtrCat(newvec, ptr));
      DAT_1465a34c0(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      std_Destroy_range_2(self->first, self->last, al, PtrCat(self->first, self->last));
      DAT_1465a34c0(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    std_Uninit_copy_7(first, last, self->last, al, PtrCat(first.ptr, self->last));
    std_rotate_7(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace f4m_1426a4090

// @f4 0x1426a42a0
// ??$_Insert@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VUgcReleaseNote@bnet@@@std@@@std@@@std@@@std@@@?$vector@VUgcReleaseNote@bnet@@V?$StdAllocator@VUgcReleaseNote@bnet@@@_im
namespace f4m_1426a42b0 {
// src: reasoned - VC11 std::vector<bnet::_impl::element (816 bytes)>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[816]; };  // src: reasoned (element stride 816)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);

size_t std_vector_Grow_to_8(FixedStringVector* self, size_t count);
FixedString64* std_Uninit_move_8(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* std_Uninit_copy_8(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void std_rotate_8(FixedString64* first, FixedString64* mid, FixedString64* last);
void std_vector_Destroy_6(FixedStringVector* self, FixedString64* first, FixedString64* last);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void std_vector_Insert_8(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x50505050505050ull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = std_vector_Grow_to_8(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)impl_Memory_s_allocator(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    try
    {
      FixedStringAlloc al;
      ptr = std_Uninit_move_8(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = std_Uninit_copy_8(first, last, ptr, al, PtrCat(first.ptr, ptr));
      std_Uninit_move_8(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      std_vector_Destroy_6(self, newvec, ptr);
      DAT_1465a34c0(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      std_vector_Destroy_6(self, self->first, self->last);
      DAT_1465a34c0(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    std_Uninit_copy_8(first, last, self->last, al, PtrCat(first.ptr, self->last));
    std_rotate_8(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace f4m_1426a42b0

// @f4 0x1426a44d0
// ??$_Insert@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@W4Platform@bnet@@@std@@@std@@@std@@@std@@@?$vector@W4Platform@bnet@@V?$StdAllocator@W4Platform@bnet@@@_impl@2@@std@@QEAA
namespace f4m_1426a44e0 {
// src: reasoned - VC11 std::vector<bnet::Platform, bnet::_impl::StdAllocator<bnet::Platform>>::_Insert(where, first, last, forward_iterator_tag)
enum Platform { };                        // src: reasoned (bnet::Platform, 4-byte enum)
struct PlatformAlloc { };                 // src: reasoned (stateless StdAllocator)
struct ScalarPtrTag { };                  // src: reasoned
inline ScalarPtrTag PtrCat(Platform*&, Platform*&) { ScalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
struct PlatformIter { Platform* ptr; };   // src: reasoned (vector iterator)
struct PlatformVector { Platform* first; Platform* last; Platform* end; };
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);
Platform* std_Uninit_move_9(Platform* first, Platform* last, Platform* dest, PlatformAlloc& al, Platform* valType, ScalarPtrTag tag);
Platform* std_Uninit_copy_9(PlatformIter first, PlatformIter last, Platform* dest, PlatformAlloc& al, ScalarPtrTag tag);
void std_Rotate(Platform* first, Platform* mid, Platform* last, long long* dist, Platform* valType);
inline void Rotate(Platform* first, Platform* mid, Platform* last) { if (first != mid && mid != last) std_Rotate(first, mid, last, 0, 0); }  // src: reasoned (inlined std::rotate)
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void std_vector_Insert_9(PlatformVector* self, PlatformIter where, PlatformIter first, PlatformIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x3fffffffffffffffull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t need = (size_t)(self->last - self->first) + count;
    size_t capacity = self->end - self->first;
    capacity = 0x3fffffffffffffffull - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < need)
      capacity = need;
    Platform* newvec = (Platform*)impl_Memory_s_allocator(capacity * sizeof(Platform));
    Platform* ptr = newvec;
    try
    {
      PlatformAlloc al;
      ptr = std_Uninit_move_9(self->first, where.ptr, newvec, al, 0, ScalarPtrTag());
      ptr = std_Uninit_copy_9(first, last, ptr, al, PtrCat(first.ptr, ptr));
      std_Uninit_move_9(where.ptr, self->last, ptr, al, 0, ScalarPtrTag());
    }
    catch (...)
    {
      DAT_1465a34c0(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
      DAT_1465a34c0(self->first);
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    PlatformAlloc al;
    std_Uninit_copy_9(first, last, self->last, al, PtrCat(first.ptr, self->last));
    Rotate(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace f4m_1426a44e0

// @f4 0x1426a4d20
// ??$_Move@PEAVPrice@VCCS@bnet@@PEAV123@@std@@YAPEAVPrice@VCCS@bnet@@PEAV123@00U_Nonscalar_ptr_iterator_tag@0@@Z
namespace f4m_1426a4d30 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator
extern void* (*impl_Memory_s_allocator)(size_t auiSize);   // the library's allocator

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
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

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(impl_Memory_s_allocator(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { DAT_1465a34c0(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}  // namespace _impl
}  // namespace bnet

typedef std::vector<char, bnet::_impl::StdAllocator<char> > CharVector;

// A FixedString of 200 characters: the heap vector, the length and the characters in place.
struct Name_1426a4d30 {
    Name_1426a4d30& operator=(const Name_1426a4d30& arOther) {
        Clear();
        detail_FixedString_Append_8(arOther.c_str(), arOther.size());
        return *this;
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const char* c_str() const {
        return kHeap.capacity() ? &*kHeap.begin() : acBuffer;
    }
    unsigned __int64 size() const { return uiLength; }
    void detail_FixedString_Append_8(const char* apText, unsigned __int64 auiLength);   // Append

    CharVector kHeap;
    unsigned __int64 uiLength;
    char acBuffer[200];
};

// The map's StringRecord: three fixed strings (only their heap vectors matter to its destructor).
struct StringRecord_142611f30 {
    StringRecord_142611f30(const StringRecord_142611f30& arOther);
    StringRecord_142611f30& operator=(const StringRecord_142611f30& arOther);

    CharVector kFirst;              // 0x00
    unsigned __int64 uiFirstLength;
    char acFirst[0x10];
    CharVector kSecond;             // 0x30
    unsigned __int64 uiSecondLength;
    char acSecond[0x18];
    CharVector kThird;              // 0x68
    unsigned __int64 uiThirdLength;
    char acThird[0x50];
};

// The map's Optional_1426d7aa0: a StringRecord and whether it holds one.
struct Optional_1426d7aa0 {
    Optional_1426d7aa0& operator=(const Optional_1426d7aa0& arOther) {
        if (bEngaged) {
            if (arOther.bEngaged) {
                Value() = arOther.Value();
            } else {
                Value().StringRecord_142611f30::~StringRecord_142611f30();
                bEngaged = false;
            }
        } else if (arOther.bEngaged) {
            ::new (&Value()) StringRecord_142611f30(arOther.Value());
            bEngaged = true;
        }
        return *this;
    }
    StringRecord_142611f30& Value() { return *reinterpret_cast<StringRecord_142611f30*>(acValue); }
    const StringRecord_142611f30& Value() const { return *reinterpret_cast<const StringRecord_142611f30*>(acValue); }

    unsigned char acValue[sizeof(StringRecord_142611f30)];
    bool bEngaged;
};

// The part of a record assigned out of line (0x518 bytes).
struct Details_1426a4d30 {
    Details_1426a4d30& impl_FixedVector_op_assign_2(const Details_1426a4d30& arOther);   // its copy assignment

    unsigned char acData[0x518];
};

// The common head of a record: its kind and the fields every record carries.
struct RecordHeader_1426a4d30 {
    int iKind;
    __int64 iFirst;
    __int64 iSecond;
    bool bFlag;
};

// The map's RequestRecord (0x710 bytes), assigned member by member.
class RequestRecord : public RecordHeader_1426a4d30 {
public:
    RequestRecord(const RequestRecord& arOther);
    RequestRecord& operator=(const RequestRecord& arOther) {
        iKind = arOther.iKind;
        iFirst = arOther.iFirst;
        iSecond = arOther.iSecond;
        bFlag = arOther.bFlag;
        kName = arOther.kName;
        iThird = arOther.iThird;
        iFourth = arOther.iFourth;
        kDetails.impl_FixedVector_op_assign_2(arOther.kDetails);
        kOptional = arOther.kOptional;
        return *this;
    }

    Name_1426a4d30 kName;           // 0x020
    __int64 iThird;                 // 0x108
    __int64 iFourth;                // 0x110
    Details_1426a4d30 kDetails;     // 0x118
    Optional_1426d7aa0 kOptional;   // 0x630
};

// src: reasoned name 0x1426a4d30: std::copy's loop over the map's RequestRecords (each assigned member by member).
RequestRecord* std_Move(const RequestRecord* apFirst, const RequestRecord* apLast, RequestRecord* apDest) {
    for (; apFirst != apLast; ++apDest, ++apFirst)
        *apDest = *apFirst;
    return apDest;
}
}   // namespace f4m_1426a4d30

// @f4 0x1426a5120
// ??$_Rotate@PEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@YAXPEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@00Urandom_access_iterator_tag@0@@Z
namespace f4m_1426a5130 {
void std_Rotate_2(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_3(void* apA, void* apB, void* apC)
{
	std_Rotate_2(apA, apB, apC, 0, 0);
}
}   // namespace f4m_1426a5130

// @f4 0x1426a5140
// ??$_Rotate@PEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@_JV123@@std@@YAXPEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@00PEA_J0@Z
namespace f4m_1426a5150 {
// src: reasoned 0x1426a5150
struct E48 { char b[0x30]; };
void std_swap(E48* dst, E48* src);
void std_Rotate_2(E48* first, E48* mid, E48* last)
{
    long long shift = mid - first;
    long long count = last - first;
    for (long long f = shift; f != 0;) {
        long long t = count % f;
        count = f;
        f = t;
    }
    if (count < last - first && 0 < count) {
        for (; 0 < count; --count) {
            E48* hole = first + count;
            E48* next = hole;
            E48* next1 = hole + shift == last ? first : hole + shift;
            do {
                std_swap(next, next1);
                next = next1;
                long long rem = last - next1;
                next1 = shift < rem ? next1 + shift : first + (shift - rem);
            } while (next1 != hole);
        }
    }
}
}   // namespace f4m_1426a5150

// @f4 0x1426a5280
// ??$_Rotate@PEAV?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@YAXPEAV?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@00Urandom_access_iterator_tag@0@@Z
namespace f4m_1426a5290 {
void std_Rotate_4(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_5(void* apA, void* apB, void* apC)
{
	std_Rotate_4(apA, apB, apC, 0, 0);
}
}   // namespace f4m_1426a5290

// @f4 0x1426a52a0
// ??$_Rotate@PEAV?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@_JV123@@std@@YAXPEAV?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@00PEA_J0@Z
namespace f4m_1426a52b0 {
// Element type of the rotated range: bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>
// (a std::vector<char> followed by the inline character buffer).  // src: PDB 1.10.155
struct FixedString64
{
    char *m_bufferBegin;
    char *m_bufferEnd;
    char *m_bufferCapacity;
    unsigned __int64 m_length;
    char m_buffer[64];
};

// Swaps the two strings.  // src: PDB 1.10.155
void std_swap_2(FixedString64 *left, FixedString64 *right);

// Rotates [_First, _Last) so that _Mid becomes the first element, by following
// the cycles of the shift, one cycle per divisor of the range length.
// src: PDB 1.10.155 std::_Rotate<FixedString<64,1,1,StdAllocator<char>>*>
void std_Rotate_4(FixedString64 *_First, FixedString64 *_Mid, FixedString64 *_Last,
                   __int64 *_Count, FixedString64 *_Temp)
{
    __int64 midMinusFirst = _Mid - _First;
    __int64 lastMinusFirst = _Last - _First;

    // Greatest common divisor of the range length and the shift:
    // the number of independent cycles.
    __int64 left = lastMinusFirst;
    __int64 right = midMinusFirst;
    while (right != 0)
    {
        __int64 remainder = left % right;
        left = right;
        right = remainder;
    }
    __int64 cycleCount = left;

    if (cycleCount < lastMinusFirst && cycleCount > 0)
    {
        for (; cycleCount > 0; --cycleCount)
        {
            FixedString64 *cycleStart = _First + cycleCount;
            FixedString64 *next = cycleStart;
            FixedString64 *to = next + midMinusFirst;
            if (to == _Last)
                to = _First;
            for (;;)
            {
                std_swap_2(next, to);
                next = to;
                __int64 remaining = _Last - to;
                if (midMinusFirst < remaining)
                    to = to + midMinusFirst;
                else
                    to = _First + (midMinusFirst - remaining);
                if (to == cycleStart)
                    break;
            }
        }
    }
}
}   // namespace f4m_1426a52b0

// @f4 0x1426a53e0
// ??$_Rotate@PEAV?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@YAXPEAV?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@00Urandom_access_iterator_tag@0@@Z
namespace f4m_1426a53f0 {
void std_Rotate_6(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_7(void* apA, void* apB, void* apC)
{
	std_Rotate_6(apA, apB, apC, 0, 0);
}
}   // namespace f4m_1426a53f0

// @f4 0x1426a5400
// ??$_Rotate@PEAV?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@_JV123@@std@@YAXPEAV?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@00PEA_J0@Z
namespace f4m_1426a5410 {
// src: reasoned 0x1426a5410
struct E160 { char b[0xa0]; };
void std_swap_3(E160* dst, E160* src);
void std_Rotate_6(E160* first, E160* mid, E160* last)
{
    long long shift = mid - first;
    long long count = last - first;
    for (long long f = shift; f != 0;) {
        long long t = count % f;
        count = f;
        f = t;
    }
    if (count < last - first && 0 < count) {
        for (; 0 < count; --count) {
            E160* hole = first + count;
            E160* next = hole;
            E160* next1 = hole + shift == last ? first : hole + shift;
            do {
                std_swap_3(next, next1);
                next = next1;
                long long rem = last - next1;
                next1 = shift < rem ? next1 + shift : first + (shift - rem);
            } while (next1 != hole);
        }
    }
}
}   // namespace f4m_1426a5410

// @f4 0x1426a5540
// ??$_Rotate@PEAVMediaImage@bnet@@@std@@YAXPEAVMediaImage@bnet@@00Urandom_access_iterator_tag@0@@Z
namespace f4m_1426a5550 {
void std_Rotate_8(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_9(void* apA, void* apB, void* apC)
{
	std_Rotate_8(apA, apB, apC, 0, 0);
}
}   // namespace f4m_1426a5550

// @f4 0x1426a5560
// ??$_Rotate@PEAVMediaImage@bnet@@_JV12@@std@@YAXPEAVMediaImage@bnet@@00PEA_J0@Z
namespace f4m_1426a5570 {
struct Elem_1426a5570 {
    uint8_t bytes[0x4f0];
};

extern void std_swap_4(Elem_1426a5570* a, Elem_1426a5570* b);

// src: reasoned name (std::_Rotate random-access cycle swap for 0x4f0-byte elements)
void RotateCycle_1426a5570(Elem_1426a5570* first, Elem_1426a5570* mid, Elem_1426a5570* last, ptrdiff_t*, Elem_1426a5570*) {
    ptrdiff_t shift = mid - first;
    ptrdiff_t count = last - first;

    for (ptrdiff_t factor = shift; factor != 0; ) {
        ptrdiff_t tmp = count % factor;
        count = factor;
        factor = tmp;
    }

    if (count < last - first) {
        for (; 0 < count; --count) {
            Elem_1426a5570* hole = first + count;
            Elem_1426a5570* next = hole;
            Elem_1426a5570* next1 = next + shift == last ? first : next + shift;
            do {
                std_swap_4(next, next1);
                next = next1;
                next1 = shift < last - next1 ? next1 + shift : first + (shift - (last - next1));
            } while (next1 != hole);
        }
    }
}
}   // namespace f4m_1426a5570

// @f4 0x1426a56a0
// ??$_Rotate@PEAVMediaImageFile@bnet@@@std@@YAXPEAVMediaImageFile@bnet@@00Urandom_access_iterator_tag@0@@Z
namespace f4m_1426a56b0 {
void std_Rotate_10(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_11(void* apA, void* apB, void* apC)
{
	std_Rotate_10(apA, apB, apC, 0, 0);
}
}   // namespace f4m_1426a56b0

// @f4 0x1426a56c0
// ??$_Rotate@PEAVMediaImageFile@bnet@@_JV12@@std@@YAXPEAVMediaImageFile@bnet@@00PEA_J0@Z
namespace f4m_1426a56d0 {
struct Elem_1426a56d0 {
    uint8_t bytes[0x178];
};

extern void std_swap_5(Elem_1426a56d0* a, Elem_1426a56d0* b);

// src: reasoned name (std::_Rotate random-access cycle swap for 0x178-byte elements)
void RotateCycle_1426a56d0(Elem_1426a56d0* first, Elem_1426a56d0* mid, Elem_1426a56d0* last, ptrdiff_t*, Elem_1426a56d0*) {
    ptrdiff_t shift = mid - first;
    ptrdiff_t count = last - first;

    for (ptrdiff_t factor = shift; factor != 0; ) {
        ptrdiff_t tmp = count % factor;
        count = factor;
        factor = tmp;
    }

    if (count < last - first) {
        for (; 0 < count; --count) {
            Elem_1426a56d0* hole = first + count;
            Elem_1426a56d0* next = hole;
            Elem_1426a56d0* next1 = next + shift == last ? first : next + shift;
            do {
                std_swap_5(next, next1);
                next = next1;
                next1 = shift < last - next1 ? next1 + shift : first + (shift - (last - next1));
            } while (next1 != hole);
        }
    }
}
}   // namespace f4m_1426a56d0

// @f4 0x1426a5800
// ??$_Rotate@PEAVMediaLink@bnet@@@std@@YAXPEAVMediaLink@bnet@@00Urandom_access_iterator_tag@0@@Z
namespace f4m_1426a5810 {
void std_Rotate_12(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_13(void* apA, void* apB, void* apC)
{
	std_Rotate_12(apA, apB, apC, 0, 0);
}
}   // namespace f4m_1426a5810

// @f4 0x1426a5820
// ??$_Rotate@PEAVMediaLink@bnet@@_JV12@@std@@YAXPEAVMediaLink@bnet@@00PEA_J0@Z
namespace f4m_1426a5830 {
struct Elem_1426a5830 {
    uint8_t bytes[0x1c0];
};

extern void std_swap_6(Elem_1426a5830* a, Elem_1426a5830* b);

// src: reasoned name (std::_Rotate random-access cycle swap for 0x1c0-byte elements)
void RotateCycle_1426a5830(Elem_1426a5830* first, Elem_1426a5830* mid, Elem_1426a5830* last, ptrdiff_t*, Elem_1426a5830*) {
    ptrdiff_t shift = mid - first;
    ptrdiff_t count = last - first;

    for (ptrdiff_t factor = shift; factor != 0; ) {
        ptrdiff_t tmp = count % factor;
        count = factor;
        factor = tmp;
    }

    if (count < last - first) {
        for (; 0 < count; --count) {
            Elem_1426a5830* hole = first + count;
            Elem_1426a5830* next = hole;
            Elem_1426a5830* next1 = next + shift == last ? first : next + shift;
            do {
                std_swap_6(next, next1);
                next = next1;
                next1 = shift < last - next1 ? next1 + shift : first + (shift - (last - next1));
            } while (next1 != hole);
        }
    }
}
}   // namespace f4m_1426a5830

// @f4 0x1426a5960
// ??$_Rotate@PEAVPrice@VCCS@bnet@@@std@@YAXPEAVPrice@VCCS@bnet@@00Urandom_access_iterator_tag@0@@Z
namespace f4m_1426a5970 {
void std_Rotate_14(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_15(void* apA, void* apB, void* apC)
{
	std_Rotate_14(apA, apB, apC, 0, 0);
}
}   // namespace f4m_1426a5970

// @f4 0x1426a5980
// ??$_Rotate@PEAVPrice@VCCS@bnet@@_JV123@@std@@YAXPEAVPrice@VCCS@bnet@@00PEA_J0@Z
namespace f4m_1426a5990 {
struct Elem_1426a5990 {
    uint8_t bytes[0x710];
};

extern void std_swap_7(Elem_1426a5990* a, Elem_1426a5990* b);

// src: reasoned name (std::_Rotate random-access cycle swap for 0x710-byte elements)
void RotateCycle_1426a5990(Elem_1426a5990* first, Elem_1426a5990* mid, Elem_1426a5990* last, ptrdiff_t*, Elem_1426a5990*) {
    ptrdiff_t shift = mid - first;
    ptrdiff_t count = last - first;

    for (ptrdiff_t factor = shift; factor != 0; ) {
        ptrdiff_t tmp = count % factor;
        count = factor;
        factor = tmp;
    }

    if (count < last - first) {
        for (; 0 < count; --count) {
            Elem_1426a5990* hole = first + count;
            Elem_1426a5990* next = hole;
            Elem_1426a5990* next1 = next + shift == last ? first : next + shift;
            do {
                std_swap_7(next, next1);
                next = next1;
                next1 = shift < last - next1 ? next1 + shift : first + (shift - (last - next1));
            } while (next1 != hole);
        }
    }
}
}   // namespace f4m_1426a5990

// @f4 0x1426a5ac0
// ??$_Rotate@PEAVUgcReleaseNote@bnet@@@std@@YAXPEAVUgcReleaseNote@bnet@@00Urandom_access_iterator_tag@0@@Z
namespace f4m_1426a5ad0 {
void std_Rotate_16(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_17(void* apA, void* apB, void* apC)
{
	std_Rotate_16(apA, apB, apC, 0, 0);
}
}   // namespace f4m_1426a5ad0

// @f4 0x1426a5d40
// ??$_Ucopy@PEAVMediaImageFile@bnet@@@?$vector@VMediaImageFile@bnet@@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@@std@@IEAAPEAVMediaImageFile@bnet@@PEAV23@00@Z
namespace f4m_1426a5d50 {
struct CopiedRecord;
typedef std::_Wrap_alloc<std::allocator<CopiedRecord> > RecordAllocator;
extern CopiedRecord *std_Uninit_copy_10(const CopiedRecord *first,
    const CopiedRecord *last, CopiedRecord *destination,
    RecordAllocator &allocator, std::_Nonscalar_ptr_iterator_tag tag);
class UninitializedRangeCopier {
public:
  CopiedRecord *std_vector_Ucopy(const CopiedRecord *first,
      const CopiedRecord *last, CopiedRecord *destination);
};
// src: reasoned allocator-aware non-scalar range-copy dispatch.
CopiedRecord *UninitializedRangeCopier::std_vector_Ucopy(
    const CopiedRecord *first, const CopiedRecord *last,
    CopiedRecord *destination) {
  RecordAllocator allocator;
  std::_Nonscalar_ptr_iterator_tag tag;
  return std_Uninit_copy_10(first, last, destination, allocator,
                     tag);
}
}   // namespace f4m_1426a5d50

// @f4 0x1426a5d70
// ??$_Ucopy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@@std@@@std@@@std@@@?$vector@V?$FixedString@$09$0
namespace f4m_1426a5d80 {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* std_Uninit_copy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return std_Uninit_copy(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5d80
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* std_vector_Ucopy_2(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5d80::std_vector_Ucopy_2(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_1426a5d80

// @f4 0x1426a5db0
// ??$_Ucopy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@@std@@@std@@@std@@@?$vector@V?$FixedString@$0E
namespace f4m_1426a5dc0 {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* std_Uninit_copy_2(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return std_Uninit_copy_2(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5dc0
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* std_vector_Ucopy_3(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5dc0::std_vector_Ucopy_3(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_1426a5dc0

// @f4 0x1426a5df0
// ??$_Ucopy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@@std@@@std@@@std@@@?$vector@V?$FixedString@$0I
namespace f4m_1426a5e00 {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* std_Uninit_copy_3(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return std_Uninit_copy_3(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5e00
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* std_vector_Ucopy_4(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5e00::std_vector_Ucopy_4(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_1426a5e00

// @f4 0x1426a5e30
// ??$_Ucopy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VMediaImage@bnet@@@std@@@std@@@std@@@std@@@?$vector@VMediaImage@bnet@@V?$StdAllocator@VMediaImage@bnet@@@_impl@2@@std@@IE
namespace f4m_1426a5e40 {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* std_Uninit_copy_4(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return std_Uninit_copy_4(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5e40
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* std_vector_Ucopy_5(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5e40::std_vector_Ucopy_5(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_1426a5e40

// @f4 0x1426a5e70
// ??$_Ucopy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VMediaImageFile@bnet@@@std@@@std@@@std@@@std@@@?$vector@VMediaImageFile@bnet@@V?$StdAllocator@VMediaImageFile@bnet@@@_imp
namespace f4m_1426a5e80 {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* std_Uninit_copy_5(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return std_Uninit_copy_5(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5e80
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* std_vector_Ucopy_6(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5e80::std_vector_Ucopy_6(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_1426a5e80

// @f4 0x1426a5eb0
// ??$_Ucopy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VMediaLink@bnet@@@std@@@std@@@std@@@std@@@?$vector@VMediaLink@bnet@@V?$StdAllocator@VMediaLink@bnet@@@_impl@2@@std@@IEAAP
namespace f4m_1426a5ec0 {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* std_Uninit_copy_6(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return std_Uninit_copy_6(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5ec0
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* std_vector_Ucopy_7(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5ec0::std_vector_Ucopy_7(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_1426a5ec0

// @f4 0x1426a5ef0
// ??$_Ucopy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VPrice@VCCS@bnet@@@std@@@std@@@std@@@std@@@?$vector@VPrice@VCCS@bnet@@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@std@@IE
namespace f4m_1426a5f00 {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* std_Uninit_copy_7(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return std_Uninit_copy_7(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5f00
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* std_vector_Ucopy_8(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5f00::std_vector_Ucopy_8(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_1426a5f00

// @f4 0x1426a5f30
// ??$_Ucopy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VUgcReleaseNote@bnet@@@std@@@std@@@std@@@std@@@?$vector@VUgcReleaseNote@bnet@@V?$StdAllocator@VUgcReleaseNote@bnet@@@_imp
namespace f4m_1426a5f40 {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* std_Uninit_copy_8(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return std_Uninit_copy_8(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5f40
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* std_vector_Ucopy_9(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5f40::std_vector_Ucopy_9(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_1426a5f40

// @f4 0x1426a5f70
// ??$_Ucopy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@W4Platform@bnet@@@std@@@std@@@std@@@std@@@?$vector@W4Platform@bnet@@V?$StdAllocator@W4Platform@bnet@@@_impl@2@@std@@IEAAP
namespace f4m_1426a5f80 {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* std_Uninit_copy_9(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return std_Uninit_copy_9(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5f80
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* std_vector_Ucopy_10(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5f80::std_vector_Ucopy_10(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_1426a5f80

// @f4 0x1426a5fb0
// ??$_Umove@PEAVMediaImage@bnet@@@?$vector@VMediaImage@bnet@@V?$StdAllocator@VMediaImage@bnet@@@_impl@2@@std@@IEAAPEAVMediaImage@bnet@@PEAV23@00@Z
namespace f4m_1426a5fc0 {
struct Tag
{
};
void std_Uninit_move_4(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_4(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426a5fc0

// @f4 0x1426a5ff0
// ??$_Umove@PEAVMediaImageFile@bnet@@@?$vector@VMediaImageFile@bnet@@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@@std@@IEAAPEAVMediaImageFile@bnet@@PEAV23@00@Z
namespace f4m_1426a6000 {
struct Tag
{
};
void std_Uninit_move_5(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_2(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_5(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426a6000

// @f4 0x1426a6030
// ??$_Umove@PEAVMediaLink@bnet@@@?$vector@VMediaLink@bnet@@V?$StdAllocator@VMediaLink@bnet@@@_impl@2@@std@@IEAAPEAVMediaLink@bnet@@PEAV23@00@Z
namespace f4m_1426a6040 {
struct Tag
{
};
void std_Uninit_move_6(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_3(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_6(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426a6040

// @f4 0x1426a6070
// ??$_Umove@PEAVPrice@VCCS@bnet@@@?$vector@VPrice@VCCS@bnet@@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@std@@IEAAPEAVPrice@VCCS@bnet@@PEAV234@00@Z
namespace f4m_1426a6080 {
struct Tag
{
};
void std_Uninit_move_7(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_4(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_7(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426a6080

// @f4 0x1426a60b0
// ??$_Umove@PEAVUgcAuthor@bnet@@@?$vector@VUgcAuthor@bnet@@V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@std@@IEAAPEAVUgcAuthor@bnet@@PEAV23@00@Z
namespace f4m_1426a60c0 {
struct Tag
{
};
void std_Uninit_move_10(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_5(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_10(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426a60c0

// @f4 0x1426a60f0
// ??$_Umove@PEAVUgcComment@bnet@@@?$vector@VUgcComment@bnet@@V?$StdAllocator@VUgcComment@bnet@@@_impl@2@@std@@IEAAPEAVUgcComment@bnet@@PEAV23@00@Z
namespace f4m_1426a6100 {
struct Tag
{
};
void std_Uninit_move_11(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_6(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_11(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426a6100

// @f4 0x1426a6130
// ??$_Umove@PEAVUgcContent@bnet@@@?$vector@VUgcContent@bnet@@V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@std@@IEAAPEAVUgcContent@bnet@@PEAV23@00@Z
namespace f4m_1426a6140 {
struct Tag
{
};
void std_Uninit_move_12(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_7(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_12(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426a6140

// @f4 0x1426a6170
// ??$_Umove@PEAVUgcNotification@bnet@@@?$vector@VUgcNotification@bnet@@V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@std@@IEAAPEAVUgcNotification@bnet@@PEAV23@00@Z
namespace f4m_1426a6180 {
struct Tag
{
};
void std_Uninit_move_13(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_8(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_13(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426a6180

// @f4 0x1426a61b0
// ??$_Umove@PEAVUgcReleaseNote@bnet@@@?$vector@VUgcReleaseNote@bnet@@V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@2@@std@@IEAAPEAVUgcReleaseNote@bnet@@PEAV23@00@Z
namespace f4m_1426a61c0 {
struct Tag
{
};
void std_Uninit_move_8(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_9(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_8(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426a61c0

// @f4 0x1426a6260
// ??$_Uninit_copy@PEAVMediaImageFile@bnet@@PEAV12@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@@std@@YAPEAVMediaImageFile@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@
namespace f4m_1426a6270 {
// Uninitialized move of 0x178-byte elements with exception rollback via std_Wrap_alloc_destroy.
// src: reasoned name

struct Elem_1426a6270;
extern void bnet_MediaImageFile_ctor_2(Elem_1426a6270* dst, Elem_1426a6270* src);
extern void std_Wrap_alloc_destroy(void* alloc, Elem_1426a6270* p);

struct Elem_1426a6270
{
    uint8_t unk00[0x178];
    Elem_1426a6270(Elem_1426a6270& other) { bnet_MediaImageFile_ctor_2(this, &other); }
};

struct Alloc_1426a6270
{
    void destroy(Elem_1426a6270* p) { std_Wrap_alloc_destroy(this, p); }
};

Elem_1426a6270* UninitMove_1426a6270(Elem_1426a6270* first, Elem_1426a6270* last, Elem_1426a6270* dest, Alloc_1426a6270& alloc)
{
    Elem_1426a6270* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            new (static_cast<void*>(dest)) Elem_1426a6270(*first);
        }
    }
    catch (...)
    {
        for (; next != dest; ++next)
        {
            alloc.destroy(next);
        }
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a6270

// @f4 0x1426a62d0
// ??$_Uninit_copy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@@std@@@std@@@std@@PEAV?$FixedString@$09$00
namespace f4m_1426a62e0 {
// Uninitialized move of 10-char bnet FixedString elements with exception rollback via std_Wrap_alloc_destroy_2.

extern void std_Wrap_alloc_destroy_2(void* alloc, void* ptr);

namespace bnet
{
namespace _impl
{

template <typename T>
class StdAllocator
{
public:
    template <typename U>
    void construct(U* ptr, U&& val)
    {
        new (static_cast<void*>(ptr)) U(static_cast<U&&>(val));
    }
    void destroy(T* ptr) { std_Wrap_alloc_destroy_2(this, ptr); }
};

namespace _detail
{

template <typename CharT, size_t N, bool B1, bool B2, typename Alloc>
class FixedString
{
public:
    FixedString(FixedString&& other);

    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
};

} // namespace _detail
} // namespace _impl
} // namespace bnet

typedef bnet::_impl::_detail::FixedString<char, 10, true, true, bnet::_impl::StdAllocator<char> > StringItem;

struct MoveIter
{
    StringItem* ptr;
};

StringItem* std_Uninit_copy(MoveIter first, MoveIter last, StringItem* dest, bnet::_impl::StdAllocator<StringItem>& alloc)
{
    StringItem* next = dest;
    try
    {
        for (; first.ptr != last.ptr; ++dest, ++first.ptr)
        {
            alloc.construct(dest, static_cast<StringItem&&>(*first.ptr));
        }
    }
    catch (...)
    {
        for (; next != dest; ++next)
        {
            alloc.destroy(next);
        }
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a62e0

// @f4 0x1426a6350
// ??$_Uninit_copy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@@std@@@std@@@std@@PEAV?$FixedString@$0EA
namespace f4m_1426a6360 {
// Uninitialized move of 64-byte bnet FixedString elements via std::move_iterator with exception rollback.
// src: reasoned name

extern void std_Wrap_alloc_destroy_3(void* alloc, void* elem);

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
        void deallocate(T* p, size_t);
        void destroy(T* p) { std_Wrap_alloc_destroy_3(this, p); }
    };

namespace _detail
{
    template <class Char, int N1, int N2, int N3, class Alloc>
    class FixedString
    {
    public:
        char pad[0x60];
        FixedString(FixedString&& other);
    };
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > FixedStr_1426a6360;
typedef std::move_iterator<FixedStr_1426a6360*> MoveIt_1426a6360;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<FixedStr_1426a6360> > WrapAlloc_1426a6360;

FixedStr_1426a6360* UninitMove_1426a6360(
    MoveIt_1426a6360 first,
    MoveIt_1426a6360 last,
    FixedStr_1426a6360* dest,
    WrapAlloc_1426a6360& alloc,
    std::_Nonscalar_ptr_iterator_tag)
{
    FixedStr_1426a6360* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
            alloc.construct(dest, *first);
    }
    catch (...)
    {
        for (; next != dest; ++next)
            alloc.destroy(next);
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a6360

// @f4 0x1426a63d0
// ??$_Uninit_copy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@@std@@@std@@@std@@PEAV?$FixedString@$0IA
namespace f4m_1426a63e0 {
// Uninitialized move of bnet FixedString elements via std::move_iterator with exception rollback.
// src: reasoned name

extern void std_Wrap_alloc_destroy_4(void* alloc, void* elem);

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
        void deallocate(T* p, size_t);
        void destroy(T* p) { std_Wrap_alloc_destroy_4(this, p); }
    };

namespace _detail
{
    template <class Char, int N1, int N2, int N3, class Alloc>
    class FixedString
    {
    public:
        char pad[0xa0];
        FixedString(FixedString&& other);
    };
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 128, 1, 1, bnet::_impl::StdAllocator<char> > FixedStr_1426a63e0;
typedef std::move_iterator<FixedStr_1426a63e0*> MoveIt_1426a63e0;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<FixedStr_1426a63e0> > WrapAlloc_1426a63e0;

FixedStr_1426a63e0* UninitMove_1426a63e0(
    MoveIt_1426a63e0 first,
    MoveIt_1426a63e0 last,
    FixedStr_1426a63e0* dest,
    WrapAlloc_1426a63e0& alloc,
    std::_Nonscalar_ptr_iterator_tag)
{
    FixedStr_1426a63e0* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
            alloc.construct(dest, *first);
    }
    catch (...)
    {
        for (; next != dest; ++next)
            alloc.destroy(next);
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a63e0

// @f4 0x1426a6450
// ??$_Uninit_copy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VMediaImage@bnet@@@std@@@std@@@std@@@std@@PEAVMediaImage@bnet@@V?$StdAllocator@VMediaImage@bnet@@@_impl@4@@std@@YAP
namespace f4m_1426a6460 {
struct FixedString_1426a9130
{
	FixedString_1426a9130(FixedString_1426a9130&& a_other);
	~FixedString_1426a9130();

	unsigned long long unk00;
	unsigned long long unk08;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	unsigned long long unk40;
	unsigned long long unk48;
	unsigned long long unk50;
	unsigned long long unk58;
	unsigned long long unk60;
};

struct MediaImageBuffer_1426a6460
{
	MediaImageBuffer_1426a6460() : unk00(0), unk08(0), unk10(0) {}
	~MediaImageBuffer_1426a6460();

	unsigned long long unk00;
	unsigned long long unk08;
	unsigned long long unk10;
};

struct MediaImageData_1426a6460
{
	MediaImageData_1426a6460(const MediaImageData_1426a6460& a_other) : kBuffer(), unk18(0) { impl_FixedVector_op_assign(a_other); }
	~MediaImageData_1426a6460();
	MediaImageData_1426a6460& impl_FixedVector_op_assign(const MediaImageData_1426a6460& a_other);

	MediaImageBuffer_1426a6460 kBuffer;
	unsigned long long unk18;
};

struct MediaImage_1426a6460
{
	MediaImage_1426a6460(MediaImage_1426a6460&& a_other) :
		unk00(static_cast<FixedString_1426a9130&&>(a_other.unk00)),
		unk68(a_other.unk68)
	{
	}
	~MediaImage_1426a6460();

	FixedString_1426a9130 unk00;
	MediaImageData_1426a6460 unk68;
	unsigned long long unk88;
	unsigned long long unk90;
	unsigned long long unk98;
	unsigned long long unkA0;
	unsigned long long unkA8;
	unsigned long long unkB0;
	unsigned long long unkB8;
	unsigned long long unkC0;
	unsigned long long unkC8;
	unsigned long long unkD0;
	unsigned long long unkD8;
	unsigned long long unkE0;
	unsigned long long unkE8;
	unsigned long long unkF0;
	unsigned long long unkF8;
	unsigned long long unk100;
	unsigned long long unk108;
	unsigned long long unk110;
	unsigned long long unk118;
	unsigned long long unk120;
	unsigned long long unk128;
	unsigned long long unk130;
	unsigned long long unk138;
	unsigned long long unk140;
	unsigned long long unk148;
	unsigned long long unk150;
	unsigned long long unk158;
	unsigned long long unk160;
	unsigned long long unk168;
	unsigned long long unk170;
	unsigned long long unk178;
	unsigned long long unk180;
	unsigned long long unk188;
	unsigned long long unk190;
	unsigned long long unk198;
	unsigned long long unk1A0;
	unsigned long long unk1A8;
	unsigned long long unk1B0;
	unsigned long long unk1B8;
	unsigned long long unk1C0;
	unsigned long long unk1C8;
	unsigned long long unk1D0;
	unsigned long long unk1D8;
	unsigned long long unk1E0;
	unsigned long long unk1E8;
	unsigned long long unk1F0;
	unsigned long long unk1F8;
	unsigned long long unk200;
	unsigned long long unk208;
	unsigned long long unk210;
	unsigned long long unk218;
	unsigned long long unk220;
	unsigned long long unk228;
	unsigned long long unk230;
	unsigned long long unk238;
	unsigned long long unk240;
	unsigned long long unk248;
	unsigned long long unk250;
	unsigned long long unk258;
	unsigned long long unk260;
	unsigned long long unk268;
	unsigned long long unk270;
	unsigned long long unk278;
	unsigned long long unk280;
	unsigned long long unk288;
	unsigned long long unk290;
	unsigned long long unk298;
	unsigned long long unk2A0;
	unsigned long long unk2A8;
	unsigned long long unk2B0;
	unsigned long long unk2B8;
	unsigned long long unk2C0;
	unsigned long long unk2C8;
	unsigned long long unk2D0;
	unsigned long long unk2D8;
	unsigned long long unk2E0;
	unsigned long long unk2E8;
	unsigned long long unk2F0;
	unsigned long long unk2F8;
	unsigned long long unk300;
	unsigned long long unk308;
	unsigned long long unk310;
	unsigned long long unk318;
	unsigned long long unk320;
	unsigned long long unk328;
	unsigned long long unk330;
	unsigned long long unk338;
	unsigned long long unk340;
	unsigned long long unk348;
	unsigned long long unk350;
	unsigned long long unk358;
	unsigned long long unk360;
	unsigned long long unk368;
	unsigned long long unk370;
	unsigned long long unk378;
	unsigned long long unk380;
	unsigned long long unk388;
	unsigned long long unk390;
	unsigned long long unk398;
	unsigned long long unk3A0;
	unsigned long long unk3A8;
	unsigned long long unk3B0;
	unsigned long long unk3B8;
	unsigned long long unk3C0;
	unsigned long long unk3C8;
	unsigned long long unk3D0;
	unsigned long long unk3D8;
	unsigned long long unk3E0;
	unsigned long long unk3E8;
	unsigned long long unk3F0;
	unsigned long long unk3F8;
	unsigned long long unk400;
	unsigned long long unk408;
	unsigned long long unk410;
	unsigned long long unk418;
	unsigned long long unk420;
	unsigned long long unk428;
	unsigned long long unk430;
	unsigned long long unk438;
	unsigned long long unk440;
	unsigned long long unk448;
	unsigned long long unk450;
	unsigned long long unk458;
	unsigned long long unk460;
	unsigned long long unk468;
	unsigned long long unk470;
	unsigned long long unk478;
	unsigned long long unk480;
	unsigned long long unk488;
	unsigned long long unk490;
	unsigned long long unk498;
	unsigned long long unk4A0;
	unsigned long long unk4A8;
	unsigned long long unk4B0;
	unsigned long long unk4B8;
	unsigned long long unk4C0;
	unsigned long long unk4C8;
	unsigned long long unk4D0;
	unsigned long long unk4D8;
	unsigned long long unk4E0;
	unsigned long long unk4E8;
};

extern void bnet_MediaImage_dtor(MediaImage_1426a6460*);

struct MoveIterator_1426a6460
{
	MediaImage_1426a6460* m_current;
	MediaImage_1426a6460& operator*() const { return *m_current; }
	MoveIterator_1426a6460& operator++() { ++m_current; return *this; }
	bool operator!=(const MoveIterator_1426a6460& a_other) const { return m_current != a_other.m_current; }
};

MediaImage_1426a6460* std_Uninit_copy_4(MoveIterator_1426a6460 first, MoveIterator_1426a6460 last, MediaImage_1426a6460* output, void* a_alloc)
{
	MediaImage_1426a6460* next = output;
	try {
		for (; first != last; ++output, ++first)
			new (output) MediaImage_1426a6460(static_cast<MediaImage_1426a6460&&>(*first));
	} catch (...) {
		for (; next != output; ++next)
			if (next) bnet_MediaImage_dtor(next);
		throw;
	}
	return output;
}
}   // namespace f4m_1426a6460

// @f4 0x1426a64f0
// ??$_Uninit_copy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VMediaImageFile@bnet@@@std@@@std@@@std@@@std@@PEAVMediaImageFile@bnet@@V?$StdAllocator@VMediaImageFile@bnet@@@_impl
namespace f4m_1426a6500 {
// src: reasoned name (VS2012 std::_Uninit_copy through std::move_iterator, i.e. an uninitialized move, for a 0x178-byte
// Bethesda.net record): move-constructs [first, last) into raw storage at dest while a vector grows; on an exception it
// destroys what it built and rethrows.

// Bethesda.net fixed-capacity string (0x150 bytes); its move constructor is not inlined in the game.
struct FixedString_1426a8e00
{
    FixedString_1426a8e00(FixedString_1426a8e00&& other);
    ~FixedString_1426a8e00();

    char* m_begin;        // 00
    char* m_end;          // 08
    char* m_capacity;     // 10
    size_t m_length;      // 18
    char m_local[0x130];  // 20
};

// The record: a string followed by plain values (layout from the member-wise move).
struct Elem_1426a6500
{
    Elem_1426a6500(Elem_1426a6500&& other)
        : m_name(static_cast<FixedString_1426a8e00&&>(other.m_name)),
          m_type(other.m_type),
          m_value(other.m_value),
          m_flags(other.m_flags),
          m_data(other.m_data),
          m_extra(other.m_extra)
    {
    }

    FixedString_1426a8e00 m_name;   // 000
    int m_type;                     // 150
    void* m_value;                  // 158
    int m_flags;                    // 160
    void* m_data;                   // 168
    void* m_extra;                  // 170
};

extern void (*DAT_1465a34c0)(void* p);   // the Bethesda.net free function

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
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
        void deallocate(T* p, size_t) { DAT_1465a34c0(p); }
        void destroy(T* p) { extern void std_Wrap_alloc_destroy(void*, void*); std_Wrap_alloc_destroy(this, p); }
    };
}
}

typedef std::move_iterator<Elem_1426a6500*> MoveIt;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<Elem_1426a6500> > ElemAlloc;

Elem_1426a6500* UninitMove_1426a6500(MoveIt _First, MoveIt _Last, Elem_1426a6500* _Dest, ElemAlloc& _Al,
                              std::_Nonscalar_ptr_iterator_tag)
{
    Elem_1426a6500* _Next = _Dest;
    try
    {
        for (; _First != _Last; ++_Dest, ++_First)
            _Al.construct(_Dest, *_First);
    }
    catch (...)
    {
        for (; _Next != _Dest; ++_Next)
            _Al.destroy(_Next);
        throw;
    }
    return _Dest;
}
}   // namespace f4m_1426a6500

// @f4 0x1426a65b0
// ??$_Uninit_copy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VMediaLink@bnet@@@std@@@std@@@std@@@std@@PEAVMediaLink@bnet@@V?$StdAllocator@VMediaLink@bnet@@@_impl@4@@std@@YAPEAV
namespace f4m_1426a65c0 {
struct FixedString_1426a9130
{
	FixedString_1426a9130(FixedString_1426a9130&& a_other);
	~FixedString_1426a9130();

	unsigned long long unk00;
	unsigned long long unk08;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	unsigned long long unk40;
	unsigned long long unk48;
	unsigned long long unk50;
	unsigned long long unk58;
	unsigned long long unk60;
};

struct FixedString_1426a8e00
{
	FixedString_1426a8e00(FixedString_1426a8e00&& a_other);
	~FixedString_1426a8e00();

	unsigned long long unk00;
	unsigned long long unk08;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	unsigned long long unk40;
	unsigned long long unk48;
	unsigned long long unk50;
	unsigned long long unk58;
	unsigned long long unk60;
	unsigned long long unk68;
	unsigned long long unk70;
	unsigned long long unk78;
	unsigned long long unk80;
	unsigned long long unk88;
	unsigned long long unk90;
	unsigned long long unk98;
	unsigned long long unkA0;
	unsigned long long unkA8;
	unsigned long long unkB0;
	unsigned long long unkB8;
	unsigned long long unkC0;
	unsigned long long unkC8;
	unsigned long long unkD0;
	unsigned long long unkD8;
	unsigned long long unkE0;
	unsigned long long unkE8;
	unsigned long long unkF0;
	unsigned long long unkF8;
	unsigned long long unk100;
	unsigned long long unk108;
	unsigned long long unk110;
	unsigned long long unk118;
	unsigned long long unk120;
	unsigned long long unk128;
	unsigned long long unk130;
	unsigned long long unk138;
	unsigned long long unk140;
	unsigned long long unk148;
};

struct Value_1426a65c0
{
	Value_1426a65c0(Value_1426a65c0&& a_other) :
		unk00(std::move(a_other.unk00))
	{
	}

	FixedString_1426a8e00 unk00;
};

struct Record_1426a65c0
{
	Record_1426a65c0(Record_1426a65c0&& a_other);

	FixedString_1426a9130 unk00;
	unsigned int unk68;
	Value_1426a65c0 unk70;
};

Record_1426a65c0::Record_1426a65c0(Record_1426a65c0&& a_other) :
	unk00(std::move(a_other.unk00)),
	unk68(a_other.unk68),
	unk70(std::move(a_other.unk70))
{
}

struct Allocator_1426a65c0
{
};

extern void FUN_1426218e0(Allocator_1426a65c0* a_alloc, Record_1426a65c0* a_record);

struct MoveIterator_1426a65c0
{
	Record_1426a65c0* m_current;
	Record_1426a65c0& operator*() const { return *m_current; }
	MoveIterator_1426a65c0& operator++() { ++m_current; return *this; }
	bool operator!=(const MoveIterator_1426a65c0& a_other) const { return m_current != a_other.m_current; }
};

Record_1426a65c0* std_Uninit_copy_6(MoveIterator_1426a65c0 first, MoveIterator_1426a65c0 last, Record_1426a65c0* output, Allocator_1426a65c0& a_alloc)
{
	Record_1426a65c0* next = output;
	try {
		for (; first != last; ++output, ++first)
			new (output) Record_1426a65c0(static_cast<Record_1426a65c0&&>(*first));
	} catch (...) {
		for (; next != output; ++next)
			FUN_1426218e0(&a_alloc, next);
		throw;
	}
	return output;
}
}   // namespace f4m_1426a65c0

// @f4 0x1426a6640
// ??$_Uninit_copy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VPrice@VCCS@bnet@@@std@@@std@@@std@@@std@@PEAVPrice@VCCS@bnet@@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@5@@std@@YAP
namespace f4m_1426a6650 {
// Uninitialized copy of RequestRecord elements from an iterator range with exception rollback.

class RequestRecord
{
public:
    RequestRecord(const RequestRecord& other);
    uint8_t data[0x710];
};

extern void VCCS_Price_dtor(RequestRecord* record);

struct RequestRecordIter
{
    RequestRecord* ptr;
    bool operator!=(const RequestRecordIter& other) const { return ptr != other.ptr; }
    RequestRecordIter& operator++() { ++ptr; return *this; }
    RequestRecord& operator*() const { return *ptr; }
};

RequestRecord* std_Uninit_copy_7(
    RequestRecordIter first,
    RequestRecordIter last,
    RequestRecord* dest,
    void* alloc)
{
    (void)alloc;
    RequestRecord* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            ::new (static_cast<void*>(dest)) RequestRecord(*first);
        }
    }
    catch (...)
    {
        for (; next != dest; ++next)
        {
            if (next)
                VCCS_Price_dtor(next);
        }
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a6650

// @f4 0x1426a66b0
// ??$_Uninit_copy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VUgcReleaseNote@bnet@@@std@@@std@@@std@@@std@@PEAVUgcReleaseNote@bnet@@V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl
namespace f4m_1426a66c0 {
// src: PDB 1.10.155
namespace bnet
{
    struct UgcReleaseNote
    {
        UgcReleaseNote(UgcReleaseNote& other);
        ~UgcReleaseNote();

        // Only the element size is needed for iteration.
        std::aligned_storage<0x330, 8>::type storage;
    };

    namespace _impl
    {
        template <class T> class StdAllocator;
    }
}

// src: PDB 1.10.155
typedef std::move_iterator<std::vector<bnet::UgcReleaseNote>::iterator> ReleaseNoteMoveIterator;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::UgcReleaseNote> > ReleaseNoteAllocator;

// src: reasoned from destruction of the successfully constructed range
void bnet_UgcReleaseNote_dtor(bnet::UgcReleaseNote* note);

// src: PDB 1.10.155 - std::_Uninit_copy
bnet::UgcReleaseNote* std_Uninit_copy_8(ReleaseNoteMoveIterator first, ReleaseNoteMoveIterator last,
    bnet::UgcReleaseNote* output, ReleaseNoteAllocator&, std::_Nonscalar_ptr_iterator_tag)
{
    bnet::UgcReleaseNote* next = output;
    try {
        for (; first != last; ++output, ++first)
            new (output) bnet::UgcReleaseNote(*first.base());
    } catch (...) {
        for (; next != output; ++next) {
            if (next)
                bnet_UgcReleaseNote_dtor(next);
        }
        throw;
    }
    return output;
}
}   // namespace f4m_1426a66c0

// @f4 0x1426a6720
// ??$_Uninit_copy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@W4Platform@bnet@@@std@@@std@@@std@@@std@@PEAW4Platform@bnet@@V?$StdAllocator@W4Platform@bnet@@@_impl@4@@std@@YAPEAW
namespace f4m_1426a6730 {
// vector<unsigned int> const iterator (pointer wrapper, passed by value)
struct UIntIterator_1426a6730
{
    uint32_t* ptr;
    const uint32_t& operator*() const { return *ptr; }
    UIntIterator_1426a6730& operator++() { ++ptr; return *this; }
    bool operator!=(const UIntIterator_1426a6730& right) const { return ptr != right.ptr; }
};
struct UIntAllocator_1426a6730
{
    void construct(uint32_t* p, const uint32_t& v) { ::new ((void*)p) uint32_t(v); }
    void destroy(uint32_t*) {}
};

// std::_Uninit_copy-style copy into raw storage
uint32_t* std_Uninit_copy_9(UIntIterator_1426a6730 first, UIntIterator_1426a6730 last, uint32_t* dest, UIntAllocator_1426a6730& al)
{
    uint32_t* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            al.construct(dest, *first);
    } catch (...) {
        for (; next != dest; ++next)
            al.destroy(next);
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a6730

// @f4 0x1426a6760
// ??$_Uninit_move@PEAVMediaImage@bnet@@PEAV12@V?$StdAllocator@VMediaImage@bnet@@@_impl@2@V12@@std@@YAPEAVMediaImage@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@VMediaImage@bnet@@@_impl@bnet@@@0@0U_
namespace f4m_1426a6770 {
// Move-constructs a range of 0x4f0-byte entries (a fixed string and a four-word container, rest left
// untouched) into uninitialised storage (uninitialized move), destroying the already built entries
// if a constructor throws. Returns the end of the destination.
// src: reasoned: FixedString_1426a9130 (move ctor named in the map), Container_1426a6770 with its member impl_FixedVector_op_assign (the unnamed move helper), Entry_1426a6770, std_Uninit_move_4
struct FixedString_1426a9130 {
    __int64 data[13];
    FixedString_1426a9130(FixedString_1426a9130&& o);
    ~FixedString_1426a9130();
};
struct Inner_1426a6770 {
    __int64 w0, w1, w2;
    Inner_1426a6770() : w0(0), w1(0), w2(0) {}
    ~Inner_1426a6770();
};
struct Container_1426a6770 {
    Inner_1426a6770 inner;
    __int64 w3;

    Container_1426a6770(Container_1426a6770&& o) : w3(0) { impl_FixedVector_op_assign(o); }
    void impl_FixedVector_op_assign(Container_1426a6770& o);
};
struct Entry_1426a6770 {
    FixedString_1426a9130 s;
    Container_1426a6770 c;
    __int64 rest[0x468 / 8];
    Entry_1426a6770(Entry_1426a6770&& o) : s(static_cast<FixedString_1426a9130&&>(o.s)), c(static_cast<Container_1426a6770&&>(o.c)) {}
};
extern void bnet_MediaImage_dtor(Entry_1426a6770* p);
struct Alloc_1426a6770 { void destroy(Entry_1426a6770* p) { if (p) bnet_MediaImage_dtor(p); } };
inline void construct(Entry_1426a6770* where, Entry_1426a6770&& v) { new ((void*)where) Entry_1426a6770(static_cast<Entry_1426a6770&&>(v)); }

Entry_1426a6770* std_Uninit_move_4(Entry_1426a6770* first, Entry_1426a6770* last, Entry_1426a6770* dest, Alloc_1426a6770& al)
{
    Entry_1426a6770* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            construct(dest, static_cast<Entry_1426a6770&&>(*first));
    } catch (...) {
        for (; next != dest; ++next)
            al.destroy(next);
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a6770

// @f4 0x1426a6800
// ??$_Uninit_move@PEAVMediaImageFile@bnet@@PEAV12@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@V12@@std@@YAPEAVMediaImageFile@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@VMediaImageFile@bnet@@@_i
namespace f4m_1426a6810 {
// src: reasoned from the fixed string move constructor and storage size
struct FixedString_1426a8e00 {
    __int64 data[42];
    FixedString_1426a8e00(FixedString_1426a8e00&& other);
    ~FixedString_1426a8e00();
};

// src: PDB 1.10.155
namespace bnet {
    class MediaImageFile {
    public:
        MediaImageFile(MediaImageFile&& other)
            : name(std::move(other.name)), a(other.a), b(other.b), c(other.c),
              d(other.d), e(other.e) {}

        FixedString_1426a8e00 name;
        int a;
        __int64 b;
        int c;
        __int64 d;
        __int64 e;
    };

    namespace _impl {
        template<class T> class StdAllocator;
        void std_Wrap_alloc_destroy(StdAllocator<MediaImageFile>* alloc, MediaImageFile* image);

        template<class T>
        class StdAllocator : public std::allocator<T> {
        public:
            void destroy(T* image) { std_Wrap_alloc_destroy(this, image); }
        };
    }
}

// src: PDB 1.10.155
typedef bnet::MediaImageFile Image;
typedef bnet::_impl::StdAllocator<Image> ImageAllocator;

// src: PDB 1.10.155
// std::_Uninit_move for bnet::MediaImageFile
Image* std_Uninit_move_5(Image* first, Image* last, Image* dest,
                     std::_Wrap_alloc<ImageAllocator>& alloc, Image*,
                     std::_Nonscalar_ptr_iterator_tag)
{
    Image* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            alloc.construct(dest, std::move(*first));
    } catch (...) {
        for (; next != dest; ++next)
            alloc.destroy(next);
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a6810

// @f4 0x1426a68b0
// ??$_Uninit_move@PEAVMediaLink@bnet@@PEAV12@V?$StdAllocator@VMediaLink@bnet@@@_impl@2@V12@@std@@YAPEAVMediaLink@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@VMediaLink@bnet@@@_impl@bnet@@@0@0U_Nons
namespace f4m_1426a68c0 {
// Move-constructs a range of entries (a string, an int and a second string) into uninitialised
// storage (uninitialized move), destroying the already built entries if a constructor throws.
// Returns the end of the destination.
// src: reasoned: FixedString_1426a9130 and FixedString_1426a8e00 (move ctors named in the map), Entry_1426a68c0, Alloc_1426a68c0, std_Uninit_move_6
struct FixedString_1426a9130 {
    __int64 data[13];
    FixedString_1426a9130(FixedString_1426a9130&& o);
    ~FixedString_1426a9130();
};
struct FixedString_1426a8e00 {
    __int64 data[42];
    FixedString_1426a8e00(FixedString_1426a8e00&& o);
    ~FixedString_1426a8e00();
};
struct Moved_1426a8e00 : FixedString_1426a8e00 {
    Moved_1426a8e00(Moved_1426a8e00&& o) : FixedString_1426a8e00(static_cast<FixedString_1426a8e00&&>(o)) {}
};
struct Entry_1426a68c0 {
    FixedString_1426a9130 a;
    int n;
    Moved_1426a8e00 b;
    Entry_1426a68c0(Entry_1426a68c0&& o) : a(static_cast<FixedString_1426a9130&&>(o.a)), n(o.n), b(static_cast<Moved_1426a8e00&&>(o.b)) {}
};
extern void FUN_1426218e0(void* alloc, Entry_1426a68c0* p);
struct Alloc_1426a68c0 { void destroy(Entry_1426a68c0* p) { FUN_1426218e0(this, p); } };
inline void construct(Entry_1426a68c0* where, Entry_1426a68c0&& v) { new ((void*)where) Entry_1426a68c0(static_cast<Entry_1426a68c0&&>(v)); }

Entry_1426a68c0* std_Uninit_move_6(Entry_1426a68c0* first, Entry_1426a68c0* last, Entry_1426a68c0* dest, Alloc_1426a68c0& al)
{
    Entry_1426a68c0* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            construct(dest, static_cast<Entry_1426a68c0&&>(*first));
    } catch (...) {
        for (; next != dest; ++next)
            al.destroy(next);
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a68c0

// @f4 0x1426a6930
// ??$_Uninit_move@PEAVPrice@VCCS@bnet@@PEAV123@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@V123@@std@@YAPEAVPrice@VCCS@bnet@@PEAV123@00AEAU?$_Wrap_alloc@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@bnet@@@0@
namespace f4m_1426a6940 {
// Uninitialized copy of RequestRecord elements with exception rollback via VCCS_Price_dtor.

class RequestRecord
{
public:
    RequestRecord(const RequestRecord& other);
    char data[0x710];
};

extern void VCCS_Price_dtor(RequestRecord* record);

RequestRecord* std_Uninit_move_7(RequestRecord* first, RequestRecord* last, RequestRecord* dest)
{
    RequestRecord* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
            ::new ((void*)dest) RequestRecord(*first);
    }
    catch (...)
    {
        for (; next != dest; ++next)
            if (next)
                VCCS_Price_dtor(next);
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a6940

// @f4 0x1426a6990
// ??$_Uninit_move@PEAVUgcAuthor@bnet@@PEAV12@V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@V12@@std@@YAPEAVUgcAuthor@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@VUgcAuthor@bnet@@@_impl@bnet@@@0@0U_Nons
namespace f4m_1426a69a0 {
// Move-constructs a range of fixed-size strings into uninitialized storage (uninitialized move),
// destroying the already built strings if a constructor throws. Returns the end of the destination.
// src: FixedString_1426a90a0 move ctor in shared symbol map; reasoned: std_Uninit_move_10
struct FixedString_1426a90a0 {
    __int64 data[9];
    FixedString_1426a90a0(FixedString_1426a90a0&& o);
    ~FixedString_1426a90a0();
};
typedef FixedString_1426a90a0 Str;
void std_Wrap_alloc_destroy_5(void* al, Str* p);
inline void construct(Str* where, Str&& v) { ::new ((void*)where) Str(static_cast<Str&&>(v)); }

Str* std_Uninit_move_10(Str* first, Str* last, Str* dest, void* al)
{
    Str* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            construct(dest, static_cast<Str&&>(*first));
    } catch (...) {
        for (; next != dest; ++next)
            std_Wrap_alloc_destroy_5(al, next);
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a69a0

// @f4 0x1426a69f0
// ??$_Uninit_move@PEAVUgcComment@bnet@@PEAV12@V?$StdAllocator@VUgcComment@bnet@@@_impl@2@V12@@std@@YAPEAVUgcComment@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@VUgcComment@bnet@@@_impl@bnet@@@0@0U_
namespace f4m_1426a6a00 {
// Uninitialized move of 0x4a0-byte elements with exception rollback via bnet_UgcComment_dtor.
// src: reasoned name

struct Elem_1426a6a00;
extern void bnet_UgcComment_ctor(Elem_1426a6a00* dst, Elem_1426a6a00* src);
extern void bnet_UgcComment_dtor(Elem_1426a6a00* p);

struct Elem_1426a6a00
{
    uint8_t unk00[0x4a0];
    Elem_1426a6a00(Elem_1426a6a00& other) { bnet_UgcComment_ctor(this, &other); }
};

struct Alloc_1426a6a00
{
    void destroy(Elem_1426a6a00* p)
    {
        if (p)
            bnet_UgcComment_dtor(p);
    }
};

Elem_1426a6a00* UninitMove_1426a6a00(Elem_1426a6a00* first, Elem_1426a6a00* last, Elem_1426a6a00* dest, Alloc_1426a6a00& alloc)
{
    Elem_1426a6a00* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            new (static_cast<void*>(dest)) Elem_1426a6a00(*first);
        }
    }
    catch (...)
    {
        for (; next != dest; ++next)
        {
            alloc.destroy(next);
        }
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a6a00

// @f4 0x1426a6a50
// ??$_Uninit_move@PEAVUgcContent@bnet@@PEAV12@V?$StdAllocator@VUgcContent@bnet@@@_impl@2@V12@@std@@YAPEAVUgcContent@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@VUgcContent@bnet@@@_impl@bnet@@@0@0U_
namespace f4m_1426a6a60 {
// src: PDB 1.10.155

struct Elem_1426a6a60 {
    uint8_t unk00[0xbfe0];
    __forceinline Elem_1426a6a60(Elem_1426a6a60& o);
    ~Elem_1426a6a60();
};
void bnet_UgcContent_ctor(Elem_1426a6a60* dst, Elem_1426a6a60* src);
inline Elem_1426a6a60::Elem_1426a6a60(Elem_1426a6a60& o) { bnet_UgcContent_ctor(this, &o); }

// src: exception rollback destroys a constructed element only when its slot is non-null.
void DestroyElement_FUN_142622920(Elem_1426a6a60* element);

struct Alloc_1426a6a60 {
    void destroy(Elem_1426a6a60* p) { if (p) DestroyElement_FUN_142622920(p); }
};

Elem_1426a6a60* UninitMove_1426a6a60(Elem_1426a6a60* _First, Elem_1426a6a60* _Last, Elem_1426a6a60* _Dest, Alloc_1426a6a60& _Al) {
    Elem_1426a6a60* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) Elem_1426a6a60(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            _Al.destroy(_Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace f4m_1426a6a60

// @f4 0x1426a6ab0
// ??$_Uninit_move@PEAVUgcNotification@bnet@@PEAV12@V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@V12@@std@@YAPEAVUgcNotification@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@VUgcNotification@bnet@
namespace f4m_1426a6ac0 {
// src: PDB 1.10.155
// std::_Uninit_move for bnet::UgcNotification.
// src: Fixed string move constructors from the shared map, member order inferred from construction.
namespace bnet { namespace _impl {
template <class T> class StdAllocator { };
namespace _detail {
template <class C, int N, bool A, bool B, class Al> class FixedString {
public:
    __int64 data[((N == 256) ? 0x120 : 0x30) / 8];
    FixedString(FixedString&& o);
    ~FixedString();
};
}
template <int N, bool A, bool B, class Al> class FixedString {
public:
    __int64 data[0x38 / 8];
    FixedString(FixedString&& o);
    ~FixedString();
};
} }
struct FixedString_1426a91c0 {
    __int64 data[6];
    FixedString_1426a91c0(FixedString_1426a91c0&& o);
    ~FixedString_1426a91c0();
};
struct FixedString_1426a9010 {
    __int64 data[9];
    FixedString_1426a9010(FixedString_1426a9010&& o);
    ~FixedString_1426a9010();
};
typedef bnet::_impl::FixedString<20, true, true, bnet::_impl::StdAllocator<char> > S20;
typedef bnet::_impl::_detail::FixedString<char, 256, true, true, bnet::_impl::StdAllocator<char> > S256;
typedef bnet::_impl::_detail::FixedString<char, 10, true, true, bnet::_impl::StdAllocator<char> > S10;
template <class B> struct Moved : B {
    Moved(Moved&& o) : B(static_cast<B&&>(o)) {}
};
namespace bnet {
class UgcNotification {
public:
    FixedString_1426a91c0 a;
    Moved<S20> b;
    Moved<S256> c;
    Moved<FixedString_1426a9010> d;
    Moved<S10> e;
    UgcNotification(UgcNotification&& o)
        : a(static_cast<FixedString_1426a91c0&&>(o.a)),
          b(static_cast<Moved<S20>&&>(o.b)),
          c(static_cast<Moved<S256>&&>(o.c)),
          d(static_cast<Moved<FixedString_1426a9010>&&>(o.d)),
          e(static_cast<Moved<S10>&&>(o.e)) {}
};
}
using bnet::UgcNotification;
// src: reasoned from the destruction of each completed notification during unwinding.
void bnet_UgcNotification_dtor(UgcNotification* notification);

namespace std {
template <class Alloc> struct _Wrap_alloc;
struct _Nonscalar_ptr_iterator_tag {};

// src: PDB 1.10.155
template <class Input, class Output, class Alloc, class Value>
Output _Uninit_move(Input first, Input last, Output dest, _Wrap_alloc<Alloc>&,
                    Value*, _Nonscalar_ptr_iterator_tag)
{
    Output next = dest;
    try {
        for (; first != last; ++dest, ++first)
            ::new (static_cast<void*>(dest)) Value(static_cast<Value&&>(*first));
    } catch (...) {
        for (; next != dest; ++next) {
            if (next)
                bnet_UgcNotification_dtor(next);
        }
        throw;
    }
    return dest;
}

template UgcNotification* _Uninit_move(
    UgcNotification*, UgcNotification*, UgcNotification*,
    _Wrap_alloc<bnet::_impl::StdAllocator<UgcNotification> >&,
    UgcNotification*, _Nonscalar_ptr_iterator_tag);
}
}   // namespace f4m_1426a6ac0

// @f4 0x1426a6b60
// ??$_Uninit_move@PEAVUgcReleaseNote@bnet@@PEAV12@V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@2@V12@@std@@YAPEAVUgcReleaseNote@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@VUgcReleaseNote@bnet@@@_i
namespace f4m_1426a6b70 {
// Uninitialized move of 0x330-byte elements with exception rollback via bnet_UgcReleaseNote_dtor.
// src: reasoned name

struct Elem_1426a6b70;
extern void bnet_UgcReleaseNote_ctor(Elem_1426a6b70* dst, Elem_1426a6b70* src);
extern void bnet_UgcReleaseNote_dtor(Elem_1426a6b70* p);

struct Elem_1426a6b70
{
    uint8_t unk00[0x330];
    Elem_1426a6b70(Elem_1426a6b70& other) { bnet_UgcReleaseNote_ctor(this, &other); }
};

struct Alloc_1426a6b70
{
    void destroy(Elem_1426a6b70* p)
    {
        if (p)
            bnet_UgcReleaseNote_dtor(p);
    }
};

Elem_1426a6b70* UninitMove_1426a6b70(Elem_1426a6b70* first, Elem_1426a6b70* last, Elem_1426a6b70* dest, Alloc_1426a6b70& alloc)
{
    Elem_1426a6b70* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            ::new (dest) Elem_1426a6b70(*first);
        }
    }
    catch (...)
    {
        for (; next != dest; ++next)
        {
            alloc.destroy(next);
        }
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a6b70

// @f4 0x1426a6bc0
// ??$_Uninitialized_copy@PEAVMediaImageFile@bnet@@PEAV12@U?$_Wrap_alloc@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVMediaImageFile@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocat
namespace f4m_1426a6bd0 {
struct Tag
{
};
void std_Uninit_copy_10(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_10(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_1426a6bd0

// @f4 0x1426a6be0
// ??$_Uninitialized_copy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@@std@@@std@@@std@@PEAV?$FixedString
namespace f4m_1426a6bf0 {
struct Tag
{
};
void std_Uninit_copy(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_2(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_1426a6bf0

// @f4 0x1426a6c00
// ??$_Uninitialized_copy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@@std@@@std@@@std@@PEAV?$FixedStri
namespace f4m_1426a6c10 {
struct Tag
{
};
void std_Uninit_copy_2(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_3(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_2(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_1426a6c10

// @f4 0x1426a6c20
// ??$_Uninitialized_copy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@@std@@@std@@@std@@PEAV?$FixedStri
namespace f4m_1426a6c30 {
struct Tag
{
};
void std_Uninit_copy_3(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_4(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_3(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_1426a6c30

// @f4 0x1426a6c40
// ??$_Uninitialized_copy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VMediaImage@bnet@@@std@@@std@@@std@@@std@@PEAVMediaImage@bnet@@U?$_Wrap_alloc@V?$StdAllocator@VMediaImage@bn
namespace f4m_1426a6c50 {
struct Tag
{
};
void std_Uninit_copy_4(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_5(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_4(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_1426a6c50

// @f4 0x1426a6c60
// ??$_Uninitialized_copy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VMediaImageFile@bnet@@@std@@@std@@@std@@@std@@PEAVMediaImageFile@bnet@@U?$_Wrap_alloc@V?$StdAllocator@VMedia
namespace f4m_1426a6c70 {
struct Tag
{
};
void std_Uninit_copy_5(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_6(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_5(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_1426a6c70

// @f4 0x1426a6c80
// ??$_Uninitialized_copy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VMediaLink@bnet@@@std@@@std@@@std@@@std@@PEAVMediaLink@bnet@@U?$_Wrap_alloc@V?$StdAllocator@VMediaLink@bnet@
namespace f4m_1426a6c90 {
struct Tag
{
};
void std_Uninit_copy_6(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_7(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_6(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_1426a6c90

// @f4 0x1426a6ca0
// ??$_Uninitialized_copy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VPrice@VCCS@bnet@@@std@@@std@@@std@@@std@@PEAVPrice@VCCS@bnet@@U?$_Wrap_alloc@V?$StdAllocator@VPrice@VCCS@bn
namespace f4m_1426a6cb0 {
struct Tag
{
};
void std_Uninit_copy_7(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_8(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_7(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_1426a6cb0

// @f4 0x1426a6cc0
// ??$_Uninitialized_copy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VUgcReleaseNote@bnet@@@std@@@std@@@std@@@std@@PEAVUgcReleaseNote@bnet@@U?$_Wrap_alloc@V?$StdAllocator@VUgcRe
namespace f4m_1426a6cd0 {
struct Tag
{
};
void std_Uninit_copy_8(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_9(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_8(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_1426a6cd0

// @f4 0x1426a6ce0
// ??$_Uninitialized_copy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@W4Platform@bnet@@@std@@@std@@@std@@@std@@PEAW4Platform@bnet@@U?$_Wrap_alloc@V?$StdAllocator@W4Platform@bnet@
namespace f4m_1426a6cf0 {
struct Tag
{
};
void std_Uninit_copy_9(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_10(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_9(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_1426a6cf0

// @f4 0x1426a6d00
// ??$_Uninitialized_move@PEAVMediaImage@bnet@@PEAV12@U?$_Wrap_alloc@V?$StdAllocator@VMediaImage@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVMediaImage@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@VMediaIma
namespace f4m_1426a6d10 {
// std_Uninitialized_move: passes its four arguments on to std_Uninit_move_4 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426a6d10 {
};

void std_Uninit_move_4(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426a6d10 a_tag);

void std_Uninitialized_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426a6d10 tag;
    std_Uninit_move_4(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426a6d10

// @f4 0x1426a6d20
// ??$_Uninitialized_move@PEAVMediaImageFile@bnet@@PEAV12@U?$_Wrap_alloc@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVMediaImageFile@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocat
namespace f4m_1426a6d30 {
// std_Uninitialized_move_2: passes its four arguments on to std_Uninit_move_5 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426a6d30 {
};

void std_Uninit_move_5(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426a6d30 a_tag);

void std_Uninitialized_move_2(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426a6d30 tag;
    std_Uninit_move_5(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426a6d30

// @f4 0x1426a6d40
// ??$_Uninitialized_move@PEAVMediaLink@bnet@@PEAV12@U?$_Wrap_alloc@V?$StdAllocator@VMediaLink@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVMediaLink@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@VMediaLink@b
namespace f4m_1426a6d50 {
// std_Uninitialized_move_3: passes its four arguments on to std_Uninit_move_6 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426a6d50 {
};

void std_Uninit_move_6(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426a6d50 a_tag);

void std_Uninitialized_move_3(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426a6d50 tag;
    std_Uninit_move_6(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426a6d50

// @f4 0x1426a6d60
// ??$_Uninitialized_move@PEAVPrice@VCCS@bnet@@PEAV123@U?$_Wrap_alloc@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVPrice@VCCS@bnet@@PEAV123@00AEAU?$_Wrap_alloc@V?$StdAllocator@VPrice@
namespace f4m_1426a6d70 {
// std_Uninitialized_move_4: passes its four arguments on to std_Uninit_move_7 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426a6d70 {
};

void std_Uninit_move_7(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426a6d70 a_tag);

void std_Uninitialized_move_4(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426a6d70 tag;
    std_Uninit_move_7(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426a6d70

// @f4 0x1426a6d80
// ??$_Uninitialized_move@PEAVUgcAuthor@bnet@@PEAV12@U?$_Wrap_alloc@V?$StdAllocator@VUgcAuthor@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVUgcAuthor@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@VUgcAuthor@b
namespace f4m_1426a6d90 {
// std_Uninitialized_move_5: passes its four arguments on to std_Uninit_move_10 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426a6d90 {
};

void std_Uninit_move_10(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426a6d90 a_tag);

void std_Uninitialized_move_5(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426a6d90 tag;
    std_Uninit_move_10(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426a6d90

// @f4 0x1426a6da0
// ??$_Uninitialized_move@PEAVUgcComment@bnet@@PEAV12@U?$_Wrap_alloc@V?$StdAllocator@VUgcComment@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVUgcComment@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@VUgcComme
namespace f4m_1426a6db0 {
// std_Uninitialized_move_6: passes its four arguments on to std_Uninit_move_11 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426a6db0 {
};

void std_Uninit_move_11(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426a6db0 a_tag);

void std_Uninitialized_move_6(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426a6db0 tag;
    std_Uninit_move_11(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426a6db0

// @f4 0x1426a6dc0
// ??$_Uninitialized_move@PEAVUgcContent@bnet@@PEAV12@U?$_Wrap_alloc@V?$StdAllocator@VUgcContent@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVUgcContent@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@VUgcConte
namespace f4m_1426a6dd0 {
// std_Uninitialized_move_7: passes its four arguments on to std_Uninit_move_12 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426a6dd0 {
};

void std_Uninit_move_12(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426a6dd0 a_tag);

void std_Uninitialized_move_7(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426a6dd0 tag;
    std_Uninit_move_12(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426a6dd0

// @f4 0x1426a6de0
// ??$_Uninitialized_move@PEAVUgcNotification@bnet@@PEAV12@U?$_Wrap_alloc@V?$StdAllocator@VUgcNotification@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVUgcNotification@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllo
namespace f4m_1426a6df0 {
// std_Uninitialized_move_8: passes its four arguments on to std_Uninit_move_13 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426a6df0 {
};

void std_Uninit_move_13(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426a6df0 a_tag);

void std_Uninitialized_move_8(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426a6df0 tag;
    std_Uninit_move_13(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426a6df0

// @f4 0x1426a6e00
// ??$_Uninitialized_move@PEAVUgcReleaseNote@bnet@@PEAV12@U?$_Wrap_alloc@V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVUgcReleaseNote@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocat
namespace f4m_1426a6e10 {
// std_Uninitialized_move_9: passes its four arguments on to std_Uninit_move_8 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426a6e10 {
};

void std_Uninit_move_8(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426a6e10 a_tag);

void std_Uninitialized_move_9(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426a6e10 tag;
    std_Uninit_move_8(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426a6e10

// @f4 0x1426a6f90
// ??$assign@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@@std@@@std@@@std@@@?$vector@V?$FixedString@$09$0
namespace f4m_1426a6fa0 {
// Empty iterator-category tag, passed by value.
struct ForwardIteratorTag_1426a6fa0
{
};

// An element of the array (only its address is used here).
struct Element_1426a6fa0
{
	void* m_first;
	void* m_second;
};

// An iterator over the elements.
struct ElementIterator_1426a6fa0
{
	const Element_1426a6fa0* m_ptr;
};

inline ForwardIteratorTag_1426a6fa0 IteratorCategory_1426a6fa0(const ElementIterator_1426a6fa0&)
{
	ForwardIteratorTag_1426a6fa0 category;
	return category;
}

// A vector: begin, last and end pointers.
struct ElementVector_1426a6fa0
{
	Element_1426a6fa0* m_begin;
	Element_1426a6fa0* m_last;
	Element_1426a6fa0* m_end;

	void std_vector_clear();
	void std_vector_Insert(Element_1426a6fa0* a_where, ElementIterator_1426a6fa0 a_first, ElementIterator_1426a6fa0 a_last, ForwardIteratorTag_1426a6fa0 a_category);
	void Insert(Element_1426a6fa0* a_where, ElementIterator_1426a6fa0 a_first, ElementIterator_1426a6fa0 a_last)
	{
		std_vector_Insert(a_where, a_first, a_last, IteratorCategory_1426a6fa0(a_first));
	}
	void std_vector_assign(ElementIterator_1426a6fa0 a_first, ElementIterator_1426a6fa0 a_last);
};

// Builds the vector from the range [a_first, a_last).
void ElementVector_1426a6fa0::std_vector_assign(ElementIterator_1426a6fa0 a_first, ElementIterator_1426a6fa0 a_last)
{
	std_vector_clear();
	Insert(m_begin, a_first, a_last);
}
}   // namespace f4m_1426a6fa0

// @f4 0x1426a6fd0
// ??$assign@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@@std@@@std@@@std@@@?$vector@V?$FixedString@$0E
namespace f4m_1426a6fe0 {
// Empty iterator-category tag, passed by value.
struct ForwardIteratorTag_1426a6fe0
{
};

// An element of the array (only its address is used here).
struct Element_1426a6fe0
{
	void* m_first;
	void* m_second;
};

// An iterator over the elements.
struct ElementIterator_1426a6fe0
{
	const Element_1426a6fe0* m_ptr;
};

inline ForwardIteratorTag_1426a6fe0 IteratorCategory_1426a6fe0(const ElementIterator_1426a6fe0&)
{
	ForwardIteratorTag_1426a6fe0 category;
	return category;
}

// A vector: begin, last and end pointers.
struct ElementVector_1426a6fe0
{
	Element_1426a6fe0* m_begin;
	Element_1426a6fe0* m_last;
	Element_1426a6fe0* m_end;

	void std_vector_clear_2();
	void std_vector_Insert_2(Element_1426a6fe0* a_where, ElementIterator_1426a6fe0 a_first, ElementIterator_1426a6fe0 a_last, ForwardIteratorTag_1426a6fe0 a_category);
	void Insert(Element_1426a6fe0* a_where, ElementIterator_1426a6fe0 a_first, ElementIterator_1426a6fe0 a_last)
	{
		std_vector_Insert_2(a_where, a_first, a_last, IteratorCategory_1426a6fe0(a_first));
	}
	void std_vector_assign_2(ElementIterator_1426a6fe0 a_first, ElementIterator_1426a6fe0 a_last);
};

// Builds the vector from the range [a_first, a_last).
void ElementVector_1426a6fe0::std_vector_assign_2(ElementIterator_1426a6fe0 a_first, ElementIterator_1426a6fe0 a_last)
{
	std_vector_clear_2();
	Insert(m_begin, a_first, a_last);
}
}   // namespace f4m_1426a6fe0

// @f4 0x1426a7010
// ??$assign@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@@std@@@std@@@std@@@?$vector@V?$FixedString@$0I
namespace f4m_1426a7020 {
// Empty iterator-category tag, passed by value.
struct ForwardIteratorTag_1426a7020
{
};

// An element of the array (only its address is used here).
struct Element_1426a7020
{
	void* m_first;
	void* m_second;
};

// An iterator over the elements.
struct ElementIterator_1426a7020
{
	const Element_1426a7020* m_ptr;
};

inline ForwardIteratorTag_1426a7020 IteratorCategory_1426a7020(const ElementIterator_1426a7020&)
{
	ForwardIteratorTag_1426a7020 category;
	return category;
}

// A vector: begin, last and end pointers.
struct ElementVector_1426a7020
{
	Element_1426a7020* m_begin;
	Element_1426a7020* m_last;
	Element_1426a7020* m_end;

	void std_vector_clear_3();
	void std_vector_Insert_3(Element_1426a7020* a_where, ElementIterator_1426a7020 a_first, ElementIterator_1426a7020 a_last, ForwardIteratorTag_1426a7020 a_category);
	void Insert(Element_1426a7020* a_where, ElementIterator_1426a7020 a_first, ElementIterator_1426a7020 a_last)
	{
		std_vector_Insert_3(a_where, a_first, a_last, IteratorCategory_1426a7020(a_first));
	}
	void std_vector_assign_3(ElementIterator_1426a7020 a_first, ElementIterator_1426a7020 a_last);
};

// Builds the vector from the range [a_first, a_last).
void ElementVector_1426a7020::std_vector_assign_3(ElementIterator_1426a7020 a_first, ElementIterator_1426a7020 a_last)
{
	std_vector_clear_3();
	Insert(m_begin, a_first, a_last);
}
}   // namespace f4m_1426a7020

// @f4 0x1426a7050
// ??$assign@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VMediaImage@bnet@@@std@@@std@@@std@@@std@@@?$vector@VMediaImage@bnet@@V?$StdAllocator@VMediaImage@bnet@@@_impl@2@@std@@QE
namespace f4m_1426a7060 {
// Stand-in for the collection whose first two words are read as lookup keys.
struct Holder {
    uint64_t m0;
    uint64_t m8;
};

// Stand-in for the word argument: the low byte is a flag, the whole word is a value.
union ArgWord {
    uint64_t word;
    uint8_t flag;
};

extern "C" void std_vector_erase(Holder* self, uint64_t* out, uint64_t key0, uint64_t key1);
extern "C" void std_vector_Insert_4(Holder* self, uint64_t key0, uint64_t value, uint64_t upper, uint8_t flag);

// std_vector_assign_4: real name unknown (accepted FUN_ placeholder).
void std_vector_assign_4(Holder* self, volatile ArgWord arg2, volatile uint64_t arg3) {
    uint64_t out;
    std_vector_erase(self, &out, self->m0, self->m8);
    std_vector_Insert_4(self, self->m0, arg2.word, arg3, arg2.flag);
}
}   // namespace f4m_1426a7060

// @f4 0x1426a70a0
// ??$assign@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VMediaImageFile@bnet@@@std@@@std@@@std@@@std@@@?$vector@VMediaImageFile@bnet@@V?$StdAllocator@VMediaImageFile@bnet@@@_imp
namespace f4m_1426a70b0 {
// Empty iterator-category tag, passed by value.
struct ForwardIteratorTag_1426a70b0
{
};

// An element of the array (only its address is used here).
struct Element_1426a70b0
{
	void* m_first;
	void* m_second;
};

// An iterator over the elements.
struct ElementIterator_1426a70b0
{
	const Element_1426a70b0* m_ptr;
};

inline ForwardIteratorTag_1426a70b0 IteratorCategory_1426a70b0(const ElementIterator_1426a70b0&)
{
	ForwardIteratorTag_1426a70b0 category;
	return category;
}

// A vector: begin, last and end pointers.
struct ElementVector_1426a70b0
{
	Element_1426a70b0* m_begin;
	Element_1426a70b0* m_last;
	Element_1426a70b0* m_end;

	void std_vector_clear_4();
	void std_vector_Insert_5(Element_1426a70b0* a_where, ElementIterator_1426a70b0 a_first, ElementIterator_1426a70b0 a_last, ForwardIteratorTag_1426a70b0 a_category);
	void Insert(Element_1426a70b0* a_where, ElementIterator_1426a70b0 a_first, ElementIterator_1426a70b0 a_last)
	{
		std_vector_Insert_5(a_where, a_first, a_last, IteratorCategory_1426a70b0(a_first));
	}
	void std_vector_assign_5(ElementIterator_1426a70b0 a_first, ElementIterator_1426a70b0 a_last);
};

// Builds the vector from the range [a_first, a_last).
void ElementVector_1426a70b0::std_vector_assign_5(ElementIterator_1426a70b0 a_first, ElementIterator_1426a70b0 a_last)
{
	std_vector_clear_4();
	Insert(m_begin, a_first, a_last);
}
}   // namespace f4m_1426a70b0

// @f4 0x1426a70e0
// ??$assign@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VMediaLink@bnet@@@std@@@std@@@std@@@std@@@?$vector@VMediaLink@bnet@@V?$StdAllocator@VMediaLink@bnet@@@_impl@2@@std@@QEAAX
namespace f4m_1426a70f0 {
struct Elem;
struct RangeOwner { Elem* first; Elem* last; };
void std_vector_Destroy_5(void* owner, Elem* first, Elem* last);
void std_vector_Insert_6(RangeOwner* owner, Elem* first, uintptr_t value, uintptr_t extra, unsigned char tag);
union Value { volatile uintptr_t whole; unsigned char byte; };
void std_vector_assign_6(RangeOwner* owner, Value value, Value extra)
{
    std_vector_Destroy_5(owner, owner->first, owner->last);
    Elem* first = owner->first;
    owner->last = first;
    std_vector_Insert_6(owner, first, value.whole, extra.whole, value.byte);
}
}   // namespace f4m_1426a70f0

// @f4 0x1426a7130
// ??$assign@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VPrice@VCCS@bnet@@@std@@@std@@@std@@@std@@@?$vector@VPrice@VCCS@bnet@@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@std@@QE
namespace f4m_1426a7140 {
// Stand-in for the collection whose first two words are read as lookup keys.
struct Holder {
    uint64_t m0;
    uint64_t m8;
};

// Stand-in for the word argument: the low byte is a flag, the whole word is a value.
union ArgWord {
    uint64_t word;
    uint8_t flag;
};

extern "C" void std_vector_erase_2(Holder* self, uint64_t* out, uint64_t key0, uint64_t key1);
extern "C" void std_vector_Insert_7(Holder* self, uint64_t key0, uint64_t value, uint64_t upper, uint8_t flag);

// std_vector_assign_7: real name unknown (accepted FUN_ placeholder).
void std_vector_assign_7(Holder* self, volatile ArgWord arg2, volatile uint64_t arg3) {
    uint64_t out;
    std_vector_erase_2(self, &out, self->m0, self->m8);
    std_vector_Insert_7(self, self->m0, arg2.word, arg3, arg2.flag);
}
}   // namespace f4m_1426a7140

// @f4 0x1426a7180
// ??$assign@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VUgcReleaseNote@bnet@@@std@@@std@@@std@@@std@@@?$vector@VUgcReleaseNote@bnet@@V?$StdAllocator@VUgcReleaseNote@bnet@@@_imp
namespace f4m_1426a7190 {
// Stand-in for the collection whose first two words are read as lookup keys.
struct Holder {
    uint64_t m0;
    uint64_t m8;
};

// Stand-in for the word argument: the low byte is a flag, the whole word is a value.
union ArgWord {
    uint64_t word;
    uint8_t flag;
};

extern "C" void std_vector_erase_3(Holder* self, uint64_t* out, uint64_t key0, uint64_t key1);
extern "C" void std_vector_Insert_8(Holder* self, uint64_t key0, uint64_t value, uint64_t upper, uint8_t flag);

// std_vector_assign_8: real name unknown (accepted FUN_ placeholder).
void std_vector_assign_8(Holder* self, volatile ArgWord arg2, volatile uint64_t arg3) {
    uint64_t out;
    std_vector_erase_3(self, &out, self->m0, self->m8);
    std_vector_Insert_8(self, self->m0, arg2.word, arg3, arg2.flag);
}
}   // namespace f4m_1426a7190

// @f4 0x1426a71d0
// ??$assign@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@W4Platform@bnet@@@std@@@std@@@std@@@std@@@?$vector@W4Platform@bnet@@V?$StdAllocator@W4Platform@bnet@@@_impl@2@@std@@QEAAX
#pragma push_macro("PRE")
namespace f4m_1426a71e0 {
// src: PC_PDB_2019 0x1426a71e0
// std::vector<bnet::Platform, bnet::_impl::StdAllocator<bnet::Platform> >::assign<move_iterator>
// src: PDB 1.10.155 0x1426a71e0
// Callee 0x1426a44e0 is std::vector<bnet::Platform>::_Insert(..., forward_iterator_tag).
// src: PDB 1.10.155 0x1426a44e0
struct Vec
{
    void* begin;
    void* finish;
    void* end;
};
struct FwdTag
{
};
struct Iter
{
    void* ptr;
};
extern "C" void std_vector_Insert_9(Vec*, void*, Iter, Iter, FwdTag);
#define PRE unsigned __int64 raw = *(unsigned __int64*)&first; FwdTag tag = (FwdTag&)raw;
struct Holder { void* p; };
void std_vector_assign_9(Vec* self, Iter first, Iter last)
{
    PRE
    Holder h; h.p = self->begin;
    self->finish = h.p;
    std_vector_Insert_9(self, h.p, first, last, tag);
}
}   // namespace f4m_1426a71e0
#pragma pop_macro("PRE")

// @f4 0x1426a7200
// ??$construct@VMediaImage@bnet@@V12@@?$_Wrap_alloc@V?$StdAllocator@VMediaImage@bnet@@@_impl@bnet@@@std@@QEAAXPEAVMediaImage@bnet@@$$QEAV23@@Z
namespace f4m_1426a7210 {
// std_Wrap_alloc_construct: allocator construct of a (FixedString, vector) pair by move
struct FixedString_1426a9130
{
    FixedString_1426a9130(FixedString_1426a9130&& arOther);
    ~FixedString_1426a9130();
    char data[0x68];
};

struct VectorVal_1426a7280
{
    VectorVal_1426a7280() : pAlloc(0), pFirst(0), pLast(0) {}
    ~VectorVal_1426a7280();
    void* pAlloc;
    void* pFirst;
    void* pLast;
};

struct Vector_1426a7280 : VectorVal_1426a7280
{
    Vector_1426a7280(Vector_1426a7280&& arOther) : pEnd(0)
    {
        impl_FixedVector_op_assign(arOther);
    }
    void impl_FixedVector_op_assign(Vector_1426a7280& arOther); // _Assign_rv

    void* pEnd;
};

struct Pair_1426a7280
{
    Pair_1426a7280(Pair_1426a7280&& arOther) : first(std::move(arOther.first)), second(std::move(arOther.second)) {}
    FixedString_1426a9130 first;   // +0x00
    Vector_1426a7280 second;       // +0x68
};

struct Allocator_1426a7280
{
    void std_Wrap_alloc_construct(Pair_1426a7280* apWhere, Pair_1426a7280&& arValue);
};

void Allocator_1426a7280::std_Wrap_alloc_construct(Pair_1426a7280* apWhere, Pair_1426a7280&& arValue)
{
    ::new ((void*)apWhere) Pair_1426a7280(std::move(arValue));
}
}   // namespace f4m_1426a7210

// @f4 0x1426a7270
// ??$construct@VMediaImage@bnet@@V12@@?$allocator_traits@V?$StdAllocator@VMediaImage@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VMediaImage@bnet@@@_impl@bnet@@PEAVMediaImage@4@$$QEAV54@@Z
namespace f4m_1426a7280 {
// std_allocator_traits_construct: allocator construct of a (FixedString, vector) pair by move
struct FixedString_1426a9130
{
    FixedString_1426a9130(FixedString_1426a9130&& arOther);
    ~FixedString_1426a9130();
    char data[0x68];
};

struct VectorVal_1426a7280
{
    VectorVal_1426a7280() : pAlloc(0), pFirst(0), pLast(0) {}
    ~VectorVal_1426a7280();
    void* pAlloc;
    void* pFirst;
    void* pLast;
};

struct Vector_1426a7280 : VectorVal_1426a7280
{
    Vector_1426a7280(Vector_1426a7280&& arOther) : pEnd(0)
    {
        impl_FixedVector_op_assign(arOther);
    }
    void impl_FixedVector_op_assign(Vector_1426a7280& arOther); // _Assign_rv

    void* pEnd;
};

struct Pair_1426a7280
{
    Pair_1426a7280(Pair_1426a7280&& arOther) : first(std::move(arOther.first)), second(std::move(arOther.second)) {}
    FixedString_1426a9130 first;   // +0x00
    Vector_1426a7280 second;       // +0x68
};

struct Allocator_1426a7280
{
    void std_allocator_traits_construct(Pair_1426a7280* apWhere, Pair_1426a7280&& arValue);
};

void Allocator_1426a7280::std_allocator_traits_construct(Pair_1426a7280* apWhere, Pair_1426a7280&& arValue)
{
    ::new ((void*)apWhere) Pair_1426a7280(std::move(arValue));
}
}   // namespace f4m_1426a7280

// @f4 0x1426a72e0
// ??$construct@VMediaImageFile@bnet@@AEAV12@@?$_Wrap_alloc@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@bnet@@@std@@QEAAXPEAVMediaImageFile@bnet@@AEAV23@@Z
namespace f4m_1426a72f0 {
// src: PC_PDB_2019 0x1426a72f0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_MediaImageFile_ctor_2(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_MediaImageFile_ctor_2(this, &other); }
};

void std_Wrap_alloc_construct_2(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_1426a72f0

// @f4 0x1426a7310
// ??$construct@VMediaImageFile@bnet@@AEAV12@@?$allocator_traits@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VMediaImageFile@bnet@@@_impl@bnet@@PEAVMediaImageFile@4@AEA
namespace f4m_1426a7320 {
void bnet_MediaImageFile_ctor_2(void* self, void* arg);

class T
{
public:
    T(void* arg, T* target)
    {
        if (target)
            bnet_MediaImageFile_ctor_2(this, arg);
    }
};

// src: PC_PDB_2019 0x1426a7320
void std_allocator_traits_construct_2(void* self, T* dst, void* arg)
{
    new (dst) T(arg, dst);
}
}   // namespace f4m_1426a7320

// @f4 0x1426a7340
// ??$construct@VMediaImageFile@bnet@@V12@@?$_Wrap_alloc@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@bnet@@@std@@QEAAXPEAVMediaImageFile@bnet@@$$QEAV23@@Z
namespace f4m_1426a7350 {
// std_Wrap_alloc_construct_3: placement copy-constructs an object into storage the caller
// provides. The copy constructor is out of line at 0x1426a9840.
struct _FUN_1426a9840
{
    int unk00;

    _FUN_1426a9840(const _FUN_1426a9840& src);
};

void std_Wrap_alloc_construct_3(void* unused, _FUN_1426a9840* dest, const _FUN_1426a9840* src)
{
    new (dest) _FUN_1426a9840(*src);
}
}   // namespace f4m_1426a7350

// @f4 0x1426a7370
// ??$construct@VMediaImageFile@bnet@@V12@@?$allocator_traits@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VMediaImageFile@bnet@@@_impl@bnet@@PEAVMediaImageFile@4@$$QEAV
namespace f4m_1426a7380 {
// src: PC_PDB_2019 0x1426a7380 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_MediaImageFile_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_MediaImageFile_ctor(this, &other); }
};

void std_allocator_traits_construct_3(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_1426a7380

// @f4 0x1426a73a0
// ??$construct@VMediaLink@bnet@@V12@@?$_Wrap_alloc@V?$StdAllocator@VMediaLink@bnet@@@_impl@bnet@@@std@@QEAAXPEAVMediaLink@bnet@@$$QEAV23@@Z
namespace f4m_1426a73b0 {
// std::allocator-style construct: copy-constructs a bnet value in place.
void detail_FixedString_ctor_3(void* self, const void* other); // copy-constructs the base part
void detail_FixedString_ctor_2(void* self, const void* other);  // copy-constructs the member

struct Base_1426b2cd0
{
    char data[0x68];
    Base_1426b2cd0(const Base_1426b2cd0& other) { detail_FixedString_ctor_3(this, &other); }
    ~Base_1426b2cd0();
};

struct Member_1426b2cd0
{
    void* data[2];
    Member_1426b2cd0(const Member_1426b2cd0& other) { detail_FixedString_ctor_2(this, &other); }
    ~Member_1426b2cd0();
};

struct Value_1426b2cd0 : Base_1426b2cd0
{
    int value;
    Member_1426b2cd0 member;
    Value_1426b2cd0(const Value_1426b2cd0& other) : Base_1426b2cd0(other), value(other.value), member(other.member)
    {
    }
};

struct Allocator_1426b2cd0
{
    void std_Wrap_alloc_construct_4(Value_1426b2cd0* p, const Value_1426b2cd0& value);
};

void Allocator_1426b2cd0::std_Wrap_alloc_construct_4(Value_1426b2cd0* p, const Value_1426b2cd0& value)
{
    ::new ((void*)p) Value_1426b2cd0(value);
}
}   // namespace f4m_1426a73b0

// @f4 0x1426a7400
// ??$construct@VMediaLink@bnet@@V12@@?$allocator_traits@V?$StdAllocator@VMediaLink@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VMediaLink@bnet@@@_impl@bnet@@PEAVMediaLink@4@$$QEAV54@@Z
namespace f4m_1426a7410 {
// std::allocator-style construct: copy-constructs a bnet value in place.
void detail_FixedString_ctor_3(void* self, const void* other); // copy-constructs the base part
void detail_FixedString_ctor_2(void* self, const void* other);  // copy-constructs the member

struct Base_1426b2cd0
{
    char data[0x68];
    Base_1426b2cd0(const Base_1426b2cd0& other) { detail_FixedString_ctor_3(this, &other); }
    ~Base_1426b2cd0();
};

struct Member_1426b2cd0
{
    void* data[2];
    Member_1426b2cd0(const Member_1426b2cd0& other) { detail_FixedString_ctor_2(this, &other); }
    ~Member_1426b2cd0();
};

struct Value_1426b2cd0 : Base_1426b2cd0
{
    int value;
    Member_1426b2cd0 member;
    Value_1426b2cd0(const Value_1426b2cd0& other) : Base_1426b2cd0(other), value(other.value), member(other.member)
    {
    }
};

struct Allocator_1426b2cd0
{
    void std_allocator_traits_construct_4(Value_1426b2cd0* p, const Value_1426b2cd0& value);
};

void Allocator_1426b2cd0::std_allocator_traits_construct_4(Value_1426b2cd0* p, const Value_1426b2cd0& value)
{
    ::new ((void*)p) Value_1426b2cd0(value);
}
}   // namespace f4m_1426a7410

// @f4 0x1426a7460
// ??$construct@VPrice@VCCS@bnet@@V123@@?$_Wrap_alloc@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@bnet@@@std@@QEAAXPEAVPrice@VCCS@bnet@@$$QEAV234@@Z
namespace f4m_1426a7470 {
class Elem_FUN_14268f600
{
public:
    Elem_FUN_14268f600(const Elem_FUN_14268f600& other);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char data[0x20];
};

struct Allocator_1426a7470
{
    void std_Wrap_alloc_construct_5(Elem_FUN_14268f600* p, const Elem_FUN_14268f600& v);
};

void Allocator_1426a7470::std_Wrap_alloc_construct_5(Elem_FUN_14268f600* p, const Elem_FUN_14268f600& v)
{
    new (p) Elem_FUN_14268f600(v);
}
}   // namespace f4m_1426a7470

// @f4 0x1426a7490
// ??$construct@VPrice@VCCS@bnet@@V123@@?$allocator_traits@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VPrice@VCCS@bnet@@@_impl@bnet@@PEAVPrice@VCCS@4@$$QEAV564@@Z
namespace f4m_1426a74a0 {
// src: placeholder name std_allocator_traits_construct_5 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void VCCS_Price_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { VCCS_Price_ctor(this, &other); }
};

void std_allocator_traits_construct_5(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426a74a0

// @f4 0x1426a74c0
// ??$construct@VUgcAuthor@bnet@@V12@@?$_Wrap_alloc@V?$StdAllocator@VUgcAuthor@bnet@@@_impl@bnet@@@std@@QEAAXPEAVUgcAuthor@bnet@@$$QEAV23@@Z
namespace f4m_1426a74d0 {
// src: PC_PDB_2019 0x1426a74d0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void detail_FixedString_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { detail_FixedString_ctor(this, &other); }
};

void std_Wrap_alloc_construct_6(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_1426a74d0

// @f4 0x1426a74f0
// ??$construct@VUgcAuthor@bnet@@V12@@?$allocator_traits@V?$StdAllocator@VUgcAuthor@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VUgcAuthor@bnet@@@_impl@bnet@@PEAVUgcAuthor@4@$$QEAV54@@Z
namespace f4m_1426a7500 {
struct ConfigEntry;
ConfigEntry* detail_FixedString_ctor(ConfigEntry* self, ConfigEntry& other);

struct ConfigEntry
{
    ConfigEntry(ConfigEntry&& other) { detail_FixedString_ctor(this, other); }

    void* textFirst;
    void* textLast;
    void* textEnd;
    void* data;
    bool flag;
};

struct ConfigEntryAllocator
{
    void std_allocator_traits_construct_6(ConfigEntry* where, ConfigEntry&& value);
};

void ConfigEntryAllocator::std_allocator_traits_construct_6(ConfigEntry* where, ConfigEntry&& value)
{
    ::new (static_cast<void*>(where)) ConfigEntry(std::move(value));
}
}   // namespace f4m_1426a7500

// @f4 0x1426a7520
// ??$construct@VUgcComment@bnet@@V12@@?$_Wrap_alloc@V?$StdAllocator@VUgcComment@bnet@@@_impl@bnet@@@std@@QEAAXPEAVUgcComment@bnet@@$$QEAV23@@Z
namespace f4m_1426a7530 {
// src: placeholder name std_Wrap_alloc_construct_7 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_UgcComment_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_UgcComment_ctor(this, &other); }
};

void std_Wrap_alloc_construct_7(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426a7530

// @f4 0x1426a7550
// ??$construct@VUgcComment@bnet@@V12@@?$allocator_traits@V?$StdAllocator@VUgcComment@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VUgcComment@bnet@@@_impl@bnet@@PEAVUgcComment@4@$$QEAV54@@Z
namespace f4m_1426a7560 {
// src: placeholder name std_allocator_traits_construct_7 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_UgcComment_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_UgcComment_ctor(this, &other); }
};

void std_allocator_traits_construct_7(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426a7560

// @f4 0x1426a7580
// ??$construct@VUgcContent@bnet@@V12@@?$_Wrap_alloc@V?$StdAllocator@VUgcContent@bnet@@@_impl@bnet@@@std@@QEAAXPEAVUgcContent@bnet@@$$QEAV23@@Z
namespace f4m_1426a7590 {
// src: PC_PDB_2019 0x1426a7590 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_UgcContent_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_UgcContent_ctor(this, &other); }
};

void std_Wrap_alloc_construct_8(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_1426a7590

// @f4 0x1426a75b0
// ??$construct@VUgcContent@bnet@@V12@@?$allocator_traits@V?$StdAllocator@VUgcContent@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VUgcContent@bnet@@@_impl@bnet@@PEAVUgcContent@4@$$QEAV54@@Z
namespace f4m_1426a75c0 {
// src: placeholder name std_allocator_traits_construct_8 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_UgcContent_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_UgcContent_ctor(this, &other); }
};

void std_allocator_traits_construct_8(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426a75c0

// @f4 0x1426a75e0
// ??$construct@VUgcNotification@bnet@@V12@@?$_Wrap_alloc@V?$StdAllocator@VUgcNotification@bnet@@@_impl@bnet@@@std@@QEAAXPEAVUgcNotification@bnet@@$$QEAV23@@Z
namespace f4m_1426a75f0 {
// src: PC_PDB_2019 0x1426a75f0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_UgcNotification_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_UgcNotification_ctor(this, &other); }
};

void std_Wrap_alloc_construct_9(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_1426a75f0

// @f4 0x1426a7610
// ??$construct@VUgcNotification@bnet@@V12@@?$allocator_traits@V?$StdAllocator@VUgcNotification@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VUgcNotification@bnet@@@_impl@bnet@@PEAVUgcNotification@4@$$
namespace f4m_1426a7620 {
// src: placeholder name std_allocator_traits_construct_9 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_UgcNotification_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_UgcNotification_ctor(this, &other); }
};

void std_allocator_traits_construct_9(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426a7620

// @f4 0x1426a7640
// ??$construct@VUgcReleaseNote@bnet@@V12@@?$_Wrap_alloc@V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@bnet@@@std@@QEAAXPEAVUgcReleaseNote@bnet@@$$QEAV23@@Z
namespace f4m_1426a7650 {
// src: placeholder name std_Wrap_alloc_construct_10 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_UgcReleaseNote_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_UgcReleaseNote_ctor(this, &other); }
};

void std_Wrap_alloc_construct_10(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426a7650

// @f4 0x1426a7670
// ??$construct@VUgcReleaseNote@bnet@@V12@@?$allocator_traits@V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@bnet@@PEAVUgcReleaseNote@4@$$QEAV
namespace f4m_1426a7680 {
// src: placeholder name std_allocator_traits_construct_10 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_UgcReleaseNote_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_UgcReleaseNote_ctor(this, &other); }
};

void std_allocator_traits_construct_10(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426a7680

// @f4 0x1426a7920
// ??$insert@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@@std@@@std@@@std@@@?$vector@V?$FixedString@$09$0
namespace f4m_1426a7930 {
struct InsertElement30
{
    char data[0x30];
};

struct InsertIteratorTag
{
};

struct InputInsertIteratorTag : InsertIteratorTag
{
};

struct ForwardInsertIteratorTag : InputInsertIteratorTag
{
};

struct InsertIterator30
{
    InsertElement30* ptr;
    InsertIterator30() {}
    explicit InsertIterator30(InsertElement30* p) : ptr(p) {}
};

inline ForwardInsertIteratorTag IteratorCategory(const InsertIterator30&)
{
    return ForwardInsertIteratorTag();
}

void std_vector_Insert(void* vec, InsertElement30* where, InsertElement30* first, InsertElement30* last, ForwardInsertIteratorTag tag);

struct InsertVector30
{
    InsertElement30* first;
    InsertElement30* last;
    InsertElement30* end;
    InsertIterator30 std_vector_insert(InsertIterator30 where, InsertElement30* rangeFirst, InsertElement30* rangeLast, InsertIterator30 out, unsigned char flag);
};

// src: PC_PDB_2019 1426a7930
InsertIterator30 InsertVector30::std_vector_insert(InsertIterator30 where, InsertElement30* rangeFirst, InsertElement30* rangeLast, InsertIterator30 out, unsigned char flag)
{
    long long offset = where.ptr - this->first;
    std_vector_Insert(this, where.ptr, rangeFirst, rangeLast, IteratorCategory(where));
    out.ptr = this->first + offset;
    return out;
}
}   // namespace f4m_1426a7930

// @f4 0x1426a79a0
// ??$insert@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@@std@@@std@@@std@@@?$vector@V?$FixedString@$0E
namespace f4m_1426a79b0 {
struct BufferedEntry
{
    char* begin;
    char* end;
    char* limit;
    size_t size;
    char inlineStorage[64];
};

class EntryIterator
{
public:
    explicit EntryIterator(BufferedEntry* entry) : entry(entry) {}

    BufferedEntry* entry;
};

struct EntryVector
{
    BufferedEntry* first;
    BufferedEntry* last;
    BufferedEntry* limit;

    void std_vector_Insert_2(EntryIterator where, BufferedEntry* firstEntry, BufferedEntry* lastEntry,
                     std::forward_iterator_tag);
    EntryIterator std_vector_insert_2(EntryIterator where, BufferedEntry* firstEntry, BufferedEntry* lastEntry);
};

EntryIterator EntryVector::std_vector_insert_2(EntryIterator where, BufferedEntry* firstEntry, BufferedEntry* lastEntry)
{
    const size_t index = where.entry - first;
    std_vector_Insert_2(where, firstEntry, lastEntry, std::_Iter_cat(firstEntry));
    return EntryIterator(first + index);
}
}   // namespace f4m_1426a79b0

// @f4 0x1426a7a20
// ??$insert@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@@std@@@std@@@std@@@?$vector@V?$FixedString@$0I
namespace f4m_1426a7a30 {
struct VectorElementA0
{
    char data[0xa0];
};

struct InputIteratorTag
{
};

struct ForwardIteratorTag : InputIteratorTag
{
};

struct BidirectionalIteratorTag : ForwardIteratorTag
{
};

struct RandomAccessIteratorTag : BidirectionalIteratorTag
{
};

struct VectorIteratorA0
{
    VectorElementA0* ptr;
    VectorIteratorA0() {}
    explicit VectorIteratorA0(VectorElementA0* p) : ptr(p) {}
};

inline RandomAccessIteratorTag IteratorCategory_1426a7a30(const VectorIteratorA0&)
{
    return RandomAccessIteratorTag();
}

extern "C" void std_vector_Insert_3(void* vec, VectorElementA0* where, VectorElementA0* first, VectorElementA0* last, ForwardIteratorTag tag);

struct VectorA0
{
    VectorElementA0* first;
    VectorElementA0* last;
    VectorElementA0* end;
    VectorIteratorA0 std_vector_insert_3(VectorIteratorA0 where, VectorElementA0* rangeFirst, VectorElementA0* rangeLast, unsigned char flag);
};

// src: PC_PDB_2019 0x1426a7a30
VectorIteratorA0 VectorA0::std_vector_insert_3(VectorIteratorA0 where, VectorElementA0* rangeFirst, VectorElementA0* rangeLast, unsigned char flag)
{
    long long offset = where.ptr - this->first;
    std_vector_Insert_3(this, where.ptr, rangeFirst, rangeLast, IteratorCategory_1426a7a30(where));
    return VectorIteratorA0(this->first + offset);
}
}   // namespace f4m_1426a7a30

// @f4 0x1426a7aa0
// ??$insert@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VMediaImage@bnet@@@std@@@std@@@std@@@std@@@?$vector@VMediaImage@bnet@@V?$StdAllocator@VMediaImage@bnet@@@_impl@2@@std@@QE
namespace f4m_1426a7ab0 {
// A 1264-byte vector element (layout not needed here).
struct VectorElement4F0
{
    char data[0x4f0];
};

// Iterator category tags, as in the standard library: a random-access tag is passed where a forward tag is expected.
struct InputIteratorTag
{
};

struct ForwardIteratorTag : InputIteratorTag
{
};

struct BidirectionalIteratorTag : ForwardIteratorTag
{
};

struct RandomAccessIteratorTag : BidirectionalIteratorTag
{
};

struct VectorIterator4F0
{
    VectorElement4F0* ptr;
    VectorIterator4F0() {}
    explicit VectorIterator4F0(VectorElement4F0* p) : ptr(p) {}
};

// The iterator category of a vector iterator, as the standard library's _Iter_cat computes it.
inline RandomAccessIteratorTag IteratorCategory(const VectorIterator4F0&)
{
    return RandomAccessIteratorTag();
}

void std_vector_Insert_4(void* vec, VectorElement4F0* where, VectorElement4F0* first, VectorElement4F0* last, ForwardIteratorTag tag);

struct Vector4F0
{
    VectorElement4F0* first;
    VectorElement4F0* last;
    VectorElement4F0* end;

    VectorIterator4F0 InsertRange(VectorIterator4F0 where, VectorElement4F0* rangeFirst, VectorElement4F0* rangeLast);
};

// src: reasoned name (std::vector<T>::insert(where, first, last) for a 1264-byte element): inserts the range and
// returns an iterator to the first inserted element.
VectorIterator4F0 Vector4F0::InsertRange(VectorIterator4F0 where, VectorElement4F0* rangeFirst, VectorElement4F0* rangeLast)
{
    long long offset = where.ptr - first;
    std_vector_Insert_4(this, where.ptr, rangeFirst, rangeLast, IteratorCategory(where));
    return VectorIterator4F0(first + offset);
}
}   // namespace f4m_1426a7ab0

// @f4 0x1426a7b20
// ??$insert@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VMediaImageFile@bnet@@@std@@@std@@@std@@@std@@@?$vector@VMediaImageFile@bnet@@V?$StdAllocator@VMediaImageFile@bnet@@@_imp
namespace f4m_1426a7b30 {
struct VectorElement178
{
    char data[0x178];
};

struct InputIteratorTag
{
};

struct ForwardIteratorTag : InputIteratorTag
{
};

struct BidirectionalIteratorTag : ForwardIteratorTag
{
};

struct RandomAccessIteratorTag : BidirectionalIteratorTag
{
};

struct VectorIterator178
{
    VectorElement178* ptr;
    VectorIterator178() {}
    explicit VectorIterator178(VectorElement178* p) : ptr(p) {}
};

inline RandomAccessIteratorTag IteratorCategory(const VectorIterator178&)
{
    return RandomAccessIteratorTag();
}

extern "C" void std_vector_Insert_5(void* vec, VectorElement178* where, VectorElement178* first, VectorElement178* last, ForwardIteratorTag tag);

struct Vector178
{
    VectorElement178* first;
    VectorElement178* last;
    VectorElement178* end;
    VectorIterator178 std_vector_insert_4(VectorIterator178 where, VectorElement178* rangeFirst, VectorElement178* rangeLast);
};

// src: reasoned name (std::vector<T>::insert(where, first, last) for a 376-byte element): inserts the range and

VectorIterator178 Vector178::std_vector_insert_4(VectorIterator178 where, VectorElement178* rangeFirst, VectorElement178* rangeLast)
{
    long long offset = where.ptr - this->first;
    std_vector_Insert_5(this, where.ptr, rangeFirst, rangeLast, IteratorCategory(where));
    return VectorIterator178(this->first + offset);
}
}   // namespace f4m_1426a7b30

// @f4 0x1426a7ba0
// ??$insert@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VMediaLink@bnet@@@std@@@std@@@std@@@std@@@?$vector@VMediaLink@bnet@@V?$StdAllocator@VMediaLink@bnet@@@_impl@2@@std@@QEAA?
namespace f4m_1426a7bb0 {
struct VectorElement1C0
{
    char data[0x1c0];
};

struct InputIteratorTag
{
};

struct ForwardIteratorTag : InputIteratorTag
{
};

struct BidirectionalIteratorTag : ForwardIteratorTag
{
};

struct RandomAccessIteratorTag : BidirectionalIteratorTag
{
};

struct VectorIterator1C0
{
    VectorElement1C0* ptr;
    VectorIterator1C0() {}
    explicit VectorIterator1C0(VectorElement1C0* p) : ptr(p) {}
};

inline RandomAccessIteratorTag IteratorCategory_1426a7bb0(const VectorIterator1C0&)
{
    return RandomAccessIteratorTag();
}

extern "C" void std_vector_Insert_6(void* vec, VectorElement1C0* where, VectorElement1C0* first, VectorElement1C0* last, ForwardIteratorTag tag);

struct Vector1C0
{
    VectorElement1C0* first;
    VectorElement1C0* last;
    VectorElement1C0* end;
    VectorIterator1C0 std_vector_insert_5(VectorIterator1C0 where, VectorElement1C0* rangeFirst, VectorElement1C0* rangeLast);
};

// src: PC_PDB_2019 1426a7bb0
VectorIterator1C0 Vector1C0::std_vector_insert_5(VectorIterator1C0 where, VectorElement1C0* rangeFirst, VectorElement1C0* rangeLast)
{
    long long offset = where.ptr - this->first;
    std_vector_Insert_6(this, where.ptr, rangeFirst, rangeLast, IteratorCategory_1426a7bb0(where));
    return VectorIterator1C0(this->first + offset);
}
}   // namespace f4m_1426a7bb0

// @f4 0x1426a7c20
// ??$insert@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VPrice@VCCS@bnet@@@std@@@std@@@std@@@std@@@?$vector@VPrice@VCCS@bnet@@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@std@@QE
namespace f4m_1426a7c30 {
struct VectorElement710
{
    char data[0x710];
};

struct InputIteratorTag
{
};

struct ForwardIteratorTag : InputIteratorTag
{
};

struct BidirectionalIteratorTag : ForwardIteratorTag
{
};

struct RandomAccessIteratorTag : BidirectionalIteratorTag
{
};

struct VectorIterator710
{
    VectorElement710* ptr;
    VectorIterator710() {}
    explicit VectorIterator710(VectorElement710* p) : ptr(p) {}
};

static inline RandomAccessIteratorTag IteratorCategory(const VectorIterator710&)
{
    return RandomAccessIteratorTag();
}

extern "C" void std_vector_Insert_7(void* vec, VectorElement710* where, VectorElement710* first, VectorElement710* last, ForwardIteratorTag tag);

struct Vector710
{
    VectorElement710* first;
    VectorElement710* last;
    VectorElement710* end;
    VectorIterator710 std_vector_insert_6(VectorIterator710 where, VectorElement710* rangeFirst, VectorElement710* rangeLast, ForwardIteratorTag tag);
};

// src: PC_PDB_2019 0x1426a7c30
VectorIterator710 Vector710::std_vector_insert_6(VectorIterator710 where, VectorElement710* rangeFirst, VectorElement710* rangeLast, ForwardIteratorTag tag)
{
    long long offset = where.ptr - this->first;
    std_vector_Insert_7(this, where.ptr, rangeFirst, rangeLast, IteratorCategory(where));
    return VectorIterator710(this->first + offset);
}
}   // namespace f4m_1426a7c30

// @f4 0x1426a7ca0
// ??$insert@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VUgcReleaseNote@bnet@@@std@@@std@@@std@@@std@@@?$vector@VUgcReleaseNote@bnet@@V?$StdAllocator@VUgcReleaseNote@bnet@@@_imp
namespace f4m_1426a7cb0 {
struct VectorElement330
{
    char data[0x330];
};

struct InputIteratorTag
{
};

struct ForwardIteratorTag : InputIteratorTag
{
};

struct BidirectionalIteratorTag : ForwardIteratorTag
{
};

struct RandomAccessIteratorTag : BidirectionalIteratorTag
{
};

struct VectorIterator330
{
    VectorElement330* ptr;
    VectorIterator330() {}
    explicit VectorIterator330(VectorElement330* p) : ptr(p) {}
};

inline RandomAccessIteratorTag IteratorCategory(const VectorIterator330&)
{
    return RandomAccessIteratorTag();
}

extern "C" void std_vector_Insert_8(void* vec, VectorElement330* where, VectorElement330* first, VectorElement330* last, ForwardIteratorTag tag);

struct Vector330
{
    VectorElement330* first;
    VectorElement330* last;
    VectorElement330* end;
    VectorIterator330 std_vector_insert_7(VectorIterator330 where, VectorElement330* rangeFirst, VectorElement330* rangeLast, unsigned char flag);
};

// src: PC_PDB_2019 1426a7cb0
VectorIterator330 Vector330::std_vector_insert_7(VectorIterator330 where, VectorElement330* rangeFirst, VectorElement330* rangeLast, unsigned char flag)
{
    long long offset = where.ptr - this->first;
    std_vector_Insert_8(this, where.ptr, rangeFirst, rangeLast, IteratorCategory(where));
    return VectorIterator330(this->first + offset);
}
}   // namespace f4m_1426a7cb0

// @f4 0x1426a7d20
// ??$insert@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@W4Platform@bnet@@@std@@@std@@@std@@@std@@@?$vector@W4Platform@bnet@@V?$StdAllocator@W4Platform@bnet@@@_impl@2@@std@@QEAA?
namespace f4m_1426a7d30 {
struct forward_iterator_tag {
};

struct IntVector;
void std_vector_Insert_9(IntVector* vector, int32_t* where, const int32_t* first, const int32_t* last, forward_iterator_tag tag);

struct IntIterator {
    __forceinline IntIterator(int32_t* ptr) : ptr(ptr) {}

    int32_t* ptr;
};

struct IntVector {
    IntIterator std_vector_insert_8(IntIterator where, const int32_t* first, const int32_t* last);

    int32_t* begin;
    int32_t* end;
    int32_t* capacity;
};

// src: VS2012 <vector> (insert(where, first, last))
IntIterator IntVector::std_vector_insert_8(IntIterator where, const int32_t* first, const int32_t* last) {
    ptrdiff_t offset = where.ptr - begin;
    forward_iterator_tag tag;
    std_vector_Insert_9(this, where.ptr, first, last, tag);
    return IntIterator(begin + offset);
}
}   // namespace f4m_1426a7d30

// @f4 0x1426a80a0
// ??$rotate@PEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@YAPEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@PEAV123@00@Z
namespace f4m_1426a80b0 {
struct Element_1426a80b0 {
    char data[0x30];
};
void std_Rotate_2(Element_1426a80b0* first, Element_1426a80b0* middle, Element_1426a80b0* last, void* a, void* b);

// Rotates [first, last) at middle (std_Rotate_2), returning where first's element ends up.
Element_1426a80b0* std_rotate(Element_1426a80b0* first, Element_1426a80b0* middle, Element_1426a80b0* last)
{
    if (first != middle && middle != last) {
        std_Rotate_2(first, middle, last, 0, 0);
    }
    return first + (last - middle);
}
}   // namespace f4m_1426a80b0

// @f4 0x1426a8110
// ??$rotate@PEAV?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@YAPEAV?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@PEAV123@00@Z
namespace f4m_1426a8120 {
struct Element_1426a8120 {
    char data[0x60];
};
void std_Rotate_4(Element_1426a8120* first, Element_1426a8120* middle, Element_1426a8120* last, void* a, void* b);

// Rotates [first, last) at middle (std_Rotate_4), returning where first's element ends up.
Element_1426a8120* std_rotate_2(Element_1426a8120* first, Element_1426a8120* middle, Element_1426a8120* last)
{
    if (first != middle && middle != last) {
        std_Rotate_4(first, middle, last, 0, 0);
    }
    return first + (last - middle);
}
}   // namespace f4m_1426a8120

// @f4 0x1426a8180
// ??$rotate@PEAV?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@YAPEAV?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@PEAV123@00@Z
namespace f4m_1426a8190 {
// One 0xa0-byte element of the container.  src: reasoned name
struct Element {
    char pad00[0xa0];
};

void std_Rotate_6(Element* begin, Element* position, Element* end, uint32_t flags, void* extra);

// Destroys the elements between two positions and returns the matching iterator.  src: reasoned name
Element* std_rotate_3(Element* begin, Element* position, Element* end)
{
    if (begin != position && position != end)
        std_Rotate_6(begin, position, end, 0, NULL);

    return begin + (end - position);
}
}   // namespace f4m_1426a8190

// @f4 0x1426a81f0
// ??$rotate@PEAVMediaImage@bnet@@@std@@YAPEAVMediaImage@bnet@@PEAV12@00@Z
namespace f4m_1426a8200 {
struct Element_1426a8200 {
    char data[0x4f0];
};
void std_Rotate_8(Element_1426a8200* first, Element_1426a8200* middle, Element_1426a8200* last, void* a, void* b);

// Rotates [first, last) at middle (std_Rotate_8), returning where first's element ends up.
Element_1426a8200* std_rotate_4(Element_1426a8200* first, Element_1426a8200* middle, Element_1426a8200* last)
{
    if (first != middle && middle != last) {
        std_Rotate_8(first, middle, last, 0, 0);
    }
    return first + (last - middle);
}
}   // namespace f4m_1426a8200

// @f4 0x1426a8260
// ??$rotate@PEAVMediaImageFile@bnet@@@std@@YAPEAVMediaImageFile@bnet@@PEAV12@00@Z
namespace f4m_1426a8270 {
struct Element_1426a8270 {
    char data[0x178];
};
void std_Rotate_10(Element_1426a8270* first, Element_1426a8270* middle, Element_1426a8270* last, void* a, void* b);

// Rotates [first, last) at middle (std_Rotate_10), returning where first's element ends up.
Element_1426a8270* std_rotate_5(Element_1426a8270* first, Element_1426a8270* middle, Element_1426a8270* last)
{
    if (first != middle && middle != last) {
        std_Rotate_10(first, middle, last, 0, 0);
    }
    return first + (last - middle);
}
}   // namespace f4m_1426a8270

// @f4 0x1426a82d0
// ??$rotate@PEAVMediaLink@bnet@@@std@@YAPEAVMediaLink@bnet@@PEAV12@00@Z
namespace f4m_1426a82e0 {
namespace bnet
{
struct MediaLink
{
    char data[448];
};
}

void std_Rotate_12(bnet::MediaLink* first, bnet::MediaLink* middle, bnet::MediaLink* last,
                   void* differenceTag, void* valueTag);

// std::rotate over a range of media links.  // src: PDB 1.10.155
bnet::MediaLink* std_rotate_6(bnet::MediaLink* first, bnet::MediaLink* middle, bnet::MediaLink* last)
{
    if (first != middle && middle != last)
        std_Rotate_12(first, middle, last, nullptr, nullptr);
    return first + (last - middle);
}
}   // namespace f4m_1426a82e0

// @f4 0x1426a8340
// ??$rotate@PEAVPrice@VCCS@bnet@@@std@@YAPEAVPrice@VCCS@bnet@@PEAV123@00@Z
namespace f4m_1426a8350 {
struct Element_1426a8350 {
    char data[0x710];
};
void std_Rotate_14(Element_1426a8350* first, Element_1426a8350* middle, Element_1426a8350* last, void* a, void* b);

// Rotates [first, last) at middle (std_Rotate_14), returning where first's element ends up.
Element_1426a8350* std_rotate_7(Element_1426a8350* first, Element_1426a8350* middle, Element_1426a8350* last)
{
    if (first != middle && middle != last) {
        std_Rotate_14(first, middle, last, 0, 0);
    }
    return first + (last - middle);
}
}   // namespace f4m_1426a8350

// @f4 0x1426a83b0
// ??$rotate@PEAVUgcReleaseNote@bnet@@@std@@YAPEAVUgcReleaseNote@bnet@@PEAV12@00@Z
namespace f4m_1426a83c0 {
// src: reasoned name (VS2012 <algorithm> std::rotate shape, instantiated for a 0x330-byte element type):
// rotates [first, last) so mid becomes the first element, through the random-access _Rotate helper, and returns
// where the old first element ended up.

struct Element330
{
    char data[0x330];
};

void std_Rotate_16(Element330* first, Element330* mid, Element330* last, ptrdiff_t* distanceTag, Element330* valueTag);

Element330* RotateElements330(Element330* first, Element330* mid, Element330* last)
{
    if (first != mid && mid != last)
        std_Rotate_16(first, mid, last, (ptrdiff_t*)0, (Element330*)0);
    first += last - mid;
    return first;
}
}   // namespace f4m_1426a83c0

// @f4 0x1426a8420
// ??$str@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBA?AV?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@XZ
namespace f4m_1426a8430 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<64, 1, 1, StdAllocator<char>>, named after its destructor.
class impl_FixedString_dtor
{
public:
    impl_FixedString_dtor() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~impl_FixedString_dtor();

    TextStorage storage;
    uint64_t length;
    char local[64];
};
typedef impl_FixedString_dtor FixedString64;

namespace bnet
{
class JsonSubString
{
public:
    void bnet_JsonSubString_CopyTo_8(FixedString64& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426a8430
template <>
FixedString64 bnet::JsonSubString::str<FixedString64>() const
{
    FixedString64 result;
    bnet_JsonSubString_CopyTo_8(result);
    return result;
}
}   // namespace f4m_1426a8430

// @f4 0x1426a8c10
// ??0?$FixedString@$0BA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_1426a8c20 {
// src: PC_PDB_2019 0x1426a8c20
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1426a8c20 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1426a8c20();
};

void detail_FixedString_Append_9(void* apThis);

FixedVectorImpl2_1426a8c20::FixedVectorImpl2_1426a8c20()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append_9(this);
}
}   // namespace f4m_1426a8c20

// @f4 0x1426a8c50
// ??0?$FixedString@$0BCM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_1426a8c60 {
void detail_FixedString_ctor_2(void* apThis);

void* impl_FixedString_ctor(void* apThis)
{
	detail_FixedString_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_1426a8c60

// @f4 0x1426a8c70
// ??0?$FixedString@$0BE@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_1426a8c80 {
void detail_FixedString_ctor_4(void* apThis);

void* impl_FixedString_ctor_2(void* apThis)
{
	detail_FixedString_ctor_4(apThis);
	return apThis;
}
}   // namespace f4m_1426a8c80

// @f4 0x1426a8c90
// ??0?$FixedString@$0CAA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_1426a8ca0 {
void detail_FixedString_ctor_5(void* apThis);

void* impl_FixedString_ctor_3(void* apThis)
{
	detail_FixedString_ctor_5(apThis);
	return apThis;
}
}   // namespace f4m_1426a8ca0

// @f4 0x1426a8cb0
// ??0?$FixedString@$0CAA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_1426a8cc0 {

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

template FixedString<512, 1, 0, StdAllocator<char>>::FixedString(const FixedString<512, 1, 0, StdAllocator<char>>&);
}  // namespace _impl
}  // namespace bnet

}   // namespace f4m_1426a8cc0

// @f4 0x1426a8d10
// ??0?$FixedString@$0CB@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_1426a8d20 {
void detail_FixedString_ctor_6(void* apThis);

void* impl_FixedString_ctor_4(void* apThis)
{
	detail_FixedString_ctor_6(apThis);
	return apThis;
}
}   // namespace f4m_1426a8d20

// @f4 0x1426a8d30
// ??0?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_1426a8d40 {
void detail_FixedString_ctor(void* apThis);

void* impl_FixedString_ctor_5(void* apThis)
{
	detail_FixedString_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1426a8d40

// @f4 0x1426a8d50
// ??0?$FixedString@$0EG@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_1426a8d60 {
void detail_FixedString_ctor_3(void* apThis);

void* impl_FixedString_ctor_6(void* apThis)
{
	detail_FixedString_ctor_3(apThis);
	return apThis;
}
}   // namespace f4m_1426a8d60

// @f4 0x1426a8d70
// ??0?$FixedString@$0O@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_1426a8d80 {
void detail_FixedString_ctor_7(void* apThis);

void* impl_FixedString_ctor_7(void* apThis)
{
	detail_FixedString_ctor_7(apThis);
	return apThis;
}
}   // namespace f4m_1426a8d80

// @f4 0x1426a8db0
// ??0?$FixedString@D$0BA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_1426a8dc0 {
// src: PC_PDB_2019 0x1426a8dc0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1426a8dc0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1426a8dc0();
};

void detail_FixedString_Append_9(void* apThis);

FixedVectorImpl2_1426a8dc0::FixedVectorImpl2_1426a8dc0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append_9(this);
}
}   // namespace f4m_1426a8dc0

// @f4 0x1426a8df0
// ??0?$FixedString@D$0BCM@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@$$QEAV0123@@Z
namespace f4m_1426a8e00 {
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

void detail_FixedString_Append_10(void* self, const char* s, size_t n);

struct FixedString_1426a8e00 {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString_1426a8e00(FixedString_1426a8e00&& other);
};

FixedString_1426a8e00::FixedString_1426a8e00(FixedString_1426a8e00&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        detail_FixedString_Append_10(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_1426a8e00

// @f4 0x1426a8e80
// ??0?$FixedString@D$0BE@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@$$QEAV0123@@Z
namespace f4m_1426a8e90 {
// src: reasoned (Bethesda.net string template bnet::_impl::FixedString<20,...>, named in the RTTI of its siblings):
// move constructor. A string longer than the 19-character inline buffer lives in the vector and is moved over;
// a short one is copied out of the inline buffer. The source is left empty.

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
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
        void deallocate(T* p, size_t count);
    };

    template <class T, class U>
    bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
    template <class T, class U>
    bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

    template <unsigned int N, bool B1, bool B2, class Alloc>
    class FixedString;
}
}

typedef bnet::_impl::FixedString<20, true, true, bnet::_impl::StdAllocator<char> > FixedString20;

// Assigns count characters to the string (unbound member of the template).
void detail_FixedString_Append_2(FixedString20* self, const char* str, size_t count);

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::FixedString<N, ..., Alloc>, reduced)
    template <unsigned int N, bool B1, bool B2, class Alloc>
    class FixedString
    {
    public:
        FixedString(FixedString&& other);

        std::vector<char, Alloc> m_heap;    // 00 used once the text no longer fits the inline buffer
        size_t m_length;                    // 18
        char m_local[N];                    // 20
    };

    template <>
    FixedString<20, true, true, StdAllocator<char> >::FixedString(FixedString&& other)
        : m_length(0)
    {
        m_local[0] = 0;
        m_heap.clear();
        if (other.m_heap.capacity() != 0)
        {
            m_heap = std::move(other.m_heap);
            m_length = other.m_length;
        }
        else
        {
            detail_FixedString_Append_2(this, other.m_local, other.m_length);
        }
        other.m_length = 0;
        other.m_local[0] = 0;
        other.m_heap.clear();
    }
}
}
}   // namespace f4m_1426a8e90

// @f4 0x1426a8f10
// ??0?$FixedString@D$0CAA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@$$QEAV0123@@Z
namespace f4m_1426a8f20 {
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

struct DynFixedString_1425947f0 { void Append(const char* s, size_t n); };

struct FixedString_1426a8f20 {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString_1426a8f20(FixedString_1426a8f20&& other);
};

FixedString_1426a8f20::FixedString_1426a8f20(FixedString_1426a8f20&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        reinterpret_cast<DynFixedString_1425947f0*>(this)->Append(other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_1426a8f20

// @f4 0x1426a8fa0
// ??0?$FixedString@D$0CAA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_1426a8fb0 {
// Copy constructor of a bnet dynamic string (unnamed in the symbol map): clears, then appends the source text.
class DynFixedString_1425947f0
{
public:
    DynFixedString_1425947f0(const DynFixedString_1425947f0& other);
    const char* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
    void Append(const char* text, unsigned __int64 length);
    std::vector<char> m_heap;
    volatile unsigned __int64 m_length;
    char m_inline[16];
};

DynFixedString_1425947f0::DynFixedString_1425947f0(const DynFixedString_1425947f0& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    Append(other.c_str(), length);
}
}   // namespace f4m_1426a8fb0

// @f4 0x1426a9000
// ??0?$FixedString@D$0CB@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@$$QEAV0123@@Z
namespace f4m_1426a9010 {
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

void detail_FixedString_Append_4(void* self, const char* s, size_t n);

struct FixedString_1426a9010 {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString_1426a9010(FixedString_1426a9010&& other);
};

FixedString_1426a9010::FixedString_1426a9010(FixedString_1426a9010&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        detail_FixedString_Append_4(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_1426a9010

// @f4 0x1426a9090
// ??0?$FixedString@D$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@$$QEAV0123@@Z
namespace f4m_1426a90a0 {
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

void detail_FixedString_Append_11(void* self, const char* s, size_t n);

struct FixedString_1426a90a0 {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString_1426a90a0(FixedString_1426a90a0&& other);
};

FixedString_1426a90a0::FixedString_1426a90a0(FixedString_1426a90a0&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        detail_FixedString_Append_11(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_1426a90a0

// @f4 0x1426a9120
// ??0?$FixedString@D$0EG@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@$$QEAV0123@@Z
namespace f4m_1426a9130 {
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

void detail_FixedString_Append_12(void* self, const char* s, size_t n);

struct FixedString_1426a9130 {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString_1426a9130(FixedString_1426a9130&& other);
};

FixedString_1426a9130::FixedString_1426a9130(FixedString_1426a9130&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        detail_FixedString_Append_12(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_1426a9130

// @f4 0x1426a91b0
// ??0?$FixedString@D$0O@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@$$QEAV0123@@Z
namespace f4m_1426a91c0 {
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

void detail_FixedString_Append_7(void* self, const char* s, size_t n);

struct FixedString_1426a91c0 {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString_1426a91c0(FixedString_1426a91c0&& other);
};

FixedString_1426a91c0::FixedString_1426a91c0(FixedString_1426a91c0&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        detail_FixedString_Append_7(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_1426a91c0

// @f4 0x1426a92e0
// ??0?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bnet@@QEAA@$$Q
namespace f4m_1426a92f0 {
// src: PC_PDB_2019 0x1426a92f0
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1426a92f0 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1426a92f0(void* apFirst, void* apLast);
};

void impl_FixedVector_op_assign_3(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1426a92f0::FixedVectorImpl_1426a92f0(void* apFirst, void* apLast)
{
	m_p3 = 0;
	impl_FixedVector_op_assign_3(this, apFirst, apLast);
}
}   // namespace f4m_1426a92f0

// @f4 0x1426a9320
// ??0?$FixedVector@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0CI@$00V?$StdAllocator@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bnet@@QEAA
namespace f4m_1426a9330 {
// src: PC_PDB_2019 0x1426a9330
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1426a9330 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1426a9330(void* apFirst, void* apLast);
};

void impl_FixedVector_op_assign_4(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1426a9330::FixedVectorImpl_1426a9330(void* apFirst, void* apLast)
{
	m_p3 = 0;
	impl_FixedVector_op_assign_4(this, apFirst, apLast);
}
}   // namespace f4m_1426a9330

// @f4 0x1426a9360
// ??0?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bnet@@QEAA
namespace f4m_1426a9370 {
// src: PC_PDB_2019 0x1426a9370
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1426a9370 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1426a9370(void* apFirst, void* apLast);
};

void impl_FixedVector_op_assign_5(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1426a9370::FixedVectorImpl_1426a9370(void* apFirst, void* apLast)
{
	m_p3 = 0;
	impl_FixedVector_op_assign_5(this, apFirst, apLast);
}
}   // namespace f4m_1426a9370

// @f4 0x1426a93c0
// ??0?$FixedVector@VMediaImage@bnet@@$09$00V?$StdAllocator@VMediaImage@bnet@@@_impl@2@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_1426a93d0 {
// src: PC_PDB_2019 0x1426a93d0
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1426a93d0 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1426a93d0(void* apFirst, void* apLast);
};

void impl_FixedVector_op_assign_6(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1426a93d0::FixedVectorImpl_1426a93d0(void* apFirst, void* apLast)
{
	m_p3 = 0;
	impl_FixedVector_op_assign_6(this, apFirst, apLast);
}
}   // namespace f4m_1426a93d0

// @f4 0x1426a9400
// ??0?$FixedVector@VMediaImageFile@bnet@@$02$00V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_1426a9410 {
// src: PC_PDB_2019 0x1426a9410
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1426a9410 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1426a9410(void* apFirst, void* apLast);
};

void impl_FixedVector_op_assign(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1426a9410::FixedVectorImpl_1426a9410(void* apFirst, void* apLast)
{
	m_p3 = 0;
	impl_FixedVector_op_assign(this, apFirst, apLast);
}
}   // namespace f4m_1426a9410

// @f4 0x1426a9440
// ??0?$FixedVector@VMediaLink@bnet@@$09$00V?$StdAllocator@VMediaLink@bnet@@@_impl@2@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_1426a9450 {
// src: PC_PDB_2019 0x1426a9450
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1426a9450 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1426a9450(void* apFirst, void* apLast);
};

void impl_FixedVector_op_assign_7(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1426a9450::FixedVectorImpl_1426a9450(void* apFirst, void* apLast)
{
	m_p3 = 0;
	impl_FixedVector_op_assign_7(this, apFirst, apLast);
}
}   // namespace f4m_1426a9450

// @f4 0x1426a9480
// ??0?$FixedVector@VPrice@VCCS@bnet@@$07$00V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_1426a9490 {
// src: PC_PDB_2019 0x1426a9490
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1426a9490 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1426a9490(void* apFirst, void* apLast);
};

void impl_FixedVector_op_assign_8(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1426a9490::FixedVectorImpl_1426a9490(void* apFirst, void* apLast)
{
	m_p3 = 0;
	impl_FixedVector_op_assign_8(this, apFirst, apLast);
}
}   // namespace f4m_1426a9490

// @f4 0x1426a94c0
// ??0?$FixedVector@VUgcReleaseNote@bnet@@$09$00V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@2@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_1426a94d0 {
// src: PC_PDB_2019 0x1426a94d0
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1426a94d0 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1426a94d0(void* apFirst, void* apLast);
};

void impl_FixedVector_op_assign_9(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1426a94d0::FixedVectorImpl_1426a94d0(void* apFirst, void* apLast)
{
	m_p3 = 0;
	impl_FixedVector_op_assign_9(this, apFirst, apLast);
}
}   // namespace f4m_1426a94d0

// @f4 0x1426a9500
// ??0?$FixedVector@W4Platform@bnet@@$09$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_1426a9510 {
// src: PC_PDB_2019 0x1426a9510
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1426a9510 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1426a9510(void* apFirst, void* apLast);
};

void impl_FixedVector_op_assign_10(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1426a9510::FixedVectorImpl_1426a9510(void* apFirst, void* apLast)
{
	m_p3 = 0;
	impl_FixedVector_op_assign_10(this, apFirst, apLast);
}
}   // namespace f4m_1426a9510

// @f4 0x1426a97a0
// ??0JsonSubString@bnet@@QEAA@PEBD@Z
namespace f4m_1426a97b0 {
extern "C" {
    void* impl_StringUtil_CodePointLength(void* param);
}

struct TargetObject {
    void* member_0;
    void* member_8;
};

TargetObject* bnet_JsonSubString_ctor(TargetObject* self, void* value) {
    self->member_0 = value;
    self->member_8 = impl_StringUtil_CodePointLength(value);
    return self;
}
}   // namespace f4m_1426a97b0

// @f4 0x1426a97d0
// ??0MediaImage@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_1426a97e0 {
void detail_FixedString_ctor_3(void* object, void* source);
void impl_FixedVector_op_assign(void* object, const void* source);

class FixedString_1426a9130
{
public:
    FixedString_1426a9130(FixedString_1426a9130&& source)
    {
        detail_FixedString_ctor_3(this, &source);
    }
    ~FixedString_1426a9130();

private:
    uint8_t data[0x68];
};

struct NestedBase_1426a97e0
{
    NestedBase_1426a97e0()
    {
        value00 = 0;
        value08 = 0;
        value10 = 0;
    }
    ~NestedBase_1426a97e0();

    uint64_t value00;
    uint64_t value08;
    uint64_t value10;
};

struct Nested_1426a97e0 : NestedBase_1426a97e0
{
    Nested_1426a97e0(const Nested_1426a97e0& source) : value18(0)
    {
        impl_FixedVector_op_assign(this, &source);
    }
    uint64_t value18;
};

struct Object_1426a97e0
{
    Object_1426a97e0(Object_1426a97e0&& source);

    FixedString_1426a9130 fixed;
    Nested_1426a97e0 nested;
};

// src: reasoned name, move constructor of an object containing FixedString and a 0x20-byte member
Object_1426a97e0::Object_1426a97e0(Object_1426a97e0&& source)
    : fixed(static_cast<FixedString_1426a9130&&>(source.fixed))
    , nested(source.nested)
{
}
}   // namespace f4m_1426a97e0

// @f4 0x1426a9830
// ??0MediaImageFile@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_1426a9840 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x150];
	unsigned int u150;
	char pad154[0x4];
	unsigned __int64 u158;
	unsigned int u160;
	char pad164[0x4];
	unsigned __int64 u168;
	unsigned __int64 u170;
};

struct Object
{
	char pad00[0x150];
	unsigned int u150;
	char pad154[0x4];
	unsigned __int64 u158;
	unsigned int u160;
	char pad164[0x4];
	unsigned __int64 u168;
	unsigned __int64 u170;
};

void detail_FixedString_ctor_2();

Object* bnet_MediaImageFile_ctor(Object* apThis, Arg1* apArg1)
{
	detail_FixedString_ctor_2();
	apThis->u150 = apArg1->u150;
	apThis->u158 = apArg1->u158;
	apThis->u160 = apArg1->u160;
	apThis->u168 = apArg1->u168;
	apThis->u170 = apArg1->u170;
	return apThis;
}
}   // namespace f4m_1426a9840

// @f4 0x1426a98a0
// ??0MediaImageFile@bnet@@QEAA@AEBV01@@Z
namespace f4m_1426a98b0 {
void detail_FixedString_Append_10(void* self, const char* str, size_t len);

namespace bnet {

struct CharVec {
    char* first;
    char* last;
    char* end;

    CharVec() : first(0), last(0), end(0) {}
    ~CharVec();
    void clear() { last = first; }
};

struct FixedString300 {
    CharVec vec;
    size_t length;
    char buffer[300];

    FixedString300(const FixedString300& other)
        : vec(), length(0) {
        buffer[0] = 0;
        vec.clear();
        const char* src = (other.vec.end == other.vec.first) ? other.buffer : other.vec.first;
        detail_FixedString_Append_10(this, src, other.length);
    }
};

struct FixedStringEntry {
    FixedString300 str;
    uint32_t field150;
    uint64_t field158;
    uint32_t field160;
    uint64_t field168;
    uint64_t field170;

    // src: reasoned name 0x1426a98b0
    FixedStringEntry(const FixedStringEntry& other);
};

FixedStringEntry::FixedStringEntry(const FixedStringEntry& other)
    : str(other.str)
    , field150(other.field150)
    , field158(other.field158)
    , field160(other.field160)
    , field168(other.field168)
    , field170(other.field170) {}

}
}   // namespace f4m_1426a98b0

// @f4 0x1426a9950
// ??0MediaLink@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_1426a9960 {
// An entry's move constructor: two strings moved through their base move constructors, the value copied.
// src: reasoned names (Entry_1426a9960, Moved_1426a9960); the string move constructors are from the shared map.
struct FixedString_1426a9130 { __int64 data[0x68 / 8]; FixedString_1426a9130(FixedString_1426a9130&& other); ~FixedString_1426a9130(); };
struct FixedString_1426a8e00 { __int64 text; FixedString_1426a8e00(FixedString_1426a8e00&& other); ~FixedString_1426a8e00(); };
// A string type that moves through its base's move constructor.
template <class Base> struct Moved_1426a9960 : Base {
  Moved_1426a9960(Moved_1426a9960&& other) : Base(static_cast<Base&&>(other)) {} };
template <class T> inline T&& move_1426a9960(T& v) { return static_cast<T&&>(v); }
struct Entry_1426a9960 {
  Moved_1426a9960<FixedString_1426a9130> name;
  int value;
  Moved_1426a9960<FixedString_1426a8e00> text;
  Entry_1426a9960(Entry_1426a9960&& other);
};
Entry_1426a9960::Entry_1426a9960(Entry_1426a9960&& other)
  : name(move_1426a9960(other.name)), value(other.value), text(move_1426a9960(other.text))
{
}
}   // namespace f4m_1426a9960

// @f4 0x1426a99a0
// ??0Price@VCCS@bnet@@QEAA@XZ
namespace f4m_1426a99b0 {
// The large object being cleared.  src: reasoned name
struct LargeObject
{
    uint32_t m_uField00;    // 0x000
    uint8_t m_auGap04[4];
    void* m_pField08;       // 0x008
    void* m_pField10;       // 0x010
    uint8_t m_bField18;     // 0x018
    uint8_t m_auGap19[7];
    void* m_pField20;       // 0x020
    void* m_pField28;       // 0x028
    void* m_pField30;       // 0x030
    void* m_pField38;       // 0x038
    uint8_t m_bField40;     // 0x040
    uint8_t m_auGap41[0xc7];
    void* m_pField108;      // 0x108
    void* m_pField110;      // 0x110
    void* m_pField118;      // 0x118
    void* m_pField120;      // 0x120
    void* m_pField128;      // 0x128
    void* m_pField130;      // 0x130
    uint8_t m_auGap138[0x5d0];
    volatile uint8_t m_bField708;  // 0x708
};

// src: reasoned name — clears every member of the object.
LargeObject* VCCS_Price_ctor_2(LargeObject* self)
{
    self->m_uField00 = 0;
    self->m_pField08 = NULL;
    self->m_pField10 = NULL;
    self->m_bField18 = 0;
    void** pair = &self->m_pField20;
    pair[0] = NULL;
    pair[1] = NULL;
    self->m_pField30 = NULL;
    self->m_pField38 = NULL;
    self->m_bField40 = 0;
    void* const& head = self->m_pField20;
    void*& tail = self->m_pField28;
    tail = head;
    self->m_pField108 = NULL;
    self->m_pField110 = NULL;
    self->m_pField118 = NULL;
    self->m_pField120 = NULL;
    self->m_pField128 = NULL;
    self->m_pField130 = NULL;
    self->m_bField708 = 0;
    return self;
}
}   // namespace f4m_1426a99b0

// @f4 0x1426a9a00
// ??0UgcAuthor@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_1426a9a10 {
void detail_FixedString_ctor(void* apThis);

void* bnet_UgcAuthor_ctor(void* apThis)
{
	detail_FixedString_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1426a9a10

// @f4 0x1426a9a40
// ??0UgcComment@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_1426a9a50 {
namespace bnet
{
namespace _impl
{
template <class Char>
class StdAllocator;

// src: reasoned name for fixed strings' inline storage and bookkeeping
template <class Char, size_t Capacity>
struct FixedStringStorage
{
    Char* data;
    size_t length;
    size_t capacity;
    size_t allocationSize;
    Char buffer[Capacity];
};

namespace _detail
{
// src: registered move constructor names
template <class Char, size_t Capacity, bool Overflow, bool Terminated, class Allocator>
class FixedString
{
public:
    FixedString(FixedString&& source);
    ~FixedString();

private:
    FixedStringStorage<Char, Capacity> storage;
};
}

}
}

// src: registered move constructor name
struct FixedString_1426a8f20
{
    FixedString_1426a8f20(FixedString_1426a8f20&& source);
    ~FixedString_1426a8f20();

    bnet::_impl::FixedStringStorage<char, 512> storage;
};

// src: registered move constructor name
struct FixedString_1426a9010
{
    FixedString_1426a9010(FixedString_1426a9010&& source);
    ~FixedString_1426a9010();

    bnet::_impl::FixedStringStorage<char, 40> storage;
};

namespace bnet
{
namespace _impl
{
// src: reasoned name for the implementation used by each fixed string
template <size_t Capacity, bool Overflow, bool Terminated, class Allocator>
struct FixedStringImplementation
{
    typedef _detail::FixedString<char, Capacity, Overflow, Terminated, Allocator> Type;
};

template <>
struct FixedStringImplementation<512, true, true, StdAllocator<char>>
{
    typedef FixedString_1426a8f20 Type;
};

template <>
struct FixedStringImplementation<40, true, true, StdAllocator<char>>
{
    typedef FixedString_1426a9010 Type;
};

// src: registered names for the fixed string wrapper
template <size_t Capacity, bool Overflow, bool Terminated, class Allocator>
class FixedString : public FixedStringImplementation<Capacity, Overflow, Terminated, Allocator>::Type
{
    typedef typename FixedStringImplementation<Capacity, Overflow, Terminated, Allocator>::Type Base;

public:
    FixedString(FixedString&& source) : Base(std::move(source))
    {
    }
};
}

// src: reasoned name for a record of embedded fixed strings
class StringRecord
{
public:
    StringRecord(StringRecord&& source);

private:
    _impl::FixedString<64, true, true, _impl::StdAllocator<char>> primaryText;
    _impl::FixedString<10, true, true, _impl::StdAllocator<char>> shortText;
    _impl::FixedString<32, true, true, _impl::StdAllocator<char>> secondaryText;
    _impl::FixedString<512, true, true, _impl::StdAllocator<char>> longText;
    _impl::FixedString<256, true, true, _impl::StdAllocator<char>> extendedText;
    _impl::FixedString<40, true, true, _impl::StdAllocator<char>> firstIdentifier;
    _impl::FixedString<40, true, true, _impl::StdAllocator<char>> secondIdentifier;
};

// src: reasoned name for the memberwise move constructor
StringRecord::StringRecord(StringRecord&& source)
    : primaryText(std::move(source.primaryText)),
      shortText(std::move(source.shortText)),
      secondaryText(std::move(source.secondaryText)),
      longText(std::move(source.longText)),
      extendedText(std::move(source.extendedText)),
      firstIdentifier(std::move(source.firstIdentifier)),
      secondIdentifier(std::move(source.secondIdentifier))
{
}
}
}   // namespace f4m_1426a9a50

// @f4 0x1426a9af0
// ??0UgcComment@bnet@@QEAA@XZ
namespace f4m_1426a9b00 {
// src: reasoned
struct RangeBuf {
    volatile uint64_t pBegin, pCur; uint64_t pEnd, pCap;
    volatile uint8_t bFlag;
    void Init() { pBegin = 0; pCur = 0; pEnd = 0; pCap = 0; bFlag = 0; pCur = pBegin; }
};
struct Holder {
    RangeBuf b0;
    char pad1[0x38];
    RangeBuf b1;
    char pad2[0x8];
    RangeBuf b2;
    char pad3[0x18];
    RangeBuf b3;
    char pad4[0x1f8];
    RangeBuf b4;
    char pad5[0xf8];
    RangeBuf b5;
    char pad6[0x20];
    RangeBuf b6;
};

Holder* bnet_UgcComment_ctor_2(Holder* self) {
    self->b0.Init();
    self->b1.Init();
    self->b2.Init();
    self->b3.Init();
    self->b4.Init();
    self->b5.Init();
    self->b6.Init();
    return self;
}
}   // namespace f4m_1426a9b00

// @f4 0x1426a9c20
// ??0UgcContent@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_1426a9c30 {
extern "C" void detail_FixedString_ctor_8(void*, void*) throw(...);
extern "C" void detail_FixedString_ctor_9(void*, void*) throw(...);
extern "C" void detail_FixedString_ctor_5(void*, void*) throw(...);
extern "C" void detail_FixedString_ctor_6(void*, void*) throw(...);
extern "C" void impl_FixedVector_op_assign_4(void*, void*) throw(...);
extern "C" void impl_FixedVector_op_assign_3(void*, void*) throw(...);
extern "C" void impl_FixedVector_op_assign_5(void*, void*) throw(...);
extern "C" void impl_FixedVector_op_assign_10(void*, void*) throw(...);
extern "C" void detail_FixedString_ctor(void*, void*) throw(...);
extern "C" void detail_FixedString_ctor_10(void*, void*) throw(...);
extern "C" void detail_FixedString_ctor_11(void*, void*) throw(...);
extern "C" void impl_FixedVector_op_assign_6(void*, void*) throw(...);
extern "C" void impl_FixedVector_op_assign_7(void*, void*) throw(...);
extern "C" void impl_FixedVector_op_assign_9(void*, void*) throw(...);
extern "C" void impl_FixedVector_op_assign_8(void*, void*) throw(...);
extern "C" void detail_FixedString_Append_5(void*, const char*, unsigned __int64) throw(...);

namespace bnet
{
    enum Platform : int
    {
        PlatformUnknown
    };

    struct MediaImageFile
    {
        unsigned char storage[376];
    };

    struct MediaImage;
    struct MediaLink;
    struct UgcReleaseNote;

    namespace VCCS
    {
        struct AssociatedMedia
        {
            unsigned char storage[1272];
        };

        struct Price;
    }

    namespace _impl
    {
        template <class T>
        struct StdAllocator
        {
        };

        namespace _detail
        {
            template <int Size, int Flag1, int Flag2>
            struct FixedStringMove;

            template <>
            struct FixedStringMove<10, 1, 1>
            {
                static void Apply(void* destination, void* source)
                {
                    detail_FixedString_ctor_8(destination, source);
                }
            };

            template <>
            struct FixedStringMove<128, 1, 1>
            {
                static void Apply(void* destination, void* source)
                {
                    detail_FixedString_ctor_9(destination, source);
                }
            };

            template <>
            struct FixedStringMove<512, 1, 0>
            {
                static void Apply(void* destination, void* source)
                {
                    detail_FixedString_ctor_5(destination, source);
                }
            };

            template <>
            struct FixedStringMove<33, 1, 1>
            {
                static void Apply(void* destination, void* source)
                {
                    detail_FixedString_ctor_6(destination, source);
                }
            };

            template <>
            struct FixedStringMove<40, 1, 1>
            {
                static void Apply(void* destination, void* source)
                {
                    detail_FixedString_ctor(destination, source);
                }
            };

            template <>
            struct FixedStringMove<64, 1, 1>
            {
                static void Apply(void* destination, void* source)
                {
                    detail_FixedString_ctor_10(destination, source);
                }
            };

            template <>
            struct FixedStringMove<256, 1, 1>
            {
                static void Apply(void* destination, void* source)
                {
                    detail_FixedString_ctor_11(destination, source);
                }
            };

            template <class Character, int Size, int Flag1, int Flag2, class Allocator>
            struct FixedString
            {
                struct DynamicBuffer
                {
                    Character* _Myfirst;
                    Character* _Mylast;
                    Character* _Myend;
                } m_dynamicBuffer;
                unsigned __int64 m_length;
                Character m_buffer[Size];

                FixedString(FixedString&& other)
                {
                    FixedStringMove<Size, Flag1, Flag2>::Apply(this, &other);
                }
                ~FixedString();
            };

            template <>
            struct FixedString<char, 50, 1, 1, StdAllocator<char> >
            {
                struct DynamicBuffer
                {
                    char* _Myfirst;
                    char* _Mylast;
                    char* _Myend;

                    DynamicBuffer() : _Myfirst(0), _Mylast(0), _Myend(0)
                    {
                    }

                    ~DynamicBuffer();
                } m_dynamicBuffer;
                unsigned __int64 m_length;
                char m_buffer[50];

                FixedString(FixedString&& other) : m_dynamicBuffer(), m_length(0)
                {
                    m_buffer[0] = 0;
                    m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;

                    const char* text = other.m_dynamicBuffer._Myfirst;
                    if (other.m_dynamicBuffer._Myend == text)
                        text = other.m_buffer;
                    detail_FixedString_Append_5(this, text, other.m_length);
                }

                ~FixedString();
                void Append(const char* text, unsigned __int64 length);
            };
        }

        template <int Size, int Flag1, int Flag2, class Allocator>
        struct FixedString : _detail::FixedString<char, Size, Flag1, Flag2, Allocator>
        {
            typedef _detail::FixedString<char, Size, Flag1, Flag2, Allocator> Base;

            FixedString(FixedString&& other) : Base(static_cast<Base&&>(other))
            {
            }

            ~FixedString();
        };

        template <class T, int Capacity>
        struct FixedVectorMove;

        template <class T, class Allocator>
        struct VectorBase
        {
            T* _Myfirst;
            T* _Mylast;
            T* _Myend;

            VectorBase() : _Myfirst(0), _Mylast(0), _Myend(0)
            {
            }

            ~VectorBase();
        };

        template <class T, int Capacity, int Flag, class Allocator>
        struct FixedVector : VectorBase<T, Allocator>
        {
            unsigned __int64 m_size;
            unsigned char m_buffer[Capacity * sizeof(T)];

            FixedVector(FixedVector&& other)
                : VectorBase<T, Allocator>(), m_size(0)
            {
                FixedVectorMove<T, Capacity>::Apply(this, &other);
            }

            ~FixedVector();
        };

        template <class T, int Capacity>
        struct FixedVectorMove
        {
        };

        typedef FixedString<64, 1, 1, StdAllocator<char> > CategoryString;
        typedef FixedString<10, 1, 1, StdAllocator<char> > RequiredModString;
        typedef FixedString<128, 1, 1, StdAllocator<char> > RequiredDlcString;

        template <>
        struct FixedVectorMove<CategoryString, 40>
        {
            static void Apply(void* destination, void* source)
            {
                impl_FixedVector_op_assign_4(destination, source);
            }
        };

        template <>
        struct FixedVectorMove<RequiredModString, 16>
        {
            static void Apply(void* destination, void* source)
            {
                impl_FixedVector_op_assign_3(destination, source);
            }
        };

        template <>
        struct FixedVectorMove<RequiredDlcString, 16>
        {
            static void Apply(void* destination, void* source)
            {
                impl_FixedVector_op_assign_5(destination, source);
            }
        };

        template <>
        struct FixedVectorMove<Platform, 10>
        {
            static void Apply(void* destination, void* source)
            {
                impl_FixedVector_op_assign_10(destination, source);
            }
        };

        template <>
        struct FixedVectorMove<MediaImage, 10>
        {
            static void Apply(void* destination, void* source)
            {
                impl_FixedVector_op_assign_6(destination, source);
            }
        };

        template <>
        struct FixedVectorMove<MediaLink, 10>
        {
            static void Apply(void* destination, void* source)
            {
                impl_FixedVector_op_assign_7(destination, source);
            }
        };

        template <>
        struct FixedVectorMove<UgcReleaseNote, 10>
        {
            static void Apply(void* destination, void* source)
            {
                impl_FixedVector_op_assign_9(destination, source);
            }
        };

        template <>
        struct FixedVectorMove<VCCS::Price, 8>
        {
            static void Apply(void* destination, void* source)
            {
                impl_FixedVector_op_assign_8(destination, source);
            }
        };
    }

    struct MediaImage
    {
        _impl::FixedString<70, 1, 1, _impl::StdAllocator<char> > m_name;
        _impl::FixedVector<MediaImageFile, 3, 1, _impl::StdAllocator<MediaImageFile> > m_files;
    };

    struct MediaLink
    {
        enum LinkType : int
        {
            LinkUnknown
        };

        _impl::FixedString<70, 1, 1, _impl::StdAllocator<char> > m_name;
        LinkType m_linkType;
        _impl::FixedString<300, 1, 1, _impl::StdAllocator<char> > m_url;
    };

    struct UgcReleaseNote
    {
        _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > m_id;
        int m_version;
        _impl::FixedString<32, 1, 1, _impl::StdAllocator<char> > m_versionName;
        _impl::FixedString<512, 1, 0, _impl::StdAllocator<char> > m_description;
        Platform m_platform;
        _impl::FixedString<33, 1, 1, _impl::StdAllocator<char> > m_published;
        _impl::FixedString<33, 1, 1, _impl::StdAllocator<char> > m_updated;
    };

    namespace VCCS
    {
        struct CurrencyInfoStorage
        {
            __declspec(align(8)) unsigned char storage[216];
            bool hasData;
        };

        struct Price
        {
            int m_id;
            unsigned __int64 m_amount;
            unsigned __int64 m_originalAmount;
            bool m_isOnSale;
            _impl::FixedString<200, 1, 1, _impl::StdAllocator<char> > m_tag;
            unsigned __int64 m_startTime;
            unsigned __int64 m_endTime;
            _impl::FixedVector<AssociatedMedia, 1, 1, _impl::StdAllocator<AssociatedMedia> > m_media;
            CurrencyInfoStorage m_currencyInfo;
        };
    }

    // src: PDB 1.10.155
    struct UgcContent
    {
        _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > m_contentId;
        _impl::FixedString<128, 1, 1, _impl::StdAllocator<char> > m_name;
        _impl::FixedString<512, 1, 0, _impl::StdAllocator<char> > m_description;
        _impl::FixedString<128, 1, 1, _impl::StdAllocator<char> > m_product;
        _impl::FixedString<33, 1, 1, _impl::StdAllocator<char> > m_published;
        _impl::FixedString<33, 1, 1, _impl::StdAllocator<char> > m_updated;
        _impl::FixedVector<_impl::FixedString<64, 1, 1, _impl::StdAllocator<char> >, 40, 1,
            _impl::StdAllocator<_impl::FixedString<64, 1, 1, _impl::StdAllocator<char> > > > m_categories;
        _impl::FixedVector<_impl::FixedString<10, 1, 1, _impl::StdAllocator<char> >, 16, 1,
            _impl::StdAllocator<_impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > > > m_requiredMods;
        _impl::FixedVector<_impl::FixedString<128, 1, 1, _impl::StdAllocator<char> >, 16, 1,
            _impl::StdAllocator<_impl::FixedString<128, 1, 1, _impl::StdAllocator<char> > > > m_requiredDlc;
        _impl::FixedString<50, 1, 1, _impl::StdAllocator<char> > m_language;
        _impl::FixedVector<Platform, 10, 1, _impl::StdAllocator<Platform> > m_platforms;
        int m_entitlementId;
        _impl::FixedString<40, 1, 1, _impl::StdAllocator<char> > m_authorId;
        _impl::FixedString<64, 1, 1, _impl::StdAllocator<char> > m_username;
        int m_projectId;
        int m_branchId;
        int m_version;
        unsigned __int64 m_fileSize;
        _impl::FixedString<256, 1, 1, _impl::StdAllocator<char> > m_urlPreview;
        unsigned __int64 m_previewSize;
        int m_viewCount;
        int m_followerCount;
        int m_likeCount;
        float m_rating;
        int m_ratingCount;
        bool m_isPublished;
        bool m_isSubscribed;
        bool m_isPublic;
        bool m_canBeMarkedPublic;
        _impl::FixedString<33, 1, 1, _impl::StdAllocator<char> > m_canBeMarkedPublicDate;
        bool m_isWip;
        int m_downloadCount;
        int m_weekDownloadCount;
        bool m_isBrief;
        _impl::FixedVector<MediaImage, 10, 1, _impl::StdAllocator<MediaImage> > m_mediaImages;
        _impl::FixedVector<MediaLink, 10, 1, _impl::StdAllocator<MediaLink> > m_mediaLinks;
        _impl::FixedVector<UgcReleaseNote, 10, 1, _impl::StdAllocator<UgcReleaseNote> > m_releaseNotes;
        _impl::FixedVector<Platform, 10, 1, _impl::StdAllocator<Platform> > m_publicPlatforms;
        _impl::FixedVector<Platform, 10, 1, _impl::StdAllocator<Platform> > m_privatePlatforms;
        bool m_cc_isCreationClubContent;
        int m_cc_catalogItemId;
        _impl::FixedVector<VCCS::Price, 8, 1, _impl::StdAllocator<VCCS::Price> > m_priceList;
        bool m_isBundle;

        UgcContent(UgcContent&& other);
    };

    UgcContent::UgcContent(UgcContent&& other)
        : m_contentId(std::move(other.m_contentId)),
          m_name(std::move(other.m_name)),
          m_description(std::move(other.m_description)),
          m_product(std::move(other.m_product)),
          m_published(std::move(other.m_published)),
          m_updated(std::move(other.m_updated)),
          m_categories(std::move(other.m_categories)),
          m_requiredMods(std::move(other.m_requiredMods)),
          m_requiredDlc(std::move(other.m_requiredDlc)),
          m_language(std::move(other.m_language)),
          m_platforms(std::move(other.m_platforms)),
          m_entitlementId(other.m_entitlementId),
          m_authorId(std::move(other.m_authorId)),
          m_username(std::move(other.m_username)),
          m_projectId(other.m_projectId),
          m_branchId(other.m_branchId),
          m_version(other.m_version),
          m_fileSize(other.m_fileSize),
          m_urlPreview(std::move(other.m_urlPreview)),
          m_previewSize(other.m_previewSize),
          m_viewCount(other.m_viewCount),
          m_followerCount(other.m_followerCount),
          m_likeCount(other.m_likeCount),
          m_rating(other.m_rating),
          m_ratingCount(other.m_ratingCount),
          m_isPublished(other.m_isPublished),
          m_isSubscribed(other.m_isSubscribed),
          m_isPublic(other.m_isPublic),
          m_canBeMarkedPublic(other.m_canBeMarkedPublic),
          m_canBeMarkedPublicDate(std::move(other.m_canBeMarkedPublicDate)),
          m_isWip(other.m_isWip),
          m_downloadCount(other.m_downloadCount),
          m_weekDownloadCount(other.m_weekDownloadCount),
          m_isBrief(other.m_isBrief),
          m_mediaImages(std::move(other.m_mediaImages)),
          m_mediaLinks(std::move(other.m_mediaLinks)),
          m_releaseNotes(std::move(other.m_releaseNotes)),
          m_publicPlatforms(std::move(other.m_publicPlatforms)),
          m_privatePlatforms(std::move(other.m_privatePlatforms)),
          m_cc_isCreationClubContent(other.m_cc_isCreationClubContent),
          m_cc_catalogItemId(other.m_cc_catalogItemId),
          m_priceList(std::move(other.m_priceList)),
          m_isBundle(other.m_isBundle)
    {
    }
}
}   // namespace f4m_1426a9c30

// @f4 0x1426aa000
// ??0UgcNotification@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_1426aa010 {
// src: reasoned string layout and field names
template <size_t Capacity>
class NotificationString
{
    char* data;
    size_t length;
    size_t capacity;
    void* allocator;
    char inlineData[Capacity];

};

// src: mapped fixed-string constructor symbols
struct FixedString_1426a91c0
{
    NotificationString<14> text;

    FixedString_1426a91c0(FixedString_1426a91c0&& other);
    ~FixedString_1426a91c0();
};

namespace bnet
{
// src: fixed-string move constructors
template <size_t Capacity>
class MovableNotificationString
{
    NotificationString<Capacity> text;

public:
    MovableNotificationString(MovableNotificationString&& other);
    ~MovableNotificationString();
};

typedef MovableNotificationString<20> NotificationTitle;
typedef MovableNotificationString<256> NotificationMessage;
typedef MovableNotificationString<33> NotificationSource;
typedef MovableNotificationString<10> NotificationCategory;

void detail_FixedString_ctor_4(NotificationTitle& destination, NotificationTitle&& source);
void detail_FixedString_ctor_11(NotificationMessage& destination, NotificationMessage&& source);
void detail_FixedString_ctor_6(NotificationSource& destination, NotificationSource&& source);
void detail_FixedString_ctor_8(NotificationCategory& destination, NotificationCategory&& source);

template <>
inline MovableNotificationString<20>::MovableNotificationString(NotificationTitle&& other)
{
    detail_FixedString_ctor_4(*this, std::move(other));
}

template <>
inline MovableNotificationString<256>::MovableNotificationString(NotificationMessage&& other)
{
    auto& destination = *this;
    auto&& source = std::move(other);
    detail_FixedString_ctor_11(destination, std::move(source));
}

template <>
inline MovableNotificationString<33>::MovableNotificationString(NotificationSource&& other)
{
    detail_FixedString_ctor_6(*this, std::move(other));
}

template <>
inline MovableNotificationString<10>::MovableNotificationString(NotificationCategory&& other)
{
    auto& destination = *this;
    auto&& source = std::move(other);
    detail_FixedString_ctor_8(destination, std::move(source));
}

// src: RTTI and reasoned field names
struct UgcNotification
{
    FixedString_1426a91c0 identifier;
    NotificationTitle title;
    NotificationMessage message;
    NotificationSource source;
    NotificationCategory category;

    UgcNotification(UgcNotification&& other);
};

UgcNotification::UgcNotification(UgcNotification&& other)
    : identifier(std::move(other.identifier))
    , title(std::move(other.title))
    , message(std::move(other.message))
    , source(std::move(other.source))
    , category(std::move(other.category))
{
}
}
}   // namespace f4m_1426aa010

// @f4 0x1426aa140
// ??0UgcReleaseNote@bnet@@QEAA@AEBV01@@Z
namespace f4m_1426aa150 {
extern "C" void detail_FixedString_Append_13(void*, const char*, unsigned __int64) throw(...);
extern "C" void detail_FixedString_Append_3(void*, const char*, unsigned __int64) throw(...);
extern "C" void detail_FixedString_Append_14(void*, const char*, unsigned __int64) throw(...);
extern "C" void detail_FixedString_Append_4(void*, const char*, unsigned __int64) throw(...);

namespace bnet
{
    enum Platform : int
    {
        PlatformUnknown
    };

    namespace _impl
    {
        template <class T>
        struct StdAllocator
        {
        };

        namespace _detail
        {
            template <int Size, int Flag1, int Flag2>
            struct FixedStringCopy;

            template <>
            struct FixedStringCopy<10, 1, 1>
            {
                static void Apply(void* destination, const char* text, unsigned __int64 length)
                {
                    detail_FixedString_Append_13(destination, text, length);
                }
            };

            template <>
            struct FixedStringCopy<32, 1, 1>
            {
                static void Apply(void* destination, const char* text, unsigned __int64 length)
                {
                    detail_FixedString_Append_14(destination, text, length);
                }
            };

            template <>
            struct FixedStringCopy<512, 1, 0>
            {
                static void Apply(void* destination, const char* text, unsigned __int64 length)
                {
                    detail_FixedString_Append_3(destination, text, length);
                }
            };

            template <>
            struct FixedStringCopy<33, 1, 1>
            {
                static void Apply(void* destination, const char* text, unsigned __int64 length)
                {
                    detail_FixedString_Append_4(destination, text, length);
                }
            };

            template <class Character, int Size, int Flag1, int Flag2, class Allocator>
            struct FixedString
            {
                struct DynamicBuffer
                {
                    Character* volatile _Myfirst;
                    Character* volatile _Mylast;
                    Character* _Myend;

                    DynamicBuffer() : _Myfirst(0), _Mylast(0), _Myend(0)
                    {
                    }

                    ~DynamicBuffer();
                } m_dynamicBuffer;
                unsigned __int64 m_length;
                Character m_buffer[Size];

                FixedString(FixedString& other) : m_dynamicBuffer(), m_length(0)
                {
                    m_buffer[0] = 0;
                    m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;

                    const char* text = other.m_dynamicBuffer._Myfirst;
                    if (other.m_dynamicBuffer._Myend == text)
                        text = other.m_buffer;
                    FixedStringCopy<Size, Flag1, Flag2>::Apply(this, text, other.m_length);
                }

                // same copy, with the length read before the buffer test (the game's last member copy)
                FixedString(FixedString& other, bool) : m_dynamicBuffer(), m_length(0)
                {
                    m_buffer[0] = 0;
                    m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;

                    unsigned __int64 length = other.m_length;
                    const char* text = other.m_dynamicBuffer._Myfirst;
                    if (other.m_dynamicBuffer._Myend == text)
                        text = other.m_buffer;
                    FixedStringCopy<Size, Flag1, Flag2>::Apply(this, text, length);
                }

                ~FixedString();

                void Append(const char* text, unsigned __int64 length);
            };
        }

        template <int Size, int Flag1, int Flag2, class Allocator>
        struct FixedString : _detail::FixedString<char, Size, Flag1, Flag2, Allocator>
        {
            typedef _detail::FixedString<char, Size, Flag1, Flag2, Allocator> Base;

            FixedString(FixedString& other) : Base(other)
            {
            }

            FixedString(FixedString& other, bool abLengthFirst) : Base(other, abLengthFirst)
            {
            }

            ~FixedString();
        };
    }

    struct UgcReleaseNote
    {
        _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > m_id;
        int m_version;
        _impl::FixedString<32, 1, 1, _impl::StdAllocator<char> > m_versionName;
        _impl::FixedString<512, 1, 0, _impl::StdAllocator<char> > m_description;
        Platform m_platform;
        _impl::FixedString<33, 1, 1, _impl::StdAllocator<char> > m_published;
        _impl::FixedString<33, 1, 1, _impl::StdAllocator<char> > m_updated;

        UgcReleaseNote(UgcReleaseNote& other);
    };

    // src: PDB 1.10.155 0x1426aa150
    UgcReleaseNote::UgcReleaseNote(UgcReleaseNote& other)
        : m_id(other.m_id),
          m_version(other.m_version),
          m_versionName(other.m_versionName),
          m_description(other.m_description),
          m_platform(other.m_platform),
          m_published(other.m_published),
          m_updated(other.m_updated, true)
    {
    }
}
}   // namespace f4m_1426aa150

// @f4 0x1426aa3b0
// ??1?$FixedVector@PEBVElementNode@bnet@@$09$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_1426aa3c0 {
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
}   // namespace f4m_1426aa3c0

// @f4 0x1426aa400
// ??1?$FixedVector@PEBVElementNode@bnet@@$0BA@$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_1426aa410 {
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
}   // namespace f4m_1426aa410

// @f4 0x1426aa450
// ??1?$FixedVector@PEBVElementNode@bnet@@$0BE@$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_1426aa460 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void impl_FixedVector_dtor_3(ArrayBuffer* buffer)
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
}   // namespace f4m_1426aa460

// @f4 0x1426aa4a0
// ??1?$FixedVector@PEBVElementNode@bnet@@$0BJ@$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_1426aa4b0 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void impl_FixedVector_dtor_4(ArrayBuffer* buffer)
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
}   // namespace f4m_1426aa4b0

// @f4 0x1426aa4f0
// ??1?$FixedVector@VJsonSubString@bnet@@$09$00V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_1426aa500 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void impl_FixedVector_dtor_5(ArrayBuffer* buffer)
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
}   // namespace f4m_1426aa500

// @f4 0x1426aa540
// ??1UgcComment@bnet@@QEAA@XZ
namespace f4m_1426aa550 {
extern "C" void (*DAT_1465a34c0)(void*);

struct Cls_1426aa550 {
    uint8_t unk00[0x60];
    void* ptr60;
    void* ptr68;
    void* ptr70;
    uint8_t unk78[0x18];
    void* ptr90;
    void* ptr98;
    void* ptrA0;
    uint8_t unkA8[0x28];
    void* ptrD0;
    void* ptrD8;
    void* ptrE0;
    uint8_t unkE8[0x208];
    void* ptr2F0;
    void* ptr2F8;
    void* ptr300;
    uint8_t unk308[0x108];
    void* ptr410;
    void* ptr418;
    void* ptr420;
    uint8_t unk428[0x30];
    void* ptr458;
    void* ptr460;
    void* ptr468;
};

extern "C" void bnet_UgcComment_dtor(Cls_1426aa550* self)
{
    if (self->ptr458 != nullptr) {
        DAT_1465a34c0(self->ptr458);
        self->ptr458 = nullptr;
        self->ptr460 = nullptr;
        self->ptr468 = nullptr;
    }
    if (self->ptr410 != nullptr) {
        DAT_1465a34c0(self->ptr410);
        self->ptr410 = nullptr;
        self->ptr418 = nullptr;
        self->ptr420 = nullptr;
    }
    if (self->ptr2F0 != nullptr) {
        DAT_1465a34c0(self->ptr2F0);
        self->ptr2F0 = nullptr;
        self->ptr2F8 = nullptr;
        self->ptr300 = nullptr;
    }
    if (self->ptrD0 != nullptr) {
        DAT_1465a34c0(self->ptrD0);
        self->ptrD0 = nullptr;
        self->ptrD8 = nullptr;
        self->ptrE0 = nullptr;
    }
    if (self->ptr90 != nullptr) {
        DAT_1465a34c0(self->ptr90);
        self->ptr90 = nullptr;
        self->ptr98 = nullptr;
        self->ptrA0 = nullptr;
    }
    if (self->ptr60 != nullptr) {
        DAT_1465a34c0(self->ptr60);
        self->ptr60 = nullptr;
        self->ptr68 = nullptr;
        self->ptr70 = nullptr;
    }
    void* p0 = *reinterpret_cast<void**>(self);
    if (p0 != nullptr) {
        DAT_1465a34c0(p0);
        *reinterpret_cast<void**>(self) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10) = nullptr;
    }
}
}   // namespace f4m_1426aa550

// @f4 0x1426aa660
// ??4?$FixedString@$0BCM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_1426aa670 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_op_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void detail_FixedString_Append_10(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* impl_FixedString_op_assign(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_op_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        detail_FixedString_Append_10(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_1426aa670

// @f4 0x1426aa6d0
// ??4?$FixedString@$0EG@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_1426aa6e0 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_op_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void detail_FixedString_Append_12(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* impl_FixedString_op_assign_2(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_op_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        detail_FixedString_Append_12(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_1426aa6e0

// @f4 0x1426aa740
// ??4?$FixedString@D$0BCM@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@$$QEAV0123@@Z
namespace f4m_1426aa750 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_op_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void detail_FixedString_Append_10(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* detail_FixedString_op_assign(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_op_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        detail_FixedString_Append_10(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_1426aa750

// @f4 0x1426aa7b0
// ??4?$FixedString@D$0EG@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@$$QEAV0123@@Z
namespace f4m_1426aa7c0 {
// Heap storage: a vector of characters (first, last, end of allocation).
struct CharVector {
    char* first;
    char* last;
    char* end;

    size_t Capacity() const { return end - first; }
    CharVector* std_vector_op_assign(CharVector* other);
};

// Text buffer that keeps short contents inline and moves to the heap vector when they grow.
struct InlineTextBuffer {
    CharVector heap;
    size_t length;
    char local[0x48];

    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    void detail_FixedString_Append_12(const char* text, size_t count);
    InlineTextBuffer* detail_FixedString_op_assign_2(InlineTextBuffer* other);
};

InlineTextBuffer* InlineTextBuffer::detail_FixedString_op_assign_2(InlineTextBuffer* other) {
    Clear();
    if (other->heap.Capacity() != 0) {
        heap.std_vector_op_assign(&other->heap);
        length = other->length;
    } else {
        detail_FixedString_Append_12(other->local, other->length);
    }
    other->Clear();
    return this;
}
}   // namespace f4m_1426aa7c0

// @f4 0x1426aabc0
// ??4?$FixedVector@VMediaImage@bnet@@$09$00V?$StdAllocator@VMediaImage@bnet@@@_impl@2@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_1426aabd0 {
// The map's stand-in name for the key half of an entry (0x68 bytes, moved by its constructor).
struct FixedString_1426a9130 {
    FixedString_1426a9130(FixedString_1426a9130&& arOther);
    ~FixedString_1426a9130();

    unsigned char acData[0x68];
};

// The heap part of the nested vector: three pointers, released by its destructor.
struct EntryValueVector_1426aabd0 {
    EntryValueVector_1426aabd0() : pFirst(0), pLast(0), pEnd(0) {}
    ~EntryValueVector_1426aabd0();

    void* pFirst;
    void* pLast;
    void* pEnd;
};

// The value half: a nested FixedVector, built empty and then move-assigned.
struct EntryValue_1426aabd0 : EntryValueVector_1426aabd0 {
    EntryValue_1426aabd0(EntryValue_1426aabd0&& arOther) : uiSize(0) {
        impl_FixedVector_op_assign(std::move(arOther));
    }
    EntryValue_1426aabd0& impl_FixedVector_op_assign(EntryValue_1426aabd0&& arOther);   // its move assignment

    unsigned __int64 uiSize;
    unsigned char acStatic[0x468];
};

// One 0x4f0-byte entry: the key and its value.
struct Entry_1426aabd0 {
    Entry_1426aabd0(Entry_1426aabd0&& arOther) : kKey(std::move(arOther.kKey)), kValue(std::move(arOther.kValue)) {}

    FixedString_1426a9130 kKey;     // 0x00
    EntryValue_1426aabd0 kValue;    // 0x68
};

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
};

}  // namespace _impl
}  // namespace bnet

struct _Nonscalar_ptr_iterator_tag_1426aabd0 {
};

// std::_Ptr_cat as Visual C++ 2012 writes it: the tag is returned without being initialized.
inline _Nonscalar_ptr_iterator_tag_1426aabd0 _Ptr_cat_1426aabd0(Entry_1426aabd0*, Entry_1426aabd0*) {
    _Nonscalar_ptr_iterator_tag_1426aabd0 kCat;
    return kCat;
}

// std::_Destroy_range<StdAllocator<Entry_1426aabd0> > (first, last, allocator, iterator tag), out of line.
void std_Destroy_range(Entry_1426aabd0* apFirst, Entry_1426aabd0* apLast, bnet::_impl::StdAllocator<Entry_1426aabd0>& arAlloc,
                   _Nonscalar_ptr_iterator_tag_1426aabd0);

// The heap part: Visual C++ 2012's vector of the records.
struct RecordVector_1426aabd0 {
    // vector::clear() as Visual C++ 2012 writes it: destroy the elements, then forget them.
    void clear() {
        bnet::_impl::StdAllocator<Entry_1426aabd0> kAlloc;
        std_Destroy_range(pFirst, pLast, kAlloc, _Ptr_cat_1426aabd0(pFirst, pLast));
        pLast = pFirst;
    }
    bool empty() const { return pFirst == pLast; }
    void std_vector_op_assign_2(RecordVector_1426aabd0& arOther);   // the vector's move assignment

    Entry_1426aabd0* pFirst;
    Entry_1426aabd0* pLast;
    Entry_1426aabd0* pEnd;
};


// bnet::_impl::FixedVector<Entry_1426aabd0, 7, ...>: seven records in place, then the heap vector.
class RecordFixedVector_1426aabd0 {
public:
    RecordFixedVector_1426aabd0& operator=(RecordFixedVector_1426aabd0&& arOther);

    void clear() {
        if (kDynamic.empty())
            impl_FixedVector_ClearStaticBuffer();
        else
            kDynamic.clear();
        uiSize = 0;
    }

private:
    void impl_FixedVector_ClearStaticBuffer();   // ClearStaticBuffer
    Entry_1426aabd0* GetStatic() { return reinterpret_cast<Entry_1426aabd0*>(acStatic); }

    RecordVector_1426aabd0 kDynamic;              // 0x00
    unsigned __int64 uiSize;                      // 0x18
    unsigned char acStatic[0x20 * sizeof(Entry_1426aabd0) / 0x20];  // 0x20
};

// src: reasoned name 0x1426aabd0: FixedVector's move assignment for entries of a key (the map's FixedString_1426a9130) and a nested vector (it calls the key's
// move constructor and the vectors' move assignments).
RecordFixedVector_1426aabd0& RecordFixedVector_1426aabd0::operator=(RecordFixedVector_1426aabd0&& arOther) {
    clear();
    if (arOther.kDynamic.empty()) {
        for (unsigned __int64 i = 0; i < arOther.uiSize; ++i)
            ::new (&GetStatic()[i]) Entry_1426aabd0(std::move(arOther.GetStatic()[i]));
        uiSize = arOther.uiSize;
        arOther.clear();
    } else {
        kDynamic.std_vector_op_assign_2(arOther.kDynamic);
        uiSize = arOther.uiSize;
        arOther.uiSize = 0;
    }
    return *this;
}
}   // namespace f4m_1426aabd0

// @f4 0x1426aad00
// ??4?$FixedVector@VMediaImageFile@bnet@@$02$00V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_1426aad10 {
struct FixedString_1426a8e00
{
    FixedString_1426a8e00(FixedString_1426a8e00&& aOther);

    void*    pBegin;
    void*    pEnd;
    void*    pCapacity;
    uint64_t uiSize;
    char     acInlineBuffer[0x130];   // used while pBegin == pCapacity (no heap block)
};

struct ContainerElement
{
    ContainerElement(ContainerElement&& aOther)
        : kName(static_cast<FixedString_1426a8e00&&>(aOther.kName))
    {
        uiUnknown150 = aOther.uiUnknown150;
        uiUnknown158 = aOther.uiUnknown158;
        uiUnknown160 = aOther.uiUnknown160;
        uiUnknown168 = aOther.uiUnknown168;
        uiUnknown170 = aOther.uiUnknown170;
    }

    FixedString_1426a8e00 kName;
    uint32_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint32_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
};

struct ElementContainer
{
    ContainerElement* pBegin;
    ContainerElement* pEnd;
    ContainerElement* pCapacity;
    uint64_t          uiCount;
    ContainerElement  akElements[1];   // inline storage, uiCount entries used
};

extern void (*DAT_1465a34c0)(void* apObject);

void ClearElementResources(ElementContainer* apContainer);
void std_vector_clear_4(ElementContainer* apContainer);
void std_vector_Tidy(ElementContainer* apContainer);

// src: reasoned name (move assignment of the container)
ElementContainer* impl_FixedVector_op_assign_11(ElementContainer* apThis, ElementContainer* apOther)
{
    if (apThis->pBegin == apThis->pEnd)
        ClearElementResources(apThis);
    else
        std_vector_clear_4(apThis);
    apThis->uiCount = 0;

    if (apOther->pBegin == apOther->pEnd)
    {
        for (uint64_t i = 0; i < apOther->uiCount; ++i)
        {
            ContainerElement* pDst = &apThis->akElements[i];
            ContainerElement* pSrc = &apOther->akElements[i];
            new (pDst) ContainerElement(static_cast<ContainerElement&&>(*pSrc));
        }
        apThis->uiCount = apOther->uiCount;

        if (apOther->pBegin == apOther->pEnd)
        {
            for (uint64_t i = 0; i < apOther->uiCount; ++i)
            {
                ContainerElement* pElement = &apOther->akElements[i];
                if (pElement->kName.pBegin)
                {
                    DAT_1465a34c0(pElement->kName.pBegin);
                    pElement->kName.pBegin = 0;
                    pElement->kName.pEnd = 0;
                    pElement->kName.pCapacity = 0;
                }
            }
        }
        else
            std_vector_clear_4(apOther);
    }
    else
    {
        if (apThis != apOther)
        {
            std_vector_Tidy(apThis);
            apThis->pBegin = apOther->pBegin;
            apThis->pEnd = apOther->pEnd;
            apThis->pCapacity = apOther->pCapacity;
            apOther->pBegin = 0;
            apOther->pEnd = 0;
            apOther->pCapacity = 0;
        }
        apThis->uiCount = apOther->uiCount;
    }

    apOther->uiCount = 0;
    return apThis;
}
}   // namespace f4m_1426aad10

// @f4 0x1426aae70
// ??4?$FixedVector@VMediaImageFile@bnet@@$02$00V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_1426aae80 {
inline void* operator new(size_t size, void* place) { (void)size; return place; }
inline void operator delete(void* ptr, void* place) { (void)ptr; (void)place; }

struct MediaImageFileEntry;
void bnet_MediaImageFile_ctor_2(MediaImageFileEntry* dest, MediaImageFileEntry* src);

struct MediaImageFileEntry {
    MediaImageFileEntry(MediaImageFileEntry* src) { bnet_MediaImageFile_ctor_2(this, src); }
    ~MediaImageFileEntry();
    uint8_t storage[0x178];
};

struct ImageVector {
    MediaImageFileEntry* begin;
    MediaImageFileEntry* end;
    uint64_t capacity;
};

struct FixedImageVector {
    ImageVector dynamic;
    uint64_t staticCount;
    MediaImageFileEntry staticBuffer[3];
};

void impl_FixedVector_ClearStaticBuffer_2(FixedImageVector* vec);
void std_vector_clear_4(FixedImageVector* vec);
void std_vector_op_assign_3(FixedImageVector* dest, FixedImageVector* src);

FixedImageVector* impl_FixedVector_op_assign(FixedImageVector* dest, FixedImageVector* src)
{
    if (dest->dynamic.begin == dest->dynamic.end)
        impl_FixedVector_ClearStaticBuffer_2(dest);
    else
        std_vector_clear_4(dest);

    dest->staticCount = 0;
    std_vector_op_assign_3(dest, src);

    if (src->dynamic.begin == src->dynamic.end && src->staticCount > 0) {
        uint64_t i = 0;
        do {
            MediaImageFileEntry* element = dest->staticBuffer + i;
            new (element) MediaImageFileEntry(src->staticBuffer + i);
            ++i;
        } while (i < src->staticCount);
    }

    dest->staticCount = src->staticCount;
    return dest;
}
}   // namespace f4m_1426aae80

// @f4 0x1426aaf30
// ??4?$FixedVector@VMediaLink@bnet@@$09$00V?$StdAllocator@VMediaLink@bnet@@@_impl@2@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_1426aaf40 {
void impl_FixedVector_ClearStaticBuffer_3(void* a1);
void std_vector_Destroy_5(void* a1, void* a2, void* a3);
void detail_FixedString_ctor_3(void* a1, void* a2);
void detail_FixedString_ctor_2(void* a1, void* a2);
void* std_vector_op_assign_4(void* a1, void* a2);

// Fixed-capacity string of 70 characters (0x68 bytes total).  // src: PDB 1.10.155
struct FixedString70 {
    char pad[0x68];
    FixedString70() {}
    FixedString70(FixedString70&& other) {
        detail_FixedString_ctor_3(this, &other);
    }
    ~FixedString70();
};

// Fixed-capacity string of 300 characters (0x150 bytes total).  // src: PDB 1.10.155
struct FixedString300 {
    char pad[0x150];
    FixedString300() {}
    FixedString300(FixedString300&& other) {
        detail_FixedString_ctor_2(this, &other);
    }
};

// Represents a media link element (448 bytes, 0x1C0).  // src: PDB 1.10.155
struct MediaLink {
    FixedString70 m_name;    // 0x00
    int m_linkType;          // 0x68
    int pad6C;               // 0x6C
    FixedString300 m_url;    // 0x70

    MediaLink(MediaLink&& other)
        : m_name(static_cast<FixedString70&&>(other.m_name)),
          m_linkType(other.m_linkType),
          m_url(static_cast<FixedString300&&>(other.m_url))
    {
    }
};

// Fixed-capacity vector of MediaLink: up to 10 elements in inline storage.  // src: PDB 1.10.155
struct FixedVector {
    MediaLink* first;
    MediaLink* last;
    MediaLink* capacityEnd;
    unsigned __int64 m_size;
    MediaLink m_buffer[10];

    void clear() {
        if (first == last) {
            impl_FixedVector_ClearStaticBuffer_3(this);
        } else {
            std_vector_Destroy_5(this, first, last);
            last = first;
        }
        m_size = 0;
    }
};

template <typename T, typename U>
inline T* PlacementNew(void* where, U&& val) {
    return ::new (where) T(static_cast<U&&>(val));
}

// bnet::_impl::FixedVector<bnet::MediaLink,10,1,bnet::_impl::StdAllocator<bnet::MediaLink>>::operator=  // src: PDB 1.10.155
FixedVector* impl_FixedVector_op_assign_7(FixedVector* thisPtr, FixedVector* rhs)
{
    thisPtr->clear();

    if (rhs->first == rhs->last) {
        for (unsigned __int64 i = 0; i < rhs->m_size; ++i) {
            PlacementNew<MediaLink>(&thisPtr->m_buffer[i], static_cast<MediaLink&&>(rhs->m_buffer[i]));
        }
        thisPtr->m_size = rhs->m_size;
        rhs->clear();
    } else {
        std_vector_op_assign_4(thisPtr, rhs);
        thisPtr->m_size = rhs->m_size;
        rhs->m_size = 0;
    }
    return thisPtr;
}
}   // namespace f4m_1426aaf40

// @f4 0x1426ab050
// ??4?$FixedVector@VPrice@VCCS@bnet@@$07$00V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_1426ab060 {
// The map's stand-in name for this vector's element: a 0x710-byte record copied by its constructor.
class RequestRecord {
public:
    RequestRecord(const RequestRecord& arOther);

    unsigned char acData[0x710];
};

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
};

}  // namespace _impl
}  // namespace bnet

struct _Nonscalar_ptr_iterator_tag_1426ab060 {
};

// std::_Ptr_cat as Visual C++ 2012 writes it: the tag is returned without being initialized.
inline _Nonscalar_ptr_iterator_tag_1426ab060 _Ptr_cat_1426ab060(RequestRecord*, RequestRecord*) {
    _Nonscalar_ptr_iterator_tag_1426ab060 kCat;
    return kCat;
}

// std::_Destroy_range<StdAllocator<RequestRecord> > (first, last, allocator, iterator tag), out of line.
void std_Destroy_range_2(RequestRecord* apFirst, RequestRecord* apLast, bnet::_impl::StdAllocator<RequestRecord>& arAlloc,
                   _Nonscalar_ptr_iterator_tag_1426ab060);

// The heap part: Visual C++ 2012's vector of the records.
struct RecordVector_1426ab060 {
    // vector::clear() as Visual C++ 2012 writes it: destroy the elements, then forget them.
    void clear() {
        bnet::_impl::StdAllocator<RequestRecord> kAlloc;
        std_Destroy_range_2(pFirst, pLast, kAlloc, _Ptr_cat_1426ab060(pFirst, pLast));
        pLast = pFirst;
    }
    bool empty() const { return pFirst == pLast; }

    RequestRecord* pFirst;
    RequestRecord* pLast;
    RequestRecord* pEnd;
};

struct Handle;
Handle* MoveAssignHandle(Handle* apTarget, Handle* apSource);   // the map's name for the vector's move assignment

// bnet::_impl::FixedVector<RequestRecord, 7, ...>: seven records in place, then the heap vector.
class RecordFixedVector_1426ab060 {
public:
    RecordFixedVector_1426ab060& operator=(RecordFixedVector_1426ab060&& arOther);

    void clear() {
        if (kDynamic.empty())
            impl_FixedVector_ClearStaticBuffer_4();
        else
            kDynamic.clear();
        uiSize = 0;
    }

private:
    void impl_FixedVector_ClearStaticBuffer_4();   // ClearStaticBuffer
    RequestRecord* GetStatic() { return reinterpret_cast<RequestRecord*>(acStatic); }

    RecordVector_1426ab060 kDynamic;              // 0x00
    unsigned __int64 uiSize;                      // 0x18
    unsigned char acStatic[7 * sizeof(RequestRecord)];  // 0x20
};

// src: reasoned name 0x1426ab060: FixedVector's move assignment for the map's RequestRecord (it calls the map's
// RequestRecord copy constructor and MoveAssignHandle).
RecordFixedVector_1426ab060& RecordFixedVector_1426ab060::operator=(RecordFixedVector_1426ab060&& arOther) {
    clear();
    if (arOther.kDynamic.empty()) {
        for (unsigned __int64 i = 0; i < arOther.uiSize; ++i)
            ::new (&GetStatic()[i]) RequestRecord(arOther.GetStatic()[i]);
        uiSize = arOther.uiSize;
        arOther.clear();
    } else {
        MoveAssignHandle(reinterpret_cast<Handle*>(this), reinterpret_cast<Handle*>(&arOther));
        uiSize = arOther.uiSize;
        arOther.uiSize = 0;
    }
    return *this;
}
}   // namespace f4m_1426ab060

// @f4 0x1426ab170
// ??4?$FixedVector@VUgcReleaseNote@bnet@@$09$00V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@2@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_1426ab180 {
// Layout of a bnet fixed string (heap vector, length, inline text), as read
// by its Append calls in the item copy constructor at 0x1426aa150.
template<int N>
struct FixedText_1426ab180
{
    char* pFirst;
    char* pLast;
    char* pEnd;
    uint64_t uiSize;
    char aStorage[N];   // inline text buffer of the string
};

// A bnet record of 0x330 bytes. Its real class name is not known. Layout from
// its copy constructor (0x1426aa150) and destructor (0x142622cb0).
struct Item_1426ab180
{
    Item_1426ab180(const Item_1426ab180& arSource);

    FixedText_1426ab180<10> kText00;     // meaning unknown
    int iUnknown30;                      // meaning unknown
    FixedText_1426ab180<32> kText38;     // meaning unknown
    FixedText_1426ab180<512> kText78;    // meaning unknown
    int iUnknown298;                     // meaning unknown
    FixedText_1426ab180<40> kText2A0;    // meaning unknown
    FixedText_1426ab180<40> kText2E8;    // meaning unknown
};

void bnet_UgcReleaseNote_ctor(Item_1426ab180* apItem, const Item_1426ab180* apSource);   // item copy constructor
void bnet_UgcReleaseNote_dtor(Item_1426ab180* apItem);                                   // item destructor

inline Item_1426ab180::Item_1426ab180(const Item_1426ab180& arSource)
{
    bnet_UgcReleaseNote_ctor(this, &arSource);
}

// bnet::_impl::FixedVector<Item, N, true, StdAllocator<Item> >: a heap vector
// (pFirst, pLast, pEnd), the item count, then inline storage for N items.
struct ItemVector_1426ab180
{
    ItemVector_1426ab180& operator=(ItemVector_1426ab180&& arSource);

    bool UsesHeap() const { return pFirst != pLast; }
    Item_1426ab180* Local() { return reinterpret_cast<Item_1426ab180*>(aStorage); }

    Item_1426ab180* pFirst;
    Item_1426ab180* pLast;
    Item_1426ab180* pEnd;
    uint64_t uiSize;
    char aStorage[sizeof(Item_1426ab180)];   // inline item storage (the real item count is not known)
};

void impl_FixedVector_clear(ItemVector_1426ab180* apVector);   // clear: destroy all items, count = 0
void std_vector_Tidy_2(ItemVector_1426ab180* apVector);   // free the heap vector buffer

// src: reasoned name 0x1426ab180 (move assignment of a bnet FixedVector of 0x330-byte items)
ItemVector_1426ab180& ItemVector_1426ab180::operator=(ItemVector_1426ab180&& arSource)
{
    impl_FixedVector_clear(this);
    if (!arSource.UsesHeap())
    {
        for (uint64_t i = 0; i < arSource.uiSize; ++i)
            new (Local() + i) Item_1426ab180(arSource.Local()[i]);
        uiSize = arSource.uiSize;
        if (!arSource.UsesHeap())
        {
            for (uint64_t i = 0; i < arSource.uiSize; ++i)
                bnet_UgcReleaseNote_dtor(arSource.Local() + i);
        }
        else
        {
            Item_1426ab180* pItemsEnd = arSource.pLast;
            for (Item_1426ab180* pItem = arSource.pFirst; pItem != pItemsEnd; ++pItem)
                if (pItem)
                    bnet_UgcReleaseNote_dtor(pItem);
            arSource.pLast = arSource.pFirst;
        }
    }
    else
    {
        if (this != &arSource)
        {
            std_vector_Tidy_2(this);
            pFirst = arSource.pFirst;
            pLast = arSource.pLast;
            pEnd = arSource.pEnd;
            arSource.pFirst = 0;
            arSource.pLast = 0;
            arSource.pEnd = 0;
        }
        uiSize = arSource.uiSize;
    }
    arSource.uiSize = 0;
    return *this;
}
}   // namespace f4m_1426ab180

// @f4 0x1426ab2a0
// ??4?$FixedVector@W4Platform@bnet@@$09$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_1426ab2b0 {
// Vector of 32-bit values with an inline buffer; count tracks the values held inline.
struct InlineValueBuffer
{
    uint32_t* first;
    uint32_t* last;
    uint32_t* capacityEnd;
    size_t count;        // 0x18
    uint32_t local[8];   // 0x20

    void clear()
    {
        if (first != last)
            last = first;
        count = 0;
    }

    void std_vector_op_assign_5(InlineValueBuffer& other);
    InlineValueBuffer& impl_FixedVector_op_assign_10(InlineValueBuffer& other);
};

// Move assignment: copies inline values across, or takes over the other buffer's heap storage.
InlineValueBuffer& InlineValueBuffer::impl_FixedVector_op_assign_10(InlineValueBuffer& other)
{
    clear();
    if (other.first == other.last)
    {
        for (size_t i = 0; i < other.count; ++i)
            new (&local[i]) uint32_t(other.local[i]);
        count = other.count;
        other.clear();
    }
    else
    {
        std_vector_op_assign_5(other);
        count = other.count;
        other.count = 0;
    }
    return *this;
}
}   // namespace f4m_1426ab2b0

// @f4 0x1426ab340
// ??4?$vector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1426ab350 {
struct Value
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void std_vector_Tidy_3(Value* object);

Value* std_vector_op_assign_6(Value* object, Value* source)
{
    if (object != source)
    {
        std_vector_Tidy_3(object);
        object->unknown000 = source->unknown000;
        object->unknown008 = source->unknown008;
        object->unknown010 = source->unknown010;
        source->unknown000 = 0;
        source->unknown008 = 0;
        source->unknown010 = 0;
    }
    return object;
}
}   // namespace f4m_1426ab350

// @f4 0x1426ab390
// ??4?$vector@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1426ab3a0 {
struct Value
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void std_vector_Tidy_4(Value* object);

Value* std_vector_op_assign_7(Value* object, Value* source)
{
    if (object != source)
    {
        std_vector_Tidy_4(object);
        object->unknown000 = source->unknown000;
        object->unknown008 = source->unknown008;
        object->unknown010 = source->unknown010;
        source->unknown000 = 0;
        source->unknown008 = 0;
        source->unknown010 = 0;
    }
    return object;
}
}   // namespace f4m_1426ab3a0

// @f4 0x1426ab3e0
// ??4?$vector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1426ab3f0 {
struct Value
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void std_vector_Tidy_5(Value* object);

Value* std_vector_op_assign_8(Value* object, Value* source)
{
    if (object != source)
    {
        std_vector_Tidy_5(object);
        object->unknown000 = source->unknown000;
        object->unknown008 = source->unknown008;
        object->unknown010 = source->unknown010;
        source->unknown000 = 0;
        source->unknown008 = 0;
        source->unknown010 = 0;
    }
    return object;
}
}   // namespace f4m_1426ab3f0

// @f4 0x1426ab430
// ??4?$vector@VMediaImage@bnet@@V?$StdAllocator@VMediaImage@bnet@@@_impl@2@@std@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1426ab440 {
struct Entry;

struct EntryAllocator
{
};

void std_Destroy_range(Entry* begin, Entry* end, EntryAllocator& allocator, EntryAllocator policy);
extern void (*DAT_1465a34c0)(void* memory);

struct EntryVector
{
    Entry* begin;
    Entry* end;
    Entry* capacity;

    void Release()
    {
        if (begin)
        {
            EntryAllocator allocator;
            std_Destroy_range(begin, end, allocator, allocator);
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacity = 0;
        }
    }

    EntryVector& std_vector_op_assign_2(EntryVector&& source);
};

EntryVector& EntryVector::std_vector_op_assign_2(EntryVector&& source)
{
    if (this != &source)
    {
        Release();
        begin = source.begin;
        end = source.end;
        capacity = source.capacity;
        source.begin = 0;
        source.end = 0;
        source.capacity = 0;
    }
    return *this;
}
}   // namespace f4m_1426ab440

// @f4 0x1426ab4b0
// ??4?$vector@VMediaImageFile@bnet@@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@@std@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1426ab4c0 {
struct Value
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void std_vector_Tidy(Value* object);

Value* std_vector_op_assign_9(Value* object, Value* source)
{
    if (object != source)
    {
        std_vector_Tidy(object);
        object->unknown000 = source->unknown000;
        object->unknown008 = source->unknown008;
        object->unknown010 = source->unknown010;
        source->unknown000 = 0;
        source->unknown008 = 0;
        source->unknown010 = 0;
    }
    return object;
}
}   // namespace f4m_1426ab4c0

// @f4 0x1426ab500
// ??4?$vector@VMediaImageFile@bnet@@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@@std@@QEAAAEAV01@AEBV01@@Z
namespace f4m_1426ab510 {
// src: PDB 1.10.155
namespace bnet {
class MediaImageFile {
    // Only the element size and alignment are needed for vector arithmetic.
    std::aligned_storage<376, 8>::type storage;
};

namespace _impl {
template <class T> class StdAllocator {};
}
}

namespace std {
template <class T, class Allocator> class vector;
}

typedef bnet::MediaImageFile Image;
typedef bnet::_impl::StdAllocator<Image> ImageAllocator;
typedef std::vector<Image, ImageAllocator> ImageVector;

extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
void std_vector_Tidy(ImageVector* self);
void std_vector_clear_4(ImageVector* self);
void std_vector_Destroy_4(ImageVector* self, Image* first, Image* last);
Image* std_Copy_impl(Image* first, Image* last, Image* dst, ImageAllocator tag) throw(...);
Image* std_Uninit_copy_10(Image* first, Image* last, Image* dst, ImageAllocator* alloc, ImageAllocator tag) throw(...);
bool std_vector_Buy(ImageVector* self, size_t count) throw(...);
}

namespace std {
template <> class vector<Image, ImageAllocator> {
    Image* first;
    Image* last;
    Image* end;

public:
    ImageVector& operator=(const ImageVector& rhs);
};
}

// Copy-assigns a vector of 0x178-byte elements, reusing capacity or reallocating when needed.
// src: PDB 1.10.155
ImageVector& ImageVector::operator=(const ImageVector& rhs) {
    if (this != &rhs) {
        if (rhs.first == rhs.last) {
            std_vector_clear_4(this);
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(last - first)) {
            ImageAllocator tag;
            Image* ptr = std_Copy_impl(rhs.first, rhs.last, first, tag);
            std_vector_Destroy_4(this, ptr, last);
            last = first + (rhs.last - rhs.first);
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(end - first)) {
            ImageAllocator tag;
            Image* mid = rhs.first + (last - first);
            std_Copy_impl(rhs.first, mid, first, tag);
            last = std_Uninit_copy_10(mid, rhs.last, last, &tag, tag);
        } else {
            if (first) {
                std_vector_Destroy_4(this, first, last);
                DAT_1465a34c0(first);
            }
            if (std_vector_Buy(this, static_cast<size_t>(rhs.last - rhs.first))) {
                try {
                    ImageAllocator tag;
                    ImageAllocator alloc;
                    last = std_Uninit_copy_10(rhs.first, rhs.last, first, &alloc, tag);
                } catch (...) {
                    std_vector_Tidy(this);
                    throw;
                }
            }
        }
    }
    return *this;
}
}   // namespace f4m_1426ab510

// @f4 0x1426ab6c0
// ??4?$vector@VMediaLink@bnet@@V?$StdAllocator@VMediaLink@bnet@@@_impl@2@@std@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1426ab6d0 {
uint64_t std_vector_Destroy_5(uint64_t, uint64_t, uint64_t);
extern uint64_t (*DAT_1465a34c0)(uint64_t);

uint64_t std_vector_op_assign_4(uint64_t arg1, uint64_t arg2)
{
    if (!(arg1 == arg2)) {
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg1);
        if (!(value211 == 0)) {
            const uint64_t value361 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            std_vector_Destroy_5(arg1, value211, value361);
            const uint64_t value451 = *reinterpret_cast<const uint64_t*>(arg1);
            DAT_1465a34c0(value451);
            *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
        }
        const uint64_t value651 = *reinterpret_cast<const uint64_t*>(arg2);
        *reinterpret_cast<uint64_t*>(arg1) = value651;
        const uint64_t value711 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value711;
        const uint64_t value791 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value791;
        *reinterpret_cast<uint64_t*>(arg2) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg2 + 0x10) = static_cast<uint64_t>(0);
    }
    return arg1;
}
}   // namespace f4m_1426ab6d0

// @f4 0x1426ab740
// ??4?$vector@VPrice@VCCS@bnet@@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@std@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1426ab750 {
// src: reasoned name - move assignment of a three-pointer refcounted handle
extern void (*DAT_1465a34c0)(void*);
void std_Destroy_range_2(void*, void*, void*, uint8_t);

struct Handle
{
    void* a;   // 0x00
    void* b;   // 0x08
    void* c;   // 0x10
};

Handle* MoveAssignHandle(Handle* self, Handle* other)
{
    if (self != other)
    {
        void* p = self->a;
        if (p)
        {
            uint8_t flag;
            uint8_t* pf = &flag;
            std_Destroy_range_2(self->a, self->b, pf, *pf);
            DAT_1465a34c0(self->a);
            self->a = 0; self->b = 0; self->c = 0;
        }
        self->a = other->a; self->b = other->b; self->c = other->c;
        other->a = 0; other->b = 0; other->c = 0;
    }
    return self;
}
}   // namespace f4m_1426ab750

// @f4 0x1426ab7c0
// ??4?$vector@VUgcReleaseNote@bnet@@V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@2@@std@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1426ab7d0 {
typedef struct {
    __int64 m_first;
    __int64 m_last;
    __int64 m_end;
} VectorLike;

__int64 std_vector_Tidy_2(__int64 a1);

__int64 std_vector_op_assign_10(__int64 a1, __int64 a2)
{
    if (a1 != a2)
    {
        std_vector_Tidy_2(a1);
        *(unsigned __int64 *)a1 = *(unsigned __int64 *)a2;
        *(unsigned __int64 *)(a1 + 8) = *(unsigned __int64 *)(a2 + 8);
        *(unsigned __int64 *)(a1 + 0x10) = *(unsigned __int64 *)(a2 + 0x10);
        *(unsigned __int64 *)a2 = 0LL;
        *(unsigned __int64 *)(a2 + 8) = 0LL;
        *(unsigned __int64 *)(a2 + 0x10) = 0LL;
    }
    return a1;
}
}   // namespace f4m_1426ab7d0

// @f4 0x1426ab810
// ??4?$vector@W4Platform@bnet@@V?$StdAllocator@W4Platform@bnet@@@_impl@2@@std@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1426ab820 {
struct Buffer
{
    void* data;
    void* end;
    void* capacity;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

Buffer* std_vector_op_assign_5(Buffer* object, Buffer* source)
{
    if (object != source)
    {
        void* data = object->data;
        if (data != NULL)
        {
            DAT_1465a34c0(data);
            object->data = NULL;
            object->end = NULL;
            object->capacity = NULL;
        }
        object->data = source->data;
        object->end = source->end;
        object->capacity = source->capacity;
        source->data = NULL;
        source->end = NULL;
        source->capacity = NULL;
    }
    return object;
}
}   // namespace f4m_1426ab820

// @f4 0x1426ab880
// ??4MediaImage@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1426ab890 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x47];
    unsigned char m68;
};

struct Object2
{
    void* m0;
    void* __restrict m8;
    void* m10;
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x47];
    bool m68;
};

void std_vector_op_assign(Object*, Object2*);
void impl_FixedVector_op_assign_11(void*, void*);
void detail_FixedString_Append_12(Object*, void*, void*);

Object* bnet_MediaImage_op_assign(Object* apArg1, Object2* apArg2)
{
    apArg1->m18 = 0;
    (&apArg1->m20)[0] = 0;
    (&apArg1->m8)[0] = apArg1->m0;
    void* __restrict value = apArg2->m10;
    Object2* other = apArg2;
    Object* dest = apArg1;
    Object2* src = apArg2;
    if (value != (&other->m0)[0])
    {
        std_vector_op_assign(dest, src);
        apArg1->m18 = (&apArg2->m18)[0];
    }
    else
    {
        void* __restrict second = (&apArg2->m20);
        detail_FixedString_Append_12(dest, second, ((apArg2->m18)));
    }
    (&apArg2->m18)[0] = 0;
    (&apArg2->m20)[0] = 0;
    (&apArg2->m8)[0] = apArg2->m0;
    impl_FixedVector_op_assign_11(&apArg1->m68, &apArg2->m68);
    return apArg1;
}
}   // namespace f4m_1426ab890

// @f4 0x1426ab900
// ??4MediaImageFile@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1426ab910 {
struct Move_1426ab910 {
    char* begin; char* cur; char* p10; void* count; char buf[1];
    void Clear() { count = 0; buf[0] = 0; cur = begin; }
};

struct Tail_1426ab910
{
    Move_1426ab910 text;            // 0x00
    char pad21[0x150 - sizeof(Move_1426ab910)];
    int a;                          // 0x150
    uint64_t b;                     // 0x158
    int c;                          // 0x160
    uint64_t d;                     // 0x168
    uint64_t e;                     // 0x170
};

void std_vector_op_assign(Move_1426ab910* self, Move_1426ab910* other);
void detail_FixedString_Append_10(Move_1426ab910* self, void* buf, void* count);

Tail_1426ab910* bnet_MediaImageFile_op_assign(Tail_1426ab910* self, Tail_1426ab910* other)
{
    self->text.Clear();
    if (other->text.p10 - other->text.begin != 0)
    {
        std_vector_op_assign(&self->text, &other->text);
        self->text.count = other->text.count;
    }
    else
    {
        detail_FixedString_Append_10(&self->text, other->text.buf, other->text.count);
    }
    other->text.Clear();
    self->a = other->a;
    self->b = other->b;
    self->c = other->c;
    self->d = other->d;
    self->e = other->e;
    return self;
}
}   // namespace f4m_1426ab910

// @f4 0x1426ab9b0
// ??4MediaImageFile@bnet@@QEAAAEAV01@AEBV01@@Z
namespace f4m_1426ab9c0 {
struct Str_1426ab9c0 {
    char* begin; char* cur; char* p10; uint64_t count; char buf[1];
    char* Data() { return p10 == begin ? buf : begin; }
};

struct Tail_1426ab9c0
{
    Str_1426ab9c0 text;             // 0x00
    char pad21[0x150 - sizeof(Str_1426ab9c0)];
    int a;                          // 0x150
    uint64_t b;                     // 0x158
    int c;                          // 0x160
    uint64_t d;                     // 0x168
    uint64_t e;                     // 0x170
};

void detail_FixedString_Append_10(Str_1426ab9c0* self, char* data, uint64_t count);

Tail_1426ab9c0* bnet_MediaImageFile_op_assign_2(Tail_1426ab9c0* self, Tail_1426ab9c0* other)
{
    self->text.count = 0;
    self->text.buf[0] = 0;
    self->text.cur = self->text.begin;
    detail_FixedString_Append_10(&self->text, other->text.Data(), other->text.count);
    self->a = other->a;
    self->b = other->b;
    self->c = other->c;
    self->d = other->d;
    self->e = other->e;
    return self;
}
}   // namespace f4m_1426ab9c0

// @f4 0x1426aba40
// ??4MediaLink@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1426aba50 {
namespace bnet
{
	namespace _impl
	{
		template <class T> class StdAllocator;
	}
}

namespace std
{
	// reduced: only the members these strings use
	template <class T, class A> class vector
	{
	public:
		vector& operator=(vector&& _Right);

		size_t capacity() const { return _Myend - _Myfirst; }
		void clear() { _Mylast = _Myfirst; }

		T* _Myfirst;
		T* _Mylast;
		T* _Myend;
	};
}

// src: reasoned (bnet fixed string whose Append is detail_FixedString_Append_12)
class DynFixedString_1426aca30
{
public:
	DynFixedString_1426aca30& operator=(DynFixedString_1426aca30&& arOther)
	{
		m_uiLength = 0;
		m_acBuffer[0] = 0;
		m_kHeap.clear();
		if (arOther.m_kHeap.capacity() != 0)
		{
			m_kHeap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(arOther.m_kHeap);
			m_uiLength = arOther.m_uiLength;
		}
		else
		{
			detail_FixedString_Append_12(arOther.m_acBuffer, arOther.m_uiLength);
		}
		arOther.m_uiLength = 0;
		arOther.m_acBuffer[0] = 0;
		arOther.m_kHeap.clear();
		return *this;
	}

	void detail_FixedString_Append_12(const char* apText, size_t auiLength);   // Append

	std::vector<char, bnet::_impl::StdAllocator<char> > m_kHeap;   // 00
	uint64_t m_uiLength;                                           // 18
	char m_acBuffer[0x48];                                         // 20
};

// src: reasoned (bnet fixed string whose Append is detail_FixedString_Append_10)
class DynFixedString_142690f50
{
public:
	DynFixedString_142690f50& operator=(DynFixedString_142690f50&& arOther)
	{
		m_uiLength = 0;
		m_acBuffer[0] = 0;
		m_kHeap.clear();
		if (arOther.m_kHeap.capacity() != 0)
		{
			m_kHeap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(arOther.m_kHeap);
			m_uiLength = arOther.m_uiLength;
		}
		else
		{
			detail_FixedString_Append_10(arOther.m_acBuffer, arOther.m_uiLength);
		}
		arOther.m_uiLength = 0;
		arOther.m_acBuffer[0] = 0;
		arOther.m_kHeap.clear();
		return *this;
	}

	void detail_FixedString_Append_10(const char* apText, size_t auiLength);   // Append

	std::vector<char, bnet::_impl::StdAllocator<char> > m_kHeap;   // 00
	uint64_t m_uiLength;                                           // 18
	char m_acBuffer[0x28];                                         // 20
};

// src: reasoned (a bnet record of two fixed strings around a 32-bit value; its move assignment is the target)
struct Record_1426aba50
{
	Record_1426aba50& operator=(Record_1426aba50&& arOther);

	DynFixedString_1426aca30 kFirst;    // 00
	unsigned int uiValue;               // 68
	DynFixedString_142690f50 kSecond;   // 70
};

Record_1426aba50& Record_1426aba50::operator=(Record_1426aba50&& arOther)
{
	kFirst = static_cast<DynFixedString_1426aca30&&>(arOther.kFirst);
	uiValue = arOther.uiValue;
	kSecond = static_cast<DynFixedString_142690f50&&>(arOther.kSecond);
	return *this;
}
}   // namespace f4m_1426aba50

// @f4 0x1426abc00
// ??8JsonSubString@bnet@@QEBA_NAEBV01@@Z
namespace f4m_1426abc10 {
int impl_StringUtil_Compare(const void* a, const void* b, size_t n);

struct Span {
    const void* data;
    size_t count;
    size_t size() const { return count; }
};

bool bnet_JsonSubString_op_equals(const Span* a, const Span* b)
{
    if (a->size() == b->size()) {
        if (impl_StringUtil_Compare(a->data, b->data, std::min(a->size(), b->size())) == 0)
            return true;
    }
    return false;
}
}   // namespace f4m_1426abc10

// @f4 0x1426ac570
// ??_GUgcComment@bnet@@QEAAPEAXI@Z
namespace f4m_1426ac580 {
void bnet_UgcComment_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426ac570(void* apArg1, int apArg2)
{
    bnet_UgcComment_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426ac580

// @f4 0x1426ac5b0
// ?AddPlatform@UgcContent@bnet@@AEAAXW4Platform@2@@Z
namespace f4m_1426ac5c0 {
// A fixed-capacity vector of platforms: up to ten elements live in inline
// storage, further elements spill into a std::vector. The owning object keeps
// it at offset 0x20D8.
struct PlatformFixedVector {
    unsigned int* first;       // first dynamic element
    unsigned int* last;        // one past the last dynamic element
    unsigned int* capacityEnd; // end of the dynamic allocation
    unsigned __int64 size;     // total element count, static and dynamic
    unsigned int staticSlots[10];
};

struct PlatformVectorHolder {
    unsigned char reserved[0x20D8];
    PlatformFixedVector vector;
};

void impl_FixedVector_CopyStaticToDynamic_3(PlatformFixedVector* vector, unsigned __int64 newSize);
void std_vector_push_back(PlatformFixedVector* vector, const unsigned int* value);

// Real name (reasoned): PlatformVector::AddPlatform — appends a platform to the
// fixed vector the owner keeps at offset 0x20D8: ten inline slots first, then
// elements move to the dynamic vector once they no longer fit.  // src: reasoned
unsigned __int64 bnet_UgcContent_AddPlatform(PlatformVectorHolder* holder, unsigned int platform)
{
    PlatformFixedVector* vector = &holder->vector;
    if (vector->first == vector->last)
    {
        unsigned __int64 newSize = vector->size + 1;
        if (newSize > 10)
        {
            impl_FixedVector_CopyStaticToDynamic_3(vector, newSize);
        }
        else
        {
            unsigned int* slot = &vector->staticSlots[newSize - 1];
            if (slot != nullptr)
                *slot = platform;
            ++vector->size;
            return newSize;
        }
    }
    std_vector_push_back(vector, &platform);
    unsigned __int64 result = vector->last - vector->first;
    vector->size = result;
    return result;
}
}   // namespace f4m_1426ac5c0

// @f4 0x1426b15e0
// ?_Reallocate@?$vector@VPrice@VCCS@bnet@@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@std@@IEAAX_K@Z
namespace f4m_1426b15f0 {
// std::vector<bnet element (0x710 bytes), bnet allocator>::_Reallocate
struct Elem_1426b15f0
{
    char data[0x710];
};
typedef Elem_1426b15f0 StatusEntry;

extern void* (*impl_Memory_s_allocator)(unsigned __int64 auiSize); // bnet allocate
extern void (*DAT_1465a34c0)(void* apMem);              // bnet free

struct Alloc_1426b15f0
{
    StatusEntry* allocate(unsigned __int64 _Count) { return (StatusEntry*)impl_Memory_s_allocator(_Count * sizeof(StatusEntry)); }
    void deallocate(StatusEntry* _Ptr, unsigned __int64) { DAT_1465a34c0(_Ptr); }
};
struct NonscalarTag_1426b15f0 {};
inline NonscalarTag_1426b15f0 _Ptr_cat_1426b15f0(StatusEntry*, StatusEntry*)
{
    NonscalarTag_1426b15f0 _Cat;
    return _Cat;
}

class StatusEntryVector;
StatusEntry* std_Uninit_move_7(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc_1426b15f0& _Al, StatusEntry* _Pval, NonscalarTag_1426b15f0 _Tag); // _Uninitialized_move
inline StatusEntry* _Uninitialized_move_1426b15f0(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc_1426b15f0& _Al)
{
    return std_Uninit_move_7(_First, _Last, _Dest, _Al, (StatusEntry*)0, _Ptr_cat_1426b15f0(_First, _Dest));
}
void std_Destroy_range_2(StatusEntry* _First, StatusEntry* _Last, Alloc_1426b15f0& _Al, NonscalarTag_1426b15f0 _Tag) throw(); // _Destroy_range
inline void _Destroy_range_1426b15f0(StatusEntry* _First, StatusEntry* _Last, Alloc_1426b15f0& _Al)
{
    std_Destroy_range_2(_First, _Last, _Al, _Ptr_cat_1426b15f0(_First, _Last));
}

class StatusEntryVector
{
public:
    Alloc_1426b15f0 _Getal() const { return Alloc_1426b15f0(); }
    unsigned __int64 size() const { return _Mylast - _Myfirst; }
    StatusEntry* _Umove(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Ptr)
    {
        return _Uninitialized_move_1426b15f0(_First, _Last, _Ptr, _Getal());
    }
    void _Destroy(StatusEntry* _First, StatusEntry* _Last)
    {
        Alloc_1426b15f0 _Alval(_Getal());
        _Destroy_range_1426b15f0(_First, _Last, _Alval);
    }
    void std_vector_Reallocate_3(unsigned __int64 _Count); // _Reallocate

    StatusEntry* _Myfirst;
    StatusEntry* _Mylast;
    StatusEntry* _Myend;
};

void StatusEntryVector::std_vector_Reallocate_3(unsigned __int64 _Count)
{
    Alloc_1426b15f0 _Al = _Getal();
    StatusEntry* _Ptr = _Al.allocate(_Count);
    try
    {
        _Umove(_Myfirst, _Mylast, _Ptr);
    }
    catch (...)
    {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }
    unsigned __int64 _Size = size();
    if (_Myfirst != 0)
    {
        _Destroy(_Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace f4m_1426b15f0

// @f4 0x1426b16c0
// ?_Reallocate@?$vector@VUgcAuthor@bnet@@V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1426b16d0 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);

struct FixedString_1426a90a0 {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[40];
    ~FixedString_1426a90a0() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
};
struct StringAllocator {};
struct MoveTag {};
FixedString_1426a90a0* std_Uninit_move_10(FixedString_1426a90a0* first, FixedString_1426a90a0* last,
    FixedString_1426a90a0* destination, StringAllocator& alloc, FixedString_1426a90a0*, MoveTag);

inline FixedString_1426a90a0* MoveRange(FixedString_1426a90a0* begin, FixedString_1426a90a0* end, FixedString_1426a90a0* out) {
    StringAllocator alloc;
    MoveTag tag;
    return std_Uninit_move_10(begin,end,out,alloc,nullptr,tag);
}
struct FixedStringVector {
    FixedString_1426a90a0* first;
    FixedString_1426a90a0* last;
    FixedString_1426a90a0* limit;
    void Reallocate(size_t count);
};
// src: the fixed-string move constructor in the uninitialized move helper
void FixedStringVector::Reallocate(size_t count) {
    typedef FixedString_1426a90a0 String;
    String* replacement = static_cast<String*>(impl_Memory_s_allocator(count * sizeof(String)));
    try {
        MoveRange(first,last,replacement);
    } catch (...) {
        DAT_1465a34c0(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        String* stop = last;
        for (String* item = first; item != stop; ++item)
            if (item) item->~String();
        DAT_1465a34c0(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace f4m_1426b16d0

// @f4 0x1426b17d0
// ?_Reallocate@?$vector@VUgcComment@bnet@@V?$StdAllocator@VUgcComment@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1426b17e0 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);


struct Elem_1426a6a00 {
    unsigned long long storage[148];
    void bnet_UgcComment_dtor();
    ~Elem_1426a6a00() { bnet_UgcComment_dtor(); }
};
typedef Elem_1426a6a00 Element;
static_assert(sizeof(Element) == 0x4a0, "object stride");
struct ElementAllocator {};
struct MoveTag {};
Element* std_Uninit_move_11(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return std_Uninit_move_11(begin, end, out, alloc, nullptr, tag);
}
struct Vector_1426b17e0 {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate_4(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_1426b17e0::std_vector_Reallocate_4(size_t count) {
    Element* replacement = static_cast<Element*>(impl_Memory_s_allocator(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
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
}   // namespace f4m_1426b17e0

// @f4 0x1426b18c0
// ?_Reallocate@?$vector@VUgcContent@bnet@@V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1426b18d0 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);


struct Elem_1426a6a60 {
    unsigned long long storage[6140];
    void bnet_UgcContent_dtor();
    ~Elem_1426a6a60() { bnet_UgcContent_dtor(); }
};
typedef Elem_1426a6a60 Element;
static_assert(sizeof(Element) == 0xbfe0, "object stride");
struct ElementAllocator {};
struct MoveTag {};
Element* std_Uninit_move_12(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return std_Uninit_move_12(begin, end, out, alloc, nullptr, tag);
}
struct Vector_1426b18d0 {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate_5(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_1426b18d0::std_vector_Reallocate_5(size_t count) {
    Element* replacement = static_cast<Element*>(impl_Memory_s_allocator(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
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
}   // namespace f4m_1426b18d0

// @f4 0x1426b19b0
// ?_Reallocate@?$vector@VUgcNotification@bnet@@V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1426b19c0 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);


struct Elem_1426a6ac0 {
    unsigned long long storage[64];
    void bnet_UgcNotification_dtor();
    ~Elem_1426a6ac0() { bnet_UgcNotification_dtor(); }
};
typedef Elem_1426a6ac0 Element;
static_assert(sizeof(Element) == 0x200, "object stride");
struct ElementAllocator {};
struct MoveTag {};
Element* std_Uninit_move_13(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return std_Uninit_move_13(begin, end, out, alloc, nullptr, tag);
}
struct Vector_1426b19c0 {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate_6(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_1426b19c0::std_vector_Reallocate_6(size_t count) {
    Element* replacement = static_cast<Element*>(impl_Memory_s_allocator(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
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
}   // namespace f4m_1426b19c0

// @f4 0x1426b1a80
// ?_Reallocate@?$vector@VUgcReleaseNote@bnet@@V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1426b1a90 {
// src: reasoned (VS2012 std::vector<T>::_Reallocate, in this unit)
// Grows the storage of a vector of 0x330-byte elements: moves the elements into a new block from the
// unit's allocation hook, destroys the old ones and frees the old block.

extern void* (*impl_Memory_s_allocator)(size_t aSize);   // the unit's allocation hook
extern void (*DAT_1465a34c0)(void* apBlock);    // the unit's free hook

// A 0x330-byte element of the vector; destroyed by bnet_UgcReleaseNote_dtor.
struct Element
{
    char data[0x330];
};

void bnet_UgcReleaseNote_dtor(Element* apItem);

struct _Nonscalar_ptr_iterator_tag
{
};

// The allocator of the vector, forwarding to the hooks.
struct ElementAllocator
{
    Element* allocate(size_t aCount) { return (Element*)impl_Memory_s_allocator(aCount * sizeof(Element)); }
    void deallocate(Element* apBlock, size_t) { DAT_1465a34c0(apBlock); }
    void destroy(Element* apItem)
    {
        if (apItem)
            bnet_UgcReleaseNote_dtor(apItem);
    }
};

inline _Nonscalar_ptr_iterator_tag _Ptr_cat(Element*&, Element*&)
{
    _Nonscalar_ptr_iterator_tag _Cat;
    return _Cat;
}

// std::_Uninit_move<Element*, Element*, ElementAllocator, Element>
Element* std_Uninit_move_8(Element* _First, Element* _Last, Element* _Dest,
                            ElementAllocator& _Al, Element* _Valty, _Nonscalar_ptr_iterator_tag _Tag);

class ElementVector
{
public:
    void _Reallocate(size_t _Count);

    void _Destroy(Element* _First, Element* _Last)
    {
        ElementAllocator _Al;
        for (; _First != _Last; ++_First)
            _Al.destroy(_First);
    }

    Element* _Myfirst;   // 00
    Element* _Mylast;    // 08
    Element* _Myend;     // 10
};

void ElementVector::_Reallocate(size_t _Count)
{
    ElementAllocator _Al;
    Element* _Ptr = _Al.allocate(_Count);

    try {
        std_Uninit_move_8(_Myfirst, _Mylast, _Ptr, _Al, (Element*)0, _Ptr_cat(_Myfirst, _Ptr));
    } catch (...) {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }

    size_t _Size = _Mylast - _Myfirst;
    if (_Myfirst != 0) {
        _Destroy(_Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }

    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace f4m_1426b1a90

// @f4 0x1426b1b70
// ?_Reserve@?$vector@VPrice@VCCS@bnet@@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@std@@IEAAX_K@Z
namespace f4m_1426b1b80 {
// std::vector<bnet::VCCS::Price,bnet::_impl::StdAllocator<bnet::VCCS::Price>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector {
    // bnet::VCCS::Price,bnet::_impl::StdAllocator<bnet::VCCS::Price>: 1808 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[1808];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to_7(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate_3(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_3(std_vector_Grow_to_7(size() + count));
    }
}
}   // namespace f4m_1426b1b80

// @f4 0x1426b1c10
// ?_Reserve@?$vector@VUgcAuthor@bnet@@V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1426b1c20 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b4590 {
    char data[0x48];
};
struct Vector_1426b4590 {
    Element_1426b4590* first;
    Element_1426b4590* last;
    Element_1426b4590* end;
};
size_t std_vector_Grow_to_9(Vector_1426b4590* vector, size_t count);
void std_vector_Reallocate_7(Vector_1426b4590* vector, size_t capacity);

// Makes room for count more 0x48-byte elements (growth from std_vector_Grow_to_9, reallocation by std_vector_Reallocate_7).
void std_vector_Reserve_3(Vector_1426b4590* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x38E38E38E38E38E - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_7(vector, std_vector_Grow_to_9(vector, size + count));
    }
}
}   // namespace f4m_1426b1c20

// @f4 0x1426b1cb0
// ?_Reserve@?$vector@VUgcComment@bnet@@V?$StdAllocator@VUgcComment@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1426b1cc0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b45e0 {
    char data[0x4a0];
};
struct Vector_1426b45e0 {
    Element_1426b45e0* first;
    Element_1426b45e0* last;
    Element_1426b45e0* end;
};
size_t std_vector_Grow_to_10(Vector_1426b45e0* vector, size_t count);
void std_vector_Reallocate_4(Vector_1426b45e0* vector, size_t capacity);

// Makes room for count more 0x4a0-byte elements (growth from std_vector_Grow_to_10, reallocation by std_vector_Reallocate_4).
void std_vector_Reserve_4(Vector_1426b45e0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x3759F22983759F - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_4(vector, std_vector_Grow_to_10(vector, size + count));
    }
}
}   // namespace f4m_1426b1cc0

// @f4 0x1426b1d50
// ?_Reserve@?$vector@VUgcContent@bnet@@V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1426b1d60 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b4630 {
    char data[0xbfe0];
};
struct Vector_1426b4630 {
    Element_1426b4630* first;
    Element_1426b4630* last;
    Element_1426b4630* end;
};
size_t std_vector_Grow_to_11(Vector_1426b4630* vector, size_t count);
void std_vector_Reallocate_5(Vector_1426b4630* vector, size_t capacity);

// Makes room for count more 0xbfe0-byte elements (growth from std_vector_Grow_to_11, reallocation by std_vector_Reallocate_5).
void std_vector_Reserve_5(Vector_1426b4630* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x1558E42606566 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_5(vector, std_vector_Grow_to_11(vector, size + count));
    }
}
}   // namespace f4m_1426b1d60

// @f4 0x1426b1df0
// ?_Reserve@?$vector@VUgcNotification@bnet@@V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1426b1e00 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b48b0 {
    char data[0x200];
};
struct Vector_1426b48b0 {
    Element_1426b48b0* first;
    Element_1426b48b0* last;
    Element_1426b48b0* end;
};
void std_vector_Reallocate_6(Vector_1426b48b0* vector, size_t capacity);

// The capacity to grow to for count elements (half again, at least count).
inline size_t GrowTo_1426b1e00(const Vector_1426b48b0* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0x7FFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}

// Makes room for count more 0x200-byte elements (reallocation by std_vector_Reallocate_6).
void std_vector_Reserve_6(Vector_1426b48b0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x7FFFFFFFFFFFFF - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_6(vector, GrowTo_1426b1e00(vector, size + count));
    }
}
}   // namespace f4m_1426b1e00

// @f4 0x1426b1e80
// ?_Reserve@?$vector@VUgcReleaseNote@bnet@@V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1426b1e90 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b48f0 {
    char data[0x330];
};
struct Vector_1426b48f0 {
    Element_1426b48f0* first;
    Element_1426b48f0* last;
    Element_1426b48f0* end;
};
size_t std_vector_Grow_to_8(Vector_1426b48f0* vector, size_t count);
void std_vector_Reallocate_8(Vector_1426b48f0* vector, size_t capacity);

// Makes room for count more 0x330-byte elements (growth from std_vector_Grow_to_8, reallocation by std_vector_Reallocate_8).
void std_vector_Reserve_7(Vector_1426b48f0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x50505050505050 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_8(vector, std_vector_Grow_to_8(vector, size + count));
    }
}
}   // namespace f4m_1426b1e90

// @f4 0x1426b20b0
// ?_Xlen@?$vector@VMediaImage@bnet@@V?$StdAllocator@VMediaImage@bnet@@@_impl@2@@std@@IEBAXXZ
namespace f4m_1426b20c0 {
// std_vector_Xlen: std::vector length overflow: throws "vector<T> too long".

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1426b20c0

// @f4 0x1426b20d0
// ?_Xlen@?$vector@VMediaImageFile@bnet@@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@@std@@IEBAXXZ
namespace f4m_1426b20e0 {
// std_vector_Xlen_2: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_2()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1426b20e0

// @f4 0x1426b20f0
// ?_Xlen@?$vector@VMediaLink@bnet@@V?$StdAllocator@VMediaLink@bnet@@@_impl@2@@std@@IEBAXXZ
namespace f4m_1426b2100 {
// std_vector_Xlen_3: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_3()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1426b2100

// @f4 0x1426b2110
// ?_Xlen@?$vector@VUgcAuthor@bnet@@V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@std@@IEBAXXZ
namespace f4m_1426b2120 {
// std_vector_Xlen_4: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_4()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1426b2120

// @f4 0x1426b2130
// ?_Xlen@?$vector@VUgcComment@bnet@@V?$StdAllocator@VUgcComment@bnet@@@_impl@2@@std@@IEBAXXZ
namespace f4m_1426b2140 {
// std_vector_Xlen_5: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_5()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1426b2140

// @f4 0x1426b2150
// ?_Xlen@?$vector@VUgcContent@bnet@@V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@std@@IEBAXXZ
namespace f4m_1426b2160 {
// std_vector_Xlen_6: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_6()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1426b2160

// @f4 0x1426b2170
// ?_Xlen@?$vector@VUgcNotification@bnet@@V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@std@@IEBAXXZ
namespace f4m_1426b2180 {
// std_vector_Xlen_7: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_7()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1426b2180

// @f4 0x1426b2190
// ?_Xlen@?$vector@VUgcReleaseNote@bnet@@V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@2@@std@@IEBAXXZ
namespace f4m_1426b21a0 {
// std_vector_Xlen_8: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_8()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1426b21a0

// @f4 0x1426b2370
// ?append@?$FixedString@D$0BE@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_1426b2380 {
void detail_FixedString_Append_2(void* apThis);

void* detail_FixedString_append(void* apThis)
{
	detail_FixedString_Append_2(apThis);
	return apThis;
}
}   // namespace f4m_1426b2380

// @f4 0x1426b2390
// ?append@?$FixedString@D$0CAA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_1426b23a0 {
void detail_FixedString_Append_3(void* apThis);

void* detail_FixedString_append_2(void* apThis)
{
	detail_FixedString_Append_3(apThis);
	return apThis;
}
}   // namespace f4m_1426b23a0

// @f4 0x1426b23b0
// ?append@?$FixedString@D$0CB@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_1426b23c0 {
void detail_FixedString_Append_4(void* apThis);

void* detail_FixedString_append_3(void* apThis)
{
	detail_FixedString_Append_4(apThis);
	return apThis;
}
}   // namespace f4m_1426b23c0

// @f4 0x1426b23d0
// ?append@?$FixedString@D$0EB@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_1426b23e0 {
void detail_FixedString_Append_6(void* apThis);

void* detail_FixedString_append_4(void* apThis)
{
	detail_FixedString_Append_6(apThis);
	return apThis;
}
}   // namespace f4m_1426b23e0

// @f4 0x1426b23f0
// ?append@?$FixedString@D$0O@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_1426b2400 {
void detail_FixedString_Append_7(void* apThis);

void* detail_FixedString_append_5(void* apThis)
{
	detail_FixedString_Append_7(apThis);
	return apThis;
}
}   // namespace f4m_1426b2400

// @f4 0x1426b2bf0
// ?construct@?$StdAllocator@VMediaImage@bnet@@@_impl@bnet@@QEAAXPEAVMediaImage@3@$$QEAV43@@Z
namespace f4m_1426b2c00 {
// impl_StdAllocator_construct: allocator construct of a (FixedString, vector) pair by move
struct FixedString_1426a9130
{
    FixedString_1426a9130(FixedString_1426a9130&& arOther);
    ~FixedString_1426a9130();
    char data[0x68];
};

struct VectorVal_1426b2c00
{
    VectorVal_1426b2c00() : pAlloc(0), pFirst(0), pLast(0) {}
    ~VectorVal_1426b2c00();
    void* pAlloc;
    void* pFirst;
    void* pLast;
};

struct Vector_1426b2c00 : VectorVal_1426b2c00
{
    Vector_1426b2c00(Vector_1426b2c00&& arOther) : pEnd(0)
    {
        impl_FixedVector_op_assign(arOther);
    }
    void impl_FixedVector_op_assign(Vector_1426b2c00& arOther); // _Assign_rv

    void* pEnd;
};

struct Pair_1426b2c00
{
    Pair_1426b2c00(Pair_1426b2c00&& arOther) : first(std::move(arOther.first)), second(std::move(arOther.second)) {}
    FixedString_1426a9130 first;   // +0x00
    Vector_1426b2c00 second;       // +0x68
};

struct Allocator_1426b2c00
{
    void impl_StdAllocator_construct(Pair_1426b2c00* apWhere, Pair_1426b2c00&& arValue);
};

void Allocator_1426b2c00::impl_StdAllocator_construct(Pair_1426b2c00* apWhere, Pair_1426b2c00&& arValue)
{
    ::new ((void*)apWhere) Pair_1426b2c00(std::move(arValue));
}
}   // namespace f4m_1426b2c00

// @f4 0x1426b2c60
// ?construct@?$StdAllocator@VMediaImageFile@bnet@@@_impl@bnet@@QEAAXPEAVMediaImageFile@3@$$QEAV43@@Z
namespace f4m_1426b2c70 {
// src: PC_PDB_2019 0x1426b2c70 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_MediaImageFile_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_MediaImageFile_ctor(this, &other); }
};

void impl_StdAllocator_construct_2(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_1426b2c70

// @f4 0x1426b2c90
// ?construct@?$StdAllocator@VMediaImageFile@bnet@@@_impl@bnet@@QEAAXPEAVMediaImageFile@3@AEBV43@@Z
namespace f4m_1426b2ca0 {
// src: placeholder name impl_StdAllocator_construct_3 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_MediaImageFile_ctor_2(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_MediaImageFile_ctor_2(this, &other); }
};

void impl_StdAllocator_construct_3(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426b2ca0

// @f4 0x1426b2cc0
// ?construct@?$StdAllocator@VMediaLink@bnet@@@_impl@bnet@@QEAAXPEAVMediaLink@3@$$QEAV43@@Z
namespace f4m_1426b2cd0 {
// std::allocator-style construct: copy-constructs a bnet value in place.
void detail_FixedString_ctor_3(void* self, const void* other); // copy-constructs the base part
void detail_FixedString_ctor_2(void* self, const void* other);  // copy-constructs the member

struct Base_1426b2cd0
{
    char data[0x68];
    Base_1426b2cd0(const Base_1426b2cd0& other) { detail_FixedString_ctor_3(this, &other); }
    ~Base_1426b2cd0();
};

struct Member_1426b2cd0
{
    void* data[2];
    Member_1426b2cd0(const Member_1426b2cd0& other) { detail_FixedString_ctor_2(this, &other); }
    ~Member_1426b2cd0();
};

struct Value_1426b2cd0 : Base_1426b2cd0
{
    int value;
    Member_1426b2cd0 member;
    Value_1426b2cd0(const Value_1426b2cd0& other) : Base_1426b2cd0(other), value(other.value), member(other.member)
    {
    }
};

struct Allocator_1426b2cd0
{
    void impl_StdAllocator_construct_4(Value_1426b2cd0* p, const Value_1426b2cd0& value);
};

void Allocator_1426b2cd0::impl_StdAllocator_construct_4(Value_1426b2cd0* p, const Value_1426b2cd0& value)
{
    ::new ((void*)p) Value_1426b2cd0(value);
}
}   // namespace f4m_1426b2cd0

// @f4 0x1426b2d20
// ?construct@?$StdAllocator@VPrice@VCCS@bnet@@@_impl@bnet@@QEAAXPEAVPrice@VCCS@3@$$QEAV453@@Z
namespace f4m_1426b2d30 {
// src: placeholder name impl_StdAllocator_construct_5 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void VCCS_Price_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { VCCS_Price_ctor(this, &other); }
};

void impl_StdAllocator_construct_5(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426b2d30

// @f4 0x1426b2d50
// ?construct@?$StdAllocator@VUgcAuthor@bnet@@@_impl@bnet@@QEAAXPEAVUgcAuthor@3@$$QEAV43@@Z
namespace f4m_1426b2d60 {
// src: PC_PDB_2019 0x1426b2d60 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void detail_FixedString_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { detail_FixedString_ctor(this, &other); }
};

void impl_StdAllocator_construct_6(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_1426b2d60

// @f4 0x1426b2d80
// ?construct@?$StdAllocator@VUgcComment@bnet@@@_impl@bnet@@QEAAXPEAVUgcComment@3@$$QEAV43@@Z
namespace f4m_1426b2d90 {
// src: placeholder name impl_StdAllocator_construct_7 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_UgcComment_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_UgcComment_ctor(this, &other); }
};

void impl_StdAllocator_construct_7(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426b2d90

// @f4 0x1426b2db0
// ?construct@?$StdAllocator@VUgcContent@bnet@@@_impl@bnet@@QEAAXPEAVUgcContent@3@$$QEAV43@@Z
namespace f4m_1426b2dc0 {
// src: PC_PDB_2019 0x1426b2dc0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_UgcContent_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_UgcContent_ctor(this, &other); }
};

void impl_StdAllocator_construct_8(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_1426b2dc0

// @f4 0x1426b2de0
// ?construct@?$StdAllocator@VUgcNotification@bnet@@@_impl@bnet@@QEAAXPEAVUgcNotification@3@$$QEAV43@@Z
namespace f4m_1426b2df0 {
// src: placeholder name impl_StdAllocator_construct_9 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_UgcNotification_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_UgcNotification_ctor(this, &other); }
};

void impl_StdAllocator_construct_9(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426b2df0

// @f4 0x1426b2e10
// ?construct@?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@bnet@@QEAAXPEAVUgcReleaseNote@3@$$QEAV43@@Z
namespace f4m_1426b2e20 {
void bnet_UgcReleaseNote_ctor(void* self, void* arg);

class T
{
public:
    T(void* arg, T* target)
    {
        if (target)
            bnet_UgcReleaseNote_ctor(this, arg);
    }
};

// src: PC_PDB_2019 0x1426b2e20
void impl_StdAllocator_construct_10(void* self, T* dst, void* arg)
{
    new (dst) T(arg, dst);
}
}   // namespace f4m_1426b2e20

// @f4 0x1426b33e0
// ?format@?$FixedString@D$09$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBDZZ
namespace f4m_1426b33f0 {
void detail_FixedString_vFormat(void* apThis, const char* apFormat, va_list aArgs);

void* detail_FixedString_format(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	detail_FixedString_vFormat(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_1426b33f0

// @f4 0x1426b3650
// ?push_back@?$FixedVector@PEBVElementNode@bnet@@$09$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAAX$$QEAPEBVElementNode@3@@Z
namespace f4m_1426b3660 {
extern void impl_FixedVector_CopyStaticToDynamic(void* self, uint64_t newCap);
extern void std_vector_push_back_2(void* self, const uint64_t* val);

void impl_FixedVector_push_back(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0xa) {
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
}   // namespace f4m_1426b3660

// @f4 0x1426b36d0
// ?push_back@?$FixedVector@PEBVElementNode@bnet@@$0BA@$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAAX$$QEAPEBVElementNode@3@@Z
namespace f4m_1426b36e0 {
extern void impl_FixedVector_CopyStaticToDynamic_4(void* self, uint64_t newCap);
extern void std_vector_push_back_2(void* self, const uint64_t* val);

void impl_FixedVector_push_back_2(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x10) {
            impl_FixedVector_CopyStaticToDynamic_4(self, nextCount);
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
}   // namespace f4m_1426b36e0

// @f4 0x1426b3750
// ?push_back@?$FixedVector@PEBVElementNode@bnet@@$0BE@$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAAX$$QEAPEBVElementNode@3@@Z
namespace f4m_1426b3760 {
extern void impl_FixedVector_CopyStaticToDynamic_5(void* self, uint64_t newCap);
extern void std_vector_push_back_2(void* self, const uint64_t* val);

void impl_FixedVector_push_back_3(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x14) {
            impl_FixedVector_CopyStaticToDynamic_5(self, nextCount);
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
}   // namespace f4m_1426b3760

// @f4 0x1426b37d0
// ?push_back@?$FixedVector@PEBVElementNode@bnet@@$0BJ@$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAAX$$QEAPEBVElementNode@3@@Z
namespace f4m_1426b37e0 {
// impl_FixedVector_push_back_4: push_back on a vector with 25 inline slots. While the heap vector is unused, the
// value goes into the inline slots; when they run out, the contents move to the heap vector,
// which then takes the value and defines the count.

struct InlineVector
{
    void impl_FixedVector_push_back_4(void* const& a_value);
    void impl_FixedVector_CopyStaticToDynamic_6(uint64_t a_count);
    void std_vector_push_back_2(void* const& a_value);

    void** first;
    void** last;
    void** end;
    uint64_t count;
    void* inlineSlots[25];
};

void InlineVector::impl_FixedVector_push_back_4(void* const& a_value)
{
    if (first == last) {
        uint64_t newCount = count + 1;
        if (newCount > 25) {
            impl_FixedVector_CopyStaticToDynamic_6(newCount);
            std_vector_push_back_2(a_value);
        } else {
            new (&inlineSlots[newCount - 1]) void*(a_value);
            ++count;
            return;
        }
    } else {
        std_vector_push_back_2(a_value);
    }
    count = last - first;
}
}   // namespace f4m_1426b37e0

// @f4 0x1426b3850
// ?push_back@?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bn
namespace f4m_1426b3860 {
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
typedef bnet::_impl::FixedString<128,true,true,bnet::_impl::StdAllocator<char> > Element;

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class DynamicStrings {
public:
    void std_vector_push_back_3(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class DynArray_1426affa0 {
public:
    void MigrateToDynamic(size_t capacity);
    void push_back(Element&& item);
private:
    DynamicStrings dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[16];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void DynArray_1426affa0::push_back(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.std_vector_push_back_3(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 16) {
            MigrateToDynamic(required);
            dynamic.std_vector_push_back_3(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace f4m_1426b3860

// @f4 0x1426b3910
// ?push_back@?$FixedVector@VJsonSubString@bnet@@$09$00V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@_impl@bnet@@QEAAXAEBVJsonSubString@3@@Z
namespace f4m_1426b3920 {
// A 16-byte item.  src: reasoned name
struct PairItem {
    void* first;
    void* second;
};

// Appends to the heap part of a small vector.  src: reasoned name
void std_vector_push_back_4(void* vector, const PairItem* item);

// A vector that keeps up to 10 items inline and moves to the heap once they no longer fit.  src: reasoned name
struct SmallPairVector_1426b3920 {
    PairItem* begin;
    PairItem* end;
    PairItem* capacityEnd;
    size_t count;
    PairItem inlineItems[10];

    void impl_FixedVector_CopyStaticToDynamic_2(size_t needed);
    void impl_FixedVector_push_back_5(const PairItem* item);
};

// Appends an item, inline while there is room, otherwise on the heap.
void SmallPairVector_1426b3920::impl_FixedVector_push_back_5(const PairItem* item)
{
    if (begin == end) {
        size_t needed = count + 1;
        if (needed > 10) {
            impl_FixedVector_CopyStaticToDynamic_2(needed);
            std_vector_push_back_4(this, item);
            count = end - begin;
        } else {
            new (&inlineItems[needed - 1]) PairItem(*item);
            ++count;
        }
    } else {
        std_vector_push_back_4(this, item);
        count = end - begin;
    }
}
}   // namespace f4m_1426b3920

// @f4 0x1426b3990
// ?push_back@?$FixedVector@VPrice@VCCS@bnet@@$07$00V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@_impl@bnet@@QEAAX$$QEAVPrice@VCCS@3@@Z
namespace f4m_1426b39a0 {
struct Item_1426b3df0 {
    unsigned __int64 storage[226];
    Item_1426b3df0(const Item_1426b3df0& source);
};
void VCCS_Price_ctor(Item_1426b3df0*, const Item_1426b3df0*);
inline Item_1426b3df0::Item_1426b3df0(const Item_1426b3df0& source) { VCCS_Price_ctor(this,&source); }
typedef Item_1426b3df0 Element;

template<class T> static void ConstructAt(T* destination, const Element& item) {
    new (destination) T(item);
}
class bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector {
public:
    void push_back(const Element& item);
    Element* first;
    Element* last;
    Element* limit;
};
class InlinePriceVector {
public:
    void impl_FixedVector_CopyStaticToDynamic_7(size_t capacity);
    void push_back(const Element& item);
private:
    bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[8];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void InlinePriceVector::push_back(const Element& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.push_back(item);
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 8) {
            impl_FixedVector_CopyStaticToDynamic_7(required);
            dynamic.push_back(item);
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), item);
            ++count;
        }
    }
}
}   // namespace f4m_1426b39a0

// @f4 0x1426b3a50
// ?push_back@?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@QEAAX$$QEAVUgcAuthor@3@@Z
namespace f4m_1426b3a60 {
struct FixedString_1426a90a0 {
    char* first;
    char* last;
    char* limit;
    size_t size;
    char local[40];
    FixedString_1426a90a0(FixedString_1426a90a0&& source);
};
typedef FixedString_1426a90a0 Element;

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class DynamicStrings {
public:
    void std_vector_push_back_5(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class DynArray_1426b0230 {
public:
    void MigrateToDynamic(size_t capacity);
    void push_back(Element&& item);
private:
    DynamicStrings dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[20];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void DynArray_1426b0230::push_back(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.std_vector_push_back_5(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 20) {
            MigrateToDynamic(required);
            dynamic.std_vector_push_back_5(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace f4m_1426b3a60

// @f4 0x1426b3b10
// ?push_back@?$FixedVector@VUgcComment@bnet@@$0BE@$00V?$StdAllocator@VUgcComment@bnet@@@_impl@2@@_impl@bnet@@QEAAX$$QEAVUgcComment@3@@Z
namespace f4m_1426b3b20 {
struct DynArrayItem_1426b3b20;

// Copy-constructs an item (0x4a0 bytes) in place.
void bnet_UgcComment_ctor(DynArrayItem_1426b3b20* item, const DynArrayItem_1426b3b20& other);

// Item kept by the array: 0x4a0 bytes with a user copy constructor.
struct DynArrayItem_1426b3b20
{
    DynArrayItem_1426b3b20(const DynArrayItem_1426b3b20& other) { bnet_UgcComment_ctor(this, other); }

    char data[0x4a0];    // contents not used here
};

// Appends to the heap vector (std::vector<item>::push_back).
void std_vector_push_back_6(void* vector, const DynArrayItem_1426b3b20& item);

// Small-buffer array: up to 20 items live inline; past that they move to a heap vector.
class DynArray_1426b0310
{
public:
    void MigrateToDynamic(unsigned __int64 newCount);
    void PushBack(const DynArrayItem_1426b3b20& item);

    DynArrayItem_1426b3b20* first;     // 00 heap vector (empty while the items are inline)
    DynArrayItem_1426b3b20* last;      // 08
    DynArrayItem_1426b3b20* end;       // 10
    unsigned __int64 count;            // 18
    DynArrayItem_1426b3b20 local[20];  // 20
};

// Adds one item: to the heap vector when already migrated, migrating first when the inline buffer is full.
void DynArray_1426b0310::PushBack(const DynArrayItem_1426b3b20& item)
{
    if (first != last) {
        std_vector_push_back_6(this, item);
        count = last - first;
    } else {
        unsigned __int64 newCount = count + 1;
        if (newCount > 20) {
            MigrateToDynamic(newCount);
            std_vector_push_back_6(this, item);
            count = last - first;
        } else {
            DynArrayItem_1426b3b20* slot = &local[newCount - 1];
            new (slot) DynArrayItem_1426b3b20(item);
            ++count;
        }
    }
}
}   // namespace f4m_1426b3b20

// @f4 0x1426b3bd0
// ?push_back@?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@QEAAX$$QEAVUgcContent@3@@Z
namespace f4m_1426b3be0 {
struct Item_1426b4060 {
    unsigned __int64 storage[6140];
    void bnet_UgcContent_ctor(const Item_1426b4060& source);
    Item_1426b4060(const Item_1426b4060& source) { bnet_UgcContent_ctor(source); }
};
typedef Item_1426b4060 Element;

template<class T> static void ConstructAt(T* destination, const Element& item) {
    new (destination) T(item);
}
class Vec_1426b4060 {
public:
    void push_back(const Element& item);
    Element* first;
    Element* last;
    Element* limit;
};
class DynArray_1426b03f0 {
public:
    void MigrateToDynamic(size_t capacity);
    void push_back(const Element& item);
private:
    Vec_1426b4060 dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[25];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void DynArray_1426b03f0::push_back(const Element& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.push_back(item);
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 25) {
            MigrateToDynamic(required);
            dynamic.push_back(item);
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), item);
            ++count;
        }
    }
}
}   // namespace f4m_1426b3be0

// @f4 0x1426b3c90
// ?push_back@?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@QEAAX$$QEAVUgcNotification@3@@Z
namespace f4m_1426b3ca0 {
struct Entry {
    unsigned long long storage[64];
    void bnet_UgcNotification_ctor(Entry& source);
    Entry(Entry&& source) { bnet_UgcNotification_ctor(source); }
};
static_assert(sizeof(Entry) == 512, "record stride");
typedef Entry Element;

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class DynamicEntries {
public:
    void std_vector_push_back_7(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class InlineEntries {
public:
    void impl_FixedVector_CopyStaticToDynamic_8(size_t capacity);
    void impl_FixedVector_push_back_6(Element&& item);
private:
    DynamicEntries dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[20];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void InlineEntries::impl_FixedVector_push_back_6(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.std_vector_push_back_7(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 20) {
            impl_FixedVector_CopyStaticToDynamic_8(required);
            dynamic.std_vector_push_back_7(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace f4m_1426b3ca0

// @f4 0x1426b3d20
// ?push_back@?$FixedVector@VUgcReleaseNote@bnet@@$09$00V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@2@@_impl@bnet@@QEAAX$$QEAVUgcReleaseNote@3@@Z
namespace f4m_1426b3d30 {
struct Item_1426b41f0 {
    unsigned __int64 storage[102];
    void bnet_UgcReleaseNote_ctor(const Item_1426b41f0& source);
    Item_1426b41f0(const Item_1426b41f0& source) { bnet_UgcReleaseNote_ctor(source); }
};
typedef Item_1426b41f0 Element;

template<class T> static void ConstructAt(T* destination, const Element& item) {
    new (destination) T(item);
}
class Vec_1426b41f0 {
public:
    void push_back(const Element& item);
    Element* first;
    Element* last;
    Element* limit;
};
class DynArray_1426b0590 {
public:
    void MigrateToDynamic(size_t capacity);
    void push_back(const Element& item);
private:
    Vec_1426b41f0 dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[10];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void DynArray_1426b0590::push_back(const Element& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.push_back(item);
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 10) {
            MigrateToDynamic(required);
            dynamic.push_back(item);
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), item);
            ++count;
        }
    }
}
}   // namespace f4m_1426b3d30

// @f4 0x1426b3de0
// ?push_back@?$vector@VPrice@VCCS@bnet@@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@std@@QEAAX$$QEAVPrice@VCCS@bnet@@@Z
namespace f4m_1426b3df0 {
// src: PDB 1.10.155

struct Item_1426b3df0;
void VCCS_Price_ctor(Item_1426b3df0* dst, const Item_1426b3df0* src);

struct Item_1426b3df0 {
    uint8_t unk00[0x710];
    Item_1426b3df0(const Item_1426b3df0& o) { VCCS_Price_ctor(this, &o); }
};

struct bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector {
    Item_1426b3df0* _Myfirst;
    Item_1426b3df0* _Mylast;
    Item_1426b3df0* _Myend;
    void _Reserve(size_t _Count);
    void construct(Item_1426b3df0* _Ptr, const Item_1426b3df0& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_1426b3df0(_Val);
    }
    void push_back(const Item_1426b3df0& _Val);
};

void bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector::push_back(const Item_1426b3df0& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        const Item_1426b3df0& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace f4m_1426b3df0

// @f4 0x1426b3eb0
// ?push_back@?$vector@VUgcAuthor@bnet@@V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@std@@QEAAX$$QEAVUgcAuthor@bnet@@@Z
namespace f4m_1426b3ec0 {
// src: reasoned. std::vector<bnet::_impl::FixedString<40, true, true, StdAllocator<char> > >::push_back(T&&) as
// VS2012 writes it: when the moved element lives inside the vector itself, its index is kept across the grow.
// The vector's std:: member cannot be instantiated in the unit, so it is written over the vector's three pointers.

// Bethesda.net fixed-capacity string with heap overflow (0x48 bytes); its move constructor is bound by this name.
struct FixedString_1426a90a0
{
    FixedString_1426a90a0(FixedString_1426a90a0&& other);

    char* m_heapFirst;      // 00
    char* m_heapLast;       // 08
    char* m_heapEnd;        // 10
    size_t m_length;        // 18
    char m_local[40];       // 20
};

struct FixedStringVector_1426b3ec0
{
    FixedString_1426a90a0* m_first;     // 00
    FixedString_1426a90a0* m_last;      // 08
    FixedString_1426a90a0* m_end;       // 10
};

// std::vector<...>::_Reserve(count)
void std_vector_Reserve_3(FixedStringVector_1426b3ec0* self, size_t count);

inline void ConstructFixedString(FixedString_1426a90a0* p, FixedString_1426a90a0&& value)
{
    void* where = p;
    ::new (where) FixedString_1426a90a0(static_cast<FixedString_1426a90a0&&>(value));
}

void std_vector_push_back_5(FixedStringVector_1426b3ec0* self, FixedString_1426a90a0&& value)
{
    if (&value < self->m_last && self->m_first <= &value)
    {
        size_t index = &value - self->m_first;
        if (self->m_last == self->m_end)
            std_vector_Reserve_3(self, 1);
        ConstructFixedString(self->m_last, static_cast<FixedString_1426a90a0&&>(self->m_first[index]));
        ++self->m_last;
    }
    else
    {
        if (self->m_last == self->m_end)
            std_vector_Reserve_3(self, 1);
        ConstructFixedString(self->m_last, static_cast<FixedString_1426a90a0&&>(value));
        ++self->m_last;
    }
}
}   // namespace f4m_1426b3ec0

// @f4 0x1426b3f80
// ?push_back@?$vector@VUgcComment@bnet@@V?$StdAllocator@VUgcComment@bnet@@@_impl@2@@std@@QEAAX$$QEAVUgcComment@bnet@@@Z
namespace f4m_1426b3f90 {
// src: PDB 1.10.155

struct Item_1426b3f90;
void bnet_UgcComment_ctor(Item_1426b3f90* dst, const Item_1426b3f90* src);
void std_vector_Reserve_4(void* self, size_t count);

struct Item_1426b3f90 {
    uint8_t unk00[0x4a0];
    Item_1426b3f90(const Item_1426b3f90& o) { bnet_UgcComment_ctor(this, &o); }
};

struct Vec_1426b3f90 {
    Item_1426b3f90* _Myfirst;
    Item_1426b3f90* _Mylast;
    Item_1426b3f90* _Myend;

    void construct(Item_1426b3f90* _Ptr, const Item_1426b3f90& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_1426b3f90(_Val);
    }
    void push_back(const Item_1426b3f90& _Val);
};

void Vec_1426b3f90::push_back(const Item_1426b3f90& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            std_vector_Reserve_4(this, 1);
        }
        const Item_1426b3f90& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            std_vector_Reserve_4(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace f4m_1426b3f90

// @f4 0x1426b4050
// ?push_back@?$vector@VUgcContent@bnet@@V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@std@@QEAAX$$QEAVUgcContent@bnet@@@Z
namespace f4m_1426b4060 {
// src: PDB 1.10.155

struct Item_1426b4060;
void bnet_UgcContent_ctor(Item_1426b4060* dst, const Item_1426b4060* src);
void std_vector_Reserve_5(void* self, size_t count);

struct Item_1426b4060 {
    uint8_t unk00[0xbfe0];
    Item_1426b4060(const Item_1426b4060& o) { bnet_UgcContent_ctor(this, &o); }
};

struct Vec_1426b4060 {
    Item_1426b4060* _Myfirst;
    Item_1426b4060* _Mylast;
    Item_1426b4060* _Myend;

    void construct(Item_1426b4060* _Ptr, const Item_1426b4060& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_1426b4060(_Val);
    }
    void push_back(const Item_1426b4060& _Val);
};

void Vec_1426b4060::push_back(const Item_1426b4060& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            std_vector_Reserve_5(this, 1);
        }
        const Item_1426b4060& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            std_vector_Reserve_5(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace f4m_1426b4060

// @f4 0x1426b4130
// ?push_back@?$vector@VUgcNotification@bnet@@V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@std@@QEAAX$$QEAVUgcNotification@bnet@@@Z
namespace f4m_1426b4140 {
// A 512-byte record with an out-of-line copy constructor.
struct Record_FUN_1426aa010 {
    Record_FUN_1426aa010(const Record_FUN_1426aa010& other);

    char data[0x200];
};

// A growable array of records laid out like the standard library's vector.
class RecordVector {
public:
    void std_vector_Reserve_6(size_t count);   // grows the buffer by at least count elements
    void std_vector_push_back_7(const Record_FUN_1426aa010& val);

    static void Construct(Record_FUN_1426aa010* ptr, const Record_FUN_1426aa010& val)
    {
        ::new ((void*)ptr) Record_FUN_1426aa010(val);
    }

    bool Inside(const Record_FUN_1426aa010* ptr) const { return ptr < last && first <= ptr; }

    Record_FUN_1426aa010* first;
    Record_FUN_1426aa010* last;
    Record_FUN_1426aa010* end;
};

// Appends a copy of val, which may itself be an element of this array.
void RecordVector::std_vector_push_back_7(const Record_FUN_1426aa010& val)
{
    if (Inside(&val)) {
        size_t idx = &val - first;
        if (last == end)
            std_vector_Reserve_6(1);
        Construct(last, first[idx]);
        ++last;
    } else {
        if (last == end)
            std_vector_Reserve_6(1);
        Construct(last, val);
        ++last;
    }
}
}   // namespace f4m_1426b4140

// @f4 0x1426b41e0
// ?push_back@?$vector@VUgcReleaseNote@bnet@@V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@2@@std@@QEAAX$$QEAVUgcReleaseNote@bnet@@@Z
namespace f4m_1426b41f0 {
// src: PDB 1.10.155

struct Item_1426b41f0;
void bnet_UgcReleaseNote_ctor(Item_1426b41f0* dst, const Item_1426b41f0* src);
void std_vector_Reserve_7(void* self, size_t count);

struct Item_1426b41f0 {
    uint8_t unk00[0x330];
    Item_1426b41f0(const Item_1426b41f0& o) { bnet_UgcReleaseNote_ctor(this, &o); }
};

struct Vec_1426b41f0 {
    Item_1426b41f0* _Myfirst;
    Item_1426b41f0* _Mylast;
    Item_1426b41f0* _Myend;

    void construct(Item_1426b41f0* _Ptr, const Item_1426b41f0& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_1426b41f0(_Val);
    }
    void push_back(const Item_1426b41f0& _Val);
};

void Vec_1426b41f0::push_back(const Item_1426b41f0& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            std_vector_Reserve_7(this, 1);
        }
        const Item_1426b41f0& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            std_vector_Reserve_7(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace f4m_1426b41f0

// @f4 0x1426b42c0
// ?reserve@?$FixedString@D$09$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426b42d0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char DAT_1430383c0[];
extern char DAT_14303b180[];
struct Bytes_1426b42d0 {
    char* first;
    char* last;
    char* end;
};
void bnet_Logger_Log(int level, const char* file, const char* message);
void std_vector_Reallocate_9(Bytes_1426b42d0* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0xa.
void detail_FixedString_reserve(Bytes_1426b42d0* bytes, size_t count)
{
    if (count > 0xa) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, DAT_14303b180);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate_9(bytes, count);
        }
    }
}
}   // namespace f4m_1426b42d0

// @f4 0x1426b4350
// ?reserve@?$FixedVector@PEBVElementNode@bnet@@$09$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426b4360 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b4360 {
    char data[0x8];
};
struct Vector_1426b4360 {
    Element_1426b4360* first;
    Element_1426b4360* last;
    Element_1426b4360* end;
};
void std_vector_Reallocate(Vector_1426b4360* vector, size_t count);

// Reserves room for count 0x8-byte elements.
inline void Reserve_1426b4360(Vector_1426b4360* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, count);
    }
}

// Grows the vector when count exceeds its capacity (10 when empty).
void impl_FixedVector_reserve(Vector_1426b4360* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 10;
    if (count > capacity) {
        Reserve_1426b4360(vector, count);
    }
}
}   // namespace f4m_1426b4360

// @f4 0x1426b43b0
// ?reserve@?$FixedVector@PEBVElementNode@bnet@@$0BA@$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426b43c0 {
struct _1426b43c0_Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall std_vector_Reallocate(void* v, size_t n);

struct _1426b43c0_Vec {
    _1426b43c0_Item* first;
    _1426b43c0_Item* last;
    _1426b43c0_Item* end;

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
        size_t minCap = (first != last) ? Cap() : 16;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct _1426b43c0_Helper {
    // src: reasoned name
    static void EnsureVecCap_1426b43c0(_1426b43c0_Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void _1426b43c0_Helper::EnsureVecCap_1426b43c0(_1426b43c0_Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace f4m_1426b43c0

// @f4 0x1426b4410
// ?reserve@?$FixedVector@PEBVElementNode@bnet@@$0BE@$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426b4420 {
extern const char DAT_142c67f50[];  // "vector<T> too long"

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

// Vector-like storage for bnet::ElementNode* (8-byte elements)  // src: reasoned
struct ElementVector
{
    unsigned __int64* first;       // 0x00
    unsigned __int64* last;        // 0x08
    unsigned __int64* capacityEnd; // 0x10
};

// Reallocate the vector to hold at least the requested count  // src: reasoned
extern "C" unsigned __int64 std_vector_Reallocate(ElementVector* self, unsigned __int64 count);

// Reserve: ensure capacity >= count, return current capacity  // src: reasoned
unsigned __int64 impl_FixedVector_reserve_2(ElementVector* self, unsigned __int64 count)
{
    unsigned __int64* first = self->first;
    unsigned __int64 capacity;
    if (first != self->last)
        capacity = (unsigned __int64)(self->capacityEnd - first);
    else
        capacity = 20;

    if (count > capacity)
    {
        capacity = (unsigned __int64)(self->capacityEnd - first);
        if (capacity < count)
        {
            if (count > 0x1FFFFFFFFFFFFFFFULL)
                std::_Xlength_error(DAT_142c67f50);
            return std_vector_Reallocate(self, count);
        }
    }
    return capacity;
}
}   // namespace f4m_1426b4420

// @f4 0x1426b4470
// ?reserve@?$FixedVector@PEBVElementNode@bnet@@$0BJ@$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426b4480 {
struct _1426b4480_Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall std_vector_Reallocate(void* v, size_t n);

struct _1426b4480_Vec {
    _1426b4480_Item* first;
    _1426b4480_Item* last;
    _1426b4480_Item* end;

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
        size_t minCap = (first != last) ? Cap() : 25;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct _1426b4480_Helper {
    // src: reasoned name
    static void EnsureVecCap_1426b4480(_1426b4480_Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void _1426b4480_Helper::EnsureVecCap_1426b4480(_1426b4480_Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace f4m_1426b4480

// @f4 0x1426b44d0
// ?reserve@?$FixedVector@VJsonSubString@bnet@@$09$00V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426b44e0 {
// impl_FixedVector_reserve_3: checks whether a 16-byte-element vector can hold a requested element count,
// growing it through the allocation helper when the capacity is insufficient.

extern "C" void std_vector_Reallocate_2(void* array, size_t count);

namespace std
{
    __declspec(dllimport, noreturn) void __cdecl _Xlength_error(const char* message);
}

struct ElementVector
{
    void* first;
    void* last;
    void* storageEnd;
};

void impl_FixedVector_reserve_3(ElementVector* array, size_t count)
{
    size_t available;
    if (array->first != array->last)
        available = (size_t)(((char*)array->storageEnd - (char*)array->first) >> 4);
    else
        available = 10;

    if (count <= available)
        return;

    size_t capacity = (size_t)(((char*)array->storageEnd - (char*)array->first) >> 4);
    if (capacity >= count)
        return;

    if (count > 0x0FFFFFFFFFFFFFFFULL)
        std::_Xlength_error("vector<T> too long");

    std_vector_Reallocate_2(array, count);
}
}   // namespace f4m_1426b44e0

// @f4 0x1426b4530
// ?reserve@?$FixedVector@VPrice@VCCS@bnet@@$07$00V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426b4540 {
struct Element_1426b4540 {
    char data[0x710];
};
struct Vector_1426b4540 {
    Element_1426b4540* first;
    Element_1426b4540* last;
    Element_1426b4540* end;
};
void std_vector_reserve(Vector_1426b4540* vector, size_t count);

// Grows the vector (std_vector_reserve) when count exceeds its capacity (8 when empty).
void impl_FixedVector_reserve_4(Vector_1426b4540* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 8;
    if (count > capacity) {
        std_vector_reserve(vector, count);
    }
}
}   // namespace f4m_1426b4540

// @f4 0x1426b4580
// ?reserve@?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426b4590 {
// One record of the growable contiguous buffer: 72 bytes.
struct ScrapRecord {
    uint8_t bytes[72];
};

// A growable contiguous buffer of records: the first live record, the end of
// the live range, and the end of the allocated block.
struct RecordBuffer {
    ScrapRecord* begin;
    ScrapRecord* end;
    ScrapRecord* capacity;
};

const int32_t kInitialRecordCount = 20;

void std_vector_reserve_2(RecordBuffer* buffer, size_t count);

// Makes sure the buffer can hold at least count records. A buffer whose live
// range is still empty is treated as already holding room for the initial
// record count, so it is only grown from that point on.
void impl_FixedVector_reserve_5(RecordBuffer* buffer, size_t count)
{
    size_t room;
    if (buffer->begin != buffer->end) {
        room = (size_t)(buffer->capacity - buffer->begin);
    } else {
        room = kInitialRecordCount;
    }
    if (count > room)
        std_vector_reserve_2(buffer, count);
}
}   // namespace f4m_1426b4590

// @f4 0x1426b45d0
// ?reserve@?$FixedVector@VUgcComment@bnet@@$0BE@$00V?$StdAllocator@VUgcComment@bnet@@@_impl@2@@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426b45e0 {
struct Element_1426b45e0 {
    char data[0x4a0];
};
struct Vector_1426b45e0 {
    Element_1426b45e0* first;
    Element_1426b45e0* last;
    Element_1426b45e0* end;
};
void std_vector_reserve_3(Vector_1426b45e0* vector, size_t count);

// Grows the vector (std_vector_reserve_3) when count exceeds its capacity (20 when empty).
void impl_FixedVector_reserve_6(Vector_1426b45e0* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 20;
    if (count > capacity) {
        std_vector_reserve_3(vector, count);
    }
}
}   // namespace f4m_1426b45e0

// @f4 0x1426b4620
// ?reserve@?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426b4630 {
struct Element_1426b4630 {
    char data[0xbfe0];
};
struct Vector_1426b4630 {
    Element_1426b4630* first;
    Element_1426b4630* last;
    Element_1426b4630* end;
};
void std_vector_reserve_4(Vector_1426b4630* vector, size_t count);

// Grows the vector (std_vector_reserve_4) when count exceeds its capacity (25 when empty).
void impl_FixedVector_reserve_7(Vector_1426b4630* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 25;
    if (count > capacity) {
        std_vector_reserve_4(vector, count);
    }
}
}   // namespace f4m_1426b4630

// @f4 0x1426b4670
// ?reserve@?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426b4680 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b48b0 {
    char data[0x200];
};
struct Vector_1426b48b0 {
    Element_1426b48b0* first;
    Element_1426b48b0* last;
    Element_1426b48b0* end;
};
void std_vector_Reallocate_6(Vector_1426b48b0* vector, size_t count);

// Reserves room for count 0x200-byte elements.
inline void Reserve_1426b4680(Vector_1426b48b0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x7FFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_6(vector, count);
    }
}

// Grows the vector when count exceeds its capacity (20 when empty).
void impl_FixedVector_reserve_8(Vector_1426b48b0* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 20;
    if (count > capacity) {
        Reserve_1426b4680(vector, count);
    }
}
}   // namespace f4m_1426b4680

// @f4 0x1426b4720
// ?reserve@?$vector@VPrice@VCCS@bnet@@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@std@@QEAAX_K@Z
namespace f4m_1426b4730 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b4540 {
    char data[0x710];
};
struct Vector_1426b4540 {
    Element_1426b4540* first;
    Element_1426b4540* last;
    Element_1426b4540* end;
};
void std_vector_Reallocate_3(Vector_1426b4540* vector, size_t count);

// Reserves room for count 0x710-byte elements.
void std_vector_reserve(Vector_1426b4540* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x243F6F0243F6F0) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_3(vector, count);
    }
}
}   // namespace f4m_1426b4730

// @f4 0x1426b4780
// ?reserve@?$vector@VUgcAuthor@bnet@@V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@std@@QEAAX_K@Z
namespace f4m_1426b4790 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b4590 {
    char data[0x48];
};
struct Vector_1426b4590 {
    Element_1426b4590* first;
    Element_1426b4590* last;
    Element_1426b4590* end;
};
void std_vector_Reallocate_7(Vector_1426b4590* vector, size_t count);

// Reserves room for count 0x48-byte elements.
void std_vector_reserve_2(Vector_1426b4590* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x38E38E38E38E38E) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_7(vector, count);
    }
}
}   // namespace f4m_1426b4790

// @f4 0x1426b47e0
// ?reserve@?$vector@VUgcComment@bnet@@V?$StdAllocator@VUgcComment@bnet@@@_impl@2@@std@@QEAAX_K@Z
namespace f4m_1426b47f0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b45e0 {
    char data[0x4a0];
};
struct Vector_1426b45e0 {
    Element_1426b45e0* first;
    Element_1426b45e0* last;
    Element_1426b45e0* end;
};
void std_vector_Reallocate_4(Vector_1426b45e0* vector, size_t count);

// Reserves room for count 0x4a0-byte elements.
void std_vector_reserve_3(Vector_1426b45e0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x3759F22983759F) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_4(vector, count);
    }
}
}   // namespace f4m_1426b47f0

// @f4 0x1426b4840
// ?reserve@?$vector@VUgcContent@bnet@@V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@std@@QEAAX_K@Z
namespace f4m_1426b4850 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b4630 {
    char data[0xbfe0];
};
struct Vector_1426b4630 {
    Element_1426b4630* first;
    Element_1426b4630* last;
    Element_1426b4630* end;
};
void std_vector_Reallocate_5(Vector_1426b4630* vector, size_t count);

// Reserves room for count 0xbfe0-byte elements.
void std_vector_reserve_4(Vector_1426b4630* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1558E42606566) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_5(vector, count);
    }
}
}   // namespace f4m_1426b4850

// @f4 0x1426b48a0
// ?reserve@?$vector@VUgcNotification@bnet@@V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@std@@QEAAX_K@Z
namespace f4m_1426b48b0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b48b0 {
    char data[0x200];
};
struct Vector_1426b48b0 {
    Element_1426b48b0* first;
    Element_1426b48b0* last;
    Element_1426b48b0* end;
};
void std_vector_Reallocate_6(Vector_1426b48b0* vector, size_t count);

// Reserves room for count 512-byte elements.
void std_vector_reserve_5(Vector_1426b48b0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x7FFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_6(vector, count);
    }
}
}   // namespace f4m_1426b48b0

// @f4 0x1426b48e0
// ?reserve@?$vector@VUgcReleaseNote@bnet@@V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@2@@std@@QEAAX_K@Z
namespace f4m_1426b48f0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b48f0 {
    char data[0x330];
};
struct Vector_1426b48f0 {
    Element_1426b48f0* first;
    Element_1426b48f0* last;
    Element_1426b48f0* end;
};
void std_vector_Reallocate_8(Vector_1426b48f0* vector, size_t count);

// Reserves room for count 0x330-byte elements.
void std_vector_reserve_6(Vector_1426b48f0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x50505050505050) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_8(vector, count);
    }
}
}   // namespace f4m_1426b48f0
