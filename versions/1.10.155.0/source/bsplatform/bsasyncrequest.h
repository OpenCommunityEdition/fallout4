#pragma once
#include <functional>
#include <memory>
#include "bscore/bsstring.h"
#include "bsplatform/bsplatformenums.h"
#include "bssystem/bsfixedstring.h"
#include "game/gameenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/asyncoperationproxy.h"

class BSStorage;
template <class T, int U> class DynamicMemoryManagementPol;
namespace BSPlatform { class BSAsyncRequestBase; class BSDownloadRequest; class BSUploadRequest; template <class T> class BSAsyncRequest; }
namespace bnet { class AsyncOperationProxy; }

namespace BSPlatform {

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase() {}
private:
    BSAsyncRequestBase(const BSPlatform::BSAsyncRequestBase & rhs);
public:
    BSAsyncRequestBase(BSPlatform::BSAsyncRequestBase && rhs);
    BSAsyncRequestBase(bnet::AsyncOperationProxy && rhs);
private:
    BSPlatform::BSAsyncRequestBase & operator=(const BSPlatform::BSAsyncRequestBase & rhs);
public:
    BSPlatform::BSAsyncRequestBase & operator=(BSPlatform::BSAsyncRequestBase && rhs);
    unsigned __int64 GetRequestId() const;
    float GetRequestProgress() const { return asyncProxy.GetProgress(); }
    void CancelRequest() { asyncProxy.Cancel(); }
    bnet::BNetError GetTerminationState() const { return asyncProxy.GetTerminationState(); }
    __int64 GetCreateTime() const { return iCreateTime; }
    const char * GetName() const;
    unsigned int GetNameCrc32() const { return uNameCrc32; }
protected:
    void SetName(const char * apName);
    bnet::AsyncOperationProxy asyncProxy;  // 0x8
    __int64 iCreateTime;  // 0x28
    BSFixedString sName;  // 0x30
    unsigned int uNameCrc32;  // 0x38
};

template <class T>
class BSAsyncRequest : public BSPlatform::BSAsyncRequestBase {
public:
    BSAsyncRequest(BSPlatform::BSAsyncRequest<T> && rhs);
    BSAsyncRequest(bnet::AsyncOperationProxy && aAsyncProxy, T && aCallback);
    BSPlatform::BSAsyncRequest<T> & operator=(BSPlatform::BSAsyncRequest<T> && rhs);
    T callback;
};

class BSUploadRequest : public BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> > {
public:
    BSUploadRequest(BSPlatform::BSUploadRequest && rhs);
    BSUploadRequest(bnet::AsyncOperationProxy && aAsyncProxy, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> && aCallback);
    BSPlatform::BSUploadRequest & operator=(BSPlatform::BSUploadRequest && rhs);
    bool PrepareNextChunk();
    std::unique_ptr<BSStorage, std::default_delete<BSStorage> > upSource;  // 0x60
    unsigned __int64 uiUploadDataSize;  // 0x68
    std::unique_ptr<unsigned char[0], std::default_delete<unsigned char[0]> > upChunkBuffer;  // 0x70
    unsigned __int64 uiCurrentChunkSize;  // 0x78
    unsigned __int64 uiTotalChunks;  // 0x80
    unsigned __int64 uiTotalBytesUploaded;  // 0x88
    unsigned __int64 uiTotalChunksUploaded;  // 0x90
};

class BSDownloadRequest : public BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)> > {
public:
    BSDownloadRequest(BSPlatform::BSDownloadRequest && rhs);
    BSDownloadRequest(bnet::AsyncOperationProxy && aAsyncProxy, std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)> && aCallback);
    BSPlatform::BSDownloadRequest & operator=(BSPlatform::BSDownloadRequest && rhs);
    std::unique_ptr<unsigned char[0], std::default_delete<unsigned char[0]> > upBuffer;  // 0x60
    unsigned __int64 uiBufferSize;  // 0x68
    unsigned __int64 uiDownloadSize;  // 0x70
    std::unique_ptr<BSStorage, std::default_delete<BSStorage> > upStorageOut;  // 0x78
    BSStringT<char, -1, DynamicMemoryManagementPol> sFileName;  // 0x80
};

}  // namespace BSPlatform
