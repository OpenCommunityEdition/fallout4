#include <float.h>
#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstscraphashmap.h"
#include "bssystem/bsbasicstreamer.h"
#include "bssystem/bsfixedstring.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/ai/tescondition.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgscharactertint.h"
#include "shared/tesforms/character/bgscharactertintdef.h"
#include "shared/tesforms/gameplay/bgscolorform.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\Character\\BGSCharacterTint.cpp"
namespace BGSCharacterTint { extern const char *ppSlotNamesA[26]; }
namespace BGSCharacterTint {
EntryType GetEntryType(EntrySlot aeSlot);
}
namespace BGSCharacterTint {
bool CheckTypes(EntryType aeType1, EntryType aeType2);
}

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
    BSASSERT(85, aeType1 == aeType2, "ERROR: Tinting entry types do not match.");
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

void Entries::Add(Entry *apEntry, const Template::Groups *apSortTemplate) {
    unsigned int uicursor = 0;
    unsigned int uinumEntries = EntriesA.QSize();
    unsigned int uiinsertAt = EntriesA.QSize();
    if (apSortTemplate) {
        apSortTemplate->ForEachGroup([&](Template::Group *apGroup) -> BSContainer::ForEachResult {
            BSContainer::ForEachResult eres = BSContainer::Continue;
            for (Template::Entry *ptemplate : apGroup->QEntriesA()) {
                if (apEntry->QIDLink() == ptemplate->QID()) {
                    uiinsertAt = uicursor;
                    eres = BSContainer::Stop;
                } else if (uicursor < uinumEntries && EntriesA[uicursor]->QIDLink() == ptemplate->QID()) {
                    ++uicursor;
                }
            }
            return eres;
        });
    }
    if (uiinsertAt >= uinumEntries)
        EntriesA.Add(apEntry);
    else
        EntriesA.Insert(uiinsertAt, apEntry);
}

void Entries::CopyFrom(const Entries &arEntries) {
    Clear();
    arEntries.EntriesA.ForEach([&](Entry *apEntry) -> BSContainer::ForEachResult {
        EntriesA.Add(Entry::Clone(*apEntry));
        return BSContainer::Continue;
    });
}

Entry *Entries::GetEntryByID(unsigned short ausID) const {
    Entry *pret = nullptr;
    for (Entry *pentry : EntriesA) {
        if (pentry->QIDLink() == ausID) {
            pret = pentry;
            break;
        }
    }
    return pret;
}

Entry *Entries::GetFirstEntryForSlot(const Template::Groups *apTemplate, EntrySlot aeSlot) const {
    Entry *pret = nullptr;
    for (Entry *pentry : EntriesA) {
        Template::Entry *ptemplate = apTemplate->GetEntryByID(pentry->QIDLink());
        if (ptemplate && ptemplate->QSlot() == aeSlot && pentry->GetValue() > 0.0f) {
            pret = pentry;
            break;
        }
    }
    return pret;
}

void Entries::MakeContiguous(const Template::Groups *apGroups) {
    if (apGroups) {
        bool hasBrows = GetFirstEntryForSlot(apGroups, Slot_Brow) != nullptr;
        apGroups->ForEachEntry([&](Template::Entry *apTemplate) -> BSContainer::ForEachResult {
            Entry *pentry = GetEntryByID(apTemplate->QID());
            if (pentry) {
                pentry->SetTemplate(apTemplate);
            } else if (!hasBrows || apTemplate->QSlot() != Slot_Brow) {
                pentry = Entry::Create(*apTemplate);
                pentry->SetTemplate(apTemplate);
                EntriesA.Add(pentry);
            }
            return BSContainer::Continue;
        });
        Sort(apGroups);
    }
}

void Entries::MakeMinimal(const Template::Groups *apTemplate) {
    EntriesA.ConditionalRemove([&](Entry *apEntry, bool &arbRemove) -> BSContainer::ForEachResult {
        Template::Entry *ptemplate = apTemplate->GetEntryByID(apEntry->QIDLink());
        arbRemove = !ptemplate || apEntry->GetMatchesTemplateDefault(*ptemplate);
        return BSContainer::Continue;
    });
}

void Entries::SaveGame(const Template::Groups &arTemplate, BGSSaveFormBuffer *apSaveGameBuffer) const {
    unsigned int size = EntriesA.QSize();
    apSaveGameBuffer->SaveData(&size, sizeof(size), 1);
    EntriesA.ForEach([&](Entry *apEntry) -> BSContainer::ForEachResult {
        Template::Entry *ptemplate = arTemplate.GetEntryByID(apEntry->QIDLink());
        if (ptemplate) {
            unsigned short uiid = apEntry->QIDLink();
            apSaveGameBuffer->SaveData(&uiid, sizeof(uiid), 1);
            if (apEntry->GetType() == Type_Palette) {
                unsigned int uicolor = static_cast<PaletteEntry *>(apEntry)->QTintingColor();
                apSaveGameBuffer->SaveData(&uicolor, sizeof(uicolor), 1);
            } else {
                unsigned int uiignore32 = 0xFFFFFFFF;
                apSaveGameBuffer->SaveData(&uiignore32, sizeof(uiignore32), 1);
            }
            float fvalue = apEntry->GetValue();
            apSaveGameBuffer->SaveData(&fvalue, sizeof(fvalue), 1);
        } else {
            unsigned short uiignore16 = 0xFFFF;
            unsigned int uiignore32 = 0xFFFFFFFF;
            float fignore = FLT_MAX;
            apSaveGameBuffer->SaveData(&uiignore16, sizeof(uiignore16), 1);
            apSaveGameBuffer->SaveData(&uiignore32, sizeof(uiignore32), 1);
            apSaveGameBuffer->SaveData(&fignore, sizeof(fignore), 1);
        }
        return BSContainer::Continue;
    });
}

void Entries::SaveToBuffer(const Template::Groups &arTemplate, BSStreamer::ScrapStreamer &arStreamer) const {
    arStreamer << EntriesA.QSize();
    EntriesA.ForEach([&](Entry *apEntry) -> BSContainer::ForEachResult {
        Template::Entry *ptemplate = arTemplate.GetEntryByID(apEntry->QIDLink());
        if (ptemplate) {
            arStreamer << apEntry->QIDLink();
            if (apEntry->GetType() == Type_Palette)
                arStreamer << static_cast<PaletteEntry *>(apEntry)->QTintingColor();
            else
                arStreamer << 0xFFFFFFFF;
            float fvalue = apEntry->GetValue();
            arStreamer << fvalue;
        } else {
            arStreamer << static_cast<unsigned short>(0xFFFF);
            arStreamer << 0xFFFFFFFF;
            arStreamer << FLT_MAX;
        }
        return BSContainer::Continue;
    });
}

void Entries::Sort(const Template::Groups *apTemplate) {
    if (apTemplate) {
        BSTScrapHashMap<Entry *, unsigned int> positionInTemplateMap;
        for (Entry *pentry : EntriesA) {
            unsigned int uicursor = 0;
            apTemplate->ForEachGroup([&](Template::Group *apGroup) -> BSContainer::ForEachResult {
                BSContainer::ForEachResult eres = BSContainer::Continue;
                for (Template::Entry *ptemplate : apGroup->QEntriesA()) {
                    if (pentry->QIDLink() == ptemplate->QID()) {
                        positionInTemplateMap.SetAt(pentry, uicursor);
                        eres = BSContainer::Stop;
                    }
                    ++uicursor;
                }
                return eres;
            });
        }

        QuickSort(EntriesA, [&](Entry *apEntry1, Entry *apEntry2) -> int {
            int iret = 0;
            unsigned int uipos1 = 0;
            positionInTemplateMap.GetAt(apEntry1, uipos1);
            unsigned int uipos2 = 0;
            positionInTemplateMap.GetAt(apEntry2, uipos2);
            if (uipos1 < uipos2)
                iret = -1;
            else if (uipos1 > uipos2)
                iret = 1;
            return iret;
        });
    }
}

}  // namespace BGSCharacterTint

namespace BGSCharacterTint { namespace Template {

Entry *Entry::Clone(const Entry &arEntryToClone, TESForm *apOwner) {
    Entry *pCreate = Create(arEntryToClone.eSlot, arEntryToClone.usUniqueID, apOwner);
    pCreate->CopyData(arEntryToClone);
    return pCreate;
}

void Entry::SetSlot(EntrySlot aeSlot) {
    if (CheckTypes(GetEntryType(eSlot), GetEntryType(aeSlot)))
        eSlot = aeSlot;
}

float Entry::GetDefaultValue() const {
    return 0.0f;
}

void Entry::InitItem(TESForm *apOwner) {
    ChargenConditions.InitItem(apOwner);
}

}}  // namespace BGSCharacterTint::Template

void BGSCharacterTint::Template::Entry::Load(TESFile *apFile) {
    if (apFile->GetTESChunk() != TTGP_ID)
        return;
    Name.LoadChunk(*apFile);
    if (!apFile->NextChunk())
        return;
    if (apFile->GetTESChunk() == TTEB_ID) {
        if (!apFile->NextChunk())
            return;
    }
    if (apFile->GetTESChunk() == TTEF_ID) {
        unsigned short ussaveFlags = 0;
        apFile->GetChunkData(&ussaveFlags, 2);
        cFlags = ussaveFlags;
        if (!apFile->NextChunk())
            return;
    }
    while (apFile->GetTESChunk() == CIDA_ID) {
        ChargenConditions.Load(apFile);
        if (!apFile->NextChunk())
            return;
    }
    LoadImpl(apFile);
}

void BGSCharacterTint::Template::Mask::LoadImpl(TESFile *apFile) {
    if (apFile->GetTESChunk() == TTET_ID) {
        char ctexture[260];
        apFile->GetChunkData(ctexture);
        cMaskTextureName << ctexture;
        if (apFile->NextChunk() && apFile->GetTESChunk() == TTEB_ID) {
            unsigned int uiop = 0;
            apFile->GetChunkData(&uiop, 4);
            eBlendOp = static_cast<BlendOp>(uiop >= 5 ? 0 : uiop);
            apFile->NextChunk();
        }
    }
}

namespace BGSCharacterTint { namespace Template {

void Palette::RemoveNullColorValues() {
    ColorValuesA.ConditionalRemove([](ColorValue &arValue, bool &arRemove) -> BSContainer::ForEachResult {
        arRemove = arValue.fValue == 0.0f;
        return BSContainer::Continue;
    });
}

void Palette::InitItem(TESForm *apOwnerForm) {
    Entry::InitItem(apOwnerForm);
    unsigned int uiindex = 0;
    ColorValuesA.ConditionalRemove([&](ColorValue &arValue, bool &arRemove) -> BSContainer::ForEachResult {
        unsigned int uiid = *reinterpret_cast<unsigned int *>(&arValue.pColor);
        if (uiid == 0 || !TESForm::InitItemT(arValue.pColor, uiid, apOwnerForm)) {
            if (uiindex < uiDefaultIndex)
                --uiDefaultIndex;
            arRemove = true;
        }
        ++uiindex;
        return BSContainer::Continue;
    });
    if (ColorValuesA.QEmpty())
        uiDefaultIndex = 0xFFFFFFFF;
}

float Palette::GetDefaultValue() const {
    if (uiDefaultIndex < ColorValuesA.QSize())
        return ColorValuesA[uiDefaultIndex].fValue;
    return 0.0f;
}

float TextureSet::GetDefaultValue() const {
    return fDefaultValue;
}

Entry *Groups::GetEntryByID(unsigned short ausID) const {
    Entry *pret = nullptr;
    ForEachEntry([&](Entry *apEntry) -> BSContainer::ForEachResult {
        if (apEntry->QID() == ausID)
            pret = apEntry;
        return pret ? BSContainer::Stop : BSContainer::Continue;
    });
    return pret;
}

Entry *Groups::GetFirstEntryForSlot(EntrySlot aeSlot) const {
    Entry *pret = nullptr;
    ForEachEntry([&](Entry *apEntry) -> BSContainer::ForEachResult {
        if (apEntry->QSlot() == aeSlot)
            pret = apEntry;
        return pret ? BSContainer::Stop : BSContainer::Continue;
    });
    return pret;
}

}}  // namespace BGSCharacterTint::Template
