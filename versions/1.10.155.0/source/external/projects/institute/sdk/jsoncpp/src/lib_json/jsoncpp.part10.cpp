#include "f4_common.h"
#include <windows.h>

// @f4 0x141482270
// std::pair<Json::Value::CZString const ,Json::Value>::pair<Json::Value::CZString const ,Json::Value><Json::Value::CZString &,Json::Value const &>   utility:138
namespace f4m_141482280 {
namespace Json
{
    class Value
    {
    public:
        class CZString
        {
        public:
            CZString(const CZString& other);
            ~CZString();
            char padding[0x10];
        };

        Value(const Value& other);
        ~Value();
        char padding[0x28];
    };
}

struct std_pair_ctor
{
    Json::Value::CZString first;
    Json::Value second;

    std_pair_ctor(const Json::Value::CZString& val1, Json::Value&& val2, void** formal);
};

std_pair_ctor::std_pair_ctor(const Json::Value::CZString& val1, Json::Value&& val2, void** formal)
    : first(val1), second(val2)
{
}
}   // namespace f4m_141482280

// @f4 0x1414825e0
// std::operator<<<char,std::char_traits<char>,__int64>   iomanip:277
namespace f4m_1414825f0 {
struct Fn
{
    void (*m_pfn)(void* a1, void* a2);  // 0x00
    void* m_pArg;                        // 0x08
};

void* std_op_shift_left(void* self, Fn* fn)
{
    void* p;
    if (self == NULL)
        p = self;
    else
        p = (char*)self + *(int*)(*(char**)self + 4);
    fn->m_pfn(p, fn->m_pArg);
    return self;
}
}   // namespace f4m_1414825f0

// @f4 0x141482840
// std::operator==<std::_Tmap_traits<Json::Value::CZString,Json::Value,std::less<Json::Value::CZString>,std::allocator<std::pair<Json::Value::CZString const ,Json::Value> >,0> >   xtree:2233
namespace f4m_141482850 {
struct PathNode;

struct PathHolder {
    PathNode* node;
};

bool std_Equal(PathNode* node, PathHolder* holder, PathNode* other);

struct PathKey {
    PathHolder* holder;
    uint64_t id;
};

// Whether two keys refer to the same node and id.
bool std_op_equals(const PathKey* key, const PathKey* other) {
    if (key->id == other->id) {
        PathHolder* otherHolder = other->holder;
        PathHolder* holder = key->holder;
        if (std_Equal(holder->node, holder, otherHolder->node)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141482850

// @f4 0x141482a00
// std::operator<<Json::Value::CZString const ,Json::Value>   utility:234
namespace f4m_141482a10 {
struct Key_141482a10 { char pad[0x10]; char second[8]; };

bool Value_CZString_op_less(const Key_141482a10* a, const Key_141482a10* b);
bool Json_Value_op_less(const void* a, const void* b);

bool Value_CZString_const_Json_Value(const Key_141482a10* a, const Key_141482a10* b)
{
    if (Value_CZString_op_less(a, b) || (!Value_CZString_op_less(b, a) && Json_Value_op_less(a->second, b->second)))
        return true;
    return false;
}
}   // namespace f4m_141482a10

// @f4 0x141482a60
// std::operator<<char,std::char_traits<char>,std::allocator<char> >   string:228
namespace f4m_141482a70 {
int std_basic_string_compare(void* a, void* b);

// src: reasoned; true when std_basic_string_compare returns a negative value (a less-than comparison). Name unknown.
bool operator_shift_leftchar_std_char_traits_std_allocator(void* a, void* b)
{
    return std_basic_string_compare(a, b) < 0;
}
}   // namespace f4m_141482a70

// @f4 0x141482b60
// std::_Allocate<Json::Value * *>   xmemory0:22
namespace f4m_141482b70 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 8-byte element
struct Element_141482b70 {
    char data[8];
};

// src: reasoned (std::_Allocate<T> for a 8-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_141482b70* std_Allocate(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_141482b70) < count || (p = op_new(count * sizeof(Element_141482b70))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_141482b70*>(p);
}
}   // namespace f4m_141482b70

// @f4 0x141482ba0
// std::_Allocate<Json::OurReader::ErrorInfo *>   xmemory0:22
namespace f4m_141482bb0 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 8-byte element
struct Element_141482bb0 {
    char data[8];
};

// src: reasoned (std::_Allocate<T> for a 8-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_141482bb0* std_Allocate_2(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_141482bb0) < count || (p = op_new(count * sizeof(Element_141482bb0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_141482bb0*>(p);
}
}   // namespace f4m_141482bb0

// @f4 0x141482be0
// std::_Allocate<Json::Reader::ErrorInfo *>   xmemory0:22
namespace f4m_141482bf0 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 8-byte element
struct Element_141482bf0 {
    char data[8];
};

// src: reasoned (std::_Allocate<T> for a 8-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_141482bf0* std_Allocate_3(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_141482bf0) < count || (p = op_new(count * sizeof(Element_141482bf0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_141482bf0*>(p);
}
}   // namespace f4m_141482bf0

// @f4 0x141482c20
// std::_Allocate<Json::Value *>   xmemory0:22
namespace f4m_141482c30 {
void* AllocateDefaultAlignedBytes(size_t size);

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Element_141482c30
{
    void* data;
};

Element_141482c30* std_Allocate_4(size_t count)
{
    Element_141482c30* result = 0;
    if (count != 0)
    {
        if (count <= 0x1fffffffffffffffULL)
            result = (Element_141482c30*)AllocateDefaultAlignedBytes(count * sizeof(Element_141482c30));
        if (!result)
            std::_Xbad_alloc();
    }
    return result;
}
}   // namespace f4m_141482c30

// @f4 0x141482c60
// std::_Allocate<Json::PathArgument const *>   xmemory0:22
namespace f4m_141482c70 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 8-byte element
struct Element_141482c70 {
    char data[8];
};

// src: reasoned (std::_Allocate<T> for a 8-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_141482c70* std_Allocate_5(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_141482c70) < count || (p = op_new(count * sizeof(Element_141482c70))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_141482c70*>(p);
}
}   // namespace f4m_141482c70

// @f4 0x141482ca0
// std::_Allocate<std::_Tree_node<std::pair<Json::Value::CZString const ,Json::Value>,void *> >   xmemory0:22
namespace f4m_141482cb0 {
namespace std {
    __declspec(dllimport, noreturn) void _Xbad_alloc();
}

extern "C" void* op_new(size_t bytes);

// std_Allocate_6: allocates an array of 0x58-byte records from the engine's
// aligned-byte allocator.  src: reasoned name
void* std_Allocate_6(size_t count)
{
    void* block = nullptr;
    if (count == 0)
        ;
    else if (count > (size_t)-1 / 0x58 || (block = op_new(count * 0x58)) == nullptr)
        std::_Xbad_alloc();
    return block;
}
}   // namespace f4m_141482cb0

// @f4 0x141482ce0
// std::_Allocate<std::_Tree_node<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,void *> >   xmemory0:22
namespace f4m_141482cf0 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element_141482cf0 {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_141482cf0* std_Allocate_7(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_141482cf0) < count || (p = op_new(count * sizeof(Element_141482cf0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_141482cf0*>(p);
}
}   // namespace f4m_141482cf0

// @f4 0x141482d20
// std::_Allocate<Json::OurReader::StructuredError>   xmemory0:22
namespace f4m_141482d30 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 48-byte element
struct Element_141482d30 {
    char data[48];
};

// src: reasoned (std::_Allocate<T> for a 48-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_141482d30* std_Allocate_8(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_141482d30) < count || (p = op_new(count * sizeof(Element_141482d30))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_141482d30*>(p);
}
}   // namespace f4m_141482d30

// @f4 0x141482d60
// std::_Allocate<Json::Reader::StructuredError>   xmemory0:22
namespace f4m_141482d70 {
void* AllocateDefaultAlignedBytes(size_t size);

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Element_141482d70
{
    char data[0x30];
};

Element_141482d70* std_Allocate_9(size_t count)
{
    Element_141482d70* result = 0;
    if (count != 0)
    {
        if (count <= 0x555555555555555ULL)
            result = (Element_141482d70*)AllocateDefaultAlignedBytes(count * sizeof(Element_141482d70));
        if (!result)
            std::_Xbad_alloc();
    }
    return result;
}
}   // namespace f4m_141482d70

// @f4 0x141482da0
// std::_Allocate<std::_Container_proxy>   xmemory0:22
namespace f4m_141482db0 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 16-byte element
struct Element_141482db0 {
    char data[16];
};

// src: reasoned (std::_Allocate<T> for a 16-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_141482db0* std_Allocate_10(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_141482db0) < count || (p = op_new(count * sizeof(Element_141482db0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_141482db0*>(p);
}
}   // namespace f4m_141482db0

// @f4 0x141482de0
// std::_Allocate<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >   xmemory0:22
namespace f4m_141482df0 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 32-byte element
struct Element_141482df0 {
    char data[32];
};

// src: reasoned (std::_Allocate<T> for a 32-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_141482df0* std_Allocate_11(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_141482df0) < count || (p = op_new(count * sizeof(Element_141482df0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_141482df0*>(p);
}
}   // namespace f4m_141482df0

// @f4 0x141482e20
// std::_Allocate<Json::OurReader::ErrorInfo>   xmemory0:22
namespace f4m_141482e30 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element_141482e30 {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_141482e30* std_Allocate_12(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_141482e30) < count || (p = op_new(count * sizeof(Element_141482e30))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_141482e30*>(p);
}
}   // namespace f4m_141482e30

// @f4 0x141482e60
// std::_Allocate<Json::Reader::ErrorInfo>   xmemory0:22
namespace f4m_141482e70 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element_141482e70 {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_141482e70* std_Allocate_13(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_141482e70) < count || (p = op_new(count * sizeof(Element_141482e70))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_141482e70*>(p);
}
}   // namespace f4m_141482e70

// @f4 0x141482ea0
// std::_Allocate<Json::PathArgument>   xmemory0:22
namespace f4m_141482eb0 {
void* op_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 40-byte element
struct Element_141482eb0 {
    char data[40];
};

// src: reasoned (std::_Allocate<T> for a 40-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element_141482eb0* std_Allocate_14(unsigned long long count)
{
    void* p = 0;
    if (count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element_141482eb0) < count || (p = op_new(count * sizeof(Element_141482eb0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element_141482eb0*>(p);
}
}   // namespace f4m_141482eb0
