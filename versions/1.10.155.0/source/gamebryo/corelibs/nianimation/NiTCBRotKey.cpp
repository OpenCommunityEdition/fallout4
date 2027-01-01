#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nirotkey.h"
#include "gamebryo/corelibs/nianimation/nitcbrotkey.h"
#include "gamebryo/corelibs/nianimation/nitcbrotkey.local.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"

extern int NiTCBRotKeyautoloaderresult;

NiTCBRotKeyautoloader::NiTCBRotKeyautoloader() {
    NiTCBRotKeyautoloaderresult = NiTCBRotKey::RegisterLoader();
}

void NiTCBRotKey::Interpolate(float fTime, const NiAnimationKey *pKey0, const NiAnimationKey *pKey1, void *pResult) {
    static_cast<NiQuaternion *>(pResult)->Squad(fTime, static_cast<const NiTCBRotKey *>(pKey0)->m_quat,
        static_cast<const NiTCBRotKey *>(pKey0)->m_A, static_cast<const NiTCBRotKey *>(pKey1)->m_B,
            static_cast<const NiTCBRotKey *>(pKey1)->m_quat);
}
