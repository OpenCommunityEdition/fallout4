#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiAnimationKey * NiAnimationKey::CreateFromStream(NiStream &__formal, unsigned int __formal_) {
    return 0;
}

bool NiAnimationKey::Equal(const NiAnimationKey &key0, const NiAnimationKey &key1) {
    return key0.m_fTime == key1.m_fTime;
}

void NiAnimationKey::FillDerivedVals(NiAnimationKey *__formal, unsigned int __formal_, unsigned char __formal__) {
}

bool NiAnimationKey::OkayToInsert(float fTime, const NiAnimationKey *pkKeys, unsigned int uiNumKeys, unsigned int &uiInsertAt,
    unsigned char ucSize) {
    bool bOkay = true;
    for (uiInsertAt = 0; uiInsertAt < uiNumKeys; ++uiInsertAt) {
        NiAnimationKey * pkKey = const_cast<NiAnimationKey *>(pkKeys)->GetKeyAt(uiInsertAt, ucSize);
        if (fTime > pkKey->GetTime())
            continue;
        if (fTime >= pkKey->GetTime())
            bOkay = false;
        break;
    }
    return bOkay;
}
