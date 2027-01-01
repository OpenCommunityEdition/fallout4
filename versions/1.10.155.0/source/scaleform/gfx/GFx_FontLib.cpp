#include "scaleform/gfx/gfx_fontlib.h"
#include "scaleform/gfx/gfx_fontresource.h"
#include "scaleform/gfx/gfx_player.h"

namespace Scaleform { namespace GFx {

void FontLib::FontResult::SetResult(MovieDef *apMovieDef, FontResource *apFontResource) {
    if (apMovieDef)
        apMovieDef->AddRef();
    if (apFontResource)
        apFontResource->AddRef();
    if (pMovieDef)
        pMovieDef->Release();
    if (pFontResource)
        pFontResource->Release();
    pMovieDef = apMovieDef;
    pFontResource = apFontResource;
}

FontLib::FontResult::~FontResult() {
    if (pMovieDef)
        pMovieDef->Release();
    if (pFontResource)
        pFontResource->Release();
}

}}  // namespace Scaleform::GFx
