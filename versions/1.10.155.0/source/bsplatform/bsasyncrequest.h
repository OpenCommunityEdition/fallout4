#pragma once
#include <chrono>
#include <functional>
#include <memory>
#include "bscore/bscrc32.h"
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
    friend class BSBNetLogger;

public:
    virtual ~BSAsyncRequestBase() {}
private:
    BSAsyncRequestBase(const BSPlatform::BSAsyncRequestBase & rhs);
public:
    BSAsyncRequestBase(BSAsyncRequestBase &&rhs) :
        asyncProxy(std::move(rhs.asyncProxy)), iCreateTime(rhs.iCreateTime), sName(rhs.sName), uNameCrc32(rhs.uNameCrc32) {}
    BSAsyncRequestBase(bnet::AsyncOperationProxy &&rhs) : asyncProxy(std::move(rhs)), iCreateTime(0), uNameCrc32(0) {
        auto now = std::chrono::system_clock::now();
        iCreateTime = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();
    }
private:
    BSPlatform::BSAsyncRequestBase & operator=(const BSPlatform::BSAsyncRequestBase & rhs);
public:
    BSAsyncRequestBase &operator=(BSAsyncRequestBase &&rhs) {
        if (this != &rhs) {
            asyncProxy = std::move(rhs.asyncProxy);
            iCreateTime = rhs.iCreateTime;
            sName = rhs.sName;
            uNameCrc32 = rhs.uNameCrc32;
        }
        return *this;
    }
    unsigned __int64 GetRequestId() const;
    float GetRequestProgress() const { return asyncProxy.GetProgress(); }
    void CancelRequest() { asyncProxy.Cancel(); }
    bnet::BNetError GetTerminationState() const { return asyncProxy.GetTerminationState(); }
    __int64 GetCreateTime() const { return iCreateTime; }
    const char * GetName() const { return sName.QString(); }
    unsigned int GetNameCrc32() const { return uNameCrc32; }
protected:
    void SetName(const char *apName) {
        sName = BSFixedString(apName);
        BSCRC32::GenerateCRC(uNameCrc32, sName.QString(), BSCRC32::FORCE_CASE_NONE, 0);
    }

    bnet::AsyncOperationProxy asyncProxy;  // 0x8
    __int64 iCreateTime;  // 0x28
    BSFixedString sName;  // 0x30
    unsigned int uNameCrc32;  // 0x38
};

template <class T>
class BSAsyncRequest : public BSPlatform::BSAsyncRequestBase {
public:
    BSAsyncRequest(BSAsyncRequest<T> &&rhs) : BSAsyncRequestBase(std::move(rhs)), callback(std::move(rhs.callback)) {}
    BSAsyncRequest(bnet::AsyncOperationProxy &&aAsyncProxy, T &&aCallback) :
        BSAsyncRequestBase(std::move(aAsyncProxy)), callback(std::move(aCallback)) {}

    BSAsyncRequest<T> &operator=(BSAsyncRequest<T> &&rhs) {
        if (this != &rhs) {
            BSAsyncRequestBase::operator=(std::move(rhs));
            callback = std::move(rhs.callback);
        }
        return *this;
    }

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
