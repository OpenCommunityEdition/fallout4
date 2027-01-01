#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <string.h>
#include "BSTArray_inst.h"
#include <memory>
#include "BSFixedString.h"

// @f4 0x142582ad0
// BSPlatform::BSModsManager::OnUpdateUGC   bsmodsmanager.cpp:340
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142582ae0 {
// src: PC_PDB_2019 0x142582ae0
#define _VARIADIC_MAX 10

namespace bnet_std {
struct void_t {};
}

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };

class HttpResponseInfo {
public:
  int iStatus;  // 0x00
  int iCode;    // 0x04
};
}

namespace BSPlatform {

enum BNetResult { BNETRESULT_OK = 0, BNETRESULT_UGC_111 = 0x111, BNETRESULT_UGC_112 = 0x112 };

BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t aOperationId, bnet::BNetError aeErrorCode,
                                       const bnet::HttpResponseInfo& arInfo);
};

class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();

  uint64_t unk08[7];  // 0x08
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  T callback;  // 0x40
};

class BSBethesdaPlatform {
  friend class BSModsManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSModsManager {
private:
  void OnUpdateUGC(uint64_t aOperationId, bnet_std::void_t&& aResult, bnet::BNetError aeErrorCode,
                   const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

inline BNetResult GetUGCResult(bnet::BNetError aeError, const bnet::HttpResponseInfo& arInfo) {
  if (!aeError)
    return BNETRESULT_OK;
  if (arInfo.iStatus == 409 && arInfo.iCode == 9000)
    return BNETRESULT_UGC_111;
  if (arInfo.iStatus == 400 && arInfo.iCode == 5001)
    return BNETRESULT_UGC_112;
  return GetBNetResult(aeError);
}

void BSModsManager::OnUpdateUGC(uint64_t aOperationId, bnet_std::void_t&& aResult, bnet::BNetError aeErrorCode,
                                const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult eResult = GetUGCResult(aeErrorCode, arHttpResponseInfo);
      if (pTypedRequest->callback)
        pTypedRequest->callback(eResult, aOperationId);
    }
    pParent->DeleteRequest(aOperationId);
  }
}

}
}   // namespace f4m_142582ae0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142582be0
// BSPlatform::BSModsManager::OnGetUGC   bsmodsmanager.cpp:459
namespace f4m_142582bf0 {
class DynamicMemoryManagementPol;

template <class T, int N, class MemoryPolicy>
class BSStringT
{
public:
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// Layout only (the BSUserContent constructor and destructor are out of line).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

namespace bnet
{
    enum BNetError : unsigned __int64   // 64-bit: the game passes the full register on
    {
    };

    namespace _impl
    {
        template <class T> class StdAllocator;

        // Heap block of a FixedString (laid out like std::vector<char>).
        struct HeapText
        {
            char* pFirst;
            char* pLast;
            char* pEnd;
        };

        template <int N, bool B1, bool B2, class A>
        class FixedString
        {
        public:
            const char* c_str() const { return kHeap.pEnd != kHeap.pFirst ? kHeap.pFirst : aStorage; }

            HeapText kHeap;
            unsigned __int64 uiSize;
            char aStorage[N];   // inline text, used while no heap block is held
        };
    }

    // Only the leading members up to the one this function reads (layout from BSUserContent::SetContent).
    // Field names and the bool template arguments are guesses; the capacities follow from the offsets.
    class UgcContent
    {
    public:
        _impl::FixedString<16, false, false, _impl::StdAllocator<char> > m_contentId;     // guessed name
        _impl::FixedString<128, false, false, _impl::StdAllocator<char> > m_title;        // guessed name
        _impl::FixedString<512, false, false, _impl::StdAllocator<char> > m_description;  // guessed name
        _impl::FixedString<64, false, false, _impl::StdAllocator<char> > m_currencyId;    // guessed name and capacity
    };

    template <class T>
    class UniquePtr
    {
    public:
        T* operator->() const { return m_ptr; }
        T& operator*() const { return *m_ptr; }
        operator bool() const { return m_ptr != 0; }

        T* m_ptr;
        void (*m_deleter)(T*);
    };

    class HttpResponseInfo
    {
    public:
        int m_status;
        int m_code;
        _impl::FixedString<512, false, false, _impl::StdAllocator<char> > m_serverMessage;
        _impl::FixedString<512, false, false, _impl::StdAllocator<char> > m_additionalInformation;
    };
}

namespace BSPlatform
{
    enum BNetResult
    {
        BNET_RESULT_OK = 0,
        BNET_RESULT_WRONG_CURRENCY = 0x10d   // guessed name
    };

    BNetResult GetBNetResult(bnet::BNetError aeError);

    class BSUserContent
    {
    public:
        BSUserContent();
        ~BSUserContent();
        void SetContent(const bnet::UgcContent& arContent);

        // Layout from the constructor (0x14256cda0) and SetContent; names unknown.
        bool bUnknown00;            // meaning unknown
        BSString sUnknown08;        // meaning unknown
        BSString sUnknown18;        // meaning unknown
        BSString sUnknown28;        // meaning unknown
        BSString sUnknown38;        // meaning unknown
        BSString sUnknown48;        // meaning unknown
        unsigned int uiUnknown58;   // meaning unknown
        unsigned int uiUnknown5C;   // meaning unknown
        bool bUnknown60;            // meaning unknown
        bool bUnknown61;            // meaning unknown
        bool bUnknown62;            // meaning unknown
        BSString sUnknown68;        // meaning unknown
        unsigned __int64 uiUnknown78;   // meaning unknown
        unsigned int uiUnknown80;   // meaning unknown
        unsigned __int64 uiUnknown88;   // meaning unknown
        unsigned __int64 uiUnknown90;   // meaning unknown
        unsigned __int64 uiUnknown98;   // meaning unknown
        unsigned __int64 uiUnknownA0;   // meaning unknown
        unsigned int uiUnknownA8;   // meaning unknown
        BSString sUnknownB0;        // meaning unknown
        unsigned __int64 uiUnknownC0;   // meaning unknown
        BSTArray<void*> kUnknownC8;     // meaning and element type unknown
        BSTArray<void*> kUnknownE0;     // meaning and element type unknown
        BSTArray<void*> kUnknownF8;     // meaning and element type unknown
        BSTArray<void*> kUnknown110;    // meaning and element type unknown
        BSTArray<void*> kUnknown128;    // meaning and element type unknown
        BSTArray<void*> kUnknown140;    // meaning and element type unknown
    };

    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase();

        // From the destructor (0x142593e80): a bnet Observer starts at 0x08 and a BSFixedString sits at 0x30.
        unsigned __int64 uiUnknown08;   // meaning unknown
        unsigned __int64 uiUnknown10;   // meaning unknown
        unsigned __int64 uiUnknown18;   // meaning unknown
        unsigned __int64 uiUnknown20;   // meaning unknown
        unsigned __int64 uiUnknown28;   // meaning unknown
        unsigned __int64 uiUnknown30;   // meaning unknown
        unsigned __int64 uiUnknown38;   // meaning unknown
    };

    // src: RTTI BSAsyncRequest<std::function<...> >
    template <class Callback>
    class BSAsyncRequest : public BSAsyncRequestBase
    {
    public:
        Callback kCallback;   // guessed name
    };

    class BSBethesdaPlatform
    {
    public:
        bool DeleteRequest(unsigned __int64 auiRequestId);

    private:
        friend class BSModsManager;
        BSAsyncRequestBase* GetRequest(unsigned __int64 auiRequestId) const;
    };

    class BSBNetLogger
    {
    public:
        static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
                                             const bnet::HttpResponseInfo& arHttpResponseInfo);
    };

    class BSBNetAccountManager;

    class BSModsManager
    {
    private:
        void OnGetUGC(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcContent>&& aspResult,
                      bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

        BSBethesdaPlatform* pParent;
        BSBNetAccountManager* pAccountManager;
    };
}

const char* BSPlatform_GetProductName();   // BSPlatform::GetVirtualCurrencyId (not bound in the symbol map)

namespace BSPlatform
{
    typedef std::function<void (BNetResult, unsigned __int64, const BSUserContent&)> UGCCallback;

    // src: PC_PDB_2019 0x142582bf0
    void BSModsManager::OnGetUGC(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcContent>&& aspResult,
                                 bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
    {
        BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
        BSAsyncRequestBase* pRequestBase = pParent->GetRequest(aOperationId);
        if (pRequestBase) {
            BSAsyncRequest<UGCCallback>* pRequest = dynamic_cast<BSAsyncRequest<UGCCallback>*>(pRequestBase);
            if (pRequest) {
                BNetResult eResult = GetBNetResult(aeErrorCode);
                BSUserContent userContent;
                if (aspResult && eResult == BNET_RESULT_OK) {
                    if (_stricmp(aspResult->m_currencyId.c_str(), BSPlatform_GetProductName()) == 0)
                        userContent.SetContent(*aspResult);
                    else
                        eResult = BNET_RESULT_WRONG_CURRENCY;
                }
                if (pRequest->kCallback)
                    pRequest->kCallback(eResult, aOperationId, userContent);
            }
            pParent->DeleteRequest(aOperationId);
        }
    }
}
}   // namespace f4m_142582bf0
