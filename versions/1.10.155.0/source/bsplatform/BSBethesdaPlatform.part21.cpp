#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdlib.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <functional>
#include <utility>

// @f4 0x142572950
// BSPlatform::BSBethesdaPlatform::IsLoggedIn   bsbethesdaplatform.cpp:333
namespace f4m_142572960 {
struct UpdateHandler;

struct UpdateState
{
    void* dispatch;
    bool active;
    bool attached;
    bool ready;
    uint8_t instanceData[0x95];
    UpdateHandler* handler;
};

bool BSPlatform_BSBNetAccountManager_IsLoggedIn(UpdateHandler* handler, bool advance);

bool BSPlatform_BSBethesdaPlatform_IsLoggedIn(const UpdateState* state, bool advance)
{
    if (state->attached && state->ready)
    {
        UpdateHandler* handler = state->handler;
        if (handler)
        {
            return BSPlatform_BSBNetAccountManager_IsLoggedIn(handler, advance);
        }
    }
    return false;
}
}   // namespace f4m_142572960

// @f4 0x142572980
// BSPlatform::BSBethesdaPlatform::Login   bsbethesdaplatform.cpp:354
namespace f4m_142572990 {
extern int BSPlatform_BSBNetAccountManager_Login(void* object);

class Object
{
public:
    int BSPlatform_BSBethesdaPlatform_Login();

    uint8_t unknown000[0x9];
    uint8_t unknown009;
    uint8_t unknown00a[0x96];
    void* unknown0a0;
};

int Object::BSPlatform_BSBethesdaPlatform_Login()
{
    if (unknown009 != 0) {
        if (unknown0a0 != NULL)
            return BSPlatform_BSBNetAccountManager_Login(unknown0a0);
        return 6;
    }
    return 5;
}
}   // namespace f4m_142572990

// @f4 0x1425729b0
// BSPlatform::BSBethesdaPlatform::LoginAsync   bsbethesdaplatform.cpp:384
namespace f4m_1425729c0 {
namespace BSPlatform
{
    enum BNetResult { BNET_OK = 0 };

    typedef std::function<void (BNetResult, uint64_t)> LoginCallback;

    class BSBNetAccountManager
    {
    public:
        uint64_t LoginAsync(const char* apUsername, const char* apPassword, LoginCallback aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();
        uint64_t LoginAsync(const char* apUsername, const char* apPassword, LoginCallback aCallback);

        char pad08[1];
        bool bEnablePlatform;                   // 0x09
        char pad0a[0xa0 - 0x0a];
        BSBNetAccountManager* pAccountManager;  // 0xa0
    };

    // src: PC_PDB_2019 0x1425729c0
    uint64_t BSBethesdaPlatform::LoginAsync(const char* apUsername, const char* apPassword, LoginCallback aCallback)
    {
        uint64_t result = (uint64_t)-1;
        if (bEnablePlatform && pAccountManager)
            result = pAccountManager->LoginAsync(apUsername, apPassword, aCallback);
        return result;
    }
}
}   // namespace f4m_1425729c0
