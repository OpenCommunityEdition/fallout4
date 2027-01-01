#include <intrin.h>
#include "bscore/bsassert.h"
#include "bscore/bscoremath.h"
#include "bscore/bsstaticarray.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsmain/bscombinedtrishape.h"
#include "bsmain/bscombinedtrishape.local.h"
#include "bsmain/bstexturearray.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

#undef BS_FILE
#define BS_FILE "BSCombinedTriShape.cpp"
namespace BSGraphics { extern BSGraphics::Renderer gRenderer; }
namespace BSGraphics { extern Renderer gRenderer; }

namespace BSCombinedTriShapeUtil {

void IncRef(CombineObjectsMaterialHandle *apHandle) { BSAtomicIncrement(apHandle->uiRefCount); }

}  // namespace BSCombinedTriShapeUtil

void BSCombinedTriShape::TextureArrayDescription::Initialize(unsigned int auiObjectCount) {
    TexIndicesA.SetSize(auiObjectCount);
    for (unsigned int i = 0; i < auiObjectCount; ++i)
        TexIndicesA[i] = 0;
    pLoadDescs = 0;
    uiDescCount = 0;
    uiMipCount = 0;
    bIsSrgb = false;
}

BSCombinedTriShape::TextureFileNameArray::TextureFileNameArray(unsigned int auiCount) : pData(new BSFixedString[auiCount]) {}

void BSCombinedTriShape::TextureFileNameArray::SetAt(unsigned int aIndex, const BSFixedString &arString) {
    pData[aIndex] = arString;
}

NiObject *BSCombinedTriShape::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 214);
    return new BSCombinedTriShape;
}

namespace CreateNS_BSCombinedTriShape {

NiObject *Create() {
    return BSCombinedTriShape::CreateObject();
}

}  // namespace CreateNS_BSCombinedTriShape

void BSCombinedTriShape::LoadBinary(NiStream &kStream) {
    BSASSERT(219, false, "Trying to load a type that can't be saved : BSCombinedTriShape");
}

void BSCombinedTriShape::LinkObject(NiStream &kStream) {
    BSTriShape::LinkObject(kStream);
    pMaterialData = BSGraphics::gRenderer.CreateStructuredBuffer(uiMaterialSize, uiNumObjects, true, true, pLocalMaterialData->Data, false,
        false);
}

bool BSCombinedTriShape::RegisterStreamables(NiStream &kStream) {
    return BSTriShape::RegisterStreamables(kStream);
}

void BSCombinedTriShape::SaveBinary(NiStream &kStream) {
    BSASSERT(238, false, "Trying to save a type that can't be saved : BSCombinedTriShape");
}

bool BSCombinedTriShape::IsEqual(NiObject *pkObject) {
    return false;
}

void BSCombinedTriShape::UpdateMaterialData(BSCombinedTriShape::TextureArrayInfo &arInfos) {
    for (unsigned int uj = 0; uj < 5; ++uj) {
        if (arInfos.Descs[uj].uiDescCount) {
            BSTextureArray::StaticTexture *pcurTexture = new BSTextureArray::StaticTexture(arInfos.Descs[uj].uiDescCount,
                arInfos.Descs[uj].uiMipCount, arInfos.Descs[uj].bIsSrgb);
            pcurTexture->SetName(BSFixedString("[BSCombinedTriShape]"));
            if (arInfos.Descs[uj].pLoadDescs && pcurTexture) {
                pcurTexture->StartLoadSlices(arInfos.Descs[uj].pLoadDescs, arInfos.Descs[uj].uiDescCount);
                pStaticTextures[uj] = pcurTexture;
            }
        }
        for (unsigned int i = 0; i < uiNumObjects; ++i)
            pLocalMaterialData->Data[i].TexIndex[uj] = arInfos.Descs[uj].TexIndicesA[i];
    }
    BSGraphics::gRenderer.Lock();
    BSGraphics::gRenderer.WriteToStructuredBuffer(pMaterialData, pLocalMaterialData->Data, uiMaterialSize, uiNumObjects);
    BSGraphics::gRenderer.Unlock();
}

void BSCombinedTriShape::SetSubGeomLocalTransform(const NiTransform &arTransformation, unsigned int aOffset) {
    WorldDatas[aOffset].NiLocalTransform = arTransformation;
}

void BSCombinedTriShape::UpdateTransformations(const NiTransform &arTransform, const NiTransform &arPreviousTransform, unsigned int aShapeId) {
    CombinedData &rdata = pCombinedData[aShapeId];
    {
        const float niScale = arTransform.m_fScale;
        rdata.WorldData[0] = niScale * arTransform.m_Rotate.GetEntry(0, 0);
        rdata.WorldData[1] = niScale * arTransform.m_Rotate.GetEntry(0, 1);
        rdata.WorldData[2] = niScale * arTransform.m_Rotate.GetEntry(0, 2);
        rdata.WorldData[3] = arTransform.m_Translate.x;
        rdata.WorldData[4] = niScale * arTransform.m_Rotate.GetEntry(1, 0);
        rdata.WorldData[5] = niScale * arTransform.m_Rotate.GetEntry(1, 1);
        rdata.WorldData[6] = niScale * arTransform.m_Rotate.GetEntry(1, 2);
        rdata.WorldData[7] = arTransform.m_Translate.y;
        rdata.WorldData[8] = niScale * arTransform.m_Rotate.GetEntry(2, 0);
        rdata.WorldData[9] = niScale * arTransform.m_Rotate.GetEntry(2, 1);
        rdata.WorldData[10] = niScale * arTransform.m_Rotate.GetEntry(2, 2);
        rdata.WorldData[11] = arTransform.m_Translate.z;
    }
    {
        const float niScale = arPreviousTransform.m_fScale;
        rdata.WorldData[12] = niScale * arPreviousTransform.m_Rotate.GetEntry(0, 0);
        rdata.WorldData[13] = niScale * arPreviousTransform.m_Rotate.GetEntry(0, 1);
        rdata.WorldData[14] = niScale * arPreviousTransform.m_Rotate.GetEntry(0, 2);
        rdata.WorldData[15] = arPreviousTransform.m_Translate.x;
        rdata.WorldData[16] = niScale * arPreviousTransform.m_Rotate.GetEntry(1, 0);
        rdata.WorldData[17] = niScale * arPreviousTransform.m_Rotate.GetEntry(1, 1);
        rdata.WorldData[18] = niScale * arPreviousTransform.m_Rotate.GetEntry(1, 2);
        rdata.WorldData[19] = arPreviousTransform.m_Translate.y;
        rdata.WorldData[20] = niScale * arPreviousTransform.m_Rotate.GetEntry(2, 0);
        rdata.WorldData[21] = niScale * arPreviousTransform.m_Rotate.GetEntry(2, 1);
        rdata.WorldData[22] = niScale * arPreviousTransform.m_Rotate.GetEntry(2, 2);
        rdata.WorldData[23] = arPreviousTransform.m_Translate.z;
    }
}

void BSCombinedTriShape::SetupCombinedData() {
    UpdateCPUWorldBuffer();
    BSGraphics::gRenderer.WriteToStructuredBuffer(pDynamicData, pCombinedData, 100, uiNumObjects);
}
