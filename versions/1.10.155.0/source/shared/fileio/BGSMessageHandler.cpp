#include <stdarg.h>
#include <stdio.h>
#include "bscore/bscoremessage.h"
#include "bscore/bsstring.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bsmain/bsutilities.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bssystemfile.h"
#include "shared/fileio/bgsmessagehandler.local.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\FileIO\\BGSMessageHandler.cpp"
namespace BSCoreMessage { void RegisterSink(BSTEventSink<Event> *apSink); void UnregisterSink(BSTEventSink<Event> *apSink); void SetMessageEnabled(MessageEventType aeType, bool abEnabled); }
namespace BGSMessageHandler { 
char pWarningFileNameA[34][260];
char pProgramFlowFileName[260];
char pProgrammerOutput[260];
char pCrashTraceFileName[260];
__declspec(thread) unsigned int uiWarningCount;
}

namespace BGSMessageHandler {

SettingT<INISettingCollection> bAllowFileWrite("bAllowFileWrite:MESSAGES", true);

SettingT<INISettingCollection> bSkipProgramFlows("bSkipProgramFlows:MESSAGES", true);

SettingT<INISettingCollection> bSkipInitializationFlows("bSkipInitializationFlows:MESSAGES", true);

bool QAllowFileWrite() { return bAllowFileWrite.Bool(); }

void ResetWarningCount() { uiWarningCount = 0; }

unsigned int QWarningCount() { return uiWarningCount; }

void SetFileName(char *apDest, const char *apFileName) {
    BSstrcpy(apDest, 260, BSUtilities::GetPersonalPath());
    BSstrcat(apDest, 260, apFileName);
}

const char *QWarningFileName(WARNING_TYPES aeType) {
    return pWarningFileNameA[aeType];
}

void SetWarningFileName(WARNING_TYPES aeType, const char *apFileName) {
    if (apFileName && *apFileName)
        SetFileName(pWarningFileNameA[aeType], apFileName);
}

void SetAllWarningFileNames(const char *apFileName) {
    for (unsigned int i = 0; i < 34; ++i)
        SetWarningFileName(static_cast<WARNING_TYPES>(i), apFileName);
}

const char *QProgramFlowFileName() {
    return pProgramFlowFileName;
}

void SetProgramFlowFileName(const char *apFileName) {
    SetFileName(pProgramFlowFileName, apFileName);
}

const char *QProgrammerOutputFileName() {
    return pProgrammerOutput;
}

void SetProgrammerOutputFileName(const char *apFileName) {
    SetFileName(pProgrammerOutput, apFileName);
}

const char *QCrashTraceFileName() {
    return pCrashTraceFileName;
}

void SetCrashTraceFileName(const char *apFileName) {
    SetFileName(pCrashTraceFileName, apFileName);
}

bool WriteFile(const char *apFileName, const char *apBuffer, bool abFlush) {
    if (apFileName && *apFileName && bAllowFileWrite.Bool()) {
        bool bres = false;
        BSSystemFile File(apFileName, BSSystemFile::AM_RDWR, BSSystemFile::OM_APPEND, false, 0, false);
        if (File.QLastError() == BSSystemFile::EC_NONE) {
            unsigned __int64 uisize = BSstrlen(apBuffer);
            unsigned __int64 uiWrite;
            File.Write(apBuffer, uisize, uiWrite);
            if (abFlush)
                File.Flush();
            bres = File.QLastError() == BSSystemFile::EC_NONE;
        }
        return bres;
    }
    return true;
}

void Output(const char *apFileName, const char *apMessage, ...) {
    char pbuffer[5200];
    va_list args;
    va_start(args, apMessage);
    if (BSstrlen(apMessage) < sizeof(pbuffer) && static_cast<unsigned int>(BSvsprintf(pbuffer, apMessage, args)) < sizeof(pbuffer)) {
        BSOutputDebugString(pbuffer);
        WriteFile(apFileName, pbuffer, true);
    } else
        BSCoreMessage::Warning(WARN_DEFAULT, "Failed to write buffer to file!");
    va_end(args);
}

BSEventNotifyControl MessageFileSink::ProcessEvent(const BSCoreMessage::Event &arEvent, BSTEventSource<BSCoreMessage::Event> *) {
    switch (arEvent.QType()) {
    case BSCoreMessage::MET_ASSERT:
        WriteFile(QWarningFileName(WARN_DEFAULT), arEvent.QMessage(), false);
        break;
    case BSCoreMessage::MET_WARNING:
        ++uiWarningCount;
        WriteFile(QWarningFileName(static_cast<WARNING_TYPES>(arEvent.QParam(0))), arEvent.QMessage(), false);
        break;
    case BSCoreMessage::MET_PROGFLOW:
        WriteFile(QProgrammerOutputFileName(), arEvent.QMessage(), false);
        break;
    case BSCoreMessage::MET_INITFLOW:
        WriteFile(QProgramFlowFileName(), arEvent.QMessage(), false);
        break;
    case BSCoreMessage::MET_ERROR:
        WriteFile(QWarningFileName(WARN_DEFAULT), arEvent.QMessage(), true);
        break;
    case BSCoreMessage::MET_CRASHTRACE:
        WriteFile(QCrashTraceFileName(), arEvent.QMessage(), true);
        break;
    }
    BSOutputDebugString(arEvent.QMessage());
    return Continue;
}

MessageFileSink MFSInstance;

void Init() {
    AutoMemContext tempMemContext(MC_GAME_SYSTEM, true, BS_FILE, 243);
    for (unsigned int i = 0; i < 34; ++i)
        BSSystemFile::DeleteFileA(QWarningFileName(static_cast<WARNING_TYPES>(i)));
    BSSystemFile::DeleteFileA(QProgramFlowFileName());
    BSSystemFile::DeleteFileA(QProgrammerOutputFileName());
    BSSystemFile::DeleteFileA(QCrashTraceFileName());
    BSCoreMessage::RegisterSink(&MFSInstance);
    BSCoreMessage::SetMessageEnabled(BSCoreMessage::MET_PROGFLOW, !bSkipProgramFlows.Bool());
    BSCoreMessage::SetMessageEnabled(BSCoreMessage::MET_INITFLOW, !bSkipInitializationFlows.Bool());
}

void Shutdown() { BSCoreMessage::UnregisterSink(&MFSInstance); }

}  // namespace BGSMessageHandler
