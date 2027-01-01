#include "bsgraphics/bsgraphicstypes.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshader.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/shaders/bsdfprepassshader.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

namespace { extern bool ForceZWrites; }
namespace { extern NiPointer<NiTexture> spBoneTintingMaskTexture; }
namespace { extern NiPointer<NiTexture> spBoneTintingScanTexture; }
extern SettingT<INISettingCollection> sCharGenBoneTintMaskTexture;
extern SettingT<INISettingCollection> sCharGenBoneTintScanTexture;
namespace { extern BSGraphics::DepthStencilDepthMode DefaultDepthMode; }

#ifdef BETAVERSION
namespace { extern bool DisableAlphaTestGeometry; }
#endif

SettingT<INISettingCollection> fPipboyScreenGlassDepth("fPipboyScreenGlassDepth:Display", 0.4f);
SettingT<INISettingCollection> fPipboyScreenGlassRefractStrength("fPipboyScreenRefractionStrength:Display", 0.07f);
SettingT<INISettingCollection> fLODLandSpecPower("fLODLandSpecPower:TerrainManager", 0.22f);
SettingT<INISettingCollection> fLODLandSpecScale("fLODLandSpecScale:TerrainManager", 0.06f);

SettingT<INISettingCollection> sCharGenBoneTintMaskTexture("sCharGenBoneTintMaskTexture:Interface",
    "Interface/CharacterGen/SelectionTest_d.dds");

SettingT<INISettingCollection> sCharGenBoneTintScanTexture("sCharGenBoneTintScanTexture:Interface", "Effects/Gradients/CGScanGrad.dds");
SettingT<INISettingCollection> fCharGenBoneTintScanTime("fCharGenBoneTintScanTime:Interface", 1.0f);

BSDFPrePassShader::BSDFPrePassShader() : BSShader("DFPrepass") {
    iShaderType = 4;
    pInstance = this;
}

BSDFPrePassShader::~BSDFPrePassShader() {
    pInstance = 0;
}

unsigned int BSDFPrePassShader::GetShaderDeclFromID(unsigned int auiID) {
    return static_cast<unsigned char>(auiID);
}

#ifdef BETAVERSION
void BSDFPrePassShader::ToggleAlphaTestGeometryEnabled() {
    DisableAlphaTestGeometry = !DisableAlphaTestGeometry;
}
#endif

void BSDFPrePassShader::SetForceZWrites(bool aEnable) {
    ForceZWrites = aEnable;
}

void BSDFPrePassShader::SetDefaultZMode(BSGraphics::DepthStencilDepthMode aMode) {
    DefaultDepthMode = aMode;
}

void BSDFPrePassShader::RestoreMaterial(const BSShaderMaterial *apShaderMaterial) {}

unsigned int BSDFPrePassShader::GetBonesVertexConstant() const {
    return 26;
}

void BSDFPrePassShader::KillSDM() {
    spBoneTintingMaskTexture = 0;
    spBoneTintingScanTexture = 0;
}

void BSDFPrePassShader::InitChargenBoneTintTextures() {
    BSShaderManager::GetTexture(sCharGenBoneTintMaskTexture.String(), true, spBoneTintingMaskTexture, false, false, false);
    BSShaderManager::GetTexture(sCharGenBoneTintScanTexture.String(), true, spBoneTintingScanTexture, false, false, false);
}

void BSDFPrePassShader::FreeChargenBoneTintTextures() {
    spBoneTintingMaskTexture = 0;
    spBoneTintingScanTexture = 0;
}
