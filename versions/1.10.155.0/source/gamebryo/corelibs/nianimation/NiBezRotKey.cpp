#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nibezrotkey.h"
#include "gamebryo/corelibs/nianimation/nibezrotkey.local.h"
#include "gamebryo/corelibs/nianimation/nirotkey.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiBezRotKeyautoloaderresult;

NiBezRotKeyautoloader::NiBezRotKeyautoloader() {
    NiBezRotKeyautoloaderresult = NiBezRotKey::RegisterLoader();
}

void NiBezRotKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    NiAnimationKey::ms_interps[eType + eContent * 3 * 2] = Interpolate;
    NiAnimationKey::ms_curves[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_equals[eType + eContent * 3 * 2] = Equal;
    NiAnimationKey::ms_interpd1s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_fillderived[eType + eContent * 3 * 2] = FillDerivedVals;
    NiAnimationKey::ms_interpd2s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_inserts[eType + eContent * 3 * 2] = Insert;
}

NiAnimationKey *NiBezRotKey::CreateArray(unsigned int uiNumKeys) {
    return new NiBezRotKey[uiNumKeys];
}

void NiBezRotKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}

void NiBezRotKey::Interpolate(float fTime, const NiAnimationKey *pKey0, const NiAnimationKey *pKey1, void *pResult) {
    static_cast<NiQuaternion *>(pResult)->Squad(fTime, static_cast<const NiBezRotKey *>(pKey0)->m_quat,
        static_cast<const NiBezRotKey *>(pKey0)->m_IntQuat, static_cast<const NiBezRotKey *>(pKey1)->m_IntQuat,
        static_cast<const NiBezRotKey *>(pKey1)->m_quat);
}

void NiBezRotKey::LoadBinary(NiStream &stream) {
    NiRotKey::LoadBinary(stream);
}

void NiBezRotKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
    for (unsigned int i = 0; i < uiNumKeys; ++i)
        NiRotKey::SaveBinary(stream, &pkKeys[i * 9]);
}

void NiBezRotKey::SaveBinary(NiStream &stream, NiAnimationKey *pkKey) {
    NiRotKey::SaveBinary(stream, pkKey);
}
