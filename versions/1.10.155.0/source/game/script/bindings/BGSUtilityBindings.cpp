#include "bscore/bsrandom.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstimer.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsscript/bsscriptarraywrapper.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "bsscript/bsscriptvariable.h"
#include "game/ai/playercharacter.h"
#include "game/misc/calendar.h"
#include "game/misc/main.h"
#include "game/script/bgsgamevm.h"
#include "game/script/eventhandlers/bgsgamescripttimereventhandler.h"
#include "shared/misc/date.h"
#ifdef BETAVERSION
#include <float.h>
#include "bscore/bstevent.h"
#include "bscore/memorydefs.h"
#include "bssystemmonitor/bsperfbudgetmanager.h"
#include "game/script/bindings/bgsutilitybindings.local.h"
#endif

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSUtilityBindings.cpp"
#include <math.h>

#ifdef BETAVERSION
namespace BSPerfBudget { void QueueEnable(bool); }
namespace BSPerfBudget { void RegisterSink(TYPE, BSTEventSink<FrameCaptured> *); }
namespace BSPerfBudget { void UnregisterSink(TYPE, BSTEventSink<FrameCaptured> *); }
namespace MemoryBudget { unsigned int GetBudget(MEM_GROUP); }

SettingT<INISettingCollection> sEventDataEndpoint("sEventDataEndpoint:Debug", "http://events.bgs.local/events/submit");

SettingT<INISettingCollection> sTestDataEndpoint("sTestDataEndpoint:Debug", "http://tests.bgs.local/tests/submit");
#endif

namespace GameScript { namespace {

bool latentST_Utility_CallGlobalFunction(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1,
                                         const BSFixedString &arg2, BSScript::ArrayWrapper<BSScript::Variable> arg3) {
    // the names can be in the stack, which is gone when the function runs
    BSFixedString scriptName(arg1);
    BSFixedString functionName(arg2);
    GameVM::QInstance().CallGlobalFunctionLatent(
        scriptName, functionName,
        [&arg3, apVM](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
            arg3.GetArrayCopy(arArgs, *apVM);
            return true;
        },
        auiStackID);
    return true;
}

void st_Utility_CallGlobalFunctionNoWait(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1,
                                         const BSFixedString &arg2, BSScript::ArrayWrapper<BSScript::Variable> arg3) {
    const bool success = apVM->DispatchStaticCall(arg1, arg2, [&arg3, apVM](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
        arg3.GetArrayCopy(arArgs, *apVM);
        return true;
    });
    if (!success) {
        apVM->PostErrorToLogger(
            [&arg1, &arg2](BSFixedString &arMessage) {
                BSStaticStringT<1024> buffer;
                buffer.SPrintF("Failed to call global function %s.%s - script or function name likely invalid",
                               static_cast<const char *>(arg1), static_cast<const char *>(arg2));
                arMessage << buffer.QString();
            },
            auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

BSFixedString st_Utility_GameTimeToString(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, float arg1) {
    Date kDate;
    Calendar::GetDateFromDaysPassed(kDate, arg1);
    float fHour = Calendar::GetHourFromDaysPassed(arg1);
    float fMinutes = Calendar::GetMinutesFromDaysPassed(arg1);

    char sBuffer[120] = "";
    BSsprintf(sBuffer, sizeof(sBuffer), "%02u/%02hu/%04hu %02u:%02u", kDate.GetMonth(), kDate.GetDay(), kDate.GetYear(),
              static_cast<unsigned int>(floor(fHour)), static_cast<unsigned int>(floor(fMinutes)));
    return BSFixedString(sBuffer);
}

float st_Utility_GetCurrentRealTime(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    return appTimer.GetTimeSeconds();
}

unsigned int st_Utility_GetCurrentStackID(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return auiValue;
}

int GenerateRandomInt(int auiMin, int auiMax) {
    if (auiMin > auiMax) {
        int temp = auiMin;
        auiMin = auiMax;
        auiMax = temp;
    }
    return RandomInt(auiMin, auiMax);
}

float GenerateRandomFloat(float afMin, float afMax) {
    if (afMin > afMax) {
        float temp = afMin;
        afMin = afMax;
        afMax = temp;
    }
    return RandomFloat(afMin, afMax);
}

// The settings of the player's preferences are in another collection.
SettingT<INISettingCollection> *GetSetting(const BSFixedString &astrName) {
    SettingT<INISettingCollection> *pSetting =
        static_cast<SettingT<INISettingCollection> *>(SettingT<INISettingCollection>::QCollection().GetPtr(static_cast<const char *>(astrName)));
    if (!pSetting) {
        pSetting = static_cast<SettingT<INISettingCollection> *>(
            SettingT<INIPrefSettingCollection>::QCollection().GetPtr(static_cast<const char *>(astrName)));
    }
    return pSetting;
}

void st_Utility_SetINIBool(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1, bool arg2) {
    SettingT<INISettingCollection> *pSetting = GetSetting(arg1);
    if (pSetting) {
        if (pSetting->DataType() == Setting::ST_BINARY) {
            *pSetting = arg2;
        } else {
            char sBuffer[1024];
            BSsprintf(sBuffer, sizeof(sBuffer), "INI setting \"%s\" is not a boolean", static_cast<const char *>(arg1));
            apVM->PostErrorToLogger(sBuffer, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        char sBuffer[1024];
        BSsprintf(sBuffer, sizeof(sBuffer), "INI setting \"%s\" does not exist", static_cast<const char *>(arg1));
        apVM->PostErrorToLogger(sBuffer, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void st_Utility_SetINIFloat(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1, float arg2) {
    SettingT<INISettingCollection> *pSetting = GetSetting(arg1);
    if (pSetting) {
        if (pSetting->DataType() == Setting::ST_FLOAT) {
            *pSetting = arg2;
        } else {
            char sBuffer[1024];
            BSsprintf(sBuffer, sizeof(sBuffer), "INI setting \"%s\" is not a float", static_cast<const char *>(arg1));
            apVM->PostErrorToLogger(sBuffer, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        char sBuffer[1024];
        BSsprintf(sBuffer, sizeof(sBuffer), "INI setting \"%s\" does not exist", static_cast<const char *>(arg1));
        apVM->PostErrorToLogger(sBuffer, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void st_Utility_SetINIInt(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1, int arg2) {
    SettingT<INISettingCollection> *pSetting = GetSetting(arg1);
    if (pSetting) {
        if (pSetting->DataType() == Setting::ST_INT) {
            *pSetting = arg2;
        } else {
            char sBuffer[1024];
            BSsprintf(sBuffer, sizeof(sBuffer), "INI setting \"%s\" is not an int", static_cast<const char *>(arg1));
            apVM->PostErrorToLogger(sBuffer, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        char sBuffer[1024];
        BSsprintf(sBuffer, sizeof(sBuffer), "INI setting \"%s\" does not exist", static_cast<const char *>(arg1));
        apVM->PostErrorToLogger(sBuffer, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void st_Utility_SetINIString(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1,
                             const BSFixedString &arg2) {
    SettingT<INISettingCollection> *pSetting = GetSetting(arg1);
    if (pSetting) {
        if (pSetting->DataType() == Setting::ST_STRING) {
            *pSetting = static_cast<const char *>(arg2);
        } else {
            char sBuffer[1024];
            BSsprintf(sBuffer, sizeof(sBuffer), "INI setting \"%s\" is not a string", static_cast<const char *>(arg1));
            apVM->PostErrorToLogger(sBuffer, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        char sBuffer[1024];
        BSsprintf(sBuffer, sizeof(sBuffer), "INI setting \"%s\" does not exist", static_cast<const char *>(arg1));
        apVM->PostErrorToLogger(sBuffer, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

bool latentST_Utility_Wait(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer, float afValue) {
    TimerEventHandler::QInstance().WaitLatent(afValue, auiValue, apIVirtualMachine);
    return true;
}

bool latentST_Utility_WaitGameTime(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer, float afValue) {
    TimerEventHandler::QInstance().WaitGameTimeLatent(afValue, auiValue, apIVirtualMachine);
    return true;
}

bool latentST_Utility_WaitMenuMode(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer, float afValue) {
    TimerEventHandler::QInstance().WaitMenuModeLatent(afValue, auiValue, apIVirtualMachine);
    return true;
}

#ifdef BETAVERSION
void FrameRateCapture::StartFrameRateCapture() {
    fMinFrameRate = FLT_MAX;
    fMaxFrameRate = 0.0f;
    uiFramesCaptured = 0;
    fTotalTime = 0.0f;
    BSPerfBudget::QueueEnable(true);
    BSPerfBudget::RegisterSink(BSPerfBudget::TYPE_CPU, this);
}

void FrameRateCapture::EndFrameRateCapture() {
    BSPerfBudget::UnregisterSink(BSPerfBudget::TYPE_CPU, this);
    BSPerfBudget::QueueEnable(false);
}

float FrameRateCapture::GetAverage() const {
    if (uiFramesCaptured != 0 && fTotalTime > 0.0f)
        return static_cast<float>(uiFramesCaptured) / fTotalTime;
    return 0.0f;
}

float FrameRateCapture::QMin() const {
    return fMinFrameRate;
}

float FrameRateCapture::QMax() const {
    return fMaxFrameRate;
}
#endif

bool latentST_Utility_CaptureFrameRate(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, unsigned int) {
    apVM->PostErrorToLogger("CaptureFrameRate not supported on non-betaversion builds.", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return true;
}

void st_Utility_StartFrameRateCapture(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    apVM->PostErrorToLogger("StartFrameRateCapture not supported on non-betaversion builds.", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

void st_Utility_EndFrameRateCapture(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    apVM->PostErrorToLogger("EndFrameRateCapture not supported on non-betaversion builds.", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

float st_Utility_GetAverageFrameRate(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    float fRetVal = 0.0f;
    apVM->PostErrorToLogger("GetAverageFrameRate not supported on non-betaversion builds.", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return fRetVal;
}

float st_Utility_GetMinFrameRate(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    float fRetVal = 0.0f;
    apVM->PostErrorToLogger("GetMinFrameRate not supported on non-betaversion builds.", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return fRetVal;
}

float st_Utility_GetMaxFrameRate(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    float fRetVal = 0.0f;
    apVM->PostErrorToLogger("GetMaxFrameRate not supported on non-betaversion builds.", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return fRetVal;
}

void st_Utility_EnterTestData(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &,
                              const BSFixedString &, const BSFixedString &, const BSFixedString &, const BSFixedString &) {
    apVM->PostErrorToLogger("EnterTestData not supported on Win32, non-betaversion, or non-profile builds.", auiStackID,
                            BSScript::ErrorLogger::ERR_ERROR);
}

void st_Utility_PostStartUpTimes(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    apVM->PostErrorToLogger("PostStartUpTimes not supported on non-betaversion builds.", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

#ifdef BETAVERSION
bool CellFootprintCapture::OverBudget(unsigned int auiBudgetNumber) {
    return uiBudgetTotals[auiBudgetNumber] > MemoryBudget::GetBudget(static_cast<MEM_GROUP>(auiBudgetNumber));
}

unsigned int CellFootprintCapture::GetBudgetCount() {
    return 21;
}
#endif

BSFixedString st_Utility_GetCurrentMemory(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    BSFixedString sRetVal;
    apVM->PostErrorToLogger("GetCurrentMemory not supported when memory tracking is disabled.", auiStackID,
                            BSScript::ErrorLogger::ERR_ERROR);
    return sRetVal;
}

unsigned int st_Utility_GetBudgetCount(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    unsigned int uiRetVal = 0;
    apVM->PostErrorToLogger("GetBudgetCount not supported when memory tracking is disabled.", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return uiRetVal;
}

BSFixedString st_Utility_GetCurrentBudget(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, unsigned int) {
    BSFixedString sRetVal;
    apVM->PostErrorToLogger("GetCurrentBudget not supported when memory tracking is disabled.", auiStackID,
                            BSScript::ErrorLogger::ERR_ERROR);
    return sRetVal;
}

BSFixedString st_Utility_GetBudgetLimit(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, unsigned int) {
    BSFixedString sRetVal;
    apVM->PostErrorToLogger("GetBudgetLimit not supported when memory tracking is disabled.", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return sRetVal;
}

bool st_Utility_OverBudget(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, unsigned int) {
    bool bRetVal = false;
    apVM->PostErrorToLogger("OverBudget not supported when memory tracking is disabled.", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return bRetVal;
}

BSFixedString st_Utility_GetBudgetName(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, unsigned int) {
    BSFixedString sRetVal;
    apVM->PostErrorToLogger("GetBudgetName not supported when memory tracking is disabled.", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return sRetVal;
}

}}  // namespace GameScript

namespace GameScript {

void BindUtilityToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 870);

    BIND_LATENT_STATIC(3, Utility, CallGlobalFunction, BSScript::Variable, const BSFixedString &, const BSFixedString &,
                       BSScript::ArrayWrapper<BSScript::Variable>);
    apVM->SetCallableFromTasklets("Utility", "CallGlobalFunction", true);
    BIND_STATIC(3, Utility, CallGlobalFunctionNoWait, void, const BSFixedString &, const BSFixedString &,
                BSScript::ArrayWrapper<BSScript::Variable>);
    apVM->SetCallableFromTasklets("Utility", "CallGlobalFunctionNoWait", true);
    BIND_STATIC(1, Utility, GameTimeToString, BSFixedString, float);
    BIND_INLINE_STATIC_0(Utility, GetCurrentGameTime, float, return Calendar::QInstance().GetDaysPassedExact());
    BIND_STATIC(0, Utility, GetCurrentRealTime, float);
    BIND_STATIC(0, Utility, GetCurrentStackID, unsigned int);
    BIND_INLINE_STATIC_0(Utility, IsInMenuMode, bool, return appMain->IsInMenuMode());
    BIND_INLINE_STATIC_2(Utility, RandomInt, int, int, int, return GenerateRandomInt(arg1, arg2));
    BIND_INLINE_STATIC_2(Utility, RandomFloat, float, float, float, return GenerateRandomFloat(arg1, arg2));
    BIND_STATIC(2, Utility, SetINIBool, void, const BSFixedString &, bool);
    BIND_STATIC(2, Utility, SetINIFloat, void, const BSFixedString &, float);
    BIND_STATIC(2, Utility, SetINIInt, void, const BSFixedString &, int);
    BIND_STATIC(2, Utility, SetINIString, void, const BSFixedString &, const BSFixedString &);
    BIND_LATENT_STATIC(1, Utility, Wait, void, float);
    BIND_LATENT_STATIC(1, Utility, WaitGameTime, void, float);
    BIND_LATENT_STATIC(1, Utility, WaitMenuMode, void, float);
    BIND_LATENT_STATIC(1, Utility, CaptureFrameRate, const BSFixedString &, unsigned int);
    BIND_STATIC(0, Utility, StartFrameRateCapture, void);
    BIND_STATIC(0, Utility, EndFrameRateCapture, void);
    BIND_STATIC(0, Utility, GetAverageFrameRate, float);
    BIND_STATIC(0, Utility, GetMinFrameRate, float);
    BIND_STATIC(0, Utility, GetMaxFrameRate, float);
    BIND_STATIC(5, Utility, EnterTestData, void, const BSFixedString &, const BSFixedString &, const BSFixedString &,
                const BSFixedString &, const BSFixedString &);
    BIND_STATIC(0, Utility, PostStartUpTimes, void);
    BIND_STATIC(0, Utility, GetCurrentMemory, BSFixedString);
    BIND_STATIC(0, Utility, GetBudgetCount, unsigned int);
    BIND_STATIC(1, Utility, GetCurrentBudget, BSFixedString, unsigned int);
    BIND_STATIC(1, Utility, GetBudgetLimit, BSFixedString, unsigned int);
    BIND_STATIC(1, Utility, OverBudget, bool, unsigned int);
    BIND_STATIC(1, Utility, GetBudgetName, BSFixedString, unsigned int);
}

}  // namespace GameScript
