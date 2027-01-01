#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "MemoryManager.h"
#include <chrono>
#include <new>
#include <memory>
#include <type_traits>

// @f4 0x1425c4d60
// BSPlatform::BSCreationClubManager::RefreshSteamEntitlements   bscreationclubmanager.cpp:525
namespace f4m_1425c4d70 {
// src: PC_PDB_2019 0x1425c4d70

namespace BSPlatform {
enum BNetResult { BNetResult_Success = 0, BNetResult_Error = 1, BNetResult_Cancelled = 2, BNetResult_Failed = 7 };
struct BSBethesdaPlatform;
struct BSBNetAccountManager;
struct BSCreationClubManager;
}

extern "C" const void* const DAT_143048a38;
extern "C" bool BSPlatform_BSBNetAccountManager_IsLoggedIn(void* accountManager, bool b) throw(...);
extern "C" unsigned long long BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync(void* pThis, void* fn) throw(...);
extern "C" BSPlatform::BNetResult BSPlatform_BSBethesdaPlatform_FlushRequest(void* pThis, unsigned long long request) throw(...);

namespace BSPlatform {

struct BSCreationClubManager
{
    void* pParent;
    BSBNetAccountManager* pAccountManager;
    char pad[0x20];
    BNetResult RefreshSteamEntitlements() throw(...);
};

// std::function's inline _Func_impl frame for a one-pointer callable.
struct FuncFrame
{
    void* vptr;   // _Func_impl vftable
    void* arg;    // captured &eresult
    char  pad[0x8];
    void* self;   // _Ptr back-pointer
};

BNetResult BSCreationClubManager::RefreshSteamEntitlements() throw(...)
{
    BNetResult eresult = (BNetResult)4;
    try
    {
        if (pParent && *(char*)((char*)pParent + 0xa) && pAccountManager && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountManager, true))
        {
            FuncFrame frame;
            frame.vptr = (void*)&DAT_143048a38;
            frame.arg = &eresult;
            frame.self = &frame;
            unsigned long long req = BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync(this, &frame);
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
}   // namespace f4m_1425c4d70

// @f4 0x1425c4e00
// BSPlatform::BSCreationClubManager::RefreshSteamEntitlementsAsync   bscreationclubmanager.cpp:559
namespace f4m_1425c4e10 {
// src: reasoned name for the platform utility's ticket query
class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance();

    virtual ~BSSystemUtility();
    virtual void GetSteamAppTicket(uint8_t** ticket, uint64_t* ticketSize) = 0;
};

namespace BSPlatform
{
    // src: PC_PDB_2019 callback signature
    enum BNetResult : int;

    // src: PC_PDB_2019 class and virtual destructor
    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        // src: reasoned names for the leading platform state fields
        bool initialized;
        bool shuttingDown;
        bool steamEntitlementsEnabled;
    };

    // src: PC_PDB_2019 0x1425b28d0
    class BSBNetAccountManager
    {
    public:
        bool IsLoggedIn(bool requireOnline) const;
    };

    // src: PC_PDB_2019 manager layout and overload signatures
    class BSCreationClubManager
    {
    public:
        typedef std::function<void(BNetResult, uint64_t)> EntitlementsCallback;

        uint64_t RefreshSteamEntitlementsAsync(EntitlementsCallback aCallback);

    private:
        BSBethesdaPlatform* pParent;
        BSBNetAccountManager* pAccountManager;
    };

    uint64_t BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync_2(BSCreationClubManager* manager, uint8_t* pappTicket,
                           uint64_t uiappTicketSize, BSCreationClubManager::EntitlementsCallback* aCallback);

    // src: PC_PDB_2019 0x1425c4e10
    uint64_t BSCreationClubManager::RefreshSteamEntitlementsAsync(const EntitlementsCallback aCallback)
    {
        // src: reasoned name for the asynchronous request identifier
        uint64_t requestId = UINT64_MAX;
        if (pParent && pParent->steamEntitlementsEnabled && pAccountManager &&
            pAccountManager->IsLoggedIn(true))
        {
            uint8_t* pappTicket = nullptr;
            uint64_t uiappTicketSize = 0;
            BSSystemUtility::QInstance().GetSteamAppTicket(&pappTicket, &uiappTicketSize);
            if (pappTicket && *pappTicket)
            {
                // The overload takes ownership of the callback constructed in its argument storage.
                std::aligned_storage<sizeof(EntitlementsCallback),
                                     __alignof(EntitlementsCallback)>::type callbackStorage;
                std::allocator<EntitlementsCallback>().construct(
                    reinterpret_cast<EntitlementsCallback*>(&callbackStorage), aCallback);
                requestId = BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync_2(this, pappTicket, uiappTicketSize,
                                           reinterpret_cast<EntitlementsCallback*>(&callbackStorage));
            }
        }

        return requestId;
    }
}
}   // namespace f4m_1425c4e10

// @f4 0x1425c4f30
// BSPlatform::BSCreationClubManager::RefreshSteamEntitlements   bscreationclubmanager.cpp:591
namespace f4m_1425c4f40 {
extern void* DAT_143048a78;

namespace BSPlatform
{
enum BNetResult
{
    kSuccess = 0,
    kError = 2,
    kDefault = 4,
    kNotLoggedIn = 7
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

struct EntitlementCapture
{
    BNetResult* pResult;
};

struct CallbackBase
{
    void* pVtable;
    BNetResult* pResult;
    uint64_t unk10;
    CallbackBase* pImpl;

    CallbackBase() : pImpl(0) {}
    ~CallbackBase();
    static CallbackBase* AllocateLarge(size_t aSize);
};

struct EntitlementCallback : public CallbackBase
{
    template <class Fn>
    EntitlementCallback(const Fn& arCapture)
    {
        if (sizeof(Fn) <= 16)
        {
            pVtable = &DAT_143048a78;
            pResult = arCapture.pResult;
            pImpl = this;
        }
        else
        {
            pImpl = AllocateLarge(sizeof(Fn));
        }
    }

    EntitlementCallback(const EntitlementCallback&);
};

class BSCreationClubManager
{
public:
    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;

    BNetResult RefreshSteamEntitlements(unsigned char* apAppTicket, unsigned __int64 auiTicketSize);
};
}

uint64_t BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync_2(
    BSPlatform::BSCreationClubManager* apManager,
    unsigned char* apAppTicket,
    uint64_t auiTicketSize,
    BSPlatform::EntitlementCallback aCallback);

// src: PC_PDB_2019 0x1425c4f40
BSPlatform::BNetResult BSPlatform::BSCreationClubManager::RefreshSteamEntitlements(unsigned char* apAppTicket, unsigned __int64 auiTicketSize)
{
    BNetResult eresult = kDefault;
    if (!pParent || !pParent->bInitialized || !pAccountManager || !pAccountManager->IsLoggedIn(true))
    {
        return kNotLoggedIn;
    }

    EntitlementCapture capture = { &eresult };
    uint64_t uiRequest = BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync_2(this, apAppTicket, auiTicketSize, capture);
    if (uiRequest != static_cast<uint64_t>(-1))
    {
        pParent->FlushRequest(uiRequest);
        return eresult;
    }
    return kError;
}
}   // namespace f4m_1425c4f40
