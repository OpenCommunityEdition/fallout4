#include "f4_common.h"
#include <cstdint>
#include <cstddef>
#include <functional>
#include <new>
#include "BSTArray_inst.h"
#include <memory>
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <vector>
#include <type_traits>
#include <utility>
#include <windows.h>
#include <typeinfo>
#include <algorithm>
#include <string.h>
#include <stdio.h>
#include <xutility>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x1425b29a0
// BSPlatform::BSBNetAccountManager::Login   bsbnetaccountmanager.cpp:134
namespace f4m_1425b29b0 {
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();


namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSBNetAccountInfo;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> Fn_1425b29b0;
} // namespace BSPlatform

typedef BSPlatform::Fn_1425b29b0 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSBNetAccountManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
    void BSPlatform_BSBNetAccountManager_LoginSyncCallback(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
public:
    BSBethesdaPlatform* pPlatform;
    void* pPad08;
    void* pSession;
    void (*pfnSessionCleanup)(void*);

    bool IsLoggedIn(bool abCheck) const;
    uint64_t LoginAsync(const char* apUser, const char* apPass, Fn_t aCb);
    BNetResult Login(const char* apUser, const char* apPass);
};

// Dispatches Login synchronously and flushes the platform request.
// src: PC_PDB_2019 0x1425b29b0
BNetResult BSBNetAccountManager::Login(const char* apUser, const char* apPass) {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (pfnSessionCleanup) {
        pfnSessionCleanup(pSession);
    }
    pSession = 0;
    if (pPlatform && pPlatform->bInitialized) {
        uint64_t reqId = LoginAsync(apUser, apPass, std::bind(&BSBNetAccountManager::BSPlatform_BSBNetAccountManager_LoginSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eRes));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(6);
}

} // namespace BSPlatform
}   // namespace f4m_1425b29b0

// @f4 0x1425b2d50
// BSPlatform::BSBNetAccountManager::LoginSteam   bsbnetaccountmanager.cpp:195
namespace f4m_1425b2d60 {
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();


namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSBNetAccountInfo;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> Fn_1425b2d60;
} // namespace BSPlatform

typedef BSPlatform::Fn_1425b2d60 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSBNetAccountManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
    void BSPlatform_BSBNetAccountManager_LoginSyncCallback(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
public:
    BSBethesdaPlatform* pPlatform;
    void* pPad08;
    void* pSession;
    void (*pfnSessionCleanup)(void*);

    bool IsLoggedIn(bool abCheck) const;
    uint64_t LoginSteamAsync(uint8_t* apTicket, uint64_t auiSize, Fn_t aCb);
    BNetResult LoginSteam(uint8_t* apTicket, uint64_t auiSize);
};

// Dispatches LoginSteam synchronously and flushes the platform request.
// src: PC_PDB_2019 0x1425b2d60
BNetResult BSBNetAccountManager::LoginSteam(uint8_t* apTicket, uint64_t auiSize) {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (pfnSessionCleanup) {
        pfnSessionCleanup(pSession);
    }
    pSession = 0;
    if (pPlatform && pPlatform->bInitialized) {
        uint64_t reqId = LoginSteamAsync(apTicket, auiSize, std::bind(&BSBNetAccountManager::BSPlatform_BSBNetAccountManager_LoginSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eRes));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(6);
}

} // namespace BSPlatform
}   // namespace f4m_1425b2d60

// @f4 0x1425b3190
// BSPlatform::BSBNetAccountManager::LoginPS4   bsbnetaccountmanager.cpp:255
namespace f4m_1425b31a0 {
#define _VARIADIC_MAX 10

// src: PC_PDB_2019 0x1425b31a0
// BSPlatform::BSBNetAccountManager::LoginPS4 (BSPlatform/BSBNetAccountManager.cpp): drops the current user, starts
// the PS4 login with a callback that stores its result, flushes the request and returns that result
// (6 when the platform is not ready).

// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

    static char DAT_1438cc980;            // the singleton's storage
    static unsigned int DAT_1438cce00;    // its init fence

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// The game's global operator new (src: PC_PDB_2019, MemoryManager.h)
inline void* operator new(size_t aSize)
{
    return MemoryManager::GetSingleton().Allocate(aSize, 0, false);
}

namespace bnet
{
    class User;

    // src: PC_PDB_2019 (bnet::UniquePtr<T>): owned pointer with its free function
    template <class T>
    class UniquePtr
    {
    public:
        void reset()
        {
            if (m_deleter)
                m_deleter(m_ptr);
            m_ptr = 0;
        }

        T* m_ptr;                       // 00
        void (*m_deleter)(T*);          // 08
    };
}

namespace BSPlatform
{
    // src: PC_PDB_2019 (BSPlatform::BNetResult, reduced)
    enum BNetResult
    {
        BNET_RESULT_PENDING = 4,
        BNET_RESULT_NOT_INITIALIZED = 6
    };

    // src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform, reduced)
    class BSBethesdaPlatform
    {
    private:
        friend class BSBNetAccountManager;
        BNetResult FlushRequest(unsigned __int64 auiRequestID);

        char cUnknown00[0xa];
    public:
        bool bInitialized;              // 0a
    };

    // src: PC_PDB_2019 (BSPlatform::BSBNetAccountManager, reduced)
    class BSBNetAccountManager
    {
    public:
        BNetResult LoginPS4();
        unsigned __int64 LoginPS4Async(std::function<void(BNetResult, unsigned __int64)> aCallback);

    private:
        // the login request's completion callback (stores the result)
        void BSPlatform_BSBNetAccountManager_LoginSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestID, BNetResult* apResult);

        BSBethesdaPlatform* pParent;            // 00
        int iEntitlementsProductId;             // 08
        bnet::UniquePtr<bnet::User> upUser;     // 10
    };
}

BSPlatform::BNetResult BSPlatform::BSBNetAccountManager::LoginPS4()
{
    BNetResult eresult = BNET_RESULT_PENDING;
    upUser.reset();
    if (pParent && pParent->bInitialized)
    {
        unsigned __int64 uiRequestID = LoginPS4Async(
            std::bind(&BSBNetAccountManager::BSPlatform_BSBNetAccountManager_LoginSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uiRequestID);
        return eresult;
    }
    return BNET_RESULT_NOT_INITIALIZED;
}
}   // namespace f4m_1425b31a0

// @f4 0x1425b3310
// BSPlatform::BSBNetAccountManager::LoginXboxOne   bsbnetaccountmanager.cpp:310
namespace f4m_1425b3320 {
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();


namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSBNetAccountInfo;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> Fn_1425b3320;
} // namespace BSPlatform

typedef BSPlatform::Fn_1425b3320 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSBNetAccountManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
    void BSPlatform_BSBNetAccountManager_LoginSyncCallback(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
public:
    BSBethesdaPlatform* pPlatform;
    void* pPad08;
    void* pSession;
    void (*pfnSessionCleanup)(void*);

    bool IsLoggedIn(bool abCheck) const;
    uint64_t LoginXboxOneAsync(Fn_t aCb);
    BNetResult LoginXboxOne();
};

// Dispatches LoginXboxOne synchronously and flushes the platform request.
// src: PC_PDB_2019 0x1425b3320
BNetResult BSBNetAccountManager::LoginXboxOne() {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (pfnSessionCleanup) {
        pfnSessionCleanup(pSession);
    }
    pSession = 0;
    if (pPlatform && pPlatform->bInitialized) {
        uint64_t reqId = LoginXboxOneAsync(std::bind(&BSBNetAccountManager::BSPlatform_BSBNetAccountManager_LoginSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eRes));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(6);
}

} // namespace BSPlatform
}   // namespace f4m_1425b3320

// @f4 0x1425b3650
// BSPlatform::BSBNetAccountManager::CreateQuickAccount   bsbnetaccountmanager.cpp:604
namespace f4m_1425b3660 {
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();


namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSBNetAccountInfo;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> Fn_1425b3660;
} // namespace BSPlatform

typedef BSPlatform::Fn_1425b3660 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSBNetAccountManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
    void BSPlatform_BSBNetAccountManager_CreateQuickAccountSyncCallback(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
public:
    BSBethesdaPlatform* pPlatform;
    void* pPad08;
    void* pSession;
    void (*pfnSessionCleanup)(void*);

    bool IsLoggedIn(bool abCheck) const;
    uint64_t CreateQuickAccountAsync(const BSBNetAccountInfo& arInfo, Fn_t aCb);
    BNetResult CreateQuickAccount(const BSBNetAccountInfo& arInfo);
};

// Dispatches CreateQuickAccount synchronously and flushes the platform request.
// src: PC_PDB_2019 0x1425b3660
BNetResult BSBNetAccountManager::CreateQuickAccount(const BSBNetAccountInfo& arInfo) {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (pfnSessionCleanup) {
        pfnSessionCleanup(pSession);
    }
    pSession = 0;
    if (pPlatform && pPlatform->bInitialized) {
        uint64_t reqId = CreateQuickAccountAsync(arInfo, std::bind(&BSBNetAccountManager::BSPlatform_BSBNetAccountManager_CreateQuickAccountSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eRes));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(6);
}

} // namespace BSPlatform
}   // namespace f4m_1425b3660

// @f4 0x1425b3b90
// BSPlatform::BSBNetAccountManager::IsAccountLinkable   bsbnetaccountmanager.cpp:727
namespace f4m_1425b3ba0 {
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();


namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSBNetAccountInfo;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> Fn_1425b3ba0;
} // namespace BSPlatform

typedef BSPlatform::Fn_1425b3ba0 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSBNetAccountManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
    void BSPlatform_BSBNetAccountManager_IsAccountLinkableSyncCallback(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
public:
    BSBethesdaPlatform* pPlatform;
    void* pPad08;
    void* pSession;
    void (*pfnSessionCleanup)(void*);

    bool IsLoggedIn(bool abCheck) const;
    uint64_t IsAccountLinkableAsync(Fn_t aCb);
    BNetResult IsAccountLinkable();
};

// Dispatches IsAccountLinkable synchronously and flushes the platform request.
// src: PC_PDB_2019 0x1425b3ba0
BNetResult BSBNetAccountManager::IsAccountLinkable() {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (pPlatform && pPlatform->bInitialized) {
        uint64_t reqId = IsAccountLinkableAsync(std::bind(&BSBNetAccountManager::BSPlatform_BSBNetAccountManager_IsAccountLinkableSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eRes));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(6);
}

} // namespace BSPlatform
}   // namespace f4m_1425b3ba0

// @f4 0x1425b3e50
// BSPlatform::BSBNetAccountManager::LinkSteam   bsbnetaccountmanager.cpp:838
namespace f4m_1425b3e60 {
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();


namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSBNetAccountInfo;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> Fn_1425b3e60;
} // namespace BSPlatform

typedef BSPlatform::Fn_1425b3e60 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSBNetAccountManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
    void BSPlatform_BSBNetAccountManager_LinkSyncCallback(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
public:
    BSBethesdaPlatform* pPlatform;
    void* pPad08;
    void* pSession;
    void (*pfnSessionCleanup)(void*);

    bool IsLoggedIn(bool abCheck) const;
    uint64_t LinkSteamAsync(uint8_t* apTicket, uint64_t auiSize, Fn_t aCb);
    BNetResult LinkSteam(uint8_t* apTicket, uint64_t auiSize);
};

// Dispatches LinkSteam synchronously and flushes the platform request.
// src: PC_PDB_2019 0x1425b3e60
BNetResult BSBNetAccountManager::LinkSteam(uint8_t* apTicket, uint64_t auiSize) {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (IsLoggedIn(false)) {
        uint64_t reqId = LinkSteamAsync(apTicket, auiSize, std::bind(&BSBNetAccountManager::BSPlatform_BSBNetAccountManager_LinkSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eRes));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(7);
}

} // namespace BSPlatform
}   // namespace f4m_1425b3e60

// @f4 0x1425b4220
// BSPlatform::BSBNetAccountManager::LinkPS4   bsbnetaccountmanager.cpp:896
namespace f4m_1425b4230 {
#define _VARIADIC_MAX 10

extern unsigned DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, unsigned* initState);
void* MemoryManager_Allocate(void* pool, size_t size, unsigned int alignment, bool clear);

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
}

inline void operator delete(void* ptr)
{
    (void)ptr;
}

namespace BSPlatform
{
enum BNetResult
{
    BNET_UNKNOWN_ERROR = 4,
    BNETRESULT_FAILURE = 7
};

class BSBethesdaPlatform
{
    friend class BSBNetAccountManager;
    BNetResult FlushRequest(uint64_t requestId);
};

class BSBNetAccountManager
{
public:
    BNetResult LinkPS4();
    bool IsLoggedIn(bool checkEntitlements) const;

private:
    void BSPlatform_BSBNetAccountManager_LinkSyncCallback_2(BNetResult result, uint64_t requestId, BNetResult* outResult);
    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    void* upUser;
};
}

typedef std::function<void(BSPlatform::BNetResult, uint64_t)> LinkCallback;

inline void UseCallback(LinkCallback callback)
{
    (void)callback;
}

// src: PC_PDB_2019 0x1425b4360
BSPlatform::BNetResult BSPlatform::BSBNetAccountManager::LinkPS4()
{
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    if (IsLoggedIn(false))
    {
        UseCallback(std::bind(&BSBNetAccountManager::BSPlatform_BSBNetAccountManager_LinkSyncCallback_2, this,
                              std::placeholders::_1, std::placeholders::_2, &eresult));

        pParent->FlushRequest(0xffffffffffffffffULL);
        return eresult;
    }
    return BNETRESULT_FAILURE;
}
}   // namespace f4m_1425b4230

// @f4 0x1425b4350
// BSPlatform::BSBNetAccountManager::LinkXboxOne   bsbnetaccountmanager.cpp:949
namespace f4m_1425b4360 {
#define _VARIADIC_MAX 10

extern unsigned DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, unsigned* initState);
void* MemoryManager_Allocate(void* pool, size_t size, unsigned int alignment, bool clear);

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
}

inline void operator delete(void* ptr)
{
    (void)ptr;
}

namespace BSPlatform
{
enum BNetResult
{
    BNET_UNKNOWN_ERROR = 4,
    BNETRESULT_FAILURE = 7
};

class BSBethesdaPlatform
{
    friend class BSBNetAccountManager;
    BNetResult FlushRequest(uint64_t requestId);
};

class BSBNetAccountManager
{
public:
    BNetResult LinkXboxOne();
    bool IsLoggedIn(bool checkEntitlements) const;

private:
    void BSPlatform_BSBNetAccountManager_LinkSyncCallback_2(BNetResult result, uint64_t requestId, BNetResult* outResult);
    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    void* upUser;
};
}

typedef std::function<void(BSPlatform::BNetResult, uint64_t)> LinkCallback;

inline void UseCallback(LinkCallback callback)
{
    (void)callback;
}

// src: PC_PDB_2019 0x1425b4360
BSPlatform::BNetResult BSPlatform::BSBNetAccountManager::LinkXboxOne()
{
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    if (IsLoggedIn(false))
    {
        UseCallback(std::bind(&BSBNetAccountManager::BSPlatform_BSBNetAccountManager_LinkSyncCallback_2, this,
                              std::placeholders::_1, std::placeholders::_2, &eresult));

        pParent->FlushRequest(0xffffffffffffffffULL);
        return eresult;
    }
    return BNETRESULT_FAILURE;
}
}   // namespace f4m_1425b4360

// @f4 0x1425b4480
// BSPlatform::BSBNetAccountManager::UnlinkSteam   bsbnetaccountmanager.cpp:1075
namespace f4m_1425b4490 {
#define _VARIADIC_MAX 10

// src: PC_PDB_2019 0x1425b4490

namespace BSPlatform
{
	enum BNetResult
	{
		BNET_RESULT_OK = 0,
		BNET_RESULT_FAILED = 1,
		BNET_RESULT_ABORTED = 2,
		BNET_RESULT_TIMED_OUT = 3,
		BNET_RESULT_PENDING = 4,
		BNET_RESULT_INVALID_ARGUMENT = 5,
		BNET_RESULT_SERVICE_UNAVAILABLE = 6,
		BNET_RESULT_NOT_LOGGED_IN = 7,
	};

	class BSBethesdaPlatform;

	class BSBNetAccountManager
	{
	public:
		BNetResult UnlinkSteam(char const* apPassword);

	private:
		void BSPlatform_BSBNetAccountManager_UnlinkSyncCallback(BNetResult aeResult, unsigned long long auiRequestId, BNetResult* apResult);

		BSBethesdaPlatform* pParent;
		int iEntitlementsProductId;
	};
}

extern char DAT_1438cc980[];
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(char* apMemoryManager, int* apInitFence);
void* MemoryManager_Allocate(char* apMemoryManager, unsigned long long auiSize, int aiAlignment, bool abAligned);
bool BSPlatform_BSBNetAccountManager_IsLoggedIn(BSPlatform::BSBNetAccountManager const* apThis, bool abCheckService);
unsigned long long BSPlatform_BSBNetAccountManager_UnlinkSteamAsync(BSPlatform::BSBNetAccountManager* apThis, char const* apPassword,
	std::function<void(BSPlatform::BNetResult, unsigned long long)> aCallback);
BSPlatform::BNetResult BSPlatform_BSBethesdaPlatform_FlushRequest(BSPlatform::BSBethesdaPlatform* apThis, unsigned long long auiRequestId);

inline void* operator new(size_t auiSize)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

	void* pMemory = MemoryManager_Allocate(DAT_1438cc980, auiSize, 0, false);
	if (!pMemory)
		std::_Xbad_alloc();
	return pMemory;
}

BSPlatform::BNetResult BSPlatform::BSBNetAccountManager::UnlinkSteam(char const* apPassword)
{
	BNetResult eresult = BNET_RESULT_PENDING;

	if (BSPlatform_BSBNetAccountManager_IsLoggedIn(this, false))
	{
		unsigned long long uiRequestId = BSPlatform_BSBNetAccountManager_UnlinkSteamAsync(this, apPassword,
			std::bind(&BSBNetAccountManager::BSPlatform_BSBNetAccountManager_UnlinkSyncCallback, this,
				std::placeholders::_1, std::placeholders::_2, &eresult));
		BSPlatform_BSBethesdaPlatform_FlushRequest(pParent, uiRequestId);
		return eresult;
	}
	return BNET_RESULT_NOT_LOGGED_IN;
}
}   // namespace f4m_1425b4490

// @f4 0x1425b4790
// BSPlatform::BSBNetAccountManager::UnlinkPS4   bsbnetaccountmanager.cpp:1125
namespace f4m_1425b47a0 {
#define _VARIADIC_MAX 10

// src: PC_PDB_2019 0x1425b47a0 (BSPlatform/BSBNetAccountManager.cpp)

// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

    static char DAT_1438cc980;            // the singleton's storage
    static unsigned int DAT_1438cce00;    // its init fence

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// The game's global operator new (src: PC_PDB_2019, MemoryManager.h)
inline void* operator new(size_t aSize)
{
    return MemoryManager::GetSingleton().Allocate(aSize, 0, false);
}

namespace BSPlatform
{
    // src: PC_PDB_2019 (BSPlatform::BNetResult, reduced)
    enum BNetResult
    {
        BNET_RESULT_PENDING = 4,
        BNET_RESULT_NOT_LOGGED_IN = 7
    };

    // src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform, reduced)
    class BSBethesdaPlatform
    {
    private:
        friend class BSBNetAccountManager;
        BNetResult FlushRequest(unsigned __int64 auiRequestID);
    };

    // src: PC_PDB_2019 (BSPlatform::BSBNetAccountManager, reduced)
    class BSBNetAccountManager
    {
    public:
        bool IsLoggedIn(bool abCheckServer) const;
        BNetResult UnlinkPS4(const char* apPassword);
        unsigned __int64 UnlinkPS4Async(const char* apPassword, std::function<void(BNetResult, unsigned __int64)> aCallback);

    private:
        // the unlink request's completion callback (stores the result)
        void BSPlatform_BSBNetAccountManager_UnlinkSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestID, BNetResult* apResult);

        BSBethesdaPlatform* pParent;   // 00
    };
}

BSPlatform::BNetResult BSPlatform::BSBNetAccountManager::UnlinkPS4(const char* apPassword)
{
    BNetResult eresult = BNET_RESULT_PENDING;
    if (IsLoggedIn(false))
    {
        unsigned __int64 uiRequestID = UnlinkPS4Async(apPassword,
            std::bind(&BSBNetAccountManager::BSPlatform_BSBNetAccountManager_UnlinkSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uiRequestID);
        return eresult;
    }
    return BNET_RESULT_NOT_LOGGED_IN;
}
}   // namespace f4m_1425b47a0

// @f4 0x1425b4aa0
// BSPlatform::BSBNetAccountManager::UnlinkXboxOne   bsbnetaccountmanager.cpp:1175
namespace f4m_1425b4ab0 {
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();


namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSBNetAccountInfo;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> Fn_1425b4ab0;
} // namespace BSPlatform

typedef BSPlatform::Fn_1425b4ab0 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSBNetAccountManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
    void BSPlatform_BSBNetAccountManager_UnlinkSyncCallback(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
public:
    BSBethesdaPlatform* pPlatform;
    void* pPad08;
    void* pSession;
    void (*pfnSessionCleanup)(void*);

    bool IsLoggedIn(bool abCheck) const;
    uint64_t UnlinkXboxOneAsync(const char* apAccountId, Fn_t aCb);
    BNetResult UnlinkXboxOne(const char* apAccountId);
};

// Dispatches UnlinkXboxOne synchronously and flushes the platform request.
// src: PC_PDB_2019 0x1425b4ab0
BNetResult BSBNetAccountManager::UnlinkXboxOne(const char* apAccountId) {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (IsLoggedIn(false)) {
        uint64_t reqId = UnlinkXboxOneAsync(apAccountId, std::bind(&BSBNetAccountManager::BSPlatform_BSBNetAccountManager_UnlinkSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eRes));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(7);
}

} // namespace BSPlatform
}   // namespace f4m_1425b4ab0

// @f4 0x1425b4db0
// BSPlatform::BSBNetAccountManager::VerifyLink   bsbnetaccountmanager.cpp:1273
namespace f4m_1425b4dc0 {
// src: PC_PDB_2019 0x1425b4dc0
#define _VARIADIC_MAX 10

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t auiSize, unsigned auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned* apInitFence);
};

inline void* operator new(size_t auiSize) {
    return MemoryManager::GetSingleton()->Allocate(auiSize, 0, false);
}

namespace BSPlatform {

enum BNetResult {
    kBNetResult_Error = 4,
    kBNetResult_NotLoggedIn = 7
};

enum BNetPlatform {
    kBNetPlatform_None = 0
};

class BSBethesdaPlatform {
private:
    BNetResult FlushRequest(uint64_t auiRequestId);
    friend class BSBNetAccountManager;
};

class BSBNetAccountManager {
public:
    BSBethesdaPlatform* pParent;

    bool IsLoggedIn(bool abCheckSession) const;
    uint64_t VerifyLinkAsync(BNetPlatform aePlatform, std::function<void(BNetResult, uint64_t)> aCallback);
    void BSPlatform_BSBNetAccountManager_VerifyLinkSyncCallback(BNetResult aeResult, uint64_t auiRequestId, BNetResult* apeOutResult);

    BNetResult VerifyLink(BNetPlatform aePlatform);
};

BNetResult BSBNetAccountManager::VerifyLink(BNetPlatform aePlatform) {
    BNetResult eresult = kBNetResult_Error;
    if (IsLoggedIn(false)) {
        uint64_t uiRequestId = VerifyLinkAsync(
            aePlatform,
            std::bind(&BSBNetAccountManager::BSPlatform_BSBNetAccountManager_VerifyLinkSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uiRequestId);
        return eresult;
    }
    return kBNetResult_NotLoggedIn;
}

}
}   // namespace f4m_1425b4dc0

// @f4 0x1425b50b0
// BSPlatform::BSBNetAccountManager::RequestCode   bsbnetaccountmanager.cpp:1393
namespace f4m_1425b50c0 {
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();


namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSBNetAccountInfo;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> Fn_1425b50c0;
} // namespace BSPlatform

typedef BSPlatform::Fn_1425b50c0 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSBNetAccountManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
    void BSPlatform_BSBNetAccountManager_RequestCodeSyncCallback(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
public:
    BSBethesdaPlatform* pPlatform;
    void* pPad08;
    void* pSession;
    void (*pfnSessionCleanup)(void*);

    bool IsLoggedIn(bool abCheck) const;
    uint64_t RequestCodeAsync(Fn_t aCb);
    BNetResult RequestCode();
};

// Dispatches RequestCode synchronously and flushes the platform request.
// src: PC_PDB_2019 0x1425b50c0
BNetResult BSBNetAccountManager::RequestCode() {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (pPlatform && pPlatform->bInitialized) {
        uint64_t reqId = RequestCodeAsync(std::bind(&BSBNetAccountManager::BSPlatform_BSBNetAccountManager_RequestCodeSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eRes));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(6);
}

} // namespace BSPlatform
}   // namespace f4m_1425b50c0

// @f4 0x1425b5370
// BSPlatform::BSBNetAccountManager::VerifyCode   bsbnetaccountmanager.cpp:1488
namespace f4m_1425b5380 {
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();


namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSBNetAccountInfo;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> Fn_1425b5380;
} // namespace BSPlatform

typedef BSPlatform::Fn_1425b5380 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSBNetAccountManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
    void BSPlatform_BSBNetAccountManager_VerifyCodeSyncCallback(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
public:
    BSBethesdaPlatform* pPlatform;
    void* pPad08;
    void* pSession;
    void (*pfnSessionCleanup)(void*);

    bool IsLoggedIn(bool abCheck) const;
    uint64_t VerifyCodeAsync(const char* apCode, Fn_t aCb);
    BNetResult VerifyCode(const char* apCode);
};

// Dispatches VerifyCode synchronously and flushes the platform request.
// src: PC_PDB_2019 0x1425b5380
BNetResult BSBNetAccountManager::VerifyCode(const char* apCode) {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (pPlatform && pPlatform->bInitialized) {
        uint64_t reqId = VerifyCodeAsync(apCode, std::bind(&BSBNetAccountManager::BSPlatform_BSBNetAccountManager_VerifyCodeSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eRes));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(6);
}

} // namespace BSPlatform
}   // namespace f4m_1425b5380

// @f4 0x1425b5e90
// BSPlatform::BSBNetAccountManager::AcceptLegalDocument   bsbnetaccountmanager.cpp:1763
namespace f4m_1425b5ea0 {
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();


namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSBNetAccountInfo;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> Fn_1425b5ea0;
} // namespace BSPlatform

typedef BSPlatform::Fn_1425b5ea0 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSBNetAccountManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
    void BSPlatform_BSBNetAccountManager_AcceptLegalDocumentSyncCallback(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
public:
    BSBethesdaPlatform* pPlatform;
    void* pPad08;
    void* pSession;
    void (*pfnSessionCleanup)(void*);

    bool IsLoggedIn(bool abCheck) const;
    uint64_t AcceptLegalDocumentAsync(int32_t aiDocId, Fn_t aCb);
    BNetResult AcceptLegalDocument(int32_t aiDocId);
};

// Dispatches AcceptLegalDocument synchronously and flushes the platform request.
// src: PC_PDB_2019 0x1425b5ea0
BNetResult BSBNetAccountManager::AcceptLegalDocument(int32_t aiDocId) {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (IsLoggedIn(false)) {
        uint64_t reqId = AcceptLegalDocumentAsync(aiDocId, std::bind(&BSBNetAccountManager::BSPlatform_BSBNetAccountManager_AcceptLegalDocumentSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eRes));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(7);
}

} // namespace BSPlatform
}   // namespace f4m_1425b5ea0

// @f4 0x1425b7150
// BSPlatform::BSBNetAccountManager::OnAcceptLegalDocument   bsbnetaccountmanager.cpp:1812
namespace f4m_1425b7160 {
namespace bnet {
enum BNetError : unsigned __int64 { kNoError = 0 };
class HttpResponseInfo;
class User;
}

namespace BSPlatform {

enum BNetResult { kResultOk = 0 };

class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase();
    char pad[0x38];
};

template <class F>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    F callback;     // 0x58
};

class BSBNetAccountManager;
class BSBethesdaPlatform
{
public:
    bool DeleteRequest(unsigned __int64 aId);
private:
    friend class BSBNetAccountManager;
    BSAsyncRequestBase* GetRequest(unsigned __int64 aId) const;
};

class BSBNetLogger
{
public:
    static void SubmitResponseForLogging(unsigned __int64 aId, bnet::BNetError aeError, const bnet::HttpResponseInfo& arInfo);
};

BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetAccountManager
{
public:
    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    void* upUser;
private:
    void OnAcceptLegalDocument(unsigned __int64 aOperationId, bool abResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);
};

// src: PC_PDB_2019 0x1425b7160
void BSBNetAccountManager::OnAcceptLegalDocument(unsigned __int64 aOperationId, bool abResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
    if (pRequest)
    {
        BSAsyncRequest<std::function<void (BNetResult, unsigned __int64)> >* pTyped =
            dynamic_cast<BSAsyncRequest<std::function<void (BNetResult, unsigned __int64)> >*>(pRequest);
        if (pTyped)
        {
            BNetResult result = kResultOk;
            if (!abResult || aeErrorCode)
                result = GetBNetResult(aeErrorCode);
            if (pTyped->callback)
                pTyped->callback(result, aOperationId);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

}
}   // namespace f4m_1425b7160

// @f4 0x1425b7440
// BSPlatform::BSBNetAccountManager::LoginSyncCallback   bsbnetaccountmanager.cpp:431
namespace f4m_1425b7450 {
void BSPlatform_BSBNetAccountManager_LoginSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425b7450

// @f4 0x1425b7450
// BSPlatform::BSBNetAccountManager::CreateQuickAccountSyncCallback   bsbnetaccountmanager.cpp:713
namespace f4m_1425b7460 {
void BSPlatform_BSBNetAccountManager_CreateQuickAccountSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425b7460

// @f4 0x1425b7460
// BSPlatform::BSBNetAccountManager::IsAccountLinkableSyncCallback   bsbnetaccountmanager.cpp:822
namespace f4m_1425b7470 {
void BSPlatform_BSBNetAccountManager_IsAccountLinkableSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425b7470

// @f4 0x1425b7470
// BSPlatform::BSBNetAccountManager::LinkSyncCallback   bsbnetaccountmanager.cpp:1060
namespace f4m_1425b7480 {
void BSPlatform_BSBNetAccountManager_LinkSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425b7480

// @f4 0x1425b7480
// BSPlatform::BSBNetAccountManager::UnlinkSyncCallback   bsbnetaccountmanager.cpp:1258
namespace f4m_1425b7490 {
void BSPlatform_BSBNetAccountManager_UnlinkSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425b7490

// @f4 0x1425b7490
// BSPlatform::BSBNetAccountManager::VerifyLinkSyncCallback   bsbnetaccountmanager.cpp:1379
namespace f4m_1425b74a0 {
void BSPlatform_BSBNetAccountManager_VerifyLinkSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425b74a0

// @f4 0x1425b74a0
// BSPlatform::BSBNetAccountManager::RequestCodeSyncCallback   bsbnetaccountmanager.cpp:1473
namespace f4m_1425b74b0 {
void BSPlatform_BSBNetAccountManager_RequestCodeSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425b74b0

// @f4 0x1425b74b0
// BSPlatform::BSBNetAccountManager::VerifyCodeSyncCallback   bsbnetaccountmanager.cpp:1579
namespace f4m_1425b74c0 {
void BSPlatform_BSBNetAccountManager_VerifyCodeSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425b74c0

// @f4 0x1425b74c0
// BSPlatform::BSBNetAccountManager::GetLegalDocumentsListSyncCallback   bsbnetaccountmanager.cpp:1743
namespace f4m_1425b74d0 {
class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& destination) const;
};

namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

class BSLegalDocument;
typedef BSTArray<BSLegalDocument, BSTArrayHeapAllocator> DocumentArray;

class BSBNetAccountManager
{
public:
    void BSPlatform_BSBNetAccountManager_GetLegalDocumentsListSyncCallback(BNetResult result, uint64_t requestId, const DocumentArray& documents,
                       BNetResult* resultOut, DocumentArray* documentsOut);
};

// Completion callback bound by BSBNetAccountManager::GetLegalDocumentsList and GetUnacceptedLegalDocumentsList: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSBNetAccountManager::BSPlatform_BSBNetAccountManager_GetLegalDocumentsListSyncCallback(BNetResult result, uint64_t, const DocumentArray& documents,
                                     BNetResult* resultOut, DocumentArray* documentsOut)
{
    if (resultOut)
        *resultOut = result;
    if (documentsOut && result == kBNetResult_Success)
        documents.CopyTo(*documentsOut);
}

}
}   // namespace f4m_1425b74d0

// @f4 0x1425b74f0
// BSPlatform::BSBNetAccountManager::AcceptLegalDocumentSyncCallback   bsbnetaccountmanager.cpp:1851
namespace f4m_1425b7500 {
void BSPlatform_BSBNetAccountManager_AcceptLegalDocumentSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425b7500

// @f4 0x1425b7500
// BSPlatform::BSBNetAccountManager::GetEntitlementsListSyncCallback   bsbnetaccountmanager.cpp:1956
namespace f4m_1425b7510 {
class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& destination) const;
};

namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

class BSEntitlement;
typedef BSTArray<BSEntitlement, BSTArrayHeapAllocator> EntitlementArray;

class BSBNetAccountManager
{
public:
    void BSPlatform_BSBNetAccountManager_GetEntitlementsListSyncCallback(BNetResult result, uint64_t requestId, const EntitlementArray& entitlements,
                       BNetResult* resultOut, EntitlementArray* entitlementsOut);
};

// Completion callback bound by BSBNetAccountManager::GetEntitlementsList: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSBNetAccountManager::BSPlatform_BSBNetAccountManager_GetEntitlementsListSyncCallback(BNetResult result, uint64_t, const EntitlementArray& entitlements,
                                     BNetResult* resultOut, EntitlementArray* entitlementsOut)
{
    if (resultOut)
        *resultOut = result;
    if (entitlementsOut && result == kBNetResult_Success)
        entitlements.CopyTo(*entitlementsOut);
}

}
}   // namespace f4m_1425b7510

// @f4 0x1425b7550
// <lambda_fb41d256e3f31cb3f14a0df8a346ce0c>::operator()   bsbnetaccountmanager.cpp:471
namespace f4m_1425b7560 {
void BSStringT_Set(void *callback, void *argument, uint32_t mode);

void lambda_fb41d256_op_call(void *object, uint32_t value, void *unused,
                   void *firstArgument, void *secondArgument) {
  uint32_t *stored = *static_cast<uint32_t **>(object);
  *stored = value;
  if (value == 0) {
    BSStringT_Set(*reinterpret_cast<void **>(static_cast<char *>(object) + 8),
                  firstArgument, 0);
    BSStringT_Set(
        *reinterpret_cast<void **>(static_cast<char *>(object) + 0x10),
        secondArgument, 0);
  }
}
}   // namespace f4m_1425b7560

// @f4 0x1425b7b20
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *)><<lam   functional:673
namespace f4m_1425b7b30 {
extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern char DAT_143046088[];
}
void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);
void* MemoryManager_Allocate(void* cbuffer, unsigned long long size, unsigned int align, bool flag);

struct Lambda { void* f[3]; };
struct FuncImpl { void* vtbl; void* f[3]; };
struct FuncBase {
    ~FuncBase();

    char pad[0x18];
    FuncImpl* impl;
};

struct FuncClass : FuncBase {
    __forceinline FuncClass(Lambda&& func);
};

// src: PC_PDB_2019 0x1425b7b30
FuncClass::FuncClass(Lambda&& func)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* impl = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x28, 0, false);
    if (!impl)
        std::_Xbad_alloc();
    impl->vtbl = &DAT_143046088;
    impl->f[0] = func.f[0];
    impl->f[1] = func.f[1];
    impl->f[2] = func.f[2];
    this->impl = impl;
}

FuncClass* std_function_ctor(FuncClass* self, Lambda&& func)
{
    self->FuncClass::FuncClass(static_cast<Lambda&&>(func));
    return self;
}
}   // namespace f4m_1425b7b30

// @f4 0x1425b7c60
// bnet::ExternalAuthInfo::ExternalAuthInfo<bnet::_impl::FixedString<1024,1,1,bnet::_impl::StdAllocator<char> > >   externalauthinfo.h:62
namespace f4m_1425b7c70 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
};

extern void* DAT_143045aa8[];
void detail_FixedString_ctor(void*, unsigned __int64);

Object* bnet_ExternalAuthInfo_ctor(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	apThis->u8 = (unsigned int)auiArg1;
	apThis->pVtable = DAT_143045aa8;
	detail_FixedString_ctor(&apThis->k10, auiArg2);
	return apThis;
}
}   // namespace f4m_1425b7c70

// @f4 0x1425b80a0
// ArrayPartitionRecursive<BSPlatform::BSLegalDocument,<lambda_f173870a70a33556dd99c279139baacb>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_1425b80b0 {
namespace BSTArrayInternal
{
    // Swaps two elements of auiSize bytes through the caller's scratch buffer.
    void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t auiSize);
}

// The string storage policy (empty: the string's fields hold the buffer).  src: PC_PDB_2019 BSStringT<char,-1,DynamicMemoryManagementPol>
template <class CharT, int MaxLen>
struct DynamicMemoryManagementPol
{
};

// The engine's counted string.  src: PC_PDB_2019 BSStringT<char,-1,DynamicMemoryManagementPol>
template <class CharT, int MaxLen, template <class, int> class Policy>
class BSStringT : public Policy<CharT, MaxLen>
{
public:
    CharT* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

namespace BSPlatform
{
    // One legal document shown at sign-in.  src: PC_PDB_2019 BSPlatform::BSLegalDocument
    class BSLegalDocument
    {
    public:
        enum DocumentType
        {
        };

        int iDocumentId;
        DocumentType eType;
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalName;
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalType;
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalURL;
        std::unique_ptr<char[]> upBody;
    };
}

// The sort's ordering of legal documents by type: negative, zero or positive.
// src: reasoned (stands in for the account manager's sort lambda; the code compares eType only)
struct LegalDocumentTypeOrder
{
    int operator()(const BSPlatform::BSLegalDocument& arA, const BSPlatform::BSLegalDocument& arB) const
    {
        if (arA.eType < arB.eType)
            return -1;
        return arA.eType > arB.eType;
    }
};

// Quicksort partition step: the low element is the pivot; elements that order after it move above the
// split point, and the pivot is swapped to its final index, which is returned.
// src: PC_PDB_2019 0x1425b80b0
unsigned int ArrayPartitionRecursive(BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>& arArray,
                                     const LegalDocumentTypeOrder& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    char acTemp[sizeof(BSPlatform::BSLegalDocument)];
    const BSPlatform::BSLegalDocument& kPivot = static_cast<BSPlatform::BSLegalDocument*>(arArray.data)[aiLowIndex];
    unsigned int uiLow = aiLowIndex;
    unsigned int uiHigh = aiHighIndex;
    size_t uiStart = aiLowIndex;  // Q14: 64-bit scan start keeps the game's register for it
    while (uiLow < uiHigh)
    {
        // Q14: one element pointer per scan (re-read after each swap) gives the game's block layout
        const BSPlatform::BSLegalDocument* pHigh = static_cast<const BSPlatform::BSLegalDocument*>(arArray.data);
        while (uiLow < uiHigh && arFunctor(pHigh[uiHigh], kPivot) > 0)
            --uiHigh;
        const BSPlatform::BSLegalDocument* pDocuments = static_cast<const BSPlatform::BSLegalDocument*>(arArray.data);
        for (size_t uiScan = uiStart; uiLow < uiHigh && arFunctor(pDocuments[uiScan], kPivot) <= 0; ++uiScan)
            ++uiLow;
        if (uiLow < uiHigh)
        {
            uiStart = uiLow;  // Q14: set before the swap, as the game does
            BSTArrayInternal::SwapElements(&static_cast<BSPlatform::BSLegalDocument*>(arArray.data)[uiLow],
                                           &static_cast<BSPlatform::BSLegalDocument*>(arArray.data)[uiHigh],
                                           acTemp, sizeof(BSPlatform::BSLegalDocument));
        }
    }
    BSTArrayInternal::SwapElements(&static_cast<BSPlatform::BSLegalDocument*>(arArray.data)[aiLowIndex],
                                   &static_cast<BSPlatform::BSLegalDocument*>(arArray.data)[uiHigh],
                                   acTemp, sizeof(BSPlatform::BSLegalDocument));
    return uiHigh;
}
}   // namespace f4m_1425b80b0

// @f4 0x1425b81b0
// ArrayQuickSortRecursive<BSPlatform::BSLegalDocument,<lambda_f173870a70a33556dd99c279139baacb>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_1425b81c0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_f(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_f(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1425b81c0

// @f4 0x1425b9460
// bnet::_impl::Memory::New<bnet::SteamExternalAuthInfo,bnet::SteamExternalAuthInfo const &>   memory.h:571
namespace f4m_1425b9470 {
// src: PC_PDB_2019 0x1425b9470
extern void* (*impl_Memory_s_allocator)(size_t size);

namespace bnet {

struct ExternalAuthInfo {
    virtual ~ExternalAuthInfo();
protected:
    ExternalAuthInfo(const ExternalAuthInfo& other);
    uint8_t data[0x428];
};

struct SteamExternalAuthInfo : ExternalAuthInfo {
    SteamExternalAuthInfo(const SteamExternalAuthInfo& other) : ExternalAuthInfo(other) {}
    virtual ~SteamExternalAuthInfo();
    static void* operator new(size_t, void* where) throw() { return where; }
    static void operator delete(void*) {}
    static void operator delete(void*, void*) {}
};

namespace _impl {
struct Memory {
    template <class T, class A> static T* New(A arg1);
};

template <>
SteamExternalAuthInfo* Memory::New<SteamExternalAuthInfo, const SteamExternalAuthInfo&>(const SteamExternalAuthInfo& arg1)
{
    SteamExternalAuthInfo* ptr = new (impl_Memory_s_allocator(0x430)) SteamExternalAuthInfo(arg1);
    return ptr;
}
}
}
}   // namespace f4m_1425b9470

// @f4 0x1425b9bc0
// QuickSort<BSPlatform::BSLegalDocument,<lambda_f173870a70a33556dd99c279139baacb>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_1425b9bd0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_f(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1425b9bd0

// @f4 0x1425b9e80
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_fb41d256e3f31cb3f14a0df8a346ce0c>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const   xmemory0:22
namespace f4m_1425b9e90 {
// std_Allocate: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425b9e90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425b9e90(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425b9e90* std_Allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425b9e90) < a_count ||
               (block = HeapAllocate_1425b9e90(a_count * sizeof(Item_1425b9e90))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425b9e90*>(block);
}
}   // namespace f4m_1425b9e90

// @f4 0x1425ba0c0
// std::_Callable_obj<<lambda_fb41d256e3f31cb3f14a0df8a346ce0c>,0>::_ApplyX<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *>   xrefwrap:431
namespace f4m_1425ba0d0 {
// Completion callback (captured state: where to store the status, and two destinations): records the status and,
// on success (0), copies the two returned values with BSStringT_Set. Real names unknown.

struct Value1425ba0d0;
void BSStringT_Set(Value1425ba0d0* destination, const char* source, size_t length);

struct Callback1425ba0d0
{
    void operator()(const int& status, void* unused, const char* const& first, const char* const& second) const;

    int* result;                  // 00
    Value1425ba0d0* firstOut;     // 08
    Value1425ba0d0* secondOut;    // 10
};

void Callback1425ba0d0::operator()(const int& status, void* unused, const char* const& first,
                                   const char* const& second) const
{
    const char* firstValue = first;
    int code = status;
    const char* secondValue = second;
    *result = code;
    if (code == 0) {
        BSStringT_Set(firstOut, firstValue, 0);
        BSStringT_Set(secondOut, secondValue, 0);
    }
}
}   // namespace f4m_1425ba0d0

// @f4 0x1425ba130
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl   functional:516
namespace f4m_1425ba140 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_143046088;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct Closure
{
    void* first;
    void* second;
    void* third;
};

struct Implementation
{
    const void* vtable;
    Closure closure;
    char allocator;
};

struct Callback
{
    void* space[3];
    Implementation* implementation;
};

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

// Stores a heap copy of a three-pointer closure in a callback wrapper.
void std_Func_class_Do_alloc(Callback* callback, Closure& closure)
{
    Implementation* object = std::allocator<Implementation>().allocate(1);
    object->vtable = &DAT_143046088;
    object->closure = closure;
    callback->implementation = object;
}
}   // namespace f4m_1425ba140

// @f4 0x1425ba4d0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset<<lambda_fb41d256e3   functional:516
namespace f4m_1425ba4e0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_143046088;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct Closure
{
    void* first;
    void* second;
    void* third;
};

struct Implementation
{
    const void* vtable;
    Closure closure;
    char allocator;
};

struct Callback
{
    void* space[3];
    Implementation* implementation;
};

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

// Stores a heap copy of a three-pointer closure in a callback wrapper.
void std_Func_class_Reset(Callback* callback, Closure& closure)
{
    Implementation* object = std::allocator<Implementation>().allocate(1);
    object->vtable = &DAT_143046088;
    object->closure = closure;
    callback->implementation = object;
}
}   // namespace f4m_1425ba4e0

// @f4 0x1425ba710
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_fb41   functional:516
namespace f4m_1425ba720 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_143046088;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct Closure
{
    void* first;
    void* second;
    void* third;
};

struct Implementation
{
    const void* vtable;
    Closure closure;
    char allocator;
};

struct Callback
{
    void* space[3];
    Implementation* implementation;
};

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

// Stores a heap copy of a three-pointer closure in a callback wrapper.
void std_Func_class_Reset_alloc(Callback* callback, Closure& closure)
{
    Implementation* object = std::allocator<Implementation>().allocate(1);
    object->vtable = &DAT_143046088;
    object->closure = closure;
    callback->implementation = object;
}
}   // namespace f4m_1425ba720

// @f4 0x1425bb2d0
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> const &)> >::BSAsyncRequest<std::function<v   bsasyncrequest.h:167
namespace f4m_1425bb2e0 {
// src: PC_PDB_2019 0x1425bb2e0

extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

template <class T, class Alloc = BSTArrayHeapAllocator> class BSTArray {};
class DynamicMemoryManagementPol {};
template <class CharT, int N, class Pol> class BSStringT {};

struct Member08_1425bb2e0;
void bnet_AsyncOperationProxy_ctor(Member08_1425bb2e0* self);
struct Member08_1425bb2e0 {
    uint8_t unk00[0x20];
    Member08_1425bb2e0() { bnet_AsyncOperationProxy_ctor(this); }
    ~Member08_1425bb2e0();
};

namespace BSPlatform {
enum BNetResult { kOk = 0 };
class BSEntitlement;
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    Member08_1425bb2e0 m08;
    int64_t timestamp;
    BSFixedString name;
    uint32_t state;
    uint32_t unk3c;

    __forceinline BSAsyncRequestBase() : m08(), timestamp(0), name(), state(0) {
        timestamp = _Xtime_get_ticks() / 10000;
    }
};
}

namespace std {
struct _Nil {};
template <class Ret, class A1 = _Nil, class A2 = _Nil, class A3 = _Nil, class A4 = _Nil, class A5 = _Nil, class A6 = _Nil, class A7 = _Nil, class A8 = _Nil, class A9 = _Nil, class A10 = _Nil, class A11 = _Nil, class A12 = _Nil>
class _Func_class {
public:
    uint8_t storage[0x28];
    ~_Func_class();
protected:
    void _Resetm(_Func_class&& other);
};
template <class Sig> class function;
template <class Ret, class A1, class A2, class A3>
class function<Ret(A1, A2, A3)> : public _Func_class<Ret, A1, A2, A3> {
public:
    __forceinline function(function&& other) { this->_Resetm(static_cast<function&&>(other)); }
};
}

namespace BSPlatform {
template <class Fn>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    Fn callback;
    BSAsyncRequest(int, Fn&& cb);
};
}

template <>
BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>&)> >::BSAsyncRequest(
    int, std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>&)>&& cb)
    : BSAsyncRequestBase()
    , callback(static_cast<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>&)>&&>(cb))
{
}
}   // namespace f4m_1425bb2e0

// @f4 0x1425bb370
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &)> >::BSAsyncRequest<std::function   bsasyncrequest.h:167
namespace f4m_1425bb380 {
// src: PC_PDB_2019 0x1425bb380

extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

template <class T, class Alloc = BSTArrayHeapAllocator> class BSTArray {};
class DynamicMemoryManagementPol {};
template <class CharT, int N, class Pol> class BSStringT {};

struct Member08_1425bb380;
void bnet_AsyncOperationProxy_ctor(Member08_1425bb380* self);
struct Member08_1425bb380 {
    uint8_t unk00[0x20];
    Member08_1425bb380() { bnet_AsyncOperationProxy_ctor(this); }
    ~Member08_1425bb380();
};

namespace BSPlatform {
enum BNetResult { kOk = 0 };
class BSLegalDocument;
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    Member08_1425bb380 m08;
    int64_t timestamp;
    BSFixedString name;
    uint32_t state;
    uint32_t unk3c;

    __forceinline BSAsyncRequestBase() : m08(), timestamp(0), name(), state(0) {
        timestamp = _Xtime_get_ticks() / 10000;
    }
};
}

namespace std {
struct _Nil {};
template <class Ret, class A1 = _Nil, class A2 = _Nil, class A3 = _Nil, class A4 = _Nil, class A5 = _Nil, class A6 = _Nil, class A7 = _Nil, class A8 = _Nil, class A9 = _Nil, class A10 = _Nil, class A11 = _Nil, class A12 = _Nil>
class _Func_class {
public:
    uint8_t storage[0x28];
    ~_Func_class();
protected:
    void _Resetm(_Func_class&& other);
};
template <class Sig> class function;
template <class Ret, class A1, class A2, class A3>
class function<Ret(A1, A2, A3)> : public _Func_class<Ret, A1, A2, A3> {
public:
    __forceinline function(function&& other) { this->_Resetm(static_cast<function&&>(other)); }
};
}

namespace BSPlatform {
template <class Fn>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    Fn callback;
    BSAsyncRequest(int, Fn&& cb);
};
}

template <>
BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>&)> >::BSAsyncRequest(
    int, std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>&)>&& cb)
    : BSAsyncRequestBase()
    , callback(static_cast<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>&)>&&>(cb))
{
}
}   // namespace f4m_1425bb380

// @f4 0x1425bc1d0
// bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> >::FixedString<32,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:48
namespace f4m_1425bc1e0 {
// src: PC_PDB_2019 0x1425bc1e0

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}  // namespace std

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer : std::_Container_base0
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { _Orphan_all(); last = first; }

    char* first;
    char* last;
    char* end;
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

template <int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const char* text) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(text);
    }
    void Append(const char* text);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<32, 1, 1, StdAllocator<char>>::FixedString(const char*);
}  // namespace _impl
}  // namespace bnet

}   // namespace f4m_1425bc1e0

// @f4 0x1425bc250
// bnet::_impl::FixedString<1024,1,1,bnet::_impl::StdAllocator<char> >::FixedString<1024,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:57
namespace f4m_1425bc260 {

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}

// The growing part of the string; it frees itself when the rest of the constructor fails.
struct StringBuffer : std::_Container_base0
{
    StringBuffer() : first(0), last(0), end(0) {}
    ~StringBuffer();

    char* first;
    char* last;
    char* end;
};

struct FixedString
{
    StringBuffer buffer;
    unsigned __int64 length;
    char fixed[1];

    FixedString* impl_FixedString_ctor_2(const FixedString& other);
    __forceinline FixedString(const FixedString& other);
    void detail_FixedString_Append(const char* text, unsigned __int64 length);
};

FixedString::FixedString(const FixedString& other) : length(0)
{
    fixed[0] = 0;
    buffer._Orphan_all();
    buffer.last = buffer.first;
    const unsigned __int64 count = other.length;
    _ReadWriteBarrier();
    const char* text = other.buffer.first;
    if (other.buffer.end == other.buffer.first)
        text = other.fixed;
    detail_FixedString_Append(text, count);
}

// src: PC_PDB_2019 0x1425bc260
FixedString* FixedString::impl_FixedString_ctor_2(const FixedString& other)
{
    this->FixedString::FixedString(other);
    return this;
}

}   // namespace f4m_1425bc260

// @f4 0x1425bc2c0
// bnet::_impl::FixedString<1024,1,1,bnet::_impl::StdAllocator<char> >::FixedString<1024,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:48
namespace f4m_1425bc2d0 {
namespace std
{
    // Iterator-debugging base of the standard containers, imported from the C++ runtime.
    struct __declspec(dllimport) _Container_base0
    {
        void _Orphan_all();
    };
}

namespace bnet
{
    namespace _impl
    {
        template <class T>
        class StdAllocator
        {
        };

        // Heap storage of a fixed string: the layout of std::vector<T, StdAllocator<T> >.
        template <class T, class Alloc>
        class HeapVector : public std::_Container_base0
        {
        public:
            HeapVector() : first(0), last(0), end(0) {}
            ~HeapVector();

            void clear()
            {
                _Orphan_all();
                last = first;
            }

            T* first;   // 0x00
            T* last;    // 0x08
            T* end;     // 0x10
        };

        namespace _detail
        {
            // Text kept in a fixed inline buffer, spilling into a heap vector when it outgrows it.
            template <class C, int N, int A, int B, class Alloc>
            class FixedString
            {
            public:
                FixedString(const C* ptr) : m_length(0)
                {
                    m_buffer[0] = 0;
                    m_heap.clear();
                    Append(ptr);
                }

            private:
                void Append(const C* ptr);

                HeapVector<C, Alloc> m_heap;    // 0x00
                size_t m_length;                // 0x18
                C m_buffer[N];                  // 0x20
            };
        }

        template <int N, int A, int B, class Alloc>
        class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
        {
        public:
            FixedString(const char* ptr);
        };

        // Builds the string from a C string.
        // src: PC_PDB_2019 0x1425bc2d0
        template <>
        FixedString<1024, 1, 1, StdAllocator<char> >::FixedString(const char* ptr)
            : _detail::FixedString<char, 1024, 1, 1, StdAllocator<char> >(ptr)
        {
        }
    }
}
}   // namespace f4m_1425bc2d0

// @f4 0x1425bc320
// bnet::_impl::FixedString<96,1,1,bnet::_impl::StdAllocator<char> >::FixedString<96,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:48
namespace f4m_1425bc330 {
// src: PC_PDB_2019 0x1425bc330

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}  // namespace std

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer : std::_Container_base0
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { _Orphan_all(); last = first; }

    char* first;
    char* last;
    char* end;
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

template <int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const char* text) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(text);
    }
    void Append(const char* text);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<96, 1, 1, StdAllocator<char>>::FixedString(const char*);
}  // namespace _impl
}  // namespace bnet

}   // namespace f4m_1425bc330

// @f4 0x1425bc380
// bnet::_impl::_detail::FixedString<char,32,1,1,bnet::_impl::StdAllocator<char> >::FixedString<char,32,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:77
namespace f4m_1425bc390 {
// src: PC_PDB_2019 0x1425bc390

namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

extern void detail_FixedString_Append_2(void *self, const char *s);

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString(const C *ptr);

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString(const C *ptr)
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
	detail_FixedString_Append_2(this, ptr);
}

template FixedString<char, 32, 1, 1, StdAllocator<char> >::FixedString(const char *);

}
}
}
}   // namespace f4m_1425bc390

// @f4 0x1425bc3e0
// bnet::_impl::_detail::FixedString<char,1024,1,1,bnet::_impl::StdAllocator<char> >::FixedString<char,1024,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:98
namespace f4m_1425bc3f0 {
// The msvcp110 container base, as the Bethesda.net library sees it: its _Orphan_all is called through the DLL import
// (the <xutility> one is an empty inline), so the reduced std::vector below stands in for <vector>.
namespace std
{
    struct _Container_base0
    {
        __declspec(dllimport) void _Orphan_all();
    };

    // src: STL <vector> (VS2012), reduced to what this function uses
    template <class T, class Alloc>
    class vector : public _Container_base0
    {
    public:
        vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
        ~vector();
        vector& operator=(vector&& right);

        unsigned __int64 capacity() const { return _Myend - _Myfirst; }
        void clear()
        {
            this->_Orphan_all();
            _Mylast = _Myfirst;
        }

        T* _Myfirst;
        T* _Mylast;
        T* _Myend;
    };

    template <class T>
    T&& move(T& value) { return static_cast<T&&>(value); }
}

// src: PC_PDB_2019 0x1425bc3f0
// bnet::_impl::_detail::FixedString<char,1024,1,1,StdAllocator<char> > move constructor. A string longer than the
// inline buffer lives in the vector and is moved over; a short one is appended from the inline buffer. The source is
// left empty.

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    public:
        typedef T value_type;
        typedef T* pointer;
        typedef const T* const_pointer;
        typedef T& reference;
        typedef const T& const_reference;
        typedef size_t size_type;
        typedef ptrdiff_t difference_type;

        template <class U>
        struct rebind
        {
            typedef StdAllocator<U> other;
        };

        StdAllocator() {}
        template <class U>
        StdAllocator(const StdAllocator<U>&) {}

        T* allocate(size_t count);
        void deallocate(T* p, size_t count);
    };

    template <class T, class U>
    bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
    template <class T, class U>
    bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

namespace _detail
{
    // src: PC_PDB_2019 (bnet::_impl::_detail::FixedString<CharT, N, ?, ?, Alloc>, reduced)
    template <class CharT, int N, int A, int B, class Alloc>
    class FixedString
    {
    public:
        FixedString(FixedString&& other);

    private:
        void Append(const CharT* str, unsigned __int64 count);

        std::vector<CharT, Alloc> m_dynamicBuffer;   // 00 used once the text no longer fits the inline buffer
        unsigned __int64 m_length;                  // 18
        CharT m_buffer[N];                          // 20
    };

    template <>
    FixedString<char, 1024, 1, 1, StdAllocator<char> >::FixedString(FixedString&& other)
        : m_length(0)
    {
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
        if (other.m_dynamicBuffer.capacity() != 0)
        {
            m_dynamicBuffer = std::move(other.m_dynamicBuffer);
            m_length = other.m_length;
        }
        else
        {
            Append(other.m_buffer, other.m_length);
        }
        other.m_length = 0;
        other.m_buffer[0] = 0;
        other.m_dynamicBuffer.clear();
    }
}
}
}
}   // namespace f4m_1425bc3f0

// @f4 0x1425bc480
// bnet::_impl::_detail::FixedString<char,1024,1,1,bnet::_impl::StdAllocator<char> >::FixedString<char,1024,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:92
namespace f4m_1425bc490 {

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}  // namespace std

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer : std::_Container_base0
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { _Orphan_all(); last = first; }

    char* first;
    char* last;
    char* end;
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const FixedString& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(other.c_str(), other.length());
    }
    size_t capacity() const { return m_data.end - m_data.first; }
    const char* c_str() const { return capacity() ? &m_data.first[0] : m_buffer; }
    uint64_t length() const { return m_length; }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<char, 1024, 1, 1, StdAllocator<char>>::FixedString(const FixedString<char, 1024, 1, 1, StdAllocator<char>>&);
}  // namespace _detail
}  // namespace _impl
}  // namespace bnet

}   // namespace f4m_1425bc490

// @f4 0x1425bc4f0
// bnet::_impl::_detail::FixedString<char,1024,1,1,bnet::_impl::StdAllocator<char> >::FixedString<char,1024,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:77
namespace f4m_1425bc500 {
// src: PC_PDB_2019 0x1425bc500

namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

extern void detail_FixedString_Append_3(void *self, const char *s);

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString(const C *ptr);

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString(const C *ptr)
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
	detail_FixedString_Append_3(this, ptr);
}

template FixedString<char, 1024, 1, 1, StdAllocator<char> >::FixedString(const char *);

}
}
}
}   // namespace f4m_1425bc500

// @f4 0x1425bc550
// bnet::_impl::_detail::FixedString<char,96,1,1,bnet::_impl::StdAllocator<char> >::FixedString<char,96,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:77
namespace f4m_1425bc560 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}
template <class T, class A>
class VectorStandIn : public std::_Container_base0 {
public:
    VectorStandIn() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    ~VectorStandIn();
    void clear() {
        this->_Orphan_all();
        _Mylast = _Myfirst;
    }
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
};
namespace bnet { namespace _impl {
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };
    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}
    pointer allocate(size_type n);
    void deallocate(pointer p, size_type n);
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    void construct(pointer p, const T& v) { ::new (static_cast<void*>(p)) T(v); }
    void destroy(pointer p) { p->~T(); }
};
template <class T, class U> bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U> bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

namespace _detail {
template <class C, size_t N, int A, int B, class Alloc>
class FixedString {
public:
    FixedString(const C* other);
private:
    void Append(const C* other);
    VectorStandIn<C, Alloc> m_dynamicBuffer;   // 00 std::vector<C, Alloc>
    size_t m_length;                         // 18
    C m_buffer[N];                           // 20
};
}
}}

typedef bnet::_impl::_detail::FixedString<char, 96, 1, 1, bnet::_impl::StdAllocator<char> > FixedString96;

// src: PC_PDB_2019 0x1425bc560
template <>
FixedString96::FixedString(const char* other) : m_length(0) {
    m_buffer[0] = 0;
    m_dynamicBuffer.clear();
    Append(other);
}
}   // namespace f4m_1425bc560

// @f4 0x1425bce30
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_fb41d256e3f31cb3f14a0df8a346ce0c>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const   xmemory0:569
namespace f4m_1425f4630 {
// Returns its argument unchanged.
void* std_allocator_ctor_7(void* object)
{
    return object;
}
}   // namespace f4m_1425f4630

// @f4 0x1425bce40
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_fb41d256e3f31cb3f14a0df8a346ce0c>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const   xmemory0:565
namespace f4m_1425f4640 {
void* std_allocator_ctor_8(void* value)
{
    return value;
}
}   // namespace f4m_1425f4640

// @f4 0x1425bd2e0
// bnet::AccountQuickCreationInfo::AccountQuickCreationInfo   accountquickcreationinfo.h:103
namespace f4m_1425bd2f0 {
// The msvcp110 container base, as the Bethesda.net library sees it: its _Orphan_all is called through the DLL import
// (the <xutility> one is an empty inline), so the reduced std::vector below stands in for <vector>.
namespace std
{
    struct _Container_base0
    {
        __declspec(dllimport) void _Orphan_all();
    };

    // src: STL <vector> (VS2012), reduced to what this function uses
    template <class T, class Alloc>
    class vector : public _Container_base0
    {
    public:
        vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
        ~vector();
        void clear()
        {
            this->_Orphan_all();
            _Mylast = _Myfirst;
        }

        T* _Myfirst;
        T* _Mylast;
        T* _Myend;
    };
}

// src: PC_PDB_2019 0x1425bd2f0
// bnet::AccountQuickCreationInfo::AccountQuickCreationInfo (BSPlatform/BSBNetAccountManager.cpp)

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    public:
        typedef T value_type;
        typedef T* pointer;
        typedef const T* const_pointer;
        typedef T& reference;
        typedef const T& const_reference;
        typedef size_t size_type;
        typedef ptrdiff_t difference_type;

        template <class U>
        struct rebind
        {
            typedef StdAllocator<U> other;
        };

        StdAllocator() {}
        template <class U>
        StdAllocator(const StdAllocator<U>&) {}

        T* allocate(size_t count);
        void deallocate(T* p, size_t count);
    };

    template <class T, class U>
    bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
    template <class T, class U>
    bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

namespace _detail
{
    // src: PC_PDB_2019 (bnet::_impl::_detail::FixedString<CharT, N, ?, ?, Alloc>, reduced)
    template <class CharT, int N, int A, int B, class Alloc>
    class FixedString
    {
    public:
        FixedString() : m_length(0)
        {
            m_buffer[0] = 0;
            m_dynamicBuffer.clear();
        }

        FixedString(const CharT* str) : m_length(0)
        {
            m_buffer[0] = 0;
            m_dynamicBuffer.clear();
            Append(str);
        }

    private:
        void Append(const CharT* str);

        std::vector<CharT, Alloc> m_dynamicBuffer;   // 00 used once the text no longer fits the inline buffer
        unsigned __int64 m_length;                  // 18
        CharT m_buffer[N];                          // 20
    };

    // src: PC_PDB_2019 (bnet::_impl::_detail::FixedVector<T, N, ?, Alloc>, reduced)
    template <class T, int N, int A, class Alloc>
    class FixedVector
    {
    public:
        FixedVector() : m_size(0) {}

        std::vector<T, Alloc> m_dynamicBuffer;      // 00
        unsigned __int64 m_size;                    // 18
        T m_buffer[N];                              // 20
    };
}

    // src: PC_PDB_2019 (bnet::_impl::FixedString<N, ?, ?, Alloc>)
    template <int N, int A, int B, class Alloc>
    class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
    {
    public:
        FixedString() {}
        FixedString(const char* str) : _detail::FixedString<char, N, A, B, Alloc>(str) {}
    };

    // src: PC_PDB_2019 (bnet::_impl::FixedVector<T, N, ?, Alloc>)
    template <class T, int N, int A, class Alloc>
    class FixedVector : public _detail::FixedVector<T, N, A, Alloc>
    {
    };
}

    // src: PC_PDB_2019 (bnet::Country)
    enum Country
    {
    };

    // src: PC_PDB_2019 (bnet::Language)
    enum Language
    {
    };

    // src: PC_PDB_2019 (bnet::AccountQuickCreationInfo)
    class AccountQuickCreationInfo
    {
    public:
        AccountQuickCreationInfo(const char* email, Country country, Language language, bool newsOfferOptIn,
                                 bool coppaCompliant);

        _impl::FixedString<96, 1, 1, _impl::StdAllocator<char> > m_email;                // 000
        Country m_country;                                                              // 080
        Language m_language;                                                            // 084
        bool m_newsOfferOptIn;                                                          // 088
        bool m_coppaCompliant;                                                          // 089
        _impl::FixedString<64, 1, 1, _impl::StdAllocator<char> > m_username;             // 090
        _impl::FixedVector<int, 16, 1, _impl::StdAllocator<int> > m_legalDocuments;      // 0f0
        bool m_emailVerificationRequired;                                               // 150
    };

    AccountQuickCreationInfo::AccountQuickCreationInfo(const char* email, Country country, Language language,
                                                       bool newsOfferOptIn, bool coppaCompliant) :
        m_email(email),
        m_country(country),
        m_language(language),
        m_newsOfferOptIn(newsOfferOptIn),
        m_coppaCompliant(coppaCompliant),
        m_emailVerificationRequired(false)
    {
    }
}
}   // namespace f4m_1425bd2f0

// @f4 0x1425bd470
// bnet::Legal::DocumentFormat::DocumentFormat   legalformat.h:23
namespace f4m_1425bd480 {
namespace std
{
struct __declspec(dllimport) _Container_base0
{
    void _Orphan_all();
};

template <class T, class Alloc>
class vector : public _Container_base0
{
public:
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;

    vector()
        : _Myfirst(0)
        , _Mylast(0)
        , _Myend(0)
    {
    }

    ~vector();

    void clear()
    {
        this->_Orphan_all();
        this->_Mylast = this->_Myfirst;
    }
};
} // namespace std

namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
};

namespace _detail
{
template <class CharT, size_t InlineCap, int A, int B, class Alloc>
class FixedString
{
public:
    std::vector<CharT, Alloc> m_heap;
    size_t m_len;
    CharT m_buf[InlineCap];

    FixedString(const CharT* str)
        : m_heap()
        , m_len(0)
    {
        m_buf[0] = 0;
        m_heap.clear();
        Append(str);
    }

private:
    void Append(const CharT* str);
};
} // namespace _detail

template <size_t InlineCap, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, InlineCap, A, B, Alloc>
{
public:
    FixedString(const char* str)
        : _detail::FixedString<char, InlineCap, A, B, Alloc>(str)
    {
    }
};
} // namespace _impl

namespace Legal
{
class DocumentFormat
{
public:
    DocumentFormat(char const* customFormat);

private:
    _impl::FixedString<32, 1, 1, _impl::StdAllocator<char> > m_format;
};
} // namespace Legal
} // namespace bnet

// src: PC_PDB_2019 0x1425bd480
bnet::Legal::DocumentFormat::DocumentFormat(char const* customFormat)
    : m_format(customFormat)
{
}
}   // namespace f4m_1425bd480

// @f4 0x1425bd4d0
// bnet::ExternalAuthInfo::ExternalAuthInfo   externalauthinfo.h:71
namespace f4m_1425bd4e0 {
namespace std
{
// src: runtime import for the release container base.
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet
{
enum AuthScheme : int; // src: PC_PDB_2019 0x1425bd4e0

namespace _impl
{
template <class CharT>
class StdAllocator; // src: PC_PDB_2019 0x1425bfa10

namespace _detail
{
// src: reasoned from the heap buffer's begin, end, and capacity pointers.
template <class CharT>
class FixedStringStorage : private std::_Container_base0
{
public:
    FixedStringStorage() : m_begin(0), m_end(0), m_capacityEnd(0) {}
    ~FixedStringStorage();

    void Clear()
    {
        _Orphan_all();
        m_end = m_begin;
    }

    const CharT* Data() const
    {
        return m_begin;
    }

    bool HasCapacity() const
    {
        return m_capacityEnd != m_begin;
    }

private:
    CharT* m_begin;
    CharT* m_end;
    CharT* m_capacityEnd;
};

// src: PC_PDB_2019 0x1425bc490
template <class CharT, size_t Capacity, bool AllowOverflow, bool NullTerminated, class Allocator>
class FixedString
{
public:
    FixedString(const FixedString& other) : m_size(0)
    {
        m_buffer[0] = CharT();
        m_dynamic.Clear();
        Append(other.Data(), other.Size());
    }

private:
    const CharT* Data() const
    {
        return m_dynamic.HasCapacity() ? m_dynamic.Data() : m_buffer;
    }

    size_t Size() const
    {
        return m_size;
    }

    void Append(const CharT* text, size_t size); // src: PC_PDB_2019 0x1425bfa10

    // src: reasoned from the heap storage, length, and inline character buffer.
    FixedStringStorage<CharT> m_dynamic;
    size_t m_size;
    CharT m_buffer[Capacity];
};
}

// src: PC_PDB_2019 0x1425c1430
template <size_t Capacity, bool AllowOverflow, bool NullTerminated, class Allocator>
class FixedString : public _detail::FixedString<char, Capacity, AllowOverflow, NullTerminated, Allocator>
{
};
}

// src: PC_PDB_2019 0x1425bd4e0
struct ExternalAuthInfo
{
    virtual ~ExternalAuthInfo();

protected:
    ExternalAuthInfo(const ExternalAuthInfo& other);

private:
    AuthScheme m_scheme;
    _impl::FixedString<1024, true, true, _impl::StdAllocator<char> > m_payload;
};

// src: PC_PDB_2019 0x1425bd4e0
ExternalAuthInfo::ExternalAuthInfo(const ExternalAuthInfo& other)
    : m_scheme(other.m_scheme), m_payload(other.m_payload)
{
}
}
}   // namespace f4m_1425bd4e0

// @f4 0x1425bd560
// bnet::SteamExternalAuthInfo::SteamExternalAuthInfo
namespace f4m_1425bd570 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void bnet_ExternalAuthInfo_ctor_2(ConstructedObject* object);

extern const char DAT_143045ac0;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* bnet_SteamExternalAuthInfo_ctor(ConstructedObject* object)
{
    bnet_ExternalAuthInfo_ctor_2(object);
    object->vtable = &DAT_143045ac0;
    return object;
}
}   // namespace f4m_1425bd570

// @f4 0x1425bd590
// bnet::SteamExternalAuthInfo::SteamExternalAuthInfo   externalauthinfo.h:209
namespace f4m_1425bd5a0 {
extern unsigned char g_142c176f8[]; extern unsigned char g_1465a34c0[];
extern unsigned char g_143045aa8[]; extern unsigned char g_143045ac0[];
typedef void (*Fn)(void*);
struct Tmp {
    __int64 data, size, capacity;
    char rest[1032];
    ~Tmp() { if (data) { (*(Fn*)g_142c176f8)(this); (*(Fn*)g_1465a34c0)((void*)data); } data = 0; size = 0; capacity = 0; }
};
Tmp bnet_SteamExternalAuthInfo_SetPayload();
void detail_FixedString_ctor(__int64, const Tmp&);
inline void base_init(__int64 a0, const Tmp& t)
{
    *(__int64*)a0 = (__int64)g_143045aa8;
    *(int*)(a0 + 8) = 2;
    detail_FixedString_ctor(a0 + 16, t);
}
__int64 bnet_SteamExternalAuthInfo_ctor_2(__int64 a0)
{
    base_init(a0, bnet_SteamExternalAuthInfo_SetPayload());
    *(__int64*)a0 = (__int64)g_143045ac0;
    return a0;
}
}   // namespace f4m_1425bd5a0

// @f4 0x1425bd610
// bnet::AccountAuthenticationStatus::System::System   accountauthenticationstatus.h:119
namespace f4m_1425bd620 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};

template <class T, class Alloc>
class vector {
public:
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    ~vector();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
    typedef T value_type;
};

template <size_t N, int A, int B, class Allocator = StdAllocator<char> >
class FixedString {
public:
    std::vector<char, Allocator> m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[N];

    ~FixedString();
    FixedString() {
        m_length = 0;
        m_buffer[0] = 0;
        ((std::_Container_base0*)&m_dynamicBuffer)->_Orphan_all();
        m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;
    }
};

} // namespace _impl

namespace AccountAuthenticationStatus {

class System {
public:
    int m_systemStatus;
    unsigned __int64 m_error;
    int m_httpStatus;
    int m_httpCode;
    _impl::FixedString<256, 1, 1, _impl::StdAllocator<char> > m_serverMessage;
    _impl::FixedString<256, 1, 1, _impl::StdAllocator<char> > m_additionalInformation;

    System();
};

} // namespace AccountAuthenticationStatus
} // namespace bnet

bnet::AccountAuthenticationStatus::System::System() // src: PC_PDB_2019 0x1425bd620
    : m_systemStatus(2), m_error(0), m_httpStatus(-1), m_httpCode(-1)
{
}
}   // namespace f4m_1425bd620

// @f4 0x1425bd6c0
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> const &)> >::~BSAsyncRequest<std::function<
namespace f4m_1425bd6d0 {
// src: placeholder name BSPlatform_BSAsyncRequest_dtor (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425bd6d0)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void impl_Observer_Release(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { impl_Observer_Release(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase() {}
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void BSPlatform_BSAsyncRequest_dtor(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace f4m_1425bd6d0

// @f4 0x1425bd740
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &)> >::~BSAsyncRequest<std::functio
namespace f4m_1425bd750 {
// src: placeholder name BSPlatform_BSAsyncRequest_dtor_2 (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425bd750)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void impl_Observer_Release(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { impl_Observer_Release(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase() {}
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void BSPlatform_BSAsyncRequest_dtor_2(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace f4m_1425bd750

// @f4 0x1425bdb40
// bnet::_impl::FixedString<1024,1,1,bnet::_impl::StdAllocator<char> >::~FixedString<1024,1,1,bnet::_impl::StdAllocator<char> >
namespace f4m_1425bdb50 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void impl_FixedString_dtor(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_1425bdb50

// @f4 0x1425bdb80
// bnet::_impl::_detail::FixedString<char,1024,1,1,bnet::_impl::StdAllocator<char> >::~FixedString<char,1024,1,1,bnet::_impl::StdAllocator<char> >
namespace f4m_1425bdb90 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void detail_FixedString_dtor(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_1425bdb90

// @f4 0x1425bdbc0
// bnet::_impl::FixedVector<int,16,1,bnet::_impl::StdAllocator<int> >::~FixedVector<int,16,1,bnet::_impl::StdAllocator<int> >   fixedvector.h:138
namespace f4m_1425bdbd0 {
// src: PC_PDB_2019 0x1425bdbd0

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}

extern void (*DAT_1465a34c0)(void*);

namespace bnet {
namespace _impl {
template <class T> class StdAllocator;
template <class T, size_t N, bool B, class A> class FixedVector;

// The heap part of the vector: it frees its block when it goes away.
template <class T>
struct HeapVector : std::_Container_base0
{
    ~HeapVector()
    {
        if (m_begin)
        {
            _Orphan_all();
            DAT_1465a34c0(m_begin);
            m_begin = 0;
            m_end = 0;
            m_limit = 0;
        }
    }

    T* m_begin;
    T* m_end;
    T* m_limit;
};

template <class T, size_t N, bool B>
class FixedVector<T, N, B, StdAllocator<T> >
{
public:
    ~FixedVector();

private:
    HeapVector<T> m_heap;
    unsigned __int64 m_size;
    unsigned char m_buffer[N * sizeof(T)];
};

template <class T, size_t N, bool B>
FixedVector<T, N, B, StdAllocator<T> >::~FixedVector()
{
    if (m_heap.m_begin != m_heap.m_end)
    {
        m_heap._Orphan_all();
        m_heap.m_end = m_heap.m_begin;
    }
    m_size = 0;
}

template class FixedVector<int, 16, 1, StdAllocator<int> >;
}
}

}   // namespace f4m_1425bdbd0

// @f4 0x1425bdc30
// bnet::Optional<enum bnet::Country,1>::~Optional<enum bnet::Country,1>
namespace f4m_1425bdc40 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_Optional_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_1425bdc40

// @f4 0x1425bdc40
// bnet::detail::Optional<enum bnet::Country>::~Optional<enum bnet::Country>   optional.h:166
namespace f4m_1425bdc50 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void detail_Optional_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_1425bdc50

// @f4 0x1425be1c0
// std::vector<int,bnet::_impl::StdAllocator<int> >::~vector<int,bnet::_impl::StdAllocator<int> >   vector:899
namespace f4m_1425be1d0 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void std_vector_dtor(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_1425be1d0

// @f4 0x1425be220
// bnet::AccountQuickCreationInfo::~AccountQuickCreationInfo
namespace f4m_1425be230 {
extern "C" {
    extern void (*DAT_1465a34c0)(void*);
}

namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
struct BNetVector : public std::_Container_base0 {
    T* m_first;
    T* m_last;
    T* m_end;

    void clear() {
        T* first = m_first;
        if (first != m_last) {
            _Orphan_all();
            m_last = m_first;
        }
    }

    ~BNetVector() {
        if (m_first != 0) {
            _Orphan_all();
            DAT_1465a34c0(m_first);
            m_first = 0;
            m_last = 0;
            m_end = 0;
        }
    }
};

template <size_t N>
class FixedString : public BNetVector<char> {
public:
    uint8_t m_pad[N + 8];
};

template <class T, size_t N>
class FixedVector : public BNetVector<T> {
public:
    ~FixedVector() {
        this->clear();
        m_extra = 0;
    }

    uint64_t m_extra;
    T m_buf[N];
};

} // namespace _impl

class AccountQuickCreationInfo {
public:
    ~AccountQuickCreationInfo();

    _impl::FixedString<96> m_email;
    uint32_t m_country;
    uint32_t m_language;
    bool m_newsOfferOptIn;
    bool m_coppaCompliant;
    _impl::FixedString<64> m_username;
    _impl::FixedVector<int, 16> m_legalDocuments;
    bool m_emailVerificationRequired;
};

// src: PC_PDB_2019 0x1425be230
AccountQuickCreationInfo::~AccountQuickCreationInfo() {
}

} // namespace bnet
}   // namespace f4m_1425be230

// @f4 0x1425be3a0
// bnet::Legal::DocumentFormat::~DocumentFormat
namespace f4m_1425be3b0 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void Legal_DocumentFormat_dtor(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_1425be3b0

// @f4 0x1425be3e0
// bnet::ExternalAuthInfo::~ExternalAuthInfo   externalauthinfo.h:25
namespace f4m_1425be3f0 {
extern const void* const DAT_143045aa8[];
extern void (*DAT_142c176f8)(void* container);
extern void (*DAT_1465a34c0)(void*);

struct Object_1425be3f0
{
    void* begin;    
    void* end;      
    void* limit;    
};

struct AuthInfo_1425be3f0
{
    const void* const* vtable;   
    uint64_t unk08;              
    Object_1425be3f0 buffer;     
};

void bnet_ExternalAuthInfo_dtor(AuthInfo_1425be3f0* object)
{
    object->vtable = DAT_143045aa8;

    Object_1425be3f0* buffer = &object->buffer;
    if (buffer->begin != 0)
    {
        DAT_142c176f8(buffer);
        DAT_1465a34c0(buffer->begin);
        buffer->begin = 0;
        buffer->end = 0;
        buffer->limit = 0;
    }
}
}   // namespace f4m_1425be3f0

// @f4 0x1425be420
// bnet::SteamExternalAuthInfo::~SteamExternalAuthInfo
namespace f4m_1425be430 {
extern void* DAT_143045aa8[]; // ??_7ExternalAuthInfo@bnet@@6B@
extern void (*DAT_1465a34c0)(void* block); // frees vector storage

struct Vector_1425be430;
extern void (*DAT_142c176f8)(Vector_1425be430* container); // import: std::_Container_base0::_Orphan_all

// A std::vector-shaped buffer.
struct Vector_1425be430
{
    void Tidy()
    {
        if (first)
        {
            DAT_142c176f8(this);
            DAT_1465a34c0(first);
            first = NULL;
            last = NULL;
            end = NULL;
        }
    }

    void* first; // 0x00
    void* last;  // 0x08
    void* end;   // 0x10
};

// src: RTTI (bnet::ExternalAuthInfo)
struct ExternalAuthInfo_1425be430
{
    void bnet_SteamExternalAuthInfo_dtor(); // destructor

    void**           vtable; // 0x00
    void*            unk08;
    Vector_1425be430 data;   // 0x10
};

void ExternalAuthInfo_1425be430::bnet_SteamExternalAuthInfo_dtor()
{
    vtable = DAT_143045aa8;
    data.Tidy();
}
}   // namespace f4m_1425be430

// @f4 0x1425be460
// bnet::AccountAuthenticationStatus::System::~System
namespace f4m_1425be470 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Cls_1425be470 {
    uint8_t unk00[0x18];
    void* unk18;
    void* unk20;
    void* unk28;
    uint8_t unk30[0x108];
    void* unk138;
    void* unk140;
    void* unk148;
};

extern "C" void AccountAuthenticationStatus_System_dtor(Cls_1425be470* self)
{
    void* rbx = &self->unk138;
    void* rdi = self;
    if (*reinterpret_cast<void**>(rbx) != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(rbx);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(*reinterpret_cast<void**>(rbx));
        *reinterpret_cast<void**>(rbx) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x10) = nullptr;
    }
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 0x18) != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(reinterpret_cast<uint8_t*>(rdi) + 0x18);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 0x18));
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 0x18) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 0x20) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 0x28) = nullptr;
    }
}
}   // namespace f4m_1425be470

// @f4 0x1425be710
// BSPlatform::BSEntitlement::operator=
namespace f4m_1425be720 {
extern char DAT_142c4bb83[];

void BSStringT_Set(void* destination, const char* source, int flags);

struct DialogueEntry_1425be720
{
    uint32_t index;          
    uint32_t unk04;          
    uint32_t unk08;          
    uint32_t unk0c;          
    const char* name;        
    void* unk18;             
    const char* text;        
};

DialogueEntry_1425be720* BSPlatform_BSEntitlement_op_assign(DialogueEntry_1425be720* destination, const DialogueEntry_1425be720* source)
{
    destination->index = source->index;
    uint32_t* slot = (uint32_t*)&destination->name;
    slot[-3] = source->unk04;
    slot[-2] = source->unk08;

    const char* name = source->name != 0 ? source->name : DAT_142c4bb83;
    BSStringT_Set(slot, name, 0);

    const char* text = source->text != 0 ? source->text : DAT_142c4bb83;
    BSStringT_Set(&destination->text, text, 0);

    return destination;
}
}   // namespace f4m_1425be720

// @f4 0x1425beac0
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> const &)> >::`scalar deleting destructor'
namespace f4m_1425bead0 {
class AsyncRequest;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void BSPlatform_BSAsyncRequest_dtor(AsyncRequest* model);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

class AsyncRequest
{
public:
    // Releases the base-class state and, when the delete flag is set, the object's memory. Returns this.
    AsyncRequest* BSPlatform_BSAsyncRequest_scalar_deleting_destructor(uint32_t deleteFlags);
};

AsyncRequest* AsyncRequest::BSPlatform_BSAsyncRequest_scalar_deleting_destructor(uint32_t deleteFlags)
{
    BSPlatform_BSAsyncRequest_dtor(this);
    if (deleteFlags & 1)
    {
        ReleaseMemory(this);
    }
    return this;
}
}   // namespace f4m_1425bead0

// @f4 0x1425beb20
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &)> >::`scalar deleting destructor'
namespace f4m_1425beb30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_2(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor_2(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1425beb30

// @f4 0x1425bf220
// std::_Func_impl<std::_Callable_obj<<lambda_fb41d256e3f31cb3f14a0df8a346ce0c>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *,std::_Nil,st
namespace f4m_1425bf230 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143045f88[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_143045f88;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425bf230

// @f4 0x1425bf3c0
// bnet::ExternalAuthInfo::`scalar deleting destructor'
namespace f4m_1425bf3d0 {
extern void (*DAT_142c176f8)(void*);extern void (*DAT_1465a34c0)(void*);extern void* DAT_143045aa8[];extern int DAT_1438cce00;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator DAT_1438cc980;struct Buffer{void* data;void* last;void* end;~Buffer(){if(data){DAT_142c176f8(this);DAT_1465a34c0(data);data=0;last=0;end=0;}}};struct Object{void* vtable;void* field8;Buffer buffer;~Object(){vtable=DAT_143045aa8;}Object* bnet_ExternalAuthInfo_scalar_deleting_destructor(unsigned);};Object* Object::bnet_ExternalAuthInfo_scalar_deleting_destructor(unsigned flags){this->~Object();if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.MemoryManager_Deallocate(this,false);}return this;}
}   // namespace f4m_1425bf3d0

// @f4 0x1425bf450
// bnet::SteamExternalAuthInfo::`scalar deleting destructor'
namespace f4m_1425bf460 {
// src: RTTI bnet::ExternalAuthInfo; F03 owned-vector deleting destructor reference.
struct Buffer;extern void (*DAT_142c176f8)(Buffer*);extern void (*DAT_1465a34c0)(void*);extern const unsigned char DAT_143045aa8[];
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct Buffer{void* first;void* last;void* end;void clear(){if(first){DAT_142c176f8(this);DAT_1465a34c0(first);first=0;last=0;end=0;}}};
struct ExternalAuthView{const void* vptr;void* field8;Buffer data;ExternalAuthView* bnet_SteamExternalAuthInfo_scalar_deleting_destructor(unsigned);};
ExternalAuthView* ExternalAuthView::bnet_SteamExternalAuthInfo_scalar_deleting_destructor(unsigned flags){vptr=DAT_143045aa8;data.clear();if(flags&1){if(DAT_1438cce00!=2)MemoryManager_UpdateInitState(&DAT_1438cc980,&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}   // namespace f4m_1425bf460

// @f4 0x1425bf680
// bnet::AccountQuickCreationInfo::AddAcceptedLegalDocument   accountquickcreationinfo.h:106
namespace f4m_1425bf690 {
namespace bnet {
namespace _impl {

template <typename T>
class StdAllocator {};

} // namespace _impl
} // namespace bnet

namespace std {

template <typename T, typename Alloc>
class vector {
public:
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;

    void push_back(const T& val);
    bool empty() const { return _Myfirst == _Mylast; }
    size_t size() const { return static_cast<size_t>(_Mylast - _Myfirst); }
};

} // namespace std

namespace bnet {
namespace _impl {

template <typename T, size_t StaticCap, bool AllowDynamic, typename Alloc>
class FixedVector {
public:
    std::vector<T, Alloc> m_dynamic;
    size_t m_size;
    T m_static[StaticCap];

    void push_back(const T& val) {
        if (m_dynamic.empty()) {
            size_t newSize = m_size + 1;
            if (newSize > StaticCap) {
                CopyStaticToDynamic(newSize);
                m_dynamic.push_back(val);
                m_size = m_dynamic.size();
            } else {
                new (&m_static[newSize - 1]) T(val);
                ++m_size;
            }
        } else {
            m_dynamic.push_back(val);
            m_size = m_dynamic.size();
        }
    }

private:
    void CopyStaticToDynamic(size_t newCapacity);
};

} // namespace _impl

class AccountQuickCreationInfo {
public:
    uint8_t pad00[0xF0];
    _impl::FixedVector<int, 16, true, _impl::StdAllocator<int> > m_legalDocuments;

    void AddAcceptedLegalDocument(int documentId);
};

// src: PC_PDB_2019 0x1425bf690
void AccountQuickCreationInfo::AddAcceptedLegalDocument(int documentId) {
    m_legalDocuments.push_back(documentId);
}

} // namespace bnet
}   // namespace f4m_1425bf690

// @f4 0x1425c07d0
// bnet::SteamExternalAuthInfo::Clone   externalauthinfo.h:214
namespace f4m_1425c07e0 {
extern void* (*impl_Memory_s_allocator)(size_t);   // bnet allocation hook

namespace bnet {

// src: PC_PDB_2019 (layout: m_ptr, m_deleter)
template <class T>
class UniquePtr
{
public:
    template <class U>
    UniquePtr(UniquePtr<U>&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter)
    {
        arOther.m_ptr = 0;
        arOther.m_deleter = 0;
    }
    ~UniquePtr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    T* m_ptr;                       // 0x00
    void (*m_deleter)(void*);       // 0x08
};

// bnet::UniquePtr of the base class, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    template <class U>
    bnet_UniquePtr_dtor(UniquePtr<U>&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter)
    {
        arOther.m_ptr = 0;
        arOther.m_deleter = 0;
    }
    ~bnet_UniquePtr_dtor();

    void* m_ptr;                    // 0x00
    void (*m_deleter)(void*);       // 0x08
};

namespace _impl {
struct UniquePtrFactory
{
    template <class T>
    static UniquePtr<T> Create(T* apObject);
};
}

// src: PC_PDB_2019 (class key, size 0x430); only what this function needs
struct ExternalAuthInfo
{

    virtual ~ExternalAuthInfo();
    virtual bnet_UniquePtr_dtor Clone() const = 0;

protected:
    ExternalAuthInfo(const ExternalAuthInfo& arOther);

    char acData[0x428];
};

// src: PC_PDB_2019 (class key, size 0x430)
struct SteamExternalAuthInfo : public ExternalAuthInfo
{
    virtual bnet_UniquePtr_dtor Clone() const;
};

// src: PC_PDB_2019 0x1425c07e0
bnet_UniquePtr_dtor SteamExternalAuthInfo::Clone() const
{
    // allocated through the bnet allocation hook, then handed to a UniquePtr
    return _impl::UniquePtrFactory::Create(new (impl_Memory_s_allocator(sizeof(SteamExternalAuthInfo))) SteamExternalAuthInfo(*this));
}

}
}   // namespace f4m_1425c07e0

// @f4 0x1425c09d0
// bnet::detail::Optional<enum bnet::Country>::DestroyData   optional.h:341
namespace f4m_1425c09e0 {
extern "C" bool bnet_impl_OnAssertFail(const char* a, const char* b, void* c, uint32_t d);
extern "C" void* DAT_1430370d0;
extern "C" const char DAT_143037160[];

struct Cls_14257abf0 {
    uint8_t unk00[4];
    uint8_t hasData;
};

extern "C" void detail_Optional_DestroyData(Cls_14257abf0* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", DAT_143037160, &DAT_1430370d0, 0x156)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", DAT_143037160, &DAT_1430370d0, 0x142)) {
            __debugbreak();
        }
        if (self->hasData == 0) {
            if (bnet_impl_OnAssertFail("HasData()", DAT_143037160, &DAT_1430370d0, 0x147)) {
                __debugbreak();
            }
        }
    }
    self->hasData = 0;
}
}   // namespace f4m_1425c09e0

// @f4 0x1425c0ac0
// bnet::ExternalAccountInfo::GetCountry   externalaccountinfo.h:38
namespace f4m_1425c0ad0 {
struct Source_1425c0ad0 {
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
    uint64_t unkA0; 
    uint64_t unkA8; 
    uint64_t unkB0; 
    uint64_t unkB8; 
    uint64_t unkC0; 
    uint64_t unkC8; 
    uint64_t unkD0; 
    uint64_t unkD8; 
    uint64_t unkE0; 
    uint64_t unkE8; 
    uint64_t unkF0; 
    uint64_t unkF8; 
    uint32_t value; 
    uint8_t flag;   
};

struct Result_1425c0ad0 {
    uint32_t value; 
    uint8_t flag;   
};

struct Scratch_1425c0ad0 {
    decltype(((BSSpinLock*)0)->lockCount) value; 
    uint64_t unk08; 
};

Result_1425c0ad0* bnet_ExternalAccountInfo_GetCountry(Source_1425c0ad0* source, Result_1425c0ad0* result)
{
    Scratch_1425c0ad0 scratch;
    uint8_t flag = source->flag;
    scratch.value = 0;
    result->flag = flag;
    if (source->flag) {
        result->value = source->value;
    }
    return result;
}
}   // namespace f4m_1425c0ad0

// @f4 0x1425c0b10
// bnet::detail::Optional<enum bnet::Country>::GetData   optional.h:201
namespace f4m_1425c0b20 {
extern const char DAT_1430370d0[];      // source file name used by the asserts
extern const char DAT_143037118[];      // assert message
extern const char DAT_143037160[];      // assert message

// Assertion handler: returns true to break into the debugger.
bool bnet_impl_OnAssertFail(const char* expression, const char* message, const char* file, int line);

struct Holder_1425c0b20
{
    uint32_t pad00;
    uint8_t hasData;    // 0x04

    Holder_1425c0b20* detail_Optional_GetData();
};

Holder_1425c0b20* Holder_1425c0b20::detail_Optional_GetData()
{
    if (!hasData)
    {
        if (bnet_impl_OnAssertFail("HasData()", DAT_143037118, DAT_1430370d0, 0xca))
            __debugbreak();
    }
    if (!hasData)
    {
        if (bnet_impl_OnAssertFail("HasData()", DAT_143037160, DAT_1430370d0, 0x142))
            __debugbreak();
    }
    if (!hasData)
    {
        if (bnet_impl_OnAssertFail("HasData()", DAT_143037160, DAT_1430370d0, 0x147))
            __debugbreak();
    }
    return this;
}
}   // namespace f4m_1425c0b20

// @f4 0x1425c0c70
// bnet::detail::Optional<enum bnet::Country>::GetRefData   optional.h:321
namespace f4m_1425c0c80 {
struct BethesdaNetOptionalData32 {
    uint32_t data;
    bool hasData;
};

extern const char DAT_1430370d0[];
extern const char DAT_143037160[];

bool bnet_impl_OnAssertFail(const char* expression, const char* message, const char* sourceFile, int line);

// src: reasoned name from the HasData assertions and the 32-bit optional payload.
uint32_t* GetBethesdaNetOptionalData32(BethesdaNetOptionalData32* optional)
{
    if (!optional->hasData && bnet_impl_OnAssertFail("HasData()", DAT_143037160, DAT_1430370d0, 322)) {
        __debugbreak();
    }
    if (!optional->hasData && bnet_impl_OnAssertFail("HasData()", DAT_143037160, DAT_1430370d0, 327)) {
        __debugbreak();
    }
    return &optional->data;
}
}   // namespace f4m_1425c0c80

// @f4 0x1425c0ce0
// bnet::detail::Optional<enum bnet::Country>::GetRefData   optional.h:326
namespace f4m_1425c0cf0 {
extern "C" bool bnet_impl_OnAssertFail(const char* expr, const char* msg, void* file, uint32_t line);
extern "C" char DAT_1430370d0;
extern "C" char DAT_143037160;

struct Cls_14257ae30 {
    uint8_t unk00[4];
    uint8_t hasData;
};

extern "C" Cls_14257ae30* detail_Optional_GetRefData(Cls_14257ae30* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &DAT_143037160, &DAT_1430370d0, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace f4m_1425c0cf0

// @f4 0x1425c0e00
// bnet::SteamExternalAuthInfo::IsSession   externalauthinfo.h:218
namespace f4m_1425c0e10 {
namespace bnet {
struct SteamExternalAuthInfo;

bool bnet_SteamExternalAuthInfo_IsSession(const SteamExternalAuthInfo*)
{
    return false;
}
}
}   // namespace f4m_1425c0e10

// @f4 0x1425c1370
// bnet::_impl::_detail::FixedString<char,32,1,1,bnet::_impl::StdAllocator<char> >::Reset   fixedstring.h:425
namespace f4m_1425c1380 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector_142597200 : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor_142597200
{
	char* m_ptr;  // 00

	ByteCursor_142597200& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer_1425c1380
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	void detail_FixedString_Reset();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer_1425c1380::detail_FixedString_Reset()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace f4m_1425c1380

// @f4 0x1425c13a0
// bnet::_impl::_detail::FixedString<char,1024,1,1,bnet::_impl::StdAllocator<char> >::Reset   fixedstring.h:425
namespace f4m_1425c13b0 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector_142597200 : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor_142597200
{
	char* m_ptr;  // 00

	ByteCursor_142597200& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer_1425c13b0
{
	ByteVector_142597200 m_data;  // 00
	ByteCursor_142597200 m_cursor; // 18
	bool m_flag;                  // 20

	void detail_FixedString_Reset_2();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer_1425c13b0::detail_FixedString_Reset_2()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace f4m_1425c13b0

// @f4 0x1425c1420
// bnet::SteamExternalAuthInfo::SetPayload   externalauthinfo.h:221
namespace f4m_1425c1430 {
size_t impl_StringUtil_CodePointLength(const char* apText);

namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

class impl_FixedString_dtor;
void detail_FixedString_Append(impl_FixedString_dtor* apThis, const char* apText, size_t auiLen);

struct Storage {
    char* pBegin;
    char* pEnd;
    char* pCap;
    Storage() : pBegin(0), pEnd(0), pCap(0) {}
    ~Storage();
};
// bnet::_impl::FixedString<1024, 1, 1, StdAllocator<char>>, named after its destructor.
class impl_FixedString_dtor : public std::_Container_base0 {
public:
    Storage kStorage;
    char* pExtra;
    char acBuffer[1024];
    impl_FixedString_dtor() : kStorage(), pExtra(0) {
        acBuffer[0] = 0;
        _Orphan_all();
        kStorage.pEnd = kStorage.pBegin;
        detail_FixedString_Append(this, "", impl_StringUtil_CodePointLength(""));
    }
    ~impl_FixedString_dtor();
};
typedef impl_FixedString_dtor FixedString1024;

namespace bnet {
struct SteamExternalAuthInfo {
private:
    static FixedString1024 SetPayload(const unsigned char* encryptedAppTicket, size_t encryptedAppTicketSize);
};
}

// src: PC_PDB_2019 0x1425c1430
FixedString1024 bnet::SteamExternalAuthInfo::SetPayload(const unsigned char* encryptedAppTicket, size_t encryptedAppTicketSize)
{
    FixedString1024 kResult;
    for (size_t i = 0; i < encryptedAppTicketSize; ++i) {
        char buffer[3];
        sprintf_s(buffer, 3, "%02x", encryptedAppTicket[i]);
        detail_FixedString_Append(&kResult, buffer, impl_StringUtil_CodePointLength(buffer));
    }
    return kResult;
}
}   // namespace f4m_1425c1430

// @f4 0x1425c15e0
// bnet::AccountQuickCreationInfo::SetUsername   accountquickcreationinfo.h:110
namespace f4m_1425c15f0 {
// Imported from msvcp110.dll // src: PDB 1.10.155
namespace std {
    class _Container_base0 {
    public:
        __declspec(dllimport) void _Orphan_all();
    };
}

namespace bnet {
    namespace _impl {
        namespace _detail {
            // bnet::_impl::_detail::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char>> // src: PDB 1.10.155
            struct FixedString : std::_Container_base0 {
                char* m_first;
                char* m_last;
                char* m_end;
                size_t m_length;
                char m_buffer[64];
            };
        }
    }

    // bnet::AccountQuickCreationInfo // src: PDB 1.10.155
    class AccountQuickCreationInfo {
    public:
        void SetUsername(const char* username);

        unsigned char m_pad00[0x90];
        _impl::_detail::FixedString m_username;
    };
}

// bnet::_impl::_detail::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char>>::Append
void detail_FixedString_Append_7(bnet::_impl::_detail::FixedString* self, const char* text);

// Clears the quick-creation account's username string and appends the new one. // src: PDB 1.10.155
void bnet::AccountQuickCreationInfo::SetUsername(const char* username)
{
    _impl::_detail::FixedString* usernameString = &m_username;
    usernameString->m_length = 0;
    usernameString->m_buffer[0] = '\0';
    usernameString->_Orphan_all();
    usernameString->m_last = usernameString->m_first;
    detail_FixedString_Append_7(usernameString, username);
}
}   // namespace f4m_1425c15f0

// @f4 0x1425c16c0
// std::_Func_impl<std::_Callable_obj<<lambda_fb41d256e3f31cb3f14a0df8a346ce0c>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *,std::_Nil,st   functional:239
namespace f4m_1425c16d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* DAT_143046088[];

Object* std_Func_impl_Copy(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x28, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_143046088;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace f4m_1425c16d0

// @f4 0x1425c18e0
// std::_Func_impl<std::_Callable_obj<<lambda_fb41d256e3f31cb3f14a0df8a346ce0c>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *,std::_Nil,st   functional:239
namespace f4m_1425c18f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_fb41d256...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdafb41d256FuncImpl
{
    virtual Lambdafb41d256FuncImpl* _Copy(void* where) = 0;
    virtual Lambdafb41d256FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdafb41d256FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdafb41d256FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425c18f0

// @f4 0x1425c1a70
// std::_Func_impl<std::_Callable_obj<<lambda_fb41d256e3f31cb3f14a0df8a346ce0c>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *,std::_Nil,st   functional:239
namespace f4m_1425c1a80 {
namespace BSPlatform
{
enum BNetResult
{
    BNetResult_Unknown = 0
};
}

struct BSStringT_char
{
    char pad00[8];
};

extern "C" bool BSStringT_Set(BSStringT_char* str, const char* value, uint64_t length);

struct LambdaStorage
{
    char pad00[8];
    int* result;
    BSStringT_char* field10;
    BSStringT_char* field18;
};

// src: PC_PDB_2019 0x1425c1a80
void std_Func_impl_Do_call(LambdaStorage* obj, BSPlatform::BNetResult* _V0, uint64_t* _V1, const char** _V2, const char** _V3)
{
    const char* third = *_V2;
    BSPlatform::BNetResult value = *_V0;
    obj->result;
    const char* fourth = *_V3;
    *obj->result = (int)value;
    if (value == BSPlatform::BNetResult_Unknown)
    {
        BSStringT_Set(obj->field10, third, 0);
        BSStringT_Set(obj->field18, fourth, 0);
    }
}
}   // namespace f4m_1425c1a80

// @f4 0x1425c1b70
// std::_Callable_base<<lambda_fb41d256e3f31cb3f14a0df8a346ce0c>,0>::_Get   xrefwrap:326
namespace f4m_1425c1b80 {
// Returns the record unchanged; no field is read.
void* std_Callable_base_Get(void* self)
{
    return self;
}
}   // namespace f4m_1425c1b80

// @f4 0x1425c1b80
// std::_Callable_base<<lambda_fb41d256e3f31cb3f14a0df8a346ce0c>,0>::_Get   xrefwrap:321
namespace f4m_1425c1b90 {
void* std_Callable_base_Get_2(void* value)
{
    return value;
}
}   // namespace f4m_1425c1b90

// @f4 0x1425c1bf0
// std::_Func_impl<std::_Callable_obj<<lambda_fb41d256e3f31cb3f14a0df8a346ce0c>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *,std::_Nil,st   functional:239
namespace f4m_1425c1c00 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425c1c00

// @f4 0x1425c1e50
// std::_Func_impl<std::_Callable_obj<<lambda_fb41d256e3f31cb3f14a0df8a346ce0c>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *,std::_Nil,st   functional:239
namespace f4m_1425c1e60 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* DAT_143046088[];

Object* std_Func_impl_Move(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x28, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_143046088;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace f4m_1425c1e60

// @f4 0x1425c2080
// std::vector<int,bnet::_impl::StdAllocator<int> >::_Reallocate   vector:1500
namespace f4m_1425c2090 {
namespace std {
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
enum Platform {};
}

extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);

struct PlatformAllocator {};
struct NonscalarPointerIteratorTag {};

bnet::Platform* std_Uninit_move(bnet::Platform* first, bnet::Platform* last,
    bnet::Platform* destination, PlatformAllocator& allocator, bnet::Platform*,
    NonscalarPointerIteratorTag);

class PlatformVector : public std::_Container_base0
{
public:
    void std_vector_Reallocate(size_t count);

private:
    bnet::Platform* first;
    bnet::Platform* last;
    bnet::Platform* capacityEnd;
};

// src: PC_PDB_2019 0x142598c40
void PlatformVector::std_vector_Reallocate(size_t count)
{
    bnet::Platform* storage = static_cast<bnet::Platform*>(impl_Memory_s_allocator(count * sizeof(bnet::Platform)));
    try {
        PlatformAllocator allocator;
        std_Uninit_move(first, last, storage, allocator, 0, NonscalarPointerIteratorTag());
    } catch (...) {
        DAT_1465a34c0(storage);
        throw;
    }

    const size_t size = last - first;
    if (first)
        DAT_1465a34c0(first);
    _Orphan_all();
    capacityEnd = storage + count;
    last = storage + size;
    first = storage;
}
}   // namespace f4m_1425c2090

// @f4 0x1425c22d0
// std::_Func_impl<std::_Callable_obj<<lambda_fb41d256e3f31cb3f14a0df8a346ce0c>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *,std::_Nil,st   functional:239
namespace f4m_1425c22e0 {
// src: reasoned name

extern unsigned char DAT_1438b11e0[];

void* std_Func_impl_Target_type()
{
    return DAT_1438b11e0;
}
}   // namespace f4m_1425c22e0

// @f4 0x1425c2340
// std::vector<int,bnet::_impl::StdAllocator<int> >::_Tidy   vector:1535
namespace f4m_1425c2350 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void std_vector_Tidy(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_1425c2350

// @f4 0x1425c23d0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_fb41d256e3f31cb3f14a0df8a346ce0c>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const   xmemory0:590
namespace f4m_1425c23e0 {
// std_allocator_allocate: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425c23e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425c23e0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1425c23e0 {
    Item_1425c23e0* std_allocator_allocate(size_t a_count);
};

Item_1425c23e0* Allocator_1425c23e0::std_allocator_allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425c23e0) < a_count ||
               (block = HeapAllocate_1425c23e0(a_count * sizeof(Item_1425c23e0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425c23e0*>(block);
}
}   // namespace f4m_1425c23e0

// @f4 0x1425c26d0
// bnet::_impl::FixedVector<int,16,1,bnet::_impl::StdAllocator<int> >::clear   fixedvector.h:287
namespace f4m_1425c26e0 {
struct Vector_1425c26e0;
extern void (*DAT_142c176f8)(Vector_1425c26e0* container); // import: std::_Container_base0::_Orphan_all

// A std::vector-shaped buffer with an extra field at 0x18.
struct Vector_1425c26e0
{
    void impl_FixedVector_clear(); // clear

    void* first; // 0x00
    void* last;  // 0x08
    void* end;   // 0x10
    void* unk18; // 0x18
};

void Vector_1425c26e0::impl_FixedVector_clear()
{
    if (first != last)
    {
        DAT_142c176f8(this);
        last = first;
    }
    unk18 = NULL;
}
}   // namespace f4m_1425c26e0

// @f4 0x1425c2710
// std::vector<int,bnet::_impl::StdAllocator<int> >::clear   vector:1413
namespace f4m_1425c2720 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

struct Vector_1425c2720 : public std::_Container_base0 {
    void* first;
    void* last;
};

// Clears the vector: orphans its iterators and sets its end to its start.
void std_vector_clear(Vector_1425c2720* vector)
{
    vector->_Orphan_all();
    vector->last = vector->first;
}
}   // namespace f4m_1425c2720

// @f4 0x1425c2780
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_fb41d256e3f31cb3f14a0df8a346ce0c>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const   xmemory0:585
namespace f4m_1425c2790 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425c2790
