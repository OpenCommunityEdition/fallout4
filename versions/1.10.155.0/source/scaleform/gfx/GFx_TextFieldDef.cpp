#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_textfielddef.h"
#include "scaleform/gfx/gfx_textfielddef.local.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_keycodes.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/text/text_styledtext.h"

namespace Scaleform { namespace GFx {

TextFieldDef::~TextFieldDef() {}

}}  // namespace Scaleform::GFx

void Scaleform::GFx::TextFieldDef::InitEmptyTextDef() {
    unsigned short flag = 2048;
    Scaleform::Render::Color kColor;
    kColor.Channels.Green = 0;
    kColor.Channels.Red = 0;
    kColor.Channels.Blue = 0;
    Flags |= flag;
    kColor.Channels.Alpha = 255;
    ColorV = kColor;
    TextHeight = 240.0f;
    Flags |= 0x528;
}

namespace Scaleform { namespace GFx {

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

const Scaleform::GFx::TextKeyMap::KeyMapEntry *Scaleform::GFx::TextKeyMap::Find(unsigned int keyCode,
    const Scaleform::KeyModifiers &specKeysState, Scaleform::GFx::TextKeyMap::KeyState state) const {
    const KeyMapEntry *pentry = FindFirstEntry(keyCode);
    while (pentry) {
        if (pentry->mState == state && (specKeysState.States & pentry->SpecKeysPressed) == pentry->SpecKeysPressed)
            return pentry;
        __int64 index = pentry - Map.GetDataPtr();
        if (!(index + 1 < Map.GetSize() && Map.GetDataPtr()[index + 1].KeyCode == pentry->KeyCode))
            break;
        pentry = &Map.GetDataPtr()[index + 1];
    }
    return 0;
}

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
