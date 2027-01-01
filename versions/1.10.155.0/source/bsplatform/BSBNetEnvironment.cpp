#include "bscore/bsstring.h"
#include "bsmain/xinisetting.h"
#include "bsplatform/bsbnetenvironment.h"
#include "bsplatform/bsplatformenums.h"

namespace { extern const char *szTestingClientKey; }
namespace { extern const char *szTestingEditorKey; }
namespace { extern const char *szTestingOAuthId; }
namespace { extern const char *szTestingLoggingKey; }
namespace { extern bool bTestingEnableLogging; }
namespace { extern int iTestingMinHttpResonseStatusToLog; }
namespace { extern bool bTestingEnableEventLogging; }
namespace { extern bool bTestingIsLiveEventLogging; }
namespace { extern const char *szTestingAccountsURL; }
namespace { extern const char *szTestingModsURL; }
namespace { extern const char *szCertificationClientKey; }
namespace { extern const char *szCertificationEditorKey; }
namespace { extern const char *szCertificationOAuthId; }
namespace { extern const char *szCertificationLoggingKey; }
namespace { extern bool bCertificationEnableLogging; }
namespace { extern int iCertificationMinHttpResonseStatusToLog; }
namespace { extern bool bCertificationEnableEventLogging; }
namespace { extern bool bCertificationIsLiveEventLogging; }
namespace { extern const char *szCertificationAccountsURL; }
namespace { extern const char *szCertificationModsURL; }
namespace { extern const char *szDevelopmentClientKey; }
namespace { extern const char *szDevelopmentEditorKey; }
namespace { extern const char *szDevelopmentOAuthId; }
namespace { extern const char *szDevelopmentLoggingKey; }
namespace { extern bool bDevelopmentEnableLogging; }
namespace { extern int iDevelopmentMinHttpResonseStatusToLog; }
namespace { extern bool bDevelopmentEnableEventLogging; }
namespace { extern bool bDevelopmentIsLiveEventLogging; }
namespace { extern const char *szDevelopmentAccountsURL; }
namespace { extern const char *szDevelopmentModsURL; }
namespace { extern const char *szIntegrationClientKey; }
namespace { extern const char *szIntegrationEditorKey; }
namespace { extern const char *szIntegrationOAuthId; }
namespace { extern const char *szIntegrationLoggingKey; }
namespace { extern bool bIntegrationEnableLogging; }
namespace { extern int iIntegrationMinHttpResonseStatusToLog; }
namespace { extern bool bIntegrationEnableEventLogging; }
namespace { extern bool bIntegrationIsLiveEventLogging; }
namespace { extern const char *szIntegrationAccountsURL; }
namespace { extern const char *szIntegrationModsURL; }
namespace { extern const char *szStagingClientKey; }
namespace { extern const char *szStagingEditorKey; }
namespace { extern const char *szStagingOAuthId; }
namespace { extern const char *szStagingLoggingKey; }
namespace { extern bool bStagingEnableLogging; }
namespace { extern int iStagingMinHttpResonseStatusToLog; }
namespace { extern bool bStagingEnableEventLogging; }
namespace { extern bool bStagingIsLiveEventLogging; }
namespace { extern const char *szStagingAccountsURL; }
namespace { extern const char *szStagingModsURL; }
namespace { extern const char *szProductionClientKey; }
namespace { extern const char *szProductionEditorKey; }
namespace { extern const char *szProductionOAuthId; }
namespace { extern const char *szProductionLoggingKey; }
namespace { extern bool bProductionEnableLogging; }
namespace { extern int iProductionMinHttpResonseStatusToLog; }
namespace { extern bool bProductionEnableEventLogging; }
namespace { extern bool bProductionIsLiveEventLogging; }
namespace { extern const char *szProductionAccountsURL; }
namespace { extern const char *szProductionModsURL; }

SettingT<INISettingCollection> sBethesdaBeamKey("sBethesdaBeamKey:Bethesda.net", "");
SettingT<INISettingCollection> sBethesdaOAuthId("sBethesdaOAuthId:Bethesda.net", "");
SettingT<INISettingCollection> iBethesdaEntitlementsProductId("iBethesdaEntitlementsProductId:Bethesda.net", 0);
SettingT<INISettingCollection> iBethesdaMotdProductId("iBethesdaMotdProductId:Bethesda.net", 0);
SettingT<INISettingCollection> sBethesdaLoggingKey("sBethesdaLoggingKey:Bethesda.net", "");
SettingT<INISettingCollection> iBethesdaLoggingProductId("iBethesdaLoggingProductId:Bethesda.net", 0);
SettingT<INISettingCollection> iEnableLogging("iEnableLogging:Bethesda.net", -1);
SettingT<INISettingCollection> iMinHttpResonseStatusToLog("iMinHttpResonseStatusToLog:Bethesda.net", 0);
SettingT<INISettingCollection> iEnableEventLogging("iEnableEventLogging:Bethesda.net", -1);
SettingT<INISettingCollection> iIsLiveEventLogging("iIsLiveEventLogging:Bethesda.net", -1);
SettingT<INISettingCollection> sAccountsURL("sAccountsURL:Bethesda.net", "");
SettingT<INISettingCollection> sModsURL("sModsURL:Bethesda.net", "");

namespace BSPlatform {

BSBNetEnvironment::BSBNetEnvironment() :
    eEnvironment(Unknown), iEntitlementsProductId(0), iMotdProductId(0), iLoggingProductId(0), bEnableLogging(false),
    iMinHttpResonseStatusToLog(0), bEnableEventLogging(false), bIsLiveEventLogging(false) {}

void BSBNetEnvironment::SetEnvironment(const char *apEnvironment, bool abAllowINIOverrides, bool abEditor, int aiIssuerId) {
    if (BSstricmp(apEnvironment, "Auto") == 0) {
        SetToProduction(abEditor);
    } else if (BSstricmp(apEnvironment, "Dev") == 0 || BSstricmp(apEnvironment, "Development") == 0 ||
               BSstricmp(apEnvironment, "Sandbox") == 0) {
        SetToDevelopment(abEditor);
    } else if (BSstricmp(apEnvironment, "Test") == 0 || BSstricmp(apEnvironment, "Testing") == 0 || BSstricmp(apEnvironment, "QA") == 0) {
        SetToTesting(abEditor);
    } else if (BSstricmp(apEnvironment, "Int") == 0 || BSstricmp(apEnvironment, "Integration") == 0 ||
               BSstricmp(apEnvironment, "BGS") == 0) {
        SetToIntegration(abEditor);
    } else if (BSstricmp(apEnvironment, "Stage") == 0 || BSstricmp(apEnvironment, "Staging") == 0) {
        SetToStaging(abEditor);
    } else if (BSstricmp(apEnvironment, "Cert") == 0 || BSstricmp(apEnvironment, "CertB") == 0 ||
               BSstricmp(apEnvironment, "Certification") == 0) {
        SetToCertification(abEditor);
    } else if (BSstricmp(apEnvironment, "Prod") == 0 || BSstricmp(apEnvironment, "Production") == 0 ||
               BSstricmp(apEnvironment, "Live") == 0) {
        SetToProduction(abEditor);
    }

    if (abAllowINIOverrides)
        ApplyINIOverrides();
}

int BSBNetEnvironment::QMinHttpResonseStatusToLog() const {
    return 400;
}

void BSBNetEnvironment::SetToDevelopment(bool abEditor) {
    eEnvironment = Development;
    sBeamKey.Set(abEditor ? szDevelopmentEditorKey : szDevelopmentClientKey, 0);
    sOAuthId.Set(szDevelopmentOAuthId, 0);
    iEntitlementsProductId = 5;
    iMotdProductId = 6;
    sLoggingKey.Set(szDevelopmentLoggingKey, 0);
    iLoggingProductId = 1;
    bEnableLogging = bDevelopmentEnableLogging;
    iMinHttpResonseStatusToLog = iDevelopmentMinHttpResonseStatusToLog;
    bEnableEventLogging = bDevelopmentEnableEventLogging;
    bIsLiveEventLogging = bDevelopmentIsLiveEventLogging;
    sAccountsURL.Set(szDevelopmentAccountsURL, 0);
    sModsURL.Set(szDevelopmentModsURL, 0);
}

void BSBNetEnvironment::SetToTesting(bool abEditor) {
    eEnvironment = Testing;
    sBeamKey.Set(abEditor ? szTestingEditorKey : szTestingClientKey, 0);
    sOAuthId.Set(szTestingOAuthId, 0);
    iEntitlementsProductId = 5;
    iMotdProductId = 8;
    sLoggingKey.Set(szTestingLoggingKey, 0);
    iLoggingProductId = 97;
    bEnableLogging = bTestingEnableLogging;
    iMinHttpResonseStatusToLog = iTestingMinHttpResonseStatusToLog;
    bEnableEventLogging = bTestingEnableEventLogging;
    bIsLiveEventLogging = bTestingIsLiveEventLogging;
    sAccountsURL.Set(szTestingAccountsURL, 0);
    sModsURL.Set(szTestingModsURL, 0);
}

void BSBNetEnvironment::SetToIntegration(bool abEditor) {
    eEnvironment = Integration;
    sBeamKey.Set(abEditor ? szIntegrationEditorKey : szIntegrationClientKey, 0);
    sOAuthId.Set(szIntegrationOAuthId, 0);
    iEntitlementsProductId = 5;
    iMotdProductId = 8;
    sLoggingKey.Set(szIntegrationLoggingKey, 0);
    iLoggingProductId = 70;
    bEnableLogging = bIntegrationEnableLogging;
    iMinHttpResonseStatusToLog = iIntegrationMinHttpResonseStatusToLog;
    bEnableEventLogging = bIntegrationEnableEventLogging;
    bIsLiveEventLogging = bIntegrationIsLiveEventLogging;
    sAccountsURL.Set(szIntegrationAccountsURL, 0);
    sModsURL.Set(szIntegrationModsURL, 0);
}

void BSBNetEnvironment::SetToStaging(bool abEditor) {
    eEnvironment = Staging;
    sBeamKey.Set(abEditor ? szStagingEditorKey : szStagingClientKey, 0);
    sOAuthId.Set(szStagingOAuthId, 0);
    iEntitlementsProductId = 5;
    iMotdProductId = 8;
    sLoggingKey.Set(szStagingLoggingKey, 0);
    iLoggingProductId = 70;
    bEnableLogging = bStagingEnableLogging;
    iMinHttpResonseStatusToLog = iStagingMinHttpResonseStatusToLog;
    bEnableEventLogging = bStagingEnableEventLogging;
    bIsLiveEventLogging = bStagingIsLiveEventLogging;
    sAccountsURL.Set(szStagingAccountsURL, 0);
    sModsURL.Set(szStagingModsURL, 0);
}

void BSBNetEnvironment::SetToCertification(bool abEditor) {
    eEnvironment = Cert;
    sBeamKey.Set(abEditor ? szCertificationEditorKey : szCertificationClientKey, 0);
    sOAuthId.Set(szCertificationOAuthId, 0);
    iEntitlementsProductId = 4;
    iMotdProductId = 6;
    sLoggingKey.Set(szCertificationLoggingKey, 0);
    iLoggingProductId = 73;
    bEnableLogging = bCertificationEnableLogging;
    iMinHttpResonseStatusToLog = iCertificationMinHttpResonseStatusToLog;
    bEnableEventLogging = bCertificationEnableEventLogging;
    bIsLiveEventLogging = bCertificationIsLiveEventLogging;
    sAccountsURL.Set(szCertificationAccountsURL, 0);
    sModsURL.Set(szCertificationModsURL, 0);
}

void BSBNetEnvironment::SetToProduction(bool abEditor) {
    eEnvironment = Production;
    sBeamKey.Set(abEditor ? szProductionEditorKey : szProductionClientKey, 0);
    sOAuthId.Set(szProductionOAuthId, 0);
    iEntitlementsProductId = 4;
    iMotdProductId = 6;
    sLoggingKey.Set(szProductionLoggingKey, 0);
    iLoggingProductId = 76;
    bEnableLogging = bProductionEnableLogging;
    iMinHttpResonseStatusToLog = iProductionMinHttpResonseStatusToLog;
    bEnableEventLogging = bProductionEnableEventLogging;
    bIsLiveEventLogging = bProductionIsLiveEventLogging;
    sAccountsURL.Set(szProductionAccountsURL, 0);
    sModsURL.Set(szProductionModsURL, 0);
}

void BSBNetEnvironment::ApplyINIOverrides() {
    BSString sbethesdaBeamKey(sBethesdaBeamKey.String());
    if (!sbethesdaBeamKey.IsEmpty())
        sBeamKey = sbethesdaBeamKey;

    BSString sbethesdaOAuthId(sBethesdaOAuthId.String());
    if (!sbethesdaOAuthId.IsEmpty())
        sOAuthId = sbethesdaOAuthId;

    int ibethesdaEntitlementsProductId = iBethesdaEntitlementsProductId.Int();
    if (ibethesdaEntitlementsProductId > 0)
        iEntitlementsProductId = ibethesdaEntitlementsProductId;

    int ibethesdaMotdProductId = iBethesdaMotdProductId.Int();
    if (ibethesdaMotdProductId > 0)
        iMotdProductId = ibethesdaMotdProductId;

    BSString sbethesdaLoggingKey(sBethesdaLoggingKey.String());
    if (!sbethesdaLoggingKey.IsEmpty())
        sLoggingKey = sbethesdaLoggingKey;

    int ibethesdaLoggingProductId = iBethesdaLoggingProductId.Int();
    if (ibethesdaLoggingProductId > 0)
        iLoggingProductId = ibethesdaLoggingProductId;

    int ienableLogging = iEnableLogging.Int();
    if (ienableLogging >= 0)
        bEnableLogging = ienableLogging != 0;

    int iminHttpResonseStatusToLog = ::iMinHttpResonseStatusToLog.Int();
    if (iminHttpResonseStatusToLog != 0)
        iMinHttpResonseStatusToLog = iminHttpResonseStatusToLog;

    int ienableEventLogging = iEnableEventLogging.Int();
    if (ienableEventLogging >= 0)
        bEnableEventLogging = ienableEventLogging != 0;

    int iisLiveEventLogging = iIsLiveEventLogging.Int();
    if (iisLiveEventLogging >= 0)
        bIsLiveEventLogging = iisLiveEventLogging != 0;

    BSString saccountsURL(::sAccountsURL.String());
    if (!saccountsURL.IsEmpty())
        sAccountsURL = saccountsURL;

    BSString smodsURL(::sModsURL.String());
    if (!smodsURL.IsEmpty())
        sModsURL = smodsURL;
}

void BSBNetEnvironment::SetOrbis(int aiIssuerId) {}

void BSBNetEnvironment::SetDurango() {}

}  // namespace BSPlatform
