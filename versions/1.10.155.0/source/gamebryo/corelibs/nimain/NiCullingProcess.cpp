#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/nifrustum.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/nivisiblearray.h"

NiCullingProcess::~NiCullingProcess() {
}

void NiCullingProcess::Process(const NiCamera *pkCamera, NiAVObject *pkScene, NiVisibleArray *pkVisibleSet) {
}

void NiCullingProcess::SetFrustum(const NiFrustum &kFrustum) {
    if (m_pkCamera) {
        m_kFrustum = kFrustum;
        m_kPlanes.Set(m_kFrustum, m_pkCamera->GetWorldTransform());
        m_kPlanes.EnableAllPlanes();
    }
}
