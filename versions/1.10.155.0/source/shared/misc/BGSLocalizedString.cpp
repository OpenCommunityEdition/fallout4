#include <windows.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "shared/fileio/tesfile.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/misc/bgslocalizedstring.local.h"

extern SettingT<INISettingCollection> sLanguage;
namespace { extern bool bDelocalizedSave; }
extern const char pTagPrefixC[5];
int BSsprintf(char *, unsigned __int64, const char *, ...);
extern __declspec(thread) MEM_CONTEXT etMemContextS;
namespace { void UpdateTaggedString(BSFixedStringCS &, const char *); }

namespace {

SettingT<INISettingCollection> bKeepDLStringBlocksLoaded("bKeepDLStringBlocksLoaded:General", false);
SettingT<INISettingCollection> bKeepILStringBlocksLoaded("bKeepILStringBlocksLoaded:General", true);
SettingT<INISettingCollection> bReconstructIDTags("bReconstructIDTags:General", false);

void PrintTaggedString(char *apBuf, unsigned int auiBufSize, unsigned int auiID, const char *apStringText) {
    BSsprintf(apBuf, auiBufSize, "%s%08X%c%s", pTagPrefixC, auiID, 62, apStringText);
}

bool IsTaggedString(const char *apString) {
    if (apString)
        return strncmp(apString, pTagPrefixC, 4) == 0;
    return false;
}

const char *GetCurrentLanguageSuffix() {
    return sLanguage.String();
}

StringFileInfo::Entry::Entry() : uiID(0), uiOffset(0) {}

}  // namespace

void BGSLocalizedString::SetString(const char *apData) {
    AutoMemContext memContext(MC_GAME_MASTERFILE, true, __FILE__, __LINE__);
    UpdateTaggedString(StringData, apData);
}

namespace BGSLocalizedStrings {

void InitSDM() {
    bDelocalizedSave = false;
}

}  // namespace BGSLocalizedStrings

BGSLocalizedStringDL::BGSLocalizedStringDL() : uiID(0) {}

void BGSLocalizedStringDL::LoadChunk(TESFile &arFile) {
    AutoMemContext memContext(MC_GAME_MASTERFILE, true, __FILE__, __LINE__);
    if (arFile.QDelocalized())
        arFile.GetChunkData(this, 4);
}
