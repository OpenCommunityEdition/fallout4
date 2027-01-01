#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "bscore/bsstring.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "shared/fileio/tesfile.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/misc/bgslocalizedstring.local.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\misc\\BGSLocalizedString.cpp"
extern SettingT<INISettingCollection> sLanguage;
namespace { extern const char *pStringsFileDirPathC; }
namespace { extern bool bDelocalizedSave; }
extern const char pTagPrefixC[5];
int BSsprintf(char *, unsigned __int64, const char *, ...);
namespace { void UpdateTaggedString(BSFixedStringCS &, const char *); }
extern __declspec(thread) MEM_CONTEXT etMemContextS;

namespace {

BSFixedStringCS ErrorStringC("LOOKUP FAILED!");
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

void UpdateTaggedString(BSFixedStringCS &arDest, const char *apNewText) {
    AutoMemContext tempMemContext(MC_GAME_MASTERFILE, true, BS_FILE, 1320);
    if (!apNewText)
        apNewText = "";
    const char *pbuf = arDest.QString();
    bool bisTagged = pbuf ? !BSstrncmp(pbuf, "<ID=", 4) : false;
    if (bisTagged) {
        unsigned int uiTagLength = 13;
        unsigned int uiSize = static_cast<unsigned int>(BSstrlen(apNewText)) + uiTagLength + 1;
        MemoryManager::AutoScrapBuffer buf(uiSize, 8);
        const char *pBuffer = static_cast<const char *>(buf.QPtr());
        const char *pTaggedText = arDest.QString();
        BSstrncpy(const_cast<char *>(pBuffer), pTaggedText, uiTagLength);
        BSstrcpy(const_cast<char *>(&pBuffer[uiTagLength]), uiSize - uiTagLength, apNewText);
        arDest << pBuffer;
    } else if (!*apNewText)
        arDest = BSFixedStringCS::QEmptyString();
    else
        arDest << apNewText;
}

unsigned int ExtractID(const char *apString) {
    unsigned int uiValue = 0xFFFFFFFF;
    bool bisTagged = false;
    if (apString)
        bisTagged = !BSstrncmp(apString, "<ID=", 4);
    if (bisTagged) {
        char *pstop = 0;
        unsigned __int64 uiOtherValue = BSstrtoul(&apString[4], &pstop, 16);
        if (*pstop != '>')
            uiValue = 0xFFFFFFFF;
        else
            uiValue = uiOtherValue;
    }
    return uiValue;
}

const char *GetCurrentLanguageSuffix() {
    return sLanguage.String();
}

void GetStringsFilePath(char *apBuffer, unsigned int auiBufSize, const char *apTESFilename, const char *apStringsFileExt,
    const char *apLanguage, bool abPrependData) {
    if (!apLanguage)
        apLanguage = sLanguage.uValue.str;
    const char *pfilename = static_cast<const char *>(strrchr(apTESFilename, 46));
    const char *pext = apTESFilename;
    if (pfilename) {
        char localNameCopy[260];
        __int64 length = pfilename - apTESFilename;
        BSstrncpy(localNameCopy, apTESFilename, length);
        localNameCopy[length] = '\0';
        pext = localNameCopy;
    }
    if (abPrependData)
        BSsprintf(apBuffer, auiBufSize, "Data/%s/%s_%s%s", pStringsFileDirPathC, pext, apLanguage, apStringsFileExt);
    else
        BSsprintf(apBuffer, auiBufSize, "%s/%s_%s%s", pStringsFileDirPathC, pext, apLanguage, apStringsFileExt);
}

StringFileInfo::Entry::Entry() : uiID(0), uiOffset(0) {}

}  // namespace

BGSLocalizedString::BGSLocalizedString() : StringData(BSFixedStringCS::QEmptyString()) {
}

void BGSLocalizedString::SetString(const char *apData) {
    AutoMemContext memContext(MC_GAME_MASTERFILE, true, BS_FILE, 2366);
    UpdateTaggedString(StringData, apData);
}

bool BGSLocalizedString::GetEquals(const char *apOtherString) const {
    bool bequals = false;
    if (apOtherString) {
        const char *pcThis = StringData.QString();
        bool bHasID = false;
        if (pcThis)
            bHasID = !strncmp(pcThis, "<ID=", 4);
        if (bHasID)
            pcThis += 13;
        bequals = !BSstrcmp(pcThis, apOtherString);
    }
    return bequals;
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

void BGSLocalizedStringIL::LoadChunk(TESFile &arFile) {
    AutoMemContext tempMemContext(MC_GAME_MASTERFILE, true, BS_FILE, 2939);
    if (arFile.QDelocalized()) {
        unsigned int uiid;
        arFile.GetChunkData(&uiid, 4);
        ResolveID(arFile, uiid);
    } else if (arFile.GetChunkSize()) {
        MemoryManager::AutoScrapBuffer buf(arFile.GetChunkSize(), 8);
        char *pbuf = static_cast<char *>(buf.QPtr());
        arFile.GetChunkData(pbuf);
        StringData << pbuf;
    }
}
