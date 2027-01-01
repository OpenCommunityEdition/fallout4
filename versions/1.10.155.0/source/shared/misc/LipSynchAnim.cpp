#include <string.h>
#include "bsaudio/bsexternalaudioio.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.inl"
#include "bsmain/bsiostream.h"
#include "bsmain/bstiostream.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceid.h"
#include "sdk/facefx/fxsdk/inc/fxphonemeenum.h"
#include "shared/facegen/bsfacegendef.h"
#include "shared/misc/bgsgrassmanager.local.h"
#include "shared/misc/lipsynchanim.h"
#include "shared/misc/lipsynchanim.local.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/tesnpcdef.h"

namespace LIP_SYNC { extern const char *pFaceGenModifierText[2][17]; }
namespace LipSynchAnimDB { extern LipAudioInterface AudioInterface; }
namespace LIP_SYNC { extern const char *pFXPhonemeNames[2][43]; }
namespace { extern const char *LipFileExt; }
namespace { extern const char *LipVoiceFileExt; }
namespace { extern const char *WavFileExt; }

namespace LIP_SYNC {

const char *GetFaceGenPhonemeText(SEX aeSex, OC3Ent::Face::FxPhoneme aeWhich) {
    return aeWhich >= OC3Ent::Face::PHONEME_FIRST && aeWhich <= OC3Ent::Face::PHONEME_FLAP ? pFXPhonemeNames[aeSex][aeWhich] : 0;
}

const char *GetFaceGenModifierText(SEX aeSex, BS_FACEGEN_MODIFIER aeWhich) {
    return static_cast<unsigned int>(aeWhich) <= 16 ? pFaceGenModifierText[aeSex][aeWhich] : 0;
}

}  // namespace LIP_SYNC

namespace {

SettingT<INISettingCollection> fDialogueLookingExaggeration("fDialogueLookingExaggeration:Audio", 0.0f);
SettingT<INISettingCollection> fDialogueHeadPitchExaggeration("fDialogueHeadPitchExaggeration:Audio", 2.0f);
SettingT<INISettingCollection> fDialogueHeadRollExaggeration("fDialogueHeadRollExaggeration:Audio", 2.0f);
SettingT<INISettingCollection> fDialogueHeadYawExaggeration("fDialogueHeadYawExaggeration:Audio", 2.0f);
SettingT<INISettingCollection> bEnableLipLookup("bEnableLipLookup", true);

}  // namespace

namespace LipSynchAnimDB { namespace {

NameContext::~NameContext() {}

BSResource::ID LipID(LipFileExt);
BSResource::ID WavID(WavFileExt);

}}  // namespace LipSynchAnimDB

namespace LipSynchAnimDB {

const BSResource::ID LipVoiceID(LipVoiceFileExt);

}  // namespace LipSynchAnimDB

LipSynchAnim::~LipSynchAnim() {
    delete[] (ppPhonemes ? *ppPhonemes : 0);
    delete[] pPhonemes;
    delete[] ppPhonemes;
    delete[] ppModifiers;
    delete[] VoiceData.pBuffer;
}

float LipSynchAnim::GetModifierValue(BS_FACEGEN_MODIFIER aeModifier) const {
    return (*ppModifiers)[aeModifier];
}

float LipSynchAnim::GetPhonemeValue(OC3Ent::Face::FxPhoneme aePhoneme) const {
    return (*ppPhonemes)[aePhoneme];
}

const float *LipSynchAnim::GetModifierFrame(int aiFrame) const {
    int iValue = aiFrame - iStartingFrame;
    if (ppModifiers && iValue >= 0 && iValue < static_cast<int>(iNumFrames))
        return ppModifiers[iValue];
    return 0;
}

float *LipSynchAnim::GetModifierFrame(int aiFrame) {
    int iValue = aiFrame - iStartingFrame;
    if (ppModifiers && iValue >= 0 && iValue < static_cast<int>(iNumFrames))
        return ppModifiers[iValue];
    return 0;
}

LipSynchAnim *LipSynchAnim::LoadFromFile(const char *apFilename) {
    BSIStream kIStream(apFilename, 0, false);
    LipSynchAnim *pLipSynchAnim = 0;
    if (kIStream.QValid()) {
        LipSynchAnim *pLoadFromStream = LoadFromStream(kIStream);
        pLipSynchAnim = pLoadFromStream;
    }
    return pLipSynchAnim;
}

bool LipSynchAnim::Decompress(BSIStream &arStream, char *apDest, unsigned int aiBufferSize, unsigned int aiDecompSize) {
    bool bRet = true;
    while (aiBufferSize) {
        char c = '\0';
        if (!arStream.Read(&c, 1)) {
            bRet = false;
            break;
        }
        if (c) {
            *apDest++ = c;
            --aiBufferSize;
        } else {
            unsigned short scount = 0;
            arStream.Read(&scount, 2);
            ourMemset(apDest, 0, scount);
            apDest += scount;
            aiBufferSize -= 3;
        }
    }
    return bRet;
}

bool LipSynchAnim::Compress(char *pBuffer, unsigned int &nBufferSize) const {
    if (!pBuffer || !nBufferSize)
        return false;
    MemoryManager::AutoScrapBuffer scrap(static_cast<unsigned __int64>(nBufferSize * 2), 8);
    char *pStart = static_cast<char *>(scrap.QPtr());
    char *pBlockStart = &pBuffer[nBufferSize];
    char *pEnd = pBuffer;
    char *pTemp = 0;
    ourMemset(pStart, 0, nBufferSize);
    unsigned int nCompressedBufferSize = 0;
    for (++pBuffer; pBuffer < pBlockStart; ++pBuffer) {
        if (!*pBuffer) {
            if (!pTemp)
                pTemp = pBuffer;
        } else {
            if (pTemp) {
                pStart[nCompressedBufferSize++] = '\0';
                unsigned short ushtNumNulls = pBuffer - pTemp;
                char *lengthSlot = &pStart[nCompressedBufferSize];
                nCompressedBufferSize += 2;
                pTemp = 0;
                ourMemcpy(lengthSlot, &ushtNumNulls, 2);
            }
            pStart[nCompressedBufferSize++] = *pBuffer;
        }
    }
    if (pTemp) {
        pStart[nCompressedBufferSize++] = '\0';
        unsigned short length = pBuffer - pTemp;
        ourMemcpy(&pStart[nCompressedBufferSize], &length, 2);
        nCompressedBufferSize += 2;
    }
    bool bOK = nCompressedBufferSize < nBufferSize;
    if (bOK) {
        ourMemcpy(pEnd, pStart, nCompressedBufferSize);
        nBufferSize = nCompressedBufferSize;
    }
    return bOK;
}

bool LipSynchAnim::IsOldVersion() const {
    return uiVersionNumber != 0x334D4F54;
}

namespace LipSynchAnimDB {

void DBTraits::Destroy(LipSynchAnim *&arpLipSynchAnim) {
    delete arpLipSynchAnim;
    arpLipSynchAnim = 0;
}

LipAudioInterface *QLipAudioInterface() {
    return &AudioInterface;
}

}  // namespace LipSynchAnimDB
