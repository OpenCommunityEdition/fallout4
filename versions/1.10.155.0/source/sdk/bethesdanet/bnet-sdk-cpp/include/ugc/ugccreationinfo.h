#pragma once
#include <iterator>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/language.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"
#include "sdk/sdkenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/platform.h"

namespace bnet {

class UgcCreationInfo {
public:
    typedef _impl::FixedString<128> ProductNameStringT;
    UgcCreationInfo(const char *, const char *, const char *, const _impl::FixedVector<_impl::FixedString<64>, 40> &, Language,
        const char *, const _impl::FixedVector<Platform, 10> &);
    UgcCreationInfo(const char *title, const char *description, Platform platform)
        : m_title(title), m_description(description), m_notesSet(false), m_langSet(false), m_lang(LanguageEnumToString(Language::ENGLISH)),
          m_productNameSet(false) {
        m_platforms.push_back(platform);
    }
    UgcCreationInfo(const char *, const char *);

    template <class Platforms>
    UgcCreationInfo(const char *title, const char *description, Platforms &&platforms)
        : m_title(title), m_description(description), m_notesSet(false), m_langSet(false), m_lang(LanguageEnumToString(Language::ENGLISH)),
          m_productNameSet(false),
          m_platforms(std::begin(platforms), std::end(platforms)) {}

    void SetTitle(const char *);
    void SetDescription(const char *);
    void SetNotes(const char *);
    void SetLanguage(Language);
    void SetProductName(const char *productName) {
        m_productNameSet = true;
        m_productName = productName;
    }
    void SetWorkInProgress(bool);
    void AddCategory(const char *category) {
        m_categories.push_back(category);
    }
    void AddPlatform(Platform);
    void AddRequiredMod(const char *);
    void AddRequiredDlc(const char *);
    void AddAllPlatforms();
    void SetCreationClubContent(bool value) {
        m_cc_isCreationClubContent = value;
    }
    void SetCreationClubAuthorEmail(const char *email) {
        m_cc_authorEmail = email;
    }
    void SetIsBundle(bool isBundle) {
        m_isBundle = isBundle;
    }
private:
    _impl::FixedString<128> m_title;
    _impl::FixedString<512, true, false> m_description;
    bool m_notesSet;
    _impl::FixedString<256> m_notes;
    _impl::FixedVector<_impl::FixedString<64>, 40> m_categories;
    bool m_langSet;
    _impl::FixedString<50> m_lang;
    bool m_productNameSet;
    _impl::FixedString<128> m_productName;
    _impl::FixedVector<Platform, 10> m_platforms;
    _impl::FixedVector<_impl::FixedString<10>, 16> m_requiredMods;
    _impl::FixedVector<_impl::FixedString<32>, 16> m_requiredDlcs;
    Optional<bool, 1> m_wip;
    Optional<bool, 1> m_cc_isCreationClubContent;
    Optional<bool, 1> m_isBundle;
    _impl::FixedString<96> m_cc_authorEmail;
};

}  // namespace bnet
