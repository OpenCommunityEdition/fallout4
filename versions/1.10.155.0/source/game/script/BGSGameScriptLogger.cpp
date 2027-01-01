#include "bscore/memorymanager.h"
#include "bsmain/bslog.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsscript/bsscripterrorlogger.h"
#include "game/script/bgsgamescriptlogger.h"

extern SettingT<INISettingCollection> bVMEnableLogging;

SettingT<INISettingCollection> bVMEnableLogging("bEnableLogging:Papyrus", false);

namespace GameScript {

Logger::~Logger() {
    BSLog *pLog2 = pLog;
    delete pLog2;
}

void Logger::Flush() {
    BSLog *pLog2 = GetLog();
    if (pLog2)
        pLog2->FlushBuffer(pLog2->QBufferSize(), true);
}

void Logger::PostErrorImpl(const BSScript::ICachedErrorMessage &aErrMsg, BSScript::ErrorLogger::Severity aeSeverity) {
    BSLog *pLogToUse = GetLog();
    if (pLogToUse) {
        BSFixedString sErrorMsg;
        aErrMsg.GetErrorMsg(sErrorMsg);
        pLogToUse->WriteEntry(sErrorMsg, false);
    }
    if (aeSeverity >= BSScript::ErrorLogger::ERR_ERROR) {
        // the debug version shows these on the screen, too
        BSFixedString sErrorMsg;
        aErrMsg.GetErrorMsg(sErrorMsg);
    }
}

BSLog *Logger::GetLog() {
    BSLog *pLogToUse = 0;
    if (bVMEnableLogging.Bool()) {
        if (!pLog)
            pLog = new BSLog(QName(), sLogFolder, true, 4, 2048);
        pLogToUse = pLog;
    }
    return pLogToUse;
}

}  // namespace GameScript
