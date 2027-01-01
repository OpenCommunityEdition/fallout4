#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1425c8340
// BSPlatform::BSCreationClubManager::GetAuthoredCreationsList   bscreationclubmanager.cpp:1992
namespace f4m_1425c8350 {
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void* DAT_143048df8;

void MemoryManager_UpdateInitState(char* apBuffer, uint32_t* apInitState);

static inline void* AllocateGameMemory(uint64_t auiSize)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Allocate(auiSize, 0, false);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Release()
    {
        T* pData = static_cast<T*>(this->data);
        if (pData)
        {
            uint32_t uiCount = this->size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pData[i].~T();
            this->Deallocate();
            this->size = 0;
        }
    }
};

namespace BSPlatform
{
enum BNetResult
{
    kSuccess = 0,
    kError = 2,
    kDefault = 4,
    kNotLoggedIn = 7
};

class BSCreation
{
public:
    ~BSCreation();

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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
};

class BSBethesdaPlatform
{
public:
    uint64_t unk00;
    uint16_t unk08;
    bool bInitialized;

private:
    BNetResult FlushRequest(uint64_t auiRequestID);

    friend class BSCreationClubManager;
};

class BSBNetAccountManager
{
public:
    bool IsLoggedIn(bool abCheck) const;
};

struct CreationsCapture
{
    BNetResult& rResult;
    BSTArray<BSCreation, BSTArrayHeapAllocator>& rCreationsOut;

    CreationsCapture(BNetResult& arResult, BSTArray<BSCreation, BSTArrayHeapAllocator>& arCreationsOut)
        : rResult(arResult), rCreationsOut(arCreationsOut) {}
};

struct CreationsCallbackImpl
{
    void* pVtable;
    CreationsCapture capture;
    uint64_t unk18;

    CreationsCallbackImpl(const CreationsCapture& arCapture)
        : pVtable(&DAT_143048df8)
        , capture(arCapture)
    {
    }
};

struct CallbackBase
{
    uint64_t space0;
    uint64_t space1;
    uint64_t space2;
    CreationsCallbackImpl* pImpl;

    ~CallbackBase();

    static CreationsCallbackImpl* AllocImpl(const CreationsCapture& arCapture)
    {
        void* pMem = AllocateGameMemory(sizeof(CreationsCallbackImpl));
        if (!pMem)
            std::_Xbad_alloc();
        return ::new (pMem) CreationsCallbackImpl(arCapture);
    }

    void Reset(const CreationsCapture& arCapture)
    {
        pImpl = AllocImpl(arCapture);
    }
};

struct CreationsCallback : public CallbackBase
{
    CreationsCallback(const CreationsCapture& arCapture)
    {
        Reset(arCapture);
    }

    CreationsCallback(const CreationsCallback&);
};

class BSCreationClubManager
{
public:
    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;

    BNetResult GetAuthoredCreationsList(BSTArray<BSCreation, BSTArrayHeapAllocator>& arCreationsOut);
};
}

uint64_t BSPlatform_BSCreationClubManager_GetAuthoredCreationsListAsync(
    BSPlatform::BSCreationClubManager* apManager,
    BSPlatform::CreationsCallback aCallback);

// src: PC_PDB_2019 0x1425c8350
BSPlatform::BNetResult BSPlatform::BSCreationClubManager::GetAuthoredCreationsList(
    BSTArray<BSCreation, BSTArrayHeapAllocator>& arCreationsOut)
{
    BNetResult eresult = kDefault;
    arCreationsOut.Release();
    if (!pParent || !pParent->bInitialized || !pAccountManager || !pAccountManager->IsLoggedIn(true))
    {
        return kNotLoggedIn;
    }

    uint64_t uiRequest = BSPlatform_BSCreationClubManager_GetAuthoredCreationsListAsync(this, CreationsCapture(eresult, arCreationsOut));
    if (uiRequest != static_cast<uint64_t>(-1))
    {
        pParent->FlushRequest(uiRequest);
        return eresult;
    }
    return kError;
}
}   // namespace f4m_1425c8350

// @f4 0x1425c8850
// BSPlatform::BSCreationClubManager::OnGetCreation   bscreationclubmanager.cpp:193
namespace f4m_1425c8860 {
namespace bnet
{
enum BNetError : __int64
{
};

class HttpResponseInfo;

// src: PC_PDB_2019 (bnet::UgcContent, reduced: the price currency string)
class UgcContent
{
public:
    // bnet::_impl::FixedString: heap vector, length, inline buffer used while the vector is empty
    const char* GetCurrencyId() const
    {
        return m_pCurrencyHeapCapacity == m_pCurrencyHeapBegin ? m_acCurrencyBuffer : m_pCurrencyHeapBegin;
    }

    char pad000[0x2f0];
    char* m_pCurrencyHeapBegin;      // 2f0
    char* m_pCurrencyHeapEnd;        // 2f8
    char* m_pCurrencyHeapCapacity;   // 300
    uint64_t m_uiCurrencyLength;     // 308
    char m_acCurrencyBuffer[0x10];   // 310
};

// src: PC_PDB_2019 (bnet::UniquePtr<T>)
template <class T>
class UniquePtr
{
public:
    T* get() const { return m_ptr; }

    T* m_ptr;                        // 00
    void (*m_deleter)(T*);           // 08
};
}   // namespace bnet

const char* BSPlatform_GetProductName();   // BSPlatform::GetVirtualCurrencyId

namespace BSPlatform
{
enum BNetResult
{
    BNET_RESULT_OK = 0,
    BNET_RESULT_WRONG_CURRENCY = 0x10d
};

BNetResult GetBNetResult(bnet::BNetError aeErrorCode);

class BSBNetLogger
{
public:
    static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
        const bnet::HttpResponseInfo& arHttpResponseInfo);
};

// src: PC_PDB_2019 (BSPlatform::BSAsyncRequestBase, reduced)
class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase();

    void* kObserver[5];         // 08 bnet::_impl::Observer<Observable<AsyncOperation, BNetError>>
    const char* sName;          // 30 BSFixedString
    uint64_t uiRequestID;       // 38
};

// src: PC_PDB_2019 (BSPlatform::BSAsyncRequest<Callback>)
template <class Callback>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequest();

    Callback kCallback;         // 40
};

// src: PC_PDB_2019 (BSPlatform::BSCreation, reduced)
class BSCreation
{
public:
    BSCreation();
    ~BSCreation();

    void SetCreation(const bnet::UgcContent& arContent);

    char pad000[0x110];
};

class BSBethesdaPlatform
{
public:
    bool DeleteRequest(unsigned __int64 aRequestId);

private:
    friend class BSCreationClubManager;
    BSAsyncRequestBase* GetRequest(unsigned __int64 aRequestId) const;
};

class BSBNetAccountManager;

// src: PC_PDB_2019 (BSPlatform::BSCreationClubManager, reduced)
class BSCreationClubManager
{
public:
    typedef BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSCreation&)> > CreationRequest;

    void OnGetCreation(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcContent>&& aupResult,
        bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

    BSBethesdaPlatform* pParent;                 // 00
    BSBNetAccountManager* pAccountManager;       // 08
};

// src: PC_PDB_2019 0x1425c8860
void BSCreationClubManager::OnGetCreation(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcContent>&& aupResult,
    bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* pBase = pParent->GetRequest(aOperationId);
    if (pBase)
    {
        CreationRequest* pRequest = dynamic_cast<CreationRequest*>(pBase);
        if (pRequest)
        {
            BNetResult eResult = GetBNetResult(aeErrorCode);
            BSCreation kCreation;
            if (eResult == BNET_RESULT_OK && aupResult.get())
            {
                if (_stricmp(aupResult.get()->GetCurrencyId(), BSPlatform_GetProductName()) == 0)
                    kCreation.SetCreation(*aupResult.get());
                else
                    eResult = BNET_RESULT_WRONG_CURRENCY;
            }
            if (pRequest->kCallback)
                pRequest->kCallback(eResult, aOperationId, kCreation);
        }
        pParent->DeleteRequest(aOperationId);
    }
}
}   // namespace BSPlatform
}   // namespace f4m_1425c8860
