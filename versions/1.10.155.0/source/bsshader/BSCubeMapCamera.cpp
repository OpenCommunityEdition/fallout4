#include "bsshader/bscubemapcamera.h"

void BSCubeMapCamera::Click(BSCubeMapCamera::etFaceEnableFlags aeFaceEnableFlags, bool abSilhouette, bool abClearScene, bool abLODOnly) {
    ClickCubeMap(aeFaceEnableFlags, abSilhouette, abClearScene, abLODOnly);
}
