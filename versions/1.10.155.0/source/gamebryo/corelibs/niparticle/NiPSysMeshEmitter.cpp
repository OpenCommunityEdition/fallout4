#include <math.h>
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/niparticle/nipsysemitter.h"
#include "gamebryo/corelibs/niparticle/nipsysmeshemitter.h"

namespace DirectX { namespace PackedVector { float XMConvertHalfToFloat(unsigned short Value); } }
namespace BSRandom { float Float0To1(); }

namespace {

void ConvertHALFToNiPoint3(NiPoint3 &aPoint, const unsigned short *apHalfs) {
    unsigned short uiValue = *apHalfs;
    float callResult1 = DirectX::PackedVector::XMConvertHalfToFloat(uiValue);
    aPoint.x = callResult1;
    unsigned short uiValue2 = apHalfs[1];
    float callResult2 = DirectX::PackedVector::XMConvertHalfToFloat(uiValue2);
    aPoint.y = callResult2;
    unsigned short uiValue3 = apHalfs[2];
    float callResult3 = DirectX::PackedVector::XMConvertHalfToFloat(uiValue3);
    aPoint.z = callResult3;
}

unsigned int WeightedRandom_BinarySearch(const float *apCDF, unsigned int auiCount) {
    if (auiCount == 1)
        return 0;
    float fr = BSRandom::Float0To1();
    int low = 0;
    unsigned int high = auiCount - 1;
    if (static_cast<int>(high) < 0)
        return 0;
    while (low <= static_cast<int>(high)) {
        int mid = low + static_cast<int>(high - low) / 2;
        float midVal = apCDF[mid];
        if (midVal > fr && (mid == 0 || fr > apCDF[mid - 1]))
            return mid;
        if (!(midVal >= fr)) {
            low = mid + 1;
        } else if (midVal > fr)
            high = mid - 1;
        else
            return mid;
    }
    return 0;
}

}  // namespace

float NiPSysMeshEmitter::QEmitRateMultiplier() {
    if (bUseEmitterSizeAdjustments) {
        if (bGeomListChanged) {
            RecomputeCDFs();
            bGeomListChanged = false;
        }
        return powf(fSurfaceArea * 0.00004f, 0.33333f);
    }
    return 1.0f;
}

float NiPSysMeshEmitter::QRadiusMultiplier() {
    if (bUseEmitterSizeAdjustments) {
        if (bGeomListChanged) {
            RecomputeCDFs();
            bGeomListChanged = false;
        }
        return powf(fSurfaceArea * 0.00004f, 0.33333f);
    }
    return 1.0f;
}

bool NiPSysMeshEmitter::EmitFromVertex(BSTriShape *apTriShape, NiPoint3 &arPoint3, NiPoint3 &arPoint32) {
    return true;
}

bool NiPSysMeshEmitter::EmitFromEdge(BSTriShape *apTriShape, NiPoint3 &arPoint3, NiPoint3 &arPoint32) {
    return true;
}

bool NiPSysMeshEmitter::EmitFromSkinnedEdge(BSTriShape *apTriShape, NiPoint3 &arPoint3, NiPoint3 &arPoint32) {
    return true;
}

namespace CreateNS_NiPSysMeshEmitter {

NiObject * Create() {
    return NiPSysMeshEmitter::CreateObject();
}

}  // namespace CreateNS_NiPSysMeshEmitter

bool NiPSysMeshEmitter::RegisterStreamables(NiStream &kStream) {
    return NiPSysEmitter::RegisterStreamables(kStream);
}

bool NiPSysMeshEmitter::IsEqual(NiObject *pkObject) {
    if (!NiPSysEmitter::IsEqual(pkObject))
        return false;
    unsigned int uiCount0 = m_kGeomEmitterArray.GetSize();
    if (uiCount0 != static_cast<NiPSysMeshEmitter *>(pkObject)->m_kGeomEmitterArray.GetSize())
        return false;
    for (unsigned int i = 0; i < uiCount0; ++i) {
        BSTriShape * mine = m_kGeomEmitterArray.QBase()[i];
        BSTriShape * theirs = static_cast<NiPSysMeshEmitter *>(pkObject)->m_kGeomEmitterArray.QBase()[i];
        if (mine) {
            if (!theirs || !mine->IsEqual(theirs))
                return false;
        } else if (theirs)
            return false;
    }
    if (m_eInitVelocityType != static_cast<NiPSysMeshEmitter *>(pkObject)->m_eInitVelocityType)
        return false;
    if (m_eEmissionType != static_cast<NiPSysMeshEmitter *>(pkObject)->m_eEmissionType)
        return false;
    if (m_kEmitAxis.x != static_cast<NiPSysMeshEmitter *>(pkObject)->m_kEmitAxis.x
        || m_kEmitAxis.y != static_cast<NiPSysMeshEmitter *>(pkObject)->m_kEmitAxis.y
            || m_kEmitAxis.z != static_cast<NiPSysMeshEmitter *>(pkObject)->m_kEmitAxis.z)
        return false;
    return true;
}
