#include "bsmain/setting.h"
#include "shared/fileio/tesfile.h"
#include "shared/misc/xgamesetting.h"

GameSettingCollection::ReadWritePolicy::ReadWritePolicy(bool (*apRead)(TESFile *, Setting &), bool (*apWrite)(Setting &)) : pRead(apRead), pWrite(apWrite) {}

GameSettingCollection::ReadWritePolicy::ReadWritePolicy(const GameSettingCollection::ReadWritePolicy &arPolicy) : pRead(arPolicy.pRead), pWrite(arPolicy.pWrite) {}

const GameSettingCollection::ReadWritePolicy &GameSettingCollection::ReadWritePolicy::operator=(const GameSettingCollection::ReadWritePolicy &arPolicy) {
    pRead = arPolicy.pRead;
    pWrite = arPolicy.pWrite;
    return *this;
}
