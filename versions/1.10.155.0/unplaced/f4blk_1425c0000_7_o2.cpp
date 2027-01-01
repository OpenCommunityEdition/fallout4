#include "f4_common.h"
#include "MemoryManager.h"
#include <functional>
#include <chrono>
#include <new>
#include "BSTArray.h"
#define _VARIADIC_MAX 10

// 1.10.163: 0x1425c7040
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425c7040 {
// src: PC_PDB_2019 0x1425c7040
#define _VARIADIC_MAX 10

class BSFixedString {
public:
  BSFixedString();
  ~BSFixedString();
  void* pData;
};

namespace bnet_std {
struct void_t {};
}

namespace bnet {

enum BNetError : unsigned long long { BNET_OK = 0 };

namespace _impl {

class AsyncOperation;

template <class T, class E>
class Observable {};

template <class T>
class Observer {
public:
  ~Observer() { Release(); }
  void Release();
};

}

template <size_t N>
class FixedString {
public:
  FixedString() : uiSize(0) { cData[0] = 0; }

  size_t uiSize;
  char cData[N];
};

class BaseCallback {
public:
  BaseCallback() : iHandle(-1), bFlag(false) {}
  virtual ~BaseCallback() {}

  long long iHandle;  // 0x08
  bool bFlag;         // 0x10
};

class HttpResponseInfo {
public:
  HttpResponseInfo() : pData(0), iStatus(-1), iCode(-1) {}

  void* pData;                 // 0x00
  int iStatus;                 // 0x08
  int iCode;                   // 0x0C
  void* pUnk10;                // 0x10
  FixedString<0x208> strUrl;   // 0x18
  FixedString<0x200> strBody;  // 0x228
};

template <class T>
class UniquePtr {
public:
  UniquePtr() : pPtr(0), pDeleter(0) {}
  ~UniquePtr() {
    if (pDeleter)
      pDeleter(pPtr);
    pPtr = 0;
  }

  T* pPtr;
  void (*pDeleter)(T*);
};

template <class T, class R>
class Callback : public BaseCallback {
public:
  typedef T Result;

  virtual ~Callback() {}

  T result;  // 0x18
  R info;
};

namespace VCCS {
namespace Catalog {
class Item;
}
}

template <class TCallback, class T>
class CallbackBind : public TCallback {
public:
  typedef void (T::*Function)(uint64_t, typename TCallback::Result&&, BNetError, const HttpResponseInfo&);

  CallbackBind(T* apObject, Function apFunction) : pObject(apObject), pFunction(apFunction) {}
  virtual void Call();

  T* pObject;
  Function pFunction;
};

}

class AsyncProxy_FUN_1425ada40
    : public bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > {
public:
  AsyncProxy_FUN_1425ada40(const AsyncProxy_FUN_1425ada40& aOther);

  char pad00[0x18];
  uint64_t uiId;
};

AsyncProxy_FUN_1425ada40 FUN_1426134b0(const char* apCatalogItemId, uint64_t auiOptions, uint8_t aucFlags,
                                       bnet::BaseCallback& aCallback);
extern uint64_t DAT_1438b28c8;
extern uint8_t DAT_143050b38;

class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray;

namespace BSPlatform {

enum BNetResult { BNETRESULT_OK = 0 };

class BSAsyncRequestBase {
public:
  BSAsyncRequestBase(const AsyncProxy_FUN_1425ada40& aOperation) : operation(aOperation), iTimeSent(0), uiUnk38(0) {
    iTimeSent = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch())
                    .count();
  }
  virtual ~BSAsyncRequestBase();

  static __forceinline void* operator new(size_t aSize) {
    return MemoryManager::Instance().Allocate(aSize, 0, false);
  }
  static void operator delete(void* apMemory);

  AsyncProxy_FUN_1425ada40 operation;  // 0x08
  long long iTimeSent;      // 0x28
  BSFixedString strName;    // 0x30
  uint32_t uiUnk38;         // 0x38
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  BSAsyncRequest(const AsyncProxy_FUN_1425ada40& aOperation, T&& aCallback)
      : BSAsyncRequestBase(aOperation), callback(std::move(aCallback)) {}
  virtual ~BSAsyncRequest() {}

  T callback;  // 0x40
};

class BSBethesdaPlatform {
public:
  char pad00[0xa];
  bool bInitialized;  // 0x0A

private:
  friend class BSCreationClubManager;
  bool AddRequest(uint64_t auiId, BSAsyncRequestBase* apRequest);
};

class BSBNetLogger {
public:
  static void SubmitRequestForLogging(uint64_t auiId, const char* apName);
};

class BSBNetAccountManager {
public:
  bool IsLoggedIn(bool abRefresh) const;
  void* GetAccount() const { return pAccount; }

  void* pUnk00;    // 0x00
  void* pUnk08;    // 0x08
  void* pAccount;  // 0x10
};

class BSCreationClubManager {
public:
  typedef std::function<void(BNetResult, uint64_t, const BSTArray<unsigned int, BSTArrayHeapAllocator>&)> ListCallback;
  typedef bnet::UniquePtr<bnet::VCCS::Catalog::Item> ItemPtr;

  uint64_t GetVccsCatalogItemEntitlementListAsync(const char* apCatalogItemId, ListCallback aCallback);

  BSBethesdaPlatform* pPlatform;         // 0x00
  BSBNetAccountManager* pAccountManager; // 0x08

private:
  void OnGetVccsCatalogItemEntitlementList(uint64_t auiId, ItemPtr&& aResult, bnet::BNetError aeError,
                                           const bnet::HttpResponseInfo& aResponse);
};

uint64_t BSCreationClubManager::GetVccsCatalogItemEntitlementListAsync(const char* apCatalogItemId,
                                                                       ListCallback aCallback) {
  uint64_t uiRequest = static_cast<uint64_t>(-1);
  if (pPlatform && pPlatform->bInitialized && apCatalogItemId && *apCatalogItemId) {
    AsyncProxy_FUN_1425ada40 asyncProxy = FUN_1426134b0(
        apCatalogItemId, DAT_1438b28c8, DAT_143050b38,
        bnet::CallbackBind<bnet::Callback<ItemPtr, bnet::HttpResponseInfo>, BSCreationClubManager>(
            this, &BSCreationClubManager::OnGetVccsCatalogItemEntitlementList));
    uiRequest = asyncProxy.uiId;
    if (uiRequest != static_cast<uint64_t>(-1)) {
      pPlatform->AddRequest(uiRequest, new BSAsyncRequest<ListCallback>(asyncProxy, std::move(aCallback)));
      BSBNetLogger::SubmitRequestForLogging(uiRequest, "bnet::VCCS::Catalog::GetItem");
    }
  }
  return uiRequest;
}

}
}   // namespace f4m_1425c7040
#pragma pop_macro("_VARIADIC_MAX")
