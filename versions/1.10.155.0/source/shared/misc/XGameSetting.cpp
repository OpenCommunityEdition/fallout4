#include "bsmain/setting.h"
#include "shared/fileio/tesfile.h"
#include "shared/misc/xgamesetting.h"

namespace {

bool DefaultWriteSetting(Setting &arSetting) {
    return false;
}

}  // namespace

bool GameSettingCollection::WriteSetting(Setting &arSetting) {
    return RWPolicy.pWrite(arSetting);
}

bool GameSettingCollection::ReadSetting(Setting &arSetting) {
    return RWPolicy.pRead(static_cast<TESFile *>(pHandle), arSetting);
}

bool GameSettingCollection::Open(bool abValue) {
    return pHandle != 0;
}

bool GameSettingCollection::Close() {
    pHandle = 0;
    return true;
}

GameSettingCollection::ReadWritePolicy::ReadWritePolicy(bool (*apRead)(TESFile *, Setting &), bool (*apWrite)(Setting &)) : pRead(apRead),
                                                        pWrite(apWrite) {}

GameSettingCollection::ReadWritePolicy::ReadWritePolicy(const GameSettingCollection::ReadWritePolicy &arPolicy) : pRead(arPolicy.pRead),
                                                        pWrite(arPolicy.pWrite) {}

const GameSettingCollection::ReadWritePolicy &GameSettingCollection::ReadWritePolicy::operator=(const GameSettingCollection::ReadWritePolicy &arPolicy) {
    pRead = arPolicy.pRead;
    pWrite = arPolicy.pWrite;
    return *this;
}
