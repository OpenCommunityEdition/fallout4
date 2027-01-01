#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"
#include "sdk/sdkenums.h"

namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

namespace _detail {

class UgcFilterInfo {
public:
    typedef bnet::_impl::FixedString<256, 1, 1, bnet::_impl::StdAllocator<char> > SearchTextStringT;
    UgcFilterInfo();
    void SetSearchText(const char * searchText);
    bool IsSearchTextSet() const;
    void AddCategory(const char * category);
    bool IsCategoriesSet() const;
    void SetContentName(const char *);
    bool IsContentNameSet() const;
    void SetFranchise(const char *);
    bool IsFranchiseSet() const;
    void SetPlatform(bnet::Platform platform);
    bool IsPlatformSet() const;
    void SetProduct(const char * product);
    bool IsProductSet() const;
    void SetCreationClubContent(bool creationClubContent);
    bool IsCreationClubContentSet() const;
    void SetCreationClubStudioMods(bool);
    void SetCreationClubStudioOwner(bool);
    bool IsCreationClubStudioModsSet() const;
    bool IsCreationClubStudioOwnerSet() const;
protected:
    ~UgcFilterInfo();
private:
    static const unsigned __int64 SEARCH_TEXT_SIZE;
    bnet::_impl::FixedString<256, 1, 1, bnet::_impl::StdAllocator<char> > m_searchText;  // 0x0
    bnet::_impl::FixedVector<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> >, 40, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > > > m_categories;  // 0x120
    bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > m_contentName;  // 0x1040
    bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > m_franchise;  // 0x10e0
    bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > m_platform;  // 0x1180
    bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > m_product;  // 0x11b0
    bnet::Optional<bool, 1> m_creationClubContent;  // 0x1250
    bnet::Optional<bool, 1> m_creationClubStudioMods;  // 0x1252
};

}  // namespace _detail

}  // namespace bnet
