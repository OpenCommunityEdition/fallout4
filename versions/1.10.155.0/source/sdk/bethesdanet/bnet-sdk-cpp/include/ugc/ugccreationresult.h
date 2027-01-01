#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/ugccreationclubauthordata.h"

namespace bnet { namespace Ugc { class CreationClubAuthorData; }}

namespace bnet {

class UgcCreationResult {
public:
    int GetEntitlementId() const;
    const char *GetDocumentId() const { return m_documentId.c_str(); }
    bool HasCreationClubAuthorData() const;
    const Ugc::CreationClubAuthorData &GetCreationClubAuthorData() const;
private:
    UgcCreationResult(int, _impl::FixedString<10> &&);
    int m_entitlementId;
    _impl::FixedString<10> m_documentId;
    Optional<Ugc::CreationClubAuthorData, 1> m_cc_authorData;
};

}  // namespace bnet
