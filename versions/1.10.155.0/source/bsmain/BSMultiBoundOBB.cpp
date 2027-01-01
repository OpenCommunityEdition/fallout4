#include <string.h>
#include "bsmain/bsmultiboundaabb.h"
#include "bsmain/bsmultiboundobb.h"
#include "bsmain/bsmultiboundshape.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"

BSMultiBoundOBB::BSMultiBoundOBB() {}

void BSMultiBoundOBB::LoadBinary(NiStream &arStream) {
    BSMultiBoundAABB::LoadBinary(arStream);
    Axis.LoadBinary(arStream);
}

void BSMultiBoundOBB::LinkObject(NiStream &arStream) {
    BSMultiBoundAABB::LinkObject(arStream);
}

void BSMultiBoundOBB::SaveBinary(NiStream &arStream) {
    BSMultiBoundAABB::SaveBinary(arStream);
    Axis.SaveBinary(arStream);
}

bool BSMultiBoundOBB::IsEqual(NiObject *apObject) {
    bool bres = BSMultiBoundAABB::IsEqual(apObject);
    if (bres)
        bres = QAxis() == static_cast<BSMultiBoundOBB *>(apObject)->QAxis();
    return bres;
}

BSMultiBoundShape::BSMBShapeType BSMultiBoundOBB::QType() const {
    return BSMultiBoundShape::BS_SHAPE_OBB;
}

void BSMultiBoundOBB::GetPlanes(NiPlane *apPlanes) const {
    for (int i = 0; i < 3; ++i) {
        NiPoint3 kaxis;
        Axis.GetCol(i, kaxis);
        apPlanes[i].SetNormal(kaxis);
        apPlanes[i].SetConstant(kaxis * QCenter());
    }
}

bool BSMultiBoundOBB::WithinFrustum(const NiFrustumPlanes &aPlanes) const {
    NiPoint3 kboxpoints[8];
    GetVertices(kboxpoints);
    bool bresult = true;
    unsigned int planeBit = 1;
    int jstride = 1;
    int jstart = 0;
    unsigned int depthBits;
    memcpy(&depthBits, &HalfExtents.z, 4);
    if (!depthBits) {
        jstride = 2;
        jstart = 1;
    }
    __int64 start = jstart;
    __int64 step = jstride;
    for (int iplaneActiveFlag = 0; iplaneActiveFlag < 6 && bresult; ++iplaneActiveFlag, planeBit <<= 1) {
        if (aPlanes.IsPlaneActivePreShifted(planeBit)) {
            bool ballneg = true;
            for (__int64 corner = start; corner < 8 && ballneg; corner += step)
                ballneg = aPlanes.GetPlane(iplaneActiveFlag).WhichSide(kboxpoints[corner]) == 2;
            bresult = !ballneg;
        }
    }
    return bresult;
}

bool BSMultiBoundOBB::IntersectPlane(const NiPlane &aPlane) const {
    NiPoint3 kboxpoints[8];
    GetVertices(kboxpoints);
    int ires = aPlane.WhichSide(kboxpoints[0]);
    for (int i = 1; i < 8; ++i) {
        int eSide = aPlane.WhichSide(kboxpoints[i]);
        if (eSide != ires)
            return true;
    }
    return false;
}
