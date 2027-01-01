#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include <new>

// @f4 0x1426bc5a0
// ?GenerateAddFingerprintUrl@AccountUtil@bnet@@SA?AVUrl@2@PEBD0@Z
namespace f4m_1426bc5b0 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);
extern const char DAT_14306f838[];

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
class AccountUtil
{
public:
    static Url GenerateAddFingerprintUrl(const char* basePath, const char* account);
};
}

// src: PDB 1.10.155 0x1426bc5b0
Url bnet::AccountUtil::GenerateAddFingerprintUrl(const char* basePath, const char* account)
{
    Url url(basePath);
    bnet_Url_AppendPath(&url, account);
    bnet_Url_AppendPath(&url, DAT_14306f838);
    return url;
}
}   // namespace f4m_1426bc5b0

// @f4 0x1426bc600
// ?GenerateAuthUrl@AccountUtil@bnet@@SA?AVUrl@2@PEBD0@Z
namespace f4m_1426bc610 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);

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
class AccountUtil
{
public:
    static Url GenerateAuthUrl(const char* basePath, const char* account);
};
}

// src: PDB 1.10.155 0x1426bc610
Url bnet::AccountUtil::GenerateAuthUrl(const char* basePath, const char* account)
{
    Url url(basePath);
    bnet_Url_AppendPath(&url, account);
    return url;
}
}   // namespace f4m_1426bc610

// @f4 0x1426bc650
// ?GenerateDeletionUrl@AccountUtil@bnet@@SA?AVUrl@2@PEBD0@Z
namespace f4m_1426bc660 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);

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
class AccountUtil
{
public:
    static Url GenerateDeletionUrl(const char* basePath, const char* account);
};
}

// src: PDB 1.10.155 0x1426bc660
Url bnet::AccountUtil::GenerateDeletionUrl(const char* basePath, const char* account)
{
    Url url(basePath);
    bnet_Url_AppendPath(&url, account);
    return url;
}
}   // namespace f4m_1426bc660

// @f4 0x1426bc6a0
// ?GenerateLinkAccountUrl@AccountUtil@bnet@@SA?AVUrl@2@PEBDAEBUExternalAuthInfo@2@@Z
namespace f4m_1426bc6b0 {
struct Source_1426bc6b0 {
    char pad00[8];
    uint32_t id;  // 08
};
void bnet_AccountUtil_GenerateLinkAccountUrl(void* result, void* a, uint32_t id, void* b, uint32_t c);

// Builds the result from a and the source's id.
void* bnet_AccountUtil_GenerateLinkAccountUrl_2(void* result, void* a, Source_1426bc6b0* source, void* b)
{
    bnet_AccountUtil_GenerateLinkAccountUrl(result, a, source->id, b, 0);
    return result;
}
}   // namespace f4m_1426bc6b0

// @f4 0x1426bc6d0
// ?GenerateLinkAccountUrl@AccountUtil@bnet@@SA?AVUrl@2@PEBDW4AuthScheme@2@@Z
namespace f4m_1426bc6e0 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);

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
enum AuthScheme
{
    AuthScheme_Xb1,
    AuthScheme_Ps4,
    AuthScheme_Steam,
    AuthScheme_Google
};

class AccountUtil
{
public:
    static Url GenerateLinkAccountUrl(const char* basePath, AuthScheme scheme);
};
}

// src: PDB 1.10.155 0x1426bc6e0
Url bnet::AccountUtil::GenerateLinkAccountUrl(const char* basePath, AuthScheme scheme)
{
    Url url(basePath);
    const char* name;
    switch (scheme)
    {
    case AuthScheme_Xb1: name = "xb1"; break;
    case AuthScheme_Ps4: name = "ps4"; break;
    case AuthScheme_Steam: name = "steam"; break;
    case AuthScheme_Google: name = "google"; break;
    default: name = ""; break;
    }
    bnet_Url_AppendPath(&url, name);
    return url;
}
}   // namespace f4m_1426bc6e0

// @f4 0x1426bc760
// ?GenerateUnlinkAccountUrl@AccountUtil@bnet@@SA?AVUrl@2@PEBDAEBW4AuthScheme@2@@Z
namespace f4m_1426bc770 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

extern const char DAT_142c4bb83[];
extern const char DAT_14305c60c[];
extern const char DAT_14305c608[];

void bnet_Url_ctor(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);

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
enum AuthScheme
{
    AuthScheme_0,
    AuthScheme_1,
    AuthScheme_Steam,
    AuthScheme_Google
};

class AccountUtil
{
public:
    static Url GenerateUnlinkAccountUrl(const char* basePath, const AuthScheme& scheme);
};
}

// src: PDB 1.10.155 0x1426bc770
Url bnet::AccountUtil::GenerateUnlinkAccountUrl(const char* basePath, const AuthScheme& scheme)
{
    Url url(basePath);
    const char* name;
    switch (scheme)
    {
    case AuthScheme_0: name = DAT_14305c608; break;
    case AuthScheme_1: name = DAT_14305c60c; break;
    case AuthScheme_Steam: name = "steam"; break;
    case AuthScheme_Google: name = "google"; break;
    default: name = DAT_142c4bb83; break;
    }
    bnet_Url_AppendPath(&url, name);
    return url;
}
}   // namespace f4m_1426bc770
