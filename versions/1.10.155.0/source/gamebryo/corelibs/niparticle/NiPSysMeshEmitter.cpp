#include <math.h>
#include "bscore/bsrandom.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysemitter.h"
#include "gamebryo/corelibs/niparticle/nipsysmeshemitter.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

namespace DirectX { namespace PackedVector { float XMConvertHalfToFloat(unsigned short Value); } }

namespace {

void ConvertHALFToNiPoint3(NiPoint3 &aPoint, const unsigned short *apHalfs) {
    aPoint.x = DirectX::PackedVector::XMConvertHalfToFloat(*apHalfs);
    aPoint.y = DirectX::PackedVector::XMConvertHalfToFloat(apHalfs[1]);
    aPoint.z = DirectX::PackedVector::XMConvertHalfToFloat(apHalfs[2]);
}

unsigned int WeightedRandom_BinarySearch(const float *apCDF, unsigned int auiCount) {
    if (auiCount == 1)
        return 0;
    float fr = RandomFloat0To1();
    int low = 0;
    unsigned int high = auiCount - 1;
    if (static_cast<int>(high) < 0)
        return 0;
    while (low <= static_cast<int>(high)) {
        int mid = low + static_cast<int>(high - low) / 2;
        float midVal = apCDF[mid];
        if (midVal > fr && (!mid || fr > apCDF[mid - 1]))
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

NiObject *Create() {
    return NiPSysMeshEmitter::CreateObject();
}

}  // namespace CreateNS_NiPSysMeshEmitter

void NiPSysMeshEmitter::LoadBinary(NiStream &kStream) {
    NiPSysEmitter::LoadBinary(kStream);
    kStream.ReadMultipleLinkIDs();
    NiStreamLoadBinary(kStream, m_eInitVelocityType);
    NiStreamLoadBinary(kStream, m_eEmissionType);
    m_kEmitAxis.LoadBinary(kStream);
}

bool NiPSysMeshEmitter::RegisterStreamables(NiStream &kStream) {
    return NiPSysEmitter::RegisterStreamables(kStream);
}
