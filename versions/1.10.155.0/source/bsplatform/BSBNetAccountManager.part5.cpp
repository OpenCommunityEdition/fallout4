#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>

// @f4 0x1425b65c0
// BSPlatform::BSBNetAccountManager::OnAuthenticate   bsbnetaccountmanager.cpp:373
namespace f4m_1425b65d0 {
// src: PC_PDB_2019 0x1425b65d0

namespace bnet {
enum BNetError : __int64 {};

class User;

template <typename T>
class UniquePtr {
public:
    UniquePtr& operator=(UniquePtr&& other);

    void reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

class AccountResult {
public:
    UniquePtr<User> user;
};

class AccountAuthenticationStatus {
public:
    unsigned char m_systems[3000];
};
} // namespace bnet

extern "C" const char* bnet_User_GetId(bnet::User*);

namespace BSPlatform {

enum BNetResult {};

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
};

template <typename T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    unsigned char pad08[0x38];
    T callback;
};

class BSBizIntEventManager {
public:
    void HandleBNetLogin(const char* userName);
};

class BSBNetLogger {
public:
    static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode, const bnet::AccountAuthenticationStatus& arAuthenticationStatus);
};

class BSBethesdaPlatform {
private:
    BSAsyncRequestBase* GetRequest(unsigned __int64 aOperationId) const;
    friend class BSBNetAccountManager;

public:
    unsigned __int64 RefreshBNetEntitlementsAsync(std::function<void(BNetResult, unsigned __int64)> aCallback);
    bool DeleteRequest(unsigned __int64 aOperationId);

    unsigned char pad00[0xc0];
    BSBizIntEventManager eventManager;
};

BNetResult GetBNetResult(bnet::BNetError aeErrorCode);

class BSBNetAccountManager {
public:
    void OnAuthenticate(
        unsigned __int64 aOperationId,
        bnet::UniquePtr<bnet::AccountResult>&& aspResult,
        bnet::BNetError aeErrorCode,
        const bnet::AccountAuthenticationStatus& arAuthenticationStatus);

    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};

void BSBNetAccountManager::OnAuthenticate(
    unsigned __int64 aOperationId,
    bnet::UniquePtr<bnet::AccountResult>&& aspResult,
    bnet::BNetError aeErrorCode,
    const bnet::AccountAuthenticationStatus& arAuthenticationStatus)
{
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arAuthenticationStatus);
    upUser.reset();

    BSAsyncRequestBase* req = pParent->GetRequest(aOperationId);
    if (!req) {
        return;
    }

    typedef BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)> > AuthRequest;
    AuthRequest* authReq = dynamic_cast<AuthRequest*>(req);
    if (authReq) {
        BNetResult result = GetBNetResult(aeErrorCode);
        if (aspResult.m_ptr && aspResult.m_ptr->user.m_ptr) {
            upUser = static_cast<bnet::UniquePtr<bnet::User>&&>(aspResult.m_ptr->user);
        }
        if (upUser.m_ptr) {
            pParent->RefreshBNetEntitlementsAsync(std::function<void(BNetResult, unsigned __int64)>());
            const char* userName = bnet_User_GetId(upUser.m_ptr);
            pParent->eventManager.HandleBNetLogin(userName);
        }
        if (authReq->callback) {
            authReq->callback(result, aOperationId);
        }
    }

    pParent->DeleteRequest(aOperationId);
}

} // namespace BSPlatform
}   // namespace f4m_1425b65d0

// @f4 0x1425b6880
// BSPlatform::BSBNetAccountManager::OnQuickCreate   bsbnetaccountmanager.cpp:674
namespace f4m_1425b6890 {
namespace bnet
{
class AccountAuthenticationStatus;
class AccountResult;
class User;

// src: PC_PDB_2019 0x1425b6890
enum BNetError : __int64
{
    kBNetErrorNone = 0
};

template <class T>
class UniquePtr
{
public:
    void reset(T* p = nullptr)
    {
        if (m_deleter != nullptr)
            m_deleter(m_ptr);
        m_ptr = p;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

// src: PC_PDB_2019 0x1425b6890
class AccountResult
{
public:
    UniquePtr<User> m_user;
};
}

namespace BSPlatform
{
// src: PC_PDB_2019 0x1425b6890
enum BNetResult
{
    kBNetResultNone = 0
};

// src: PC_PDB_2019 0x1425b6890
class BSBNetAccountManager
{
public:
    void OnQuickCreate(unsigned __int64 aOperationId,
                       bnet::UniquePtr<bnet::AccountResult>&& aspResult,
                       bnet::BNetError aeErrorCode,
                       const bnet::AccountAuthenticationStatus& arAuthenticationStatus);

    void* pParent;                // BSBethesdaPlatform*
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};
}

extern unsigned char DAT_1438adda0[];
extern unsigned char DAT_1438ade50[];

__int64 RTDynamicCast(__int64, int, __int64, __int64, int);
void BSPlatform_BSBNetLogger_SubmitResponseForLogging(unsigned __int64, bnet::BNetError, const bnet::AccountAuthenticationStatus&);
__int64 BSPlatform_BSBethesdaPlatform_GetRequest(void*, unsigned __int64);
int BSPlatform_GetBNetResult(bnet::BNetError);
void bnet_UniquePtr_op_assign(bnet::UniquePtr<bnet::User>*, const bnet::UniquePtr<bnet::User>*);
void BSPlatform_BSBethesdaPlatform_DeleteRequest(void*, unsigned __int64);

// Request object that carries the quick-create completion callback.
struct QuickCreateRequest
{
    unsigned char m_requestBase[0x40];
    std::function<void(BSPlatform::BNetResult, unsigned __int64)> m_callback;
};

// src: PC_PDB_2019 0x1425b6890
void BSPlatform::BSBNetAccountManager::OnQuickCreate(unsigned __int64 aOperationId,
                                                     bnet::UniquePtr<bnet::AccountResult>&& aspResult,
                                                     bnet::BNetError aeErrorCode,
                                                     const bnet::AccountAuthenticationStatus& arAuthenticationStatus)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging(aOperationId, aeErrorCode, arAuthenticationStatus);

    upUser.reset();

    void* pRequest = (void*)BSPlatform_BSBethesdaPlatform_GetRequest(pParent, aOperationId);
    if (pRequest != nullptr)
    {
        QuickCreateRequest* pQuickCreate = (QuickCreateRequest*)RTDynamicCast(
            (__int64)pRequest, 0, (__int64)DAT_1438adda0, (__int64)DAT_1438ade50, 0);
        if (pQuickCreate != nullptr)
        {
            BSPlatform::BNetResult eResult = (BSPlatform::BNetResult)BSPlatform_GetBNetResult(aeErrorCode);

            bnet::AccountResult* pAccountResult = aspResult.m_ptr;
            if (pAccountResult != nullptr && pAccountResult->m_user.m_ptr != nullptr)
                bnet_UniquePtr_op_assign(&upUser, &pAccountResult->m_user);

            if (pQuickCreate->m_callback)
                pQuickCreate->m_callback(eResult, aOperationId);
        }

        BSPlatform_BSBethesdaPlatform_DeleteRequest(pParent, aOperationId);
    }
}
}   // namespace f4m_1425b6890
