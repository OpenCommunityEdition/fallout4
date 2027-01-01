#include "f4_common.h"
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include <type_traits>

// @f4 0x14000d6f0
// BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs::~CArgs   bsresourceentrydb.h:442
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_14000d6f0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14000d6f0
namespace BSModelDB {
    struct DBTraits {
        // The load arguments occupy 16 bytes and require no destruction.
        typedef std::aligned_storage<16, 8>::type ArgsType;
    };
}

namespace BSResource {
    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits;

    template <>
    struct EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> > {
        struct CArgs {
            BSModelDB::DBTraits::ArgsType UserArgs;
            BSFixedString NameText;

            ~CArgs();
        };
    };

    // src: PC_PDB_2019 0x14000d6f0
    EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs::~CArgs()
    {
    }
}
}   // namespace f4m_14000d6f0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
