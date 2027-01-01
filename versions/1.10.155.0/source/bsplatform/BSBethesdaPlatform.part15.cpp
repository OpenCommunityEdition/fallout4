#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>

// @f4 0x142574510
// BSPlatform::BSBethesdaPlatform::FollowAsync   bsbethesdaplatform.cpp:1865
namespace f4m_142574520 {
namespace BSPlatform
{
    enum BNetResult { BNetResult_None };

    class BSModsManager
    {
    public:
        unsigned __int64 FollowAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        // src: PC_PDB_2019 0x142574520
        unsigned __int64 FollowAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);

        char pad08;
        bool bEnablePlatform;               // 0x09
        char pad0a[0xa8 - 0x0a];
        BSModsManager* pModsManager;        // 0xa8
    };

    unsigned __int64 BSBethesdaPlatform::FollowAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 id = (unsigned __int64)-1;
        if (bEnablePlatform && pModsManager)
            id = pModsManager->FollowAsync(apContentId, aCallback);
        return id;
    }
}
}   // namespace f4m_142574520

// @f4 0x142574620
// BSPlatform::BSBethesdaPlatform::UnfollowAsync   bsbethesdaplatform.cpp:1914
namespace f4m_142574630 {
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

class BSModsManager
{
public:
    unsigned __int64 UnfollowAsync(const char* apContentId, std::function<void(BNetResult, unsigned __int64)> aCallback);
};

class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSBethesdaPlatform();

    unsigned __int64 UnfollowAsync(const char* apContentId, std::function<void(BNetResult, unsigned __int64)> aCallback);

    bool bEnablePlatform;  // +0x09
    bool bInitialized;     // +0x0a
    bool bEditor;          // +0x0b
    char m_pad0c[0xa8 - 0x0c];
    BSModsManager* pModsManager;  // +0xa8
};

// src: PC_PDB_2019 0x142574630
unsigned __int64 BSBethesdaPlatform::UnfollowAsync(const char* apContentId, std::function<void(BNetResult, unsigned __int64)> aCallback)
{
    unsigned __int64 uiRequestID = (unsigned __int64)-1;
    if (bEnablePlatform && pModsManager)
    {
        uiRequestID = pModsManager->UnfollowAsync(apContentId, aCallback);
    }
    return uiRequestID;
}

}  // namespace BSPlatform
}   // namespace f4m_142574630

// @f4 0x142574730
// BSPlatform::BSBethesdaPlatform::RateContentAsync   bsbethesdaplatform.cpp:1965
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142574740 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142574740;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574740 Fn_t;
extern uint64_t BSPlatform_BSModsManager_RateContentAsync(void* apMgr, const char*, int32_t, Fn_t);

namespace BSPlatform {

struct SubMgr_142574740 {
    uint8_t dummy;
};

struct Platform_142574740 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_142574740* pMgr;

    uint64_t RateContentAsync(const char* apStr, int32_t iVal, Fn_t cb);
};

// Forwards RateContentAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574740
uint64_t Platform_142574740::RateContentAsync(const char* apStr, int32_t iVal, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_RateContentAsync(pMgr, apStr, iVal, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142574740
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574850
// BSPlatform::BSBethesdaPlatform::FlagContentAsync   bsbethesdaplatform.cpp:2018
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142574860 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142574860;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574860 Fn_t;
extern uint64_t BSPlatform_BSModsManager_FlagContentAsync(void* apMgr, const char*, int32_t, const char*, Fn_t);

namespace BSPlatform {

struct SubMgr_142574860 {
    uint8_t dummy;
};

struct Platform_142574860 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_142574860* pMgr;

    uint64_t FlagContentAsync(const char* apStr, int32_t eType, const char* apReason, Fn_t cb);
};

// Forwards FlagContentAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574860
uint64_t Platform_142574860::FlagContentAsync(const char* apStr, int32_t eType, const char* apReason, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_FlagContentAsync(pMgr, apStr, eType, apReason, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142574860
#pragma pop_macro("_VARIADIC_MAX")
