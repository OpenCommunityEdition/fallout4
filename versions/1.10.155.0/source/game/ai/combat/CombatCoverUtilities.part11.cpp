#include "f4_common.h"
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "NiPoint3.h"

// @f4 0x14100dc70
// CombatCoverUtilities::CheckLedgeCover   combatcoverutilities.cpp:2270
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14100dc80 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern const float DAT_142c48d68;

class BSNavmeshInfo;
struct BSNavmeshEdgeHandle {
    BSNavmeshInfo* pNavmeshInfo;
    char Data[0x10];
};

class CombatCoverEdge {
public:
    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
};

class CombatCoverUtilities {
public:
    static bool CheckLedgeCover(const CombatCoverEdge &arCoverEdge, const NiPoint3 &arCoverLocation,
                               const NiPoint3 &arThreatLocation, float afHeight);
};

// src: PC_PDB_2019 0x14100dc80
bool CombatCoverUtilities::CheckLedgeCover(const CombatCoverEdge &arCoverEdge, const NiPoint3 &arCoverLocation,
                                          const NiPoint3 &arThreatLocation, float afHeight) {
    const float fProjection = arCoverEdge.EdgeVector.Dot(arCoverLocation - arCoverEdge.VertexArray[0]);
    const float fOffset = fProjection > arCoverEdge.fLength ? arCoverEdge.fLength :
                          (fProjection < 0.0f ? 0.0f : fProjection);

    float fDistance = DAT_142c48d68;
    const float endZ = arCoverEdge.VertexArray[1].z;
    const float startZ = arCoverEdge.VertexArray[0].z;
    const float fMinZ = startZ < endZ ? startZ : endZ;
    if (arThreatLocation.z < fMinZ + afHeight) {
        NiPoint3 toEdge = arCoverEdge.VertexArray[0] + arCoverEdge.EdgeVector * fOffset;
        toEdge -= arThreatLocation;
        fDistance = toEdge.XYLength() * afHeight / (fMinZ - arThreatLocation.z);
    }

    const NiPoint3 edgePoint = arCoverEdge.VertexArray[0] + arCoverEdge.EdgeVector * fOffset;
    const NiPoint3 delta = arCoverLocation - edgePoint;
    return delta.Dot(delta) >= fDistance * fDistance;
}
}   // namespace f4m_14100dc80
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
