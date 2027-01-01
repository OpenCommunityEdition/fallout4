#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkBool;
class hkClass;
class hkVector4f;
struct hkInternalClassMember;

class hkpWeldingUtility {
public:
    enum SectorType {
        ACCEPT_0 = 1,
        SNAP_0 = 0,
        REJECT = 2,
        SNAP_1 = 4,
        ACCEPT_1 = 3,
    };
    enum WeldingType {
        WELDING_TYPE_ANTICLOCKWISE,
        WELDING_TYPE_CLOCKWISE = 4,
        WELDING_TYPE_TWO_SIDED,
        WELDING_TYPE_NONE,
    };
    enum NumAngles {
        NUM_ANGLES = 31,
    };
    struct SinCosTableEntry {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SinCosTableEntry);
        float m_cosAccept0;
        float m_sinAccept0;
        float m_cosSnap0;
        float m_cosSnap1;
        float m_cosAccept1;
        float m_sinAccept1;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpWeldingUtility);
    static const hkClass &staticClass();
    static void initWeldingTable(float, float);
    static void calcSnapVector(const hkVector4f &, const hkVector4f &, int, SectorType, hkVector4f &);
    static SectorType getSector(const hkVector4f &, const hkVector4f &, int);
    static void snapCollisionNormal(const hkVector4f &, const hkVector4f &, int, SectorType, hkVector4f &);
    static hkBool shouldSnapOneSided(WeldingType, const hkVector4f &, const hkVector4f &, int);
    static void calcSnapVectorOneSided(const hkVector4f &, const hkVector4f &, int, WeldingType, hkVector4f &);
    static unsigned short calcScaledWeldingInfo(const hkVector4f *, unsigned short, WeldingType, const hkVector4f &);
    static int calcEdgeAngleBitcode(float);
    static const hkInternalClassMember Members[];
    static SinCosTableEntry m_sinCosTable[32];
};
