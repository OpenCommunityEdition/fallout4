#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"

namespace bnet { class LegalDocument; class User; }
namespace bnet { namespace _impl { template <class T, int U, int V, class W> class FixedVector; template <class T> class StdAllocator; }}

namespace bnet {

class AccountResult {
public:
    bnet::User * GetUser();
    const bnet::User * GetUser() const;
    const bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > * GetUnacceptedDocs() const;
    bnet::UniquePtr<bnet::User> && MoveUser();
    bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > > && MoveUnacceptedDocs();
private:
    bnet::UniquePtr<bnet::User> m_user;  // 0x0
    bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > > m_unacceptedDocs;  // 0x10
};

}  // namespace bnet
