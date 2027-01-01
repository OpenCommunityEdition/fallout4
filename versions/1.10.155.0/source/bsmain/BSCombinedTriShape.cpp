#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsmain/bscombinedtrishape.h"
#include "bsmain/bscombinedtrishape.local.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace BSGraphics { extern Renderer gRenderer; }

void BSCombinedTriShape::TextureFileNameArray::SetAt(unsigned int aIndex, const BSFixedString &arString) {
    pData[aIndex] = arString;
}

namespace CreateNS_BSCombinedTriShape {

NiObject *Create() {
    return BSCombinedTriShape::CreateObject();
}

}  // namespace CreateNS_BSCombinedTriShape

void BSCombinedTriShape::LinkObject(NiStream &kStream) {
    BSTriShape::LinkObject(kStream);
    pMaterialData = BSGraphics::gRenderer.CreateStructuredBuffer(uiMaterialSize, uiNumObjects, true, true, pLocalMaterialData->Data, false,
        false);
}
