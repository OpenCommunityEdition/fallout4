#include <math.h>
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niparticles.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace CreateNS_NiParticles {

NiObject *Create() {
    return NiParticles::CreateObject();
}

}  // namespace CreateNS_NiParticles

NiParticles * NiParticles::IsParticlesGeom() {
    return this;
}

float NiParticles::ComputeParticleDistanceFadeSettings(const NiPoint3 &aCameraPos, const NiPoint3 &aParticlePos) const {
    float fDX = aCameraPos.x - aParticlePos.x;
    float fDY = aCameraPos.y - aParticlePos.y;
    float fDZ = aCameraPos.z - aParticlePos.z;
    float fDistanceSq = fDX * fDX;
    fDistanceSq += fDY * fDY;
    fDistanceSq += fDZ * fDZ;
    float fDistance = sqrtf(fDistanceSq);
    float fFarFadeBegin = sFarFadeBegin;
    float fFarFadeEnd = sFarFadeEnd;
    float fNearFadeBegin = sNearFadeBegin;
    float fNearFadeEnd = sNearFadeEnd;
    float fFade = 1.0f;
    if ((fDistance >= fFarFadeBegin && fFarFadeEnd > 0.0f) || !(fDistance > fNearFadeEnd)) {
        fFade = 0.0f;
    } else if (fDistance >= fFarFadeEnd && fFarFadeEnd > 0.0f) {
        fFade -= (fDistance - fFarFadeEnd) / (fFarFadeBegin - fFarFadeEnd);
    } else if (!(fDistance > fNearFadeBegin))
        fFade = (fDistance - fNearFadeEnd) / (fNearFadeBegin - fNearFadeEnd);
    return fFade;
}
