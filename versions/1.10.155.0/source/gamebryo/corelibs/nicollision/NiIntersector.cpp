#include "gamebryo/corelibs/nicollision/niintersector.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

NiIntersector::~NiIntersector() {
}

void NiIntersector::Test(const NiPoint3 &kV0, const NiPoint3 &kV1) {
    Find(kV0, kV1);
}

NiIntersector::IntersectionType NiIntersector::GetIntersectionType() const {
    return m_eIntersectionType;
}

float NiIntersector::GetContactTime() const {
    return m_fContactTime;
}

const NiPoint3 & NiIntersector::GetContactPoint() const {
    return m_kContactPoint;
}

const NiPoint3 & NiIntersector::GetContactNormal() const {
    return m_kContactNormal;
}
