#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiAnimationKey *NiAnimationKey::CreateFromStream(NiStream &, unsigned int) {
    return 0;
}

void NiAnimationKey::LoadBinary(NiStream &stream) {
    NiBinaryStream *target = &stream.Istr();
    unsigned __int64 read = target->Read(this, 4);
}

void NiAnimationKey::SaveToStream(NiStream &arStream, NiAnimationKey *apAnimationKey, unsigned int auiValue) {}

void NiAnimationKey::SaveBinary(NiStream &stream, NiAnimationKey *pkKey) {
    NiBinaryStream *vo = &stream.Ostr();
    vo->Write(pkKey, 4);
}

void NiAnimationKey::Copy(NiAnimationKey *apAnimationKey, const NiAnimationKey *apAnimationKey2) {}

NiAnimationKey *NiAnimationKey::CreateArray(unsigned int auiValue) {
    return 0;
}

void NiAnimationKey::DeleteArray(NiAnimationKey *apAnimationKey) {}

void NiAnimationKey::Interpolate(float afValue, const NiAnimationKey *apAnimationKey, const NiAnimationKey *apAnimationKey2,
                                 void *apBuffer) {}

bool NiAnimationKey::Equal(const NiAnimationKey &key0, const NiAnimationKey &key1) {
    return key0.m_fTime == key1.m_fTime;
}

void NiAnimationKey::FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char) {
}

bool NiAnimationKey::OkayToInsert(float fTime, const NiAnimationKey *pkKeys, unsigned int uiNumKeys, unsigned int &uiInsertAt,
    unsigned char ucSize) {
    bool bOkay = true;
    for (uiInsertAt = 0; uiInsertAt < uiNumKeys; ++uiInsertAt) {
        NiAnimationKey *pkKey = const_cast<NiAnimationKey *>(pkKeys)->GetKeyAt(uiInsertAt, ucSize);
        if (fTime > pkKey->GetTime())
            continue;
        if (fTime >= pkKey->GetTime())
            bOkay = false;
        break;
    }
    return bOkay;
}
