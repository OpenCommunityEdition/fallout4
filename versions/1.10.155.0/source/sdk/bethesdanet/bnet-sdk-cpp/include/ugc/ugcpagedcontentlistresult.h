#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"

namespace bnet { class UgcContent; }

namespace bnet {

class UgcPagedContentListResult {
public:
    const _impl::FixedVector<UgcContent, 25> *GetContents() const { return m_ugcContents.get(); }
    UniquePtr<_impl::FixedVector<UgcContent, 25> > &&MoveContents();
    unsigned __int64 GetPage() const;
    unsigned __int64 GetPageCount() const;
    unsigned __int64 GetTotalCount() const;
private:
    UgcPagedContentListResult(UniquePtr<_impl::FixedVector<UgcContent, 25> > &&, unsigned __int64, unsigned __int64, unsigned __int64);
    UniquePtr<_impl::FixedVector<UgcContent, 25> > m_ugcContents;
    unsigned __int64 m_page;
    unsigned __int64 m_pageCount;
    unsigned __int64 m_totalCount;
};

}  // namespace bnet
