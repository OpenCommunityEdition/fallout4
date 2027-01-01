#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nieulerrotkey.h"
#include "gamebryo/corelibs/nianimation/nieulerrotkey.local.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.h"

extern int NiEulerRotKeyautoloaderresult;

NiEulerRotKeyautoloader::NiEulerRotKeyautoloader() {
    NiEulerRotKeyautoloaderresult = NiEulerRotKey::RegisterLoader();
}

void NiEulerRotKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    NiAnimationKey::ms_interps[eType + eContent * 3 * 2] = Interpolate;
    NiAnimationKey::ms_curves[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_equals[eType + eContent * 3 * 2] = Equal;
    NiAnimationKey::ms_interpd1s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_fillderived[eType + eContent * 3 * 2] = FillDerivedVals;
    NiAnimationKey::ms_interpd2s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_inserts[eType + eContent * 3 * 2] = Insert;
}

void NiEulerRotKey::CleanUp() {
    NiAnimationKey::KeyType *countSlot = &m_eType[0];
    NiFloatKey **handleSlot = &m_apkKeys[0];
    unsigned __int64 remaining = 3;
    while (remaining) {
        void *handle = *handleSlot;
        if (handle)
            ms_deletes[*countSlot](static_cast<NiAnimationKey *>(handle));
        *handleSlot = 0;
        countSlot[-3] = NOINTERP;
        *countSlot = NOINTERP;
        ++countSlot;
        ++handleSlot;
        --remaining;
    }
}

void NiEulerRotKey::ReplaceKeys(unsigned char ucIndex, unsigned int uiNumKeys, NiFloatKey *pkKeys) {
    if (m_apkKeys[ucIndex])
        ms_deletes[m_eType[ucIndex]](m_apkKeys[ucIndex]);
    m_apkKeys[ucIndex] = pkKeys;
    m_uiNumKeys[ucIndex] = uiNumKeys;
    m_uiLastIdx[ucIndex] = 0;
}

void NiEulerRotKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *pHeader = &pkKeyArray[-2];
        MemoryManager::Instance().Deallocate(pHeader);
    }
}
