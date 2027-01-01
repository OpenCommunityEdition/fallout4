#include <d3d11.h>
#include <intrin.h>
#include "bsdevices/xprefsettings.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/xinisetting.h"
#include "game/savegame/bgssaveloadfile.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

namespace BSGraphics { extern BSGraphics::Renderer gRenderer; }

namespace ScreenShot {

SettingT<INISettingCollection> siniBaseName("sScreenShotBaseName:Display", "ScreenShot");
SettingT<INIPrefSettingCollection> iiniIndex("iScreenShotIndex:Display", 0);
SettingT<INISettingCollection> bScreenshotToFile("bScreenshotToFile:Display", true);
SettingT<INISettingCollection> bScreenshotToClipboard("bScreenshotToClipboard:Display", false);

void SaveScreenShot(BGSSaveLoadFile *apSaveFile, NiPointer<NiTexture> aspScreenshot) {
    BSGraphics::TextureAccess textureAccess;
    BSGraphics::gRenderer.Lock();
    BSGraphics::gRenderer.MapTexture(aspScreenshot->QRendererTexture(), BSGraphics::MAP_READ, textureAccess);
    apSaveFile->Write(static_cast<char *>(textureAccess.MappedResource.pData), textureAccess.MappedResource.DepthPitch);
    BSGraphics::gRenderer.UnmapTexture(aspScreenshot->QRendererTexture());
    BSGraphics::gRenderer.Unlock();
}

}  // namespace ScreenShot
