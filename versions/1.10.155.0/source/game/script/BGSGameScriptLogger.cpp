#include "bscore/memorymanager.h"
#include "bsmain/bslog.h"
#include "bsmain/xinisetting.h"
#include "game/script/bgsgamescriptlogger.h"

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

}  // namespace GameScript
