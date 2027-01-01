#include <directxmath.h>
#include "bscore/bsthread.h"
#include "bspathfinding/bsdynamicnavmesh.h"
#include "bspathfinding/bsnavmeshtriangle.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

const unsigned char TRAVERSAL_LAYER_MASK = 0xEF;

namespace {

float GetLerpFactor2D(const NiPoint3A &arPoint, const NiPoint3A &arSegmentStart, const NiPoint3A &arSegmentEnd) {
    const DirectX::XMVECTOR segment = DirectX::XMVectorSubtract(arSegmentEnd, arSegmentStart);
    const DirectX::XMVECTOR toPoint = DirectX::XMVectorSubtract(arPoint, arSegmentStart);
    const float fdot = DirectX::XMVectorGetX(DirectX::XMVector3Dot(toPoint, segment));
    const float flengthSqr = DirectX::XMVectorGetX(DirectX::XMVector3Dot(segment, segment));
    return fdot / flengthSqr;
}

bool IsTriangleInLayer(const BSNavmeshTriangle *const apTri, const unsigned char aLayer) {
    bool isInLayer = false;
    const unsigned char traversalFlags = apTri->GetTraversalFlags();
    switch (aLayer) {
    case 0:
        isInLayer = traversalFlags == 0;
        break;
    case 1:
        isInLayer = (traversalFlags & TRAVERSAL_LAYER_MASK) == 0;
        break;
    }
    return isInLayer;
}

}  // namespace

void DynamicNavmesh::Shutdown() {
    if (pBuildThread) {
        if (pBuildThread->QIsThreadActive()) {
            pBuildThread->Shutdown();
            pBuildThread->Close();
        }
        delete pBuildThread;
        pBuildThread = 0;
    }
}

void DynamicNavmesh::ForceUpdate() {
    bNeedsBuild = true;
    LastModificationTime = 0.0f;
    Update();
}

bool DynamicNavmesh::BuildThread::HasTask() const {
    return spBuildTask != 0;
}
