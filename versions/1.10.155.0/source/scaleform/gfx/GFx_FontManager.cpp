#include <string.h>
#include "scaleform/gfx/gfx_fontlib.h"
#include "scaleform/gfx/gfx_fontmanager.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/text/text_fontmanager.h"

namespace Scaleform { namespace GFx {

State *FontManagerStates::GetStateAddRef(State::StateType aeStateType) const {
    if (aeStateType == State::State_FontLib) {
        if (pFontLib)
            pFontLib->AddRef();
        return pFontLib;
    }
    if (aeStateType == State::State_FontMap) {
        if (pFontMap)
            pFontMap->AddRef();
        return pFontMap;
    }
    if (aeStateType == State::State_FontProvider) {
        if (pFontProvider)
            pFontProvider->AddRef();
        return pFontProvider;
    }
    if (aeStateType == State::State_Translator) {
        if (pTranslator)
            pTranslator->AddRef();
        return pTranslator;
    }
    return pDelegate->GetStateAddRef(aeStateType);
}

}}  // namespace Scaleform::GFx

unsigned char Scaleform::GFx::FontManagerStates::CheckStateChange(Scaleform::GFx::FontLib *pfontLib, Scaleform::GFx::FontMap *pfontMap,
    Scaleform::GFx::FontProvider *pfontProvider, Scaleform::GFx::Translator *ptranslator) {
    unsigned char changed = 0;
    if (pFontLib != pfontLib) {
        changed = 1;
        pFontLib = pfontLib;
    }
    if (pFontMap != pfontMap) {
        changed |= 2;
        pFontMap = pfontMap;
    }
    if (pFontProvider != pfontProvider) {
        changed |= 4;
        pFontProvider = pfontProvider;
    }
    if (pTranslator != ptranslator) {
        changed |= 8;
        pTranslator = ptranslator;
    }
    return changed;
}

Scaleform::GFx::FontManager::FontManager(Scaleform::GFx::MovieImpl *movie, Scaleform::GFx::MovieDefImpl *pdefImpl,
    Scaleform::GFx::FontManagerStates *pstate) {
    pMovie = movie;
    pDefImpl = pdefImpl;
    pWeakLib = 0;
    pState = pstate;
    commonInit();
}

Scaleform::GFx::FontManager::FontManager(Scaleform::GFx::ResourceWeakLib *pweakLib, Scaleform::GFx::FontManagerStates *pstate) {
    pMovie = 0;
    pDefImpl = 0;
    pWeakLib = pweakLib;
    pState = pstate;
    commonInit();
}

Scaleform::GFx::FontHandle *Scaleform::GFx::FontManager::CreateFontHandle(const char *pfontName, unsigned int matchFontFlags,
    bool allowListOfFonts, Scaleform::Render::Text::FontManagerBase::FontSearchPathInfo *searchInfo) {
    if (!allowListOfFonts)
        return CreateFontHandleFromName(pfontName, matchFontFlags, searchInfo);
    FontHandle *pHandle = 0;
    const char *pname = pfontName;
    const char *comma;
    do {
        char nameBuf[128];
        const char *name;
        comma = static_cast<const char *>(strchr(pname, 44));
        if (comma) {
            __int64 len = comma - pname;
            if (static_cast<unsigned __int64>(len) > 127)
                continue;
            strncpy_s(nameBuf, 127, pname, len);
            ++pname;
            nameBuf[len] = '\0';
            pname += len;
            name = nameBuf;
        } else {
            name = pname;
        }
        pHandle = CreateFontHandleFromName(name, matchFontFlags, searchInfo);
    } while (!pHandle && comma);
    return pHandle;
}

namespace Scaleform { namespace GFx {

void FontManager::SetIMECandidateFont(FontHandle *apFontHandle) {
    pIMECandidateFont = apFontHandle;
}

FontHandle *FontManager::GetEmptyFont() {
    pEmptyFont->AddRef();
    return pEmptyFont;
}

}}  // namespace Scaleform::GFx
