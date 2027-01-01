#include <string.h>
#include "bscore/win32/bsstring_win32.h"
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

void BSDFPrePassShader::GetTechniqueName(unsigned int auiTechniqueID, char *apBuffer, unsigned int auiBufferSize) {
    BSstrcpy(apBuffer, auiBufferSize, "PP");
    if (auiTechniqueID & 1)
        BSstrcat(apBuffer, auiBufferSize, "Vc");
    if (auiTechniqueID & 2)
        BSstrcat(apBuffer, auiBufferSize, "T");
    if (auiTechniqueID & 4)
        BSstrcat(apBuffer, auiBufferSize, "Sk");
    if (auiTechniqueID & 8)
        BSstrcat(apBuffer, auiBufferSize, "N");
    if (auiTechniqueID & 0x10)
        BSstrcat(apBuffer, auiBufferSize, "BT");
    if (auiTechniqueID & 0x20)
        BSstrcat(apBuffer, auiBufferSize, "L");
    if (auiTechniqueID & 0x40)
        BSstrcat(apBuffer, auiBufferSize, "E");
    if (auiTechniqueID & 0x80)
        BSstrcat(apBuffer, auiBufferSize, "G");
    if (auiTechniqueID & 0x100)
        BSstrcat(apBuffer, auiBufferSize, "At");
    if (auiTechniqueID & 0x200)
        BSstrcat(apBuffer, auiBufferSize, "Lodl");
    if (auiTechniqueID & 0x400)
        BSstrcat(apBuffer, auiBufferSize, "Tree");
    if (auiTechniqueID & 0x800)
        BSstrcat(apBuffer, auiBufferSize, "Lodi");
    if (auiTechniqueID & 0x1000)
        BSstrcat(apBuffer, auiBufferSize, "Clm");
    if (auiTechniqueID & 0x2000)
        BSstrcat(apBuffer, auiBufferSize, "Msn");
    if (auiTechniqueID & 0x4000)
        BSstrcat(apBuffer, auiBufferSize, "Glow");
    if (auiTechniqueID & 0x8000)
        BSstrcat(apBuffer, auiBufferSize, "Blnd");
    if (auiTechniqueID & 0x10000)
        BSstrcat(apBuffer, auiBufferSize, "Ms");
    if (auiTechniqueID & 0x20000)
        BSstrcat(apBuffer, auiBufferSize, "H");
    if (auiTechniqueID & 0x40000)
        BSstrcat(apBuffer, auiBufferSize, "St");
    if (auiTechniqueID & 0x80000)
        BSstrcat(apBuffer, auiBufferSize, "Th");
    if (auiTechniqueID & 0x100000)
        BSstrcat(apBuffer, auiBufferSize, "Tn");
    if (auiTechniqueID & 0x200000)
        BSstrcat(apBuffer, auiBufferSize, "D");
    if (auiTechniqueID & 0x400000)
        BSstrcat(apBuffer, auiBufferSize, "Dm");
    if (auiTechniqueID & 0x800000)
        BSstrcat(apBuffer, auiBufferSize, "Ps");
    if (auiTechniqueID & 0x1000000)
        BSstrcat(apBuffer, auiBufferSize, "Aam");
    if (auiTechniqueID & 0x2000000)
        BSstrcat(apBuffer, auiBufferSize, "Llodb");
    if (auiTechniqueID & 0x4000000)
        BSstrcat(apBuffer, auiBufferSize, "Gr");
    if (auiTechniqueID & 0x8000000)
        BSstrcat(apBuffer, auiBufferSize, "I");
    if (auiTechniqueID & 0x10000000)
        BSstrcat(apBuffer, auiBufferSize, "C");
    if (auiTechniqueID & 0x20000000)
        BSstrcat(apBuffer, auiBufferSize, "Cv");
    if (auiTechniqueID & 0x40000000)
        BSstrcat(apBuffer, auiBufferSize, "Bt");
    if (auiTechniqueID & 0x80000000)
        BSstrcat(apBuffer, auiBufferSize, "Face");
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
