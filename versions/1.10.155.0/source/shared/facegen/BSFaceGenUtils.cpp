#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/bscoretypes.h"
#include "bscore/bsstring.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bstexturearray.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshaderproperty.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/gamebryoenums.h"
#include "shared/facegen/bsfacegenmanager.h"
#include "shared/facegen/bsfacegenmorphdata.h"
#include "shared/facegen/bsfacegenninode.h"
#include "shared/facegen/bsfacegenutils.h"
#include "shared/facegen/bsfacegenutils.local.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/tesnpc.h"

namespace BSFaceGenUtils { void PrepareHeadGeometry(const TESNPC *apNPC, NiAVObject *apHeadGeometry, const BGSHeadPart *apHeadPart); }
namespace BSFaceGenUtils { void AddHeadPartOnActor(Actor *apActor, BGSHeadPart *apHeadPartToAdd); }
extern BSFixedString bted;

namespace BSFaceGenUtils {

unsigned int GetFaceGenMorphFromText(const char *apText) {
    unsigned int uiresult = 0xFFFFFFFF;
    if (apText) {
        BSFixedString compare(apText);
        for (unsigned int i = 0; i < 54; ++i) {
            if (uiresult != 0xFFFFFFFF)
                break;
            if (operator==(BSFaceGenMorphData::Morphs[i].pName, compare))
                uiresult = i;
        }
    }
    return uiresult;
}

void GenerateMipmapLevels(unsigned char *apucPixelBuffer, unsigned int auiDimensions, unsigned int auiMipmapLevels) {
    unsigned char *pucNextMipMapBuffer = &apucPixelBuffer[4 * auiDimensions * auiDimensions];
    unsigned char *pucCurrentMipMapBuffer = apucPixelBuffer;
    for (unsigned int uiCurrentMipMapLevelDimensions = 0; uiCurrentMipMapLevelDimensions < auiMipmapLevels; ++uiCurrentMipMapLevelDimensions) {
        unsigned char *levelSource = pucCurrentMipMapBuffer;
        unsigned char *levelDestination = pucNextMipMapBuffer;
        unsigned int uiNextMipMapLevelDimensions = auiDimensions;
        auiDimensions >>= 1;
        unsigned int uiFineRowStride = uiNextMipMapLevelDimensions * 4;
        if (uiNextMipMapLevelDimensions == 1) {
            unsigned char *pair = levelSource;
            *levelDestination++ = static_cast<unsigned int>(*levelSource + pair[4]) / 2;
            *levelDestination++ = static_cast<unsigned int>(levelSource[1] + pair[5]) / 2;
            *levelDestination++ = static_cast<unsigned int>(levelSource[2] + pair[6]) / 2;
            *levelDestination++ = static_cast<unsigned int>(levelSource[3] + pair[7]) / 2;
            levelSource += 8;
        } else {
            for (unsigned int y = 0; y < auiDimensions; ++y) {
                for (unsigned int uiValue = 0; uiValue < auiDimensions; ++uiValue) {
                    *levelDestination++ = static_cast<unsigned int>(*levelSource + levelSource[4] + levelSource[uiFineRowStride] + levelSource[uiFineRowStride + 4]) / 4;
                    *levelDestination++ = static_cast<unsigned int>(levelSource[1] + levelSource[5] + levelSource[uiFineRowStride + 1] + levelSource[uiFineRowStride + 5]) / 4;
                    *levelDestination++ = static_cast<unsigned int>(levelSource[2] + levelSource[6] + levelSource[uiFineRowStride + 2] + levelSource[uiFineRowStride + 6]) / 4;
                    *levelDestination++ = static_cast<unsigned int>(levelSource[3] + levelSource[7] + levelSource[uiFineRowStride + 3] + levelSource[uiFineRowStride + 7]) / 4;
                    levelSource += 8;
                }
                levelSource += uiFineRowStride;
            }
        }
        pucCurrentMipMapBuffer = levelSource;
        pucNextMipMapBuffer = levelDestination;
    }
}

CopyToBackBufferFunctor::CopyToBackBufferFunctor(bool abCopyBaseVerts) : bCopyBaseVerts(abCopyBaseVerts) {}

BSVisit::BSVisitControl CopyToBackBufferFunctor::operator()(BSGeometry *apGeometry) {
    if (bCopyBaseVerts)
        BSFaceGenManager::QInstance().RefreshMeshFromBaseMorphExtraData(apGeometry->IsTriShape());
    return BSVisit::Continue;
}

DoUpdateBodyTint::DoUpdateBodyTint(const NiColorA &arTintColor) : rTintColor(arTintColor) {}

UpdateFaceCustomizationTexturesFunctor::UpdateFaceCustomizationTexturesFunctor(TESNPC *apNPC, bool abForceNewTextures,
                                                                               bool abUpdateTextureFilenamesOnly) : pNPC(apNPC),
                                                                               bForceNewTextures(abForceNewTextures),
                                                                               bUpdateTextureFilenamesOnly(abUpdateTextureFilenamesOnly) {}

UpdateHairColorFunctor::UpdateHairColorFunctor(const NiColor &arTintColor) : rTintColor(arTintColor) {}

RemoveHeadPartFromNodeFunctor::RemoveHeadPartFromNodeFunctor(TESNPC *apNPC, NiNode *apNode, BGSHeadPart *apHeadPart) : pNPC(apNPC),
                                                             pNode(apNode), pHeadPartToRemove(apHeadPart) {}

BSVisit::BSVisitControl RemoveHeadPartFromNodeFunctor::operator()(NiAVObject *apAVObject) {
    BSGeometry *pGeometry = apAVObject->IsGeometry();
    if (pGeometry && pGeometry->GetParent() && pGeometry->GetParent()->GetRTTI() == &BSFaceGenNiNode::ms_RTTI &&
        pGeometry->GetParent() == pNode && pGeometry->GetName() == pHeadPartToRemove->QFormEditorIDFixedString()) {
        pNode->DetachChild(pGeometry);
        pNPC->RemoveHeadPart(pHeadPartToRemove, false);
        return BSVisit::Stop;
    }
    return BSVisit::Continue;
}

AddHeadPartOnActorFunctor::AddHeadPartOnActorFunctor(Actor *apActor) : pActor(apActor) {}

}  // namespace BSFaceGenUtils

BSContainer::ForEachResult BSFaceGenUtils::AddHeadPartOnActorFunctor::operator()(BGSHeadPart *apPart) const {
    BSFaceGenUtils::AddHeadPartOnActor(pActor, apPart);
    return BSContainer::Continue;
}

namespace BSFaceGenUtils {

RemoveHeadPartOnActorFunctor::RemoveHeadPartOnActorFunctor(Actor *apActor) : pActor(apActor) {}

bool PreparePreprocessedHeadPart(const TESNPC *apNPC, BSFaceGenNiNode *apFaceNode, const BGSHeadPart *apHeadPart) {
    bool bprepared = false;
    if (apHeadPart) {
        if (apHeadPart->GetModelLength()) {
            BSFixedString cname(const_cast<BGSHeadPart *>(apHeadPart)->GetFormEditorID());
            if (apFaceNode) {
                NiAVObject *pobj = apFaceNode->GetObjectByName(cname);
                if (pobj) {
                    PrepareHeadGeometry(apNPC, pobj, apHeadPart);
                    bprepared = true;
                }
            }
            return bprepared;
        }
    }
    return true;
}

unsigned int QCustomizationBufferSize() {
    return 0x1400;
}

unsigned int QBlendOpShaderFlag(unsigned int auiBlendOp) {
    switch (auiBlendOp) {
    case 4:
        return 2048;
    case 3:
        return 1024;
    case 2:
        return 512;
    case 1:
        return 256;
    }
    return 128;
}

bool DoBoneNamesMatch(const BSFixedString &arName1, const BSFixedString &arName2) {
    bool bresult = operator==(arName1, arName2);
    if (!bresult) {
        const char *name = arName2.QString();
        char pfixedname[256];
        BSsprintf(&pfixedname[0], 256, "skin_%s", name);
        bresult = !BSstricmp(arName1.QString(), pfixedname);
    }
    return bresult;
}

void RemoveHairHighlight(BSTriShape *apHair) {
    if (apHair) {
        BSShaderProperty *pShaderProperty = apHair->QShaderProperty();
        if (pShaderProperty && (pShaderProperty->QFlags() & 2) > 0) {
            apHair->RemoveExtraData(bted);
            pShaderProperty->iLastRenderPassState = 0x7FFFFFFF;
        }
    }
}

SettingT<INISettingCollection> fGeneticBlendFactorSkinTone("fGeneticBlendFactorSkinTone:Facegen", 0.5f);
SettingT<INISettingCollection> fGeneticBlendFactorWeight("fGeneticBlendFactorWeight:Facegen", 0.5f);
SettingT<INISettingCollection> fGeneticBlendFactorBodyMorphRegions("fGeneticBlendFactorBodyMorphRegions:Facegen", 0.5f);
SettingT<INISettingCollection> fGeneticBlendFactorFacialBoneRegions("fGeneticBlendFactorFacialBoneRegions:Facegen", 0.5f);
SettingT<INISettingCollection> fGeneticBlendFactorMorphSliders("fGeneticBlendFactorMorphSliders:Facegen", 0.5f);

void FaceGenData::IncrementStamp() {
    ++Stamp;
    if (Stamp == 0)
        memset(LRU, 0, 512);
}

void FaceGenData::StampLayer(unsigned int aLayer) {
    LRU[aLayer] = Stamp;
}

void FaceGenData::Reset() {
    LayerCount = 0;
    Stamp = 0;
    memset(LRU, 0, 512);
    for (unsigned int i = 0; i < 4; ++i)
        spTexturesA[i] = 0;
}

}  // namespace BSFaceGenUtils
