#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "MemoryManager.h"
#include <chrono>
#include <new>
#include <memory>
#include <type_traits>

// @f4 0x1425c43c0
// BSPlatform::BSCreationClubManager::PurchaseCreation   bscreationclubmanager.cpp:235
namespace f4m_1425c43d0 {
extern unsigned char DAT_143048978[];

bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void*, bool);
__int64 BSPlatform_BSCreationClubManager_PurchaseCreationAsync(__int64, __int64, __int64);
void BSPlatform_BSBethesdaPlatform_FlushRequest(__int64, __int64);

int BSPlatform_BSCreationClubManager_PurchaseCreation(__int64 a0, __int64 a1)
{
    __int64 lframe[4];
    __int64 parent;
    __int64 acct;
    __int64 request;
    int eresult;

    try
    {
        eresult = 4;
        parent = *(__int64*)a0;
        if (parent != 0)
        {
            if (*(unsigned char*)(parent + 0xa) != 0)
            {
                acct = *(__int64*)(a0 + 8);
                if (acct != 0)
                {
                    if (BSPlatform_BSBNetAccountManager_IsLoggedIn((const void*)acct, true))
                    {
                        lframe[0] = (__int64)DAT_143048978;
                        lframe[1] = (__int64)&eresult;
                        lframe[3] = (__int64)&lframe[0];
                        request = BSPlatform_BSCreationClubManager_PurchaseCreationAsync(a0, a1, (__int64)&lframe[0]);
                        if (request != -1)
                        {
                            BSPlatform_BSBethesdaPlatform_FlushRequest(*(__int64*)a0, request);
                            return eresult;
                        }
                        return 2;
                    }
                }
            }
        }
        return 7;
    }
    catch (...)
    {
        throw;
    }
}
}   // namespace f4m_1425c43d0

// @f4 0x1425c4470
// BSPlatform::BSCreationClubManager::PurchaseCreationAsync   bscreationclubmanager.cpp:270
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425c4480 {
// src: PC_PDB_2019 0x1425c4480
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

template <class R>
class Callback<bnet_std::void_t, R> : public BaseCallback {
public:
  typedef bnet_std::void_t Result;

  virtual ~Callback() {}

  R info;  // 0x18
};

namespace VCCS {
namespace Wallet {
class PurchaseResult;
}
}

template <class T>
struct ArrayView {
  ArrayView(const T* apData, size_t auiSize) : pData(apData), uiSize(auiSize) {}

  const T* pData;
  size_t uiSize;
};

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

AsyncProxy_FUN_1425ada40 VCCS_Wallet_UgcPurchase(void* apAccount, uint32_t auiPrice, bnet::ArrayView<const char*> aCurrencies,
                                       bnet::BaseCallback& aCallback);
const char* BSPlatform_GetProductName();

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

class BSCreation {
public:
  char pad00[0xf4];
  uint32_t uiPrice;  // 0xF4
};

class BSCreationClubManager {
public:
  typedef std::function<void(BNetResult, uint64_t)> PurchaseCallback;
  typedef bnet::UniquePtr<bnet::VCCS::Wallet::PurchaseResult> ResultPtr;

  uint64_t PurchaseCreationAsync(const BSCreation& arCreation, PurchaseCallback aCallback);

  BSBethesdaPlatform* pPlatform;         // 0x00
  BSBNetAccountManager* pAccountManager; // 0x08

private:
  void OnPurchaseCreation(uint64_t auiId, ResultPtr&& aResult, bnet::BNetError aeError,
                          const bnet::HttpResponseInfo& aResponse);
};

uint64_t BSCreationClubManager::PurchaseCreationAsync(const BSCreation& arCreation, PurchaseCallback aCallback) {
  uint64_t uiRequest = static_cast<uint64_t>(-1);
  if (pPlatform && pPlatform->bInitialized && pAccountManager && pAccountManager->IsLoggedIn(true) &&
      arCreation.uiPrice > 0) {
    const char* pCurrency = BSPlatform_GetProductName();
    AsyncProxy_FUN_1425ada40 asyncProxy = VCCS_Wallet_UgcPurchase(
        pAccountManager->GetAccount(), arCreation.uiPrice, bnet::ArrayView<const char*>(&pCurrency, 1),
        bnet::CallbackBind<bnet::Callback<ResultPtr, bnet::HttpResponseInfo>, BSCreationClubManager>(
            this, &BSCreationClubManager::OnPurchaseCreation));
    uiRequest = asyncProxy.uiId;
    if (uiRequest != static_cast<uint64_t>(-1)) {
      pPlatform->AddRequest(uiRequest, new BSAsyncRequest<PurchaseCallback>(asyncProxy, std::move(aCallback)));
      BSBNetLogger::SubmitRequestForLogging(uiRequest, "bnet::VCCS::Wallet::Purchase");
    }
  }
  return uiRequest;
}

}
}   // namespace f4m_1425c4480
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425c4810
// BSPlatform::BSCreationClubManager::GetWalletBalanceAsync   bscreationclubmanager.cpp:373
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425c4820 {
// src: PC_PDB_2019 0x1425c4820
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
namespace Wallet {
class Balance;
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

AsyncProxy_FUN_1425ada40 VCCS_Wallet_GetBalance(void* apAccount, const char* apCurrency, bnet::BaseCallback& aCallback);
const char* BSPlatform_GetVirtualCurrencyId();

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
  typedef std::function<void(BNetResult, uint64_t, int)> BalanceCallback;
  typedef bnet::UniquePtr<bnet::VCCS::Wallet::Balance> BalancePtr;

  uint64_t GetWalletBalanceAsync(BalanceCallback aCallback);

  BSBethesdaPlatform* pPlatform;         // 0x00
  BSBNetAccountManager* pAccountManager; // 0x08

private:
  void OnGetWalletBalance(uint64_t auiId, BalancePtr&& aResult, bnet::BNetError aeError,
                          const bnet::HttpResponseInfo& aResponse);
};

uint64_t BSCreationClubManager::GetWalletBalanceAsync(BalanceCallback aCallback) {
  uint64_t uiRequest = static_cast<uint64_t>(-1);
  if (pPlatform && pPlatform->bInitialized && pAccountManager && pAccountManager->IsLoggedIn(true)) {
    AsyncProxy_FUN_1425ada40 asyncProxy = VCCS_Wallet_GetBalance(
        pAccountManager->GetAccount(), BSPlatform_GetVirtualCurrencyId(),
        bnet::CallbackBind<bnet::Callback<BalancePtr, bnet::HttpResponseInfo>, BSCreationClubManager>(
            this, &BSCreationClubManager::OnGetWalletBalance));
    uiRequest = asyncProxy.uiId;
    if (uiRequest != static_cast<uint64_t>(-1)) {
      pPlatform->AddRequest(uiRequest, new BSAsyncRequest<BalanceCallback>(asyncProxy, std::move(aCallback)));
      BSBNetLogger::SubmitRequestForLogging(uiRequest, "bnet::VCCS::Wallet::GetBalance");
    }
  }
  return uiRequest;
}

}
}   // namespace f4m_1425c4820
#pragma pop_macro("_VARIADIC_MAX")
