#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshader.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bslightingshadermaterial.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "Shaders\\BSLightingShaderProperty.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

SettingT<INISettingCollection> fDefaultSpecularLODFadeStart("fSpecularLODFadeStart:LightingShader", 0.09f);
SettingT<INISettingCollection> fDefaultSpecularLODFadeEnd("fSpecularLODFadeEnd:LightingShader", 0.1f);
SettingT<INISettingCollection> fDefaultEnvmapLODFadeStart("fEnvmapLODFadeStart:LightingShader", 0.09f);
SettingT<INISettingCollection> fDefaultEnvmapLODFadeEnd("fEnvmapLODFadeEnd:LightingShader", 0.1f);
SettingT<INISettingCollection> fDefaultDecalLODFadeStart("fDecalLODFadeStart:LightingShader", 0.05f);
SettingT<INISettingCollection> fDefaultDecalLODFadeEnd("fDecalLODFadeEnd:LightingShader", 0.06f);
SettingT<INISettingCollection> fDefaultRefractionLODFadeStart("fRefractionLODFadeStart:LightingShader", 0.025f);
SettingT<INISettingCollection> fDefaultRefractionLODFadeEnd("fRefractionLODFadeEnd:LightingShader", 0.03f);
SettingT<INISettingCollection> fDefaultEyeEnvmapLODEnd("fEyeEnvmapLODEnd:LightingShader", 0.05f);
SettingT<INIPrefSettingCollection> bScreenSpaceReflections("bScreenSpaceReflections:LightingShader", true);
SettingT<INIPrefSettingCollection> bScreenSpaceSubsurfaceScattering("bScreenSpaceSubsurfaceScattering:LightingShader", true);
SettingT<INISettingCollection> fWetSpeed("fWetSpeed:LightingShader", 0.03f);
SettingT<INISettingCollection> fDrySpeed("fDrySpeed:LightingShader", 0.02f);
SettingT<INISettingCollection> fHairPrimSpecScale("fHairPrimSpecScale:HairLighting", 0.02f);
SettingT<INISettingCollection> fHairPrimSpecPow("fHairPrimSpecPow:HairLighting", 125.0f);
SettingT<INISettingCollection> fHairPrimSpecShift("fHairPrimSpecShift:HairLighting", 0.36f);
SettingT<INISettingCollection> fHairSecSpecScale("fHairSecSpecScale:HairLighting", 1.2f);
SettingT<INISettingCollection> fHairSecSpecPow("fHairSecSpecPow:HairLighting", 160.0f);
SettingT<INISettingCollection> fHairSecSpecShift("fHairSecSpecShift:HairLighting", -0.4f);
BSTArray<NiColor, BSTArrayHeapAllocator> BSLightingShaderProperty::DebugTintColorTableS;

NiObject *BSLightingShaderProperty::CreateObject() {
    AutoMemContext memContext(MC_GB_SYSTEM, true, BS_FILE, 202);
    return new BSLightingShaderProperty;
}

namespace CreateNS_BSLightingShaderProperty {

NiObject *Create() {
    return BSLightingShaderProperty::CreateObject();
}

}  // namespace CreateNS_BSLightingShaderProperty

void BSLightingShaderProperty::LoadBinary(NiStream &kStream) {
    int iValue;
    NiStreamLoadBinary(kStream, iValue);
    BSLightingShaderMaterialBase *pCreateOnScrapHeap = BSLightingShaderMaterialBase::CreateOnScrapHeap(iValue);
    SetMaterial(0, false);
    pMaterial = pCreateOnScrapHeap;
    BSShaderProperty::LoadBinary(kStream);
    kStream.ReadLinkID();
    NiColor kColor;
    kColor.LoadBinary(kStream);
    NiColor *pEmitColor2 = pEmitColor;
    if (pEmitColor2 && (ulFlags & 0x400000) > 0)
        *pEmitColor2 = kColor;
    NiStreamLoadBinary(kStream, fEmitColorScale);
    if (kStream.m_BSStreamHeader.uiVersion >= 125)
        kStream.LoadFixedString(rootName);
    pCreateOnScrapHeap->LoadBinary(kStream);
}

bool BSLightingShaderProperty::IsEqual(NiObject *apObject) {
    return false;
}

void BSLightingShaderProperty::PostLinkObject(NiStream &kStream) {
    AutoMemContext memContext(MC_RENDER_PROPERTY, true, BS_FILE, 311);
    BSShaderProperty::PostLinkObject(kStream);
}

int BSLightingShaderProperty::QShader() const {
    return 8;
}

const BSFixedString &BSLightingShaderProperty::GetRootName() const {
    return rootName;
}

NiObject *BSLightingShaderProperty::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext memContext(MC_RENDER_PROPERTY, true, BS_FILE, 697);
    BSLightingShaderProperty *pShaderProperty = new BSLightingShaderProperty;
    CopyMembers(pShaderProperty, arCloneData);
    return pShaderProperty;
}

void BSLightingShaderProperty::CopyMembers(BSLightingShaderProperty *pDest, NiCloningProcess &arCloneData) {
    BSShaderProperty::CopyMembers(pDest, arCloneData);
    if ((ulFlags & 0x400000) > 0) {
        NiColor *pEmitColor2 = pEmitColor;
        NiColor *pEmitColor3 = pDest->pEmitColor;
        *pEmitColor3 = *pEmitColor2;
    } else {
        pDest->ReplaceEmitColor(pEmitColor);
    }
    pDest->kProjectedUVParams = kProjectedUVParams;
    pDest->kProjectedUVColor = kProjectedUVColor;
    pDest->fEmitColorScale = fEmitColorScale;
}

bool BSLightingShaderProperty::SetupGeometry(BSGeometry *apGeometry) {
    MakeValidForRendering(apGeometry);
    return true;
}

#ifdef BETAVERSION
void BSLightingShaderProperty::CheckForMultipleUniqueFeatures(const char *apObjectName, const char *apGeometryName) const {}
#endif

bool BSLightingShaderProperty::CanMerge(const BSShaderProperty *apProp) const {
    if (!BSShaderProperty::CanMerge(apProp))
        return false;
    bool bResult;
    if (!apProp)
        bResult = false;
    else
        bResult = const_cast<BSShaderProperty *>(apProp)->IsExactKindOf(&ms_RTTI);
    const BSLightingShaderProperty *plightprop = static_cast<const BSLightingShaderProperty *>(bResult ? apProp : 0);
    return plightprop ? ((!pEmitColor && !plightprop->pEmitColor) || (pEmitColor && plightprop->pEmitColor
        && *pEmitColor == *plightprop->pEmitColor)) && fEmitColorScale == plightprop->fEmitColorScale : false;
}

void BSLightingShaderProperty::SetRefractionRecurse(NiAVObject *apObject, bool abEnable, float afRefractionPower, bool abTinted) {
    if (!apObject)
        return;
    if (apObject->IsTriShape()) {
        NiProperty *pProperty = apObject->IsTriShape()->QProperty(1);
        if (pProperty) {
            static_cast<BSShaderProperty *>(pProperty)->SetFlag(2, abEnable);
            if (pProperty->IsExactKindOf(&ms_RTTI) && (static_cast<BSShaderProperty *>(pProperty)->QFlags() & 0xFFFFFFFF & 0x8000) <= 0) {
                static_cast<BSShaderProperty *>(pProperty)->MakeUnique();
                static_cast<BSShaderProperty *>(pProperty)->SetFlag(0xD, abEnable);
                static_cast<BSLightingShaderProperty *>(pProperty)->SetRefractionPower(afRefractionPower);
            }
        }
    } else {
        NiNode *pnode = apObject->IsNode();
        if (pnode) {
            unsigned int ucount = pnode->GetArrayCount();
            for (unsigned int i = 0; i < ucount; ++i) {
                NiAVObject *pchild = pnode->GetAt(i);
                if (pchild)
                    SetRefractionRecurse(pchild, abEnable, afRefractionPower, abTinted);
            }
        }
    }
}

void BSLightingShaderProperty::LoadTextureSet(const char *apcfilename) {
    static_cast<BSLightingShaderMaterialBase *>(pMaterial)->LoadTextureSet(apcfilename, 0, (ulFlags & 0x1000) <= 0);
}

unsigned int BSLightingShaderProperty::AddToDebugTintTable(const NiColor &aColor) {
    ArrayEqualFunctor<NiColor, NiColor> equal;
    unsigned int uiindex = Find(DebugTintColorTableS, aColor, 0, equal);
    if (uiindex == 0xFFFFFFFF) {
        unsigned int iindex = DebugTintColorTableS.Add(aColor);
        uiindex = iindex;
    }
    return uiindex;
}

void BSLightingShaderProperty::UpdateStencilRef(unsigned short auiValue) {
    BSRenderPass *pp = kRenderPassList.QHead();
    if (!pp)
        return;
    do {
        if (pp->pShader == BSShaderManager::GetShader(4)) {
            char *pcString = pp->pCommandBuffer;
            if (pcString)
                pcString[7] = auiValue;
        }
        pp = pp->GetNext();
    } while (pp);
}
