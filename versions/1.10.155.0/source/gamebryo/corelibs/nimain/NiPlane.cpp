#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

NiPlane::NiPlane(const NiPoint3 &kNormal, const NiPoint3 &kPoint) {
    m_kNormal.x = kNormal.x;
    m_kNormal.y = kNormal.y;
    m_kNormal.z = kNormal.z;
    m_fConstant = kNormal.x * kPoint.x + kNormal.y * kPoint.y + kNormal.z * kPoint.z;
}
