#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/fixedpool.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/pooledbuffer.h"

namespace bnet { class LegalDocumentContent; }

namespace bnet {

class LegalDocumentContent {
    LegalDocumentContent(const LegalDocumentContent &);
public:
    LegalDocumentContent(LegalDocumentContent &&);
    LegalDocumentContent();
private:
    LegalDocumentContent &operator=(const LegalDocumentContent &);
public:
    LegalDocumentContent &operator=(LegalDocumentContent &&);
    char *c_str() const { return reinterpret_cast<char *>(m_buffer.get()); }
private:
    _impl::PooledBuffer &GetBuffer();
    static const unsigned __int64 DOCUMENT_SIZE;
    static const unsigned __int64 DOCUMENT_COUNT;
    static _impl::FixedPool<163840, 3> s_fixedPool;
    _impl::PooledBuffer m_buffer;
};

}  // namespace bnet
