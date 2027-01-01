#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsresourcenibinarystream.h"

extern BSFixedString Timer_FrameDurationC;

namespace BSGraphics {

SettingT<INISettingCollection> iUseDXDeviceDebug("iUseDXDeviceDebug:Display", 0);

unsigned int Renderer::GetTextureMaxDegradeLevel(const Texture *apTexture) const {
    return 3;
}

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
