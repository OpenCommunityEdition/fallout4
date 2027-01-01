#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/language.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"
#include "sdk/sdkenums.h"

namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class UgcCreationInfo {
public:
    typedef bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > ProductNameStringT;
    UgcCreationInfo(const char *, const char *, const char *, const bnet::_impl::FixedVector<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> >, 40, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > > > &, bnet::Language, const char *, const bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator<bnet::Platform> > &);
    UgcCreationInfo(const char * title, const char * description, bnet::Platform platform);
    UgcCreationInfo(const char *, const char *);
    void SetTitle(const char *);
    void SetDescription(const char *);
    void SetNotes(const char *);
    void SetLanguage(bnet::Language);
    void SetProductName(const char * productName);
    void SetWorkInProgress(bool);
    void AddCategory(const char * category);
    void AddPlatform(bnet::Platform);
    void AddRequiredMod(const char *);
    void AddRequiredDlc(const char *);
    void AddAllPlatforms();
    void SetCreationClubContent(bool value);
    void SetCreationClubAuthorEmail(const char * email);
    void SetIsBundle(bool isBundle);
private:
    bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > m_title;  // 0x0
    bnet::_impl::FixedString<512, 1, 0, bnet::_impl::StdAllocator<char> > m_description;  // 0xa0
    bool m_notesSet;  // 0x2c0
    bnet::_impl::FixedString<256, 1, 1, bnet::_impl::StdAllocator<char> > m_notes;  // 0x2c8
    bnet::_impl::FixedVector<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> >, 40, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > > > m_categories;  // 0x3e8
    bool m_langSet;  // 0x1308
    bnet::_impl::FixedString<50, 1, 1, bnet::_impl::StdAllocator<char> > m_lang;  // 0x1310
    bool m_productNameSet;  // 0x1368
    bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > m_productName;  // 0x1370
    bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator<bnet::Platform> > m_platforms;  // 0x1410
    bnet::_impl::FixedVector<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> >, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > > > m_requiredMods;  // 0x1458
    bnet::_impl::FixedVector<bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> >, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > > > m_requiredDlcs;  // 0x1778
    bnet::Optional<bool, 1> m_wip;  // 0x1b98
    bnet::Optional<bool, 1> m_cc_isCreationClubContent;  // 0x1b9a
    bnet::Optional<bool, 1> m_isBundle;  // 0x1b9c
    bnet::_impl::FixedString<96, 1, 1, bnet::_impl::StdAllocator<char> > m_cc_authorEmail;  // 0x1ba0
};

}  // namespace bnet
