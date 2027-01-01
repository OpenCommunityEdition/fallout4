#include "scaleform/gfx/gfx_fontlib.h"
#include "scaleform/gfx/gfx_fontmanager.h"
#include "scaleform/gfx/gfx_loader.h"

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

void FontManager::SetIMECandidateFont(FontHandle *apFontHandle) {
    pIMECandidateFont = apFontHandle;
}

FontHandle *FontManager::GetEmptyFont() {
    pEmptyFont->AddRef();
    return pEmptyFont;
}

}}  // namespace Scaleform::GFx
