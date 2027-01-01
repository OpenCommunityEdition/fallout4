#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSTArray.h"

// @f4 0x142573cb0
// BSPlatform::BSBethesdaPlatform::AcceptLegalDocumentAsync   bsbethesdaplatform.cpp:1311
namespace f4m_142573cc0 {
// src: PC_PDB_2019 0x142573cc0
namespace BSPlatform
{
    enum BNetResult { };

    class BSBNetAccountManager
    {
    public:
        unsigned __int64 AcceptLegalDocumentAsync(int aiDocumentId, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        unsigned __int64 AcceptLegalDocumentAsync(int aiDocumentId, std::function<void (BNetResult, unsigned __int64)> aCallback);

        uint8_t pad00[9];
        bool bInitialized;                         // 0x09
        uint8_t pad0a[0xa0 - 0x0a];
        BSBNetAccountManager* pAccountManager;     // 0xa0
    };

    // Forwards the request to the account manager once the platform is ready; otherwise returns an invalid id.
    unsigned __int64 BSBethesdaPlatform::AcceptLegalDocumentAsync(int aiDocumentId, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 requestId = (unsigned __int64)-1;
        if (bInitialized && pAccountManager)
            requestId = pAccountManager->AcceptLegalDocumentAsync(aiDocumentId, aCallback);
        return requestId;
    }
}
}   // namespace f4m_142573cc0

// @f4 0x142573db0
// BSPlatform::BSBethesdaPlatform::GetEntitlementsListAsync   bsbethesdaplatform.cpp:1359
namespace f4m_142573dc0 {
template <class T, class A> class BSTArray;

namespace BSPlatform
{
    enum BNetResult { BNET_OK = 0 };
    class BSEntitlement;

    typedef std::function<void (BNetResult, uint64_t, const BSTArray<BSEntitlement, BSTArrayHeapAllocator>&)> EntitlementsCallback;

    class BSBNetAccountManager
    {
    public:
        uint64_t GetEntitlementsListAsync(EntitlementsCallback aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();
        uint64_t GetEntitlementsListAsync(EntitlementsCallback aCallback);

        char pad08[1];
        bool bEnablePlatform;                   // 0x09
        char pad0a[0xa0 - 0x0a];
        BSBNetAccountManager* pAccountManager;  // 0xa0
    };

    // src: PC_PDB_2019 0x142573dc0
    uint64_t BSBethesdaPlatform::GetEntitlementsListAsync(EntitlementsCallback aCallback)
    {
        uint64_t result = (uint64_t)-1;
        if (bEnablePlatform && pAccountManager)
            result = pAccountManager->GetEntitlementsListAsync(aCallback);
        return result;
    }
}
}   // namespace f4m_142573dc0

// @f4 0x142573eb0
// BSPlatform::BSBethesdaPlatform::CreateUGCAsync   bsbethesdaplatform.cpp:1409
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142573ec0 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142573ec0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142573ec0 Fn_t;
extern uint64_t BSPlatform_BSModsManager_CreateUGCAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_142573ec0 {
    uint8_t dummy;
};

struct Platform_142573ec0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_142573ec0* pMgr;

    uint64_t CreateUGCAsync(const void* apArg, Fn_t cb);
};

// Forwards CreateUGCAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573ec0
uint64_t Platform_142573ec0::CreateUGCAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_CreateUGCAsync(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142573ec0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573fc0
// BSPlatform::BSBethesdaPlatform::UpdateUGCAsync   bsbethesdaplatform.cpp:1458
namespace f4m_142573fd0 {
// src: PC_PDB_2019 0x142573fd0

namespace BSPlatform
{
enum BNetResult
{
    BNETRESULT_OK = 0,
    BNETRESULT_FAIL = 1
};

class BSUserContent;
class BSNetAccountManager;

class DynamicMemoryManagementPol
{
};

class BSModsManager
{
public:
    unsigned __int64 UpdateUGCAsync(const BSUserContent& arContent,
                                    std::function<void(BNetResult, unsigned __int64)> aCallback);
};

class BSBNetEnvironment
{
public:
    // Engine environment state; the pack fixes its 112-byte footprint, not its internals.
    unsigned __int64 m_state[14];
};

template <typename T, int N, typename Alloc>
class BSStringT
{
public:
    T* m_data;
    int m_length;
    int m_capacity;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class BSBethesdaPlatform
{
public:
    virtual ~BSBethesdaPlatform();

    unsigned __int64 UpdateUGCAsync(const BSUserContent& arContent,
                                    std::function<void(BNetResult, unsigned __int64)> aCallback);

private:
    unsigned char m_singletonBase;

public:
    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
    BSBNetEnvironment Environment;
    BSString sCountryCode;
    BSString sLanguageCode;
    BSNetAccountManager* pAccountManager;
    BSModsManager* pModsManager;
};

unsigned __int64 BSBethesdaPlatform::UpdateUGCAsync(const BSUserContent& arContent,
                                                    std::function<void(BNetResult, unsigned __int64)> aCallback)
{
    unsigned __int64 uiRequestId = (unsigned __int64)-1;
    if (bEnablePlatform && pModsManager)
        uiRequestId = pModsManager->UpdateUGCAsync(arContent, aCallback);
    return uiRequestId;
}
}
}   // namespace f4m_142573fd0
