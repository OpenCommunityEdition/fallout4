#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1425c8060
// BSPlatform::BSCreationClubManager::DeleteCreation   bscreationclubmanager.cpp:1897
namespace f4m_1425c8070 {
extern unsigned char DAT_143048db8[];

bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void*, bool);
__int64 BSPlatform_BSCreationClubManager_DeleteCreationAsync(__int64, __int64, __int64);
void BSPlatform_BSBethesdaPlatform_FlushRequest(__int64, __int64);

int BSPlatform_BSCreationClubManager_DeleteCreation(__int64 a0, __int64 a1)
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
                        lframe[0] = (__int64)DAT_143048db8;
                        lframe[1] = (__int64)&eresult;
                        lframe[3] = (__int64)&lframe[0];
                        request = BSPlatform_BSCreationClubManager_DeleteCreationAsync(a0, a1, (__int64)&lframe[0]);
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
}   // namespace f4m_1425c8070

// @f4 0x1425c8110
// BSPlatform::BSCreationClubManager::DeleteCreationAsync   bscreationclubmanager.cpp:1932
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425c8120 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_143048590[];
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b1e0[];
extern const char DAT_14303b418[];
}

extern void bnet_AsyncOperationProxy_ctor(void* destination, void* source);

namespace BSPlatform {
struct DeleteCreationRequest;
}

class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    friend struct BSPlatform::DeleteCreationRequest;
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BSFixedString {
public:
    BSFixedString();

private:
    const char* data;
};

namespace bnet_std {
struct void_t;
}

namespace bnet {
enum BNetError : int;
class HttpResponseInfo;

namespace _impl {
class AsyncOperation;

template <class Operation, class Error>
class Observable;

template <class Observed>
class Observer {
public:
    void Release();

private:
    uint64_t state[3];
};
}
}

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> DeleteCreationCompletion;

class BSCreationClubManager;
class BSAsyncRequestBase;

class BSBethesdaPlatform {
public:
    uint8_t platformState[0x0a];
    uint8_t initialized;

private:
    friend class BSCreationClubManager;
    bool AddRequest(uint64_t requestId, BSAsyncRequestBase* request);
};

class BSBNetAccountManager {
public:
    uint8_t accountState[0x10];
    void* session;

    bool IsLoggedIn(bool requireSession) const;
    void* GetSession() const { return session; }
};

class BSBNetLogger {
public:
    static void SubmitRequestForLogging(uint64_t requestId, const char* name);
};

class BSCreationClubManager {
public:
    uint64_t DeleteCreationAsync(const char* apContentId, DeleteCreationCompletion aCallback);

private:
    void OnDeleteCreation(uint64_t requestId, bnet_std::void_t&& result,
                          bnet::BNetError error, const bnet::HttpResponseInfo& response);

    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
};

struct DeleteCreationOperation {
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError>> observer;
    uint64_t requestId;

    DeleteCreationOperation() {}
    DeleteCreationOperation(const DeleteCreationOperation& other) {
        bnet_AsyncOperationProxy_ctor(this, const_cast<DeleteCreationOperation*>(&other));
    }
    ~DeleteCreationOperation() { observer.Release(); }
};

struct DeleteCreationCallbackSlot {
    uint64_t value;
    uint8_t active;

    DeleteCreationCallbackSlot() : value(0), active(0) {}
};

struct DeleteCreationCallbackBase {
    void* volatile vtable;
    uint64_t requestId;
    uint8_t active;
    uint64_t context;
    int32_t status;
    int32_t error;
    uint64_t responseState;
    DeleteCreationCallbackSlot success;
    uint8_t successStorage[0x200];
    DeleteCreationCallbackSlot failure;
    uint8_t failureStorage[0x1f8];

    DeleteCreationCallbackBase()
        : requestId(uint64_t(-1)), active(0), context(0), status(-1), error(-1), success(), failure() {}
    ~DeleteCreationCallbackBase() { vtable = DAT_143038348; }
};

typedef void (BSCreationClubManager::*DeleteCreationHandler)(uint64_t, bnet_std::void_t&&,
                                                            bnet::BNetError, const bnet::HttpResponseInfo&);

struct DeleteCreationCallbackBind : public DeleteCreationCallbackBase {
    BSCreationClubManager* manager;
    DeleteCreationHandler handler;

    DeleteCreationCallbackBind(BSCreationClubManager* object, DeleteCreationHandler method)
        : DeleteCreationCallbackBase() {
        vtable = DAT_143048590;
        manager = object;
        handler = method;
    }
};

class BSAsyncRequestBase {
public:
    void* vtable;
    DeleteCreationOperation operation;
    int64_t timestamp;
    BSFixedString name;
    uint32_t flags;

    BSAsyncRequestBase(const DeleteCreationOperation& asyncProxy)
        : vtable(DAT_14303b1d0), operation(asyncProxy), timestamp(0), name(), flags(0) {
        timestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct DeleteCreationRequest : public BSAsyncRequestBase {
    DeleteCreationCompletion callback;

    __forceinline void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    DeleteCreationCompletion&& InitializeCallback(DeleteCreationCompletion&& completion) {
        vtable = DAT_14303b1e0;
        return std::move(completion);
    }

    DeleteCreationRequest(const DeleteCreationOperation& asyncProxy, DeleteCreationCompletion&& completion)
        : BSAsyncRequestBase(asyncProxy), callback(InitializeCallback(std::move(completion))) {}
};

} // namespace BSPlatform

extern BSPlatform::DeleteCreationOperation bnet_Ugc_Delete(
    void* session, const char* contentId, const BSPlatform::DeleteCreationCallbackBase& callback);

namespace BSPlatform {

// src: PC_PDB_2019 0x1425c8120
uint64_t BSCreationClubManager::DeleteCreationAsync(const char* apContentId, DeleteCreationCompletion aCallback) {
    const uint64_t invalidRequest = uint64_t(-1);
    uint64_t requestId = invalidRequest;
    if (pParent && pParent->initialized && pAccountManager && pAccountManager->IsLoggedIn(true) &&
        apContentId && *apContentId) {
        DeleteCreationOperation asyncProxy = bnet_Ugc_Delete(
            pAccountManager->GetSession(), apContentId, DeleteCreationCallbackBind(this, &BSCreationClubManager::OnDeleteCreation));
        requestId = asyncProxy.requestId;
        if (requestId != invalidRequest) {
            DeleteCreationRequest* request = new DeleteCreationRequest(asyncProxy, std::move(aCallback));
            pParent->AddRequest(requestId, request);
            BSBNetLogger::SubmitRequestForLogging(requestId, DAT_14303b418);
        }
    }
    return requestId;
}

} // namespace BSPlatform
}   // namespace f4m_1425c8120
#pragma pop_macro("_VARIADIC_MAX")
