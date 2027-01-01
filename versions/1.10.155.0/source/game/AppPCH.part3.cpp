#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142a9de60
// `dynamic initializer for 'std::num_put<wchar_t,std::back_insert_iterator<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > > >::id''   xmemory0:627
namespace f4m_142a9de70 {
// src: the msvcp import std::locale::id::id(size_t) (declared by hand; the game calls the exported constructor)
namespace std
{
    class locale
    {
    public:
        class id
        {
        public:
            __declspec(dllimport) id(unsigned __int64 value);
            unsigned __int64 _Id;
        };
    };
}

extern std::locale::id std_num_put_id; // the facet id

// Static initialiser of a facet id (std::locale::id(0)).
void init_id()
{
    new (&std_num_put_id) std::locale::id(0);
}
}   // namespace f4m_142a9de70
