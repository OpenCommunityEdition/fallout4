#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "MemoryManager.h"
#include <chrono>
#include <new>
#include <memory>
#include <type_traits>

// @f4 0x1425c4a70
// BSPlatform::BSCreationClubManager::RefreshBNetEntitlements   bscreationclubmanager.cpp:433
namespace f4m_1425c4a80 {
// src: PC_PDB_2019 0x1425c4a80

namespace BSPlatform {
enum BNetResult { BNetResult_Success = 0, BNetResult_Error = 1, BNetResult_Cancelled = 2, BNetResult_Failed = 7 };
struct BSBethesdaPlatform;
struct BSBNetAccountManager;
struct BSCreationClubManager;
}

extern "C" const void* const DAT_1430489f8;
extern "C" bool BSPlatform_BSBNetAccountManager_IsLoggedIn(void* accountManager, bool b) throw(...);
extern "C" unsigned long long BSPlatform_BSCreationClubManager_RefreshBNetEntitlementsAsync(void* pThis, void* fn) throw(...);
extern "C" BSPlatform::BNetResult BSPlatform_BSBethesdaPlatform_FlushRequest(void* pThis, unsigned long long request) throw(...);

namespace BSPlatform {

struct BSCreationClubManager
{
    void* pParent;
    BSBNetAccountManager* pAccountManager;
    char pad[0x20];
    BNetResult RefreshBNetEntitlements() throw(...);
};

// std::function's inline _Func_impl frame for a one-pointer callable.
struct FuncFrame
{
    void* vptr;   // _Func_impl vftable
    void* arg;    // captured &eresult
    char  pad[0x8];
    void* self;   // _Ptr back-pointer
};

BNetResult BSCreationClubManager::RefreshBNetEntitlements() throw(...)
{
    BNetResult eresult = (BNetResult)4;
    try
    {
        if (pParent && *(char*)((char*)pParent + 0xa) && pAccountManager && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountManager, true))
        {
            FuncFrame frame;
            frame.vptr = (void*)&DAT_1430489f8;
            frame.arg = &eresult;
            frame.self = &frame;
            unsigned long long req = BSPlatform_BSCreationClubManager_RefreshBNetEntitlementsAsync(this, &frame);
            if (req != (unsigned long long)-1)
            {
                BSPlatform_BSBethesdaPlatform_FlushRequest(pParent, req);
                return eresult;
            }
            return BNetResult_Cancelled;
        }
    }
    catch (...)
    {
    }
    return BNetResult_Failed;
}
} // namespace BSPlatform
}   // namespace f4m_1425c4a80

// @f4 0x1425c4b10
// BSPlatform::BSCreationClubManager::RefreshBNetEntitlementsAsync   bscreationclubmanager.cpp:467
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425c4b20 {
// src: PC_PDB_2019 0x1425c4b20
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

AsyncProxy_FUN_1425ada40 bnet_Ugc_RefreshEntitlement(void* apAccount, bnet::ArrayView<const char*> aCurrencies, bnet::BaseCallback& aCallback);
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

class BSCreationClubManager {
public:
  typedef std::function<void(BNetResult, uint64_t)> RefreshCallback;

  uint64_t RefreshBNetEntitlementsAsync(RefreshCallback aCallback);

  BSBethesdaPlatform* pPlatform;         // 0x00
  BSBNetAccountManager* pAccountManager; // 0x08

private:
  void OnRefreshBNetEntitlements(uint64_t auiId, bnet_std::void_t&& aResult, bnet::BNetError aeError,
                                 const bnet::HttpResponseInfo& aResponse);
};

uint64_t BSCreationClubManager::RefreshBNetEntitlementsAsync(RefreshCallback aCallback) {
  uint64_t uiRequest = static_cast<uint64_t>(-1);
  if (pPlatform && pPlatform->bInitialized && pAccountManager && pAccountManager->IsLoggedIn(true)) {
    const char* pCurrency = BSPlatform_GetProductName();
    AsyncProxy_FUN_1425ada40 asyncProxy = bnet_Ugc_RefreshEntitlement(
        pAccountManager->GetAccount(), bnet::ArrayView<const char*>(&pCurrency, 1),
        bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, BSCreationClubManager>(
            this, &BSCreationClubManager::OnRefreshBNetEntitlements));
    uiRequest = asyncProxy.uiId;
    if (uiRequest != static_cast<uint64_t>(-1)) {
      pPlatform->AddRequest(uiRequest, new BSAsyncRequest<RefreshCallback>(asyncProxy, std::move(aCallback)));
      BSBNetLogger::SubmitRequestForLogging(uiRequest, "bnet::Ugc::RefreshEntitlement");
    }
  }
  return uiRequest;
}

}
}   // namespace f4m_1425c4b20
#pragma pop_macro("_VARIADIC_MAX")
