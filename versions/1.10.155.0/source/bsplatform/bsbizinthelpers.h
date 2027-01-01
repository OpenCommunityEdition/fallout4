#pragma once
#include "bscore/bsstring.h"
#include "bsplatform/bsplatformenums.h"

template <class T, int U> class DynamicMemoryManagementPol;

namespace BSPlatform {

class BSBizIntEventManager {
public:
    enum TrackedMenuType : unsigned int {
        Unknown,
        MainMenu,
        CreationClubMenu,
        ModsMenu,
        Count,
    };
    BSBizIntEventManager() : eMenuTypeOn(Unknown), bDidInitialDauEvent(false) {}
    void HandleBNetInitialize();
    void HandleBNetShutdown();
    void HandleBNetLogin(const char * apAccountId);
    void HandleBNetLogout();
    void HandleClientTrackingEvent(BSPlatform::BizInt::ClientTrackingEventType aeClientEvent);
    void HandleFirstPartyUserSignedIn();
    void HandleFirstPartyUserSignedOut();
    void HandleAppConstrained(bool aIsConstrained);
    BSStaticStringT<40> sSessionUuid;  // 0x0
    BSStaticStringT<40> sPersistentUuid;  // 0x38
    BSStringT<char, -1, DynamicMemoryManagementPol> sAccountId;  // 0x70
    BSPlatform::BSBizIntEventManager::TrackedMenuType eMenuTypeOn;  // 0x80
    bool bDidInitialDauEvent;  // 0x84
};

}  // namespace BSPlatform
