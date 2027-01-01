#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/sdkenums.h"

namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class UgcReleaseNote {
public:
    UgcReleaseNote();
    const char * GetId() const;
    int GetVersion() const;
    const char * GetVersionName() const;
    const char * GetDescription() const;
    bnet::Platform GetPlatform() const;
    const char * GetPublished() const;
    const char * GetUpdated() const;
private:
    bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefId();
    void SetVersion(int);
    bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefVersionName();
    bnet::Platform & GetRefPlatform();
    bnet::_impl::FixedString<512, 1, 0, bnet::_impl::StdAllocator<char> > & GetRefDescription();
    bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefPublished();
    bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefUpdated();
    bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > m_id;  // 0x0
    int m_version;  // 0x30
    bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > m_versionName;  // 0x38
    bnet::_impl::FixedString<512, 1, 0, bnet::_impl::StdAllocator<char> > m_description;  // 0x78
    bnet::Platform m_platform;  // 0x298
    bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > m_published;  // 0x2a0
    bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > m_updated;  // 0x2e8
};

}  // namespace bnet
