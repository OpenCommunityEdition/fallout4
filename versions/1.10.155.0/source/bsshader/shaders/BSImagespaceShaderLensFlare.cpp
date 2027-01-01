#include "bscore/bstarray.h"
#include "bsdevices/xprefsettings.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/bslight.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/shaders/bsimagespaceshader.h"
#include "bsshader/shaders/bsimagespaceshaderlensflare.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

namespace BSTextureDB { BSResource::ErrorCode Request(const char *, BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> > &, bool, bool, unsigned int, unsigned int, bool, bool, bool); }

SettingT<INIPrefSettingCollection> bLensFlare("bLensFlare:ImageSpace", true);
SettingT<INISettingCollection> fLensFlareFalloffRange("fLensFlareFalloffRange:ImageSpace", 256.0f);
BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> BSImagespaceShaderLensFlare::SceneLights;

namespace {

NiColorA LightPosData[16];

}  // namespace

void BSLensFlareSpriteRenderData::StartTextureLoad() {
    BSTextureDB::Request(TextureName.QString(), hTexture, true, false, 0, 0, false, true, false);
}

void BSLensFlareSpriteRenderData::SetFlag(BSLensFlareSpriteData::Flags aeFlag, bool abValue) {
    if (abValue)
        Data.uiFlags = static_cast<BSLensFlareSpriteData::Flags>(Data.uiFlags | aeFlag);
    else
        Data.uiFlags = static_cast<BSLensFlareSpriteData::Flags>(Data.uiFlags & ~aeFlag);
}

void BSImagespaceShaderLensFlare::SetupStaticParameters() {
    SetTexture(0, &RenderTarget, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    SetTexture(2, &DepthSampler, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
}

BSImagespaceShaderLensFlareVisibility::BSImagespaceShaderLensFlareVisibility() : BSImagespaceShader("LensFlareVis") {
    uiVersion = 1;
    pTechniqueName = "BSLensFlareVis";
    pFXFilename = "LensFlare";
    BSImagespaceShader::Initialize();
}

void BSImagespaceShaderLensFlareVisibility::SetupGeometry(BSRenderPass *apRenderPass) {}

void BSImagespaceShaderLensFlareVisibility::RestoreGeometry(BSRenderPass *apRenderPass) {}
