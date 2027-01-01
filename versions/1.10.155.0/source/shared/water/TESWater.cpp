#include "bscore/bstarray.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/bsmultiboundaabb.h"
#include "bsmain/xinisetting.h"
#include "bsshader/shaders/bswatershadermaterial.h"
#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/fileio/tes.h"
#include "shared/tesforms/world/teswaterform.h"
#include "shared/tesforms/world/tesworldspace.h"
#include "shared/water/teswater.h"
#include "shared/water/teswater.local.h"

extern TES *tes;

SettingT<INISettingCollection> TESWaterSystem::fSurfaceTileSize("fSurfaceTileSize:Water", 2048.0f);
SettingT<INISettingCollection> TESWaterSystem::fTileTextureDivisor("fTileTextureDivisor:Water", 4.75f);
SettingT<INISettingCollection> TESWaterSystem::bUseWater("bUseWater:Water", true);
SettingT<INISettingCollection> TESWaterSystem::bUseWaterShader("bUseWaterShader:Water", true);
SettingT<INISettingCollection> TESWaterSystem::bUseWaterHiRes("bUseWaterHiRes:Water", false);
SettingT<INISettingCollection> TESWaterSystem::bUseWaterHDR("bUseWaterHDR", true);
SettingT<INIPrefSettingCollection> TESWaterSystem::bUseWaterDepth("bUseWaterDepth:Water", true);
SettingT<INISettingCollection> TESWaterSystem::bUsePerWorldSpaceWaterNoise("bUsePerWorldSpaceWaterNoise:Water", true);
SettingT<INIPrefSettingCollection> TESWaterSystem::bUseWaterReflections("bUseWaterReflections:Water", true);
SettingT<INISettingCollection> TESWaterSystem::bUseWaterReflectionBlur("bUseWaterReflectionBlur:Water", false);
SettingT<INISettingCollection> TESWaterSystem::bUseCubeMapReflections("bUseCubeMapReflections:Water", false);
SettingT<INISettingCollection> TESWaterSystem::iWaterBlurAmount("iWaterBlurAmount:Water", 1);
SettingT<INIPrefSettingCollection> TESWaterSystem::bUseWaterRefractions("bUseWaterRefractions:Water", true);
SettingT<INISettingCollection> TESWaterSystem::bReflectExplosions("bReflectExplosions:Water", false);
SettingT<INISettingCollection> TESWaterSystem::bAutoWaterSilhouetteReflections("bAutoWaterSilhouetteReflections:Water", false);
SettingT<INISettingCollection> TESWaterSystem::bForceHighDetailReflections("bForceHighDetailReflections:Water", false);
SettingT<INISettingCollection> TESWaterSystem::bForceLowDetailReflections("bForceLowDetailReflections:Water", false);
SettingT<INISettingCollection> TESWaterSystem::fCubeMapRefreshRate("fCubeMapRefreshRate:Water", 0.0f);
SettingT<INISettingCollection> TESWaterSystem::bReflectLODLand("bReflectLODLand:Water", true);
SettingT<INISettingCollection> TESWaterSystem::bReflectLODObjects("bReflectLODObjects:Water", true);
SettingT<INISettingCollection> TESWaterSystem::bReflectLODTrees("bReflectLODTrees:Water", true);
SettingT<INISettingCollection> TESWaterSystem::bReflectSky("bReflectSky:Water", false);
SettingT<INISettingCollection> TESWaterSystem::fWadingWaterQuadSize("fWadingWaterQuadSize:Water", 2048.0f);
SettingT<INISettingCollection> TESWaterSystem::fWadingWaterTextureRes("fWadingWaterTextureRes:Water", 512.0f);
SettingT<INISettingCollection> TESWaterSystem::fWaterGroupHeightRange("fWaterGroupHeightRange:Water", 10.0f);
SettingT<INISettingCollection> TESWaterSystem::uMaxExteriorWaterReflections("uMaxExteriorWaterReflections:Water", 2u);
SettingT<INISettingCollection> TESWaterSystem::uMaxInteriorWaterReflections("uMaxInteriorWaterReflections:Water", 4u);
SettingT<INISettingCollection> TESWaterSystem::fExteriorWaterReflectionThreshold("fExteriorWaterReflectionThreshold:Water", 300.0f);
SettingT<INISettingCollection> TESWaterSystem::fInteriorWaterReflectionThreshold("fInteriorWaterReflectionThreshold:Water", 10.0f);
SettingT<INIPrefSettingCollection> TESWaterSystem::bUseWaterDisplacements("bUseWaterDisplacements:Water", true);
SettingT<INISettingCollection> TESWaterSystem::bUseBulletWaterDisplacements("bUseBulletWaterDisplacements:Water", true);
SettingT<INISettingCollection> TESWaterSystem::bUseWaterLOD("bUseWaterLOD:Water", true);
SettingT<INISettingCollection> TESWaterSystem::iAnimFPS("uSurfaceFPS:Water", 12u);

DoAddWater::DoAddWater(TESWaterForm *apWaterType, float afForcedHeight, const BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator> *apMultiBoundShapeA, bool abNoDisplacements, bool abProceduralWater) : pWaterType(apWaterType), fForcedHeight(afForcedHeight), pMultiBoundShapeA(apMultiBoundShapeA), bNoDisplacements(abNoDisplacements), bProceduralWater(abProceduralWater) {}

DoRemoveWater::DoRemoveWater() {}

DoFadeWaterRipples::DoFadeWaterRipples(float afFadeAmount) : fFadeAmount(afFadeAmount) {}

void TESWaterReflections::SetStaticReflections(NiTexture *apTexture) {
    spWaterMaterial->spStaticReflectionMap = apTexture;
}

NiTexture *TESWaterReflections::QStaticReflections() {
    if (spWaterMaterial)
        return spWaterMaterial->spStaticReflectionMap;
    return 0;
}

void TESWaterReflections::SetPosition(const NiPoint3 &arPos) {
    ReflectWaterPlane.m_fConstant = arPos.z;
}

TESWorldSpace *TESWaterSystem::GetActiveWorldSpace() {
    if (!pCustomWorldSpace)
        return tes->GetWorldSpace();
    return pCustomWorldSpace;
}
