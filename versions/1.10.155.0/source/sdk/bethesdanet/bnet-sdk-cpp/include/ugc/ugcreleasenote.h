#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/sdkenums.h"

namespace bnet {

class UgcReleaseNote {
public:
    UgcReleaseNote();
    const char *GetId() const { return m_id.c_str(); }
    int GetVersion() const { return m_version; }
    const char *GetVersionName() const { return m_versionName.c_str(); }
    const char *GetDescription() const { return m_description.c_str(); }
    Platform GetPlatform() const;
    const char *GetPublished() const { return m_published.c_str(); }
    const char *GetUpdated() const { return m_updated.c_str(); }
private:
    _impl::FixedString<10> &GetRefId();
    void SetVersion(int);
    _impl::FixedString<32> &GetRefVersionName();
    Platform &GetRefPlatform();
    _impl::FixedString<512, true, false> &GetRefDescription();
    _impl::FixedString<33> &GetRefPublished();
    _impl::FixedString<33> &GetRefUpdated();
    _impl::FixedString<10> m_id;
    int m_version;
    _impl::FixedString<32> m_versionName;
    _impl::FixedString<512, true, false> m_description;
    Platform m_platform;
    _impl::FixedString<33> m_published;
    _impl::FixedString<33> m_updated;
};

}  // namespace bnet
