#include "f4_common.h"
#include <vector>

// @f4 0x14262d3f0
// ??0UgcEditRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@PEBDAEBVUgcEditInfo@1@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@1@@Z
namespace f4m_14262d400 {
namespace bnet_std { struct void_t; }
struct CbBase_142625850 {};
extern const void *bnet_UgcEditRequest_ENDPOINT;
extern void *bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity, bnet_Logger_s_maxDetail;
extern void (*DAT_1465a34c0)(void *);
extern const char DAT_1430383c0[];
extern void bnet_Logger_Log(int logLevel, char const *format, ...);
extern size_t impl_StringUtil_CodePointLength(const char *text);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator : public std::allocator<T> {
public:
    template<class U> struct rebind { typedef StdAllocator<U> other; };
    StdAllocator() {}
    template<class U> StdAllocator(const StdAllocator<U> &) {}
    T *allocate(size_t count);
    void deallocate(T *p, size_t) { DAT_1465a34c0(p); }
};

template<unsigned N, bool Grow = true, bool Warn = true> class FixedString {
public:
    std::vector<char, StdAllocator<char> > m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];
    bool hasHeapStorage() const { return m_dynamicBuffer.capacity() > 0; }
    const char *data() const { return hasHeapStorage() ? m_dynamicBuffer.data() : m_buffer; }
};

template<class T, unsigned N> class FixedVector : private std::vector<T, StdAllocator<T> > {
    typedef std::vector<T, StdAllocator<T> > Base;
public:
    size_t m_size;
    unsigned char m_buffer[sizeof(T) * N];
    const T *buffer() const { return reinterpret_cast<const T *>(m_buffer); }
    const T *begin() const { return !Base::empty() ? Base::data() : buffer(); }
    const T *end() const { return !Base::empty() ? Base::data() + m_size : buffer() + m_size; }
};
}

template<class T, bool Copyable = true> struct Optional {
    T m_data;
    bool m_hasData;
};

using _impl::FixedString;
using _impl::FixedVector;
enum Platform { Android, XboxOne, PlayStation4, Windows, IOS, Linux, BNet, NintendoNetwork };
class UgcEditInfo {
public:
    FixedString<128> m_title;
    bool m_titleSet;
    FixedString<512, true, false> m_description;
    bool m_descriptionSet;
    FixedVector<FixedString<64>, 40> m_categories;
    bool m_categoriesSet;
    FixedString<50> m_language;
    bool m_languageSet;
    bool m_isPublic, m_isPublicSet;
    bool m_isPublished, m_isPublishedSet;
    FixedVector<FixedString<10>, 16> m_requiredMods;
    bool m_requiredModsSet;
    FixedVector<FixedString<128>, 16> m_requiredDlc;
    bool m_requiredDlcSet;
    FixedVector<Platform, 10> m_publicPlatforms;
    bool m_publicPlatformsSet;
    FixedVector<Platform, 10> m_privatePlatforms;
    bool m_privatePlatformsSet;
    Optional<bool> m_wip;
};

namespace _impl {
namespace _detail {
class ToValue {
    FixedString<1800, true, false> m_str;
public:
    explicit ToValue(char *text);
    const char *data() const { return m_str.data(); }
};
}
class JsonBuilder {
    FixedString<4096> m_json;
    enum Mode { Object, Array };
    struct LevelData { Mode mode; bool needSeparator; };
    FixedVector<LevelData, 6> m_editionStack;
public:
    void AddSeparator();
};
}
}

using bnet::_impl::JsonBuilder;
using bnet::_impl::_detail::ToValue;

// Boolean conversion constructs a temporary in the caller and returns its address.
extern ToValue detail_ToValue_ctor(bool value);
extern void impl_JsonBuilder_AddKeyValue(JsonBuilder *json, const char *key, const char *value);
extern void impl_JsonBuilder_ArrayBegin(JsonBuilder *json, const char *key);
extern void impl_JsonBuilder_Push(JsonBuilder *json, const char *value);
extern void impl_JsonBuilder_ArrayEnd(JsonBuilder *json);
extern void detail_FixedString_Append(JsonBuilder *json, const char *value, size_t size);
extern void impl_JsonBuilder_AddKey(JsonBuilder *json, const char *key);
extern void impl_JsonBuilder_ObjectEnd(JsonBuilder *json);

inline bool LogWarnings() {
    return bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0;
}

class JsonWriter : public JsonBuilder {
public:
    void BeginObject();
    void Append(const char *text) {
        if (!text) {
            if (LogWarnings())
                bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
            return;
        }
        detail_FixedString_Append(this, text, impl_StringUtil_CodePointLength(text));
    }

    void Write(const char *value) {
        AddSeparator();
        Append(ToValue(const_cast<char *>(value)).data());
    }

    void Write(const char *key, const char *value) {
        AddSeparator();
        impl_JsonBuilder_AddKey(this, key);
        Append(ToValue(const_cast<char *>(value)).data());
    }

    void Write(const char *key, bool value) {
        AddSeparator();
        impl_JsonBuilder_AddKey(this, key);
        Append(detail_ToValue_ctor(value).data());
    }
};

extern void bnet_BaseHttpRequest_AddBNETKey(void *request);
extern void bnet_BaseHttpRequest_AddFingerprint(void *request);
extern void bnet_BaseHttpRequest_AddUserToken(void *request, const void *auth, bool enabled);
extern void bnet_BaseHttpRequest_AddContentType(void *request, const char *contentType);

namespace bnet {
class User;
class GlobalInfo;
class HttpResponseInfo;
template<class T, class Info> class Callback : public CbBase_142625850 {};
typedef Callback<bnet_std::void_t, HttpResponseInfo> EditCallback;
template<class CallbackType> class HttpRequest {
public:
    // The base receives a reference to the callback after the method argument.
    HttpRequest(unsigned kind, const void *context, const void *endpoint, unsigned method,
                const CbBase_142625850 &callback, bool retry);
    virtual ~HttpRequest();
    char requestState[0x215d0];
    JsonWriter json;
};
typedef HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> > EditRequest;

class UgcEditRequest : public EditRequest {
public:
    UgcEditRequest(const User &user, const GlobalInfo &context, const char *contentId,
                   const UgcEditInfo &info, const EditCallback &callback);
    virtual ~UgcEditRequest();
};

inline const char *PlatformName(Platform platform) {
    switch (platform) {
    case Android: return "ANDROID";
    case XboxOne: return "XB1";
    case PlayStation4: return "PS4";
    case Windows: return "WINDOWS";
    case IOS: return "iOS";
    case Linux: return "LINUX";
    case BNet: return "BNET";
    case NintendoNetwork: return "NINTENDONETWORK";
    default: return "";
    }
}

// src: PDB 1.10.155
UgcEditRequest::UgcEditRequest(const User &user, const GlobalInfo &context, const char *contentId,
                               const UgcEditInfo &info, const EditCallback &callback)
    : EditRequest(6, &context, bnet_UgcEditRequest_ENDPOINT, 2, callback, false) {
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken(this, &user, true);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
    json.BeginObject();
    impl_JsonBuilder_AddKeyValue(&json, "content_id", contentId);
    if (info.m_titleSet)
        impl_JsonBuilder_AddKeyValue(&json, "title", info.m_title.data());
    if (info.m_descriptionSet)
        impl_JsonBuilder_AddKeyValue(&json, "description", info.m_description.data());
    if (info.m_categoriesSet) {
        impl_JsonBuilder_ArrayBegin(&json, "categories");
        for (const auto &category : info.m_categories)
            impl_JsonBuilder_Push(&json, category.data());
        impl_JsonBuilder_ArrayEnd(&json);
    }
    if (info.m_requiredModsSet) {
        impl_JsonBuilder_ArrayBegin(&json, "required_mods");
        for (const auto &mod : info.m_requiredMods)
            json.Write(mod.data());
        impl_JsonBuilder_ArrayEnd(&json);
    }
    if (info.m_requiredDlcSet) {
        impl_JsonBuilder_ArrayBegin(&json, "required_dlc");
        for (const auto &dlc : info.m_requiredDlc)
            json.Write(dlc.data());
        impl_JsonBuilder_ArrayEnd(&json);
    }
    if (info.m_publicPlatformsSet) {
        impl_JsonBuilder_ArrayBegin(&json, "public_platforms");
        for (Platform platform : info.m_publicPlatforms)
            json.Write(PlatformName(platform));
        impl_JsonBuilder_ArrayEnd(&json);
    }
    if (info.m_privatePlatformsSet) {
        impl_JsonBuilder_ArrayBegin(&json, "private_platforms");
        for (Platform platform : info.m_privatePlatforms)
            json.Write(PlatformName(platform));
        impl_JsonBuilder_ArrayEnd(&json);
    }
    if (info.m_isPublicSet)
        json.Write("is_public", info.m_isPublic);
    if (info.m_isPublishedSet)
        json.Write("is_published", info.m_isPublished);
    if (info.m_languageSet)
        json.Write("lang", info.m_language.data());
    if (info.m_wip.m_hasData)
        json.Write("wip", info.m_wip.m_data);
    impl_JsonBuilder_ObjectEnd(&json);
}
}
}   // namespace f4m_14262d400
