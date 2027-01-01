#pragma once
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/bgssaveloadstructs.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/formcomponents/tesformdef.h"

class Actor;
class BGSLoadFormData;
class BGSSaveLoadFile;
class TESForm;
class TESObjectREFR;

class BGSLoadFormData {
public:
    enum LOAD_FORM_BUFFER_FLAGS {
        LOAD_FORM_SKIP_FORM = 1,
        LOAD_FORM_FORM_PENDING,
        LOAD_FORM_REVERT_ONLY = 4,
        LOAD_FORM_RECONSTRUCTED_FORM = 8,
        LOAD_FORM_CELL_CHANGED = 16,
        LOAD_FORM_PACKAGE_FROM_EXTRA = 32,
    };
    BGSLoadFormData();
    BGSLoadFormData *CreateDataCopy() const { return new BGSLoadFormData(*this); }
    void LoadHeader(BGSSaveLoadFile *apFile);
    void SkipData(BGSSaveLoadFile *apFile, unsigned int auiAlreadyLoadedAmount);
    unsigned int GetCompressedSize() const { return uiUncompressedSize ? uiDataSize : 0; }
    unsigned int QUncompressedSize() const { return uiUncompressedSize; }
    unsigned int QSize() const { return uiDataSize; }
    unsigned int GetFormID() { return iFormID; }
    void SetForm(TESForm *apForm) { pForm = apForm; }
    void SetFormID(unsigned int auiFormID) { iFormID = auiFormID; }
    TESForm *GetForm();
    TESObjectREFR *GetReference();
    Actor *GetActor();
    ENUM_FORM_ID GetFormType() { return FormInfo.GetFormType(); }
    BGSChangeFlags GetChangeFlags() { return iChangeFlags; }
    void SetChangeFlags(BGSChangeFlags aiChangeFlags) { iChangeFlags = aiChangeFlags; }
    BGSChangeFlags GetOldChangeFlags() { return iOldChangeFlags; }
    void SetOldChangeFlags(BGSChangeFlags aiChangeFlags) { iOldChangeFlags = aiChangeFlags; }
    void SetVersion(unsigned char acVersion) { cVersion = acVersion; }
    unsigned char QVersion() const { return cVersion; }

    void SetSkipForm(bool abValue) {
        if (abValue)
            usFlags |= LOAD_FORM_SKIP_FORM;
        else
            usFlags &= ~LOAD_FORM_SKIP_FORM;
    }

    bool GetSkipForm() { return (usFlags & LOAD_FORM_SKIP_FORM) ? true : false; }

    void SetFormPending(bool abValue) {
        if (abValue)
            usFlags |= LOAD_FORM_FORM_PENDING;
        else
            usFlags &= ~LOAD_FORM_FORM_PENDING;
    }

    bool GetFormPending() { return (usFlags & LOAD_FORM_FORM_PENDING) ? true : false; }

    void SetRevertOnly(bool abValue) {
        if (abValue)
            usFlags |= LOAD_FORM_REVERT_ONLY;
        else
            usFlags &= ~LOAD_FORM_REVERT_ONLY;
    }

    bool GetRevertOnly() { return (usFlags & LOAD_FORM_REVERT_ONLY) ? true : false; }

    void SetReconstructedForm(bool abValue) {
        if (abValue)
            usFlags |= LOAD_FORM_RECONSTRUCTED_FORM;
        else
            usFlags &= ~LOAD_FORM_RECONSTRUCTED_FORM;
    }

    bool GetReconstructedForm() { return (usFlags & LOAD_FORM_RECONSTRUCTED_FORM) ? true : false; }

    void SetCellChanged(bool abValue) {
        if (abValue)
            usFlags |= LOAD_FORM_CELL_CHANGED;
        else
            usFlags &= ~LOAD_FORM_CELL_CHANGED;
    }

    bool GetCellChanged() { return (usFlags & LOAD_FORM_CELL_CHANGED) ? true : false; }

    void SetLoadingPackageFromExtraData(bool abValue) {
        if (abValue)
            usFlags |= LOAD_FORM_PACKAGE_FROM_EXTRA;
        else
            usFlags &= ~LOAD_FORM_PACKAGE_FROM_EXTRA;
    }

    bool GetLoadingPackageFromExtraData() { return (usFlags & LOAD_FORM_PACKAGE_FROM_EXTRA) ? true : false; }
protected:
    unsigned int iFormID;
    unsigned int uiDataSize;
    unsigned int uiUncompressedSize;
    TESForm *pForm;
    BGSChangeFlags iChangeFlags;
    BGSChangeFlags iOldChangeFlags;
    unsigned short usFlags;
    BGSSaveLoadFormInfo FormInfo;
    unsigned char cVersion;
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {
public:
    BGSLoadFormBuffer(const BGSLoadFormData &);
    BGSLoadFormBuffer() {}
    virtual unsigned char GetVersion();

    void SetFormData(const BGSLoadFormData &arData) {
        *static_cast<BGSLoadFormData *>(this) = arData;
        iBufferPosition = 0;
    }

    void LoadDataFromFile(BGSSaveLoadFile *apFile);
};
