// @f4 0x1425a8bc0
// ??$_Unguarded_partition@PEAUStringCountryPair@?A0x46af65c9@bnet@@V<lambda_570381085bf2fcca0950c86bd697a111>@@@std@@YA?AU?$pair@PEAUStringCountryPair@?A0x46af65c9@bnet@@PEAU123@@0@PEAUStringCountryPair
#include <algorithm>

extern int impl_StringUtil_Compare(const char* left, const char* right);

struct NamedEntry {
    const char* name;
    const char* value;



    bool operator<(const NamedEntry& other) const
    {
        return impl_StringUtil_Compare(name, other.name) < 0;
    }
};

extern void FUN_1425a86a0(NamedEntry* first, NamedEntry* middle, NamedEntry* last);

namespace std {
    template <>
    inline void _Median(NamedEntry* first, NamedEntry* middle, NamedEntry* last)
    {
        FUN_1425a86a0(first, middle, last);
    }
}

// src: Standard library partition of entries ordered by name.
template std::pair<NamedEntry*, NamedEntry*> std::_Unguarded_partition(NamedEntry*, NamedEntry*);
