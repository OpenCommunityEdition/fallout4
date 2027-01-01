#include "f4_common.h"
#include <new>
#include <string>
#include <memory>
#include <cstdlib>
#include <utility>

// @f4 0x141486cb0
// std::_Wrap_alloc<std::allocator<std::_Tree_node<std::pair<Json::Value::CZString const ,Json::Value>,void *> > >::destroy<std::pair<Json::Value::CZString const ,Json::Value> >   xmemory0:907
namespace f4m_141486cc0 {
namespace Json {
class Value {
public:
    class CZString {
    public:
        const char* ptr;
        unsigned int flags;
        ~CZString() { if (ptr && (flags & 3) == 1) std::free((void*)ptr); }
    };
    ~Value();
};
}
typedef std::pair<const Json::Value::CZString, Json::Value> JP;
// src: PC_PDB_2019 0x141486cc0
void std_Wrap_alloc_destroy(void* al, JP* p)
{
    (void)al;
    p->~JP();
}
}   // namespace f4m_141486cc0

// @f4 0x141486d00
// std::allocator<std::_Tree_node<std::pair<Json::Value::CZString const ,Json::Value>,void *> >::destroy<std::pair<Json::Value::CZString const ,Json::Value> >   xmemory0:621
namespace f4m_141486d10 {
namespace Json {
class Value {
public:
    class CZString {
    public:
        const char* ptr;
        unsigned int flags;
        ~CZString() { if (ptr && (flags & 3) == 1) std::free((void*)ptr); }
    };
    ~Value();
};
}
typedef std::pair<const Json::Value::CZString, Json::Value> JP;
// src: PC_PDB_2019 0x141486d10
void std_allocator_destroy(void* al, JP* p)
{
    (void)al;
    p->~JP();
}
}   // namespace f4m_141486d10

// @f4 0x141486d50
// std::allocator_traits<std::allocator<std::_Tree_node<std::pair<Json::Value::CZString const ,Json::Value>,void *> > >::destroy<std::pair<Json::Value::CZString const ,Json::Value> >   xmemory0:755
namespace f4m_141486d60 {
namespace Json {
class Value {
public:
    class CZString {
    public:
        const char* ptr;
        unsigned int flags;
        ~CZString() { if (ptr && (flags & 3) == 1) std::free((void*)ptr); }
    };
    ~Value();
};
}
typedef std::pair<const Json::Value::CZString, Json::Value> JP;
// src: PC_PDB_2019 0x141486d60
void std_allocator_traits_destroy(void* al, JP* p)
{
    (void)al;
    p->~JP();
}
}   // namespace f4m_141486d60
