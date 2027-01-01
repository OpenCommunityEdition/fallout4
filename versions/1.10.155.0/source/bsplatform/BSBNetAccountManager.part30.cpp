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

// @f4 0x1425b7fd0
// std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> const &,enum    functional:1152
namespace f4m_1425b7fe0 {
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void std_Bind_op_call(void** apThis, int* apB, void** apC, void* apD)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *apB, *apC, apD, apThis[2], apThis[1]);
}
}   // namespace f4m_1425b7fe0

// @f4 0x1425b8000
// std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &,enu   functional:1152
namespace f4m_1425b8010 {
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void std_Bind_op_call_2(void** apThis, int* apB, void** apC, void* apD)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *apB, *apC, apD, apThis[2], apThis[1]);
}
}   // namespace f4m_1425b8010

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

// @f4 0x1425b8240
// BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator>::ConstructItems<BSPlatform::BSEntitlement const &>   bstarray.inl:1352
namespace f4m_1425b8250 {
// src: PC_PDB_2019 0x1425b8250
// BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator>::ConstructItems<BSPlatform::BSEntitlement const&>
// (BSPlatform/BSBNetAccountManager.cpp)

class DynamicMemoryManagementPol {
};

template <class T, int N, class Policy>
class BSStringT : public Policy {
public:
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;

    BSStringT(const BSStringT& o) : pString(0), sLen(0), sMaxLen(0)
    {
        Set(o.pString ? o.pString : "", 0);
    }
    ~BSStringT();
    bool Set(const T* apString, unsigned __int64 auiMaxLen);
};

namespace BSPlatform {
class BSEntitlement {
public:
    enum Status { eNone };
    int iEntitlementId;
    int iMappingId;
    Status eStatus;
    BSStringT<char, -1, DynamicMemoryManagementPol> sName;
    BSStringT<char, -1, DynamicMemoryManagementPol> sDescription;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>::ConstructItems<const BSPlatform::BSEntitlement&>(unsigned int, unsigned int, const BSPlatform::BSEntitlement&);
}   // namespace f4m_1425b8250

// @f4 0x1425b84c0
// bnet::_impl::UniquePtrFactory::Create<bnet::SteamExternalAuthInfo>   uniqueptrfactory.h:66
namespace f4m_1425b84d0 {
extern "C" {
    void impl_Memory_Deleter(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425b84d0 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425b84d0(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425b84d0();
};

UniquePtr_1425b84d0 impl_UniquePtrFactory_Create(void* ptr) {
    return UniquePtr_1425b84d0(ptr, &impl_Memory_Deleter);
}
}   // namespace f4m_1425b84d0

// @f4 0x1425b8520
// bnet::_impl::UniquePtrFactory::Create<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >   uniqueptrfactory.h:66
namespace f4m_1425b8530 {
extern "C" {
    void impl_Memory_Deleter_2(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425b8530 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425b8530(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425b8530();
};

UniquePtr_1425b8530 impl_UniquePtrFactory_Create_2(void* ptr) {
    return UniquePtr_1425b8530(ptr, &impl_Memory_Deleter_2);
}
}   // namespace f4m_1425b8530

// @f4 0x1425b8580
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>,bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::Http   callbackfactory.h:112
namespace f4m_1425b8590 {
// bnet callback helpers: copy a bound callback into bnet's heap (and wrap it in an owning pointer).

// bnet's allocation function.
extern void* (*impl_Memory_s_allocator)(size_t size);

namespace bnet_std {
struct void_t
{
};
}

namespace bnet {

class HttpResponseInfo;

// A completion callback for a request returning R with details A.
template <class R, class A>
class Callback
{
public:
    typedef R ResultType;
    typedef A InfoType;

    Callback(const Callback& other);
    virtual ~Callback();
    virtual void Invoke(ResultType& result, const InfoType& info);

    unsigned char unk008[0x440];
};

// A callback bound to a member function of an object.
template <class CB, class T>
class CallbackBind : public CB
{
public:
    virtual void Invoke(typename CB::ResultType& result, const typename CB::InfoType& info);

    T* object;
    void* method;
};

// Owning pointer that deletes through bnet's allocator.
template <class T>
class UniquePtr
{
public:
    ~UniquePtr();

    T* ptr;
};

namespace _impl {
class Memory
{
public:
    template <class T, class A1>
    static __forceinline T* New(A1 a1) { return new (impl_Memory_s_allocator(sizeof(T))) T(a1); }
};

class UniquePtrFactory
{
public:
    template <class T>
    static UniquePtr<T> Create(T* p);
};
}

class CallbackFactory
{
public:
    template <class T, class A1>
    static UniquePtr<T> Create(A1 a1);
};

}

namespace bnet { class HttpResponseInfo; }
namespace BSPlatform { class BSBNetAccountManager; }

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, BSPlatform::BSBNetAccountManager> Bind;

// src: PC_PDB_2019 0x1425b8590
template <>
bnet::UniquePtr<Bind> bnet::CallbackFactory::Create<Bind, const Bind&>(const Bind& a1)
{
    return _impl::UniquePtrFactory::Create(_impl::Memory::New<Bind, const Bind&>(a1));
}
}   // namespace f4m_1425b8590

// @f4 0x1425b8620
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>,bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::Http   callbackfactory.h:112
namespace f4m_1425b8630 {
namespace BSPlatform
{
class BSBNetAccountManager;
}

extern void* (*impl_Memory_s_allocator)(size_t);

namespace bnet_std
{
struct void_t
{
};
}

namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback();
};

enum BNetError : unsigned __int64
{
    kNoError = 0
};

template <class T>
class UniquePtr
{
public:
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();

private:
    T* m_ptr;
};

namespace _impl
{
template <class T>
class StdAllocator
{
};

template <size_t N, size_t A, size_t B, class Alloc>
class FixedString
{
public:
    FixedString()
    {
        m_length = 0;
        m_buffer[0] = '\0';
    }

private:
    char m_dynamicBuffer[8];
    unsigned __int64 m_length;
    char m_buffer[N];
};
}

class HttpResponseInfo
{
public:
    HttpResponseInfo() : m_status(-1), m_code(-1) {}

private:
    int m_status;
    int m_code;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char>> m_serverMessage;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char>> m_additionalInformation;
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback();
    Callback(Callback&& other)
        : m_operationId(other.m_operationId),
          m_dataSet(other.m_dataSet),
          m_data(static_cast<Data&&>(other.m_data)),
          m_error(other.m_error),
          m_status()
    {
    }
    virtual ~Callback();

private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

template <class Base, class Listener>
class CallbackBind : public Base
{
public:
    CallbackBind(CallbackBind&& other)
        : Base(static_cast<Base&&>(other)), m_listener(other.m_listener), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackBind();

private:
    Listener* m_listener;
    void (*m_fct)();
};

typedef Callback<bnet_std::void_t, HttpResponseInfo> VoidCallback;
typedef CallbackBind<VoidCallback, BSPlatform::BSBNetAccountManager> BoundAccountCallback;

namespace _impl
{
class UniquePtrFactory
{
public:
    template <class T>
    static UniquePtr<T> Create(T* ptr);
};
}

class CallbackFactory
{
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg1);
};

// src: PC_PDB_2019 0x1425b8630
template <>
UniquePtr<BoundAccountCallback> CallbackFactory::Create<BoundAccountCallback, BoundAccountCallback>(
    BoundAccountCallback&& arg1)
{
    void* ptr = impl_Memory_s_allocator(sizeof(BoundAccountCallback));
    BoundAccountCallback* callback = ::new (ptr) BoundAccountCallback(static_cast<BoundAccountCallback&&>(arg1));
    return _impl::UniquePtrFactory::Create(callback);
}
}
}   // namespace f4m_1425b8630

// @f4 0x1425b86e0
// bnet::_impl::UniquePtrFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpRe   uniqueptrfactory.h:66
namespace f4m_1425b86f0 {
extern "C" {
    void impl_Memory_Deleter_3(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425b86f0 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425b86f0(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425b86f0();
};

UniquePtr_1425b86f0 impl_UniquePtrFactory_Create_3(void* ptr) {
    return UniquePtr_1425b86f0(ptr, &impl_Memory_Deleter_3);
}
}   // namespace f4m_1425b86f0

// @f4 0x1425b8740
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseIn   callbackfactory.h:112
namespace f4m_1425b8750 {
// src: PC_PDB_2019 0x1425b8750
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_143045e20;
void bnet_Callback_ctor(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return impl_Memory_s_allocator((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor(this, &source);
		vtable = &DAT_143045e20;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr impl_UniquePtrFactory_Create_3(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return impl_UniquePtrFactory_Create_3(object);
}
}   // namespace f4m_1425b8750

// @f4 0x1425b87e0
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseIn   callbackfactory.h:112
namespace f4m_1425b87f0 {
void* impl_Memory_New(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_3(void* self, void* value);

void* bnet_CallbackFactory_Create_2(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_3(self, value);
    return self;
}
}   // namespace f4m_1425b87f0

// @f4 0x1425b8810
// bnet::_impl::UniquePtrFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >   uniqueptrfactory.h:66
namespace f4m_1425b8820 {
extern "C" {
    void impl_Memory_Deleter_4(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425b8820 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425b8820(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425b8820();
};

UniquePtr_1425b8820 impl_UniquePtrFactory_Create_4(void* ptr) {
    return UniquePtr_1425b8820(ptr, &impl_Memory_Deleter_4);
}
}   // namespace f4m_1425b8820

// @f4 0x1425b8870
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>,bnet::Callback   callbackfactory.h:112
namespace f4m_1425b8880 {
// src: PC_PDB_2019 0x1425b8880
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_143045f20;
void bnet_Callback_ctor_2(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return impl_Memory_s_allocator((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_2(this, &source);
		vtable = &DAT_143045f20;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr impl_UniquePtrFactory_Create_4(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_3(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return impl_UniquePtrFactory_Create_4(object);
}
}   // namespace f4m_1425b8880

// @f4 0x1425b8910
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>,bnet::Callback   callbackfactory.h:112
namespace f4m_1425b8920 {
void* impl_Memory_New_2(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_4(void* self, void* value);

void* bnet_CallbackFactory_Create_4(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_2(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_4(self, value);
    return self;
}
}   // namespace f4m_1425b8920

// @f4 0x1425b8940
// bnet::_impl::UniquePtrFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >   uniqueptrfactory.h:66
namespace f4m_1425b8950 {
extern "C" {
    void impl_Memory_Deleter_5(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425b8950 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425b8950(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425b8950();
};

UniquePtr_1425b8950 impl_UniquePtrFactory_Create_5(void* ptr) {
    return UniquePtr_1425b8950(ptr, &impl_Memory_Deleter_5);
}
}   // namespace f4m_1425b8950

// @f4 0x1425b89a0
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>,bnet::CallbackBind<bnet::Callback<   callbackfactory.h:112
namespace f4m_1425b89b0 {
// src: PC_PDB_2019 0x1425b89b0
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_143045cd0;
void bnet_Callback_ctor_3(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return impl_Memory_s_allocator((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_3(this, &source);
		vtable = &DAT_143045cd0;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr impl_UniquePtrFactory_Create_5(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_5(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return impl_UniquePtrFactory_Create_5(object);
}
}   // namespace f4m_1425b89b0

// @f4 0x1425b8a40
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>,bnet::CallbackBind<bnet::Callback<   callbackfactory.h:112
namespace f4m_1425b8a50 {
void* impl_Memory_New_3(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_5(void* self, void* value);

void* bnet_CallbackFactory_Create_6(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_3(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_5(self, value);
    return self;
}
}   // namespace f4m_1425b8a50

// @f4 0x1425b8a70
// bnet::_impl::UniquePtrFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>,BSPlatform::BSBNetAccountManager> >   uniqueptrfactory.h:66
namespace f4m_1425b8a80 {
extern "C" {
    void impl_Memory_Deleter_6(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425b8a80 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425b8a80(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425b8a80();
};

UniquePtr_1425b8a80 impl_UniquePtrFactory_Create_6(void* ptr) {
    return UniquePtr_1425b8a80(ptr, &impl_Memory_Deleter_6);
}
}   // namespace f4m_1425b8a80

// @f4 0x1425b8ad0
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>,BSPlatform::BSBNetAccountManager>,bnet::CallbackBind<bnet::Callb   callbackfactory.h:112
namespace f4m_1425b8ae0 {
namespace BSPlatform
{
class BSBNetAccountManager;
}

extern void* (*impl_Memory_s_allocator)(size_t);

namespace bnet
{
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr
{
public:
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();

private:
    T* m_ptr;
};

template <class Data, class Status>
class Callback
{
public:
    Callback(const Callback& other);
    virtual ~Callback();

private:
    char state[3040];
};

template <class Base, class Listener>
class CallbackBind : public Base
{
public:
    CallbackBind(const CallbackBind& other)
        : Base(other), m_listener(other.m_listener), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackBind();

private:
    Listener* m_listener;
    void (*m_fct)();
};

typedef Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> AccountCallback;
typedef CallbackBind<AccountCallback, BSPlatform::BSBNetAccountManager> BoundAccountCallback;

namespace _impl
{
class UniquePtrFactory
{
public:
    template <class T>
    static UniquePtr<T> Create(T* ptr);
};
}

class CallbackFactory
{
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg1);
};

// src: PC_PDB_2019 0x1425b8ae0
template <>
UniquePtr<BoundAccountCallback> CallbackFactory::Create<BoundAccountCallback, const BoundAccountCallback&>(
    const BoundAccountCallback& arg1)
{
    void* ptr = impl_Memory_s_allocator(sizeof(BoundAccountCallback));
    BoundAccountCallback* callback = ::new (ptr) BoundAccountCallback(arg1);
    return _impl::UniquePtrFactory::Create(callback);
}
}
}   // namespace f4m_1425b8ae0

// @f4 0x1425b8b70
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>,BSPlatform::BSBNetAccountManager>,bnet::CallbackBind<bnet::Callb   callbackfactory.h:112
namespace f4m_1425b8b80 {
namespace BSPlatform
{
class BSBNetAccountManager;
}

extern void* (*impl_Memory_s_allocator)(size_t);

namespace bnet
{
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr
{
public:
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();

private:
    T* m_ptr;
};

template <class Data, class Status>
class Callback
{
public:
    Callback(Callback&& other);
    virtual ~Callback();

private:
    char state[3040];
};

template <class Base, class Listener>
class CallbackBind : public Base
{
public:
    CallbackBind(CallbackBind&& other)
        : Base(static_cast<Base&&>(other)), m_listener(other.m_listener), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackBind();

private:
    Listener* m_listener;
    void (*m_fct)();
};

typedef Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> AccountCallback;
typedef CallbackBind<AccountCallback, BSPlatform::BSBNetAccountManager> BoundAccountCallback;

namespace _impl
{
class UniquePtrFactory
{
public:
    template <class T>
    static UniquePtr<T> Create(T* ptr);
};
}

class CallbackFactory
{
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg1);
};

// src: PC_PDB_2019 0x1425b8b80
template <>
UniquePtr<BoundAccountCallback> CallbackFactory::Create<BoundAccountCallback, BoundAccountCallback>(
    BoundAccountCallback&& arg1)
{
    void* ptr = impl_Memory_s_allocator(sizeof(BoundAccountCallback));
    BoundAccountCallback* callback = ::new (ptr) BoundAccountCallback(static_cast<BoundAccountCallback&&>(arg1));
    return _impl::UniquePtrFactory::Create(callback);
}
}
}   // namespace f4m_1425b8b80

// @f4 0x1425b8c10
// bnet::_impl::UniquePtrFactory::Create<bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >   uniqueptrfactory.h:66
namespace f4m_1425b8c20 {
extern "C" {
    void impl_Memory_Deleter_7(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425b8c20 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425b8c20(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425b8c20();
};

UniquePtr_1425b8c20 impl_UniquePtrFactory_Create_7(void* ptr) {
    return UniquePtr_1425b8c20(ptr, &impl_Memory_Deleter_7);
}
}   // namespace f4m_1425b8c20

// @f4 0x1425b8c70
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>,bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform   callbackfactory.h:112
namespace f4m_1425b8c80 {
// bnet callback helpers: copy a bound callback into bnet's heap (and wrap it in an owning pointer).

// bnet's allocation function.
extern void* (*impl_Memory_s_allocator)(size_t size);

namespace bnet_std {
struct void_t
{
};
}

namespace bnet {

class HttpResponseInfo;

// A completion callback for a request returning R with details A.
template <class R, class A>
class Callback
{
public:
    typedef R ResultType;
    typedef A InfoType;

    Callback(const Callback& other);
    virtual ~Callback();
    virtual void Invoke(ResultType& result, const InfoType& info);

    unsigned char unk008[0x440];
};

// A callback bound to a member function of an object.
template <class CB, class T>
class CallbackBind : public CB
{
public:
    virtual void Invoke(typename CB::ResultType& result, const typename CB::InfoType& info);

    T* object;
    void* method;
};

// Owning pointer that deletes through bnet's allocator.
template <class T>
class UniquePtr
{
public:
    ~UniquePtr();

    T* ptr;
};

namespace _impl {
class Memory
{
public:
    template <class T, class A1>
    static __forceinline T* New(A1 a1) { return new (impl_Memory_s_allocator(sizeof(T))) T(a1); }
};

class UniquePtrFactory
{
public:
    template <class T>
    static UniquePtr<T> Create(T* p);
};
}

class CallbackFactory
{
public:
    template <class T, class A1>
    static UniquePtr<T> Create(A1 a1);
};

}

namespace bnet { class HttpResponseInfo; }
namespace BSPlatform { class BSBNetAccountManager; }

typedef bnet::CallbackBind<bnet::Callback<bool, bnet::HttpResponseInfo>, BSPlatform::BSBNetAccountManager> Bind;

// src: PC_PDB_2019 0x1425b8c80
template <>
bnet::UniquePtr<Bind> bnet::CallbackFactory::Create<Bind, const Bind&>(const Bind& a1)
{
    return _impl::UniquePtrFactory::Create(_impl::Memory::New<Bind, const Bind&>(a1));
}
}   // namespace f4m_1425b8c80

// @f4 0x1425b8d10
// bnet::CallbackFactory::Create<bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>,bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform   callbackfactory.h:112
namespace f4m_1425b8d20 {
namespace BSPlatform
{
class BSBNetAccountManager;
}

extern void* (*impl_Memory_s_allocator)(size_t);

namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback();
};

enum BNetError : unsigned __int64
{
    kNoError = 0
};

template <class T>
class UniquePtr
{
public:
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();

private:
    T* m_ptr;
};

namespace _impl
{
template <class T>
class StdAllocator
{
};

template <size_t N, size_t A, size_t B, class Alloc>
class FixedString
{
public:
    FixedString()
    {
        m_length = 0;
        m_buffer[0] = '\0';
    }

private:
    char m_dynamicBuffer[8];
    unsigned __int64 m_length;
    char m_buffer[N];
};
}

class HttpResponseInfo
{
public:
    HttpResponseInfo() : m_status(-1), m_code(-1) {}

private:
    int m_status;
    int m_code;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char>> m_serverMessage;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char>> m_additionalInformation;
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback();
    Callback(Callback&& other)
        : m_operationId(other.m_operationId),
          m_dataSet(other.m_dataSet),
          m_data(static_cast<Data&&>(other.m_data)),
          m_error(other.m_error),
          m_status()
    {
    }
    virtual ~Callback();

private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

template <class Base, class Listener>
class CallbackBind : public Base
{
public:
    CallbackBind(CallbackBind&& other)
        : Base(static_cast<Base&&>(other)), m_listener(other.m_listener), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackBind();

private:
    Listener* m_listener;
    void (*m_fct)();
};

typedef Callback<bool, HttpResponseInfo> BoolCallback;
typedef CallbackBind<BoolCallback, BSPlatform::BSBNetAccountManager> BoundAccountCallback;

namespace _impl
{
class UniquePtrFactory
{
public:
    template <class T>
    static UniquePtr<T> Create(T* ptr);
};
}

class CallbackFactory
{
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg1);
};

// src: PC_PDB_2019 0x1425b8d20
template <>
UniquePtr<BoundAccountCallback> CallbackFactory::Create<BoundAccountCallback, BoundAccountCallback>(
    BoundAccountCallback&& arg1)
{
    void* ptr = impl_Memory_s_allocator(sizeof(BoundAccountCallback));
    BoundAccountCallback* callback = ::new (ptr) BoundAccountCallback(static_cast<BoundAccountCallback&&>(arg1));
    return _impl::UniquePtrFactory::Create(callback);
}
}
}   // namespace f4m_1425b8d20

// @f4 0x1425b8e90
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>::DefaultData<bnet::UniquePtr<bnet::_impl::Fix   callback.h:198
namespace f4m_1425b8ea0 {
// src: PC_PDB_2019 0x1425b8ea0
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_1425b8ea0

// @f4 0x1425b8ee0
// bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>::DefaultData<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> > >   callback.h:198
namespace f4m_1425b8ef0 {
// src: PC_PDB_2019 0x1425b8ef0
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData_2(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_1425b8ef0

// @f4 0x1425b8f30
// bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>::DefaultData<bnet::UniquePtr<bnet::AccountLinkingResult> >   callback.h:198
namespace f4m_1425b8f40 {
// src: PC_PDB_2019 0x1425b8f40
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData_3(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_1425b8f40

// @f4 0x1425b8f80
// bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>::DefaultData<bnet::UniquePtr<bnet::AccountResult> >   callback.h:198
namespace f4m_1425b8f90 {
namespace bnet {

class AccountResult;
enum AccountAuthenticationStatus { kStatus0 };
enum BNetError { kError0 };

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}
    __forceinline void Take(UniquePtr& rhs)
    {
        auto takenDeleter = rhs.m_deleter;
        rhs.m_deleter = 0;
        m_deleter = takenDeleter;
        auto takenPtr = rhs.m_ptr;
        rhs.m_ptr = 0;
        m_ptr = takenPtr;
    }
    ~UniquePtr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }
    void reset()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }

    T* m_ptr;           // 0x00
    Deleter m_deleter;  // 0x08
};

class BaseCallback
{
public:
    virtual ~BaseCallback();
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    template <class T>
    void DefaultData();

    unsigned __int64 m_operationId;     // 0x08
    bool m_dataSet;                     // 0x10
    Data m_data;                        // 0x18
    BNetError m_error;                  // 0x28
    Status m_status;                    // 0x30
};

// src: PC_PDB_2019 0x1425b8f90
template <>
template <>
void Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>::DefaultData<UniquePtr<AccountResult> >()
{
    UniquePtr<AccountResult> old;
    old.Take(m_data);
    old.reset();
}

}
}   // namespace f4m_1425b8f90

// @f4 0x1425b8fe0
// bnet::_impl::Memory::Delete<bnet::SteamExternalAuthInfo>   memory.h:734
namespace f4m_1425b8ff0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b8ff0

// @f4 0x1425b9010
// bnet::_impl::Memory::Delete<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo> >   memory.h:734
namespace f4m_1425b9020 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_2(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9020

// @f4 0x1425b9040
// bnet::_impl::Memory::Delete<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo> >   memory.h:734
namespace f4m_1425b9050 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_3(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9050

// @f4 0x1425b9070
// bnet::_impl::Memory::Delete<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo> >   memory.h:734
namespace f4m_1425b9080 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_4(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9080

// @f4 0x1425b90a0
// bnet::_impl::Memory::Delete<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus> >   memory.h:734
namespace f4m_1425b90b0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_5(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b90b0

// @f4 0x1425b90d0
// bnet::_impl::Memory::Delete<bnet::Callback<bool,bnet::HttpResponseInfo> >   memory.h:734
namespace f4m_1425b90e0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_6(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b90e0

// @f4 0x1425b9100
// bnet::_impl::Memory::Delete<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >   memory.h:734
namespace f4m_1425b9110 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_7(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9110

// @f4 0x1425b9130
// bnet::_impl::Memory::Delete<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo   memory.h:734
namespace f4m_1425b9140 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_8(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9140

// @f4 0x1425b9160
// bnet::_impl::Memory::Delete<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >   memory.h:734
namespace f4m_1425b9170 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_9(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9170

// @f4 0x1425b9190
// bnet::_impl::Memory::Delete<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >   memory.h:734
namespace f4m_1425b91a0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_10(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b91a0

// @f4 0x1425b91c0
// bnet::_impl::Memory::Delete<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>,BSPlatform::BSBNetAccountManager> >   memory.h:734
namespace f4m_1425b91d0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_11(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b91d0

// @f4 0x1425b91f0
// bnet::_impl::Memory::Delete<bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >   memory.h:734
namespace f4m_1425b9200 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_12(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9200

// @f4 0x1425b9220
// bnet::_impl::Memory::Deleter<bnet::SteamExternalAuthInfo>   memory.h:522
namespace f4m_1425b9230 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9230

// @f4 0x1425b9250
// bnet::_impl::Memory::Deleter<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo> >   memory.h:522
namespace f4m_1425b9260 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_8(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9260

// @f4 0x1425b9280
// bnet::_impl::Memory::Deleter<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo> >   memory.h:522
namespace f4m_1425b9290 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_9(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9290

// @f4 0x1425b92b0
// bnet::_impl::Memory::Deleter<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo> >   memory.h:522
namespace f4m_1425b92c0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_10(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b92c0

// @f4 0x1425b92e0
// bnet::_impl::Memory::Deleter<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus> >   memory.h:522
namespace f4m_1425b92f0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_11(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b92f0

// @f4 0x1425b9310
// bnet::_impl::Memory::Deleter<bnet::Callback<bool,bnet::HttpResponseInfo> >   memory.h:522
namespace f4m_1425b9320 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_12(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9320

// @f4 0x1425b9340
// bnet::_impl::Memory::Deleter<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >   memory.h:522
namespace f4m_1425b9350 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_2(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9350

// @f4 0x1425b9370
// bnet::_impl::Memory::Deleter<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInf   memory.h:522
namespace f4m_1425b9380 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_3(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9380

// @f4 0x1425b93a0
// bnet::_impl::Memory::Deleter<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >   memory.h:522
namespace f4m_1425b93b0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_4(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b93b0

// @f4 0x1425b93d0
// bnet::_impl::Memory::Deleter<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >   memory.h:522
namespace f4m_1425b93e0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_5(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b93e0

// @f4 0x1425b9400
// bnet::_impl::Memory::Deleter<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>,BSPlatform::BSBNetAccountManager> >   memory.h:522
namespace f4m_1425b9410 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_6(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9410

// @f4 0x1425b9430
// bnet::_impl::Memory::Deleter<bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >   memory.h:522
namespace f4m_1425b9440 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_7(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b9440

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

// @f4 0x1425b94c0
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>,bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpRespo   memory.h:571
namespace f4m_1425b94d0 {
extern void* (*impl_Memory_s_allocator)(size_t size);  // bnet allocation hook

namespace bnet_std { struct void_t {}; }
namespace BSPlatform { class BSBNetAccountManager; }

namespace bnet
{
	class HttpResponseInfo;

	template <class Result, class Status>
	class Callback
	{
	public:
		Callback(const Callback& other);
		virtual ~Callback();
		uint8_t unk08[0x440];
	};

	template <class Base, class Owner>
	class CallbackBind : public Base
	{
	public:
		virtual ~CallbackBind();
		Owner* m_owner;   // 448
		void* m_method;   // 450
	};

	namespace _impl
	{
		struct Memory
		{
			template <class T, class Arg> static T* New(Arg arg1);
		};

		typedef CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, BSPlatform::BSBNetAccountManager> AccountBind;

		// src: PC_PDB_2019 0x1425b94d0
		template <>
		AccountBind* Memory::New<AccountBind, const AccountBind&>(const AccountBind& arg1)
		{
			void* ptr = impl_Memory_s_allocator(sizeof(AccountBind));
			return new (ptr) AccountBind(arg1);
		}
	}
}
}   // namespace f4m_1425b94d0

// @f4 0x1425b9540
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>,bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpRespo   memory.h:571
namespace f4m_1425b9550 {
namespace BSPlatform
{
class BSBNetAccountManager;
}

extern void* (*impl_Memory_s_allocator)(size_t);

namespace bnet_std
{
struct void_t
{
};
}

namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback();
};

enum BNetError : unsigned __int64
{
    kNoError = 0
};

namespace _impl
{
template <class T>
class StdAllocator
{
};

template <size_t N, size_t A, size_t B, class Alloc>
class FixedString
{
public:
    FixedString()
    {
        m_length = 0;
        m_buffer[0] = '\0';
    }

private:
    char m_dynamicBuffer[8];
    unsigned __int64 m_length;
    char m_buffer[N];
};
}

class HttpResponseInfo
{
public:
    HttpResponseInfo() : m_status(-1), m_code(-1) {}

private:
    int m_status;
    int m_code;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char>> m_serverMessage;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char>> m_additionalInformation;
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback();
    Callback(Callback&& other)
        : m_operationId(other.m_operationId),
          m_dataSet(other.m_dataSet),
          m_data(static_cast<Data&&>(other.m_data)),
          m_error(other.m_error),
          m_status()
    {
    }
    virtual ~Callback();

private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

template <class Base, class Listener>
class CallbackBind : public Base
{
public:
    CallbackBind(CallbackBind&& other)
        : Base(static_cast<Base&&>(other)), m_listener(other.m_listener), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackBind();

private:
    Listener* m_listener;
    void (*m_fct)();
};

typedef Callback<bnet_std::void_t, HttpResponseInfo> VoidCallback;
typedef CallbackBind<VoidCallback, BSPlatform::BSBNetAccountManager> BoundModsCallback;

namespace _impl
{
class Memory
{
public:
    template <class T, class Arg>
    static T* New(Arg&& arg1);
};

// src: PC_PDB_2019 0x1425b9550
template <>
BoundModsCallback* Memory::New<BoundModsCallback, BoundModsCallback>(BoundModsCallback&& arg1)
{
    void* ptr = impl_Memory_s_allocator(sizeof(BoundModsCallback));
    return ::new (ptr) BoundModsCallback(static_cast<BoundModsCallback&&>(arg1));
}
}
}
}   // namespace f4m_1425b9550

// @f4 0x1425b95e0
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>,B   memory.h:571
namespace f4m_1425b95f0 {
// src: PC_PDB_2019 0x1425b95f0
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_143045e20;
void bnet_Callback_ctor(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor(this, &source);
		vtable = &DAT_143045e20;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *impl_Memory_New_4(const BoundCallback *source)
{
	void *memory = impl_Memory_s_allocator(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_1425b95f0

// @f4 0x1425b9660
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>,B   memory.h:571
namespace f4m_1425b9670 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_143045de8[];
    extern void* DAT_143045e20[];
}

struct _1425b9670_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1425b9670_MovePair(_1425b9670_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1425b9670_Sub1 {
    uint64_t m00;
    _1425b9670_Sub1() : m00((uint64_t)-1) {}
};

struct _1425b9670_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1425b9670_Sub2() : m00(0), m08(0) {}
};

struct _1425b9670_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1425b9670_MovePair mp;
    uint64_t p28;
    _1425b9670_Sub1 s1;
    uint8_t pad38[8];
    _1425b9670_Sub2 s2;
    uint8_t pad50[0x200];
    _1425b9670_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _1425b9670_Base(_1425b9670_Base& o)
        : vtbl(DAT_143045de8), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1425b9670_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _1425b9670_CallbackWrapper : public _1425b9670_Base {
    _1425b9670_Tail tail;

    _1425b9670_CallbackWrapper(_1425b9670_CallbackWrapper& o)
        : _1425b9670_Base(o)
    {
        vtbl = DAT_143045e20;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _1425b9670_CallbackWrapper* MoveClone();
};

_1425b9670_CallbackWrapper* _1425b9670_CallbackWrapper::MoveClone() {
    return new _1425b9670_CallbackWrapper(*this);
}
}   // namespace f4m_1425b9670

// @f4 0x1425b9710
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>,bnet::CallbackBind<   memory.h:571
namespace f4m_1425b9720 {
// src: PC_PDB_2019 0x1425b9720
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_143045f20;
void bnet_Callback_ctor_2(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_2(this, &source);
		vtable = &DAT_143045f20;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *impl_Memory_New_5(const BoundCallback *source)
{
	void *memory = impl_Memory_s_allocator(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_1425b9720

// @f4 0x1425b9790
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>,bnet::CallbackBind<   memory.h:571
namespace f4m_1425b97a0 {
extern void* (*impl_Memory_s_allocator)(size_t size);

namespace BSPlatform {
class BSBNetAccountManager;
}

namespace bnet {
namespace Entitlements {
class Item;
}

namespace _impl {
template<class Item>
class Vector;
}

template<class Object>
class UniquePtr;

struct CallbackContext {
    void* value;
    void (*release)(void*);

    CallbackContext(CallbackContext& source) : value(source.value), release(source.release) {
        source.value = 0;
        source.release = 0;
    }
};

struct ResponseText {
    size_t length;
    char data[512];

    ResponseText() : length(0) { data[0] = '\0'; }
};

class HttpResponseInfo {
public:
    int64_t status;
    size_t receivedBytes;
    ResponseText headers;
    size_t bodyBytes;
    ResponseText body;

    HttpResponseInfo() : status(-1) {}
};

template<class Result, class Response>
class Callback {
public:
    virtual ~Callback();
    virtual Callback* Clone() = 0;

    void* scheduler;
    bool enabled;
    CallbackContext context;
    void* request;
    Response response;

    Callback(Callback& source)
        : scheduler(source.scheduler), enabled(source.enabled), context(source.context),
          request(source.request) {}
};

template<class Base, class Receiver>
class CallbackBind : public Base {
public:
    Receiver* receiver;
    void* method;

    CallbackBind(CallbackBind& source)
        : Base(source), receiver(source.receiver), method(source.method) {}

    virtual Base* Clone();

    static void* operator new(size_t bytes, const std::nothrow_t&) throw() {
        return impl_Memory_s_allocator(bytes);
    }
    static void operator delete(void* memory, const std::nothrow_t&) throw();
};

typedef Callback<UniquePtr<_impl::Vector<Entitlements::Item> >, HttpResponseInfo> EntitlementCallback;
typedef CallbackBind<EntitlementCallback, BSPlatform::BSBNetAccountManager> BoundEntitlementCallback;
}

bnet::BoundEntitlementCallback* impl_Memory_New_2(bnet::BoundEntitlementCallback* source) {
    return new (std::nothrow) bnet::BoundEntitlementCallback(*source);
}
}   // namespace f4m_1425b97a0

// @f4 0x1425b9840
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>,bnet::CallbackBind<bnet::Callback<bnet:   memory.h:571
namespace f4m_1425b9850 {
// src: PC_PDB_2019 0x1425b9850
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_143045cd0;
void bnet_Callback_ctor_3(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_3(this, &source);
		vtable = &DAT_143045cd0;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *impl_Memory_New_6(const BoundCallback *source)
{
	void *memory = impl_Memory_s_allocator(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_1425b9850

// @f4 0x1425b98c0
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>,bnet::CallbackBind<bnet::Callback<bnet:   memory.h:571
namespace f4m_1425b98d0 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_143045c98[];
    extern void* DAT_143045cd0[];
}

struct _1425b98d0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1425b98d0_MovePair(_1425b98d0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1425b98d0_Sub1 {
    uint64_t m00;
    _1425b98d0_Sub1() : m00((uint64_t)-1) {}
};

struct _1425b98d0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1425b98d0_Sub2() : m00(0), m08(0) {}
};

struct _1425b98d0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1425b98d0_MovePair mp;
    uint64_t p28;
    _1425b98d0_Sub1 s1;
    uint8_t pad38[8];
    _1425b98d0_Sub2 s2;
    uint8_t pad50[0x200];
    _1425b98d0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _1425b98d0_Base(_1425b98d0_Base& o)
        : vtbl(DAT_143045c98), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1425b98d0_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _1425b98d0_CallbackWrapper : public _1425b98d0_Base {
    _1425b98d0_Tail tail;

    _1425b98d0_CallbackWrapper(_1425b98d0_CallbackWrapper& o)
        : _1425b98d0_Base(o)
    {
        vtbl = DAT_143045cd0;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _1425b98d0_CallbackWrapper* MoveClone();
};

_1425b98d0_CallbackWrapper* _1425b98d0_CallbackWrapper::MoveClone() {
    return new _1425b98d0_CallbackWrapper(*this);
}
}   // namespace f4m_1425b98d0

// @f4 0x1425b9970
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>,BSPlatform::BSBNetAccountManager>,bnet::CallbackBind<bnet::Callback<b   memory.h:571
namespace f4m_1425b9980 {
namespace BSPlatform
{
class BSBNetAccountManager;
}

extern void* (*impl_Memory_s_allocator)(size_t);

namespace bnet
{
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr;

template <class Data, class Status>
class Callback
{
public:
    Callback(const Callback& other);
    virtual ~Callback();

private:
    char state[3040];
};

template <class Base, class Listener>
class CallbackBind : public Base
{
public:
    CallbackBind(const CallbackBind& other)
        : Base(other), m_listener(other.m_listener), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackBind();

private:
    Listener* m_listener;
    void (*m_fct)();
};

typedef Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> AccountCallback;
typedef CallbackBind<AccountCallback, BSPlatform::BSBNetAccountManager> BoundAccountCallback;

namespace _impl
{
class Memory
{
public:
    template <class T, class Arg>
    static T* New(Arg&& arg1);
};

// src: PC_PDB_2019 0x1425b9980
template <>
BoundAccountCallback* Memory::New<BoundAccountCallback, const BoundAccountCallback&>(const BoundAccountCallback& arg1)
{
    void* ptr = impl_Memory_s_allocator(sizeof(BoundAccountCallback));
    return ::new (ptr) BoundAccountCallback(arg1);
}
}
}
}   // namespace f4m_1425b9980

// @f4 0x1425b99f0
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>,BSPlatform::BSBNetAccountManager>,bnet::CallbackBind<bnet::Callback<b   memory.h:571
namespace f4m_1425b9a00 {
namespace BSPlatform
{
class BSBNetAccountManager;
}

extern void* (*impl_Memory_s_allocator)(size_t);

namespace bnet
{
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr;

template <class Data, class Status>
class Callback
{
public:
    Callback(Callback&& other);
    virtual ~Callback();

private:
    char state[3040];
};

template <class Base, class Listener>
class CallbackBind : public Base
{
public:
    CallbackBind(CallbackBind&& other)
        : Base(static_cast<Base&&>(other)), m_listener(other.m_listener), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackBind();

private:
    Listener* m_listener;
    void (*m_fct)();
};

typedef Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> AccountCallback;
typedef CallbackBind<AccountCallback, BSPlatform::BSBNetAccountManager> BoundAccountCallback;

namespace _impl
{
class Memory
{
public:
    template <class T, class Arg>
    static T* New(Arg&& arg1);
};

// src: PC_PDB_2019 0x1425b9a00
template <>
BoundAccountCallback* Memory::New<BoundAccountCallback, BoundAccountCallback>(BoundAccountCallback&& arg1)
{
    void* ptr = impl_Memory_s_allocator(sizeof(BoundAccountCallback));
    return ::new (ptr) BoundAccountCallback(static_cast<BoundAccountCallback&&>(arg1));
}
}
}
}   // namespace f4m_1425b9a00

// @f4 0x1425b9a70
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>,bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform::BSB   memory.h:571
namespace f4m_1425b9a80 {
// bnet callback helpers: copy a bound callback into bnet's heap (and wrap it in an owning pointer).

// bnet's allocation function.
extern void* (*impl_Memory_s_allocator)(size_t size);

namespace bnet_std {
struct void_t
{
};
}

namespace bnet {

class HttpResponseInfo;

// A completion callback for a request returning R with details A.
template <class R, class A>
class Callback
{
public:
    typedef R ResultType;
    typedef A InfoType;

    Callback(const Callback& other);
    virtual ~Callback();
    virtual void Invoke(ResultType& result, const InfoType& info);

    unsigned char unk008[0x440];
};

// A callback bound to a member function of an object.
template <class CB, class T>
class CallbackBind : public CB
{
public:
    virtual void Invoke(typename CB::ResultType& result, const typename CB::InfoType& info);

    T* object;
    void* method;
};

// Owning pointer that deletes through bnet's allocator.
template <class T>
class UniquePtr
{
public:
    ~UniquePtr();

    T* ptr;
};

namespace _impl {
class Memory
{
public:
    template <class T, class A1>
    static __forceinline T* New(A1 a1) { return new (impl_Memory_s_allocator(sizeof(T))) T(a1); }
};

class UniquePtrFactory
{
public:
    template <class T>
    static UniquePtr<T> Create(T* p);
};
}

class CallbackFactory
{
public:
    template <class T, class A1>
    static UniquePtr<T> Create(A1 a1);
};

}

namespace bnet { class HttpResponseInfo; }
namespace BSPlatform { class BSBNetAccountManager; }

typedef bnet::CallbackBind<bnet::Callback<bool, bnet::HttpResponseInfo>, BSPlatform::BSBNetAccountManager> Bind;

// src: PC_PDB_2019 0x1425b9a80
template <>
Bind* bnet::_impl::Memory::New<Bind, const Bind&>(const Bind& a1)
{
    return new (impl_Memory_s_allocator(sizeof(Bind))) Bind(a1);
}
}   // namespace f4m_1425b9a80

// @f4 0x1425b9af0
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>,bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform::BSB   memory.h:571
namespace f4m_1425b9b00 {
// src: PC_PDB_2019 0x1425b9b00

extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_143045c00[];
    extern void* DAT_143045c38[];
}

struct Sub1_1425b9b00 {
    uint64_t m00;
    Sub1_1425b9b00() : m00((uint64_t)-1) {}
};

struct Sub2_1425b9b00 {
    uint64_t m00;
    uint8_t m08;
    Sub2_1425b9b00() : m00(0), m08(0) {}
};

struct Base_1425b9b00 {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t m11;
    uint8_t pad12[6];
    uint64_t p18;
    Sub1_1425b9b00 s1;
    uint8_t pad28[8];
    Sub2_1425b9b00 s2;
    uint8_t pad40[0x200];
    Sub2_1425b9b00 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    Base_1425b9b00(Base_1425b9b00& o)
        : vtbl(DAT_143045c00), m08(o.m08), m10(o.m10), m11(o.m11), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct Tail_1425b9b00 {
    uint64_t q0;
    uint64_t q1;
};

struct CallbackBind_1425b9b00 : public Base_1425b9b00 {
    Tail_1425b9b00 tail;

    CallbackBind_1425b9b00(CallbackBind_1425b9b00& o)
        : Base_1425b9b00(o)
    {
        vtbl = DAT_143045c38;
        tail = o.tail;
    }

    CallbackBind_1425b9b00* Clone();
};

CallbackBind_1425b9b00* CallbackBind_1425b9b00::Clone() {
    return new CallbackBind_1425b9b00(*this);
}
}   // namespace f4m_1425b9b00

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

// @f4 0x1425b9c40
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >::StaticCast<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,bnet:   uniqueptr.h:221
namespace f4m_1425b9c50 {
// src: PC_PDB_2019 0x1425b9c50
namespace bnet_std {
struct void_t {};
}

namespace BSPlatform {
class BSBNetAccountManager;
}

namespace bnet {

class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<bnet_std::void_t, HttpResponseInfo> VoidHttpResponseCallback;
typedef CallbackBind<VoidHttpResponseCallback, BSPlatform::BSBNetAccountManager> VoidHttpResponseCallbackBind;

template UniquePtr<VoidHttpResponseCallback> UniquePtr<VoidHttpResponseCallbackBind>::StaticCast<VoidHttpResponseCallback, VoidHttpResponseCallbackBind>(
    UniquePtr<VoidHttpResponseCallbackBind>&& ptr,
    void (*newDeleter)(VoidHttpResponseCallback*));

} // namespace bnet
}   // namespace f4m_1425b9c50

// @f4 0x1425b9c70
// bnet::_impl::UniquePtrFactory::StaticCast<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountMa   uniqueptrfactory.h:81
namespace f4m_1425b9c80 {
struct Request1425b9c80;
// The completion callback.
void impl_Memory_Deleter_13(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request1425b9c80* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1425b9c80 {
    Request1425b9c80* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_13 as its callback.
Request1425b9c80* Request1425b9c80::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_13, context, 0);
    return this;
}
}   // namespace f4m_1425b9c80

// @f4 0x1425b9ca0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>,BSPlatform   uniqueptr.h:221
namespace f4m_1425b9cb0 {
// src: PC_PDB_2019 0x1425b9cb0
namespace BSPlatform {
class BSBNetAccountManager;
}

namespace bnet {

namespace _impl {

template <class T>
class StdAllocator {};

template <class T, int Capacity, int Param1, class Allocator>
class FixedVector {};

} // namespace _impl

class LegalDocument;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef _impl::FixedVector<LegalDocument, 5, 1, _impl::StdAllocator<LegalDocument> > LegalDocumentVector;
typedef Callback<UniquePtr<LegalDocumentVector>, HttpResponseInfo> LegalDocumentCallback;
typedef CallbackBind<LegalDocumentCallback, BSPlatform::BSBNetAccountManager> LegalDocumentCallbackBind;

template UniquePtr<LegalDocumentCallback> UniquePtr<LegalDocumentCallbackBind>::StaticCast<LegalDocumentCallback, LegalDocumentCallbackBind>(
    UniquePtr<LegalDocumentCallbackBind>&& ptr,
    void (*newDeleter)(LegalDocumentCallback*));

} // namespace bnet
}   // namespace f4m_1425b9cb0

// @f4 0x1425b9cd0
// bnet::_impl::UniquePtrFactory::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>,bne   uniqueptrfactory.h:81
namespace f4m_1425b9ce0 {
extern const char impl_Memory_Deleter_14[];
void bnet_UniquePtr_StaticCast_2(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast_2(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_2(self, input, impl_Memory_Deleter_14, key, 0);
    return self;
}
}   // namespace f4m_1425b9ce0

// @f4 0x1425b9d00
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >::StaticCast<bnet::Callback   uniqueptr.h:221
namespace f4m_1425b9d10 {
// src: PC_PDB_2019 0x1425b9d10
namespace BSPlatform {
class BSBNetAccountManager;
}

namespace bnet {

namespace _impl {

template <class T>
class Vector {};

} // namespace _impl

namespace Entitlements {
class Item;
}

class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef _impl::Vector<Entitlements::Item> EntitlementItems;
typedef Callback<UniquePtr<EntitlementItems>, HttpResponseInfo> EntitlementsCallback;
typedef CallbackBind<EntitlementsCallback, BSPlatform::BSBNetAccountManager> EntitlementsCallbackBind;

template UniquePtr<EntitlementsCallback> UniquePtr<EntitlementsCallbackBind>::StaticCast<EntitlementsCallback, EntitlementsCallbackBind>(
    UniquePtr<EntitlementsCallbackBind>&& ptr,
    void (*newDeleter)(EntitlementsCallback*));

} // namespace bnet
}   // namespace f4m_1425b9d10

// @f4 0x1425b9d30
// bnet::_impl::UniquePtrFactory::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>,bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet:   uniqueptrfactory.h:81
namespace f4m_1425b9d40 {
extern const char impl_Memory_Deleter_15[];
void bnet_UniquePtr_StaticCast_3(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast_3(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_3(self, input, impl_Memory_Deleter_15, key, 0);
    return self;
}
}   // namespace f4m_1425b9d40

// @f4 0x1425b9d60
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >::StaticCast<bnet::Callback<bnet::UniquePtr<bne   uniqueptr.h:221
namespace f4m_1425b9d70 {
// src: PC_PDB_2019 0x1425b9d70
namespace BSPlatform {
class BSBNetAccountManager;
}

namespace bnet {

class AccountLinkingResult;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<AccountLinkingResult>, HttpResponseInfo> AccountLinkingResultCallback;
typedef CallbackBind<AccountLinkingResultCallback, BSPlatform::BSBNetAccountManager> AccountLinkingResultCallbackBind;

template UniquePtr<AccountLinkingResultCallback> UniquePtr<AccountLinkingResultCallbackBind>::StaticCast<AccountLinkingResultCallback, AccountLinkingResultCallbackBind>(
    UniquePtr<AccountLinkingResultCallbackBind>&& ptr,
    void (*newDeleter)(AccountLinkingResultCallback*));

} // namespace bnet
}   // namespace f4m_1425b9d70

// @f4 0x1425b9d90
// bnet::_impl::UniquePtrFactory::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>,bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResul   uniqueptrfactory.h:81
namespace f4m_1425b9da0 {
extern const char impl_Memory_Deleter_16[];
void bnet_UniquePtr_StaticCast_4(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast_4(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_4(self, input, impl_Memory_Deleter_16, key, 0);
    return self;
}
}   // namespace f4m_1425b9da0

// @f4 0x1425b9dc0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>,BSPlatform::BSBNetAccountManager> >::StaticCast<bnet::Callback<bnet::UniquePtr   uniqueptr.h:221
namespace f4m_1425b9dd0 {
// src: PC_PDB_2019 0x1425b9dd0
namespace BSPlatform {
class BSBNetAccountManager;
}

namespace bnet {

class AccountResult;
class AccountAuthenticationStatus;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> AccountResultCallback;
typedef CallbackBind<AccountResultCallback, BSPlatform::BSBNetAccountManager> AccountResultCallbackBind;

template UniquePtr<AccountResultCallback> UniquePtr<AccountResultCallbackBind>::StaticCast<AccountResultCallback, AccountResultCallbackBind>(
    UniquePtr<AccountResultCallbackBind>&& ptr,
    void (*newDeleter)(AccountResultCallback*));

} // namespace bnet
}   // namespace f4m_1425b9dd0

// @f4 0x1425b9df0
// bnet::_impl::UniquePtrFactory::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>,bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,   uniqueptrfactory.h:81
namespace f4m_1425b9e00 {
struct Request1425b9e00;
// The completion callback.
void impl_Memory_Deleter_11(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_5(Request1425b9e00* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1425b9e00 {
    Request1425b9e00* impl_UniquePtrFactory_StaticCast_5(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_11 as its callback.
Request1425b9e00* Request1425b9e00::impl_UniquePtrFactory_StaticCast_5(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_5(this, name, impl_Memory_Deleter_11, context, 0);
    return this;
}
}   // namespace f4m_1425b9e00

// @f4 0x1425b9e20
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >::StaticCast<bnet::Callback<bool,bnet::HttpResponseInfo>,bnet::CallbackBind<bnet::Call   uniqueptr.h:221
namespace f4m_1425b9e30 {
// src: PC_PDB_2019 0x1425b9e30
namespace BSPlatform {
class BSBNetAccountManager;
}

namespace bnet {

class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<bool, HttpResponseInfo> BoolHttpResponseCallback;
typedef CallbackBind<BoolHttpResponseCallback, BSPlatform::BSBNetAccountManager> BoolHttpResponseCallbackBind;

template UniquePtr<BoolHttpResponseCallback> UniquePtr<BoolHttpResponseCallbackBind>::StaticCast<BoolHttpResponseCallback, BoolHttpResponseCallbackBind>(
    UniquePtr<BoolHttpResponseCallbackBind>&& ptr,
    void (*newDeleter)(BoolHttpResponseCallback*));

} // namespace bnet
}   // namespace f4m_1425b9e30

// @f4 0x1425b9e50
// bnet::_impl::UniquePtrFactory::StaticCast<bnet::Callback<bool,bnet::HttpResponseInfo>,bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >   uniqueptrfactory.h:81
namespace f4m_1425b9e60 {
extern const char impl_Memory_Deleter_17[];
void bnet_UniquePtr_StaticCast_6(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast_6(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_6(self, input, impl_Memory_Deleter_17, key, 0);
    return self;
}
}   // namespace f4m_1425b9e60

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

// @f4 0x1425b9ef0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::   xmemory0:22
namespace f4m_1425b9f00 {
// std_Allocate_2: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425b9f00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425b9f00(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425b9f00* std_Allocate_2(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425b9f00) < a_count ||
               (block = HeapAllocate_1425b9f00(a_count * sizeof(Item_1425b9f00))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425b9f00*>(block);
}
}   // namespace f4m_1425b9f00

// @f4 0x1425b9f60
// std::_Allocate<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::   xmemory0:22
namespace f4m_1425b9f70 {
// std_Allocate_3: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425b9f70 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425b9f70(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425b9f70* std_Allocate_3(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425b9f70) < a_count ||
               (block = HeapAllocate_1425b9f70(a_count * sizeof(Item_1425b9f70))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425b9f70*>(block);
}
}   // namespace f4m_1425b9f70

// @f4 0x1425b9fd0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNet   xmemory0:22
namespace f4m_1425b9fe0 {
// std_Allocate_4: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425b9fe0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425b9fe0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425b9fe0* std_Allocate_4(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425b9fe0) < a_count ||
               (block = HeapAllocate_1425b9fe0(a_count * sizeof(Item_1425b9fe0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425b9fe0*>(block);
}
}   // namespace f4m_1425b9fe0

// @f4 0x1425ba060
// std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAlloc   xrefwrap:431
namespace f4m_1425ba070 {
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void std_Callable_obj_ApplyX(void** apThis, int* apB, void** apC, void* apD)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *apB, *apC, apD, apThis[2], apThis[1]);
}
}   // namespace f4m_1425ba070

// @f4 0x1425ba090
// std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAll   xrefwrap:431
namespace f4m_1425ba0a0 {
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void std_Callable_obj_ApplyX_2(void** apThis, int* apB, void** apC, void* apD)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *apB, *apC, apD, apThis[2], apThis[1]);
}
}   // namespace f4m_1425ba0a0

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

// @f4 0x1425ba1c0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_1425ba1d0 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* DAT_143046108[];
    void MemoryManager_UpdateInitState(void* a, void* b);
    void* MemoryManager_Allocate(void* a, int sz, int b, int c);
}
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Node {
    const void** vptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20[2];
    uint64_t unk30;
    uint64_t unk38;
};

struct Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18[2];
    uint64_t unk28;
    uint64_t unk30;
};

struct Host {
    uint64_t unk00[3];
    Node* node;
};

void std_Func_class_Do_alloc_2(Host* self, Src* src) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Node* n = (Node*)MemoryManager_Allocate(DAT_1438cc980, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = DAT_143046108;
    n->unk08 = src->unk00;
    n->unk10 = src->unk08;
    n->unk18 = src->unk10;
    n->unk38 = src->unk30;
    self->node = n;
}
}   // namespace f4m_1425ba1d0

// @f4 0x1425ba250
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:516
namespace f4m_1425ba260 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern const unsigned char DAT_1430460c8[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// MemoryManager::Allocate / MemoryManager::UpdateInitState
void* MemoryManager_Allocate(__int64, int, int, bool);
void MemoryManager_UpdateInitState(__int64, __int64);

// The bound member call: the wrapped pointer to member, the placeholders the
// call is bound with and the legal document array the manager fills.  // src: PDB 1.10.155
struct BoundLegalDocsCall
{
    __int64 pmfOffset;   // byte offset carried by the pointer to member
    __int64 thisAdjust;  // pointer adjustor of the pointer to member
    __int64 target;      // the wrapped member function
    __int64 pad18;
    __int64 pad20;
    __int64 pad28;
    __int64 documents;   // the bound legal document array
};

// The heap copy of the bound call, behind the functor vftable.  // src: reasoned
struct LegalDocsFunctor
{
    void*   vftable;
    __int64 pmfOffset;
    __int64 thisAdjust;
    __int64 target;
    __int64 pad20;
    __int64 pad28;
    __int64 pad30;
    __int64 documents;
};

// The std::function object: small-object storage, then the implementation.  // src: reasoned
struct LegalDocsFunction
{
    char  storage[0x18];
    void* impl;
};

// Builds the callable object <call> and stores it in the function object.
// src: PDB 1.10.155 - std::_Func_class<...>::_Do_alloc
void std_Func_class_Do_alloc_3(LegalDocsFunction* function, const BoundLegalDocsCall* call)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState((__int64)(void*)DAT_1438cc980, (__int64)(void*)&DAT_1438cce00);

    LegalDocsFunctor* impl = (LegalDocsFunctor*)MemoryManager_Allocate((__int64)(void*)DAT_1438cc980, 0x48, 0, false);
    if (!impl)
    {
        std::_Xbad_alloc();
        __debugbreak();
    }

    impl->vftable = (void*)DAT_1430460c8;
    impl->pmfOffset = call->pmfOffset;
    impl->thisAdjust = call->thisAdjust;
    impl->target = call->target;
    impl->documents = call->documents;
    function->impl = impl;
}
}   // namespace f4m_1425ba260

// @f4 0x1425ba2e0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::   functional:516
namespace f4m_1425ba2f0 {
// std_Func_class_Do_alloc_4: builds the heap-allocated implementation object of a
// std::function<void(BNetResult, unsigned __int64, BNetResult*)> out of a
// bind object and stores it in the function object's _Impl slot.

extern int DAT_1438cce00;
extern int DAT_1438cc980;
extern void* DAT_143046048;

void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct BoundCall {
    void* function;    // +0x00
    void* object;      // +0x08
    void* reserved10;  // +0x10
    void* reserved18;  // +0x18
    void* argument;    // +0x20
};

struct CallImpl {
    void* vtable;      // +0x00
    void* function;    // +0x08
    void* object;      // +0x10
    void* reserved18;  // +0x18
    void* reserved20;  // +0x20
    void* argument;    // +0x28
    void* allocator;   // +0x30
};

struct FunctionObject {
    void* local00;     // +0x00
    void* local08;     // +0x08
    void* local10;     // +0x10
    void* impl;        // +0x18
};

void std_Func_class_Do_alloc_4(FunctionObject* target, BoundCall* source)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallImpl* impl = (CallImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, false);
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143046048;
    impl->function = source->function;
    impl->object = source->object;
    impl->argument = source->argument;
    target->impl = impl;
}
}   // namespace f4m_1425ba2f0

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

// @f4 0x1425ba560
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_1425ba570 {
struct MemoryManager;
struct EntitlementList;
struct CallbackOperations;
enum class BNetResult : int32_t;

struct AccountManager {};

typedef void (AccountManager::*EntitlementHandler)(BNetResult, uint64_t, const EntitlementList&,
                                                  BNetResult*, EntitlementList*);

struct EntitlementCallback
{
    EntitlementHandler handler;
    EntitlementList* entitlementOutput;
    BNetResult* resultOutput;
    __declspec(align(8)) std::_Ph<3> entitlements;
    __declspec(align(8)) std::_Ph<2> requestId;
    __declspec(align(8)) std::_Ph<1> result;
    AccountManager* accountManager;

    EntitlementCallback(const EntitlementCallback& source) throw()
        : handler(source.handler), entitlementOutput(source.entitlementOutput),
          resultOutput(source.resultOutput), accountManager(source.accountManager) {}
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const CallbackOperations DAT_143046108;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateCallback(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    if (!memory)
        std::_Xbad_alloc();
    return memory;
}

struct CallbackImplementation
{
    const CallbackOperations* operations;
    EntitlementCallback callback;
    std::allocator<CallbackImplementation> allocator;

    explicit CallbackImplementation(const EntitlementCallback& source) throw()
        : operations(&DAT_143046108), callback(source) {}
};

struct CallbackFunction
{
    void* inlineStorage[3];
    CallbackImplementation* implementation;

    void std_Func_class_Reset_2(const EntitlementCallback& callback);
};

void CallbackFunction::std_Func_class_Reset_2(const EntitlementCallback& callback)
{
    void* memory = AllocateCallback(sizeof(CallbackImplementation));
    implementation = new (memory) CallbackImplementation(callback);
}
}   // namespace f4m_1425ba570

// @f4 0x1425ba5f0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:516
namespace f4m_1425ba600 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern const unsigned char DAT_1430460c8[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// MemoryManager::Allocate / MemoryManager::UpdateInitState
void* MemoryManager_Allocate(__int64, int, int, bool);
void MemoryManager_UpdateInitState(__int64, __int64);

// The bound member function call: the wrapped pointer to member plus the fixed
// account pointer, followed by the bound placeholders of the call.
struct BoundAccountCall  // src: PDB 1.10.155
{
    __int64 offset;    // byte offset carried by the pointer to member
    __int64 thisAdjust; // pointer adjustor of the pointer to member
    __int64 target;    // the wrapped member function
    __int64 pad18;
    __int64 pad20;
    __int64 pad28;
    __int64 account;   // the fixed account the call is bound to
};

// The heap copy of the bound call, behind the functor vftable.  src: reasoned
struct CallFunctor
{
    void*          vftable;   // identifies the bound-call implementation
    __int64        offset;
    __int64        thisAdjust;
    __int64        target;
    __int64        pad20;
    __int64        pad28;
    __int64        pad30;
    __int64        account;
};

// A std::function whose implementation slot sits after the vftable and the
// small-object storage.
struct FuncClass
{
    char  pad[0x18];
    void* impl;
};

// Builds the callable object <_Val> into the function object.  src: PDB 1.10.155
void std_Func_class_Reset_3(FuncClass* function, const BoundAccountCall* call)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState((__int64)(void*)DAT_1438cc980, (__int64)(void*)&DAT_1438cce00);

    CallFunctor* impl = (CallFunctor*)MemoryManager_Allocate((__int64)(void*)DAT_1438cc980, 0x48, 0, false);
    if (!impl)
    {
        std::_Xbad_alloc();
        __debugbreak();
    }

    impl->vftable = (void*)DAT_1430460c8;
    impl->offset = call->offset;
    impl->thisAdjust = call->thisAdjust;
    impl->target = call->target;
    impl->account = call->account;
    function->impl = impl;
}
}   // namespace f4m_1425ba600

// @f4 0x1425ba680
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset<std::_Bind<1,void,std::_   functional:516
namespace f4m_1425ba690 {
// std_Func_class_Reset_4: builds the heap-allocated implementation object of a
// std::function<void(BNetResult, unsigned __int64, BNetResult*)> out of a
// bind object and stores it in the function object's _Impl slot.

extern int DAT_1438cce00;
extern int DAT_1438cc980;
extern void* DAT_143046048;

void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct BoundCall {
    void* function;    // +0x00
    void* object;      // +0x08
    void* reserved10;  // +0x10
    void* reserved18;  // +0x18
    void* argument;    // +0x20
};

struct CallImpl {
    void* vtable;      // +0x00
    void* function;    // +0x08
    void* object;      // +0x10
    void* reserved18;  // +0x18
    void* reserved20;  // +0x20
    void* argument;    // +0x28
    void* allocator;   // +0x30
};

struct FunctionObject {
    void* local00;     // +0x00
    void* local08;     // +0x08
    void* local10;     // +0x10
    void* impl;        // +0x18
};

void std_Func_class_Reset_4(FunctionObject* target, BoundCall* source)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallImpl* impl = (CallImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, false);
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143046048;
    impl->function = source->function;
    impl->object = source->object;
    impl->argument = source->argument;
    target->impl = impl;
}
}   // namespace f4m_1425ba690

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

// @f4 0x1425ba7a0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_1425ba7b0 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* DAT_143046108[];
    void MemoryManager_UpdateInitState(void* a, void* b);
    void* MemoryManager_Allocate(void* a, int sz, int b, int c);
}
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Node {
    const void** vptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20[2];
    uint64_t unk30;
    uint64_t unk38;
};

struct Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18[2];
    uint64_t unk28;
    uint64_t unk30;
};

struct Host {
    uint64_t unk00[3];
    Node* node;
};

void std_Func_class_Reset_alloc_2(Host* self, Src* src) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Node* n = (Node*)MemoryManager_Allocate(DAT_1438cc980, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = DAT_143046108;
    n->unk08 = src->unk00;
    n->unk10 = src->unk08;
    n->unk18 = src->unk10;
    n->unk38 = src->unk30;
    self->node = n;
}
}   // namespace f4m_1425ba7b0

// @f4 0x1425ba830
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:516
namespace f4m_1425ba840 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* DAT_1430460c8[];
    void MemoryManager_UpdateInitState(void* a, void* b);
    void* MemoryManager_Allocate(void* a, int sz, int b, int c);
}
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Node {
    const void** vptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20[2];
    uint64_t unk30;
    uint64_t unk38;
};

struct Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18[2];
    uint64_t unk28;
    uint64_t unk30;
};

struct Host {
    uint64_t unk00[3];
    Node* node;
};

void std_Func_class_Reset_alloc_3(Host* self, Src* src) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Node* n = (Node*)MemoryManager_Allocate(DAT_1438cc980, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = DAT_1430460c8;
    n->unk08 = src->unk00;
    n->unk10 = src->unk08;
    n->unk18 = src->unk10;
    n->unk38 = src->unk30;
    self->node = n;
}
}   // namespace f4m_1425ba840

// @f4 0x1425ba8c0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<std::_Bind<1,void,   functional:516
namespace f4m_1425ba8d0 {
struct MemoryManager;
struct EntitlementList;
struct CallbackOperations;
enum class BNetResult : int32_t;

struct AccountManager {};

typedef void (AccountManager::*AccountHandler)(BNetResult, uint64_t, BNetResult*);

struct AccountCallback
{
    AccountHandler handler;
    BNetResult* resultOutput;
    __declspec(align(8)) std::_Ph<2> requestId;
    __declspec(align(8)) std::_Ph<1> result;
    AccountManager* accountManager;

    AccountCallback(const AccountCallback& source) throw()
        : handler(source.handler),
          resultOutput(source.resultOutput), accountManager(source.accountManager) {}
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const CallbackOperations DAT_143046048;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateCallback(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    if (!memory)
        std::_Xbad_alloc();
    return memory;
}

struct CallbackImplementation
{
    const CallbackOperations* operations;
    AccountCallback callback;
    std::allocator<CallbackImplementation> allocator;

    explicit CallbackImplementation(const AccountCallback& source) throw()
        : operations(&DAT_143046048), callback(source) {}
};

struct CallbackFunction
{
    void* inlineStorage[3];
    CallbackImplementation* implementation;

    void std_Func_class_Reset_alloc_4(const AccountCallback& callback);
};

void CallbackFunction::std_Func_class_Reset_alloc_4(const AccountCallback& callback)
{
    void* memory = AllocateCallback(sizeof(CallbackImplementation));
    implementation = new (memory) CallbackImplementation(callback);
}
}   // namespace f4m_1425ba8d0

// @f4 0x1425ba950
// std::vector<int,bnet::_impl::StdAllocator<int> >::_Umove<int *>   vector:1557
namespace f4m_1425ba960 {
struct NonscalarPtrIteratorTag {};
struct WrappedAllocator {};

void* std_Uninit_move(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

// A std::vector instantiation (element type not recoverable from the copy).
class Vector_1425ba960
{
public:
    void* Ucopy(void* first, void* last, void* dest);
};

// src: reasoned name (std::vector::_Ucopy: uninitialized copy of [first, last) to dest with the vector's allocator)
void* Vector_1425ba960::Ucopy(void* first, void* last, void* dest)
{
    WrappedAllocator allocator;
    return std_Uninit_move(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_1425ba960

// @f4 0x1425ba980
// std::_Uninit_move<int *,int *,bnet::_impl::StdAllocator<int>,int>   xmemory:426
namespace f4m_1425ba990 {
namespace bnet {
namespace _impl {
template<class T> struct StdAllocator {
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef unsigned __int64 size_type;
    typedef __int64 difference_type;
    template<class U> struct rebind { typedef StdAllocator<U> other; };
    StdAllocator() {}
    template<class U> StdAllocator(const StdAllocator<U>&) {}
    T* allocate(unsigned __int64 n) { return (T*)::operator new(n * sizeof(T)); }
    void deallocate(T* p, unsigned __int64) { ::operator delete(p); }
    template<class U, class V> void construct(U* p, V&& v) { ::new((void*)p) U((V&&)v); }
    template<class U> void destroy(U* p) { p->~U(); }
};
}
}
// src: PC_PDB_2019 0x1425ba990
template int* std::_Uninit_move<int*, int*, bnet::_impl::StdAllocator<int>, int>(int*, int*, int*, std::_Wrap_alloc<bnet::_impl::StdAllocator<int> >&, int*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_1425ba990

// @f4 0x1425ba9c0
// std::_Uninit_move<int *,int *,bnet::_impl::StdAllocator<int>,int>   xmemory:448
namespace f4m_1425ba9d0 {
struct NonscalarPtrIteratorTag {};

void* std_Uninit_move(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_1425ba9d0(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_1425ba9d0

// @f4 0x1425ba9e0
// std::_Uninitialized_move<int *,int *,std::_Wrap_alloc<bnet::_impl::StdAllocator<int> > >   xmemory:471
namespace f4m_1425ba9f0 {
// Selects the scalar (memmove) implementation of the uninitialized move.  // src: PDB 1.10.155
struct ScalarPtrIteratorTag {};

// std::_Uninit_move<int *, int *, bnet::_impl::StdAllocator<int>, int>  // src: PDB 1.10.155
int *std_Uninit_move(int *first, int *last, int *dest, void *alloc,
    int *valueType, ScalarPtrIteratorTag tag);

// std::_Uninitialized_move<int *, int *, std::_Wrap_alloc<bnet::_impl::StdAllocator<int> > >  // src: PDB 1.10.155
int *std_Uninitialized_move(int *first, int *last, int *dest, void *alloc)
{
    return std_Uninit_move(first, last, dest, alloc, nullptr, ScalarPtrIteratorTag());
}
}   // namespace f4m_1425ba9f0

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

// @f4 0x1425bb410
// BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator>::BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1425bb420 {
struct BSTArrayHeapAllocator_FUN_141b10fd0 : BSTArrayHeapAllocator
{
    BSTArrayHeapAllocator_FUN_141b10fd0();
    ~BSTArrayHeapAllocator_FUN_141b10fd0();
};

struct BSTArrayBase_FUN_141b10d00 : BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00();
};

namespace BSPlatform
{
    class BSEntitlement;
}

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray();
};

// src: PC_PDB_2019 0x1425bb420
template <>
BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>::BSTArray()
{
}
}   // namespace f4m_1425bb420

// @f4 0x1425bb4b0
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>::Callback<bnet::UniquePtr<bnet::_impl::FixedV   callback.h:71
namespace f4m_1425bb4c0 {
extern "C" {
extern const char DAT_1430387b0[];
extern const char DAT_143038800[];
extern const char DAT_143038858[];
}

bool bnet_impl_OnAssertFail(const char* condition, const char* message, const char* file, const char* line);

struct HttpResponseString {
    size_t m_length;
    char m_buffer[1];
};

struct HttpResponseInfo {
    int m_status;
    int m_code;
    char pad0[8];
    HttpResponseString m_serverMessage;
    char pad1[0x200];
    HttpResponseString m_additionalInformation;
};

struct BaseCallback {
    BaseCallback() {}
    virtual ~BaseCallback();
};

struct ResultPtr {
    ResultPtr() : ptr(nullptr), deleter(nullptr) {}
    ~ResultPtr();

    void* ptr;
    void* deleter;
};

struct Callback : BaseCallback {
    __forceinline Callback(const Callback& other);
    virtual ~Callback();

    unsigned __int64 m_operationId;
    bool m_dataSet;
    ResultPtr m_data;
    __int64 m_error;
    HttpResponseInfo m_status;
};

Callback::Callback(const Callback& other) : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet), m_error(0)
{
    m_status.m_status = -1;
    m_status.m_code = -1;
    m_status.m_serverMessage.m_length = 0;
    m_status.m_serverMessage.m_buffer[0] = 0;
    m_status.m_additionalInformation.m_length = 0;
    m_status.m_additionalInformation.m_buffer[0] = 0;
    bool dataNotSet = (m_dataSet == 0);
    if (!dataNotSet) {
        if (bnet_impl_OnAssertFail(DAT_143038858, DAT_143038800, DAT_1430387b0, (const char*)0x48))
            __debugbreak();
    }
}

// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>::Callback  // src: PC_PDB_2019 0x1425bb4c0
Callback* __fastcall bnet_Callback_ctor(Callback* aThis, const Callback& other)
{
    aThis->Callback::Callback(other);
    return aThis;
}
}   // namespace f4m_1425bb4c0

// @f4 0x1425bb600
// bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>   callback.h:71
namespace f4m_1425bb610 {
// src: PC_PDB_2019 0x1425bb610
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *DAT_143045ee8;
bool bnet_impl_OnAssertFail(const char *expr, const char *a, const char *b, int line);

struct __declspec(novtable) CallbackBase_1425bb610 {
	__forceinline CallbackBase_1425bb610() {}
	virtual ~CallbackBase_1425bb610();
};

struct OwnedPtr_1425bb610 {
	void *ptr;
	void *deleter;
	OwnedPtr_1425bb610() : ptr(0), deleter(0) {}
	~OwnedPtr_1425bb610();
};

struct Http_1425bb610 {
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	Http_1425bb610()
	{
		http_30 = 0xffffffffffffffffull;
		http_40 = 0;
		http_48 = 0;
		http_250 = 0;
		http_258 = 0;
	}
};

struct CallbackStub_1425bb610 : CallbackBase_1425bb610 {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	OwnedPtr_1425bb610 owned;
	void *field_28;
	Http_1425bb610 http;

	CallbackStub_1425bb610(const CallbackStub_1425bb610 &other);
};

CallbackStub_1425bb610::CallbackStub_1425bb610(const CallbackStub_1425bb610 &other)
	: field_08(other.field_08), m_dataSet(other.m_dataSet), field_28(0)
{
	const bool data_ok = !m_dataSet;
	if (!data_ok) {
		if (bnet_impl_OnAssertFail(
			    "!m_dataSet",
			    "In Callback copy constructor: Copy construction only valid before the data is set.",
			    "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/Callback.h",
			    0x48))
			__debugbreak();
	}
}
}   // namespace f4m_1425bb610

// @f4 0x1425bb750
// bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>   callback.h:71
namespace f4m_1425bb760 {
// src: PC_PDB_2019 0x1425bb760
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *DAT_143045c98;
bool bnet_impl_OnAssertFail(const char *expr, const char *a, const char *b, int line);

struct __declspec(novtable) CallbackBase_1425bb760 {
	__forceinline CallbackBase_1425bb760() {}
	virtual ~CallbackBase_1425bb760();
};

struct OwnedPtr_1425bb760 {
	void *ptr;
	void *deleter;
	OwnedPtr_1425bb760() : ptr(0), deleter(0) {}
	~OwnedPtr_1425bb760();
};

struct Http_1425bb760 {
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	Http_1425bb760()
	{
		http_30 = 0xffffffffffffffffull;
		http_40 = 0;
		http_48 = 0;
		http_250 = 0;
		http_258 = 0;
	}
};

struct CallbackStub_1425bb760 : CallbackBase_1425bb760 {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	OwnedPtr_1425bb760 owned;
	void *field_28;
	Http_1425bb760 http;

	CallbackStub_1425bb760(const CallbackStub_1425bb760 &other);
};

CallbackStub_1425bb760::CallbackStub_1425bb760(const CallbackStub_1425bb760 &other)
	: field_08(other.field_08), m_dataSet(other.m_dataSet), field_28(0)
{
	const bool data_ok = !m_dataSet;
	if (!data_ok) {
		if (bnet_impl_OnAssertFail(
			    "!m_dataSet",
			    "In Callback copy constructor: Copy construction only valid before the data is set.",
			    "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/Callback.h",
			    0x48))
			__debugbreak();
	}
}
}   // namespace f4m_1425bb760

// @f4 0x1425bb840
// bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>   callback.h:81
namespace f4m_1425bb850 {
namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback();
};

class AccountResult;

enum BNetError : unsigned __int64
{
    kNoError = 0
};

template <class T>
class UniquePtr
{
public:
    UniquePtr() : m_ptr(nullptr), m_deleter(nullptr) {}
    ~UniquePtr();
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter)
    {
        other.m_ptr = nullptr;
        other.m_deleter = nullptr;
    }

private:
    T* m_ptr;
    void (*m_deleter)();
};

class AccountAuthenticationStatus
{
public:
    struct System
    {
        System();
        ~System();

        char reserved[600];
    };

private:
    System m_systems[5];
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback();
    Callback(Callback&& other);
    virtual ~Callback();

private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

// src: PC_PDB_2019 0x1425bb850
template <>
Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>::Callback(Callback&& other)
    : m_operationId(other.m_operationId),
      m_dataSet(other.m_dataSet),
      m_data(static_cast<UniquePtr<AccountResult>&&>(other.m_data)),
      m_error(other.m_error),
      m_status()
{
}
}
}   // namespace f4m_1425bb850

// @f4 0x1425bb8d0
// bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>   callback.h:71
namespace f4m_1425bb8e0 {
extern const char DAT_143038800[];
extern const char DAT_1430387b0[];
bool bnet_impl_OnAssertFail(const char* expression, const char* file, const char* function, unsigned int line);

namespace bnet {

class BaseCallback
{
public:
    virtual ~BaseCallback();
};

class AccountResult
{
};

template <class T>
class UniquePtr
{
public:
    ~UniquePtr();
    UniquePtr()
        : m_pointer(nullptr)
        , m_control(nullptr)
    {
    }

private:
    T* m_pointer;
    void* m_control;
};

enum BNetError : uint64_t { kNoError = 0 };

class AccountAuthenticationStatus
{
public:
    class System
    {
    public:
        System();
        ~System();

    private:
        unsigned char m_storage[0x258];
    };

    System m_systems[5];
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback(const Callback& other);
    virtual ~Callback();

private:
    uint64_t m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

// src: PC_PDB_2019 0x1425bb8e0
template <>
Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>::Callback(const Callback& other)
    : m_operationId(other.m_operationId)
    , m_dataSet(other.m_dataSet)
    , m_error(kNoError)
{
    const bool hasNoData = !m_dataSet;
    if (!hasNoData && bnet_impl_OnAssertFail("!m_dataSet", DAT_143038800, DAT_1430387b0, 0x48))
    {
        __debugbreak();
    }
}

}
}   // namespace f4m_1425bb8e0

// @f4 0x1425bb970
// bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>   callback.h:62
namespace f4m_1425bb980 {
namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback();
};

class AccountResult;

enum BNetError : unsigned __int64
{
    kNoError = 0
};

template <class T>
class UniquePtr
{
public:
    UniquePtr() : m_ptr(nullptr), m_deleter(nullptr) {}
    ~UniquePtr();

private:
    T* m_ptr;
    void (*m_deleter)();
};

class AccountAuthenticationStatus
{
public:
    struct System
    {
        System();
        ~System();

        char reserved[600];
    };

private:
    System m_systems[5];
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback();
    virtual ~Callback();

private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

// src: PC_PDB_2019 0x1425bb980
template <>
Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>::Callback()
    : m_operationId(0xffffffffffffffffULL), m_dataSet(false), m_data(), m_error(kNoError), m_status()
{
}
}
}   // namespace f4m_1425bb980

// @f4 0x1425bba30
// bnet::Callback<bool,bnet::HttpResponseInfo>::Callback<bool,bnet::HttpResponseInfo>   callback.h:71
namespace f4m_1425bba40 {
extern const char DAT_143038800[];
extern const char DAT_1430387b0[];
bool bnet_impl_OnAssertFail(const char* expression, const char* file, const char* function, unsigned int line);

namespace bnet {
class BaseCallback {
public:
    virtual ~BaseCallback();
};

enum BNetError : uint64_t { kNoError = 0 };

class ResponseText {
public:
    ResponseText() : allocation(nullptr) { inlineText[0] = '\0'; }

private:
    char* allocation;
    char inlineText[513];
};

class HttpResponseInfo {
public:
    HttpResponseInfo() : responseCode(-1) {}

private:
    int64_t responseCode;
    uint64_t bytesTransferred;
    ResponseText headers;
    ResponseText body;
};

template <class Data, class Status>
class Callback : public BaseCallback {
public:
    Callback(const Callback& other);
    virtual ~Callback();

private:
    uint64_t m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

// src: PC_PDB_2019 0x1425bba40
template <>
Callback<bool, HttpResponseInfo>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet), m_error(kNoError) {
    const bool hasNoData = !m_dataSet;
    if (!hasNoData && bnet_impl_OnAssertFail("!m_dataSet", DAT_143038800, DAT_1430387b0, 0x48)) {
        __debugbreak();
    }
}
}
}   // namespace f4m_1425bba40

// @f4 0x1425bbbc0
// bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSBNetAcc   callbackbind.h:41
namespace f4m_1425bbbd0 {
struct FUN_1425bbbd0_Object {
    void** vtable;
    uint8_t base[0x440];
    uint64_t first;
    uint64_t second;
};

void bnet_Callback_ctor_4(FUN_1425bbbd0_Object* object, const FUN_1425bbbd0_Object* other);

extern void* DAT_143045d28[];

// Copy constructor of the bound callback: copies the base and the two bound values.
FUN_1425bbbd0_Object* bnet_CallbackBind_ctor(FUN_1425bbbd0_Object* object, const FUN_1425bbbd0_Object* other)
{
    bnet_Callback_ctor_4(object, other);
    object->vtable = DAT_143045d28;
    object->first = other->first;
    object->second = other->second;
    return object;
}
}   // namespace f4m_1425bbbd0

// @f4 0x1425bbd00
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountM   callbackbind.h:41
namespace f4m_1425bbd10 {
extern "C" extern const void* DAT_143045e20[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_2(Obj* self, Obj* other) {
    bnet_Callback_ctor(self, other);
    self->vptr = DAT_143045e20;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_1425bbd10

// @f4 0x1425bbe40
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::CallbackBind<bnet::Callback<bnet::UniquePtr   callbackbind.h:41
namespace f4m_1425bbe50 {
extern "C" extern const void* DAT_143045f20[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_2(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_3(Obj* self, Obj* other) {
    bnet_Callback_ctor_2(self, other);
    self->vptr = DAT_143045f20;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_1425bbe50

// @f4 0x1425bbf80
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkin   callbackbind.h:41
namespace f4m_1425bbf90 {
extern "C" extern const void* DAT_143045cd0[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_3(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_4(Obj* self, Obj* other) {
    bnet_Callback_ctor_3(self, other);
    self->vptr = DAT_143045cd0;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_1425bbf90

// @f4 0x1425bbfd0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>,BSPlatform::BSBNetAccountManager>::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountRe   callbackbind.h:48
namespace f4m_1425bbfe0 {
extern "C" void bnet_Callback_ctor_5(void* self);
extern "C" void* DAT_143045b20;

struct CallbackBind_1425bbfe0 {
    void* vtable;
    uint8_t unk08[0xbe0];
    void* unkbe8;
    void* unkbf0;
};

extern "C" CallbackBind_1425bbfe0* bnet_CallbackBind_ctor_5(CallbackBind_1425bbfe0* self, CallbackBind_1425bbfe0* other)
{
    bnet_Callback_ctor_5(self);
    self->vtable = &DAT_143045b20;
    self->unkbe8 = other->unkbe8;
    self->unkbf0 = other->unkbf0;
    return self;
}
}   // namespace f4m_1425bbfe0

// @f4 0x1425bc020
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>,BSPlatform::BSBNetAccountManager>::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountRe   callbackbind.h:34
namespace f4m_1425bc030 {
namespace bnet
{
    class AccountResult;
    template<class T> class UniquePtr;
    enum AccountAuthenticationStatus : uint32_t;
}

class __single_inheritance AccountManager;
typedef void (AccountManager::*AccountCallback)(bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus);

struct AccountCallbackBinding
{
    const void* dispatch;
    std::aligned_storage<0xbe0, 8>::type callbackState;
    AccountManager* manager;
    AccountCallback callback;
};

extern const void* const DAT_143045b20[];
void bnet_Callback_ctor_6(AccountCallbackBinding* binding);

AccountCallbackBinding* bnet_CallbackBind_ctor_6(AccountCallbackBinding* binding, AccountManager* manager, AccountCallback callback)
{
    bnet_Callback_ctor_6(binding);
    binding->manager = manager;
    binding->dispatch = DAT_143045b20;
    binding->callback = callback;
    return binding;
}
}   // namespace f4m_1425bc030

// @f4 0x1425bc070
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>,BSPlatform::BSBNetAccountManager>::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountRe   callbackbind.h:41
namespace f4m_1425bc080 {
extern "C" void bnet_Callback_ctor_7(void* self);
extern "C" void* DAT_143045b20;

struct CallbackBind_1425bbfe0 {
    void* vtable;
    uint8_t unk08[0xbe0];
    void* unkbe8;
    void* unkbf0;
};

extern "C" CallbackBind_1425bbfe0* bnet_CallbackBind_ctor_7(CallbackBind_1425bbfe0* self, CallbackBind_1425bbfe0* other)
{
    bnet_Callback_ctor_7(self);
    self->vtable = &DAT_143045b20;
    self->unkbe8 = other->unkbe8;
    self->unkbf0 = other->unkbf0;
    return self;
}
}   // namespace f4m_1425bc080

// @f4 0x1425bc180
// bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>   callbackbind.h:41
namespace f4m_1425bc190 {
struct Object
{
	void** pVtable;
	char pad08[0x440];
	unsigned __int64 u448;
	unsigned __int64 u450;
};

struct Source
{
	char pad00[0x448];
	unsigned __int64 u448;
	unsigned __int64 u450;
};

void bnet_Callback_ctor_8(Object* apThis, Source* apOther);
extern void* DAT_143045c38[];

Object* bnet_CallbackBind_ctor_8(Object* apThis, Source* apOther)
{
	bnet_Callback_ctor_8(apThis, apOther);
	apThis->pVtable = DAT_143045c38;
	apThis->u448 = apOther->u448;
	apThis->u450 = apOther->u450;
	return apThis;
}
}   // namespace f4m_1425bc190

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

// @f4 0x1425bc230
// bnet::_impl::FixedString<1024,1,1,bnet::_impl::StdAllocator<char> >::FixedString<1024,1,1,bnet::_impl::StdAllocator<char> >   fixedstring.h:60
namespace f4m_1425bc240 {
void detail_FixedString_ctor(void* apThis);

void* impl_FixedString_ctor(void* apThis)
{
	detail_FixedString_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1425bc240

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

// @f4 0x1425bc620
// bnet::UniquePtr<bnet::SteamExternalAuthInfo>::UniquePtr<bnet::SteamExternalAuthInfo>   uniqueptrfactory.h:89
namespace f4m_1425bc630 {
// Reports a failed assertion; returns true when the debugger should break.
bool bnet_impl_OnAssertFail(const char* condition, const char* message, const char* file, int line);

// Frees the object a unique pointer owns.
typedef void (*UniquePtrDeleter)(void* object);

// Owning pointer with a deleter function.
struct UniquePtr {
    UniquePtr* bnet_UniquePtr_ctor(void* ptr, UniquePtrDeleter deleter);

    void* m_ptr;
    UniquePtrDeleter m_deleter;
};

// Takes ownership of ptr; a non-null pointer needs a deleter.
UniquePtr* UniquePtr::bnet_UniquePtr_ctor(void* ptr, UniquePtrDeleter deleter)
{
    m_ptr = ptr;
    m_deleter = deleter;
    if (!(m_ptr == nullptr || m_deleter != nullptr)) {
        if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer",
                          "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\impl/memory/UniquePtrFactory.h", 90))
            __debugbreak();
    }
    return this;
}
}   // namespace f4m_1425bc630

// @f4 0x1425bc760
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpR   uniqueptrfactory.h:89
namespace f4m_1425bc770 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_2(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && bnet_impl_OnAssertFail(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425bc770

// @f4 0x1425bc7b0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>,BSPlatform   uniqueptrfactory.h:89
namespace f4m_1425bc7c0 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_3(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && bnet_impl_OnAssertFail(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425bc7c0

// @f4 0x1425bc800
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >::UniquePtr<bnet::CallbackB   uniqueptrfactory.h:89
namespace f4m_1425bc810 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_4(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && bnet_impl_OnAssertFail(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425bc810

// @f4 0x1425bc850
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >::UniquePtr<bnet::CallbackBind<bnet::Callback<b   uniqueptrfactory.h:89
namespace f4m_1425bc860 {
struct OwnedPointer
{
    void *pointer;
    void *deleter;
};

extern char DAT_143038420;
bool bnet_impl_OnAssertFail(const char *condition, const char *message, const char *file, int line);

OwnedPointer *bnet_UniquePtr_ctor_5(OwnedPointer *owner, void *pointer, void *deleter)
{
    owner->pointer = pointer;
    owner->deleter = deleter;
    if (pointer && !deleter) {
        if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", &DAT_143038420, 90))
            __debugbreak();
    }
    return owner;
}
}   // namespace f4m_1425bc860

// @f4 0x1425bc8a0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>,BSPlatform::BSBNetAccountManager> >::UniquePtr<bnet::CallbackBind<bnet::Callba   uniqueptrfactory.h:89
namespace f4m_1425bc8b0 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_6(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && bnet_impl_OnAssertFail(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425bc8b0

// @f4 0x1425bc8f0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >::UniquePtr<bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform:   uniqueptrfactory.h:89
namespace f4m_1425bc900 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_7(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && bnet_impl_OnAssertFail(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425bc900

// @f4 0x1425bcdd0
// std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   xmemory0:569
namespace f4m_1425f45d0 {
void* std_allocator_ctor(void* value)
{
    return value;
}
}   // namespace f4m_1425f45d0

// @f4 0x1425bcde0
// std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   xmemory0:565
namespace f4m_1425f45e0 {
void* std_allocator_ctor_2(void* value)
{
    return value;
}
}   // namespace f4m_1425f45e0

// @f4 0x1425bcdf0
// std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   xmemory0:569
namespace f4m_1425f45f0 {
// Returns its argument unchanged.
void* std_allocator_ctor_3(void* object)
{
    return object;
}
}   // namespace f4m_1425f45f0

// @f4 0x1425bce00
// std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   xmemory0:565
namespace f4m_1425f4600 {
// Returns the value it is given unchanged.
void* std_allocator_ctor_4(void* value)
{
    return value;
}
}   // namespace f4m_1425f4600

// @f4 0x1425bce10
// std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >::allocato   xmemory0:569
namespace f4m_1425f4610 {
void* std_allocator_ctor_5(void* value)
{
    return value;
}
}   // namespace f4m_1425f4610

// @f4 0x1425bce20
// std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >::allocato   xmemory0:565
namespace f4m_1425f4620 {
void* std_allocator_ctor_6(void* value)
{
    return value;
}
}   // namespace f4m_1425f4620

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

// @f4 0x1425bcef0
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigne   functional:661
namespace f4m_1425bcf00 {
// src: PC_PDB_2019 0x1425bcf00

// The callable holder base of the standard function wrapper.
class FuncBase
{
public:
    ~FuncBase();
};

class Function : public FuncBase
{
public:
    Function(Function&& other);
    ~Function();

private:
    unsigned char m_unknown[0x28]; // 0x00: the stored callable
};

// Takes the other wrapper's callable over.
extern void std_Func_class_Resetm(void* pThis, void* pOther);

Function::Function(Function&& other)
{
    std_Func_class_Resetm(this, &other);
}
}   // namespace f4m_1425bcf00

// @f4 0x1425bd2a0
// bnet::AccountAuthenticationStatus::AccountAuthenticationStatus   accountauthenticationstatus.h:94
namespace f4m_1425bd2b0 {
void AccountAuthenticationStatus_System_ctor();
void AccountAuthenticationStatus_System_dtor();
void eh_vector_constructor_iterator(void*, uint32_t, uint32_t, void (*)(), void (*)());

void* bnet_AccountAuthenticationStatus_ctor(void* object)
{
    eh_vector_constructor_iterator(object, 600, 5, AccountAuthenticationStatus_System_ctor, AccountAuthenticationStatus_System_dtor);
    return object;
}
}   // namespace f4m_1425bd2b0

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

// @f4 0x1425bd3d0
// BSPlatform::BSEntitlement::BSEntitlement
namespace f4m_1425bd3e0 {
class DynamicMemoryManagementPol {};

template <typename CharT, int Size, typename Policy>
class BSStringT {
public:
    char* data;
    uint16_t dataLen;
    uint16_t bufLen;

    BSStringT(const BSStringT& other) : data(0), dataLen(0), bufLen(0) {
        Set(other.data ? other.data : "", 0);
    }
    ~BSStringT();
    bool Set(const char* str, uint64_t maxLen);
};

namespace BSPlatform {

class BSEntitlement {
public:
    enum Status {
        kStatus_None = 0
    };

    int iEntitlementId;
    int iMappingId;
    Status eStatus;
    BSStringT<char, -1, DynamicMemoryManagementPol> sName;
    BSStringT<char, -1, DynamicMemoryManagementPol> sDescription;

    // src: PC_PDB_2019 0x1425bd3e0
    BSEntitlement(BSEntitlement const& __that);
};

BSEntitlement::BSEntitlement(BSEntitlement const& __that)
    : iEntitlementId(__that.iEntitlementId)
    , iMappingId(__that.iMappingId)
    , eStatus(__that.eStatus)
    , sName(__that.sName)
    , sDescription(__that.sDescription) {}

}
}   // namespace f4m_1425bd3e0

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

// @f4 0x1425bd7c0
// BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator>::~BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1425bd7d0 {
// src: PC_PDB_2019 0x1425bd7d0
// BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>::~BSTArray() (BSPlatform/BSBNetAccountManager.cpp):
// destroys the entitlements, frees the heap block, then the BSTArrayBase and allocator parts.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

namespace BSPlatform
{
    // src: PC_PDB_2019 (BSPlatform::BSEntitlement, 0x30 bytes, out-of-line destructor)
    class BSEntitlement
    {
    public:
        ~BSEntitlement();

        char unk00[0x30];
    };
}

// The allocator and count parts with their (out-of-line) destructors, so the array's destructor unwinds them.
template <class Allocator>
struct BSTArrayAllocatorPart;

template <>
struct BSTArrayAllocatorPart<BSTArrayHeapAllocator> : public BSTArrayHeapAllocator
{
    ~BSTArrayAllocatorPart() { BSTArrayHeapAllocator_dtor(this); }
};

struct BSTArrayBasePart : public BSTArrayBase
{
    ~BSTArrayBasePart() { BSTArrayBase_dtor(this); }
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public BSTArrayAllocatorPart<Allocator>, public BSTArrayBasePart
{
public:
    ~BSTArray()
    {
        if (this->data) {
            unsigned int count = this->size;
            T* items = (T*)this->data;
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
    }
};

template class BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>;
}   // namespace f4m_1425bd7d0

// @f4 0x1425bd850
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>::~Callback<bnet::UniquePtr<bnet::_impl::Fixed   callback.h:107
namespace f4m_1425bd860 {
namespace bnet {
class HttpResponseInfo { public: char unk[0x428]; };
class LegalDocument;
namespace _impl {
template <class T> class StdAllocator {};
template <class T, int N, int G, class A> class FixedVector {};
}
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);
    ~UniquePtr() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
    T* m_ptr;
    Deleter m_deleter;
};
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    uint64_t m_operationId;   // 08
};
template <class T, class S>
class Callback : public BaseCallback {
public:
    virtual ~Callback();
    bool m_dataSet;     // 10
    T m_data;           // 18
    uint64_t m_error;   // 28
    S m_status;         // 30
};
}

typedef bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >, bnet::HttpResponseInfo> LegalCallback;

// src: PC_PDB_2019 0x1425bd860
template <>
LegalCallback::~Callback() {
}
}   // namespace f4m_1425bd860

// @f4 0x1425bd8a0
// bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>::~Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo   callback.h:107
namespace f4m_1425bd8b0 {
struct CallbackBase_1425bd8b0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425bd8b0() {}
};

struct Callback_1425bd8b0 : public CallbackBase_1425bd8b0 {
    virtual ~Callback_1425bd8b0();
};

// src: PC_PDB_2019 0x1425bd8b0
Callback_1425bd8b0::~Callback_1425bd8b0() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425bd8b0

// @f4 0x1425bd8f0
// bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>::~Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>   callback.h:107
namespace f4m_1425bd900 {
struct CallbackBase_1425bd900 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425bd900() {}
};

struct Callback_1425bd900 : public CallbackBase_1425bd900 {
    virtual ~Callback_1425bd900();
};

// src: PC_PDB_2019 0x1425bd900
Callback_1425bd900::~Callback_1425bd900() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425bd900

// @f4 0x1425bd940
// bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>::~Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>   callback.h:107
namespace f4m_1425bd950 {

class AccountResult;

class BaseCallback
{
public:
    virtual ~BaseCallback() {}

    unsigned __int64 m_operationId;
    bool m_dataSet;
};

class CallbackStatus
{
public:
    char m_data[0x258];
};

// destroys the elements of an array, last one first
void eh_vector_destructor_iterator(void* base, unsigned __int64 size, int count, void (*dtor)(void*));
void AccountAuthenticationStatus_System_dtor(void* status);

class CallbackState : public BaseCallback
{
public:
    virtual ~CallbackState()
    {
        eh_vector_destructor_iterator(m_status, sizeof(CallbackStatus), 5, AccountAuthenticationStatus_System_dtor);
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = nullptr;
    }

    AccountResult* m_ptr;
    void (*m_deleter)(AccountResult*);
    unsigned __int64 m_error;
    CallbackStatus m_status[5];
};

// src: PC_PDB_2019 0x1425bd950
void bnet_Callback_dtor(CallbackState* self)
{
    self->CallbackState::~CallbackState();
}

}   // namespace f4m_1425bd950

// @f4 0x1425bd9c0
// bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::~CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSBNetAc   callbackbind.h:52
namespace f4m_1425bd9d0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_CallbackBind_dtor(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425bd9d0

// @f4 0x1425bd9d0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountM   callbackbind.h:52
namespace f4m_1425bd9e0 {
namespace bnet {
class HttpResponseInfo { public: char unk[0x428]; };
class LegalDocument;
namespace _impl {
template <class T> class StdAllocator {};
template <class T, int N, int G, class A> class FixedVector {};
}
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);
    ~UniquePtr() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
    T* m_ptr;
    Deleter m_deleter;
};
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    uint64_t m_operationId;   // 08
};
template <class T, class S>
class Callback : public BaseCallback {
public:
    virtual ~Callback() {}
    bool m_dataSet;     // 10
    T m_data;           // 18
    uint64_t m_error;   // 28
    S m_status;         // 30
};
}

namespace BSPlatform { class BSBNetAccountManager; }
namespace bnet {
template <class CB, class L>
class CallbackBind : public CB {
public:
    virtual ~CallbackBind();
    L* m_listener;
};
}
typedef bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >, bnet::HttpResponseInfo> LegalCallback;
typedef bnet::CallbackBind<LegalCallback, BSPlatform::BSBNetAccountManager> LegalCallbackBind;

// src: PC_PDB_2019 0x1425bd9e0
template <>
LegalCallbackBind::~CallbackBind() {
}
}   // namespace f4m_1425bd9e0

// @f4 0x1425bda20
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::~CallbackBind<bnet::Callback<bnet::UniquePt   callbackbind.h:52
namespace f4m_1425bda30 {
struct CallbackBase_1425bda30 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425bda30() {}
};

struct Callback_1425bda30 : public CallbackBase_1425bda30 {
    virtual ~Callback_1425bda30();
};

// src: PC_PDB_2019 0x1425bda30
Callback_1425bda30::~Callback_1425bda30() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425bda30

// @f4 0x1425bda70
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::~CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountLinki   callbackbind.h:52
namespace f4m_1425bda80 {
namespace bnet {
class HttpResponseInfo { public: char unk[0x428]; };
class LegalDocument;
namespace _impl {
template <class T> class StdAllocator {};
template <class T, int N, int G, class A> class FixedVector {};
}
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);
    ~UniquePtr() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
    T* m_ptr;
    Deleter m_deleter;
};
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    uint64_t m_operationId;   // 08
};
template <class T, class S>
class Callback : public BaseCallback {
public:
    virtual ~Callback() {}
    bool m_dataSet;     // 10
    T m_data;           // 18
    uint64_t m_error;   // 28
    S m_status;         // 30
};
}

namespace BSPlatform { class BSBNetAccountManager; }
namespace bnet {
template <class CB, class L>
class CallbackBind : public CB {
public:
    virtual ~CallbackBind();
    L* m_listener;
};
}
namespace bnet { class AccountLinkingResult; }
typedef bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>, bnet::HttpResponseInfo> LegalCallback;
typedef bnet::CallbackBind<LegalCallback, BSPlatform::BSBNetAccountManager> LegalCallbackBind;

// src: PC_PDB_2019 0x1425bda80
template <>
LegalCallbackBind::~CallbackBind() {
}
}   // namespace f4m_1425bda80

// @f4 0x1425bdac0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>,BSPlatform::BSBNetAccountManager>::~CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountR   callbackbind.h:52
namespace f4m_1425bdad0 {
namespace BSPlatform { class BSBNetAccountManager; }

namespace bnet {
class AccountResult;
template <class T> class UniquePtr;

class AccountAuthenticationStatus
{
public:
    class System
    {
    public:
        ~System();
        char data[0x258];
    };
};

struct CleanupHolder
{
    void* m_obj;                // 0x18
    void (*m_fct)(void*);       // 0x20
    ~CleanupHolder()
    {
        if (m_fct)
            m_fct(m_obj);
        m_obj = 0;
    }
};

class BaseCallback
{
public:
    virtual ~BaseCallback() throw() {}
};

template <class R, class A> class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}

    char pad08[0x18 - 0x08];
    CleanupHolder cleanup;      // 0x18
    char pad28[0x30 - 0x28];
    AccountAuthenticationStatus::System systems[5];    // 0x30
};

template <class C, class L> class CallbackBind : public C
{
public:
    virtual ~CallbackBind();
    L* m_listener;
    void* m_fct;
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus>, BSPlatform::BSBNetAccountManager> AccountCallbackBind;

// src: PC_PDB_2019 0x1425bdad0
template <>
bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus>, BSPlatform::BSBNetAccountManager>::~CallbackBind()
{
}
}   // namespace f4m_1425bdad0

// @f4 0x1425bdb30
// bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::~CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>   callbackbind.h:52
namespace f4m_1425bdb40 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_CallbackBind_dtor_2(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425bdb40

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

// @f4 0x1425bdc50
// bnet::UniquePtr<bnet::ExternalAuthInfo>::~UniquePtr<bnet::ExternalAuthInfo>   uniqueptr.h:53
namespace f4m_1425bdc60 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdc60

// @f4 0x1425bdc90
// bnet::UniquePtr<bnet::SteamExternalAuthInfo>::~UniquePtr<bnet::SteamExternalAuthInfo>   uniqueptr.h:53
namespace f4m_1425bdca0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_2(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdca0

// @f4 0x1425bdcd0
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo> >::~UniquePtr<bnet::Callback<   uniqueptr.h:53
namespace f4m_1425bdce0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_3(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdce0

// @f4 0x1425bdd10
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo> >::~UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlemen   uniqueptr.h:53
namespace f4m_1425bdd20 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_4(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdd20

// @f4 0x1425bdd50
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo> >::~UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo> >   uniqueptr.h:53
namespace f4m_1425bdd60 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_5(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdd60

// @f4 0x1425bdd90
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus> >::~UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStat   uniqueptr.h:53
namespace f4m_1425bdda0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_6(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdda0

// @f4 0x1425bddd0
// bnet::UniquePtr<bnet::Callback<bool,bnet::HttpResponseInfo> >::~UniquePtr<bnet::Callback<bool,bnet::HttpResponseInfo> >   uniqueptr.h:53
namespace f4m_1425bdde0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_7(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdde0

// @f4 0x1425bde10
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >::~UniquePtr<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::Http   uniqueptr.h:53
namespace f4m_1425bde20 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_8(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bde20

// @f4 0x1425bde50
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>,BSPlatform   uniqueptr.h:53
namespace f4m_1425bde60 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_9(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bde60

// @f4 0x1425bde90
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >::~UniquePtr<bnet::Callback   uniqueptr.h:53
namespace f4m_1425bdea0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_10(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdea0

// @f4 0x1425bded0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >::~UniquePtr<bnet::CallbackBind<bnet::Callback<   uniqueptr.h:53
namespace f4m_1425bdee0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_11(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdee0

// @f4 0x1425bdf10
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>,BSPlatform::BSBNetAccountManager> >::~UniquePtr<bnet::CallbackBind<bnet::Callb   uniqueptr.h:53
namespace f4m_1425bdf20 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_12(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdf20

// @f4 0x1425bdf50
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >::~UniquePtr<bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform   uniqueptr.h:53
namespace f4m_1425bdf60 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_13(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdf60

// @f4 0x1425bdf90
// bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >::~UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocat   uniqueptr.h:53
namespace f4m_1425bdfa0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_14(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdfa0

// @f4 0x1425bdfd0
// bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >::~UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >   uniqueptr.h:53
namespace f4m_1425bdfe0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_15(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdfe0

// @f4 0x1425be010
// bnet::UniquePtr<bnet::AccountLinkingResult>::~UniquePtr<bnet::AccountLinkingResult>   uniqueptr.h:53
namespace f4m_1425be020 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_16(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425be020

// @f4 0x1425be050
// bnet::UniquePtr<bnet::AccountResult>::~UniquePtr<bnet::AccountResult>   uniqueptr.h:53
namespace f4m_1425be060 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_17(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425be060

// @f4 0x1425be090
// bnet::UniquePtr<bnet::User>::~UniquePtr<bnet::User>   uniqueptr.h:53
namespace f4m_1425be0a0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_18(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425be0a0

// @f4 0x1425be100
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,enum BS   functional:516
namespace f4m_1425be110 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1425be110

// @f4 0x1425be170
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *)>::~function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *)>   functional:637
namespace f4m_1425be180 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor();
};

void ObjectStub::std_function_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1425be180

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

// @f4 0x1425be200
// bnet::AccountAuthenticationStatus::~AccountAuthenticationStatus
namespace f4m_1425be210 {
void AccountAuthenticationStatus_System_dtor();
void eh_vector_destructor_iterator(void*, int, int, void (*)());

void bnet_AccountAuthenticationStatus_dtor(void* apArg1)
{
    eh_vector_destructor_iterator(apArg1, 0x258, 5, AccountAuthenticationStatus_System_dtor);
}
}   // namespace f4m_1425be210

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

// @f4 0x1425be2f0
// BSPlatform::BSEntitlement::~BSEntitlement
namespace f4m_1425be300 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

struct BSStringT
{
    ~BSStringT()
    {
        char* p = pString;
        if (p)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
            pString = 0;
        }
    }
    char* pString;
    uint16_t sLen;
};

namespace BSPlatform {

class BSEntitlement
{
public:
    ~BSEntitlement();

    int iEntitlementId;     // 0x00
    int iMappingId;         // 0x04
    int eStatus;            // 0x08
    int pad0c;
    BSStringT sName;        // 0x10
    BSStringT sDescription; // 0x20
};

// src: PC_PDB_2019 0x1425be300
BSEntitlement::~BSEntitlement()
{
}

}
}   // namespace f4m_1425be300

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

// @f4 0x1425be4e0
// bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >::operator=   uniqueptr.h:212
namespace f4m_1425be4f0 {
struct CallbackOwnedPointer1425be4f0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425be4f0* MoveCallbackOwnedPointer_1425be4f0(CallbackOwnedPointer1425be4f0* destination, CallbackOwnedPointer1425be4f0* source)
{
    const CallbackOwnedPointer1425be4f0::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425be4f0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425be4f0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425be4f0

// @f4 0x1425be550
// bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >::operator=   uniqueptr.h:212
namespace f4m_1425be560 {
struct CallbackOwnedPointer1425be560 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425be560* MoveCallbackOwnedPointer_1425be560(CallbackOwnedPointer1425be560* destination, CallbackOwnedPointer1425be560* source)
{
    const CallbackOwnedPointer1425be560::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425be560::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425be560::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425be560

// @f4 0x1425be5c0
// bnet::UniquePtr<bnet::AccountLinkingResult>::operator=   uniqueptr.h:212
namespace f4m_1425be5d0 {
struct CallbackOwnedPointer1425be5d0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425be5d0* MoveCallbackOwnedPointer_1425be5d0(CallbackOwnedPointer1425be5d0* destination, CallbackOwnedPointer1425be5d0* source)
{
    const CallbackOwnedPointer1425be5d0::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425be5d0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425be5d0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425be5d0

// @f4 0x1425be630
// bnet::UniquePtr<bnet::AccountResult>::operator=   uniqueptr.h:212
namespace f4m_1425be640 {
struct CallbackOwnedPointer1425be640 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425be640* MoveCallbackOwnedPointer_1425be640(CallbackOwnedPointer1425be640* destination, CallbackOwnedPointer1425be640* source)
{
    const CallbackOwnedPointer1425be640::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425be640::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425be640::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425be640

// @f4 0x1425be6a0
// bnet::UniquePtr<bnet::User>::operator=   uniqueptr.h:212
namespace f4m_1425be6b0 {
struct CallbackOwnedPointer1425be6b0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425be6b0* MoveCallbackOwnedPointer_1425be6b0(CallbackOwnedPointer1425be6b0* destination, CallbackOwnedPointer1425be6b0* source)
{
    const CallbackOwnedPointer1425be6b0::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425be6b0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425be6b0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425be6b0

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

// @f4 0x1425be900
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_1425be910 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apA, void* apB);
};

void std_Func_class_op_call(char* apThis, int aiA, void* apB)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2(&aiA, &apB);
}
}   // namespace f4m_1425be910

// @f4 0x1425be940
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:516
namespace f4m_1425be950 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apA, void* apB);
};

void std_Func_class_op_call_2(char* apThis, int aiA, void* apB)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2(&aiA, &apB);
}
}   // namespace f4m_1425be950

// @f4 0x1425be980
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:516
namespace f4m_1425be990 {
namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_function_call(); }
struct Impl { virtual void v0(); virtual void v1(); virtual void call(int* a, unsigned long long* b, const char** c, const char** d); };
struct FuncClass
{
    char unk00[0x18];
    Impl* _Impl;
    void std_Func_class_op_call_3(int r, unsigned long long v1, const char* v2, const char* v3) const;
};
// src: PC_PDB_2019 0x1425be990
void FuncClass::std_Func_class_op_call_3(int r, unsigned long long v1, const char* v2, const char* v3) const
{
    if (_Impl == 0)
        std::_Xbad_function_call();
    _Impl->call(&r, &v1, &v2, &v3);
}
}   // namespace f4m_1425be990

// @f4 0x1425be9d0
// std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> const &,enum BSPlatform::BNetRe   functional:1269
namespace f4m_1425be9e0 {
extern "C" void std_Pmf_wrap_op_call(void* self, void* a2, uint32_t a3, void* a4, void* a5, void* a6, void* a7)
{
    typedef void (*Fn)(void*, uint32_t, void*, void*, void*, void*);
    Fn fn = *reinterpret_cast<Fn*>(self);
    fn(a2, a3, a4, a5, a6, a7);
}
}   // namespace f4m_1425be9e0

// @f4 0x1425bea20
// std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &,enum BSPlatform::BNet   functional:1269
namespace f4m_1425bea30 {
extern "C" void std_Pmf_wrap_op_call_2(void* self, void* a2, uint32_t a3, void* a4, void* a5, void* a6, void* a7)
{
    typedef void (*Fn)(void*, uint32_t, void*, void*, void*, void*);
    Fn fn = *reinterpret_cast<Fn*>(self);
    fn(a2, a3, a4, a5, a6, a7);
}
}   // namespace f4m_1425bea30

// @f4 0x1425bea70
// std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNetResult *),void,BSPlatform::BSBNetAccountManager,enum BSPlatform::BNe   functional:1269
namespace f4m_1425bea80 {
struct Dispatcher
{
    void (*invoke)(void* context, uint32_t value, void* data, void* extra);
};

void std_Pmf_wrap_op_call_3(Dispatcher* object, void* context, uint32_t value, void* data, void* extra)
{
    object->invoke(context, value, data, extra);
}
}   // namespace f4m_1425bea80

// @f4 0x1425beaa0
// bnet::_impl::_detail::FixedString<char,1024,1,1,bnet::_impl::StdAllocator<char> >::operator+=   fixedstring.h:189
namespace f4m_1425beab0 {
void detail_FixedString_Append_3(void* apThis);

void* detail_FixedString_op_add(void* apThis)
{
	detail_FixedString_Append_3(apThis);
	return apThis;
}
}   // namespace f4m_1425beab0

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

// @f4 0x1425beb80
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>::`scalar deleting destructor'
namespace f4m_1425beb90 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_1425beb90 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425beb90() {}
};

struct Callback_1425beb90 : public CallbackBase_1425beb90 {
    virtual ~Callback_1425beb90() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425beb90
void* scalar_dtor_1425beb90(Callback_1425beb90* p, unsigned int flags) {
    p->Callback_1425beb90::~Callback_1425beb90();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425beb90

// @f4 0x1425bec10
// bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>::`scalar deleting destructor'
namespace f4m_1425bec20 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_1425bec20 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425bec20() {}
};

struct Callback_1425bec20 : public CallbackBase_1425bec20 {
    virtual ~Callback_1425bec20() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425bec20
void* scalar_dtor_1425bec20(Callback_1425bec20* p, unsigned int flags) {
    p->Callback_1425bec20::~Callback_1425bec20();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425bec20

// @f4 0x1425beca0
// bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>::`scalar deleting destructor'
namespace f4m_1425becb0 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_1425becb0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425becb0() {}
};

struct Callback_1425becb0 : public CallbackBase_1425becb0 {
    virtual ~Callback_1425becb0() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425becb0
void* scalar_dtor_1425becb0(Callback_1425becb0* p, unsigned int flags) {
    p->Callback_1425becb0::~Callback_1425becb0();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425becb0

// @f4 0x1425bed30
// bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>::`scalar deleting destructor'
namespace f4m_1425bed40 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

namespace bnet {

enum BNetError { BNetError_None };

class AccountResult;

template <class T>
class UniquePtr
{
public:
    ~UniquePtr()
    {
        if (deleter)
            deleter(ptr);
        ptr = 0;
    }

    T* ptr;                 // 0x00
    void (*deleter)(T*);    // 0x08
};

class AccountAuthenticationStatus
{
public:
    class System
    {
    public:
        ~System();
        uint64_t data[0x258 / 8];
    };

    System systems[5];
};

class BaseCallback
{
public:
    virtual ~BaseCallback() {}

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}

    void* bnet_Callback_scalar_deleting_destructor(uint32_t flags);

    R m_data;                   // 0x18
    BNetError m_error;          // 0x28
    A m_status;                 // 0x30
};

template class Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>;

}

// src: PC_PDB_2019 0x1425bed40
template <class R, class A>
void* bnet::Callback<R, A>::bnet_Callback_scalar_deleting_destructor(uint32_t flags)
{
    this->Callback<R, A>::~Callback();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1425bed40

// @f4 0x1425bede0
// bnet::Callback<bool,bnet::HttpResponseInfo>::`scalar deleting destructor'
namespace f4m_1425bedf0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143038348[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* bnet_Callback_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_143038348;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425bedf0

// @f4 0x1425bee30
// bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::`scalar deleting destructor'
namespace f4m_1425bee40 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143038348[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* bnet_CallbackBind_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_143038348;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425bee40

// @f4 0x1425bee80
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountM
namespace f4m_1425bee90 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_1425bee90 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425bee90() {}
};

struct Callback_1425bee90 : public CallbackBase_1425bee90 {
    virtual ~Callback_1425bee90() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425bee90
void* scalar_dtor_1425bee90(Callback_1425bee90* p, unsigned int flags) {
    p->Callback_1425bee90::~Callback_1425bee90();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425bee90

// @f4 0x1425bef10
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::`scalar deleting destructor'
namespace f4m_1425bef20 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_1425bef20 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425bef20() {}
};

struct Callback_1425bef20 : public CallbackBase_1425bef20 {
    virtual ~Callback_1425bef20() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425bef20
void* scalar_dtor_1425bef20(Callback_1425bef20* p, unsigned int flags) {
    p->Callback_1425bef20::~Callback_1425bef20();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425bef20

// @f4 0x1425befa0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::`scalar deleting destructor'
namespace f4m_1425befb0 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_1425befb0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425befb0() {}
};

struct Callback_1425befb0 : public CallbackBase_1425befb0 {
    virtual ~Callback_1425befb0() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425befb0
void* scalar_dtor_1425befb0(Callback_1425befb0* p, unsigned int flags) {
    p->Callback_1425befb0::~Callback_1425befb0();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425befb0

// @f4 0x1425bf030
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>,BSPlatform::BSBNetAccountManager>::`scalar deleting destructor'
namespace f4m_1425bf040 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

namespace bnet {

enum BNetError { BNetError_None };

class AccountResult;

template <class T>
class UniquePtr
{
public:
    ~UniquePtr()
    {
        if (deleter)
            deleter(ptr);
        ptr = 0;
    }

    T* ptr;                 // 0x00
    void (*deleter)(T*);    // 0x08
};

class AccountAuthenticationStatus
{
public:
    class System
    {
    public:
        ~System();
        uint64_t data[0x258 / 8];
    };

    System systems[5];
};

class BaseCallback
{
public:
    virtual ~BaseCallback() {}

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}

    void* bnet_CallbackBind_scalar_deleting_destructor_2(uint32_t flags);

    R m_data;                   // 0x18
    BNetError m_error;          // 0x28
    A m_status;                 // 0x30
};

template class Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>;

}

// src: PC_PDB_2019 0x1425bed40
template <class R, class A>
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>,BSPlatform::BSBNetAccountManager>::`scalar deleting de in the 2019 PC symbols; placeholder name kept (deleting destructor with 1 parameters)
void* bnet::Callback<R, A>::bnet_CallbackBind_scalar_deleting_destructor_2(uint32_t flags)
{
    this->Callback<R, A>::~Callback();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1425bf040

// @f4 0x1425bf0e0
// bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::`scalar deleting destructor'
namespace f4m_1425bf0f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143038348[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* bnet_CallbackBind_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    *self = DAT_143038348;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425bf0f0

// @f4 0x1425bf130
// std::_Func_base<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Ni
namespace f4m_1425bf140 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143046008[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_143046008;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425bf140

// @f4 0x1425bf180
// std::_Func_base<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_
namespace f4m_1425bf190 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143045fc8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_143045fc8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425bf190

// @f4 0x1425bf1d0
// std::_Func_base<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructo
namespace f4m_1425bf1e0 {
// Extern declarations from DECLS.txt and matching known functions
extern unsigned char DAT_143045f88[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// Matching declarations from pack.json callees
extern "C" void __fastcall MemoryManager_Deallocate(unsigned char* cbuffer, void* ptr, int a3);
extern "C" void __fastcall MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* uinitFence);

// std_Func_base_scalar_deleting_destructor_3: 79 bytes, scalar deleting destructor for std::_Func_base<...>, vtable slot 5
// thiscall: this in rcx, second arg in rdx (low byte tested) // src: PDB 1.10.155
void* __thiscall std_Func_base_scalar_deleting_destructor_3(void* thisptr, int a2)
{
    // set vtable pointer at start of object
    *((void**)thisptr) = (void*)DAT_143045f88;

    // test a2 & 1: if bit 0 clear, skip deallocation (same as je to end)
    if ((a2 & 1) == 0) {
        return thisptr;
    }

    // if DAT_1438cce00 != 2, call UpdateInitState first
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState((unsigned char*)&DAT_1438cc980, &DAT_1438cce00);
    }

    // then call Deallocate
    MemoryManager_Deallocate((unsigned char*)&DAT_1438cc980, thisptr, 0);
    return thisptr;
}
}   // namespace f4m_1425bf1e0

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

// @f4 0x1425bf270
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,B
namespace f4m_1425bf280 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143046008[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_143046008;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425bf280

// @f4 0x1425bf2c0
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument
namespace f4m_1425bf2d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143045fc8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    *self = DAT_143045fc8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425bf2d0

// @f4 0x1425bf310
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNetResult *),void,
namespace f4m_1425bf320 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8b8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_4(void** self, uint32_t flags) {
    *self = DAT_14303b8b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425bf320

// @f4 0x1425bf360
// BSPlatform::BSEntitlement::`scalar deleting destructor'
namespace f4m_1425bf370 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// Destructor of the entitlement object. // src: PDB 1.10.155
extern "C" void BSPlatform_BSEntitlement_dtor(void* self);
// Brings the memory manager's init state up to date if needed. // src: PDB 1.10.155
extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);
// Frees a block through the global allocator. // src: PDB 1.10.155
extern "C" void MemoryManager_Deallocate(void* buffer, void* self, bool release);

// BSPlatform::BSEntitlement::`scalar deleting destructor' // src: PDB 1.10.155
void* BSPlatform_BSEntitlement_scalar_deleting_destructor(void* self, int flags)
{
    BSPlatform_BSEntitlement_dtor(self);
    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1425bf370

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

// @f4 0x1425bf4e0
// BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_1425bf4f0 {
// src: PC_PDB_2019 0x1425bf4f0

namespace BSPlatform {
class BSEntitlement {
public:
    BSEntitlement(const BSEntitlement& other);
    int iEntitlementId;
    int iMappingId;
    int eStatus;
    unsigned char pad0c[4];
    unsigned char sName[16];
    unsigned char sDescription[16];
};
}

extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// Hands the array's allocator to the untyped base for the length of one call.
struct Functor {
    Functor(BSTArrayHeapAllocator* apAllocator) : vtable(DAT_142c4a948), allocator(apAllocator) {}
    ~Functor() { vtable = DAT_142c496c8; }

    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};


class Arr {
public:
    BSPlatform::BSEntitlement* Data() const
    {
        return (BSPlatform::BSEntitlement*)allocator.data;
    }
    unsigned int Add(const BSPlatform::BSEntitlement& amValue);
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

unsigned int Arr::Add(const BSPlatform::BSEntitlement& amValue)
{
    unsigned int index;
    {
        Functor functor(&allocator);
        index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 0x30u);
    }
    new (&Data()[index]) BSPlatform::BSEntitlement(amValue);
    return index;
}
}   // namespace f4m_1425bf4f0

// @f4 0x1425bf570
// BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1425bf580 {
// src: PDB 1.10.155

namespace BSPlatform {
class BSEntitlement {
public:
    uint8_t unk00[0x30];
};
}

extern "C" void* DAT_142c4a948[];
extern "C" void* DAT_142c496c8[];

struct LocalFunctor_1425bf580 {
    void* vftable;
    BSTArrayHeapAllocator* allocator;
    __forceinline LocalFunctor_1425bf580(BSTArrayHeapAllocator* a) : vftable(DAT_142c4a948), allocator(a) {}
    __forceinline ~LocalFunctor_1425bf580() { vftable = DAT_142c496c8; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class U>
    void ConstructItems(uint32_t idx, uint32_t count, U item);
public:
    uint32_t Add_1425bf580(const T& item);
};

template <>
uint32_t BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>::Add_1425bf580(const BSPlatform::BSEntitlement& item) {
    uint32_t idx;
    {
        LocalFunctor_1425bf580 func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), capacity, sizeof(BSPlatform::BSEntitlement));
    }
    if (idx != 0xffffffffu) {
        ConstructItems<const BSPlatform::BSEntitlement&>(idx, 1, item);
    }
    return idx;
}
}   // namespace f4m_1425bf580

// @f4 0x1425bf5f0
// BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_1425bf600 {
template<class T,int Limit> class DynamicMemoryManagementPol {};
template<class T,int Limit,template<class,int> class Policy> class BSStringT : public Policy<T,Limit> {
public:
    T* pString;
    unsigned short sLen,sMaxLen;
};
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// Hands the array's allocator to the untyped base for the length of one call.
struct HeapAllocatorFunctorABI {
    HeapAllocatorFunctorABI(BSTArrayHeapAllocator* apAllocator) : vtable(DAT_142c4a948), allocator(apAllocator) {}
    ~HeapAllocatorFunctorABI() { vtable = DAT_142c496c8; }

    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};
namespace BSPlatform {
class BSLegalDocument {
public:
    enum DocumentType { UNKNOWN_DOCUMENT };
    int iDocumentId;
    DocumentType eType;
    BSStringT<char,-1,DynamicMemoryManagementPol> sInternalName,sInternalType,sInternalURL;
    std::unique_ptr<char[]> upBody;
    BSLegalDocument(BSLegalDocument&& other);
};
}
template<class T,class Allocator> class BSTArray : public Allocator,public BSTArrayBase {
public:
    unsigned int Add(T&& amValue);
};
// src: PC_PDB_2019 0x1425bf600
template<>
unsigned int BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator>::Add(BSPlatform::BSLegalDocument&& amValue) {
    unsigned int index;
    {
        HeapAllocatorFunctorABI allocator(this);
        index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator),capacity,sizeof(BSPlatform::BSLegalDocument));
    }
    BSPlatform::BSLegalDocument* ploc=static_cast<BSPlatform::BSLegalDocument*>(data)+index;
    new(ploc)
        BSPlatform::BSLegalDocument(static_cast<BSPlatform::BSLegalDocument&&>(amValue));
    return index;
}
}   // namespace f4m_1425bf600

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

// @f4 0x1425bf6f0
// BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1425bf700 {
// src: PC_PDB_2019 0x1425bf700 (BSPlatform/BSBNetAccountManager.cpp)
// BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>::AddUninitialized()


namespace BSPlatform
{
	class BSEntitlement
	{
		unsigned char m_storage[48];
	};
}

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	unsigned int BSTArray_AddUninitialized()
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template unsigned int BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>::BSTArray_AddUninitialized();
}   // namespace f4m_1425bf700

// @f4 0x1425bf730
// bnet::_impl::_detail::FixedString<char,32,1,1,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:562
namespace f4m_1425bf740 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
size_t impl_StringUtil_CodePointLength(const char* str);
void detail_FixedString_Append_4(void* self, const char* src, size_t count);
}

void detail_FixedString_Append_2(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = impl_StringUtil_CodePointLength(src);
    detail_FixedString_Append_4(self, src, len);
}
}   // namespace f4m_1425bf740

// @f4 0x1425bf7a0
// bnet::_impl::_detail::FixedString<char,32,1,1,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:573
namespace f4m_1425bf7b0 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
void std_vector_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 31;
    }

    void detail_FixedString_Append_4(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[32];
};

void FixedString::detail_FixedString_Append_4(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1425bf7b0

// @f4 0x1425bf990
// bnet::_impl::_detail::FixedString<char,1024,1,1,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:562
namespace f4m_1425bf9a0 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
size_t impl_StringUtil_CodePointLength(const char* str);
void detail_FixedString_Append(void* self, const char* src, size_t count);
}

void detail_FixedString_Append_3(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = impl_StringUtil_CodePointLength(src);
    detail_FixedString_Append(self, src, len);
}
}   // namespace f4m_1425bf9a0

// @f4 0x1425bfbf0
// bnet::_impl::_detail::FixedString<char,96,1,1,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:562
namespace f4m_1425bfc00 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
size_t impl_StringUtil_CodePointLength(const char* str);
void detail_FixedString_Append_5(void* self, const char* src, size_t count);
}

void detail_FixedString_Append_6(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = impl_StringUtil_CodePointLength(src);
    detail_FixedString_Append_5(self, src, len);
}
}   // namespace f4m_1425bfc00

// @f4 0x1425bfc60
// bnet::_impl::_detail::FixedString<char,96,1,1,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:573
namespace f4m_1425bfc70 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
void std_vector_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 95;
    }

    void detail_FixedString_Append_5(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[96];
};

void FixedString::detail_FixedString_Append_5(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1425bfc70

// @f4 0x1425bff10
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>::BaseClone   callback.h:112
namespace f4m_1425bff20 {
// src: PC_PDB_2019 0x1425bff20

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_1425bff20 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1425bff20> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1425bff20::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1425bff20

// @f4 0x1425bff80
// bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>::BaseClone   callback.h:112
namespace f4m_1425bff90 {
// src: PC_PDB_2019 0x1425bff90

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_1425bff90 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1425bff90> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1425bff90::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1425bff90

// @f4 0x1425bfff0
// bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>::BaseClone   callback.h:112
namespace f4m_1425c0000 {
// src: PC_PDB_2019 0x1425c0000

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_1425c0000 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1425c0000> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1425c0000::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1425c0000

// @f4 0x1425c0060
// bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>::BaseClone   callback.h:112
namespace f4m_1425c0070 {
// src: PC_PDB_2019 0x1425c0070

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_1425c0070 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1425c0070> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1425c0070::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1425c0070

// @f4 0x1425c00d0
// bnet::Callback<bool,bnet::HttpResponseInfo>::BaseClone   callback.h:112
namespace f4m_1425c00e0 {
// src: PC_PDB_2019 0x1425c00e0

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_1425c00e0 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1425c00e0> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1425c00e0::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1425c00e0

// @f4 0x1425c0140
// bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::Call   callbackbind.h:59
namespace f4m_1425c0150 {
bool bnet_impl_OnAssertFail(const char* apExpression, const char* apMessage, const char* apFile, int aiLine);

namespace BSPlatform { class BSBNetAccountManager; }

struct AccountCallbackBind
{
    void* vtable;
    int64_t iOperationId;
    char cPad10;
    char kResult[7];
    void* pUserData;
    char kResponse[0x448 - 0x20];
    BSPlatform::BSBNetAccountManager* pTarget;
    void (*pfnCallback)(BSPlatform::BSBNetAccountManager* apTarget, int64_t aiOperationId, const char* apResult, void* apUserData, const char* apResponse);

    void bnet_CallbackBind_Call();
};

void AccountCallbackBind::bnet_CallbackBind_Call()
{
    if (iOperationId == -1)
    {
        if (bnet_impl_OnAssertFail("this->GetOperationId() != INVALID_OPERATION_ID", "OperationId not set.", "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/CallbackBind.h", 0x3c))
            __debugbreak();
    }
    pfnCallback(pTarget, iOperationId, kResult, pUserData, kResponse);
}
}   // namespace f4m_1425c0150

// @f4 0x1425c01a0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountM   callbackbind.h:59
namespace f4m_1425c01b0 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425c01b0 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425c01b0() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425c01b0() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425c01b0 {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425c01b0
void CallbackBind_1425c01b0::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425c01b0 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425c01b0

// @f4 0x1425c0260
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::Call   callbackbind.h:59
namespace f4m_1425c0270 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425c0270 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425c0270() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425c0270() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425c0270 {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425c0270
void CallbackBind_1425c0270::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425c0270 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425c0270

// @f4 0x1425c0320
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::Call   callbackbind.h:59
namespace f4m_1425c0330 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425c0330 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425c0330() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425c0330() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425c0330 {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425c0330
void CallbackBind_1425c0330::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425c0330 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425c0330

// @f4 0x1425c03e0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>,BSPlatform::BSBNetAccountManager>::Call   callbackbind.h:59
namespace f4m_1425c03f0 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425c03f0 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425c03f0() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425c03f0() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425c03f0 {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0xbb8];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425c03f0
void CallbackBind_1425c03f0::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425c03f0 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425c03f0

// @f4 0x1425c04a0
// bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::Call   callbackbind.h:59
namespace f4m_1425c04b0 {
struct OperationResult
{
    uint8_t payload[0x428];
};

typedef void (*OperationCallback)(void* context, uint64_t operationId,
    bool success, void* userData, const OperationResult& result);

struct OnlineOperation
{
    const void* dispatch;
    uint64_t operationId;
    bool hasResult;
    bool success;
    void* userData;
    OperationResult result;
    void* callbackContext;
    OperationCallback callback;

    void bnet_CallbackBind_Call_2();
};

extern const char DAT_143038710[];
bool bnet_impl_OnAssertFail(const char* expression, const char* message, const char* filename, int line);

void OnlineOperation::bnet_CallbackBind_Call_2()
{
    if (operationId == static_cast<uint64_t>(-1) &&
        bnet_impl_OnAssertFail("this->GetOperationId() != INVALID_OPERATION_ID",
            "OperationId not set.", DAT_143038710, 60))
    {
        __debugbreak();
    }

    if (!hasResult)
        success = false;
    callback(callbackContext, operationId, success, userData, result);
}
}   // namespace f4m_1425c04b0

// @f4 0x1425c0510
// BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1425c0520 {
extern "C" void BSPlatform_BSEntitlement_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSPlatform_BSEntitlement_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1425c0520

// @f4 0x1425c0590
// bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::Clone   callbackbind.h:68
namespace f4m_1425c05a0 {
class CallbackBind_1425c05a0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_19
{
public:
    ~bnet_UniquePtr_dtor_19();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425c05a0Ptr
{
public:
    ~CallbackBind_1425c05a0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425c05a0* m_ptr;
    void (*m_deleter)(CallbackBind_1425c05a0*);
};

CallbackBind_1425c05a0Ptr bnet_CallbackFactory_Create_7(const CallbackBind_1425c05a0& source);
bnet_UniquePtr_dtor_19 impl_UniquePtrFactory_StaticCast(CallbackBind_1425c05a0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425c05a0.
class CallbackBind_1425c05a0
{
public:
    virtual bnet_UniquePtr_dtor_19 Clone() const;
};

// src: PC_PDB_2019 0x1425c05a0
bnet_UniquePtr_dtor_19 CallbackBind_1425c05a0::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_7(*this));
}
}   // namespace f4m_1425c05a0

// @f4 0x1425c05f0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountM   callbackbind.h:68
namespace f4m_1425c0600 {
class CallbackBind_1425c0600;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_3
{
public:
    ~bnet_UniquePtr_dtor_3();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425c0600Ptr
{
public:
    ~CallbackBind_1425c0600Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425c0600* m_ptr;
    void (*m_deleter)(CallbackBind_1425c0600*);
};

CallbackBind_1425c0600Ptr bnet_CallbackFactory_Create(const CallbackBind_1425c0600& source);
bnet_UniquePtr_dtor_3 impl_UniquePtrFactory_StaticCast_2(CallbackBind_1425c0600Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425c0600.
class CallbackBind_1425c0600
{
public:
    virtual bnet_UniquePtr_dtor_3 Clone() const;
};

// src: PC_PDB_2019 0x1425c0600
bnet_UniquePtr_dtor_3 CallbackBind_1425c0600::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_1425c0600

// @f4 0x1425c0650
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::Clone   callbackbind.h:68
namespace f4m_1425c0660 {
class CallbackBind_1425c0660;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425c0660Ptr
{
public:
    ~CallbackBind_1425c0660Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425c0660* m_ptr;
    void (*m_deleter)(CallbackBind_1425c0660*);
};

CallbackBind_1425c0660Ptr bnet_CallbackFactory_Create_3(const CallbackBind_1425c0660& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast_3(CallbackBind_1425c0660Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425c0660.
class CallbackBind_1425c0660
{
public:
    virtual bnet_UniquePtr_dtor_4 Clone() const;
};

// src: PC_PDB_2019 0x1425c0660
bnet_UniquePtr_dtor_4 CallbackBind_1425c0660::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_3(bnet_CallbackFactory_Create_3(*this));
}
}   // namespace f4m_1425c0660

// @f4 0x1425c06b0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::Clone   callbackbind.h:68
namespace f4m_1425c06c0 {
class CallbackBind_1425c06c0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_5
{
public:
    ~bnet_UniquePtr_dtor_5();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425c06c0Ptr
{
public:
    ~CallbackBind_1425c06c0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425c06c0* m_ptr;
    void (*m_deleter)(CallbackBind_1425c06c0*);
};

CallbackBind_1425c06c0Ptr bnet_CallbackFactory_Create_5(const CallbackBind_1425c06c0& source);
bnet_UniquePtr_dtor_5 impl_UniquePtrFactory_StaticCast_4(CallbackBind_1425c06c0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425c06c0.
class CallbackBind_1425c06c0
{
public:
    virtual bnet_UniquePtr_dtor_5 Clone() const;
};

// src: PC_PDB_2019 0x1425c06c0
bnet_UniquePtr_dtor_5 CallbackBind_1425c06c0::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_4(bnet_CallbackFactory_Create_5(*this));
}
}   // namespace f4m_1425c06c0

// @f4 0x1425c0710
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>,BSPlatform::BSBNetAccountManager>::Clone   callbackbind.h:68
namespace f4m_1425c0720 {
class CallbackBind_1425c0720;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425c0720Ptr
{
public:
    ~CallbackBind_1425c0720Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425c0720* m_ptr;
    void (*m_deleter)(CallbackBind_1425c0720*);
};

CallbackBind_1425c0720Ptr bnet_CallbackFactory_Create_8(const CallbackBind_1425c0720& source);
bnet_UniquePtr_dtor_6 impl_UniquePtrFactory_StaticCast_5(CallbackBind_1425c0720Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425c0720.
class CallbackBind_1425c0720
{
public:
    virtual bnet_UniquePtr_dtor_6 Clone() const;
};

// src: PC_PDB_2019 0x1425c0720
bnet_UniquePtr_dtor_6 CallbackBind_1425c0720::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_5(bnet_CallbackFactory_Create_8(*this));
}
}   // namespace f4m_1425c0720

// @f4 0x1425c0770
// bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::Clone   callbackbind.h:68
namespace f4m_1425c0780 {
class CallbackBind_1425c0780;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_7
{
public:
    ~bnet_UniquePtr_dtor_7();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425c0780Ptr
{
public:
    ~CallbackBind_1425c0780Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425c0780* m_ptr;
    void (*m_deleter)(CallbackBind_1425c0780*);
};

CallbackBind_1425c0780Ptr bnet_CallbackFactory_Create_9(const CallbackBind_1425c0780& source);
bnet_UniquePtr_dtor_7 impl_UniquePtrFactory_StaticCast_6(CallbackBind_1425c0780Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425c0780.
class CallbackBind_1425c0780
{
public:
    virtual bnet_UniquePtr_dtor_7 Clone() const;
};

// src: PC_PDB_2019 0x1425c0780
bnet_UniquePtr_dtor_7 CallbackBind_1425c0780::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_6(bnet_CallbackFactory_Create_9(*this));
}
}   // namespace f4m_1425c0780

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

// @f4 0x1425c0880
// BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1425c0890 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
private:
    void ConstructDefaultItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
            new (pItem) T();
    }
};

namespace BSPlatform
{
class BSEntitlement
{
public:
    BSEntitlement();
    ~BSEntitlement();
    char cData[0x30];
};
}

// src: PC_PDB_2019 0x1425c0890
template class BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>;
}   // namespace f4m_1425c0890

// @f4 0x1425c08e0
// bnet::_impl::FixedVector<int,16,1,bnet::_impl::StdAllocator<int> >::CopyStaticToDynamic   fixedvector.h:641
namespace f4m_1425c08f0 {
// Copies the fixed list of 32-bit ids into the owner's growable id vector, reserving room for all of them first.
// The vector follows the Visual C++ 2012 std::vector<unsigned int> layout and inline growth code; its out-of-line
// reallocation helpers are std_vector_Reallocate (reallocate to a capacity) and std_vector_Reserve (reserve room for more).

struct IdVector
{
	void std_vector_Reallocate(size_t a_capacity);
	void std_vector_Reserve(size_t a_count);

	size_t capacity() const { return end - first; }
	size_t max_size() const { return (size_t)-1 / sizeof(uint32_t); }

	void reserve(size_t a_count)
	{
		if (capacity() < a_count) {
			if (max_size() < a_count)
				std::_Xlength_error("vector<T> too long");
			std_vector_Reallocate(a_count);
		}
	}

	bool inside(const uint32_t* a_value) const { return a_value < last && first <= a_value; }

	void push_back(const uint32_t& a_value)
	{
		if (inside(&a_value)) {
			size_t index = &a_value - first;
			if (last == end)
				std_vector_Reserve(1);
			if (last)
				*last = first[index];
			++last;
		} else {
			if (last == end)
				std_vector_Reserve(1);
			if (last)
				*last = a_value;
			++last;
		}
	}

	uint32_t* first;  // 00
	uint32_t* last;   // 08
	uint32_t* end;    // 10
};

struct IdListCopier
{
	void impl_FixedVector_CopyStaticToDynamic(size_t a_reserve);

	IdVector ids;      // 00
	size_t count;      // 18
	uint32_t list[1];  // 20
};

void IdListCopier::impl_FixedVector_CopyStaticToDynamic(size_t a_reserve)
{
	ids.reserve(a_reserve);
	for (size_t i = 0; i < count; ++i)
		ids.push_back(list[i]);
}
}   // namespace f4m_1425c08f0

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

// @f4 0x1425c0a70
// BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1425c0a80 {
// BSPlatform::BSEntitlement (48 bytes)
struct BSPlatform_BSEntitlement {
    // BSPlatform::BSEntitlement::~BSEntitlement  // src: modding community (Buffout 4 PDB)
    void BSPlatform_BSEntitlement_dtor();

    uint8_t bytes[48];
};

// BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>
struct BSPlatform_BSEntitlementArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPlatform_BSEntitlementArray::DestructItems(uint32_t start, uint32_t count)
{
    BSPlatform_BSEntitlement* item = &static_cast<BSPlatform_BSEntitlement*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->BSPlatform_BSEntitlement_dtor();
        ++item;
    }
}
}   // namespace f4m_1425c0a80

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

// @f4 0x1425c0bd0
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>::GetError   callback.h:136
namespace f4m_1425c0be0 {
struct CallbackView1425c0be0
{
    void *field00;
    void *field08;
    void *field10;
    void *field18;
    void *field20;
    void *value;
};

void *bnet_Callback_GetError(const CallbackView1425c0be0 *callback)
{
    return callback->value;
}
}   // namespace f4m_1425c0be0

// @f4 0x1425c0be0
// bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>::GetError   callback.h:136
namespace f4m_1425c0bf0 {
// A block whose fifth pointer slot sits at offset 0x28.
struct OwnedBlockD {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the block's pointer field at 0x28.
void* bnet_Callback_GetError_2(OwnedBlockD* self)
{
    return self->unk28;
}
}   // namespace f4m_1425c0bf0

// @f4 0x1425c0bf0
// bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>::GetError   callback.h:136
namespace f4m_1425c0c00 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    void* unk28;
};

void* bnet_Callback_GetError_3(C* self)
{
    return self->unk28;
}
}   // namespace f4m_1425c0c00

// @f4 0x1425c0c00
// bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>::GetError   callback.h:136
namespace f4m_1425c0c10 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    void* unk28;
};

void* bnet_Callback_GetError_4(C* self)
{
    return self->unk28;
}
}   // namespace f4m_1425c0c10

// @f4 0x1425c0c10
// bnet::Callback<bool,bnet::HttpResponseInfo>::GetError   callback.h:136
namespace f4m_1425c0c20 {
// The block whose pointer field at offset 0x18 this accessor reads.
struct OwnedBlockK {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the pointer stored at offset 0x18 of the block.
void* bnet_Callback_GetError_5(OwnedBlockK* self)
{
    return self->unk18;
}
}   // namespace f4m_1425c0c20

// @f4 0x1425c0c20
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>::GetOperationId   callback.h:187
namespace f4m_1425c0c30 {
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId(void** block)
{
    return block[1];
}
}   // namespace f4m_1425c0c30

// @f4 0x1425c0c30
// bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>::GetOperationId   callback.h:187
namespace f4m_1425c0c40 {
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_2(void** block)
{
    return block[1];
}
}   // namespace f4m_1425c0c40

// @f4 0x1425c0c40
// bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>::GetOperationId   callback.h:187
namespace f4m_1425c0c50 {
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_3(void** block)
{
    return block[1];
}
}   // namespace f4m_1425c0c50

// @f4 0x1425c0c50
// bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>::GetOperationId   callback.h:187
namespace f4m_1425c0c60 {
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_4(void** block)
{
    return block[1];
}
}   // namespace f4m_1425c0c60

// @f4 0x1425c0c60
// bnet::Callback<bool,bnet::HttpResponseInfo>::GetOperationId   callback.h:187
namespace f4m_1425c0c70 {
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_5(void** block)
{
    return block[1];
}
}   // namespace f4m_1425c0c70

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

// @f4 0x1425c0e10
// bnet::_impl::_detail::FixedString<char,1024,1,1,bnet::_impl::StdAllocator<char> >::IsUsingDynamicBuffer   fixedstring.h:451
namespace f4m_1425c0e20 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool detail_FixedString_IsUsingDynamicBuffer() const;
};

// True once the cursor has moved from where it started.
bool Cursor::detail_FixedString_IsUsingDynamicBuffer() const
{
    return current - start != 0;
}
}   // namespace f4m_1425c0e20

// @f4 0x1425c0e20
// bnet::_impl::_detail::FixedString<char,1100,1,1,bnet::_impl::StdAllocator<char> >::IsUsingDynamicBuffer   fixedstring.h:451
namespace f4m_1425c0e30 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool detail_FixedString_IsUsingDynamicBuffer_2() const;
};

// True once the cursor has moved from where it started.
bool Cursor::detail_FixedString_IsUsingDynamicBuffer_2() const
{
    return current - start != 0;
}
}   // namespace f4m_1425c0e30

// @f4 0x1425c0e30
// bnet::_impl::_detail::FixedString<char,96,1,1,bnet::_impl::StdAllocator<char> >::IsUsingDynamicBuffer   fixedstring.h:451
namespace f4m_1425c0e40 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool detail_FixedString_IsUsingDynamicBuffer_3() const;
};

// True once the cursor has moved from where it started.
bool Cursor::detail_FixedString_IsUsingDynamicBuffer_3() const
{
    return current - start != 0;
}
}   // namespace f4m_1425c0e40

// @f4 0x1425c0e40
// bnet::_impl::_detail::FixedString<char,1800,1,1,bnet::_impl::StdAllocator<char> >::IsUsingDynamicBuffer   fixedstring.h:451
namespace f4m_1425c0e50 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool detail_FixedString_IsUsingDynamicBuffer_4() const;
};

// True once the cursor has moved from where it started.
bool Cursor::detail_FixedString_IsUsingDynamicBuffer_4() const
{
    return current - start != 0;
}
}   // namespace f4m_1425c0e50

// @f4 0x1425c0e50
// bnet::_impl::FixedVector<int,16,1,bnet::_impl::StdAllocator<int> >::IsUsingDynamicBuffer   fixedvector.h:651
namespace f4m_1425c0e60 {
class TESForm {
public:
    bool impl_FixedVector_IsUsingDynamicBuffer();

    void* vtable;
    void* unk08;
};

bool TESForm::impl_FixedVector_IsUsingDynamicBuffer()
{
    return vtable != unk08;
}
}   // namespace f4m_1425c0e60

// @f4 0x1425c0e60
// bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> >::IsUsingDynamicBuffer   fixedvector.h:651
namespace f4m_1425c0e70 {
class TESForm {
public:
    bool impl_FixedVector_IsUsingDynamicBuffer_2();

    void* vtable;
    void* unk08;
};

bool TESForm::impl_FixedVector_IsUsingDynamicBuffer_2()
{
    return vtable != unk08;
}
}   // namespace f4m_1425c0e70

// @f4 0x1425c0e70
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>::MakePtr   callback.h:114
namespace f4m_1425c0e80 {
// bnet_Callback_MakePtr: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425c0e80 {
    Result_1425c0e80();
    Result_1425c0e80(const Result_1425c0e80& a_other);

    uint64_t unk00;  // 00
};

class Object_1425c0e80 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425c0e80 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425c0e80 bnet_Callback_MakePtr(void* a_arg1, void* a_arg2);
};

Result_1425c0e80 Object_1425c0e80::bnet_Callback_MakePtr(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425c0e80

// @f4 0x1425c0e90
// bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>::MakePtr   callback.h:114
namespace f4m_1425c0ea0 {
// bnet_Callback_MakePtr_2: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425c0ea0 {
    Result_1425c0ea0();
    Result_1425c0ea0(const Result_1425c0ea0& a_other);

    uint64_t unk00;  // 00
};

class Object_1425c0ea0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425c0ea0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425c0ea0 bnet_Callback_MakePtr_2(void* a_arg1, void* a_arg2);
};

Result_1425c0ea0 Object_1425c0ea0::bnet_Callback_MakePtr_2(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425c0ea0

// @f4 0x1425c0eb0
// bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>::MakePtr   callback.h:114
namespace f4m_1425c0ec0 {
// bnet_Callback_MakePtr_3: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425c0ec0 {
    Result_1425c0ec0();
    Result_1425c0ec0(const Result_1425c0ec0& a_other);

    uint64_t unk00;  // 00
};

class Object_1425c0ec0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425c0ec0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425c0ec0 bnet_Callback_MakePtr_3(void* a_arg1, void* a_arg2);
};

Result_1425c0ec0 Object_1425c0ec0::bnet_Callback_MakePtr_3(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425c0ec0

// @f4 0x1425c0ed0
// bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>::MakePtr   callback.h:114
namespace f4m_1425c0ee0 {
// bnet_Callback_MakePtr_4: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425c0ee0 {
    Result_1425c0ee0();
    Result_1425c0ee0(const Result_1425c0ee0& a_other);

    uint64_t unk00;  // 00
};

class Object_1425c0ee0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425c0ee0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425c0ee0 bnet_Callback_MakePtr_4(void* a_arg1, void* a_arg2);
};

Result_1425c0ee0 Object_1425c0ee0::bnet_Callback_MakePtr_4(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425c0ee0

// @f4 0x1425c0ef0
// bnet::Callback<bool,bnet::HttpResponseInfo>::MakePtr   callback.h:114
namespace f4m_1425c0f00 {
// bnet_Callback_MakePtr_5: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425c0f00 {
    Result_1425c0f00();
    Result_1425c0f00(const Result_1425c0f00& a_other);

    uint64_t unk00;  // 00
};

class Object_1425c0f00 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425c0f00 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425c0f00 bnet_Callback_MakePtr_5(void* a_arg1, void* a_arg2);
};

Result_1425c0f00 Object_1425c0f00::bnet_Callback_MakePtr_5(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425c0f00

// @f4 0x1425c0f10
// bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::MakePtr   callbackbind.h:76
namespace f4m_1425c0f20 {
class CallbackBind_1425c0f20;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_19
{
public:
    ~bnet_UniquePtr_dtor_19();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425c0f20Ptr
{
public:
    ~CallbackBind_1425c0f20Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425c0f20* m_ptr;
    void (*m_deleter)(CallbackBind_1425c0f20*);
};

CallbackBind_1425c0f20Ptr bnet_CallbackFactory_Create_10(CallbackBind_1425c0f20& source);
bnet_UniquePtr_dtor_19 impl_UniquePtrFactory_StaticCast(CallbackBind_1425c0f20Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425c0f20.
class CallbackBind_1425c0f20
{
public:
    virtual bnet_UniquePtr_dtor_19 MakePtr();
};

// src: PC_PDB_2019 0x1425c0f20
bnet_UniquePtr_dtor_19 CallbackBind_1425c0f20::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_10(*this));
}
}   // namespace f4m_1425c0f20

// @f4 0x1425c0f70
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountM   callbackbind.h:76
namespace f4m_1425c0f80 {
namespace BSPlatform { class BSBNetAccountManager; }
namespace bnet {
class HttpResponseInfo;
class LegalDocument;
namespace _impl {
template <class T> class StdAllocator {};
template <class T, int N, int G, class A> class FixedVector {};
}
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);
    ~UniquePtr() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
    T* m_ptr;
    Deleter m_deleter;
};
namespace _impl {
struct UniquePtrFactory {
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& p);
};
}
class CallbackFactory {
public:
    template <class T, class A>
    static UniquePtr<T> Create(A&& arg);
};
class BaseCallback {
public:
    virtual ~BaseCallback();
};
template <class T, class S>
class Callback : public BaseCallback {
public:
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
};
template <class CB, class L>
class CallbackBind : public CB {
public:
    virtual UniquePtr<CB> MakePtr();
    L* m_listener;   // 458
    void* m_fct;     // 460
};
}

typedef bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >, bnet::HttpResponseInfo> LegalCallback;
typedef bnet::CallbackBind<LegalCallback, BSPlatform::BSBNetAccountManager> LegalCallbackBind;

// src: PC_PDB_2019 0x1425c0f80
template <>
bnet::UniquePtr<LegalCallback> LegalCallbackBind::MakePtr() {
    return bnet::_impl::UniquePtrFactory::StaticCast<LegalCallback>(bnet::CallbackFactory::Create<LegalCallbackBind, LegalCallbackBind>(std::move(*this)));
}
}   // namespace f4m_1425c0f80

// @f4 0x1425c0fd0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::MakePtr   callbackbind.h:76
namespace f4m_1425c0fe0 {
class CallbackBind_1425c0fe0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425c0fe0Ptr
{
public:
    ~CallbackBind_1425c0fe0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425c0fe0* m_ptr;
    void (*m_deleter)(CallbackBind_1425c0fe0*);
};

CallbackBind_1425c0fe0Ptr bnet_CallbackFactory_Create_4(CallbackBind_1425c0fe0& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast_3(CallbackBind_1425c0fe0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425c0fe0.
class CallbackBind_1425c0fe0
{
public:
    virtual bnet_UniquePtr_dtor_4 MakePtr();
};

// src: PC_PDB_2019 0x1425c0fe0
bnet_UniquePtr_dtor_4 CallbackBind_1425c0fe0::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_3(bnet_CallbackFactory_Create_4(*this));
}
}   // namespace f4m_1425c0fe0

// @f4 0x1425c1030
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::MakePtr   callbackbind.h:76
namespace f4m_1425c1040 {
class CallbackBind_1425c1040;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_5
{
public:
    ~bnet_UniquePtr_dtor_5();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425c1040Ptr
{
public:
    ~CallbackBind_1425c1040Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425c1040* m_ptr;
    void (*m_deleter)(CallbackBind_1425c1040*);
};

CallbackBind_1425c1040Ptr bnet_CallbackFactory_Create_6(CallbackBind_1425c1040& source);
bnet_UniquePtr_dtor_5 impl_UniquePtrFactory_StaticCast_4(CallbackBind_1425c1040Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425c1040.
class CallbackBind_1425c1040
{
public:
    virtual bnet_UniquePtr_dtor_5 MakePtr();
};

// src: PC_PDB_2019 0x1425c1040
bnet_UniquePtr_dtor_5 CallbackBind_1425c1040::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_4(bnet_CallbackFactory_Create_6(*this));
}
}   // namespace f4m_1425c1040

// @f4 0x1425c1090
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>,BSPlatform::BSBNetAccountManager>::MakePtr   callbackbind.h:76
namespace f4m_1425c10a0 {
class CallbackBind_1425c10a0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425c10a0Ptr
{
public:
    ~CallbackBind_1425c10a0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425c10a0* m_ptr;
    void (*m_deleter)(CallbackBind_1425c10a0*);
};

CallbackBind_1425c10a0Ptr bnet_CallbackFactory_Create_11(CallbackBind_1425c10a0& source);
bnet_UniquePtr_dtor_6 impl_UniquePtrFactory_StaticCast_5(CallbackBind_1425c10a0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425c10a0.
class CallbackBind_1425c10a0
{
public:
    virtual bnet_UniquePtr_dtor_6 MakePtr();
};

// src: PC_PDB_2019 0x1425c10a0
bnet_UniquePtr_dtor_6 CallbackBind_1425c10a0::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_5(bnet_CallbackFactory_Create_11(*this));
}
}   // namespace f4m_1425c10a0

// @f4 0x1425c10f0
// bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager>::MakePtr   callbackbind.h:76
namespace f4m_1425c1100 {
class CallbackBind_1425c1100;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_7
{
public:
    ~bnet_UniquePtr_dtor_7();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425c1100Ptr
{
public:
    ~CallbackBind_1425c1100Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425c1100* m_ptr;
    void (*m_deleter)(CallbackBind_1425c1100*);
};

CallbackBind_1425c1100Ptr bnet_CallbackFactory_Create_12(CallbackBind_1425c1100& source);
bnet_UniquePtr_dtor_7 impl_UniquePtrFactory_StaticCast_6(CallbackBind_1425c1100Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425c1100.
class CallbackBind_1425c1100
{
public:
    virtual bnet_UniquePtr_dtor_7 MakePtr();
};

// src: PC_PDB_2019 0x1425c1100
bnet_UniquePtr_dtor_7 CallbackBind_1425c1100::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_6(bnet_CallbackFactory_Create_12(*this));
}
}   // namespace f4m_1425c1100

// @f4 0x1425c1150
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>::MoveData   callback.h:121
namespace f4m_1425c1160 {
// src: PC_PDB_2019 0x1425c1160
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_1425c1160

// @f4 0x1425c11b0
// bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>::MoveData   callback.h:121
namespace f4m_1425c11c0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace bnet
{
namespace _impl
{
template <class T> struct StdAllocator { };
template <int N, int A, int B, class Alloc> struct FixedString { char data[N]; };
template <class T, int N, int A, class Alloc> struct FixedVector { T items[N]; };
}

template <class U>
inline U&& Move(U& u) { return static_cast<U&&>(u); }

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.m_deleter;
        other.m_deleter = 0;
        m_deleter = takenDeleter;
        auto takenPtr = other.m_ptr;
        other.m_ptr = 0;
        m_ptr = takenPtr;
    }
    ~UniquePtr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }
    void Reset()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }

    T* m_ptr;
    Deleter m_deleter;
};

struct HttpResponseInfo { char pad[0x420]; };

template <class T, class S>
class Callback
{
public:
    T&& MoveData_1425c11c0();

    void* vtable;
    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
    T m_data;                   // 0x18
};

typedef _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > Str;
typedef _impl::FixedVector<Str, 16, 1, _impl::StdAllocator<Str> > Vec;

// src: PC_PDB_2019 0x1425c11c0
template <>
UniquePtr<const Vec>&& Callback<UniquePtr<const Vec>, HttpResponseInfo>::MoveData_1425c11c0()
{
    if (!m_dataSet)
    {
        UniquePtr<const Vec> old;
        old.Take(m_data);
        old.Reset();
    }
    return Move(m_data);
}
}
}   // namespace f4m_1425c11c0

// @f4 0x1425c1210
// bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>::MoveData   callback.h:121
namespace f4m_1425c1220 {
// src: PC_PDB_2019 0x1425c1220
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData_2(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_1425c1220

// @f4 0x1425c1270
// bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>::MoveData   callback.h:121
namespace f4m_1425c1280 {
// src: PC_PDB_2019 0x1425c1280
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData_3(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_1425c1280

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

// @f4 0x1425c13d0
// BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1425c13e0 {
// bool BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator>::SetAllocSize(unsigned int aiAllocSize)
// src: PC_PDB_2019 0x1425c13e0
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t allocSize, uint32_t itemSize); // BSTArrayBase::SetAllocSize

// The functor as a scoped object. The game keeps an unwind state for it (probably its unmodelled virtual destructor,
// see BSTArray.h); a destructor whose only store is dead reproduces that without emitting any code.
struct Functor_1425c13e0
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor;
    Functor_1425c13e0(BSTArrayHeapAllocator* allocator) : functor(allocator) {}
    ~Functor_1425c13e0() { functor.allocator = 0; }
};

struct Array_1425c13e0
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    bool BSTArray_SetAllocSize(uint32_t allocSize);
};

bool Array_1425c13e0::BSTArray_SetAllocSize(uint32_t allocSize)
{
    Functor_1425c13e0 f(&allocator);
    return BSTArrayBase_SetAllocSize(&base, f.functor, allocator.capacity, allocSize, 0x30);
}
}   // namespace f4m_1425c13e0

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

// @f4 0x1425c14f0
// BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1425c1500 {
namespace BSPlatform
{
	// One store entitlement: two ids, a status and two strings, 48 bytes with an out-of-line
	// destructor (class size, field names, offsets and the destructor from the PDB class facts).
	// The status enum's values and the string class's layout are not known, so the status is an
	// enum without enumerators and each string is left as 16 opaque, 8-byte aligned bytes (its size
	// and alignment follow from the PDB field offsets: sName starts at 16 after the 4-byte status).
	// src: PC_PDB_2019 0x1425be300
	class BSEntitlement {
	public:
		enum Status {
		};

		~BSEntitlement();

	private:
		int iEntitlementId;
		int iMappingId;
		Status eStatus;
		uint64_t sName[2];
		uint64_t sDescription[2];
	};
}

// The heap allocator's grow functions (BSTArrayHeapAllocator::Allocate and ::Reallocate); the shared
// header does not declare them yet, so they are called as free functions taking the allocator.
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
	uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1425c1500
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	bool SetSize(uint32_t aiNewSize);

private:
	void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount);
	void DestructItems(uint32_t aiStartIndex, uint32_t aiCount);
};

typedef BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator> BSEntitlementArray;

// Resizes the array to aiNewSize elements: growing allocates or reallocates the block and
// default-constructs the new elements, shrinking destroys the extra ones. Returns false
// only when the block could not grow.
// src: PC_PDB_2019 0x1425c1500
template <>
bool BSEntitlementArray::SetSize(uint32_t aiNewSize)
{
	bool bResult = true;
	if (aiNewSize == 0) {
		BSPlatform::BSEntitlement* pItems = static_cast<BSPlatform::BSEntitlement*>(data);
		if (pItems) {
			const uint32_t uiCount = size;
			for (uint32_t i = 0; i < uiCount; ++i) {
				pItems[i].~BSEntitlement();
			}
			size = 0;
		}
	} else if (aiNewSize == size) {
		bResult = true;
	} else if (aiNewSize > capacity) {
		if (capacity == 0) {
			bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BSPlatform::BSEntitlement));
		} else {
			bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BSPlatform::BSEntitlement));
		}
		if (bResult) {
			ConstructDefaultItems(size, aiNewSize - size);
		}
	} else if (aiNewSize < size) {
		DestructItems(aiNewSize, size - aiNewSize);
	} else {
		ConstructDefaultItems(size, aiNewSize - size);
	}
	if (bResult) {
		size = aiNewSize;
	}
	return bResult;
}
}   // namespace f4m_1425c1500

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

// @f4 0x1425c1650
// BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_1425c1660 {
extern "C" void BSTArrayInternal_SwapElements(void* dest, void* src, void* tmp, uint32_t size);

extern "C" void BSTArray_Swap(void* self, uint32_t destIndex, uint32_t srcIndex)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(self);
    uint8_t* dest = base + (static_cast<uint64_t>(destIndex) << 6);
    uint8_t* src = base + (static_cast<uint64_t>(srcIndex) << 6);
    uint8_t tmp[0x40];
    BSTArrayInternal_SwapElements(dest, src, tmp, 0x40);
}
}   // namespace f4m_1425c1660

// @f4 0x1425c1690
// BSTArrayInternal::SwapItems<BSPlatform::BSLegalDocument,64>::Swap   bstarray.inl:1231
namespace f4m_1425c16a0 {
void BSTArrayInternal_SwapElements(void* target, void* source, void* scratch, uint32_t itemSize);

// Calls BSTArrayInternal_SwapElements for 0x40-byte items with a one-item scratch buffer on the stack.
void BSTArrayInternal_SwapItems_Swap(void* target, void* source)
{
    char scratch[0x40];
    BSTArrayInternal_SwapElements(target, source, scratch, 0x40);
}
}   // namespace f4m_1425c16a0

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

// @f4 0x1425c1740
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,B   functional:239
namespace f4m_1425c1750 {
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
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* DAT_143046108[];

Object* std_Func_impl_Copy_2(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x48, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_143046108;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace f4m_1425c1750

// @f4 0x1425c17d0
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument   functional:239
namespace f4m_1425c17e0 {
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
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* DAT_1430460c8[];

Object* std_Func_impl_Copy_3(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x48, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_1430460c8;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace f4m_1425c17e0

// @f4 0x1425c1860
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNetResult *),void,   functional:239
namespace f4m_1425c1870 {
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
	char pad18[0x10];
	unsigned __int64 u28;
	char pad30[0x8];
};
extern void* DAT_143046048[];

Object* std_Func_impl_Copy_4(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x38, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_143046048;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u28 = apThis->u28;
	return pObject;
}
}   // namespace f4m_1425c1870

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

// @f4 0x1425c1940
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,B   functional:239
namespace f4m_1425c1950 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSBNetAccountManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSEntitlement>&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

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

struct AccountManagerEntitlementArrayBindFuncImpl
{
    virtual AccountManagerEntitlementArrayBindFuncImpl* _Copy(void* where) = 0;
    virtual AccountManagerEntitlementArrayBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* entitlements) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~AccountManagerEntitlementArrayBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void AccountManagerEntitlementArrayBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425c1950

// @f4 0x1425c19a0
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument   functional:239
namespace f4m_1425c19b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSBNetAccountManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSLegalDocument>&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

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

struct AccountManagerLegalDocumentArrayBindFuncImpl
{
    virtual AccountManagerLegalDocumentArrayBindFuncImpl* _Copy(void* where) = 0;
    virtual AccountManagerLegalDocumentArrayBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* documents) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~AccountManagerLegalDocumentArrayBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void AccountManagerLegalDocumentArrayBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425c19b0

// @f4 0x1425c1a00
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNetResult *),void,   functional:239
namespace f4m_1425c1a10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSBNetAccountManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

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

struct AccountManagerResultBindFuncImpl
{
    virtual AccountManagerResultBindFuncImpl* _Copy(void* where) = 0;
    virtual AccountManagerResultBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~AccountManagerResultBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void AccountManagerResultBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425c1a10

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

// @f4 0x1425c1ac0
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,B   functional:239
namespace f4m_1425c1ad0 {
struct Object {
    uint8_t unknown000[8];
    void (*unknown008)(void*, uint32_t, void*, void*, uint64_t, uint64_t);
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x18];
    void* unknown038;
};

void std_Func_impl_Do_call_2(Object* object, const uint32_t& value, void* const& source, void* context)
{
    object->unknown008(object->unknown038, value, source, context, object->unknown018, object->unknown010);
}
}   // namespace f4m_1425c1ad0

// @f4 0x1425c1af0
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument   functional:239
namespace f4m_1425c1b00 {
struct Object {
    uint8_t unknown000[8];
    void (*unknown008)(void*, uint32_t, void*, void*, uint64_t, uint64_t);
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x18];
    void* unknown038;
};

void std_Func_impl_Do_call_3(Object* object, const uint32_t& value, void* const& source, void* context)
{
    object->unknown008(object->unknown038, value, source, context, object->unknown018, object->unknown010);
}
}   // namespace f4m_1425c1b00

// @f4 0x1425c1b20
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNetResult *),void,   functional:239
namespace f4m_1425c1b30 {
// Call thunk of a std::function holding std::bind(&BSBNetAccountManager::<handler>, manager, _1, _2, resultOut):
// forwards the result code and value to the bound manager.  src: RTTI (the owner's _Func_impl type)

namespace BSPlatform
{
	enum BNetResult
	{
	};

	class BSBNetAccountManager  // src: RTTI
	{
	public:
		uint64_t unk00;  // 00
	};
}

typedef void (BSPlatform::BSBNetAccountManager::*BNetHandler)(BSPlatform::BNetResult, uint64_t, BSPlatform::BNetResult*);

class BoundBNetCall
{
public:
	virtual void Unk00();

	void std_Func_impl_Do_call_4(BSPlatform::BNetResult& a_result, uint64_t& a_value);

	BNetHandler handler;                        // 08
	BSPlatform::BNetResult* resultOut;          // 10
	uint64_t unk18;                             // 18
	uint64_t unk20;                             // 20
	BSPlatform::BSBNetAccountManager* manager;  // 28
};

void BoundBNetCall::std_Func_impl_Do_call_4(BSPlatform::BNetResult& a_result, uint64_t& a_value)
{
	(manager->*handler)(a_result, a_value, resultOut);
}
}   // namespace f4m_1425c1b30

// @f4 0x1425c1b40
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_1425c1b50 {
class NiRefObject {
public:
    bool std_Func_class_Empty();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty()
{
    return reference == 0;
}
}   // namespace f4m_1425c1b50

// @f4 0x1425c1b50
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:516
namespace f4m_1425c1b60 {
class NiRefObject {
public:
    bool std_Func_class_Empty_2();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_2()
{
    return reference == 0;
}
}   // namespace f4m_1425c1b60

// @f4 0x1425c1b60
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Empty   functional:516
namespace f4m_1425c1b70 {
class NiRefObject {
public:
    bool std_Func_class_Empty_3();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_3()
{
    return reference == 0;
}
}   // namespace f4m_1425c1b70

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

// @f4 0x1425c1b90
// std::_Callable_base<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllo   xrefwrap:326
namespace f4m_1425c1ba0 {
// Returns its argument unchanged.
void* std_Callable_base_Get_3(void* object)
{
    return object;
}
}   // namespace f4m_1425c1ba0

// @f4 0x1425c1ba0
// std::_Callable_base<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllo   xrefwrap:321
namespace f4m_1425c1bb0 {
void* std_Callable_base_Get_4(void* value)
{
    return value;
}
}   // namespace f4m_1425c1bb0

// @f4 0x1425c1bb0
// std::_Callable_base<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAl   xrefwrap:326
namespace f4m_1425c1bc0 {
void* std_Callable_base_Get_5(void* value)
{
    return value;
}
}   // namespace f4m_1425c1bc0

// @f4 0x1425c1bc0
// std::_Callable_base<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAl   xrefwrap:321
namespace f4m_1425c1bd0 {
void* std_Callable_base_Get_6(void* value)
{
    return value;
}
}   // namespace f4m_1425c1bd0

// @f4 0x1425c1bd0
// std::_Callable_base<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNetResult *),void,BSPlatform::BSB   xrefwrap:326
namespace f4m_1425c1be0 {
// Returns its argument unchanged.
void* std_Callable_base_Get_7(void* object)
{
    return object;
}
}   // namespace f4m_1425c1be0

// @f4 0x1425c1be0
// std::_Callable_base<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNetResult *),void,BSPlatform::BSB   xrefwrap:321
namespace f4m_1425c1bf0 {
void* std_Callable_base_Get_8(void* value)
{
    return value;
}
}   // namespace f4m_1425c1bf0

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

// @f4 0x1425c1c00
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,B   functional:239
namespace f4m_1425c1c10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425c1c10

// @f4 0x1425c1c10
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument   functional:239
namespace f4m_1425c1c20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425c1c20

// @f4 0x1425c1c20
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNetResult *),void,   functional:239
namespace f4m_1425c1c30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425c1c30

// @f4 0x1425c1c30
// std::tuple<BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_re   tuple:521
namespace f4m_1425c1c40 {
void* std_tuple_Get_rest(void* value)
{
    return value;
}
}   // namespace f4m_1425c1c40

// @f4 0x1425c1c40
// std::tuple<BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_re   tuple:521
namespace f4m_1425c1c50 {
void* std_tuple_Get_rest_2(void* value)
{
    return value;
}
}   // namespace f4m_1425c1c50

// @f4 0x1425c1c50
// std::tuple<BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_   tuple:521
namespace f4m_1425c1c60 {
void* std_tuple_Get_rest_3(void* value)
{
    return value;
}
}   // namespace f4m_1425c1c60

// @f4 0x1425c1c60
// std::tuple<BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_   tuple:521
namespace f4m_1425c1c70 {
void* std_tuple_Get_rest_4(void* value)
{
    return value;
}
}   // namespace f4m_1425c1c70

// @f4 0x1425c1c70
// std::tuple<BSPlatform::BSBNetAccountManager *,std::_Ph<1>,std::_Ph<2>,enum BSPlatform::BNetResult *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_res   tuple:521
namespace f4m_1425c1c80 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_5(void* object)
{
    return object;
}
}   // namespace f4m_1425c1c80

// @f4 0x1425c1c80
// std::tuple<BSPlatform::BSBNetAccountManager *,std::_Ph<1>,std::_Ph<2>,enum BSPlatform::BNetResult *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get_res   tuple:521
namespace f4m_1425c1c90 {
void* std_tuple_Get_rest_6(void* value)
{
    return value;
}
}   // namespace f4m_1425c1c90

// @f4 0x1425c1c90
// std::tuple<BSPlatform::BSBNetAccountManager *,std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Ni   tuple:521
namespace f4m_1425c1ca0 {
void* std_tuple_Get_rest_7(void* value)
{
    return value;
}
}   // namespace f4m_1425c1ca0

// @f4 0x1425c1ca0
// std::tuple<BSPlatform::BSBNetAccountManager *,std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Ni   tuple:521
namespace f4m_1425c1cb0 {
void* std_tuple_Get_rest_8(void* value)
{
    return value;
}
}   // namespace f4m_1425c1cb0

// @f4 0x1425c1cb0
// std::tuple<BSPlatform::BSBNetAccountManager *,std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_   tuple:521
namespace f4m_1425c1cc0 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_9(void* object)
{
    return object;
}
}   // namespace f4m_1425c1cc0

// @f4 0x1425c1cc0
// std::tuple<BSPlatform::BSBNetAccountManager *,std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_   tuple:521
namespace f4m_1425c1cd0 {
void* std_tuple_Get_rest_10(void* value)
{
    return value;
}
}   // namespace f4m_1425c1cd0

// @f4 0x1425c1cd0
// std::tuple<enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil   tuple:521
namespace f4m_1425c1ce0 {
void* std_tuple_Get_rest_11(void* value)
{
    return value;
}
}   // namespace f4m_1425c1ce0

// @f4 0x1425c1ce0
// std::tuple<enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil   tuple:521
namespace f4m_1425c1cf0 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_12(void* object)
{
    return object;
}
}   // namespace f4m_1425c1cf0

// @f4 0x1425c1cf0
// std::tuple<enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   tuple:521
namespace f4m_1425c1d00 {
void* std_tuple_Get_rest_13(void* value)
{
    return value;
}
}   // namespace f4m_1425c1d00

// @f4 0x1425c1d00
// std::tuple<enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   tuple:521
namespace f4m_1425c1d10 {
void* std_tuple_Get_rest_14(void* value)
{
    return value;
}
}   // namespace f4m_1425c1d10

// @f4 0x1425c1d10
// std::tuple<std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std   tuple:521
namespace f4m_1425c1d20 {
void* std_tuple_Get_rest_15(void* value)
{
    return value;
}
}   // namespace f4m_1425c1d20

// @f4 0x1425c1d20
// std::tuple<std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std   tuple:521
namespace f4m_1425c1d30 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_16(void* object)
{
    return object;
}
}   // namespace f4m_1425c1d30

// @f4 0x1425c1d30
// std::tuple<std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,s   tuple:521
namespace f4m_1425c1d40 {
void* std_tuple_Get_rest_17(void* value)
{
    return value;
}
}   // namespace f4m_1425c1d40

// @f4 0x1425c1d40
// std::tuple<std::_Ph<1>,std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,s   tuple:521
namespace f4m_1425c1d50 {
void* std_tuple_Get_rest_18(void* value)
{
    return value;
}
}   // namespace f4m_1425c1d50

// @f4 0x1425c1d50
// std::tuple<std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   tuple:521
namespace f4m_1425c1d60 {
void* std_tuple_Get_rest_19(void* value)
{
    return value;
}
}   // namespace f4m_1425c1d60

// @f4 0x1425c1d60
// std::tuple<std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   tuple:521
namespace f4m_1425c1d70 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_20(void* object)
{
    return object;
}
}   // namespace f4m_1425c1d70

// @f4 0x1425c1d70
// std::tuple<std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std   tuple:521
namespace f4m_1425c1d80 {
void* std_tuple_Get_rest_21(void* value)
{
    return value;
}
}   // namespace f4m_1425c1d80

// @f4 0x1425c1d80
// std::tuple<std::_Ph<2>,std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std   tuple:521
namespace f4m_1425c1d90 {
void* std_tuple_Get_rest_22(void* value)
{
    return value;
}
}   // namespace f4m_1425c1d90

// @f4 0x1425c1d90
// std::tuple<std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   tuple:521
namespace f4m_1425c1da0 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_23(void* object)
{
    return object;
}
}   // namespace f4m_1425c1da0

// @f4 0x1425c1da0
// std::tuple<std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   tuple:521
namespace f4m_1425c1db0 {
void* std_tuple_Get_rest_24(void* value)
{
    return value;
}
}   // namespace f4m_1425c1db0

// @f4 0x1425c1db0
// std::tuple<std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   tuple:521
namespace f4m_1425c1dc0 {
void* std_tuple_Get_rest_25(void* value)
{
    return value;
}
}   // namespace f4m_1425c1dc0

// @f4 0x1425c1dc0
// std::tuple<std::_Ph<3>,enum BSPlatform::BNetResult *,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   tuple:521
namespace f4m_1425c1dd0 {
void* std_tuple_Get_rest_26(void* value)
{
    return value;
}
}   // namespace f4m_1425c1dd0

// @f4 0x1425c1dd0
// std::_Vector_alloc<0,std::_Vec_base_types<int,bnet::_impl::StdAllocator<int> > >::_Getal   vector:646
namespace f4m_1425c1de0 {
// Pass-through converter: hands the value back unchanged.
struct IdentityConverter
{
    void* std_Vector_alloc_Getal(void* value) const;
};

// Returns the value as given.
void* IdentityConverter::std_Vector_alloc_Getal(void* value) const
{
    return value;
}
}   // namespace f4m_1425c1de0

// @f4 0x1425c1de0
// std::vector<int,bnet::_impl::StdAllocator<int> >::_Grow_to   vector:1484
namespace f4m_1425c1df0 {
struct Buffer
{
    uint32_t* begin;
    uint8_t unknown008[0x8];
    uint32_t* end;
};

uint64_t std_vector_Grow_to(const Buffer* buffer, uint64_t value)
{
    uint64_t capacity = buffer->end - buffer->begin;
    uint64_t half = capacity >> 1;
    uint64_t limit = 0x3fffffffffffffffULL - half;
    if (limit < capacity)
        capacity = 0;
    else
        capacity += half;
    if (capacity < value)
        capacity = value;
    return capacity;
}
}   // namespace f4m_1425c1df0

// @f4 0x1425c1e20
// std::vector<int,bnet::_impl::StdAllocator<int> >::_Inside   vector:1495
namespace f4m_1425c1e30 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1425c1e30

// @f4 0x1425c1e40
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:516
namespace f4m_1425c1e50 {
class NiPointer {
public:
    bool std_Func_class_Local();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local()
{
    return pointer == this;
}
}   // namespace f4m_1425c1e50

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

// @f4 0x1425c1ed0
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,B   functional:239
namespace f4m_1425c1ee0 {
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
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* DAT_143046108[];

Object* std_Func_impl_Move_2(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x48, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_143046108;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace f4m_1425c1ee0

// @f4 0x1425c1f60
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument   functional:239
namespace f4m_1425c1f70 {
// Clone of the std::function implementation for the BNetAccountManager legal-document bind.
// src: RTTI (vftable ??_7?$_Func_impl@U?$_Callable_obj@V?$_Bind@...@6B@).

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_1430460c8;

void MemoryManager_UpdateInitState(void* a, void* b);
void* MemoryManager_Allocate(void* a, uint32_t size, uint32_t b, uint32_t c);

struct FuncImpl {
    void* vtable;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    uint64_t f38;
    uint64_t f40;
};

FuncImpl* std_Func_impl_Move_3(FuncImpl* self, FuncImpl* dest) {
    if (!dest) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x48, 0, 0);
        if (!dest) std::_Xbad_alloc();
    }
    dest->vtable = &DAT_1430460c8;
    dest->f08 = self->f08;
    dest->f10 = self->f10;
    dest->f18 = self->f18;
    dest->f38 = self->f38;
    return dest;
}
}   // namespace f4m_1425c1f70

// @f4 0x1425c1ff0
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNetResult *),void,   functional:239
namespace f4m_1425c2000 {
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
	char pad18[0x10];
	unsigned __int64 u28;
	char pad30[0x8];
};
extern void* DAT_143046048[];

Object* std_Func_impl_Move_4(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x38, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_143046048;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u28 = apThis->u28;
	return pObject;
}
}   // namespace f4m_1425c2000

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

// @f4 0x1425c2120
// std::vector<int,bnet::_impl::StdAllocator<int> >::_Reserve   vector:1525
namespace f4m_1425c2130 {
extern "C" void std_vector_Reallocate(void* vec, uint64_t newCap);

struct _VectorBuffer_1425c2130 {
    uint32_t* first;
    uint32_t* last;
    uint32_t* end;

    void ReserveCapacity_1425c2130(uint64_t count);
};

// Ensures vector buffer has space for at least count additional elements.
// src: reasoned name
void _VectorBuffer_1425c2130::ReserveCapacity_1425c2130(uint64_t count) {
    if ((uint64_t)(end - last) < count) {
        if (0x3fffffffffffffffULL - (uint64_t)(last - first) < count) {
            std::_Xlength_error("vector<T> too long");
        }
        uint64_t needed = (uint64_t)(last - first) + count;
        uint64_t cap = (uint64_t)(end - first);
        if (0x3fffffffffffffffULL - (cap >> 1) < cap) {
            cap = 0;
        } else {
            cap = cap + (cap >> 1);
        }
        if (cap < needed) {
            cap = needed;
        }
        std_vector_Reallocate(this, cap);
    }
}
}   // namespace f4m_1425c2130

// @f4 0x1425c21c0
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:516
namespace f4m_1425c21d0 {
struct Callable
{
    virtual Callable* Copy(void* storage) const;
    virtual Callable* Move(void* storage);
    virtual void Invoke();
    virtual const void* TargetType() const;
    virtual void Destroy(bool deallocate);
};

struct Callback
{
    uintptr_t inlineStorage[3];
    Callable* callable;

    bool UsesInlineStorage() const
    {
        return callable == reinterpret_cast<const Callable*>(inlineStorage);
    }

    void Reset()
    {
        if (callable)
        {
            callable->Destroy(!UsesInlineStorage());
            callable = 0;
        }
    }
};

void std_Func_class_Resetm_2(Callback* destination, Callback& source)
{
    if (!source.callable)
    {
        destination->callable = 0;
    }
    else if (source.UsesInlineStorage())
    {
        destination->callable = source.callable->Move(destination->inlineStorage);
        source.Reset();
    }
    else
    {
        destination->callable = source.callable;
        source.callable = 0;
    }
}
}   // namespace f4m_1425c21d0

// @f4 0x1425c2240
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   functional:516
namespace f4m_1425c2250 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace f4m_1425c2250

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

// @f4 0x1425c22e0
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSEntitlement,B   functional:239
namespace f4m_1425c22f0 {
// src: reasoned name

extern unsigned char DAT_1438b1410[];

void* std_Func_impl_Target_type_2()
{
    return DAT_1438b1410;
}
}   // namespace f4m_1425c22f0

// @f4 0x1425c22f0
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::BSLegalDocument   functional:239
namespace f4m_1425c2300 {
// src: reasoned name

extern unsigned char DAT_1438b1220[];

void* std_Func_impl_Target_type_3()
{
    return DAT_1438b1220;
}
}   // namespace f4m_1425c2300

// @f4 0x1425c2300
// std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNetResult *),void,   functional:239
namespace f4m_1425c2310 {
// src: reasoned name

extern unsigned char DAT_1438b10a0[];

void* std_Func_impl_Target_type_4()
{
    return DAT_1438b10a0;
}
}   // namespace f4m_1425c2310

// @f4 0x1425c2310
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_1425c2320 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1425c2320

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

// @f4 0x1425c2390
// std::vector<int,bnet::_impl::StdAllocator<int> >::_Xlen   vector:1666
namespace f4m_1425c23a0 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1425c23a0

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

// @f4 0x1425c2440
// std::allocator<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::   xmemory0:590
namespace f4m_1425c2450 {
// std_allocator_allocate_2: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425c2450 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425c2450(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1425c2450 {
    Item_1425c2450* std_allocator_allocate_2(size_t a_count);
};

Item_1425c2450* Allocator_1425c2450::std_allocator_allocate_2(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425c2450) < a_count ||
               (block = HeapAllocate_1425c2450(a_count * sizeof(Item_1425c2450))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425c2450*>(block);
}
}   // namespace f4m_1425c2450

// @f4 0x1425c24b0
// std::allocator<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::   xmemory0:590
namespace f4m_1425c24c0 {
// std_allocator_allocate_3: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425c24c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425c24c0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1425c24c0 {
    Item_1425c24c0* std_allocator_allocate_3(size_t a_count);
};

Item_1425c24c0* Allocator_1425c24c0::std_allocator_allocate_3(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425c24c0) < a_count ||
               (block = HeapAllocate_1425c24c0(a_count * sizeof(Item_1425c24c0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425c24c0*>(block);
}
}   // namespace f4m_1425c24c0

// @f4 0x1425c2520
// std::allocator<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNet   xmemory0:590
namespace f4m_1425c2530 {
// std_allocator_allocate_4: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425c2530 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425c2530(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1425c2530 {
    Item_1425c2530* std_allocator_allocate_4(size_t a_count);
};

Item_1425c2530* Allocator_1425c2530::std_allocator_allocate_4(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425c2530) < a_count ||
               (block = HeapAllocate_1425c2530(a_count * sizeof(Item_1425c2530))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425c2530*>(block);
}
}   // namespace f4m_1425c2530

// @f4 0x1425c2590
// BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator>::begin   bstarray.inl:276
namespace f4m_1425c25a0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_1425c25a0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin(Source_1425c25a0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_1425c25a0

// @f4 0x1425c25b0
// std::vector<bnet::Entitlements::Item,bnet::_impl::StdAllocator<bnet::Entitlements::Item> >::begin   vector:986
namespace f4m_1425c25c0 {
void* std_vector_begin(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace f4m_1425c25c0

// @f4 0x1425c25c0
// bnet::_impl::_detail::FixedString<char,1024,1,1,bnet::_impl::StdAllocator<char> >::c_str   fixedstring.h:336
namespace f4m_1425c25d0 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* detail_FixedString_c_str(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_1425c25d0

// @f4 0x1425c25d0
// bnet::_impl::_detail::FixedString<char,1100,1,1,bnet::_impl::StdAllocator<char> >::c_str   fixedstring.h:336
namespace f4m_1425c25e0 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* detail_FixedString_c_str_2(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_1425c25e0

// @f4 0x1425c25e0
// bnet::_impl::_detail::FixedString<char,1800,1,1,bnet::_impl::StdAllocator<char> >::c_str   fixedstring.h:336
namespace f4m_1425c25f0 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* detail_FixedString_c_str_3(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_1425c25f0

// @f4 0x1425c25f0
// bnet::_impl::_detail::FixedString<char,32,1,1,bnet::_impl::StdAllocator<char> >::capacity   fixedstring.h:362
namespace f4m_1425c2600 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr1F(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x1f;
}
}   // namespace f4m_1425c2600

// @f4 0x1425c2610
// bnet::_impl::_detail::FixedString<char,1024,1,1,bnet::_impl::StdAllocator<char> >::capacity   fixedstring.h:362
namespace f4m_1425c2620 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr3FF(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x3ff;
}
}   // namespace f4m_1425c2620

// @f4 0x1425c2630
// bnet::_impl::_detail::FixedString<char,96,1,1,bnet::_impl::StdAllocator<char> >::capacity   fixedstring.h:362
namespace f4m_1425c2640 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr5F(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x5f;
}
}   // namespace f4m_1425c2640

// @f4 0x1425c2650
// bnet::_impl::FixedVector<int,16,1,bnet::_impl::StdAllocator<int> >::capacity   fixedvector.h:279
namespace f4m_1425c2660 {
// Three positions in an array of uint32_t.  src: reasoned name
struct Span {
    uint32_t* first;
    uint32_t* second;
    uint32_t* third;

    int64_t impl_FixedVector_capacity() const;
};

// The count from first to third, or 16 when the span is empty.
int64_t Span::impl_FixedVector_capacity() const
{
    return first != second ? third - first : 16;
}
}   // namespace f4m_1425c2660

// @f4 0x1425c2670
// std::vector<int,bnet::_impl::StdAllocator<int> >::capacity   vector:966
namespace f4m_1425c2680 {
struct ObjectWithRange {
  const uint32_t *begin;
  void *unk08;
  const uint32_t *end;
};

int64_t std_vector_capacity(const ObjectWithRange *object) {
  return object->end - object->begin;
}
}   // namespace f4m_1425c2680

// @f4 0x1425c2680
// bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> >::cbegin   fixedvector.h:248
namespace f4m_1425c2690 {
struct Entry;

struct EntryBuffer
{
    Entry* begin;
    Entry* end;
    Entry* capacityEnd;
    size_t inlineCount;
    uint8_t inlineStorage[sizeof(void*)];

    Entry* impl_FixedVector_cbegin();
};

Entry* EntryBuffer::impl_FixedVector_cbegin()
{
    Entry* first = begin;
    if (first == end)
        first = reinterpret_cast<Entry*>(inlineStorage);
    return first;
}
}   // namespace f4m_1425c2690

// @f4 0x1425c2690
// std::vector<bnet::Entitlements::Item,bnet::_impl::StdAllocator<bnet::Entitlements::Item> >::cbegin   vector:1027
namespace f4m_1425c26a0 {
void* std_vector_cbegin(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace f4m_1425c26a0

// @f4 0x1425c26a0
// bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> >::cend   fixedvector.h:269
namespace f4m_1425c26b0 {
uint64_t impl_FixedVector_cend(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value2 == value3)) {
        return ((value1 * 0x128) + value2);
    }
    return (((value1 * 0x128) + 0x20) + arg1);
}
}   // namespace f4m_1425c26b0

// @f4 0x1425c26c0
// std::vector<bnet::Entitlements::Item,bnet::_impl::StdAllocator<bnet::Entitlements::Item> >::cend   vector:1032
namespace f4m_1425c26d0 {
struct PointerStruct {
    void* padding;
    void* data;
};

void* std_vector_cend(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace f4m_1425c26d0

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

// @f4 0x1425c27c0
// std::allocator<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::   xmemory0:585
namespace f4m_1425c27d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425c27d0

// @f4 0x1425c2800
// std::allocator<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<BSPlatform::   xmemory0:585
namespace f4m_1425c2810 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425c2810

// @f4 0x1425c2840
// std::allocator<std::_Func_impl<std::_Callable_obj<std::_Bind<1,void,std::_Pmf_wrap<void (__cdecl BSPlatform::BSBNetAccountManager::*)(enum BSPlatform::BNetResult,unsigned __int64,enum BSPlatform::BNet   xmemory0:585
namespace f4m_1425c2850 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425c2850

// @f4 0x1425c28b0
// BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator>::end   bstarray.inl:297
namespace f4m_1425c28c0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) * 3;
        uint64_t base = self->unk_0x00;
        *dest = base + (offset << 4);
    }

    return dest;
}
}   // namespace f4m_1425c28c0

// @f4 0x1425c28e0
// std::vector<bnet::Entitlements::Item,bnet::_impl::StdAllocator<bnet::Entitlements::Item> >::end   vector:996
namespace f4m_1425c28f0 {
struct PointerStruct {
    void* padding;
    void* data;
};

void* std_vector_end(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace f4m_1425c28f0

// @f4 0x1425c28f0
// bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >::get   uniqueptr.h:60
namespace f4m_1425c2900 {
struct Object_1425c2900
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get(const Object_1425c2900* object)
{
    return object->value;
}
}   // namespace f4m_1425c2900

// @f4 0x1425c2900
// bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >::get   uniqueptr.h:60
namespace f4m_1425c2910 {
__int64 bnet_UniquePtr_get_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1425c2910

// @f4 0x1425c2910
// bnet::UniquePtr<bnet::AccountLinkingResult>::get   uniqueptr.h:60
namespace f4m_1425c2920 {
__int64 bnet_UniquePtr_get_3(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1425c2920

// @f4 0x1425c2920
// bnet::UniquePtr<bnet::AccountResult>::get   uniqueptr.h:60
namespace f4m_1425c2930 {
__int64 bnet_UniquePtr_get_4(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1425c2930

// @f4 0x1425c2930
// bnet::UniquePtr<bnet::ExternalAccountInfo>::get   uniqueptr.h:60
namespace f4m_1425c2940 {
struct Object_1425c2940
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get_5(const Object_1425c2940* object)
{
    return object->value;
}
}   // namespace f4m_1425c2940

// @f4 0x1425c2940
// bnet::UniquePtr<bnet::User>::get   uniqueptr.h:60
namespace f4m_1425c2950 {
__int64 bnet_UniquePtr_get_6(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1425c2950

// @f4 0x1425c2950
// bnet::_impl::_detail::FixedString<char,32,1,1,bnet::_impl::StdAllocator<char> >::length   fixedstring.h:352
namespace f4m_1425c2960 {
// The block whose pointer field at offset 0x18 this accessor reads.
struct OwnedBlockL {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the pointer stored at offset 0x18 of the block.
void* detail_FixedString_length(OwnedBlockL* self)
{
    return self->unk18;
}
}   // namespace f4m_1425c2960

// @f4 0x1425c2960
// bnet::_impl::_detail::FixedString<char,1024,1,1,bnet::_impl::StdAllocator<char> >::length   fixedstring.h:352
namespace f4m_1425c2970 {
// The block whose pointer field at offset 0x18 this accessor reads.
struct OwnedBlockM {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the pointer stored at offset 0x18 of the block.
void* detail_FixedString_length_2(OwnedBlockM* self)
{
    return self->unk18;
}
}   // namespace f4m_1425c2970

// @f4 0x1425c2970
// bnet::_impl::_detail::FixedString<char,96,1,1,bnet::_impl::StdAllocator<char> >::length   fixedstring.h:352
namespace f4m_1425c2980 {
struct PointerView1425c2980
{
    void *field00;
    void *field08;
    void *field10;
    void *value;
};

void *detail_FixedString_length_3(const PointerView1425c2980 *object)
{
    return object->value;
}
}   // namespace f4m_1425c2980

// @f4 0x1425c2980
// bnet::_impl::StdAllocator<int>::max_size   stdallocator.h:73
namespace f4m_1425c2990 {
// Returns the constant.
uint64_t impl_StdAllocator_max_size()
{
    return 0x3fffffffffffffffULL;
}
}   // namespace f4m_1425c2990

// @f4 0x1425c2990
// std::_Wrap_alloc<bnet::_impl::StdAllocator<int> >::max_size   xmemory0:913
namespace f4m_1425c29a0 {
// Returns the constant.
uint64_t std_Wrap_alloc_max_size()
{
    return 0x3fffffffffffffffULL;
}
}   // namespace f4m_1425c29a0

// @f4 0x1425c29a0
// std::allocator_traits<bnet::_impl::StdAllocator<int> >::max_size   xmemory0:490
namespace f4m_1425c29b0 {
// Returns the constant.
uint64_t std_allocator_traits_max_size()
{
    return 0x3fffffffffffffffULL;
}
}   // namespace f4m_1425c29b0

// @f4 0x1425c29b0
// std::vector<int,bnet::_impl::StdAllocator<int> >::max_size   vector:1091
namespace f4m_1425c29c0 {
// Returns the constant.
uint64_t std_vector_max_size()
{
    return 0x3fffffffffffffffULL;
}
}   // namespace f4m_1425c29c0

// @f4 0x1425c29c0
// bnet::_impl::FixedVector<int,16,1,bnet::_impl::StdAllocator<int> >::push_back   fixedvector.h:388
namespace f4m_1425c29d0 {
extern "C" void impl_FixedVector_CopyStaticToDynamic(void* self, uint64_t count);
extern "C" void std_vector_push_back(void* self, void* value);

struct Cls_1425c29d0 {
    void* begin;
    void* end;
    uint8_t unk10[8];
    uint64_t count;
    uint8_t unk20[0x1c];
    uint32_t inlineData[1];
};

extern "C" void impl_FixedVector_push_back(Cls_1425c29d0* self, uint32_t* value)
{
    void* end = self->end;
    if (self->begin == end) {
        uint64_t next = self->count + 1;
        if (next > 0x10) {
            impl_FixedVector_CopyStaticToDynamic(self, next);
            std_vector_push_back(self, value);
            self->count = (reinterpret_cast<uint8_t*>(self->end) - reinterpret_cast<uint8_t*>(self->begin)) >> 2;
            return;
        }
        uint32_t* slot = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x1c + next * 4);
        if (slot != nullptr) {
            *slot = *value;
        }
        self->count += 1;
        return;
    }
    std_vector_push_back(self, value);
    self->count = (reinterpret_cast<uint8_t*>(self->end) - reinterpret_cast<uint8_t*>(self->begin)) >> 2;
}
}   // namespace f4m_1425c29d0

// @f4 0x1425c2a40
// std::vector<int,bnet::_impl::StdAllocator<int> >::push_back   vector:836
namespace f4m_1425c2a50 {
// A std::vector<uint32_t> (VC11 layout: first, last, end).
struct UIntVector1425c2a50 {
    uint32_t* first;  // 00
    uint32_t* last;   // 08
    uint32_t* end;    // 10

    void std_vector_push_back_2(const uint32_t& value);
};
// vector::_Reserve(count).
void std_vector_Reserve(UIntVector1425c2a50* vector, size_t count);

// src: VC11 <vector> - std::vector<uint32_t>::push_back (handles a value that lives inside the vector).
void UIntVector1425c2a50::std_vector_push_back_2(const uint32_t& value)
{
    if (&value < last && first <= &value)
    {
        size_t index = &value - first;
        if (last == end)
        {
            std_vector_Reserve(this, 1);
        }
        new (last) uint32_t(first[index]);
        ++last;
    }
    else
    {
        if (last == end)
        {
            std_vector_Reserve(this, 1);
        }
        new (last) uint32_t(value);
        ++last;
    }
}
}   // namespace f4m_1425c2a50

// @f4 0x1425c2ad0
// std::vector<int,bnet::_impl::StdAllocator<int> >::push_back   vector:1184
namespace f4m_1425c2ae0 {
// A std::vector<uint32_t> (VC11 layout: first, last, end).
struct UIntVector1425c2ae0 {
    uint32_t* first;  // 00
    uint32_t* last;   // 08
    uint32_t* end;    // 10

    void std_vector_push_back(const uint32_t& value);
};
// vector::_Reserve(count).
void std_vector_Reserve(UIntVector1425c2ae0* vector, size_t count);

// src: VC11 <vector> - std::vector<uint32_t>::push_back (handles a value that lives inside the vector).
void UIntVector1425c2ae0::std_vector_push_back(const uint32_t& value)
{
    if (&value < last && first <= &value)
    {
        size_t index = &value - first;
        if (last == end)
        {
            std_vector_Reserve(this, 1);
        }
        new (last) uint32_t(first[index]);
        ++last;
    }
    else
    {
        if (last == end)
        {
            std_vector_Reserve(this, 1);
        }
        new (last) uint32_t(value);
        ++last;
    }
}
}   // namespace f4m_1425c2ae0

// @f4 0x1425c2b60
// std::vector<int,bnet::_impl::StdAllocator<int> >::reserve   vector:956
namespace f4m_1425c2b70 {
struct IndexVector
{
    uint32_t* begin;
    uint32_t* end;
    uint32_t* capacityEnd;
};

void std_vector_Reallocate(IndexVector* vector, size_t capacity);

void std_vector_reserve(IndexVector* vector, size_t capacity)
{
    if (static_cast<size_t>(vector->capacityEnd - vector->begin) < capacity) {
        if (capacity > SIZE_MAX / sizeof(*vector->begin))
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate(vector, capacity);
    }
}
}   // namespace f4m_1425c2b70

// @f4 0x1425c2ba0
// bnet::UniquePtr<bnet::ExternalAuthInfo>::reset   uniqueptr.h:196
namespace f4m_1425c2bb0 {
typedef void (*ReleaseFunction)(void* handle);

// Handle paired with the function that releases it.
struct ManagedHandle
{
    void* handle;
    ReleaseFunction release;  // 0x08

    void bnet_UniquePtr_reset();
};

// Releases the handle (when a release function is set) and clears it.
void ManagedHandle::bnet_UniquePtr_reset()
{
    if (release)
        release(handle);
    handle = 0;
}
}   // namespace f4m_1425c2bb0

// @f4 0x1425c2be0
// bnet::UniquePtr<bnet::SteamExternalAuthInfo>::reset   uniqueptr.h:196
namespace f4m_1425c2bf0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_2(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2bf0

// @f4 0x1425c2c20
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo> >::reset   uniqueptr.h:196
namespace f4m_1425c2c30 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_3(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2c30

// @f4 0x1425c2c60
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo> >::reset   uniqueptr.h:196
namespace f4m_1425c2c70 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_4(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2c70

// @f4 0x1425c2ca0
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo> >::reset   uniqueptr.h:196
namespace f4m_1425c2cb0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_5(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2cb0

// @f4 0x1425c2ce0
// bnet::UniquePtr<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus> >::reset   uniqueptr.h:196
namespace f4m_1425c2cf0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_6(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2cf0

// @f4 0x1425c2d20
// bnet::UniquePtr<bnet::Callback<bool,bnet::HttpResponseInfo> >::reset   uniqueptr.h:196
namespace f4m_1425c2d30 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_7(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2d30

// @f4 0x1425c2d60
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >::reset   uniqueptr.h:196
namespace f4m_1425c2d70 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_8(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2d70

// @f4 0x1425c2da0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>,BSPlatform   uniqueptr.h:196
namespace f4m_1425c2db0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_9(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2db0

// @f4 0x1425c2de0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >::reset   uniqueptr.h:196
namespace f4m_1425c2df0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_10(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2df0

// @f4 0x1425c2e20
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >::reset   uniqueptr.h:196
namespace f4m_1425c2e30 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_11(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2e30

// @f4 0x1425c2e60
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>,BSPlatform::BSBNetAccountManager> >::reset   uniqueptr.h:196
namespace f4m_1425c2e70 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_12(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2e70

// @f4 0x1425c2ea0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bool,bnet::HttpResponseInfo>,BSPlatform::BSBNetAccountManager> >::reset   uniqueptr.h:196
namespace f4m_1425c2eb0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_13(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2eb0

// @f4 0x1425c2ee0
// bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >::reset   uniqueptr.h:196
namespace f4m_1425c2ef0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_14(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2ef0

// @f4 0x1425c2f20
// bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >::reset   uniqueptr.h:196
namespace f4m_1425c2f30 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_15(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2f30

// @f4 0x1425c2f60
// bnet::UniquePtr<bnet::AccountLinkingResult>::reset   uniqueptr.h:196
namespace f4m_1425c2f70 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_16(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2f70

// @f4 0x1425c2fa0
// bnet::UniquePtr<bnet::AccountResult>::reset   uniqueptr.h:196
namespace f4m_1425c2fb0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_17(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2fb0

// @f4 0x1425c2fe0
// bnet::UniquePtr<bnet::User>::reset   uniqueptr.h:196
namespace f4m_1425c2ff0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_18(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2ff0

// @f4 0x142b428d0
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142b428e0 {
extern float DEG_1_f;
extern float DAT_142c52e94;
extern float DEG_10_f;

void init_DEG_10()
{
	DEG_10_f = DAT_142c52e94 * DEG_1_f;
}
}   // namespace f4m_142b428e0

// @f4 0x142b428f0
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142b42900 {
extern float DEG_1_f;
extern float DAT_142c5617c;
extern float DEG_120_f;

void init_DEG_120()
{
	DEG_120_f = DAT_142c5617c * DEG_1_f;
}
}   // namespace f4m_142b42900

// @f4 0x142b42910
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142b42920 {
extern float DEG_1_f;
extern float DAT_142d39f80;
extern float DEG_135_f;

void init_DEG_135()
{
	DEG_135_f = DAT_142d39f80 * DEG_1_f;
}
}   // namespace f4m_142b42920

// @f4 0x142b42930
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142b42940 {
extern float DEG_1_f;
extern float DAT_142d2bb88;
extern float DEG_150_f;

void init_DEG_150()
{
	DEG_150_f = DAT_142d2bb88 * DEG_1_f;
}
}   // namespace f4m_142b42940

// @f4 0x142b42950
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b42960 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b42960

// @f4 0x142b42970
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142b42980 {
extern float DEG_1_f;
extern float DAT_142c54434;
extern float DEG_180_f;

void init_DEG_180()
{
	DEG_180_f = DAT_142c54434 * DEG_1_f;
}
}   // namespace f4m_142b42980

// @f4 0x142b42990
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b429a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b429a0

// @f4 0x142b429b0
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142b429c0 {
extern float DEG_1_f;
extern float DAT_142c97380;
extern float DEG_270_f;

void init_DEG_270()
{
	DEG_270_f = DAT_142c97380 * DEG_1_f;
}
}   // namespace f4m_142b429c0

// @f4 0x142b429d0
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142b429e0 {
extern float DEG_1_f;
extern float DAT_142c6756c;
extern float DEG_30_f;

void init_DEG_30()
{
	DEG_30_f = DAT_142c6756c * DEG_1_f;
}
}   // namespace f4m_142b429e0

// @f4 0x142b429f0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b42a00 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142b42a00

// @f4 0x142b42a10
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142b42a20 {
extern float DEG_1_f;
extern float DAT_142c9737c;
extern float DEG_45_f;

void init_DEG_45()
{
	DEG_45_f = DAT_142c9737c * DEG_1_f;
}
}   // namespace f4m_142b42a20

// @f4 0x142b42a30
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142b42a40 {
extern float DEG_1_f;
extern float DAT_142c4b1b8;
extern float DEG_5_f;

void init_DEG_5()
{
	DEG_5_f = DAT_142c4b1b8 * DEG_1_f;
}
}   // namespace f4m_142b42a40

// @f4 0x142b42a50
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142b42a60 {
extern float DEG_1_f;
extern float DAT_142c4b1c0;
extern float DEG_60_f;

void init_DEG_60()
{
	DEG_60_f = DAT_142c4b1c0 * DEG_1_f;
}
}   // namespace f4m_142b42a60

// @f4 0x142b42a70
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142b42a80 {
extern float DEG_1_f;
extern float DAT_142d2bb84;
extern float DEG_75_f;

void init_DEG_75()
{
	DEG_75_f = DAT_142d2bb84 * DEG_1_f;
}
}   // namespace f4m_142b42a80

// @f4 0x142b42a90
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142b42aa0 {
extern float DEG_1_f;
extern float DAT_142c4cd98;
extern float DEG_90_f;

void init_DEG_90()
{
	DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_142b42aa0
