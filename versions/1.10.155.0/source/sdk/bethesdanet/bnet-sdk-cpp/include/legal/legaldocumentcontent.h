#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/pooledbuffer.h"

namespace bnet { class LegalDocumentContent; }
namespace bnet { namespace _impl { template <int T, int U> class FixedPool; }}

namespace bnet {

class LegalDocumentContent {
    LegalDocumentContent(const bnet::LegalDocumentContent &);
public:
    LegalDocumentContent(bnet::LegalDocumentContent &&);
    LegalDocumentContent();
private:
    bnet::LegalDocumentContent & operator=(const bnet::LegalDocumentContent &);
public:
    bnet::LegalDocumentContent & operator=(bnet::LegalDocumentContent &&);
    char * c_str() const;
private:
    bnet::_impl::PooledBuffer & GetBuffer();
    static const unsigned __int64 DOCUMENT_SIZE;
    static const unsigned __int64 DOCUMENT_COUNT;
    static bnet::_impl::FixedPool<163840, 3> s_fixedPool;
    bnet::_impl::PooledBuffer m_buffer;  // 0x0
};

}  // namespace bnet
