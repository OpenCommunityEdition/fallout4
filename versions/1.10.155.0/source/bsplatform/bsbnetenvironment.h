#pragma once
#include "bscore/bsstring.h"
#include "bsplatform/bsplatformenums.h"

template <class T, int U> class DynamicMemoryManagementPol;

namespace BSPlatform {

class BSBNetEnvironment {
public:
    BSBNetEnvironment();
    void SetEnvironment(const char * apEnvironment, bool abAllowINIOverrides, bool abEditor, int aiIssuerId);
    BSPlatform::EnvironmentType QEnvironment() const;
    const char * QBeamKey() const;
    const char * QOAuthId() const;
    int QEntitlementsProductId() const;
    int QMotdProductId() const;
    const char * QLoggingKey() const;
    int QLoggingProductId() const;
    bool QEnableLogging() const;
    int QMinHttpResonseStatusToLog() const;
    bool QEnableEventLogging() const;
    bool QIsLiveEventLogging() const;
    const char * QAccountsURL() const;
    const char * QModsURL() const;
private:
    void SetToDevelopment(bool abEditor);
    void SetToTesting(bool abEditor);
    void SetToIntegration(bool abEditor);
    void SetToStaging(bool abEditor);
    void SetToCertification(bool abEditor);
    void SetToProduction(bool abEditor);
    void ApplyINIOverrides();
    void SetOrbis(int aiIssuerId);
    void SetDurango();
    BSPlatform::EnvironmentType eEnvironment;  // 0x0
    BSStringT<char, -1, DynamicMemoryManagementPol> sBeamKey;  // 0x8
    BSStringT<char, -1, DynamicMemoryManagementPol> sOAuthId;  // 0x18
    int iEntitlementsProductId;  // 0x28
    int iMotdProductId;  // 0x2c
    BSStringT<char, -1, DynamicMemoryManagementPol> sLoggingKey;  // 0x30
    int iLoggingProductId;  // 0x40
    bool bEnableLogging;  // 0x44
    int iMinHttpResonseStatusToLog;  // 0x48
    bool bEnableEventLogging;  // 0x4c
    bool bIsLiveEventLogging;  // 0x4d
    BSStringT<char, -1, DynamicMemoryManagementPol> sAccountsURL;  // 0x50
    BSStringT<char, -1, DynamicMemoryManagementPol> sModsURL;  // 0x60
};

}  // namespace BSPlatform
