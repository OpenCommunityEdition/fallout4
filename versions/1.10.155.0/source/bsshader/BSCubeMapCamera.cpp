#include "bsshader/bscubemapcamera.h"
#include "bsshader/bsshaderaccumulator.h"
#include "gamebryo/corelibs/nimain/nicamera.h"

BSCubeMapCamera::~BSCubeMapCamera() {}

void BSCubeMapCamera::Click(BSCubeMapCamera::etFaceEnableFlags aeFaceEnableFlags, bool abSilhouette, bool abClearScene, bool abLODOnly) {
    ClickCubeMap(aeFaceEnableFlags, abSilhouette, abClearScene, abLODOnly);
}
