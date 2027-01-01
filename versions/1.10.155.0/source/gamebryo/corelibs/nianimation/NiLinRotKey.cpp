#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nilinrotkey.h"
#include "gamebryo/corelibs/nianimation/nilinrotkey.local.h"
#include "gamebryo/corelibs/nianimation/nirotkey.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"

extern int NiLinRotKeyautoloaderresult;

NiLinRotKeyautoloader::NiLinRotKeyautoloader() {
    NiLinRotKeyautoloaderresult = NiLinRotKey::RegisterLoader();
}

void NiLinRotKey::Interpolate(float fTime, const NiAnimationKey *pKey0, const NiAnimationKey *pKey1, void *pResult) {
    static_cast<NiQuaternion *>(pResult)->Slerp(fTime, static_cast<const NiLinRotKey *>(pKey0)->m_quat,
        static_cast<const NiLinRotKey *>(pKey1)->m_quat);
}
