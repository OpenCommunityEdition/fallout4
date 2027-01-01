#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <algorithm>
#include <stdarg.h>
#include <string.h>

// @f4 0x1425a7f40
// ??$?0AEAPEAUStringCountryPair@?A0x46af65c9@bnet@@AEAPEAU012@@?$pair@PEAUStringCountryPair@?A0x46af65c9@bnet@@PEAU123@@std@@QEAA@AEAPEAUStringCountryPair@?A0x46af65c9@bnet@@0PEAPEAX@Z
namespace f4m_1425a7f00 {
struct Entry {
    uint64_t first;
    uint64_t second;
};

struct Container {
    uint64_t count;
    Entry items[1];
};

void FUN_1425a89b0(Entry* begin, Entry* end, int64_t count, int32_t flag);

void FUN_1425a7f40(Container* self)
{
    uint64_t count = self->count;
    Entry* end = (Entry*)((uint8_t*)self + 8) + count;
    self = (Container*)((uint8_t*)self + 8);
    FUN_1425a89b0((Entry*)self, end, end - (Entry*)self, 0);
}
}   // namespace f4m_1425a7f00

// @f4 0x1425a7f60
// ??$?0PEAUStringCountryPair@?A0x46af65c9@bnet@@PEAU012@@?$pair@PEAUStringCountryPair@?A0x46af65c9@bnet@@PEAU123@@std@@QEAA@$$QEAU01@PEAPEAX@Z
namespace f4m_1425a7f30 {
int impl_StringUtil_Compare(const void* first, const void* second);

// Answers whether the first held value orders before the second (impl_StringUtil_Compare is negative).
bool FUN_1425a7f60(void* const* first, void* const* second)
{
    return impl_StringUtil_Compare(*first, *second) < 0;
}
}   // namespace f4m_1425a7f30

// @f4 0x1425a7f80
// ??$?RPEBD@?$MemberComparer@UStringCountryPair@?A0x46af65c9@bnet@@PEBD@AlgorithmUtil@_impl@bnet@@QEBA_NAEBQEBDAEBUStringCountryPair@?A0x46af65c9@3@@Z
namespace f4m_1425a7f90 {
struct FUN_1425a7f90_Key;
int32_t impl_StringUtil_Compare(FUN_1425a7f90_Key* a, FUN_1425a7f90_Key* b);

// Reasoned: compares a key with the key field (at the stored offset) of an item.
struct FUN_1425a7f90_Compare
{
    bool FUN_1425a7f80(FUN_1425a7f90_Key* const* key, const uint8_t* item) const;

    int32_t offset; // 0x00
};

bool FUN_1425a7f90_Compare::FUN_1425a7f80(FUN_1425a7f90_Key* const* key, const uint8_t* item) const
{
    return impl_StringUtil_Compare(*key, *(FUN_1425a7f90_Key* const*)(item + offset)) < 0;
}
}   // namespace f4m_1425a7f90

// @f4 0x1425a7fa0
// ??$?RPEBD@?$MemberComparer@UStringCountryPair@?A0x46af65c9@bnet@@PEBD@AlgorithmUtil@_impl@bnet@@QEBA_NAEBUStringCountryPair@?A0x46af65c9@3@AEBQEBD@Z
namespace f4m_1425a7fb0 {
struct FUN_1425a7fb0_Key;
int32_t impl_StringUtil_Compare(FUN_1425a7fb0_Key* a, FUN_1425a7fb0_Key* b);

// Reasoned: compares the key field (at the stored offset) of an item with a key.
struct FUN_1425a7fb0_Compare
{
    bool FUN_1425a7fa0(const uint8_t* item, FUN_1425a7fb0_Key* const* key) const;

    int32_t offset; // 0x00
};

bool FUN_1425a7fb0_Compare::FUN_1425a7fa0(const uint8_t* item, FUN_1425a7fb0_Key* const* key) const
{
    return impl_StringUtil_Compare(*(FUN_1425a7fb0_Key* const*)(item + offset), *key) < 0;
}
}   // namespace f4m_1425a7fb0

// @f4 0x1425a7fc0
// ??$BinaryFind@V?$FixedVector@UStringCountryPair@?A0x46af65c9@bnet@@$0ON@$0A@V?$StdAllocator@UStringCountryPair@?A0x46af65c9@bnet@@@_impl@3@@_impl@bnet@@PEBDV?$MemberComparer@UStringCountryPair@?A0x46a
namespace f4m_1425a7fd0 {
int impl_StringUtil_Compare(__int64, __int64);
__int64 FUN_1425a83c0(__int64, __int64, __int64, int, __int64);

__int64 FUN_1425a7fc0(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1005;
    unsigned int v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1019;
    
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 v1033;
    __int64 v1034;
    __int64 v1035;
    unsigned int v1040;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1006 = (unsigned int)(*(int*)((char*)((__int64)(a2))));
    v1007 = (__int64)((__int64)(a1));
    v1008 = (__int64)((__int64)(a0) + (__int64)8);
    v1009 = (__int64)(v1005 << (unsigned char)4);
    v1010 = (__int64)((__int64)(a2));
    v1011 = (__int64)((__int64)(a0));
    {
        __int64& v1012_in1 = v1012;
        __int64 v1008_in1 = v1008;
        __int64 v1009_in1 = v1009;
        __int64& v1013_in1 = v1013;
        __int64 a0_in1 = a0;
        __int64& v1014_in1 = v1014;
        __int64& v1019_in1 = v1019;
        unsigned int v1006_in1 = v1006;
        v1012_in1 = (__int64)(v1008_in1 + v1009_in1);
        v1013_in1 = (__int64)((__int64)(a0_in1) + (__int64)8);
        v1014_in1 = (__int64)((v1007));
        v1019_in1 = (__int64)FUN_1425a83c0((__int64)(v1013_in1), (__int64)(v1012_in1), (__int64)(v1014_in1), (int)((int)(v1006_in1)), (__int64)((__int64)0));
    }
    __int64 v1028 = (__int64)(*(__int64*)((char*)(v1011)));
    v1029 = (__int64)(v1011 + (__int64)8);
    v1030 = (__int64)(v1028 << (unsigned char)4);
    v1031 = (__int64)(v1019);
    v1032 = (__int64)(v1029 + v1030);
    if (v1019 != v1032) {
        v1033 = (__int64)(*(int*)((char*)(v1010)));
        v1034 = (__int64)(*(__int64*)((char*)(v1007)));
        v1035 = (__int64)(*(__int64*)((char*)(v1033) + v1019));
        v1040 = (int)impl_StringUtil_Compare((__int64)(v1034), (__int64)(v1035));
        if ((int)(v1040) < (int)0) {
            v1049 = (__int64)(*(__int64*)((char*)(v1011)));
            v1050 = (__int64)(v1049 << (unsigned char)4);
            v1051 = (__int64)(v1050 + (__int64)8);
            v1052 = (__int64)(v1051 + v1011);
            return (__int64)(v1052);
        }
    }
    v1052 = (__int64)(v1031);
    return (__int64)(v1052);
}
}   // namespace f4m_1425a7fd0
