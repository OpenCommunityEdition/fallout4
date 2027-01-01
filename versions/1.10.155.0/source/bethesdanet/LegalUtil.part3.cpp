#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1426ba360
// ?GenerateListRequiredUrl@LegalUtil@bnet@@SA?AVUrl@2@PEBDW4Platform@2@W4Language@2@AEBVDocumentFormat@Legal@2@W4Country@2@@Z
namespace f4m_1426ba370 {
int RemapCodes8And11(int code);
const char* bnet_LanguageEnumToString(int language);

class Result_FUN_1426ba3f0
{
public:
	Result_FUN_1426ba3f0(void* a, int b, const char* lang, void* extra, int flag);
	~Result_FUN_1426ba3f0();

	void* data;
};

Result_FUN_1426ba3f0 bnet_LegalUtil_GenerateListRequiredUrl(void* a, int b, int code, void* extra, int flag)
{
	const char* lang = bnet_LanguageEnumToString(RemapCodes8And11(code));
	return Result_FUN_1426ba3f0(a, b, lang, extra, flag);
}
}   // namespace f4m_1426ba370

// @f4 0x1426ba3e0
// ?ListRequiredUrl@?A0x37817b7c@bnet@@YA?AVUrl@2@QEBDW4Platform@2@0AEBVDocumentFormat@Legal@2@W4Country@2@@Z
namespace f4m_1426ba3f0 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const bnet_Url_dtor& other);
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
enum Country : int;
}

Url FUN_1426ba440(const char* basePath, bnet::Platform platform, const char* language, bnet::Country country);

namespace bnet
{
namespace Legal
{
// A format name, kept in its own buffer unless it outgrows it.
class DocumentFormat
{
public:
    const char* first;
    const char* last;
    const char* limit;
    uint64_t length;
    char local[1];
};
}
}

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ListRequiredFile
{
// src: PDB 1.10.155 0x1426ba3f0
Url ListRequiredUrl(const char* const basePath, Platform platform, const char* const language, const Legal::DocumentFormat& format, Country country)
{
    Url url = FUN_1426ba440(basePath, platform, language, country);
    const char* name = format.first;
    if (format.limit - name == 0)
        name = format.local;
    bnet_Url_AppendQuery(&url, "format", name);
    return url;
}
}
}
}   // namespace f4m_1426ba3f0

// @f4 0x1426ba440
// ?ListRequiredUrl@?A0x37817b7c@bnet@@YA?AVUrl@2@QEBDW4Platform@2@0W4Country@2@@Z
namespace f4m_1426ba450 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const bnet_Url_dtor& other);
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
enum Country : int;
}

Url FUN_1426ba4a0(const char* basePath, bnet::Platform platform, bnet::Country country);

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ListRequiredFile
{
// src: PDB 1.10.155 0x1426ba450
Url ListRequiredUrl(const char* const basePath, Platform platform, const char* const language, Country country)
{
    Url url = FUN_1426ba4a0(basePath, platform, country);
    bnet_Url_AppendQuery(&url, "language", language);
    return url;
}
}
}
}   // namespace f4m_1426ba450

// @f4 0x1426ba4a0
// ?ListRequiredUrl@?A0x37817b7c@bnet@@YA?AVUrl@2@QEBDW4Platform@2@W4Country@2@@Z
namespace f4m_1426ba4b0 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text, char separator);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);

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
enum Platform : int;
enum Country : int;
const char* PlatformEnumToString(Platform platform);
}

const char* bnet_CountryEnumToString(bnet::Country country);

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ListRequiredFile
{
// src: PDB 1.10.155 0x1426ba4b0
Url ListRequiredUrl(const char* const basePath, Platform platform, Country country)
{
    Url url(basePath, '&');
    bnet_Url_AppendQuery(&url, "platform", PlatformEnumToString(platform));
    bnet_Url_AppendQuery(&url, "country", bnet_CountryEnumToString(country));
    return url;
}
}
}
}   // namespace f4m_1426ba4b0
