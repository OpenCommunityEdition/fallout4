#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/language.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"
#include "sdk/sdkenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/platform.h"

namespace bnet { class UgcContent; }

namespace bnet {

class UgcEditInfo {
public:
    UgcEditInfo(const UgcContent &);
    UgcEditInfo()
        : m_titleSet(false), m_descriptionSet(false), m_categoriesSet(false), m_language(LanguageEnumToString(Language::ENGLISH)),
          m_languageSet(false), m_isPublic(false), m_isPublicSet(false), m_isPublished(false), m_isPublishedSet(false),
          m_requiredModsSet(false), m_requiredDlcSet(false), m_publicPlatformsSet(false), m_privatePlatformsSet(false) {}
    void SetTitle(const char *title) {
        m_title = title;
        m_titleSet = true;
    }
    void TouchTitle();
    void SetDescription(const char *description) {
        m_description = description;
        m_descriptionSet = true;
    }
    void TouchDescription();
    void AddCategory(const char *category) {
        m_categories.push_back(category);
        m_categoriesSet = true;
    }
    bool RemoveCategory(const char *);
    void TouchCategories();
    void AddRequiredMod(const char *);
    bool RemoveRequiredMod(const char *);
    void TouchRequiredMods();
    void AddRequiredDlc(const char *);
    bool RemoveRequiredDlc(const char *);
    void TouchRequiredDlc();
    void SetPublic(bool);
    void TouchPublic();
    void SetPublished(bool);
    void TouchPublished();
    void TouchAll();
    bool IsUpdateRequired() const;
    void SetLanguage(Language);
    void TouchLanguage();
    void SetWorkInProgress(bool);
    void TouchWorkInProgress();
    void AddPublicPlatform(Platform platform) {
        m_publicPlatforms.push_back(platform);
        m_publicPlatformsSet = true;
    }
    bool RemovePublicPlatform(Platform);
    void AddPrivatePlatform(Platform);
    bool RemovePrivatePlatform(Platform);
private:
    _impl::FixedString<128> m_title;
    bool m_titleSet;
    _impl::FixedString<512, true, false> m_description;
    bool m_descriptionSet;
    _impl::FixedVector<_impl::FixedString<64>, 40> m_categories;
    bool m_categoriesSet;
    _impl::FixedString<50> m_language;
    bool m_languageSet;
    bool m_isPublic;
    bool m_isPublicSet;
    bool m_isPublished;
    bool m_isPublishedSet;
    _impl::FixedVector<_impl::FixedString<10>, 16> m_requiredMods;
    bool m_requiredModsSet;
    _impl::FixedVector<_impl::FixedString<128>, 16> m_requiredDlc;
    bool m_requiredDlcSet;
    _impl::FixedVector<Platform, 10> m_publicPlatforms;
    bool m_publicPlatformsSet;
    _impl::FixedVector<Platform, 10> m_privatePlatforms;
    bool m_privatePlatformsSet;
    Optional<bool, 1> m_wip;
};

}  // namespace bnet
