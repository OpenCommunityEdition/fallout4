#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdint.h>
#include <functional>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <bitset>

// @f4 0x1425e60e0
// BSPlatform::BSUploadRequest::PrepareNextChunk   bsasyncrequest.cpp:102
namespace f4m_1425e60f0 {
struct Target_1425e60f0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual int unk20(uint64_t step, void* handle);
};

struct Source_1425e60f0 {
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
    uint64_t unk40;                 
    uint64_t unk48;                 
    uint64_t unk50;                 
    uint64_t unk58;                 
    Target_1425e60f0* callback;     
    uint64_t total;                 
    void* handle;                   
    uint64_t step;                  
    uint64_t count;                 
    uint64_t progress;              
    uint64_t current;               
};

bool BSPlatform_BSUploadRequest_PrepareNextChunk(Source_1425e60f0* source)
{
    Target_1425e60f0* callback = source->callback;
    bool result = false;
    if (callback != 0)
    {
        void* handle = source->handle;
        if (handle != 0)
        {
            uint64_t step = source->step;
            ++source->current;
            source->progress += step;
            if (source->current == source->count - 1)
                source->step = source->total - source->progress;
            if (!callback->unk20(source->step, handle))
                result = true;
        }
    }
    return result;
}
}   // namespace f4m_1425e60f0

// @f4 0x1425e6160
// BSPlatform::BSDownloadRequest::BSDownloadRequest   bsasyncrequest.cpp:136
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425e6170 {
#define _VARIADIC_MAX 10

extern "C" __declspec(dllimport) long long __cdecl _Xtime_get_ticks(void);

void bnet_AsyncOperationProxy_ctor(void* apThis, void* apRhs);

// src: PDB 1.10.155
class DynamicMemoryManagementPol;

// src: PDB 1.10.155
template <class T, int SIZE, class ALLOC>
class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

    bool Set(const T* apString, uint64_t aLen = 0);

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// src: PDB 1.10.155
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const void* data;
};

namespace bnet
{
// src: PDB 1.10.155
class AsyncOperationProxy
{
public:
    AsyncOperationProxy(AsyncOperationProxy&& aRhs) { bnet_AsyncOperationProxy_ctor(this, &aRhs); }
    ~AsyncOperationProxy();

private:
    unsigned char m_observer[0x18];
    uint64_t m_operationId;
};
} // namespace bnet

namespace BSPlatform
{
enum BNetResult
{
    kBNetResult_Success = 0
};

// src: PDB 1.10.155
class BSAsyncRequestBase
{
public:
    BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy);
    virtual ~BSAsyncRequestBase();

    bnet::AsyncOperationProxy asyncProxy;
    int64_t iCreateTime;
    BSFixedString sName;
    uint32_t uNameCrc32;
};

inline BSAsyncRequestBase::BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy)
    : asyncProxy(std::move(aAsyncProxy)), iCreateTime(0), sName(), uNameCrc32(0)
{
    iCreateTime = _Xtime_get_ticks() / 10000;
}

// src: PDB 1.10.155
template <class T>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, T&& aCallback)
        : BSAsyncRequestBase(std::move(aAsyncProxy)), callback(std::move(aCallback))
    {
    }

    virtual ~BSAsyncRequest();

    T callback;
};

typedef std::function<void(BNetResult, unsigned __int64, const char*)> DownloadCallback;

// src: PDB 1.10.155
// Two owned blocks: the download buffer and where the caller wants it.
struct DownloadBuffer
{
    void* pData;

    DownloadBuffer() : pData(0) {}
    ~DownloadBuffer();
};

struct StorageTarget
{
    void* pData;

    StorageTarget() : pData(0) {}
    ~StorageTarget();
};

class BSDownloadRequest : public BSAsyncRequest<DownloadCallback>
{
public:
    BSDownloadRequest(bnet::AsyncOperationProxy&& aAsyncProxy, DownloadCallback&& aCallback);
    virtual ~BSDownloadRequest();

    DownloadBuffer upBuffer;
    uint64_t uiBufferSize;
    uint64_t uiDownloadSize;
    StorageTarget upStorageOut;
    BSStringT<char, -1, DynamicMemoryManagementPol> sFileName;
};

// src: PC_PDB_2019 0x1425e6170
BSDownloadRequest::BSDownloadRequest(bnet::AsyncOperationProxy&& aAsyncProxy, DownloadCallback&& aCallback)
    : BSAsyncRequest<DownloadCallback>(std::move(aAsyncProxy), std::move(aCallback))
    , upBuffer()
    , uiBufferSize(0)
    , uiDownloadSize(0)
    , upStorageOut()
    , sFileName()
{
    sFileName.Set("");
}
} // namespace BSPlatform
}   // namespace f4m_1425e6170
#pragma pop_macro("_VARIADIC_MAX")
