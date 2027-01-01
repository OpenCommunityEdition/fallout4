#pragma once
#include "bsplatform/bsplatformenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"

namespace bnet { class AsyncOperationProxy; class FileChunk; class FileDownloader; class HttpResponseInfo; class LegalDocument; class LegalDocumentContent; template <class T, class U> class Callback; }
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}
namespace bnet_std { struct void_t; }

namespace bnet {

class LegalDocument {
    LegalDocument(const bnet::LegalDocument &);
    LegalDocument(int, bnet::_impl::FixedString<70, 1, 1, bnet::_impl::StdAllocator<char> > &&, bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > &&, bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > &&);
public:
    LegalDocument(bnet::LegalDocument &&);
private:
    bnet::LegalDocument & operator=(const bnet::LegalDocument &);
public:
    bnet::LegalDocument & operator=(bnet::LegalDocument &&);
    int GetId() const;
    const char * GetUrl() const;
    const char * GetType() const;
    const char * GetName() const;
    bnet::AsyncOperationProxy DownloadContent(const bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> &);
    const bnet::LegalDocumentContent * GetContent() const;
    unsigned __int64 GetContentSize() const;
    bnet::UniquePtr<bnet::LegalDocumentContent> && MoveContent();
    bool IsContentDownloaded() const;
private:
    void OnChunkDownloaded(unsigned __int64, bnet::UniquePtr<bnet::FileChunk> &&, bnet::BNetError, const bnet::HttpResponseInfo &);
    bnet::FileDownloader * CreateDownloader(const bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> &);
    static const unsigned __int64 CHUNK_SIZE;
    int m_id;  // 0x0
    bnet::_impl::FixedString<70, 1, 1, bnet::_impl::StdAllocator<char> > m_url;  // 0x8
    bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > m_type;  // 0x70
    bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > m_name;  // 0xb0
    bnet::UniquePtr<bnet::LegalDocumentContent> m_docContent;  // 0xf8
    bool m_contentDownloaded;  // 0x108
    bnet::UniquePtr<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> > m_contentDownloadCB;  // 0x110
    unsigned __int64 m_totalBytesDownloaded;  // 0x120
};

}  // namespace bnet
