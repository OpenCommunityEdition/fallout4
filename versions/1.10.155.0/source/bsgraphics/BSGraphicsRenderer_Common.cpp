#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsresourcenibinarystream.h"

namespace BSGraphics { extern BSGraphics::RenderTargetManager gRenderTargetManager; }
extern BSFixedString Timer_FrameDurationC;

namespace BSGraphics {

SettingT<INISettingCollection> iUseDXDeviceDebug("iUseDXDeviceDebug:Display", 0);
BSFixedString Timer_FrameDurationC("Frame Duration");

unsigned int Renderer::GetTextureMaxDegradeLevel(const Texture *apTexture) const {
    return 3;
}

}  // namespace BSGraphics

bool BSGraphics::Renderer::IsFormatSRGB(unsigned int auiFormat) {
    bool bresult = false;
    switch (auiFormat) {
    case 29:
    case 72:
    case 75:
    case 78:
    case 91:
    case 93:
    case 99:
        bresult = true;
    }
    return bresult;
}

namespace BSGraphics {

const BSFixedString &Renderer::QTimerFrameDuration() {
    return Timer_FrameDurationC;
}

Texture *Renderer::Create3DTextureFrom2D(const char *apFilename) {
    BSResourceNiBinaryStream kResourceNiBinaryStream(apFilename, false, 0, false);
    return Create3DTextureFrom2D(kResourceNiBinaryStream);
}

void Renderer::SetVertexBuffer(TriShape *apTriShape, VertexBuffer *apVB) {
    if (apVB != apTriShape->pVB) {
        if (apVB)
            IncRef(apVB);
        if (apTriShape->pVB)
            DecRef(apTriShape->pVB);
        apTriShape->pVB = apVB;
    }
}

}  // namespace BSGraphics

void BSGraphics::Renderer::RasterStateSetScissorRect(float aLeft, float aTop, float aRight, float aBottom) {
    float h = BSGraphics::gRenderTargetManager.QCurrentRenderTargetWidth();
    float w = BSGraphics::gRenderTargetManager.QCurrentRenderTargetHeight();
    unsigned int t = static_cast<unsigned int>(h * aLeft);
    unsigned int r = static_cast<unsigned int>(h * aRight) + 1;
    unsigned int l = static_cast<unsigned int>(w * aTop);
    unsigned int b = static_cast<unsigned int>(w * aBottom) + 1;
    if (t)
        --t;
    if (l)
        --l;
    RasterStateSetScissorRect(t, l, r - t, b - l);
}
