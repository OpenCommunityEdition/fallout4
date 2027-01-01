#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"

namespace bnet { namespace Ugc { class CreationClubAuthorData; }}
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class UgcCreationResult {
public:
    int GetEntitlementId() const;
    const char * GetDocumentId() const;
    bool HasCreationClubAuthorData() const;
    const bnet::Ugc::CreationClubAuthorData & GetCreationClubAuthorData() const;
private:
    UgcCreationResult(int, bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > &&);
    int m_entitlementId;  // 0x0
    bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > m_documentId;  // 0x8
    bnet::Optional<bnet::Ugc::CreationClubAuthorData, 1> m_cc_authorData;  // 0x38
};

}  // namespace bnet
