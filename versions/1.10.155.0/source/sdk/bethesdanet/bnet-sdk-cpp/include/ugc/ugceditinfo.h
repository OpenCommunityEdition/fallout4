#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/language.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"
#include "sdk/sdkenums.h"

namespace bnet { class UgcContent; }
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class UgcEditInfo {
public:
    UgcEditInfo(const bnet::UgcContent &);
    UgcEditInfo();
    void SetTitle(const char * title);
    void TouchTitle();
    void SetDescription(const char * description);
    void TouchDescription();
    void AddCategory(const char * category);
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
    void SetLanguage(bnet::Language);
    void TouchLanguage();
    void SetWorkInProgress(bool);
    void TouchWorkInProgress();
    void AddPublicPlatform(bnet::Platform platform);
    bool RemovePublicPlatform(bnet::Platform);
    void AddPrivatePlatform(bnet::Platform);
    bool RemovePrivatePlatform(bnet::Platform);
private:
    bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > m_title;  // 0x0
    bool m_titleSet;  // 0xa0
    bnet::_impl::FixedString<512, 1, 0, bnet::_impl::StdAllocator<char> > m_description;  // 0xa8
    bool m_descriptionSet;  // 0x2c8
    bnet::_impl::FixedVector<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> >, 40, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > > > m_categories;  // 0x2d0
    bool m_categoriesSet;  // 0x11f0
    bnet::_impl::FixedString<50, 1, 1, bnet::_impl::StdAllocator<char> > m_language;  // 0x11f8
    bool m_languageSet;  // 0x1250
    bool m_isPublic;  // 0x1251
    bool m_isPublicSet;  // 0x1252
    bool m_isPublished;  // 0x1253
    bool m_isPublishedSet;  // 0x1254
    bnet::_impl::FixedVector<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> >, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > > > m_requiredMods;  // 0x1258
    bool m_requiredModsSet;  // 0x1578
    bnet::_impl::FixedVector<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> >, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > > > m_requiredDlc;  // 0x1580
    bool m_requiredDlcSet;  // 0x1fa0
    bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator<bnet::Platform> > m_publicPlatforms;  // 0x1fa8
    bool m_publicPlatformsSet;  // 0x1ff0
    bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator<bnet::Platform> > m_privatePlatforms;  // 0x1ff8
    bool m_privatePlatformsSet;  // 0x2040
    bnet::Optional<bool, 1> m_wip;  // 0x2041
};

}  // namespace bnet
