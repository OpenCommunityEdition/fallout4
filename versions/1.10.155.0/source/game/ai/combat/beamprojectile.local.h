#pragma once
#include "gamebryo/gamebryoenums.h"

class BSGeometry;
class BeamProjectile;
class NiNode;
namespace ScaleBeamUtil { struct SetScaleFunc; struct UpdateGeometryBoundFunc; }

namespace `anonymous-namespace' {

class RegisterProceduralGeomFunctor {
public:
    RegisterProceduralGeomFunctor(BeamProjectile *);
    BSVisit::BSVisitControl operator()(NiNode *);
private:
    BeamProjectile * pProjectile;  // 0x0
};

}  // namespace `anonymous-namespace'

namespace ScaleBeamUtil {

struct SetScaleFunc {
    SetScaleFunc(float);
    BSVisit::BSVisitControl operator()(BSGeometry *);
    ScaleBeamUtil::SetScaleFunc & operator=(const ScaleBeamUtil::SetScaleFunc &);
    float fScale;  // 0x0
};

struct UpdateGeometryBoundFunc {
    UpdateGeometryBoundFunc(float afScale);
    BSVisit::BSVisitControl operator()(BSGeometry * apGeometry);
    ScaleBeamUtil::UpdateGeometryBoundFunc & operator=(const ScaleBeamUtil::UpdateGeometryBoundFunc &);
    float fScale;  // 0x0
};

}  // namespace ScaleBeamUtil
