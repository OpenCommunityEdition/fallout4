#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_textfielddef.h"
#include "scaleform/gfx/gfx_textfielddef.local.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/text/text_styledtext.h"

namespace Scaleform { namespace GFx {

TextFieldDef::~TextFieldDef() {}

TextKeyMap::TextKeyMap() : State(State::State_TextKeyMap) {}

}}  // namespace Scaleform::GFx

namespace Scaleform { namespace GFx { namespace {

int KeyMapEntryComparator::Compare(const TextKeyMap::KeyMapEntry &arKeyMapEntry, const TextKeyMap::KeyMapEntry &arKeyMapEntry2) {
    return arKeyMapEntry.KeyCode - arKeyMapEntry2.KeyCode;
}

int KeyCodeComparator::Compare(const TextKeyMap::KeyMapEntry &arKeyMapEntry, unsigned int auiValue) {
    return arKeyMapEntry.KeyCode - auiValue;
}

}}}  // namespace Scaleform::GFx

namespace Scaleform { namespace GFx {

TextKeyMap *TextKeyMap::InitMacKeyMap() {
    return InitWindowsKeyMap();
}

Clipboard::~Clipboard() {
    if (pStyledText) {
        pStyledText->Release();
        pStyledText = 0;
    }
}

void Clipboard::ReleaseStyledText() {
    if (pStyledText) {
        pStyledText->Release();
        pStyledText = 0;
    }
}

const WStringBuffer &Clipboard::GetText() {
    return PlainText;
}

void Clipboard::SetTextAndStyledText(const wchar_t *apValue, unsigned __int64 aiValue, Render::Text::StyledText *apStyledText) {
    SetStyledText(apStyledText);
    SetText(apValue, aiValue);
}

Render::Text::StyledText *Clipboard::GetStyledText() {
    return pStyledText;
}

}}  // namespace Scaleform::GFx
