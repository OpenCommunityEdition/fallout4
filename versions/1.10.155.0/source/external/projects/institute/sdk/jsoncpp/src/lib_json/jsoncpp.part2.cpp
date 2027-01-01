#include "f4_common.h"
#include <string.h>
#include <memory>
#include <string>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <map>
#include <new>

// @f4 0x1414850d0
// std::vector<Json::OurReader::StructuredError,std::allocator<Json::OurReader::StructuredError> >::_Umove<Json::OurReader::StructuredError *>   vector:1557
namespace f4m_1414850e0 {
struct Tag_1414850e0
{
};

void* std_Uninit_move(void* first, void* second, void* third, Tag_1414850e0* tagAddress, void* extra, Tag_1414850e0 tag);

// Forwards the three arguments to std_Uninit_move with an empty tag object.
void* std_vector_Umove(void* self, void* first, void* second, void* third)
{
    Tag_1414850e0 tag;
    return std_Uninit_move(first, second, third, &tag, 0, tag);
}
}   // namespace f4m_1414850e0

// @f4 0x141485110
// std::vector<Json::Reader::StructuredError,std::allocator<Json::Reader::StructuredError> >::_Umove<Json::Reader::StructuredError *>   vector:1557
namespace f4m_141485120 {
struct Tag
{
};
void std_Uninit_move_2(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_2(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_2(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_141485120

// @f4 0x141485150
// std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::_Umove<std::basic_string<char,   vector:1557
namespace f4m_141485160 {
struct Tag
{
};
void std_Uninit_move_3(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_3(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_3(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_141485160

// @f4 0x141485190
// std::vector<Json::PathArgument,std::allocator<Json::PathArgument> >::_Umove<Json::PathArgument *>   vector:1557
namespace f4m_1414851a0 {
struct Tag
{
};
void std_Uninit_move_4(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_4(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_4(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1414851a0

// @f4 0x1414851e0
// std::_Uninit_copy<Json::Value * *,Json::Value * *>   xmemory:401
namespace f4m_1414851f0 {
uint64_t* std_Uninit_copy(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}
}   // namespace f4m_1414851f0

// @f4 0x141485210
// std::_Uninit_copy<Json::OurReader::ErrorInfo *,Json::OurReader::ErrorInfo *>   xmemory:401
namespace f4m_141485220 {
uint64_t* std_Uninit_copy_2(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}
}   // namespace f4m_141485220

// @f4 0x141485240
// std::_Uninit_copy<Json::Reader::ErrorInfo *,Json::Reader::ErrorInfo *>   xmemory:401
namespace f4m_141485250 {
uint64_t* std_Uninit_copy_3(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}
}   // namespace f4m_141485250

// @f4 0x141485270
// std::_Uninit_def_fill_n<Json::Value * *,unsigned __int64,Json::Value * *>   xmemory:659
namespace f4m_141485280 {
void std_Uninit_def_fill_n(uint64_t* destination, uint64_t count)
{
    for (uint64_t index = 0; index < count; ++index)
    {
        destination[index] = 0;
    }
}
}   // namespace f4m_141485280

// @f4 0x141485300
// std::_Uninit_def_fill_n<Json::OurReader::ErrorInfo *,unsigned __int64,Json::OurReader::ErrorInfo *>   xmemory:659
namespace f4m_141485310 {
void std_Uninit_def_fill_n_2(uint64_t* destination, uint64_t count)
{
    for (uint64_t index = 0; index < count; ++index)
    {
        destination[index] = 0;
    }
}
}   // namespace f4m_141485310

// @f4 0x141485330
// std::_Uninit_def_fill_n<Json::Reader::ErrorInfo *,int,std::allocator<Json::Reader::ErrorInfo>,Json::Reader::ErrorInfo>   xmemory:623
namespace f4m_141485340 {
namespace Json {
namespace Reader {

class ErrorInfo
{
public:
    int token_;
    unsigned char pad_[20];
    std::string message_;
    const char* extra_;

    ErrorInfo() {}
};

}
}

void std_Wrap_alloc_destroy(void*, Json::Reader::ErrorInfo*);

struct Allocator_141485340 {
    void construct(Json::Reader::ErrorInfo* p) { ::new ((void*)p) Json::Reader::ErrorInfo(); }
    void destroy(Json::Reader::ErrorInfo* p) { std_Wrap_alloc_destroy(this, p); }
};

void std_Uninit_def_fill_n_3(Json::Reader::ErrorInfo* first, int count,
                   Allocator_141485340& alloc, Json::Reader::ErrorInfo*,
                   std::_Nonscalar_ptr_iterator_tag)
{
    Json::Reader::ErrorInfo* next = first;
    try {
        for (; 0 < count; --count, ++first)
            alloc.construct(first);
    } catch (...) {
        for (; next != first; ++next)
            alloc.destroy(next);
        throw;
    }
}
}   // namespace f4m_141485340

// @f4 0x141485390
// std::_Uninit_def_fill_n<Json::Reader::ErrorInfo *,unsigned __int64,Json::Reader::ErrorInfo *>   xmemory:659
namespace f4m_1414853a0 {
void std_Uninit_def_fill_n_4(uint64_t* destination, uint64_t count)
{
    for (uint64_t index = 0; index < count; ++index)
    {
        destination[index] = 0;
    }
}
}   // namespace f4m_1414853a0

// @f4 0x1414853c0
// std::_Uninit_move<Json::OurReader::StructuredError *,Json::OurReader::StructuredError *,std::allocator<Json::OurReader::StructuredError>,Json::OurReader::StructuredError>   xmemory:426
namespace f4m_1414853d0 {
namespace Json { namespace OurReader {
struct StructuredError {
    unsigned __int64 a;
    unsigned __int64 b;
    std::string s;
    StructuredError() {}
    StructuredError(const StructuredError& o) : a(o.a), b(o.b), s(o.s) {}
    StructuredError(StructuredError&& o) : a(o.a), b(o.b), s(o.s) {}
};
}}
// src: PC_PDB_2019 0x1414853d0
template Json::OurReader::StructuredError* std::_Uninit_move<Json::OurReader::StructuredError*, Json::OurReader::StructuredError*, std::allocator<Json::OurReader::StructuredError>, Json::OurReader::StructuredError>(Json::OurReader::StructuredError*, Json::OurReader::StructuredError*, Json::OurReader::StructuredError*, std::_Wrap_alloc<std::allocator<Json::OurReader::StructuredError> >&, Json::OurReader::StructuredError*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_1414853d0

// @f4 0x141485450
// std::_Uninit_move<Json::Reader::StructuredError *,Json::Reader::StructuredError *,std::allocator<Json::Reader::StructuredError>,Json::Reader::StructuredError>   xmemory:426
namespace f4m_141485460 {
namespace Json { namespace Reader {
struct StructuredError {
    unsigned __int64 a;
    unsigned __int64 b;
    std::string s;
    StructuredError() {}
    StructuredError(const StructuredError& o) : a(o.a), b(o.b), s(o.s) {}
    StructuredError(StructuredError&& o) : a(o.a), b(o.b), s(o.s) {}
};
}}
// src: PC_PDB_2019 0x141485460
template Json::Reader::StructuredError* std::_Uninit_move<Json::Reader::StructuredError*, Json::Reader::StructuredError*, std::allocator<Json::Reader::StructuredError>, Json::Reader::StructuredError>(Json::Reader::StructuredError*, Json::Reader::StructuredError*, Json::Reader::StructuredError*, std::_Wrap_alloc<std::allocator<Json::Reader::StructuredError> >&, Json::Reader::StructuredError*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_141485460

// @f4 0x1414855a0
// std::_Uninit_move<Json::PathArgument *,Json::PathArgument *,std::allocator<Json::PathArgument>,Json::PathArgument>   xmemory:426
namespace f4m_1414855b0 {
namespace Json {
class PathArgument {
public:
    std::string key;
    unsigned int line;
    unsigned int column;
    PathArgument() {}
    PathArgument(const PathArgument& o) : key(o.key), line(o.line), column(o.column) {}
};
}
// src: PC_PDB_2019 0x1414855b0
template Json::PathArgument* std::_Uninit_move<Json::PathArgument*, Json::PathArgument*, std::allocator<Json::PathArgument>, Json::PathArgument>(Json::PathArgument*, Json::PathArgument*, Json::PathArgument*, std::_Wrap_alloc<std::allocator<Json::PathArgument> >&, Json::PathArgument*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_1414855b0

// @f4 0x141485630
// std::_Uninit_move<Json::PathArgument const *,Json::PathArgument const *,Json::PathArgument const *>   xmemory:458
namespace f4m_141485640 {
uint64_t* std_Uninit_move_5(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}
}   // namespace f4m_141485640

// @f4 0x141485660
// std::_Uninitialized_copy<Json::Value * * *,Json::Value * * *,std::_Wrap_alloc<std::allocator<Json::Value * *> > >   xmemory:414
namespace f4m_141485670 {
uint64_t* std_Uninitialized_copy(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}
}   // namespace f4m_141485670

// @f4 0x141485690
// std::_Uninitialized_copy<Json::OurReader::ErrorInfo * *,Json::OurReader::ErrorInfo * *,std::_Wrap_alloc<std::allocator<Json::OurReader::ErrorInfo *> > >   xmemory:414
namespace f4m_1414856a0 {
uint64_t* std_Uninitialized_copy_2(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}
}   // namespace f4m_1414856a0

// @f4 0x1414856c0
// std::_Uninitialized_copy<Json::Reader::ErrorInfo * *,Json::Reader::ErrorInfo * *,std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo *> > >   xmemory:414
namespace f4m_1414856d0 {
uint64_t* std_Uninitialized_copy_3(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}
}   // namespace f4m_1414856d0

// @f4 0x1414856f0
// std::_Uninitialized_default_fill_n<Json::Value * * *,unsigned __int64,std::_Wrap_alloc<std::allocator<Json::Value * *> > >   xmemory:668
namespace f4m_141485700 {
void std_Uninitialized_default_fill_n(uint64_t* dest, uint64_t count)
{
    while (count != 0) {
        *dest = 0;
        ++dest;
        --count;
    }
}
}   // namespace f4m_141485700

// @f4 0x141485720
// std::_Uninitialized_default_fill_n<Json::OurReader::ErrorInfo * *,unsigned __int64,std::_Wrap_alloc<std::allocator<Json::OurReader::ErrorInfo *> > >   xmemory:668
namespace f4m_141485730 {
void std_Uninitialized_default_fill_n_2(uint64_t* destination, uint64_t count)
{
    for (uint64_t index = 0; index < count; ++index)
    {
        destination[index] = 0;
    }
}
}   // namespace f4m_141485730

// @f4 0x141485750
// std::_Uninitialized_default_fill_n<Json::Reader::ErrorInfo * *,unsigned __int64,std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo *> > >   xmemory:668
namespace f4m_141485760 {
void std_Uninitialized_default_fill_n_3(uint64_t* destination, uint64_t count)
{
    for (uint64_t index = 0; index < count; ++index)
    {
        destination[index] = 0;
    }
}
}   // namespace f4m_141485760

// @f4 0x141485780
// std::_Uninitialized_default_fill_n<Json::OurReader::ErrorInfo *,int,std::_Wrap_alloc<std::allocator<Json::OurReader::ErrorInfo> > >   xmemory:668
namespace f4m_141485790 {
struct Tag
{
};
void std_Uninit_def_fill_n_5(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_default_fill_n_4(void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_def_fill_n_5(apA, apB, apC, 0, kTag);
}
}   // namespace f4m_141485790

// @f4 0x1414857a0
// std::_Uninitialized_default_fill_n<Json::Reader::ErrorInfo *,int,std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo> > >   xmemory:668
namespace f4m_1414857b0 {
struct Tag
{
};
void std_Uninit_def_fill_n_3(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_default_fill_n_5(void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_def_fill_n_3(apA, apB, apC, 0, kTag);
}
}   // namespace f4m_1414857b0

// @f4 0x1414857c0
// std::_Uninitialized_move<Json::PathArgument const * *,Json::PathArgument const * *,std::_Wrap_alloc<std::allocator<Json::PathArgument const *> > >   xmemory:471
namespace f4m_1414857d0 {
uint64_t* std_Uninitialized_move(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}
}   // namespace f4m_1414857d0

// @f4 0x1414857f0
// std::_Uninitialized_move<Json::OurReader::StructuredError *,Json::OurReader::StructuredError *,std::_Wrap_alloc<std::allocator<Json::OurReader::StructuredError> > >   xmemory:471
namespace f4m_141485800 {
struct Tag
{
};
void std_Uninit_move(void* apA, void* apB, void* apC, void* apD, void* apE, Tag aTag);

void std_Uninitialized_move_2(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_move(apA, apB, apC, apD, 0, kTag);
}
}   // namespace f4m_141485800

// @f4 0x141485810
// std::_Uninitialized_move<Json::Reader::StructuredError *,Json::Reader::StructuredError *,std::_Wrap_alloc<std::allocator<Json::Reader::StructuredError> > >   xmemory:471
namespace f4m_141485820 {
// std_Uninitialized_move_3: passes its four arguments on to std_Uninit_move_2 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_141485820 {
};

void std_Uninit_move_2(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_141485820 a_tag);

void std_Uninitialized_move_3(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_141485820 tag;
    std_Uninit_move_2(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_141485820

// @f4 0x141485830
// std::_Uninitialized_move<std::basic_string<char,std::char_traits<char>,std::allocator<char> > *,std::basic_string<char,std::char_traits<char>,std::allocator<char> > *,std::_Wrap_alloc<std::allocator<s   xmemory:471
namespace f4m_141485840 {
// std_Uninitialized_move_4: passes its four arguments on to std_Uninit_move_3 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_141485840 {
};

void std_Uninit_move_3(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_141485840 a_tag);

void std_Uninitialized_move_4(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_141485840 tag;
    std_Uninit_move_3(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_141485840

// @f4 0x141485850
// std::_Uninitialized_move<Json::PathArgument *,Json::PathArgument *,std::_Wrap_alloc<std::allocator<Json::PathArgument> > >   xmemory:471
namespace f4m_141485860 {
// std_Uninitialized_move_5: passes its four arguments on to std_Uninit_move_4 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_141485860 {
};

void std_Uninit_move_4(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_141485860 a_tag);

void std_Uninitialized_move_5(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_141485860 tag;
    std_Uninit_move_4(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_141485860

// @f4 0x141485a70
// std::_Wrap_alloc<std::allocator<std::_Tree_node<std::pair<Json::Value::CZString const ,Json::Value>,void *> > >::construct<std::pair<Json::Value::CZString const ,Json::Value>,std::pair<Json::Value::CZ   xmemory0:903
namespace f4m_141485a80 {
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

            bool operator<(const CZString& other) const;

            const char* cstr_;
            int index_;
        };

        Value(const Value& other);
        ~Value();

        void* value_;
        int type_;
    };
}

typedef std::pair<const Json::Value::CZString, Json::Value> JsonPair;

// src: PC_PDB_2019 0x141485a80 (std::_Wrap_alloc<...>::construct).
// Placement-constructs a JSON map node's key and value from an existing pair.
void std_Wrap_alloc_construct(void* /*this*/, JsonPair* _Ptr, JsonPair& _V0)
{
    ::new ((void*)_Ptr) JsonPair(_V0);
}
}   // namespace f4m_141485a80

// @f4 0x141485b10
// std::allocator_traits<std::allocator<std::_Tree_node<std::pair<Json::Value::CZString const ,Json::Value>,void *> > >::construct<std::pair<Json::Value::CZString const ,Json::Value>,std::pair<Json::Valu   xmemory0:751
namespace f4m_141485b20 {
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

            bool operator<(const CZString& other) const;

            const char* cstr_;
            int index_;
        };

        Value(const Value& other);
        ~Value();

        void* value_;
        int type_;
    };
}

typedef std::pair<const Json::Value::CZString, Json::Value> JsonPair;

// Placement-constructs a JSON map node's key and value from an existing pair.
// src: PC_PDB_2019 0x141485b20
void std_allocator_traits_construct(void* /*allocator*/, JsonPair* _Ptr, JsonPair& _V0)
{
    ::new ((void*)_Ptr) JsonPair(_V0);
}
}   // namespace f4m_141485b20

// @f4 0x141485c00
// std::allocator_traits<std::allocator<std::_Tree_node<std::pair<Json::Value::CZString const ,Json::Value>,void *> > >::construct<std::pair<Json::Value::CZString const ,Json::Value>,std::pair<Json::Valu   xmemory0:751
namespace f4m_141485c10 {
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
            const char* cstr_;
            int index_;
        };
        Value(const Value& other);
        char data[0x28];
    };
}

typedef std::pair<const Json::Value::CZString, Json::Value> ObjectPair;
typedef std::pair<Json::Value::CZString, Json::Value> ObjectPairMovable;
typedef std::allocator<std::_Tree_node<ObjectPair, void*> > NodeAlloc;

namespace std
{
    template <class Allocator>
    struct allocator_traits;

    template <>
    struct allocator_traits<NodeAlloc>
    {
        template <class U, class V>
        static void construct(NodeAlloc& _Al, ObjectPair* _Ptr, V&& _V0);
    };

    // src: PC_PDB_2019 0x141485c10
    template <>
    void allocator_traits<NodeAlloc>::construct<ObjectPair, ObjectPairMovable>(NodeAlloc& _Al, ObjectPair* _Ptr, ObjectPairMovable&& _V0)
    {
        ::new ((void*)_Ptr) ObjectPair(_V0.first, _V0.second);
    }
}
}   // namespace f4m_141485c10

// @f4 0x141485c50
// std::_Wrap_alloc<std::allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError &>   xmemory0:903
namespace f4m_141485c60 {
struct JsonStructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485c60 (std::_Wrap_alloc<allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError & __ptr64>)
// Copy-constructs the error in place (placement new).
void std_Wrap_alloc_construct_2(void* allocator, JsonStructuredError* _Ptr, const JsonStructuredError& _V0)
{
    ::new ((void*)_Ptr) JsonStructuredError(_V0);
}
}   // namespace f4m_141485c60

// @f4 0x141485cb0
// std::allocator<Json::OurReader::StructuredError>::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError &>   xmemory0:617
namespace f4m_141485cc0 {
struct JsonStructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485cc0 (allocator<Json::OurReader::StructuredError>::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError & __ptr64>)
// Copy-constructs the error in place (placement new).
void std_allocator_construct(void* allocator, JsonStructuredError* _Ptr, const JsonStructuredError& _V0)
{
    ::new ((void*)_Ptr) JsonStructuredError(_V0);
}
}   // namespace f4m_141485cc0

// @f4 0x141485d10
// std::allocator_traits<std::allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError &>   xmemory0:751
namespace f4m_141485d20 {
struct JsonStructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485d20 (std::allocator_traits<allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError & __ptr64>)
// Copy-constructs the error in place (placement new).
void std_allocator_traits_construct_2(void* _Al, JsonStructuredError* _Ptr, const JsonStructuredError& _V0)
{
    ::new ((void*)_Ptr) JsonStructuredError(_V0);
}
}   // namespace f4m_141485d20

// @f4 0x141485d70
// std::_Wrap_alloc<std::allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError const &>   xmemory0:903
namespace f4m_141485d80 {
struct JsonStructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485d80 (std::_Wrap_alloc<allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError const & __ptr64>)
// Copy-constructs the error in place (placement new).
void std_Wrap_alloc_construct_3(void* allocator, JsonStructuredError* _Ptr, const JsonStructuredError& _V0)
{
    ::new ((void*)_Ptr) JsonStructuredError(_V0);
}
}   // namespace f4m_141485d80

// @f4 0x141485dd0
// std::allocator_traits<std::allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError const &>   xmemory0:751
namespace f4m_141485de0 {
struct JsonStructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485de0 (std::allocator_traits<allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError const & __ptr64>)
// Copy-constructs the error in place (placement new).
void std_allocator_traits_construct_3(void* _Al, JsonStructuredError* _Ptr, const JsonStructuredError& _V0)
{
    ::new ((void*)_Ptr) JsonStructuredError(_V0);
}
}   // namespace f4m_141485de0

// @f4 0x141485e30
// std::_Wrap_alloc<std::allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError>   xmemory0:903
namespace f4m_141485e40 {
struct JsonStructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485e40 (std::_Wrap_alloc<allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError>)
// Copy-constructs the error in place (placement new).
void std_Wrap_alloc_construct_4(void* allocator, JsonStructuredError* _Ptr, const JsonStructuredError& _V0)
{
    ::new ((void*)_Ptr) JsonStructuredError(_V0);
}
}   // namespace f4m_141485e40

// @f4 0x141485e90
// std::allocator<Json::OurReader::StructuredError>::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError>   xmemory0:617
namespace f4m_141485ea0 {
struct JsonStructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485ea0 (allocator<Json::OurReader::StructuredError>::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError>)
// Copy-constructs the error in place (placement new).
void std_allocator_construct_2(void* allocator, JsonStructuredError* _Ptr, const JsonStructuredError& _V0)
{
    ::new ((void*)_Ptr) JsonStructuredError(_V0);
}
}   // namespace f4m_141485ea0

// @f4 0x141485ef0
// std::allocator_traits<std::allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError>   xmemory0:751
namespace f4m_141485f00 {
struct JsonStructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485f00 (std::allocator_traits<allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError>)
// Copy-constructs the error in place (placement new).
void std_allocator_traits_construct_4(void* _Al, JsonStructuredError* _Ptr, const JsonStructuredError& _V0)
{
    ::new ((void*)_Ptr) JsonStructuredError(_V0);
}
}   // namespace f4m_141485f00

// @f4 0x141485f50
// std::_Wrap_alloc<std::allocator<Json::Reader::StructuredError> >::construct<Json::Reader::StructuredError,Json::Reader::StructuredError &>   xmemory0:903
namespace f4m_141485f60 {
struct JsonStructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485f60 (std::_Wrap_alloc<allocator<Json::Reader::StructuredError> >::construct<Json::Reader::StructuredError,Json::Reader::StructuredError & __ptr64>)
// Copy-constructs the error in place (placement new).
void std_Wrap_alloc_construct_5(void* allocator, JsonStructuredError* _Ptr, const JsonStructuredError& _V0)
{
    ::new ((void*)_Ptr) JsonStructuredError(_V0);
}
}   // namespace f4m_141485f60
