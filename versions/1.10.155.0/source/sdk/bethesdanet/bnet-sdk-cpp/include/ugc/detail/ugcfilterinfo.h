#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"
#include "sdk/sdkenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/platform.h"

namespace bnet {

namespace _detail {

class UgcFilterInfo {
public:
    typedef _impl::FixedString<256> SearchTextStringT;
    UgcFilterInfo() {  }
    void SetSearchText(const char *searchText) {
        m_searchText = searchText;
    }
    bool IsSearchTextSet() const;
    void AddCategory(const char *category) {
        m_categories.push_back(_impl::FixedString<64>());
        m_categories.back() = category;
    }
    bool IsCategoriesSet() const;
    void SetContentName(const char *);
    bool IsContentNameSet() const;
    void SetFranchise(const char *);
    bool IsFranchiseSet() const;
    void SetPlatform(Platform platform) {
        m_platform = PlatformEnumToString(platform);
    }
    bool IsPlatformSet() const;
    void SetProduct(const char *product) {
        m_product = product;
    }
    bool IsProductSet() const;
    void SetCreationClubContent(bool creationClubContent) {
        m_creationClubContent = creationClubContent;
    }
    bool IsCreationClubContentSet() const;
    void SetCreationClubStudioMods(bool);
    void SetCreationClubStudioOwner(bool);
    bool IsCreationClubStudioModsSet() const;
    bool IsCreationClubStudioOwnerSet() const;
protected:
    ~UgcFilterInfo() {  }
private:
    static const unsigned __int64 SEARCH_TEXT_SIZE;
    _impl::FixedString<256> m_searchText;
    _impl::FixedVector<_impl::FixedString<64>, 40> m_categories;
    _impl::FixedString<128> m_contentName;
    _impl::FixedString<128> m_franchise;
    _impl::FixedString<10> m_platform;
    _impl::FixedString<128> m_product;
    Optional<bool, 1> m_creationClubContent;
    Optional<bool, 1> m_creationClubStudioMods;
};

}  // namespace _detail

}  // namespace bnet
