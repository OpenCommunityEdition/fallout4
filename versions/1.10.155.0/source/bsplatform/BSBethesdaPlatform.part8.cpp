#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSTArray.h"

// @f4 0x142573040
// BSPlatform::BSBethesdaPlatform::IsAccountLinkableAsync   bsbethesdaplatform.cpp:727
namespace f4m_142573050 {
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, template <class> class Buffer>
struct BSTSDMTraits
{
};

// Two empty bases: the Visual C++ layout gives the singleton base one byte (members start at +0x09).
template <class Traits>
struct BSTSingletonSDMBase : public Traits, public BSTSingletonSDMOpStaticBuffer<Traits>
{
};

template <class T, template <class> class Buffer>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Buffer> >
{
};

namespace BSPlatform
{
enum BNetResult
{
};

class BSBNetAccountManager
{
public:
    unsigned __int64 IsAccountLinkableAsync(std::function<void(BNetResult, unsigned __int64)> aCallback);
};

class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSBethesdaPlatform();

    unsigned __int64 IsAccountLinkableAsync(std::function<void(BNetResult, unsigned __int64)> aCallback);

    bool bEnablePlatform;  // +0x09
    bool bInitialized;     // +0x0a
    bool bEditor;          // +0x0b
    char m_pad0c[0xa0 - 0x0c];
    BSBNetAccountManager* pAccountManager;  // +0xa0
};

// src: PC_PDB_2019 0x142573050 (BSPlatform/BSBethesdaPlatform.cpp)
// BSBethesdaPlatform::IsAccountLinkableAsync: forwards the request to the account manager when the platform is on.
unsigned __int64 BSBethesdaPlatform::IsAccountLinkableAsync(std::function<void(BNetResult, unsigned __int64)> aCallback)
{
    unsigned __int64 uiRequestID = (unsigned __int64)-1;
    if (bEnablePlatform && pAccountManager)
    {
        uiRequestID = pAccountManager->IsAccountLinkableAsync(aCallback);
    }
    return uiRequestID;
}

}  // namespace BSPlatform
}   // namespace f4m_142573050

// @f4 0x142573140
// BSPlatform::BSBethesdaPlatform::LinkSteamAsync   bsbethesdaplatform.cpp:778
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142573150 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142573150;

} // namespace BSPlatform

typedef BSPlatform::Fn_142573150 Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_LinkSteamAsync(void* apMgr, void*, uint64_t, Fn_t);

namespace BSPlatform {

struct SubMgr_142573150 {
    uint8_t dummy;
};

struct Platform_142573150 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr_142573150* pMgr;

    uint64_t LinkSteamAsync(void* apData, uint64_t uSize, Fn_t cb);
};

// Forwards LinkSteamAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573150
uint64_t Platform_142573150::LinkSteamAsync(void* apData, uint64_t uSize, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_LinkSteamAsync(pMgr, apData, uSize, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142573150
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573260
// BSPlatform::BSBethesdaPlatform::LinkPS4Async   bsbethesdaplatform.cpp:825
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142573270 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142573270;

} // namespace BSPlatform

typedef BSPlatform::Fn_142573270 Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_LinkPS4Async(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142573270 {
    uint8_t dummy;
};

struct Platform_142573270 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr_142573270* pMgr;

    uint64_t LinkPS4Async(Fn_t cb);
};

// Forwards LinkPS4Async request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573270
uint64_t Platform_142573270::LinkPS4Async(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_LinkPS4Async(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142573270
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573360
// BSPlatform::BSBethesdaPlatform::LinkXboxOneAsync   bsbethesdaplatform.cpp:872
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142573370 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142573370;

} // namespace BSPlatform

typedef BSPlatform::Fn_142573370 Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_LinkXboxOneAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142573370 {
    uint8_t dummy;
};

struct Platform_142573370 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr_142573370* pMgr;

    uint64_t LinkXboxOneAsync(Fn_t cb);
};

// Forwards LinkXboxOneAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573370
uint64_t Platform_142573370::LinkXboxOneAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_LinkXboxOneAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142573370
#pragma pop_macro("_VARIADIC_MAX")
