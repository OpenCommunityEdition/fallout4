#include "bscore/bsstaticarray.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsmain/bscombinedtrishape.h"
#include "bsmain/bscombinedtrishape.local.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace BSGraphics { extern Renderer gRenderer; }

void BSCombinedTriShape::TextureArrayDescription::Initialize(unsigned int auiObjectCount) {
    TexIndicesA.SetSize(auiObjectCount);
    for (unsigned int i = 0; i < auiObjectCount; ++i)
        TexIndicesA[i] = 0;
    pLoadDescs = 0;
    uiDescCount = 0;
    uiMipCount = 0;
    bIsSrgb = false;
}

void BSCombinedTriShape::TextureFileNameArray::SetAt(unsigned int aIndex, const BSFixedString &arString) {
    pData[aIndex] = arString;
}

namespace CreateNS_BSCombinedTriShape {

NiObject *Create() {
    return BSCombinedTriShape::CreateObject();
}

}  // namespace CreateNS_BSCombinedTriShape

void BSCombinedTriShape::LoadBinary(NiStream &kStream) {}

void BSCombinedTriShape::LinkObject(NiStream &kStream) {
    BSTriShape::LinkObject(kStream);
    pMaterialData = BSGraphics::gRenderer.CreateStructuredBuffer(uiMaterialSize, uiNumObjects, true, true, pLocalMaterialData->Data, false,
        false);
}

bool BSCombinedTriShape::RegisterStreamables(NiStream &kStream) {
    return BSTriShape::RegisterStreamables(kStream);
}

void BSCombinedTriShape::SaveBinary(NiStream &kStream) {}

bool BSCombinedTriShape::IsEqual(NiObject *pkObject) {
    return false;
}

void BSCombinedTriShape::SetupCombinedData() {
    UpdateCPUWorldBuffer();
    BSGraphics::gRenderer.WriteToStructuredBuffer(pDynamicData, pCombinedData, 100, uiNumObjects);
}
