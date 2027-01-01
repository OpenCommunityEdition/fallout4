#pragma once
#include "bscore/bstarrayalg.h"
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "shared/ai/tescondition.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgscharactertintdef.h"

class BGSColorForm;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
class TESFile;
class TESForm;
namespace BGSCharacterTint { class Entries; class Entry; class MaskEntry; class PaletteEntry; class TextureSetEntry; }
namespace BGSCharacterTint { namespace Template { class Entry; class Group; class Groups; class Mask; class Palette; class TextureSet; }}
namespace BSStreamer { class ScrapStreamer; }

namespace BGSCharacterTint {

class Entries {
public:
    Entries(unsigned int auiInitialSize) { EntriesA.SetSize(auiInitialSize); }
    ~Entries() { Clear(); }
    void Add(BGSCharacterTint::Entry *apEntry, const BGSCharacterTint::Template::Groups *apSortTemplate);
    void Clear() { ClearArray(EntriesA, true); }
    BGSCharacterTint::Entry *GetAt(unsigned int auiIndex) const { return EntriesA[auiIndex]; }
    bool QEmpty() const { return EntriesA.QSize() == 0; }
    unsigned int QSize() const { return EntriesA.QSize(); }
    void RemoveAt(unsigned int auiIndex) { EntriesA.Remove(auiIndex); }
    void CopyFrom(const BGSCharacterTint::Entries &arEntries);
    BGSCharacterTint::Entry *GetEntryByID(unsigned short ausID) const;
    BGSCharacterTint::Entry *GetFirstEntryForSlot(const BGSCharacterTint::Template::Groups *apTemplate, BGSCharacterTint::EntrySlot aeSlot) const;
    void MakeContiguous(const BGSCharacterTint::Template::Groups *apGroups);
    void MakeMinimal(const BGSCharacterTint::Template::Groups *apTemplate);
    void SetEntryData(const BGSCharacterTint::Template::Groups &arTemplate, unsigned short ausID, float afValue, unsigned int auiColor);
    void Sort(const BGSCharacterTint::Template::Groups *apTemplate);
    void LoadGame(const BGSCharacterTint::Template::Groups *apTemplate, BGSLoadFormBuffer *apLoadGameBuffer, unsigned int aNumEntriesToLoad);
    void SaveGame(const BGSCharacterTint::Template::Groups &arTemplate, BGSSaveFormBuffer *apSaveGameBuffer) const;
    void SaveToBuffer(const BGSCharacterTint::Template::Groups &arTemplate, BSStreamer::ScrapStreamer &arStreamer) const;
    void LoadFromBuffer(const BGSCharacterTint::Template::Groups *apTemplate, const BSStreamer::ScrapStreamer &arStreamer, unsigned int aNumEntries);
    const BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator> &QEntries() const { return EntriesA; }
protected:
    BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator> EntriesA;
};

class Entry {
public:
    virtual ~Entry() {}
    virtual bool GetIsIdentical(const BGSCharacterTint::Entry &arCompare) const;
    virtual void CopyData(const BGSCharacterTint::Entry &arCopy);
    virtual void SetFromTemplateDefault(const BGSCharacterTint::Template::Entry &arTemplate);
    virtual bool GetMatchesTemplateDefault(const BGSCharacterTint::Template::Entry &arTemplate) const;
    virtual BGSCharacterTint::EntryType GetType() const = 0;
    virtual void LoadFromImpl(const BSStreamer::ScrapStreamer &arStreamer);
    static BGSCharacterTint::Entry *Create(const BGSCharacterTint::Template::Entry &arTemplate);
    static BGSCharacterTint::Entry *Clone(const BGSCharacterTint::Entry &arEntryToClone);
protected:
    Entry(const BGSCharacterTint::Entry &ausIDLink);
public:
    Entry(unsigned short ausIDLink) : pTemplate(0), usIDLink(ausIDLink), cTintingValue(0) {}
    unsigned short QIDLink() const { return usIDLink; }
    BGSCharacterTint::Template::Entry *QTemplate() const { return pTemplate; }
    void SetTemplate(BGSCharacterTint::Template::Entry *apTemplate) { pTemplate = apTemplate; }
    void SetValue(float afValue) { cTintingValue = static_cast<__int64>(afValue * 100.0f); }
    void SetValue(unsigned char afValue);
    float GetValue() const { return static_cast<float>(cTintingValue) * 0.01f; }
    static BGSCharacterTint::Entry *CreateFromHeader(unsigned int auiHeader);
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
protected:
    BGSCharacterTint::Entry &operator=(const BGSCharacterTint::Entry &);
    BGSCharacterTint::Template::Entry *pTemplate;
    const unsigned short usIDLink;
    unsigned char cTintingValue;
};

class MaskEntry : public BGSCharacterTint::Entry {
protected:
    MaskEntry(const BGSCharacterTint::MaskEntry &ausIDLink);
public:
    MaskEntry(unsigned short ausIDLink) : BGSCharacterTint::Entry(ausIDLink) {}
    virtual BGSCharacterTint::EntryType GetType() const;
protected:
    BGSCharacterTint::MaskEntry &operator=(const BGSCharacterTint::MaskEntry &);
};

class PaletteEntry : public BGSCharacterTint::MaskEntry {
protected:
    PaletteEntry(const BGSCharacterTint::PaletteEntry &ausIDLink);
public:
    PaletteEntry(unsigned short ausIDLink) : BGSCharacterTint::MaskEntry(ausIDLink), uiTintingColor(0xFFFFFFFF), usSwatchID(0xFFFF) {}
    virtual bool GetIsIdentical(const BGSCharacterTint::Entry &arCompare) const;
    virtual void CopyData(const BGSCharacterTint::Entry &arCopy);
    virtual BGSCharacterTint::EntryType GetType() const;
    virtual void SetFromTemplateDefault(const BGSCharacterTint::Template::Entry &arTemplate);
    virtual bool GetMatchesTemplateDefault(const BGSCharacterTint::Template::Entry &arTemplate) const;
    void SetSwatchID(unsigned short ausID) { usSwatchID = ausID; }
    unsigned short QSwatchID() const { return usSwatchID; }
    void SetTintingColor(unsigned int auiColor) { uiTintingColor = auiColor; }
    unsigned int QTintingColor() const { return uiTintingColor; }
    virtual void LoadFromImpl(const BSStreamer::ScrapStreamer &arStreamer);
protected:
    BGSCharacterTint::PaletteEntry &operator=(const BGSCharacterTint::PaletteEntry &);
    unsigned int uiTintingColor;
    unsigned short usSwatchID;
};

class TextureSetEntry : public BGSCharacterTint::Entry {
protected:
    TextureSetEntry(const BGSCharacterTint::TextureSetEntry &ausIDLink);
public:
    TextureSetEntry(unsigned short ausIDLink) : BGSCharacterTint::Entry(ausIDLink) {}
    virtual BGSCharacterTint::EntryType GetType() const;
protected:
    BGSCharacterTint::TextureSetEntry &operator=(const BGSCharacterTint::TextureSetEntry &);
};

namespace Template {

class Groups {
public:
    Groups() {}
    ~Groups();
    BGSCharacterTint::Template::Group *AddGroup(const char *apName);
    BGSCharacterTint::Template::Entry *GetEntryByID(unsigned short ausID) const;
    const BGSCharacterTint::Template::Group *GetGroup(unsigned int auiIndex) const { return auiIndex < GroupsA.QSize() ? GroupsA[auiIndex] : 0; }
    BGSCharacterTint::Template::Group *GetGroup(const char *auiIndex) const;
    BGSCharacterTint::Template::Entry *GetFirstEntryForSlot(BGSCharacterTint::EntrySlot aeSlot) const;
    template <class Functor>
    BSContainer::ForEachResult ForEachGroup(const Functor &t) const { return GroupsA.ForEach(t); }
    template <class Functor>
    BSContainer::ForEachResult ForEachEntry(const Functor &t) const {
        return GroupsA.ForEach([&](Group *apGroup) -> BSContainer::ForEachResult { return apGroup->ForEachEntry(t); });
    }
    void Clear();
    unsigned int QSize() const { return GroupsA.QSize(); }
private:
    BSTArray<BGSCharacterTint::Template::Group *, BSTArrayHeapAllocator> GroupsA;
};

class Entry {
public:
    enum Flags {
        Flag_OnOffOnly = 1,
        Flag_IsChargenDetail,
        Flag_TakesSkinTone = 4,
    };
    virtual ~Entry() {}
    virtual float GetDefaultValue() const;
    virtual void InitItem(TESForm *apOwner);
    virtual void CopyData(const BGSCharacterTint::Template::Entry &arCopy);
    virtual void LoadImpl(TESFile *) = 0;
    static BGSCharacterTint::Template::Entry *Create(BGSCharacterTint::EntrySlot aeSlot, unsigned short ausID, TESForm *apOwner);
    unsigned short QID() const { return usUniqueID; }
    const char *QName() const { return Name.QString(); }
    void SetName(const char *apName) { Name.SetString(apName); }
    BGSCharacterTint::EntrySlot QSlot() const { return eSlot; }
    BGSCharacterTint::EntryType GetType() const {
        if (eSlot >= BGSCharacterTint::Slot_Palettes_Start)
            return eSlot >= BGSCharacterTint::Slot_Textures_Start ? BGSCharacterTint::Type_Texture : BGSCharacterTint::Type_Palette;
        return BGSCharacterTint::Type_Mask;
    }
    bool QOnOffOnly() const { return (cFlags & 0x1) > 0; }
    void SetOnOffOnly(bool);
    bool QIsChargenDetail() const { return (cFlags & 0x2) > 0; }
    void SetIsChargenDetail(bool);
    bool QTakesSkinTone() const;
    void SetTakesSkinTone(bool);
    const TESCondition &QChargenConditions() const { return ChargenConditions; }
    void SetSlot(BGSCharacterTint::EntrySlot aeSlot);
    static BGSCharacterTint::Template::Entry *Clone(const BGSCharacterTint::Template::Entry &arEntryToClone, TESForm *apOwner);
    static BGSCharacterTint::Template::Entry *CreateFromHeader(unsigned int);
    void Load(TESFile *apFile);
private:
    Entry(const BGSCharacterTint::Template::Entry &);
protected:
    Entry(BGSCharacterTint::EntrySlot aeSlot, unsigned short ausID) : eSlot(aeSlot), usUniqueID(ausID), cFlags(0) {}
private:
    BGSCharacterTint::Template::Entry &operator=(const BGSCharacterTint::Template::Entry &);
protected:
    BGSLocalizedString Name;
    TESCondition ChargenConditions;
    BGSCharacterTint::EntrySlot eSlot;
    const unsigned short usUniqueID;
    unsigned char cFlags;
};

class Mask : public BGSCharacterTint::Template::Entry {
    Mask(const BGSCharacterTint::Template::Mask &);
public:
    Mask(BGSCharacterTint::EntrySlot aeSlot, unsigned short ausID)
        : Entry(aeSlot, ausID), eBlendOp(static_cast<BGSCharacterTint::BlendOp>(0)) {}
    const char *QMaskTextureName() const { return cMaskTextureName.QString(); }
    void SetMaskTextureName(const char *);
    BGSCharacterTint::BlendOp QBlendOp() const;
    void SetBlendOp(BGSCharacterTint::BlendOp);
    virtual void CopyData(const BGSCharacterTint::Template::Entry &arCopy);
    virtual void LoadImpl(TESFile *apFile);
private:
    BGSCharacterTint::Template::Mask &operator=(const BGSCharacterTint::Template::Mask &);
    BSFixedString cMaskTextureName;
    BGSCharacterTint::BlendOp eBlendOp;
};

class Palette : public BGSCharacterTint::Template::Entry {
public:
    struct ColorValue {
        ColorValue() : pColor(0), fValue(0.0f), eBlendOp(BGSCharacterTint::Op_Default), usSwatchID(0) {}
        void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
        static unsigned int GetSaveSize() { return 14; }
        BGSColorForm *pColor;
        float fValue;
        BGSCharacterTint::BlendOp eBlendOp;
        unsigned short usSwatchID;
    };
private:
    Palette(const BGSCharacterTint::Template::Palette &);
public:
    Palette(BGSCharacterTint::EntrySlot aeSlot, unsigned short ausID) : Entry(aeSlot, ausID) { uiDefaultIndex = 0xFFFFFFFF; }
    virtual float GetDefaultValue() const;
    unsigned int GetDefaultColor() const;
    unsigned short GetDefaultSwatchID() const;
    unsigned short GetSwatchIDForColor(unsigned int auiColor, float aLookupValue) const;
    BGSCharacterTint::BlendOp GetBlendOpForColor(unsigned int aColor, float aLookupValue) const;
    unsigned int GetTintingSwatchIndex(unsigned short usSwatchID) const;
    const char *QMaskTextureName() const { return cMaskTextureName.QString(); }
    void SetMaskTextureName(const char *);
    unsigned int QDefaultIndex() const { return uiDefaultIndex; }
    void SetDefaultIndex(unsigned int);
    void SetBlendOp(unsigned int, BGSCharacterTint::BlendOp);
    void SetValue(unsigned int, float);
    void RemoveNullColorValues();
    const BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator> &QColorValues() const { return ColorValuesA; }
    virtual void InitItem(TESForm *apOwnerForm);
    virtual void CopyData(const BGSCharacterTint::Template::Entry &arCopy);
    virtual void LoadImpl(TESFile *apFile);
private:
    BGSCharacterTint::Template::Palette &operator=(const BGSCharacterTint::Template::Palette &);
    BSFixedString cMaskTextureName;
    unsigned int uiDefaultIndex;
    BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator> ColorValuesA;
};

class TextureSet : public BGSCharacterTint::Template::Entry {
    TextureSet(const BGSCharacterTint::Template::TextureSet &);
public:
    TextureSet(BGSCharacterTint::EntrySlot aeSlot, unsigned short ausID)
        : Entry(aeSlot, ausID), eDiffuseBlendOp(static_cast<BGSCharacterTint::BlendOp>(0)), fDefaultValue(0.0f) {}
    const char *QDiffuseTextureName() const { return cDiffuseTextureName.QString(); }
    void SetDiffuseTextureName(const char *);
    const char *QNormalTextureName() const { return cNormalTextureName.QString(); }
    void SetNormalTextureName(const char *);
    const char *QSmoothSpecTextureName() const { return cSmoothSpecTextureName.QString(); }
    BGSCharacterTint::BlendOp QDiffuseBlendOp() const { return eDiffuseBlendOp; }
    void SetDiffuseBlendOp(BGSCharacterTint::BlendOp);
    void SetSmoothSpecTextureName(const char *);
    void SetDefaultValue(float);
    virtual float GetDefaultValue() const;
    virtual void CopyData(const BGSCharacterTint::Template::Entry &arCopy);
    virtual void LoadImpl(TESFile *apFile);
private:
    BGSCharacterTint::Template::TextureSet &operator=(const BGSCharacterTint::Template::TextureSet &);
    BSFixedString cDiffuseTextureName;
    BSFixedString cNormalTextureName;
    BSFixedString cSmoothSpecTextureName;
    BGSCharacterTint::BlendOp eDiffuseBlendOp;
    float fDefaultValue;
};

class Group {
public:
    Group() : ID(0xFFFFFFFF), ChargenIndex(0) {}
    void SetName(const char *apName) { Name.SetString(apName); }
    const char *QName() const { return Name.QString(); }
    void SetID(unsigned int);
    unsigned int QID() const;
    void SetChargenIndex(unsigned int);
    unsigned int QChargenIndex() const { return ChargenIndex; }
    const BGSLocalizedString &QNameAsLocalizedString() const;
    const BSTArray<BGSCharacterTint::Template::Entry *, BSTArrayHeapAllocator> &QEntriesA() const { return EntriesA; }
    const unsigned int QEntryCount() const { return EntriesA.QSize(); }
    template <class Functor>
    BSContainer::ForEachResult ForEachEntry(const Functor &arFunctor) { return EntriesA.ForEach(arFunctor); }
    BGSCharacterTint::Template::Entry *AddEntry(BGSCharacterTint::EntrySlot aeSlot, unsigned short ausID, TESForm *apOwner, const char *apName);
    void Load(TESFile *apFile, TESForm *apOwner);
private:
    BGSLocalizedString Name;
    unsigned int ID;
    unsigned int ChargenIndex;
    BSTArray<BGSCharacterTint::Template::Entry *, BSTArrayHeapAllocator> EntriesA;
};

}  // namespace Template

}  // namespace BGSCharacterTint
