#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdint.h>
#include "Setting.h"
#include <string.h>
#include <functional>
#include <utility>
#include <chrono>
#include <type_traits>

// @f4 0x1425b28c0
// BSPlatform::BSBNetAccountManager::IsLoggedIn   bsbnetaccountmanager.cpp:99
namespace f4m_1425b28d0 {
namespace bnet
{
    struct String
    {
        char* pData;
        uint64_t uiLength;
        char* pInlineBuffer;
        uint64_t uiCapacity;
        char cInlineData[8];

        size_t Capacity() const { return static_cast<size_t>(pInlineBuffer - pData); }
        const char* c_str() const
        {
            return (Capacity() != 0) ? pData : cInlineData;
        }
    };

    class User;

    template <class T>
    struct UniquePtr
    {
        T* pObject;
        T* get() const { return pObject; }
    };
}

const char* bnet_User_GetUsername(const bnet::User* apUser);
const bnet::String* bnet_User_GetAccessToken(const bnet::User* apUser);
const bnet::String* bnet_User_GetCdpAccessToken(const bnet::User* apUser);

namespace BSPlatform
{
    class BSBethesdaPlatform
    {
    public:
        uint64_t platformHeader;
        uint16_t platformFlags;
        bool bLoggedIn;
    };

    class BSBNetAccountManager
    {
    public:
        BSBethesdaPlatform* pParent;
        int iEntitlementsProductId;
        bnet::UniquePtr<bnet::User> upUser;

        bool IsLoggedIn(bool abValidateCDP) const;
    };
}

static inline bool IsStringEmpty(const char* apStr)
{
    return (!apStr || !*apStr) ? 1 : 0;
}

// src: PC_PDB_2019 0x1425b28d0
bool BSPlatform::BSBNetAccountManager::IsLoggedIn(bool abValidateCDP) const
{
    bool bResult = false;
    if (pParent && pParent->bLoggedIn && upUser.get())
    {
        const char* pAccount = bnet_User_GetUsername(upUser.get());
        const char* pName = bnet_User_GetAccessToken(upUser.get())->c_str();
        const char* pCDP = bnet_User_GetCdpAccessToken(upUser.get())->c_str();
        if (!IsStringEmpty(pAccount))
        {
            if (!IsStringEmpty(pName))
            {
                if (abValidateCDP)
                    bResult = !IsStringEmpty(pCDP);
                else
                    bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1425b28d0

// @f4 0x1425b2ab0
// BSPlatform::BSBNetAccountManager::LoginAsync   bsbnetaccountmanager.cpp:159
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425b2ac0 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_143045b20[];
extern void* DAT_14303b1e0[];
extern const char DAT_143045b50[];
extern void* DAT_143045ae8[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSBNetAccountManager_OnAuthenticate();
extern void* op_new(size_t size);
extern bool BSPlatform_BSBNetAccountManager_IsValidUsernameCharacters(const void* acctMgr, const char* s);
extern bool BSPlatform_BSBNetAccountManager_IsValidPasswordCharacters(const void* acctMgr, const char* s);
extern void AccountAuthenticationStatus_System_ctor(void* elem);
extern void AccountAuthenticationStatus_System_dtor(void* elem);
extern void eh_vector_constructor_iterator(void* ptr, size_t sz, int count, void (*ctor)(void*), void (*dtor)(void*));
extern void eh_vector_destructor_iterator(void* ptr, size_t sz, int count, void (*dtor)(void*));
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void impl_Observer_Release(void* op);

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc> class BSStringT;
class BSTArrayHeapAllocator;
template <class T, class Alloc> class BSTArray;

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;
class BSEntitlement;
struct BSExternalServerStatusInfo;

typedef std::function<void(BNetResult, uint64_t)> Fn_1425b2ac0;

struct AsyncOp_1425b2ac0 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425b2ac0() {}
    AsyncOp_1425b2ac0(const AsyncOp_1425b2ac0& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_1425b2ac0() { impl_Observer_Release(this); }
};

struct BaseCallback_1425b2ac0 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    BaseCallback_1425b2ac0() : vtbl(DAT_143045ae8), m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0) {}
    ~BaseCallback_1425b2ac0() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
        vtbl = DAT_143038348;
    }
};

struct MidCallback_1425b2ac0 : public BaseCallback_1425b2ac0 {
    uint8_t elems[5 * 0x258];
    MidCallback_1425b2ac0() : BaseCallback_1425b2ac0() {
        eh_vector_constructor_iterator(elems, 0x258, 5, AccountAuthenticationStatus_System_ctor, AccountAuthenticationStatus_System_dtor);
    }
    ~MidCallback_1425b2ac0() {
        vtbl = DAT_143045ae8;
        eh_vector_destructor_iterator(elems, 0x258, 5, AccountAuthenticationStatus_System_dtor);
    }
};

struct CallbackBind_1425b2ac0 : public MidCallback_1425b2ac0 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425b2ac0(void* obj, void (*handler)()) : MidCallback_1425b2ac0() {
        vtbl = DAT_143045b20;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_1425b2ac0 {
    const char* pData;
    BSFixedString_1425b2ac0() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_1425b2ac0 {
    void* vtbl;
    AsyncOp_1425b2ac0 kOp;
    int64_t iTimestamp;
    BSFixedString_1425b2ac0 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425b2ac0(const AsyncOp_1425b2ac0& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425b2ac0() {}
};

struct BSAsyncRequest_1425b2ac0 : public BSAsyncRequestBase_1425b2ac0 {
    Fn_1425b2ac0 kCallback;
    __forceinline void* operator new(size_t sz) { return op_new(sz); }
    void operator delete(void* p);
    Fn_1425b2ac0&& SetVtbl(Fn_1425b2ac0&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_1425b2ac0(const AsyncOp_1425b2ac0& arOp, Fn_1425b2ac0&& arCb)
        : BSAsyncRequestBase_1425b2ac0(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_1425b2ac0 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_1425b2ac0 CallbackBind_t;
typedef BSPlatform::Fn_1425b2ac0 Fn_t;
extern BSPlatform::AsyncOp_1425b2ac0 bnet_Account_CredentialsAuthenticate(const char* user, const char* pass, const BSPlatform::BaseCallback_1425b2ac0& cb);

namespace BSPlatform {

struct BSBNetAccountManager {
    Platform_1425b2ac0* pPlatform;
    int32_t iEnv;
    uint32_t pad0c;
    void* pSession;
    void (*pSessionDestroy)(void*);
    uint64_t LoginAsync(const char* apUser, const char* apPass, Fn_t aCallback);
};

// Submits LoginAsync request and registers its completion callback.
// src: PC_PDB_2019 0x1425b2ac0
uint64_t BSBNetAccountManager::LoginAsync(const char* apUser, const char* apPass, Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pSessionDestroy) {
        pSessionDestroy(pSession);
    }
    pSession = 0;
    if (pPlatform && pPlatform->bInitialized) {
        if (BSPlatform_BSBNetAccountManager_IsValidUsernameCharacters(this, apUser) && BSPlatform_BSBNetAccountManager_IsValidPasswordCharacters(this, apPass)) {
            AsyncOp_1425b2ac0 op = bnet_Account_CredentialsAuthenticate(apUser, apPass, CallbackBind_t(this, (void(*)())BSPlatform_BSBNetAccountManager_OnAuthenticate));
            uiReqId = op.uiRequestId;
            if (uiReqId != (uint64_t)-1) {
                BSAsyncRequest_1425b2ac0* pReq = new BSAsyncRequest_1425b2ac0(op, std::move(aCallback));
                BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
                BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_143045b50);
            }
        } else if (aCallback) {
            aCallback(static_cast<BNetResult>(0x6a), uiReqId);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_1425b2ac0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b2e60
// BSPlatform::BSBNetAccountManager::LoginSteamAsync   bsbnetaccountmanager.cpp:220
namespace f4m_1425b2e70 {
extern void (*DAT_1465a34c0)(void*);
extern void (*DAT_142c176f8)(void*);

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

namespace bnet
{
class User;
class AccountResult;
enum BNetError : int;

template <class T>
class UniquePtr
{
public:
    UniquePtr() : ptr(nullptr), deleter(nullptr) {}
    ~UniquePtr() { Reset(); }

    void Reset()
    {
        if (deleter)
            deleter(ptr);
        ptr = nullptr;
    }

private:
    T* ptr;
    void (*deleter)(T*);
};

class AccountAuthenticationStatus
{
public:
    struct System
    {
        System();
        ~System();

    private:
        // src: reasoned ABI storage for the opaque authentication system record
        std::aligned_storage<600, 8>::type record;
    };

private:
    System systems[5];
};

class BaseCallback
{
public:
    virtual ~BaseCallback() {}
    virtual void Call() = 0;
    virtual UniquePtr<BaseCallback> BaseClone() const = 0;

};

template <class Result, class Status>
class Callback : public BaseCallback
{
public:
    Callback() : requestID(uint64_t(-1)), completed(false), error(0) {}
    virtual ~Callback() {}
    virtual UniquePtr<BaseCallback> BaseClone() const;
    virtual UniquePtr<Callback> Clone() const = 0;
    virtual UniquePtr<Callback> MakePtr() = 0;

protected:
    uint64_t requestID;
    bool completed;
    Result result;
    uint64_t error;
    Status status;
};

template <class CallbackType, class Receiver>
class CallbackBind;

template <class Result, class Status, class Receiver>
class CallbackBind<Callback<Result, Status>, Receiver> : public Callback<Result, Status>
{
    typedef Callback<Result, Status> CallbackType;
    typedef void (Receiver::*Handler)(uint64_t, Result&&, BNetError, const Status&);

public:
    CallbackBind(Receiver* receiver, Handler handler) : receiver(receiver), handler(handler) {}
    virtual void Call();
    virtual UniquePtr<CallbackType> Clone() const;
    virtual UniquePtr<CallbackType> MakePtr();

private:
    Receiver* receiver;
    Handler handler;
};

namespace _impl
{
class AsyncOperation;

template <class Subject>
class Observer;

template <class T, class Error>
class Observable;

typedef Observer<Observable<AsyncOperation, BNetError>> AsyncObserver;
void bnet_AsyncOperationProxy_ctor(AsyncObserver*, AsyncObserver&&);

template <class Subject>
class Observer
{
public:
    Observer(Observer&& other) { bnet_AsyncOperationProxy_ctor(this, static_cast<Observer&&>(other)); }
    void Release();
    ~Observer() { Release(); }
    uint64_t GetRequestID() const { return requestID; }

private:
    Subject* subject;
    Observer* next;
    Observer* previous;
    uint64_t requestID;
};

template <class T>
class StdAllocator
{
public:
    static void Deallocate(T* ptr) { DAT_1465a34c0(ptr); }
};

namespace _detail
{
template <class Char, int Capacity, bool Overflow, bool NullTerminate, class Allocator>
class FixedString
{
public:
    FixedString(FixedString&&);
    ~FixedString() { Tidy(); }

private:
    void Tidy()
    {
        if (first) {
            DAT_142c176f8(this);
            Allocator::Deallocate(first);
            first = nullptr;
            last = nullptr;
            capacity = nullptr;
        }
    }

private:
    Char* first;
    Char* last;
    Char* capacity;
    Char inlineText[Capacity + NullTerminate];
};
}

template <int Capacity, bool Overflow, bool NullTerminate, class Allocator>
class FixedString : public _detail::FixedString<char, Capacity, Overflow, NullTerminate, Allocator>
{
};
}

class AsyncOperationProxy
{
public:
    AsyncOperationProxy(AsyncOperationProxy&& other) : observer(std::move(other.observer)) {}

    uint64_t GetRequestID() const { return observer.GetRequestID(); }

private:
    _impl::AsyncObserver observer;
};

struct ExternalAuthInfo
{
    typedef _impl::FixedString<1024, true, true, _impl::StdAllocator<char>> Payload;

    virtual ~ExternalAuthInfo() {}
    virtual UniquePtr<ExternalAuthInfo> Clone() const;

protected:
    enum AuthType
    {
        Steam = 2
    };

    ExternalAuthInfo(AuthType type, Payload&& source) : type(type), payload(std::move(source)) {}

private:
    AuthType type;
    _impl::_detail::FixedString<char, 1024, true, true, _impl::StdAllocator<char>> payload;
};

struct SteamExternalAuthInfo : public ExternalAuthInfo
{
    __forceinline SteamExternalAuthInfo(const unsigned char* ticket, uint64_t size)
        : ExternalAuthInfo(Steam, SetPayload(ticket, size))
    {
    }

    virtual UniquePtr<ExternalAuthInfo> Clone() const;

private:
    static Payload SetPayload(const unsigned char* ticket, uint64_t size);
};

AsyncOperationProxy bnet_Account_ExternalAuthenticate(const ExternalAuthInfo&, const BaseCallback&);
}

namespace BSPlatform
{
enum BNetResult : int;
typedef std::function<void(BNetResult, uint64_t)> LoginCallback;

class BSAsyncRequestBase
{
public:
    BSAsyncRequestBase(bnet::AsyncOperationProxy&& proxy)
        : asyncProxy(std::move(proxy)), startTime(0), requestType(0)
    {
        startTime = std::chrono::duration_cast<std::chrono::milliseconds>(
                        std::chrono::system_clock::now().time_since_epoch())
                        .count();
    }

    virtual ~BSAsyncRequestBase();

private:
    bnet::AsyncOperationProxy asyncProxy;
    int64_t startTime;
    BSFixedString name;
    int requestType;
};

void std_Func_class_Resetm(void* storage, LoginCallback&& callback);

template <class Callback>
class RequestCallback
{
public:
    explicit RequestCallback(Callback&& source)
    {
        std_Func_class_Resetm(&storage.raw, std::move(source));
    }

private:
    struct Storage
    {
        ~Storage() { reinterpret_cast<Callback*>(&raw)->~Callback(); }

        typename std::aligned_storage<sizeof(Callback), std::alignment_of<Callback>::value>::type raw;
    };

    Storage storage;
};

template <class Callback>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    BSAsyncRequest(bnet::AsyncOperationProxy&& proxy, Callback&& completion)
        : BSAsyncRequestBase(std::move(proxy)), callback(std::move(completion))
    {
    }

private:
    RequestCallback<Callback> callback;
};

class BSBNetAccountManager;

class BSBethesdaPlatform
{
    friend class BSBNetAccountManager;

private:
    bool AddRequest(uint64_t requestID, BSAsyncRequestBase* request);

    void* platform;
    bool initialized;
    bool shuttingDown;
    bool online;
};

class BSBNetLogger
{
public:
    static void SubmitRequestForLogging(uint64_t requestID, const char* operation);
};

class BSBNetAccountManager
{
public:
    uint64_t LoginSteamAsync(unsigned char* apAppTicket, uint64_t auiTicketSize, LoginCallback aCallback);

private:
    void OnAuthenticate(uint64_t requestID, bnet::UniquePtr<bnet::AccountResult>&& result,
                        bnet::BNetError error, const bnet::AccountAuthenticationStatus& status);

    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};

// src: PC_PDB_2019 0x1425b2e70
uint64_t BSBNetAccountManager::LoginSteamAsync(unsigned char* apAppTicket, uint64_t auiTicketSize,
                                              LoginCallback aCallback)
{
    uint64_t requestID = uint64_t(-1);
    upUser.Reset();

    if (pParent && pParent->online && apAppTicket && auiTicketSize) {
        typedef bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus>
            AuthenticateCallback;
        bnet::AsyncOperationProxy asyncProxy =
            bnet::bnet_Account_ExternalAuthenticate(bnet::SteamExternalAuthInfo(apAppTicket, auiTicketSize),
                               bnet::CallbackBind<AuthenticateCallback, BSBNetAccountManager>(
                                   this, &BSBNetAccountManager::OnAuthenticate));

        requestID = asyncProxy.GetRequestID();
        if (requestID != uint64_t(-1)) {
            BSAsyncRequestBase* request =
                new BSAsyncRequest<LoginCallback>(std::move(asyncProxy), std::move(aCallback));
            pParent->AddRequest(requestID, request);
            BSBNetLogger::SubmitRequestForLogging(requestID, "bnet::Account::ExternalAuthenticate");
        }
    }

    return requestID;
}
}
}   // namespace f4m_1425b2e70
