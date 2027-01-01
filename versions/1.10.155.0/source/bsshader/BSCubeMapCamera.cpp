#include <intrin.h>
#include <math.h>
#include "bsshader/bscubemapcamera.h"
#include "bsshader/bslight.h"
#include "bsshader/bsshaderaccumulator.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nifrustum.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

BSCubeMapCamera::BSCubeMapCamera() {
    NiFrustum kfrustum(false);
    kfrustum.m_bOrtho = false;
    float t = tanf(0.7853982f);
    kfrustum.m_fLeft = -t;
    kfrustum.m_fRight = t;
    kfrustum.m_fTop = t;
    kfrustum.m_fBottom = -t;
    kfrustum.m_fNear = 1.0f;
    kfrustum.m_fFar = 2048.0f;
    m_kViewFrustum = kfrustum;
    BSShaderAccumulator *ptmp = new BSShaderAccumulator(BRCM_NORMAL);
    spAccumulator = ptmp;
    BSShaderAccumulator *next = new BSShaderAccumulator(BRCM_NORMAL);
    spAccumulatorBackground = next;
    NiCamera *pCamera = new NiCamera;
    spCameraBackground = pCamera;
}

BSCubeMapCamera::~BSCubeMapCamera() {}

void BSCubeMapCamera::Click(BSCubeMapCamera::etFaceEnableFlags aeFaceEnableFlags, bool abSilhouette, bool abClearScene, bool abLODOnly) {
    ClickCubeMap(aeFaceEnableFlags, abSilhouette, abClearScene, abLODOnly);
}
