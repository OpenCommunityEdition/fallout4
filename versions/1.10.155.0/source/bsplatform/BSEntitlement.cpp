#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x142606620
// BSPlatform::BSEntitlement::BSEntitlement   bsentitlement.cpp:35
namespace f4m_142606630 {
class DynamicMemoryManagementPol
{
};

template <class T, int N, class Policy>
class BSStringT
{
public:
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    BSStringT(const T* apString)
        : pString(0)
        , sLen(0)
        , sMaxLen(0)
    {
        Set(apString, 0);
    }
    ~BSStringT();

    bool Set(const T* apString, unsigned __int64 auiLength);
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform
{
class BSEntitlement
{
public:
    enum Status
    {
        kStatus_Unknown = 3
    };

    int iEntitlementId;
    int iMappingId;
    Status eStatus;
    BSString sName;
    BSString sDescription;

    BSEntitlement();
};

// src: PC_PDB_2019 0x142606630
BSEntitlement::BSEntitlement()
    : iEntitlementId(0)
    , iMappingId(0)
    , eStatus(kStatus_Unknown)
    , sName("")
    , sDescription("")
{
}
}
}   // namespace f4m_142606630

// @f4 0x142606690
// BSPlatform::BSEntitlement::BSEntitlement   bsentitlement.cpp:48
namespace f4m_1426066a0 {
class DynamicMemoryManagementPol;

template <typename T, int Size, typename Policy>
class BSStringT
{
public:
    BSStringT();
    ~BSStringT();

    bool Set(const char* string, size_t length);

    char* m_data;
    uint16_t m_dataLen;
    uint16_t m_bufLen;
};

namespace bnet
{
namespace Entitlements
{
class Item;
}
}

namespace BSPlatform
{
class BSEntitlement
{
public:
    enum Status
    {
        kStatus_Invalid = 0
    };

    BSEntitlement(const bnet::Entitlements::Item& arItem);
    void SetEntitlement(const bnet::Entitlements::Item& arItem);

    int64_t iEntitlementId;
    Status eStatus;
    BSStringT<char, -1, DynamicMemoryManagementPol> sName;
    BSStringT<char, -1, DynamicMemoryManagementPol> sDescription;
};
}

extern const char DAT_142c4bb83;

template <typename T, int Size, typename Policy>
BSStringT<T, Size, Policy>::BSStringT()
{
    m_data = 0;
    *(uint32_t*)&m_dataLen = 0;
    Set(&DAT_142c4bb83, 0);
}

// src: PC_PDB_2019 0x1426066a0
BSPlatform::BSEntitlement::BSEntitlement(const bnet::Entitlements::Item& arItem)
    : iEntitlementId(0),
      eStatus((Status)3),
      sName(),
      sDescription()
{
    SetEntitlement(arItem);
}
}   // namespace f4m_1426066a0

// @f4 0x142606720
// BSPlatform::BSEntitlement::SetEntitlement   bsentitlement.cpp:57
namespace f4m_142606730 {
struct Source_142606730 {
    uint32_t a;
    uint32_t pad04;
    uint32_t b;
    char pad0c[0x120 - 0x0c];
    const char* name1;
    char pad128[8];
    const char* end1;
    char pad138[8];
    char buf1[0x38];
    const char* name2;
    char pad180[8];
    const char* end2;
    char pad190[8];
    char buf2[0x138];
    uint32_t mode;
};

extern const char DAT_142c4bb83[];

void BSStringT_Set(void* dst, const char* src, int flags);

struct Dest_142606730 {
    uint32_t a;
    uint32_t b;
    uint32_t mode;
    uint32_t pad;
    char first[0x10];
    char second[0x10];
};

void BSPlatform_BSEntitlement_SetEntitlement(Dest_142606730* self, const Source_142606730* src)
{
    *(uint64_t*)&self->a = 0;
    self->mode = 3;
    BSStringT_Set(self->first, DAT_142c4bb83, 0);
    BSStringT_Set(self->second, DAT_142c4bb83, 0);
    self->a = src->a;
    self->b = src->b;
    switch (src->mode) {
    case 0:
        self->mode = 0;
        break;
    case 1:
        self->mode = 1;
        break;
    case 2:
        self->mode = 2;
        break;
    default:
        self->mode = 3;
        break;
    }
    const char* n1 = src->name1;
    if (src->end1 == n1)
        n1 = src->buf1;
    BSStringT_Set(self->first, n1, 0);
    const char* n2 = src->name2;
    if (src->end2 == n2)
        n2 = src->buf2;
    BSStringT_Set(self->second, n2, 0);

}
}   // namespace f4m_142606730

// @f4 0x142606810
// BSPlatform::BSEntitlement::Clear   bsentitlement.cpp:98
namespace f4m_142606820 {
// The allocator policy used by the engine's string type.
class DynamicMemoryManagementPol {};

// Minimal stand-in for the engine string: 16 bytes, with the Set entry point
// declared so calls bind to the shared symbol.
template <class CharT, int Capacity, class Allocator>
class BSStringT {
public:
    bool Set(const char* src, unsigned __int64 count);
    char storage[16];
};

extern "C" char DAT_142c4bb83[];

// The object holds two 32-bit descriptors at +0/+4, a tag at +8 and two
// strings at +0x10/+0x20.
struct TargetObject {
    uint32_t firstDescriptor;
    uint32_t secondDescriptor;
    uint32_t tag;
    char padding[4];
    BSStringT<char, -1, DynamicMemoryManagementPol> first;
    BSStringT<char, -1, DynamicMemoryManagementPol> second;
};

// BSPlatform_BSEntitlement_Clear
bool BSPlatform_BSEntitlement_Clear(TargetObject* self)
{
    self->firstDescriptor = 0;
    self->secondDescriptor = 0;
    self->tag = 3;
    self->first.Set(DAT_142c4bb83, 0);
    return self->second.Set(DAT_142c4bb83, 0);
}
}   // namespace f4m_142606820
