// @f4 0x142664480
// ??$_Unguarded_partition@PEAVExternalIdAccountInfo@bnet@@@std@@YA?AU?$pair@PEAVExternalIdAccountInfo@bnet@@PEAV12@@0@PEAVExternalIdAccountInfo@bnet@@0@Z
#include <algorithm>

extern int impl_StringUtil_Compare(const char*, const char*);

template <size_t N>
struct AccountText {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char inlineText[N];

    size_t capacity() const { return limit - first; }
    const char* text() const {
        return capacity() ? first : inlineText;
    }
};

struct ExternalAccount {
    AccountText<40> accountID;
    AccountText<64> externalID;
    bool operator<(const ExternalAccount& other) const {
        return impl_StringUtil_Compare(externalID.text(), other.externalID.text()) < 0;
    }
};
extern void std_Median(ExternalAccount* first, ExternalAccount* pivot, ExternalAccount* last);
extern void std_swap(ExternalAccount& left, ExternalAccount& right);

namespace std {
    template<> inline void _Median(ExternalAccount* first, ExternalAccount* pivot, ExternalAccount* last) {
        std_Median(first, pivot, last);
    }
    template<> inline void iter_swap(ExternalAccount* left, ExternalAccount* right) {
        std_swap(*left, *right);
    }
}

// src: Partition of account records returned by ExternalServiceRetrieveAccountRequest.
template std::pair<ExternalAccount*, ExternalAccount*> std::_Unguarded_partition(ExternalAccount*, ExternalAccount*);
