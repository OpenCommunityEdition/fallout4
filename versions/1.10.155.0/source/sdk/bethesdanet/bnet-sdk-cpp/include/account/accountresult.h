#pragma once
#include <utility>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"

namespace bnet { class LegalDocument; class User; }

namespace bnet {

class AccountResult {
public:
    User *GetUser() { return m_user.get(); }
    const User *GetUser() const { return m_user.get(); }
    const _impl::FixedVector<LegalDocument, 5> *GetUnacceptedDocs() const;
    UniquePtr<User> &&MoveUser() { return std::move(m_user); }
    UniquePtr<_impl::FixedVector<LegalDocument, 5> > &&MoveUnacceptedDocs();
private:
    UniquePtr<User> m_user;
    UniquePtr<_impl::FixedVector<LegalDocument, 5> > m_unacceptedDocs;
};

}  // namespace bnet
