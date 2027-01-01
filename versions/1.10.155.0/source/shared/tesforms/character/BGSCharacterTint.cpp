#include "bssystem/bsbasicstreamer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgscharactertint.h"
#include "shared/tesforms/character/bgscharactertintdef.h"

namespace BGSCharacterTint { extern const char *ppSlotNamesA[26]; }

namespace BGSCharacterTint {

const char *GetSlotName(EntrySlot aSlot) {
    if (aSlot < Slot_Count)
        return ppSlotNamesA[aSlot];
    return 0;
}

EntryType GetEntryType(EntrySlot aeSlot) {
    if (aeSlot >= Slot_Palettes_Start)
        return aeSlot >= Slot_Textures_Start ? Type_Texture : Type_Palette;
    return Type_Mask;
}

bool CheckTypes(EntryType aeType1, EntryType aeType2) {
    return aeType1 == aeType2;
}

void Entry::CopyData(const Entry &arCopy) {
    arCopy.GetType();
    GetType();
    cTintingValue = arCopy.cTintingValue;
}

void Entry::SetFromTemplateDefault(const Template::Entry &arTemplate) {
    cTintingValue = static_cast<unsigned char>(static_cast<__int64>(arTemplate.GetDefaultValue() * 100.0f));
}

bool Entry::GetMatchesTemplateDefault(const Template::Entry &arTemplate) const {
    return static_cast<float>(cTintingValue) == arTemplate.GetDefaultValue() * 100.0f;
}

void Entry::LoadFromImpl(const BSStreamer::ScrapStreamer &arStreamer) {}

EntryType MaskEntry::GetType() const {
    return Type_Mask;
}

EntryType PaletteEntry::GetType() const {
    return Type_Palette;
}

EntryType TextureSetEntry::GetType() const {
    return Type_Texture;
}

}  // namespace BGSCharacterTint

namespace BGSCharacterTint { namespace Template {

Entry *Entry::Clone(const Entry &arEntryToClone, TESForm *apOwner) {
    Entry *pCreate = Create(arEntryToClone.eSlot, arEntryToClone.usUniqueID, apOwner);
    pCreate->CopyData(arEntryToClone);
    return pCreate;
}

float Entry::GetDefaultValue() const {
    return 0.0f;
}

void Entry::InitItem(TESForm *apOwner) {
    ChargenConditions.InitItem(apOwner);
}

float TextureSet::GetDefaultValue() const {
    return fDefaultValue;
}

}}  // namespace BGSCharacterTint::Template
