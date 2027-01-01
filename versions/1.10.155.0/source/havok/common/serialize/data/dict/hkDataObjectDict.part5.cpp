#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <new>

// @f4 0x1417d1e90
// VariableIntArrayImplementation::asInt64   hkdataobjectdict.cpp:1459
namespace f4m_1417d1ea0 {
struct View_1417d1ea0 {
    char unk00[0x18];
    int kind;           // 18
    int unk1c;          // 1c
    int* small;         // 20
    void* unk28;        // 28
    long long* large;   // 30
};

// src: reasoned; element i of the 32-bit table (kind 0, widened) or the 64-bit table (kind 1), else 0. Name unknown.
long long VariableIntArrayImplementation_asInt64(const View_1417d1ea0* view, int i)
{
    switch (view->kind) {
    case 0:
        return view->small[i];
    case 1:
        return view->large[i];
    }
    return 0;
}
}   // namespace f4m_1417d1ea0

// @f4 0x1417d1f40
// VariableIntArrayImplementation::asInt   hkdataobjectdict.cpp:1443
namespace f4m_1417d1f50 {
struct View_1417d1f50 {
    char unk00[0x18];
    int kind;           // 18
    int unk1c;          // 1c
    int* small;         // 20
    void* unk28;        // 28
    long long* large;   // 30
};

// src: reasoned; element i as 32 bits from the 32-bit table (kind 0) or the 64-bit table (kind 1), else 0. Name unknown.
int VariableIntArrayImplementation_asInt(const View_1417d1f50* view, int i)
{
    switch (view->kind) {
    case 0:
        return view->small[i];
    case 1:
        return (int)view->large[i];
    }
    return 0;
}
}   // namespace f4m_1417d1f50
