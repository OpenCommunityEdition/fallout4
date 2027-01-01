#include "gamebryo/corelibs/nicollision/nicollisiongroup.h"
#include "gamebryo/corelibs/nicollision/niobbleaf.h"
#include "gamebryo/corelibs/nicollision/niobbnode.h"
#include "gamebryo/corelibs/nicollision/niobbox.h"
#include "gamebryo/corelibs/nimain/niavobject.h"

int NiOBBLeaf::FaceFaceCollision(NiOBBLeaf *pTestLeaf, NiAVObject *pkRoot0, NiAVObject *pkRoot1, NiAVObject *pkObj0, NiAVObject *pkObj1,
    bool &bCollision) {
    NiCollisionGroup::Intersect intr;
    intr.pkObj0 = pkObj0;
    intr.pkObj1 = pkObj1;
    intr.pkRoot0 = pkRoot0;
    intr.pkRoot1 = pkRoot1;
    if (FindIntersection(this, pTestLeaf, intr.fTime, intr.kPoint)) {
        bCollision = true;
        intr.appkTri1 = m_pWorldVertex;
        intr.appkTri2 = pTestLeaf->m_pWorldVertex;
        m_box.ComputeNormal(intr.kPoint, intr.kNormal0);
        pTestLeaf->m_box.ComputeNormal(intr.kPoint, intr.kNormal1);
        return CollisionCallback(intr);
    }
    return 0;
}
