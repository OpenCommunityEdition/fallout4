#include "f4_common.h"
#include <stdexcept>
#include <vector>
#include <new>
#include <type_traits>
#include <utility>
#include <memory>
#include <stdint.h>

// @f4 0x14263cb00
// ??1UgcListFeaturedContentRequest@bnet@@UEAA@XZ
namespace f4m_14263cb10 {
struct Member_14263cb10 {
    ~Member_14263cb10();   // 0x14260c2a0
};

struct Base_14263cb10 {
    virtual ~Base_14263cb10();   // 0x14260c030
};

struct HttpRequest_14263cb10 : public Base_14263cb10 {
    char unk08[0x215d0];
    Member_14263cb10 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14263cb10();
};

// src: PDB 1.10.155
HttpRequest_14263cb10::~HttpRequest_14263cb10() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263cb10

// @f4 0x14263cb60
// ??_GUgcListFeaturedContentRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14263cb70 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14263cb70 {
    ~Member_14263cb70();   // 0x14260c2a0
};

struct Base_14263cb70 {
    virtual ~Base_14263cb70();   // 0x14260c030
};

struct HttpRequest_14263cb70 : public Base_14263cb70 {
    char unk08[0x215d0];
    Member_14263cb70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14263cb70() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14263cb70(HttpRequest_14263cb70* p, unsigned int flags) {
    p->HttpRequest_14263cb70::~HttpRequest_14263cb70();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14263cb70

// @f4 0x14263cde0
// ?BuildUrl@?A0xd45c427e@bnet@@YA?AVUrl@2@AEBVGlobalInfo@2@PEBDAEBUListFeaturedParams@Ugc@2@@Z
namespace f4m_14263cdf0 {
// Builds the featured-content URL for the given path: starts from the path,
// then appends the product, the platform (the requested browse platform when
// set, the current platform otherwise) and the two Creation Club flags as
// query parameters.

namespace bnet
{
    enum Platform
    {
        PlatformUnknown
    };

    const char* PlatformEnumToString(Platform platform);
}

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* path) { bnet_Url_ctor(path); }
    ~bnet_Url_dtor();

    void bnet_Url_ctor(const char* path); // bnet_Url_dtor constructor (src: PDB 1.10.155)
    void bnet_Url_AppendQuery(const char* key, const char* value); // AppendQuery (src: PDB 1.10.155)

private:
    char m_url[0xfc0];
    bool m_queryStarted;
    char m_querySeparator;
    uint8_t unknown0fc2[6];
};

class GlobalInfo
{
public:
    const char* bnet_GlobalInfo_GetProduct() const; // GetProduct (src: PDB 1.10.155)
};

struct OptionalPlatform
{
    bnet::Platform m_data;
    bool m_hasData;
};

// View of an OptionalPlatform whose data member refers to the original
// storage instead of copying the platform value.
struct OptionalPlatformRef
{
    const bnet::Platform& m_data;
    bool m_hasData;

    OptionalPlatformRef(const OptionalPlatform& other) : m_data(other.m_data), m_hasData(other.m_hasData) {}
};

struct FeaturedParams
{
    bool CreationClubMod;
    bool CreationClubStudioOwner;
    OptionalPlatform BrowsePlatform;
};

bnet::Platform bnet_GetCurrentPlatform(); // GetCurrentPlatform (src: PDB 1.10.155)

bnet_Url_dtor FUN_14263cde0(const GlobalInfo& info, const char* path, const FeaturedParams& params)
{
    bnet_Url_dtor url(path);
    url.bnet_Url_AppendQuery("product", info.bnet_GlobalInfo_GetProduct());

    bnet::Platform platform = bnet_GetCurrentPlatform();
    OptionalPlatformRef browsePlatform = params.BrowsePlatform;
    if (browsePlatform.m_hasData)
        platform = browsePlatform.m_data;

    url.bnet_Url_AppendQuery("platform", bnet::PlatformEnumToString(platform));
    url.bnet_Url_AppendQuery("cc_mods", params.CreationClubMod ? "true" : "false");
    url.bnet_Url_AppendQuery("cc_studio_owner", params.CreationClubStudioOwner ? "true" : "false");
    return url;
}
}   // namespace f4m_14263cdf0

// @f4 0x14263cec0
// ?BuildUrl@?A0xd45c427e@bnet@@YA?AVUrl@2@AEBVGlobalInfo@2@PEBDW4Platform@2@@Z
namespace f4m_14263ced0 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);
extern const char DAT_143054e28[];
extern const char DAT_1430567e8[];

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor(this, text); }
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
enum Platform : int;
const char* PlatformEnumToString(Platform platform);
}

namespace bnet
{
class GlobalInfo;
}

const char* bnet_GlobalInfo_GetProduct(const bnet::GlobalInfo& info);

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ProductPlatformFile
{
// src: PDB 1.10.155 0x14263ced0
Url BuildUrl(const GlobalInfo& info, const char* basePath, Platform platform)
{
    Url url(basePath);
    bnet_Url_AppendQuery(&url, DAT_143054e28, bnet_GlobalInfo_GetProduct(info));
    bnet_Url_AppendQuery(&url, DAT_1430567e8, PlatformEnumToString(platform));
    return url;
}
}
}
}   // namespace f4m_14263ced0
