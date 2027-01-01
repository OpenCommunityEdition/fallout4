#include "f4_common.h"
#include <vector>
#include <new>

// @f4 0x1426ba060
// ?GenerateAcceptUrl@LegalUtil@bnet@@SA?AVUrl@2@PEBDH@Z
namespace f4m_1426ba070 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);
extern const char DAT_142c4c18c[];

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

extern void (*DAT_1465a34c0)(void*);

// A number formatted as text.
struct NumberText
{
    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[16];

    NumberText() : first(nullptr), limit(nullptr), length(0)
    {
        local[0] = 0;
        last = first;
    }
    ~NumberText()
    {
        if (first)
            DAT_1465a34c0(first);
    }
    const char* Data() const { return limit - first ? first : local; }
    NumberText& detail_FixedString_format(const char* format, ...);
};

namespace bnet
{
class LegalUtil
{
public:
    static Url GenerateAcceptUrl(const char* basePath, int documentId);
};
}

// src: PDB 1.10.155 0x1426ba070
Url bnet::LegalUtil::GenerateAcceptUrl(const char* basePath, int documentId)
{
    Url url(basePath);
    NumberText number;
    number.detail_FixedString_format(DAT_142c4c18c, documentId);
    bnet_Url_AppendPath(&url, number.Data());
    return url;
}
}   // namespace f4m_1426ba070

// @f4 0x1426ba120
// ?GenerateListRequiredUrl@LegalUtil@bnet@@SA?AVUrl@2@AEBVGlobalInfo@2@PEBDW4Platform@2@W4Country@2@@Z
namespace f4m_1426ba130 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
};

namespace _detail {

// The heap part of a FixedString: it frees the block the characters moved to once they outgrew the buffer.
template <class T, class Allocator>
class FixedStringStorage {
public:
    FixedStringStorage() : pBegin(0), pCapacity(0) {}
    ~FixedStringStorage() {
        if (pBegin)
            DAT_1465a34c0(pBegin);
    }

protected:
    T* pBegin;
    T* pEnd;
    T* pCapacity;
};

// src: the shared map's FixedString<char,32,1,1,StdAllocator<char> >::Append.
template <class T, int N, int A, int B, class Allocator>
class FixedString : public FixedStringStorage<T, Allocator> {
public:
    explicit FixedString(const T* apText) {
        Clear();
        Append(apText);
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        this->pEnd = this->pBegin;
    }

private:
    void Append(const T* apText);

    unsigned __int64 uiLength;
    T acBuffer[N];
};

}  // namespace _detail
}  // namespace _impl

namespace Legal {

// A document format name held in a fixed-size string.
class DocumentFormat {
public:
    explicit DocumentFormat(const char* customFormat)
        : m_format(customFormat) {}

private:
    _impl::_detail::FixedString<char, 32, 1, 1, _impl::StdAllocator<char> > m_format;
};

}  // namespace Legal

enum Platform {
    PlatformNone
};

enum Country {
    CountryNone
};

enum Language {
    LanguageNone
};

// The result handed back: a built url with its length and capacity.
class Url {
public:
    ~Url();

    void* pData;
    unsigned __int64 uiSize;
    unsigned __int64 uiCapacity;
};

// The account's global settings: whether a default document format is in use, and the language.
class GlobalInfo {
};

class LegalUtil {
public:
    static Url GenerateListRequiredUrl(const GlobalInfo& arInfo, const char* apSource, Platform aiPlatform,
                                       Country aiCountry);
};

}  // namespace bnet

bool bnet_GlobalInfo_HasDefaultLegalDocumentFormat(const bnet::GlobalInfo* apInfo);         // whether a default document format is in use
const char* bnet_GlobalInfo_GetDefaultLegalDocumentFormat(const bnet::GlobalInfo* apInfo);   // the default document format
int bnet_GlobalInfo_GetLanguage(const bnet::GlobalInfo* apInfo);           // the account's language
const char* bnet_LanguageEnumToString(int aiLanguage);                   // the language's code
bnet::Url FUN_1426ba3e0(const char* apSource, int aiPlatform, const char* apLanguage,
                        const bnet::Legal::DocumentFormat& arFormat, int aiCountry);
bnet::Url FUN_1426ba440(const char* apSource, int aiPlatform, const char* apLanguage, int aiCountry);

// src: PDB 1.10.155 0x1426ba130
bnet::Url bnet::LegalUtil::GenerateListRequiredUrl(const GlobalInfo& arInfo, const char* apSource,
                                                   Platform aiPlatform, Country aiCountry) {
    if (bnet_GlobalInfo_HasDefaultLegalDocumentFormat(&arInfo)) {
        bnet::Legal::DocumentFormat format(bnet_GlobalInfo_GetDefaultLegalDocumentFormat(&arInfo));
        const char* language = bnet_LanguageEnumToString(bnet_GlobalInfo_GetLanguage(&arInfo));
        return FUN_1426ba3e0(apSource, (int)aiPlatform, language, format, (int)aiCountry);
    }
    const char* language = bnet_LanguageEnumToString(bnet_GlobalInfo_GetLanguage(&arInfo));
    return FUN_1426ba440(apSource, (int)aiPlatform, language, (int)aiCountry);
}
}   // namespace f4m_1426ba130

// @f4 0x1426ba240
// ?GenerateListRequiredUrl@LegalUtil@bnet@@SA?AVUrl@2@AEBVGlobalInfo@2@PEBDW4Platform@2@W4Language@2@W4Country@2@@Z
namespace f4m_1426ba250 {
extern int RemapCodes8And11(int language);

namespace bnet {
extern void (*DAT_1465a34c0)(void*);

namespace _impl {
template <class T> class StdAllocator : public std::allocator<T> {
public:
    template<class U> struct rebind { typedef StdAllocator<U> other; };
    void deallocate(T* data, size_t) { DAT_1465a34c0(data); }
    T* allocate(size_t);
};
namespace _detail {
template<class Char, size_t Capacity, int Grow, int Flags, class Allocator>
class FixedString {
public:
    FixedString(const Char* text) : length(0) {
        buffer[0] = 0;
        overflow.clear();
        Append(text);
    }
private:
    void Append(const Char* text);
    std::vector<Char, Allocator> overflow;
    size_t length;
    Char buffer[Capacity];
};
}
}

typedef _impl::_detail::FixedString<char, 32, 1, 1, _impl::StdAllocator<char> > FormatString;
namespace Legal {
class DocumentFormat {
public:
    DocumentFormat(const char* text) : name(text) {}
    FormatString name;
};
}
class Url {
public:
    ~Url();
private:
    _impl::_detail::FixedString<char, 4000, 1, 1, _impl::StdAllocator<char> > text;
    bool hasParameters;
    char separator;
};
class ClientContext;
enum Platform : int;
enum Country : int;
extern bool bnet_GlobalInfo_HasDefaultLegalDocumentFormat(const ClientContext* context);
extern const char* bnet_GlobalInfo_GetDefaultLegalDocumentFormat(const ClientContext* context);
extern const char* bnet_LanguageEnumToString(int language);
extern Url FUN_1426ba3e0(const char* path, Platform platform, const char* language,
                         const Legal::DocumentFormat& format, Country country);
extern Url FUN_1426ba440(const char* path, Platform platform, const char* language, Country country);

Url bnet_LegalUtil_GenerateListRequiredUrl(const ClientContext* context, const char* path, Platform platform, int language, Country country)
{
    if (bnet_GlobalInfo_HasDefaultLegalDocumentFormat(context)) {
        Legal::DocumentFormat format(bnet_GlobalInfo_GetDefaultLegalDocumentFormat(context));
        const char* locale = bnet_LanguageEnumToString(RemapCodes8And11(language));
        return FUN_1426ba3e0(path, platform, locale, format, country);
    }
    const char* locale = bnet_LanguageEnumToString(RemapCodes8And11(language));
    return FUN_1426ba440(path, platform, locale, country);
}
}
}   // namespace f4m_1426ba250
