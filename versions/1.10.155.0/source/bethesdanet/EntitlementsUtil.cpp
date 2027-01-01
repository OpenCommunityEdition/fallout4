#include "f4_common.h"
#include <stdint.h>
#include <vector>
#include <new>
#include <algorithm>
#include <cstring>
#include <stdlib.h>

// @f4 0x1426ccf30
// ?BuildDenuvoSearchUrl@EntitlementsUtil@Entitlements@bnet@@YA?AVUrl@3@PEBD0AEBVSearchParameters@23@@Z
namespace f4m_1426ccf40 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text, char separator);
void bnet_Url_AppendPath(Url* url, const char* segment);

namespace bnet
{
namespace Entitlements
{
class SearchParameters;
}
}

void FUN_1426ccb90(Url* url, const bnet::Entitlements::SearchParameters& parameters);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text, char separator) { bnet_Url_ctor(this, text, separator); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
namespace Entitlements
{
namespace EntitlementsUtil
{
// src: PDB 1.10.155 0x1426ccf40
Url BuildDenuvoSearchUrl(const char* basePath, const char* segment, const SearchParameters& parameters)
{
    Url url(basePath, '&');
    bnet_Url_AppendPath(&url, segment);
    FUN_1426ccb90(&url, parameters);
    return url;
}
}
}
}
}   // namespace f4m_1426ccf40

// @f4 0x1426ccfa0
// ?BuildDenuvoSearchUrl@EntitlementsUtil@Entitlements@bnet@@YA?AVUrl@3@PEBDAEBVSearchParameters@23@@Z
namespace f4m_1426ccfb0 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text, char separator);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text, char separator) { bnet_Url_ctor(this, text, separator); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
namespace Entitlements
{
class SearchParameters;
}
}

void FUN_1426ccb90(Url* url, const bnet::Entitlements::SearchParameters& parameters);

namespace bnet
{
namespace Entitlements
{
namespace EntitlementsUtil
{
// src: PDB 1.10.155 0x1426ccfb0
Url BuildDenuvoSearchUrl(const char* basePath, const SearchParameters& parameters)
{
    Url url(basePath, '&');
    FUN_1426ccb90(&url, parameters);
    return url;
}
}
}
}
}   // namespace f4m_1426ccfb0

// @f4 0x1426ccff0
// ?BuildSearchUrl@EntitlementsUtil@Entitlements@bnet@@YA?AVUrl@3@PEBDAEBVSearchParameters@23@@Z
namespace f4m_1426cd000 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_2(Url* url, const char* text);

namespace bnet
{
namespace Entitlements
{
class SearchParameters;
}
}

void FUN_1426ccb90(Url* url, const bnet::Entitlements::SearchParameters& parameters);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor_2(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
namespace Entitlements
{
namespace EntitlementsUtil
{
// src: PDB 1.10.155 0x1426cd000
Url BuildSearchUrl(const char* basePath, const SearchParameters& parameters)
{
    Url url(basePath);
    FUN_1426ccb90(&url, parameters);
    return url;
}
}
}
}
}   // namespace f4m_1426cd000

// @f4 0x1426cd050
// ?GetCategoryId@SearchParameters@Entitlements@bnet@@QEBA?AV?$Optional@H$00@3@XZ
namespace f4m_1426cd060 {
struct Source
{
    uint8_t pad0[8];
    int value; // +0x8
    uint8_t valid; // +0xc
};

struct Dest
{
    int value; // +0x0
    uint8_t flag; // +0x4
};

struct DeadLocal
{
    volatile int value; // +0x0
    uint64_t other; // +0x8
};

Dest* Entitlements_SearchParameters_GetCategoryId(Source* src, Dest* dst)
{
    DeadLocal dead;
    dead.value = 0;
    dst->flag = src->valid;
    if (src->valid != 0)
    {
        dst->value = src->value;
    }
    return dst;
}
}   // namespace f4m_1426cd060

// @f4 0x1426cd0b0
// ?GetFranchiseId@SearchParameters@Entitlements@bnet@@QEBA?AV?$Optional@H$00@3@XZ
namespace f4m_1426cd0c0 {
class Src
{
public:
    uint8_t pad0[0x10];
    int value;
    uint8_t flag;
};

class Dst
{
public:
    int value;
    uint8_t flag;
};

struct Local
{
    volatile int value; // +0x0
    int f4; // +0x4
    int f8; // +0x8
    int fc; // +0xc
};

Dst* Entitlements_SearchParameters_GetFranchiseId(Src* src, Dst* dst)
{
    uint8_t flag = src->flag;
    Local local;
    local.value = 0;
    dst->flag = flag;
    if (src->flag != 0)
    {
        dst->value = src->value;
    }
    return dst;
}
}   // namespace f4m_1426cd0c0

// @f4 0x1426cd110
// ?GetPage@SearchParameters@Entitlements@bnet@@QEBA?AV?$Optional@H$00@3@XZ
namespace f4m_1426cd120 {
// src: PDB 1.10.155 0x1426cd120
struct Src { char pad[0x260]; uint32_t value; uint8_t has; };

struct Opt { volatile uint32_t value; uint8_t has; };
Opt* Entitlements_SearchParameters_GetPage(Src* src, Opt* out) {
    Opt tmp[2]; tmp[0].value = 0;
    out->has = src->has;
    if (src->has) out->value = src->value;
    return out;
}
}   // namespace f4m_1426cd120

// @f4 0x1426cd140
// ?GetPageSize@SearchParameters@Entitlements@bnet@@QEBA?AV?$Optional@H$00@3@XZ
namespace f4m_1426cd150 {
// src: PDB 1.10.155 0x1426cd150
struct Src { char pad[0x268]; uint32_t value; uint8_t has; };

struct Opt { volatile uint32_t value; uint8_t has; };
Opt* Entitlements_SearchParameters_GetPageSize(Src* src, Opt* out) {
    Opt tmp[2]; tmp[0].value = 0;
    out->has = src->has;
    if (src->has) out->value = src->value;
    return out;
}
}   // namespace f4m_1426cd150

// @f4 0x1426cd170
// ?GetPlatformId@SearchParameters@Entitlements@bnet@@QEBA?AV?$Optional@H$00@3@XZ
namespace f4m_1426cd180 {
struct OptionalValue {
  volatile int value;
  uint64_t reserved1;
  OptionalValue() : value(0) {}
};

uint32_t * Entitlements_SearchParameters_GetPlatformId(int64_t argument1,uint32_t *argument2)
{
  OptionalValue result;
  *(uint8_t *)(argument2 + 1) = *(uint8_t *)(argument1 + 0x1c);
  if (*(char *)(argument1 + 0x1c) != '\0') {
    *argument2 = *(uint32_t *)(argument1 + 0x18);
  }
  return argument2;
}
}   // namespace f4m_1426cd180

// @f4 0x1426cd1a0
// ?GetProductId@SearchParameters@Entitlements@bnet@@QEBA?AV?$Optional@H$00@3@XZ
namespace f4m_1426cd1b0 {
class Optional
{
public:
    int value;
    uint8_t has;
};

struct ZeroCell
{
    volatile int value;
    int a;
    int b;
};

Optional* Entitlements_SearchParameters_GetProductId(Optional* source, Optional* target)
{
    uint8_t flag = source->has;
    ZeroCell cell;
    cell.value = 0;
    target->has = flag;
    if (source->has != 0)
    {
        target->value = source->value;
    }
    return target;
}
}   // namespace f4m_1426cd1b0
