#include "bsmain/bstexturedb.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/misc/screensplatter.h"
#include "shared/misc/screensplatter.local.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> sBloodSplatterAlpha01OPTFilename;
extern SettingT<GameSettingCollection> sBloodSplatterColor01OPTFilename;
extern SettingT<GameSettingCollection> sBloodSplatterFlare01Filename;
namespace BSTextureDB { BSResource::ErrorCode Request(const char *apNameText, BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > &aResult, bool abAllowSearch, bool abIsCubeMap, unsigned int auiLoadLevel, unsigned int auiPriority, bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade); }

const NiRTTI BSSplatterExtraData::ms_RTTI("BSSplatterExtraData", &NiExtraData::ms_RTTI);
BSFixedString BSSplatterExtraData::sTag;
NiPointer<NiTexture> ScreenSplatter::spTextures[3];
SettingT<INISettingCollection> bBloodSplatterEnabled("bBloodSplatterEnabled:ScreenSplatter", true);

void BSSplatterExtraData::InitSDM() {
    sTag = BSFixedString("SPD");
}

void BSSplatterExtraData::KillSDM() {
    sTag = BSFixedString(0);
}

ScreenSplatterTextureManager::ScreenSplatterTextureManager() {
    for (unsigned int index = 0; index < 3; ++index) {
        Handles[index] = 0;
        bComplete[index] = false;
    }
}

void ScreenSplatterTextureManager::Begin() {
    BSTextureDB::Request(sBloodSplatterAlpha01OPTFilename.uValue.str, Handles[1], true, false, 0, 0, false, false, true);
    BSTextureDB::Request(sBloodSplatterColor01OPTFilename.uValue.str, *Handles, true, false, 0, 0, false, false, true);
    unsigned __int64 uiValue = BSTextureDB::Request(sBloodSplatterFlare01Filename.uValue.str, Handles[2], true, false, 0, 0, false,
        false, true);
}

void ScreenSplatter::Clear() {
    if (bEnabled) {
        spRoot->DetachAllChildren();
        uiCount = 0;
    }
}
