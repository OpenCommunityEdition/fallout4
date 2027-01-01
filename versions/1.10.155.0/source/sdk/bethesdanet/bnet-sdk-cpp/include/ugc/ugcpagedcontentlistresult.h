#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"

namespace bnet { class UgcContent; }
namespace bnet { namespace _impl { template <class T, int U, int V, class W> class FixedVector; template <class T> class StdAllocator; }}

namespace bnet {

class UgcPagedContentListResult {
public:
    const bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > * GetContents() const;
    bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > > && MoveContents();
    unsigned __int64 GetPage() const;
    unsigned __int64 GetPageCount() const;
    unsigned __int64 GetTotalCount() const;
private:
    UgcPagedContentListResult(bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > > &&, unsigned __int64, unsigned __int64, unsigned __int64);
    bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > > m_ugcContents;  // 0x0
    unsigned __int64 m_page;  // 0x10
    unsigned __int64 m_pageCount;  // 0x18
    unsigned __int64 m_totalCount;  // 0x20
};

}  // namespace bnet
