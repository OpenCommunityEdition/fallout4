#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nibezrotkey.h"
#include "gamebryo/corelibs/nianimation/nibezrotkey.local.h"
#include "gamebryo/corelibs/nianimation/nirotkey.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"

extern int NiBezRotKeyautoloaderresult;

NiBezRotKeyautoloader::NiBezRotKeyautoloader() {
    NiBezRotKeyautoloaderresult = NiBezRotKey::RegisterLoader();
}

void NiBezRotKey::Interpolate(float fTime, const NiAnimationKey *pKey0, const NiAnimationKey *pKey1, void *pResult) {
    static_cast<NiQuaternion *>(pResult)->Squad(fTime, static_cast<const NiBezRotKey *>(pKey0)->m_quat,
        static_cast<const NiBezRotKey *>(pKey0)->m_IntQuat, static_cast<const NiBezRotKey *>(pKey1)->m_IntQuat,
            static_cast<const NiBezRotKey *>(pKey1)->m_quat);
}
