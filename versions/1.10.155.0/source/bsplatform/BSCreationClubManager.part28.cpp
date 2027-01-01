#include "f4_common.h"
#define _VARIADIC_MAX 10
#include "BSTArray.h"
#include <functional>

// @f4 0x1425c53b0
// BSPlatform::BSCreationClubManager::RefreshXboxOneEntitlements   bscreationclubmanager.cpp:725
namespace f4m_1425c53c0 {
extern "C" __declspec(dllimport) void DAT_143048b18(void*, int);
extern uint8_t DAT_143048af8[];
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

int BSPlatform_BSCreationClubManager_RefreshXboxOneEntitlements(Manager* self)
{
    int eresult = 4;
    try {
        if (self->pParent && self->pParent->flag && self->pAccountManager && BSPlatform_BSBNetAccountManager_IsLoggedIn(self->pAccountManager, true)) {
            Callback cb;
            cb.vftable = DAT_143048af8;
            cb.context = &eresult;
            cb.self = &cb.vftable;
            DAT_143048b18(&cb, 0);
            return 2;
        }
    } catch (...) {
        throw;
    }
    return 7;
}
}   // namespace f4m_1425c53c0
