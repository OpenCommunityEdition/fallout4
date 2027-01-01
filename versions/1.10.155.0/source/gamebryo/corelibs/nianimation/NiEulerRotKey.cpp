#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nieulerrotkey.h"
#include "gamebryo/corelibs/nianimation/nieulerrotkey.local.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.h"

extern int NiEulerRotKeyautoloaderresult;

NiEulerRotKeyautoloader::NiEulerRotKeyautoloader() {
    NiEulerRotKeyautoloaderresult = NiEulerRotKey::RegisterLoader();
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
