#include "scaleform/render/render_meshkey.h"
#include "scaleform/render/render_primitive.h"

namespace Scaleform { namespace Render {

void MeshKey::Release() {
    --UseCount;
    if (UseCount == 0 && (!pMesh || pMesh->IsEvicted() || (Flags & 0x110) != 0))
        pKeySet->DestroyKey(this);
}

}}  // namespace Scaleform::Render
