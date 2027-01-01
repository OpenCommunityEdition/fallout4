#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <ctype.h>


// 1.10.163: 0x1426c9870
namespace f4m_1426c9870 {
extern void FUN_142626b60(void* self, size_t newCap);
extern void FUN_142626cf0(void* self, size_t count);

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
                FUN_142626b60(this, count);
            }
        }

        void push_back(const T& val) {
            if (&val < _Mylast && _Myfirst <= &val) {
                size_t idx = static_cast<size_t>(&val - _Myfirst);
                if (_Mylast == _Myend) {
                    FUN_142626cf0(this, 1);
                }
                new (_Mylast) T(_Myfirst[idx]);
                ++_Mylast;
            } else {
                if (_Mylast == _Myend) {
                    FUN_142626cf0(this, 1);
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

extern int FUN_14269fb20(const bnet::ElementNode* self, const char* path, const bnet::ElementNode** outNode, int expectedType);
struct _1426cbfa0_Holder {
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
        inline void FixedVector<const ElementNode*, 8, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 8) {
                    reinterpret_cast<_1426cbfa0_Holder*>(this)->ReserveAndCopy(newSize);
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
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 8, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 8, true, _impl::StdAllocator<const ElementNode*> >& out) const {
        out.Clear();
        const ElementNode* arrNode;
        ErrorCode err = static_cast<ErrorCode>(FUN_14269fb20(this, path, &arrNode, 2));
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
}   // namespace f4m_1426c9870

// 1.10.163: 0x1426c9a40
namespace f4m_1426c9a40 {
struct TextCursor
{
    const char* text;
    size_t length;

    TextCursor* FUN_1426c9a40();
};

TextCursor* TextCursor::FUN_1426c9a40()
{
    while (length > 0)
    {
        const char character = *text;
        if (!isspace(character) && character != '[' && character != ']')
            break;

        ++text;
        --length;
    }
    return this;
}
}   // namespace f4m_1426c9a40

// 1.10.163: 0x1426c9aa0
namespace f4m_1426c9aa0 {
extern "C" __declspec(dllimport) int __cdecl isspace(int c);

struct StrSlice_1426c9aa0 {
    const char* ptr;
    size_t len;
};

StrSlice_1426c9aa0* target_1426c9aa0(StrSlice_1426c9aa0* self) {
    if (self->len > 0) {
        do {
            char ch = *self->ptr;
            if (!isspace(ch) && ch != '\\' && ch != '"') {
                break;
            }
            ++self->ptr;
            --self->len;
        } while (self->len != 0);
    }
    return self;
}
}   // namespace f4m_1426c9aa0

// 1.10.163: 0x1426c9b00
namespace f4m_1426c9b00 {
extern "C" __declspec(dllimport) int __cdecl isspace(int c);

struct StrSlice_1426c9aa0 {
    const char* ptr;
    size_t len;
};

StrSlice_1426c9aa0* FUN_1426c9b00(StrSlice_1426c9aa0* self) {
    if (self->len > 0) {
        do {
            char ch = *self->ptr;
            if (!isspace(ch) && ch != '\\' && ch != '"') {
                break;
            }
            ++self->ptr;
            --self->len;
        } while (self->len != 0);
    }
    return self;
}
}   // namespace f4m_1426c9b00
