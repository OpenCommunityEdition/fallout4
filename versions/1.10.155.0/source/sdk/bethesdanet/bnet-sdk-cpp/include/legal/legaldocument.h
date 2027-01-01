#pragma once
#include "bsplatform/bsplatformenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"

namespace bnet { class AsyncOperationProxy; class FileChunk; class FileDownloader; class HttpResponseInfo; class LegalDocument; class LegalDocumentContent; template <class T, class U> class Callback; }
namespace bnet_std { struct void_t; }

namespace bnet {

class LegalDocument {
    LegalDocument(const LegalDocument &);
    LegalDocument(int, _impl::FixedString<70> &&, _impl::FixedString<32> &&, _impl::FixedString<40> &&);
public:
    LegalDocument(LegalDocument &&);
private:
    LegalDocument &operator=(const LegalDocument &);
public:
    LegalDocument &operator=(LegalDocument &&);
    int GetId() const { return m_id; }
    const char *GetUrl() const { return m_url.c_str(); }
    const char *GetType() const { return m_type.c_str(); }
    const char *GetName() const { return m_name.c_str(); }
    AsyncOperationProxy DownloadContent(const Callback<bnet_std::void_t, HttpResponseInfo> &);
    const LegalDocumentContent *GetContent() const { return m_docContent.get(); }
    unsigned __int64 GetContentSize() const;
    UniquePtr<LegalDocumentContent> &&MoveContent();
    bool IsContentDownloaded() const { return m_contentDownloaded; }
private:
    void OnChunkDownloaded(unsigned __int64, UniquePtr<FileChunk> &&, BNetError, const HttpResponseInfo &);
    FileDownloader *CreateDownloader(const Callback<bnet_std::void_t, HttpResponseInfo> &);
    static const unsigned __int64 CHUNK_SIZE;
    int m_id;
    _impl::FixedString<70> m_url;
    _impl::FixedString<32> m_type;
    _impl::FixedString<40> m_name;
    UniquePtr<LegalDocumentContent> m_docContent;
    bool m_contentDownloaded;
    UniquePtr<Callback<bnet_std::void_t, HttpResponseInfo> > m_contentDownloadCB;
    unsigned __int64 m_totalBytesDownloaded;
};

}  // namespace bnet
