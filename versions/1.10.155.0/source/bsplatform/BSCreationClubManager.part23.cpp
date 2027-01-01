#include "f4_common.h"
#define _VARIADIC_MAX 10
#include "BSTArray.h"
#include <functional>

// @f4 0x1425c52d0
// BSPlatform::BSCreationClubManager::RefreshPS4Entitlements   bscreationclubmanager.cpp:660
namespace f4m_1425c52e0 {
extern "C" __declspec(dllimport) void DAT_143048ad8(void*, int);
extern uint8_t DAT_143048ab8[];
bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void*, bool);

struct Parent {
    uint8_t pad[0xa];
    uint8_t flag; // +0xa
};

struct Manager {
    Parent* pParent;       // +0x0
    void* pAccountManager; // +0x8
    uint8_t pad[0x20];     // +0x10
};

struct Callback {
    void* vftable;     // +0x0
    void* context;     // +0x8
    uint8_t pad[0x8];  // +0x10
    void* self;        // +0x18
};

int BSPlatform_BSCreationClubManager_RefreshPS4Entitlements(Manager* self)
{
    int eresult = 4;
    try {
        if (self->pParent && self->pParent->flag && self->pAccountManager && BSPlatform_BSBNetAccountManager_IsLoggedIn(self->pAccountManager, true)) {
            Callback cb;
            cb.vftable = DAT_143048ab8;
            cb.context = &eresult;
            cb.self = &cb.vftable;
            DAT_143048ad8(&cb, 0);
            return 2;
        }
    } catch (...) {
        throw;
    }
    return 7;
}
}   // namespace f4m_1425c52e0
