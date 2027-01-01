#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include <functional>
#include <utility>
#include <new>

// @f4 0x1425c8480
// BSPlatform::BSCreationClubManager::GetAuthoredCreationsListAsync   bscreationclubmanager.cpp:2033
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425c8490 {
#define BSTARRAY_SPECIAL_MEMBERS
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
struct Setting_1425c8490 { void* vtbl; int32_t iValue; };
extern Setting_1425c8490 uiDefaultNumSearchResults;
extern Setting_1425c8490 uiEditorNumSearchResults;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void (*DAT_142c176f8)(void*);
extern void (*DAT_1465a34c0)(void*);
extern void* DAT_14303b1d0[];
extern void* DAT_143048658[];
extern const char DAT_14303b680[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern int32_t BSPlatform_GetBDKSortOrder(int32_t order);
extern int32_t BSPlatform_GetBDKSortType(int32_t order);
extern int32_t bnet_GetCurrentPlatform();
extern const char* bnet_PlatformEnumToString(int32_t platform);
extern void detail_FixedString_Append(void* fixedStr, const char* s);
extern const char* BSPlatform_GetProductName();
extern void detail_FixedString_Append_2(void* fixedStr, const char* s);
extern void BSPlatform_BSCreationClubManager_OnGetAuthoredCreationsList();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void impl_Observer_Release(void* op);

class DynamicMemoryManagementPol;

template <class T, int N, class Alloc>
class BSStringT {
public:
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint32_t pad0c;
    ~BSStringT();
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
};

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    BSTArray() : Alloc(), BSTArrayBase() {}
};

namespace bnet {

struct BNetVec_1425c8490 {
    char* pBegin;
    char* pEnd;
    char* pCap;

    __forceinline BNetVec_1425c8490() : pBegin(0), pEnd(0), pCap(0) {}
    __forceinline ~BNetVec_1425c8490() {
        if (pBegin) {
            DAT_142c176f8(this);
            DAT_1465a34c0(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCap = 0;
        }
    }
    __forceinline void Clear() {
        DAT_142c176f8(this);
        pEnd = pBegin;
    }
};

template <int N>
struct FixedStringBuf_1425c8490 {
    BNetVec_1425c8490 vec;
    size_t len;
    char buf[N];

    __forceinline FixedStringBuf_1425c8490() : vec(), len(0) {
        buf[0] = '\0';
        vec.Clear();
    }

    __forceinline void Clear() {
        len = 0;
        buf[0] = '\0';
        vec.Clear();
    }
};

namespace detail {
template <class T> class Optional;
template <> class Optional<bool> {
public:
    bool m_value;
    bool m_bSet;
    __forceinline Optional& operator=(const bool& v) {
        if (m_bSet) {
            GetRefData() = v;
        } else {
            m_value = v;
            m_bSet = true;
        }
        return *this;
    }
private:
    bool& GetRefData();
};
}

namespace _detail {

class UgcFilterInfo {
public:
    uint8_t pad00[0x1180];
    FixedStringBuf_1425c8490<10> platformStr;
    FixedStringBuf_1425c8490<128> productStr;
    detail::Optional<bool> bFilterFlag;

    UgcFilterInfo();
protected:
    ~UgcFilterInfo();
};

} // namespace _detail

struct UgcPagedFilter_1425c8490 : public _detail::UgcFilterInfo {
    int32_t iSortType;
    int32_t iSortOrder;
    int32_t iPage;
    int32_t iCount;

    __forceinline UgcPagedFilter_1425c8490(int32_t aSortType, int32_t aSortOrder, int32_t aPage, int32_t aCount)
        : _detail::UgcFilterInfo(), iSortType(aSortType), iSortOrder(aSortOrder), iPage(aPage), iCount(aCount) {}
};

} // namespace bnet

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSCreation;

struct BSSearchParams {
    int32_t iPage;
    int32_t iCount;
    int32_t eSearchOrder;
    uint32_t pad0c;
    BSStringT<char, -1, DynamicMemoryManagementPol> sSearchText;
    BSStringT<char, -1, DynamicMemoryManagementPol> sSearchAuthor;
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> Categories;

    BSSearchParams()
        : iPage(1), iCount(500), eSearchOrder(0), sSearchText(), sSearchAuthor(), Categories() {}
    ~BSSearchParams();
};

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> Fn_1425c8490;

struct AsyncOp_1425c8490 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425c8490() {}
    AsyncOp_1425c8490(const AsyncOp_1425c8490& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_1425c8490() { impl_Observer_Release(this); }
};

struct CallbackSub_1425c8490 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425c8490() : m00(0), m08(0) {}
};

struct BaseCallback_1425c8490 {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub_1425c8490 s1;
    uint8_t pad48[0x200];
    CallbackSub_1425c8490 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_1425c8490()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    virtual ~BaseCallback_1425c8490() { }
};

struct MidCallback_1425c8490 : public BaseCallback_1425c8490 {
    virtual ~MidCallback_1425c8490() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_1425c8490 : public MidCallback_1425c8490 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425c8490(void* obj, void (*handler)()) : MidCallback_1425c8490() {
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_1425c8490 {
    const char* pData;
    BSFixedString_1425c8490() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_1425c8490 {
    void* vtbl;
    AsyncOp_1425c8490 kOp;
    int64_t iTimestamp;
    BSFixedString_1425c8490 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425c8490(const AsyncOp_1425c8490& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425c8490() {}
};

struct BSAsyncRequest_1425c8490 : public BSAsyncRequestBase_1425c8490 {
    Fn_1425c8490 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_1425c8490&& SetVtbl(Fn_1425c8490&& arCb) { vtbl = DAT_143048658; return std::move(arCb); }
    BSAsyncRequest_1425c8490(const AsyncOp_1425c8490& arOp, Fn_1425c8490&& arCb)
        : BSAsyncRequestBase_1425c8490(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_1425c8490 {
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
    uint8_t bEditor;
};

struct AccountMgr_1425c8490 {
    uint8_t pad00[0x10];
    void* pSession;
    void* GetSession() const { return pSession; }
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp_1425c8490 bnet_Ugc_ListAuthoredContent(
    void* pSession,
    const bnet::UgcPagedFilter_1425c8490& arFilter,
    const BSPlatform::BaseCallback_1425c8490& arCallback);

namespace BSPlatform {

struct BSCreationClubManager {
    Platform_1425c8490* pParent;
    AccountMgr_1425c8490* pAccountManager;
    uint64_t GetAuthoredCreationsListAsync(Fn_1425c8490 aCallback);
};

// Submits the GetAuthoredCreationsListAsync request and registers its completion callback.
uint64_t BSCreationClubManager::GetAuthoredCreationsListAsync(Fn_1425c8490 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pParent && pParent->bInitialized && pAccountManager && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountManager, true)) {
        BSSearchParams searchParams;
        int32_t iMax = (pParent->bEditor ? uiEditorNumSearchResults : uiDefaultNumSearchResults).iValue;
        searchParams.iCount = (iMax > 0) ? iMax : 1;

        int32_t page = searchParams.iPage;
        int32_t order = searchParams.eSearchOrder;
        bnet::UgcPagedFilter_1425c8490 filter(
            BSPlatform_GetBDKSortType(order),
            BSPlatform_GetBDKSortOrder(order),
            page,
            searchParams.iCount);

        const char* pProduct = BSPlatform_GetProductName();
        filter.productStr.Clear();
        detail_FixedString_Append_2(&filter.productStr, pProduct);
        filter.bFilterFlag = true;

        if (!pParent->bEditor) {
            const char* pParentStr = bnet_PlatformEnumToString(bnet_GetCurrentPlatform());
            filter.platformStr.Clear();
            detail_FixedString_Append(&filter.platformStr, pParentStr);
        }

        AsyncOp_1425c8490 op = bnet_Ugc_ListAuthoredContent(
            pAccountManager->GetSession(),
            filter,
            CallbackBind_1425c8490(this, (void(*)())BSPlatform_BSCreationClubManager_OnGetAuthoredCreationsList));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425c8490* pReq = new BSAsyncRequest_1425c8490(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pParent, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_14303b680);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_1425c8490
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425c8d10
// BSPlatform::BSCreationClubManager::OnGetPurchasedCreationsList   bscreationclubmanager.cpp:903
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1425c8d20 {
// src: PC_PDB_2019 0x1425c8d20
#define BSTARRAY_SPECIAL_MEMBERS

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };
class HttpResponseInfo;

class UgcContent {
public:
  struct Storage {
    uint64_t q[0x17fb];
  } storage;
  bool flag;
  bool pad1;
  uint16_t pad2;
  uint32_t pad3;
};

namespace _impl {
template <class T>
class StdAllocator {};

template <class T, int N, int M, class A>
class FixedVector {
public:
  T* data() { return m_data != m_inline ? m_data : reinterpret_cast<T*>(&m_first); }
  T* begin() { return data(); }
  T* end() { return m_data != m_inline ? m_data + m_size : reinterpret_cast<T*>(&m_first) + m_size; }

  T* m_data;
  T* m_inline;
  uint64_t unk10;
  size_t m_size;
  uint64_t m_first;
};
}

template <class T>
class UniquePtr {
public:
  T* get() const { return m_ptr; }

  T* m_ptr;
  void* m_deleter;
};
}

namespace bnet {
class UgcPagedContentListResult {
public:
  UniquePtr<_impl::FixedVector<UgcContent, 25, 1, _impl::StdAllocator<UgcContent> > > items;
};
}

namespace BSPlatform {
enum BNetResult { BNETRESULT_OK = 0 };
BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arInfo);
};

class BSCreation {
public:
  BSCreation(const bnet::UgcContent& arContent);
  BSCreation(const BSCreation& arOther);
  ~BSCreation();
  uint64_t q[0x21];
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  ~BSTArray() { Clear(); }

  void Clear() {
    T* pData = static_cast<T*>(this->data);
    if (pData) {
      T* pElement = pData;
      if (size) {
        size_t i = size;
        do {
          pElement->~T();
          ++pElement;
        } while (--i);
      }
      this->Deallocate();
      size = 0;
    }
  }

  uint32_t Add(T&& arValue);

  void push_back(const T& arValue) {
    uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
    T* pElement = static_cast<T*>(this->data) + index;
    new (pElement) T(arValue);
  }
};

namespace BSPlatform {

class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  T callback;
};

class BSBethesdaPlatform {
  friend class BSCreationClubManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSCreationClubManager {
private:
  void OnGetPurchasedCreationsList(uint64_t aOperationId,
                                  bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aupResult,
                                  bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

void BSCreationClubManager::OnGetPurchasedCreationsList(uint64_t aOperationId,
                                                       bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aupResult,
                                                       bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult result = GetBNetResult(aeErrorCode);
      BSTArray<BSCreation, BSTArrayHeapAllocator> creationsList;
      if (result == BNETRESULT_OK && aupResult.get() && aupResult.get()->items.get()) {
        for (bnet::UgcContent* it = aupResult.get()->items.get()->begin(); it != aupResult.get()->items.get()->end(); ++it)
        {
          if (!it->flag)
            creationsList.Add(BSCreation(*it));
        }
      }
      if (pTypedRequest->callback)
        pTypedRequest->callback(result, aOperationId, creationsList);
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}
}   // namespace f4m_1425c8d20
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1425c8f00
// BSPlatform::BSCreationClubManager::OnGetFeaturedCreationsList   bscreationclubmanager.cpp:1012
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1425c8f10 {
// src: PC_PDB_2019 0x1425c8f10
#define BSTARRAY_SPECIAL_MEMBERS

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };
class HttpResponseInfo;

class UgcContent {
public:
  struct Storage {
    uint64_t q[0x17fc];
  } storage;
};

namespace _impl {
template <class T>
class StdAllocator {};

template <class T, int N, int M, class A>
class FixedVector {
public:
  T* data() { return m_data != m_inline ? m_data : reinterpret_cast<T*>(&m_first); }
  T* begin() { return data(); }
  T* end() { return m_data != m_inline ? m_data + m_size : reinterpret_cast<T*>(&m_first) + m_size; }

  T* m_data;
  T* m_inline;
  uint64_t unk10;
  size_t m_size;
  uint64_t m_first;
};
}

template <class T>
class UniquePtr {
public:
  T* get() const { return m_ptr; }

  T* m_ptr;
  void* m_deleter;
};
}

namespace BSPlatform {
enum BNetResult { BNETRESULT_OK = 0 };
BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arInfo);
};

class BSCreation {
public:
  BSCreation(const bnet::UgcContent& arContent);
  BSCreation(const BSCreation& arOther);
  ~BSCreation();
  uint64_t q[0x21];
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  ~BSTArray() { Clear(); }

  void Clear() {
    T* pData = static_cast<T*>(this->data);
    if (pData) {
      T* pElement = pData;
      if (size) {
        size_t i = size;
        do {
          pElement->~T();
          ++pElement;
        } while (--i);
      }
      this->Deallocate();
      size = 0;
    }
  }

  void push_back(const T& arValue) {
    uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
    T* pElement = static_cast<T*>(this->data) + index;
    new (pElement) T(arValue);
  }
};

namespace BSPlatform {

class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  T callback;
};

class BSBethesdaPlatform {
  friend class BSCreationClubManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSCreationClubManager {
private:
  void OnGetFeaturedCreationsList(uint64_t aOperationId,
                                  bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > >&& aupResult,
                                  bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

void BSCreationClubManager::OnGetFeaturedCreationsList(uint64_t aOperationId,
                                                       bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > >&& aupResult,
                                                       bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult result = GetBNetResult(aeErrorCode);
      BSTArray<BSCreation, BSTArrayHeapAllocator> creationsList;
      if (result == BNETRESULT_OK && aupResult.get()) {
        for (bnet::UgcContent* it = aupResult.get()->begin(); it != aupResult.get()->end(); ++it)
          creationsList.push_back(BSCreation(*it));
      }
      if (pTypedRequest->callback)
        pTypedRequest->callback(result, aOperationId, creationsList);
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}
}   // namespace f4m_1425c8f10
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1425c9150
// BSPlatform::BSCreationClubManager::OnSearchCreations   bscreationclubmanager.cpp:1142
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1425c9160 {
// src: PC_PDB_2019 0x1425c9160
#define BSTARRAY_SPECIAL_MEMBERS

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };
class HttpResponseInfo;

class UgcContent {
public:
  struct Storage {
    uint64_t q[0x17fc];
  } storage;
};

namespace _impl {
template <class T>
class StdAllocator {};

template <class T, int N, int M, class A>
class FixedVector {
public:
  T* data() { return m_data != m_inline ? m_data : reinterpret_cast<T*>(&m_first); }
  T* begin() { return data(); }
  T* end() { return m_data != m_inline ? m_data + m_size : reinterpret_cast<T*>(&m_first) + m_size; }

  T* m_data;
  T* m_inline;
  uint64_t unk10;
  size_t m_size;
  uint64_t m_first;
};
}

template <class T>
class UniquePtr {
public:
  T* get() const { return m_ptr; }

  T* m_ptr;
  void* m_deleter;
};
}

namespace bnet {
class UgcPagedContentListResult {
public:
  UniquePtr<_impl::FixedVector<UgcContent, 25, 1, _impl::StdAllocator<UgcContent> > > items;
};
}

namespace BSPlatform {
enum BNetResult { BNETRESULT_OK = 0 };
BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arInfo);
};

class BSCreation {
public:
  BSCreation(const bnet::UgcContent& arContent);
  BSCreation(const BSCreation& arOther);
  ~BSCreation();
  uint64_t q[0x21];
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  ~BSTArray() { Clear(); }

  void Clear() {
    T* pData = static_cast<T*>(this->data);
    if (pData) {
      T* pElement = pData;
      if (size) {
        size_t i = size;
        do {
          pElement->~T();
          ++pElement;
        } while (--i);
      }
      this->Deallocate();
      size = 0;
    }
  }

  void push_back(const T& arValue) {
    uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
    T* pElement = static_cast<T*>(this->data) + index;
    new (pElement) T(arValue);
  }
};

namespace BSPlatform {

class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  T callback;
};

class BSBethesdaPlatform {
  friend class BSCreationClubManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSCreationClubManager {
private:
  void OnSearchCreations(uint64_t aOperationId,
                                  bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aupResult,
                                  bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

void BSCreationClubManager::OnSearchCreations(uint64_t aOperationId,
                                                       bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aupResult,
                                                       bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult result = GetBNetResult(aeErrorCode);
      BSTArray<BSCreation, BSTArrayHeapAllocator> creationsList;
      if (result == BNETRESULT_OK && aupResult.get() && aupResult.get()->items.get()) {
        for (bnet::UgcContent* it = aupResult.get()->items.get()->begin(); it != aupResult.get()->items.get()->end(); ++it)
          creationsList.push_back(BSCreation(*it));
      }
      if (pTypedRequest->callback)
        pTypedRequest->callback(result, aOperationId, creationsList);
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}
}   // namespace f4m_1425c9160
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1425c9570
// BSPlatform::BSCreationClubManager::OnGetCreationsListFromVccsEntitlements   bscreationclubmanager.cpp:1421
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1425c9580 {
// src: PC_PDB_2019 0x1425c9580
#define BSTARRAY_SPECIAL_MEMBERS

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };
class HttpResponseInfo;

class UgcContent {
public:
  struct Storage {
    uint64_t q[0x17fc];
  } storage;
};

namespace _impl {
template <class T>
class StdAllocator {};

template <class T, int N, int M, class A>
class FixedVector {
public:
  T* data() { return m_data != m_inline ? m_data : reinterpret_cast<T*>(&m_first); }
  T* begin() { return data(); }
  T* end() { return m_data != m_inline ? m_data + m_size : reinterpret_cast<T*>(&m_first) + m_size; }

  T* m_data;
  T* m_inline;
  uint64_t unk10;
  size_t m_size;
  uint64_t m_first;
};
}

template <class T>
class UniquePtr {
public:
  T* get() const { return m_ptr; }

  T* m_ptr;
  void* m_deleter;
};
}

namespace BSPlatform {
enum BNetResult { BNETRESULT_OK = 0 };
BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arInfo);
};

class BSCreation {
public:
  BSCreation(const bnet::UgcContent& arContent);
  BSCreation(const BSCreation& arOther);
  ~BSCreation();
  uint64_t q[0x21];
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  ~BSTArray() { Clear(); }

  void Clear() {
    T* pData = static_cast<T*>(this->data);
    if (pData) {
      T* pElement = pData;
      if (size) {
        size_t i = size;
        do {
          pElement->~T();
          ++pElement;
        } while (--i);
      }
      this->Deallocate();
      size = 0;
    }
  }

  void push_back(const T& arValue) {
    uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
    T* pElement = static_cast<T*>(this->data) + index;
    new (pElement) T(arValue);
  }
};

namespace BSPlatform {

class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  T callback;
};

class BSBethesdaPlatform {
  friend class BSCreationClubManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSCreationClubManager {
private:
  void OnGetCreationsListFromVccsEntitlements(uint64_t aOperationId,
                                  bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > >&& aupResult,
                                  bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

void BSCreationClubManager::OnGetCreationsListFromVccsEntitlements(uint64_t aOperationId,
                                                       bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > >&& aupResult,
                                                       bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult result = GetBNetResult(aeErrorCode);
      BSTArray<BSCreation, BSTArrayHeapAllocator> creationsList;
      if (result == BNETRESULT_OK && aupResult.get()) {
        for (bnet::UgcContent* it = aupResult.get()->begin(); it != aupResult.get()->end(); ++it)
          creationsList.push_back(BSCreation(*it));
      }
      if (pTypedRequest->callback)
        pTypedRequest->callback(result, aOperationId, creationsList);
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}
}   // namespace f4m_1425c9580
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1425c9c90
// BSPlatform::BSCreationClubManager::OnGetAuthoredCreationsList   bscreationclubmanager.cpp:2071
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1425c9ca0 {
// src: PC_PDB_2019 0x1425c9ca0
#define BSTARRAY_SPECIAL_MEMBERS

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };
class HttpResponseInfo;

class UgcContent {
public:
  struct Storage {
    uint64_t q[0x17fc];
  } storage;
};

namespace _impl {
template <class T>
class StdAllocator {};

template <class T, int N, int M, class A>
class FixedVector {
public:
  T* data() { return m_data != m_inline ? m_data : reinterpret_cast<T*>(&m_first); }
  T* begin() { return data(); }
  T* end() { return m_data != m_inline ? m_data + m_size : reinterpret_cast<T*>(&m_first) + m_size; }

  T* m_data;
  T* m_inline;
  uint64_t unk10;
  size_t m_size;
  uint64_t m_first;
};
}

template <class T>
class UniquePtr {
public:
  T* get() const { return m_ptr; }

  T* m_ptr;
  void* m_deleter;
};
}

namespace bnet {
class UgcPagedContentListResult {
public:
  UniquePtr<_impl::FixedVector<UgcContent, 25, 1, _impl::StdAllocator<UgcContent> > > items;
};
}

namespace BSPlatform {
enum BNetResult { BNETRESULT_OK = 0 };
BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arInfo);
};

class BSCreation {
public:
  BSCreation(const bnet::UgcContent& arContent);
  BSCreation(const BSCreation& arOther);
  ~BSCreation();
  uint64_t q[0x21];
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  ~BSTArray() { Clear(); }

  void Clear() {
    T* pData = static_cast<T*>(this->data);
    if (pData) {
      T* pElement = pData;
      if (size) {
        size_t i = size;
        do {
          pElement->~T();
          ++pElement;
        } while (--i);
      }
      this->Deallocate();
      size = 0;
    }
  }

  void push_back(const T& arValue) {
    uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
    T* pElement = static_cast<T*>(this->data) + index;
    new (pElement) T(arValue);
  }
};

namespace BSPlatform {

class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  T callback;
};

class BSBethesdaPlatform {
  friend class BSCreationClubManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSCreationClubManager {
private:
  void OnGetAuthoredCreationsList(uint64_t aOperationId,
                                  bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aupResult,
                                  bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

void BSCreationClubManager::OnGetAuthoredCreationsList(uint64_t aOperationId,
                                                       bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aupResult,
                                                       bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult result = GetBNetResult(aeErrorCode);
      BSTArray<BSCreation, BSTArrayHeapAllocator> creationsList;
      if (result == BNETRESULT_OK && aupResult.get() && aupResult.get()->items.get()) {
        for (bnet::UgcContent* it = aupResult.get()->items.get()->begin(); it != aupResult.get()->items.get()->end(); ++it)
          creationsList.push_back(BSCreation(*it));
      }
      if (pTypedRequest->callback)
        pTypedRequest->callback(result, aOperationId, creationsList);
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}
}   // namespace f4m_1425c9ca0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1425ca480
// <lambda_0fb5607cc13ade26aa5aae69ef117f05>::operator()   bscreationclubmanager.cpp:1628
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1425ca490 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSPlatform {
    class BSCreation {
    public:
        ~BSCreation();

        uint8_t unk00[2];
        uint8_t ucFlag02;
        uint8_t unk03[0x105];
    };
}

struct BSCreationConstIter {
    const BSPlatform::BSCreation* p;
    BSCreationConstIter() {}
};

struct LocalIter {
    const BSPlatform::BSCreation* p;
    LocalIter(const BSCreationConstIter& it) : p(it.p) {}
    bool operator!=(const BSCreationConstIter* o) const { bool r = (p != o->p); return r; }
    LocalIter& operator++() { ++p; return *this; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class U>
    void ConstructItems(uint32_t firstIndex, uint32_t count, const U& source);

public:
    BSCreationConstIter BSTArray_begin() const;
    BSCreationConstIter* BSTArray_end(BSCreationConstIter* out) const;

    BSCreationConstIter begin() const { return BSTArray_begin(); }
    BSCreationConstIter* end(BSCreationConstIter* out) const { return BSTArray_end(out); }

    ~BSTArray()
    {
        T* items = static_cast<T*>(Allocator::data);
        if (items)
        {
            uint32_t count = BSTArrayBase::size;
            for (uint32_t i = 0; i < count; ++i)
            {
                items[i].~T();
            }
            Allocator::Deallocate();
            BSTArrayBase::size = 0;
        }
    }

    void PushBack(const T& item)
    {
        uint32_t idx = BSTArrayBase::AddUninitialized(
            BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu)
        {
            ConstructItems<const T&>(idx, 1, item);
        }
    }
};

struct CallbackImpl {
    virtual void vf00() = 0;
    virtual void vf08() = 0;
    virtual void DoCall(uint32_t&& aeResult, void*&& apData, const BSTArray<BSPlatform::BSCreation>& arCreations) = 0;
};

struct LambdaCapture {
    uint64_t storage00;
    uint64_t storage08;
    uint64_t storage10;
    CallbackImpl* pCallbackImpl;
    void* pUserData;

    void lambda_0fb5607c_op_call(uint32_t aeResult, uint32_t auiRequestId, const BSTArray<BSPlatform::BSCreation>& arCreations) const;
};

void LambdaCapture::lambda_0fb5607c_op_call(
    uint32_t aeResult,
    uint32_t,
    const BSTArray<BSPlatform::BSCreation>& arCreations) const
{
    BSTArray<BSPlatform::BSCreation> creations;

    if (aeResult == 0)
    {
        BSCreationConstIter startIt = arCreations.begin();
        BSCreationConstIter endBuf;
        if (LocalIter(startIt) != arCreations.end(&endBuf))
        {
            LocalIter it(startIt);
            do
            {
                if (it.p->ucFlag02 == 0)
                {
                    creations.PushBack(*it.p);
                }
                ++it;
            } while (it != arCreations.end(&endBuf));
        }
    }

    if (pCallbackImpl)
    {
        void* userData = pUserData;
        uint32_t res = aeResult;
        pCallbackImpl->DoCall(static_cast<uint32_t&&>(res), static_cast<void*&&>(userData), creations);
    }
}
}   // namespace f4m_1425ca490
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
