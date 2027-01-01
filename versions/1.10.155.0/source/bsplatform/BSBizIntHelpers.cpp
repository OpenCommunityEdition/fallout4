#include <objbase.h>
#include <stdarg.h>
#include "bscore/bsstring.h"
#include "bsdevices/xprefsettings.h"
#include "bsplatform/bsbizinthelpers.h"
#include "bsplatform/bsbnetlogger.h"
#include "bssystemutilities/bssystemutility.h"

namespace BSPlatform { unsigned int QBizIntPlatformId(); }
namespace {

enum InternalEventType : unsigned int {
    Startup,
    Resume,
    Login,
    Refresh,
    Count,
};

enum class InternalEcosystemType : unsigned int {
    None,
    CreationClubMenu,
    ModsMenu,
    Count,
};

enum class BiActionType : unsigned int {
    None,
    MenuOpen,
    GameStart,
    GameResume,
    Count,
};

enum class BiReasonType : unsigned int {
    None,
    Login,
    Refresh,
    Startup,
    Count,
};

}

SettingT<INIPrefSettingCollection> uPersistentUuidData0("uPersistentUuidData0:Bethesda.net", 0u);
SettingT<INIPrefSettingCollection> uPersistentUuidData1("uPersistentUuidData1:Bethesda.net", 0u);
SettingT<INIPrefSettingCollection> uPersistentUuidData2("uPersistentUuidData2:Bethesda.net", 0u);
SettingT<INIPrefSettingCollection> uPersistentUuidData3("uPersistentUuidData3:Bethesda.net", 0u);

namespace {

const char *ToBiEventTypeString(InternalEventType aeIndex) {
    const char *array[Count];
    array[Startup] = "legacy_login";
    array[Resume] = "legacy_login";
    array[Login] = "legacy_login";
    array[Refresh] = "legacy_login";
    return array[aeIndex];
}

const char *ToBiEcosystemString(InternalEcosystemType aeIndex) {
    const char *array[static_cast<unsigned int>(InternalEcosystemType::Count)];
    array[static_cast<unsigned int>(InternalEcosystemType::None)] = "null";
    array[static_cast<unsigned int>(InternalEcosystemType::CreationClubMenu)] = "\"creators club\"";
    array[static_cast<unsigned int>(InternalEcosystemType::ModsMenu)] = "\"mods menu\"";
    return array[static_cast<unsigned int>(aeIndex)];
}

const BiActionType ToBiActionType(InternalEventType aeIndex) {
    BiActionType array[Count];
    array[Startup] = BiActionType::GameStart;
    array[Resume] = BiActionType::GameResume;
    array[Login] = BiActionType::MenuOpen;
    array[Refresh] = BiActionType::MenuOpen;
    return array[aeIndex];
}

const BiReasonType ToBiReasonType(InternalEventType aeIndex) {
    BiReasonType array[Count];
    array[Startup] = BiReasonType::Startup;
    array[Resume] = BiReasonType::Startup;
    array[Login] = BiReasonType::Login;
    array[Refresh] = BiReasonType::Refresh;
    return array[aeIndex];
}

const BSPlatform::BSBizIntEventManager::TrackedMenuType ToTrackedMenuType(BSPlatform::BizInt::ClientTrackingEventType aeIndex) {
    BSPlatform::BSBizIntEventManager::TrackedMenuType array[3];
    array[0] = BSPlatform::BSBizIntEventManager::MainMenu;
    array[1] = BSPlatform::BSBizIntEventManager::CreationClubMenu;
    array[2] = BSPlatform::BSBizIntEventManager::ModsMenu;
    return array[static_cast<unsigned int>(aeIndex)];
}

const InternalEcosystemType ToInternalEcossystemType(BSPlatform::BSBizIntEventManager::TrackedMenuType aeIndex) {
    InternalEcosystemType array[BSPlatform::BSBizIntEventManager::Count];
    array[BSPlatform::BSBizIntEventManager::Unknown] = InternalEcosystemType::None;
    array[BSPlatform::BSBizIntEventManager::MainMenu] = InternalEcosystemType::None;
    array[BSPlatform::BSBizIntEventManager::CreationClubMenu] = InternalEcosystemType::CreationClubMenu;
    array[BSPlatform::BSBizIntEventManager::ModsMenu] = InternalEcosystemType::ModsMenu;
    return array[aeIndex];
}

#ifndef BETAVERSION
void GenerateUuid(BSStaticStringT<40> &asUuidStringOut, bool abWriteToPrefs) {
    unsigned int uuidData[4];

    GUID uuid;
    CoCreateGuid(&uuid);

    uuidData[0] = uuid.Data1;
    uuidData[1] = (uuid.Data2 << 16) | uuid.Data3;
    uuidData[2] = (uuid.Data4[0] << 24) | (uuid.Data4[1] << 16) | (uuid.Data4[2] << 8) | uuid.Data4[3];
    uuidData[3] = (uuid.Data4[4] << 24) | (uuid.Data4[5] << 16) | (uuid.Data4[6] << 8) | uuid.Data4[7];

    asUuidStringOut.SPrintF("%08x-%04hx-%04hx-%04hx-%04hx%08x", uuidData[0], static_cast<unsigned short>(uuidData[1] >> 16), static_cast<unsigned short>(uuidData[1]), static_cast<unsigned short>(uuidData[2] >> 16),
                            static_cast<unsigned short>(uuidData[2]), uuidData[3]);

#ifdef BETAVERSION
    BSCoreMessage::DebugString("BSBizIntEventHelper: GenerateUuid: %s (%08x, %08x, %08x, %08x)%s", asUuidStringOut.QString(), uuidData[0],
                               uuidData[1], uuidData[2], uuidData[3], abWriteToPrefs ? " (saved)" : "");
#endif

    if (abWriteToPrefs) {
        uPersistentUuidData0 = uuidData[0];
        uPersistentUuidData1 = uuidData[1];
        uPersistentUuidData2 = uuidData[2];
        uPersistentUuidData3 = uuidData[3];

        SettingT<INIPrefSettingCollection>::QCollection().WriteSettingsToFile();
    }
}
#endif

#ifndef BETAVERSION
const void ClearPersistentUuid() {
#ifdef BETAVERSION
    BSCoreMessage::DebugString("BSBizIntEventHelper: ClearPersistentUuid");
#endif
    uPersistentUuidData0 = 0u;
    uPersistentUuidData1 = 0u;
    uPersistentUuidData2 = 0u;
    uPersistentUuidData3 = 0u;
}
#endif

#ifndef BETAVERSION
void GetPersistentUuid(BSStaticStringT<40> &asUuidStringOut) {
    if (!BSSystemUtility::QInstance().GetUserSignedIn()) {
        ClearPersistentUuid();
        asUuidStringOut = "";
    } else if (uPersistentUuidData0.UInt() == 0) {
        GenerateUuid(asUuidStringOut, true);
    } else {
        asUuidStringOut.SPrintF("%08x-%04hx-%04hx-%04hx-%04hx%08x", uPersistentUuidData0.UInt(), static_cast<unsigned short>(uPersistentUuidData1.UInt() >> 16),
                                static_cast<unsigned short>(uPersistentUuidData1.UInt()), static_cast<unsigned short>(uPersistentUuidData2.UInt() >> 16), static_cast<unsigned short>(uPersistentUuidData2.UInt()),
                                uPersistentUuidData3.UInt());
#ifdef BETAVERSION
        BSCoreMessage::DebugString("BSBizIntEventHelper: GetPersistentUuid: %s (%08x, %08x, %08x, %08x)", asUuidStringOut.QString(),
                                   uPersistentUuidData0.UInt(), uPersistentUuidData1.UInt(), uPersistentUuidData2.UInt(),
                                   uPersistentUuidData3.UInt());
#endif
    }
}
#endif

void LogClientEventToBNet(InternalEventType aeInternalEventType, const BSPlatform::BSBizIntEventManager &aBizIntEventManager,
                          const char *apFormat, ...) {
    char szBuffer[1024] = "";
    va_list args;
    va_start(args, apFormat);
    vsprintf_s(szBuffer, sizeof(szBuffer), apFormat, args);
    va_end(args);

    BSPlatform::BSEventLogInfo logEventInfo(BSPlatform::EventLogType::ClientSpecific, 0);
    logEventInfo.sBizIntEventType = ToBiEventTypeString(aeInternalEventType);
    logEventInfo.sSessionId = aBizIntEventManager.sSessionUuid.QString();

    char szPersistentUuid[260] = "null";
    if (!BSstrempty(aBizIntEventManager.sPersistentUuid.QString()))
        BSsprintf(szPersistentUuid, sizeof(szPersistentUuid), "\"%s\"", aBizIntEventManager.sPersistentUuid.QString());

    char szAccountId[260] = "null";
    if (!BSstrempty(aBizIntEventManager.sAccountId.QString()))
        BSsprintf(szAccountId, sizeof(szAccountId), "\"%s\"", aBizIntEventManager.sAccountId.QString());

    logEventInfo.sPayload.SPrintF(
        "{ \"account_id\": %s, \"action_type\": %u, \"reason\": %u, \"ecosystem\": %s, \"persistent_uuid\": %s }", szAccountId,
        ToBiActionType(aeInternalEventType), ToBiReasonType(aeInternalEventType),
        ToBiEcosystemString(ToInternalEcossystemType(aBizIntEventManager.eMenuTypeOn)), szPersistentUuid);

    BSPlatform::LogEventToBNet(logEventInfo, szBuffer);
}

}  // namespace

namespace BSPlatform {

unsigned int QBizIntPlatformId() {
    return 10;
}

void BSBizIntEventManager::HandleBNetInitialize() {
    HandleFirstPartyUserSignedIn();
}

void BSBizIntEventManager::HandleBNetShutdown() {}

#ifndef BETAVERSION
void BSBizIntEventManager::HandleBNetLogin(const char *apAccountId) {
    if (sSessionUuid.IsEmpty())
        GenerateUuid(sSessionUuid, false);

    if (sPersistentUuid.IsEmpty())
        GetPersistentUuid(sPersistentUuid);

    if (sAccountId != apAccountId)
        sAccountId = "";

    if (sAccountId.IsEmpty()) {
        sAccountId = apAccountId;
        LogClientEventToBNet(Login, *this, "BI Event: Login (Initial)");
    } else {
        LogClientEventToBNet(Refresh, *this, "BI Event: Login (Refresh)");
    }
}
#endif

void BSBizIntEventManager::HandleBNetLogout() {}

void BSBizIntEventManager::HandleClientTrackingEvent(BizInt::ClientTrackingEventType aeClientEvent) {
    eMenuTypeOn = ToTrackedMenuType(aeClientEvent);
}

#ifndef BETAVERSION
void BSBizIntEventManager::HandleFirstPartyUserSignedIn() {
    if (bDidInitialDauEvent)
        HandleFirstPartyUserSignedOut();

    bDidInitialDauEvent = true;
    GenerateUuid(sSessionUuid, false);
    GetPersistentUuid(sPersistentUuid);

    LogClientEventToBNet(Startup, *this, "BI Event: BSG DAU (BNET Initialize)");
}
#endif

void BSBizIntEventManager::HandleFirstPartyUserSignedOut() {
    bDidInitialDauEvent = false;
    sSessionUuid.Set("", 0);
    sPersistentUuid.Set("", 0);
    sAccountId.Set("", 0);
}

#ifndef BETAVERSION
void BSBizIntEventManager::HandleAppConstrained(bool aIsConstrained) {
    if (bDidInitialDauEvent && !aIsConstrained) {
        if (sSessionUuid.IsEmpty())
            GenerateUuid(sSessionUuid, false);

        if (sPersistentUuid.IsEmpty())
            GetPersistentUuid(sPersistentUuid);

        LogClientEventToBNet(Resume, *this, "BI Event: DAU Resume");
    }
}
#endif

}  // namespace BSPlatform
