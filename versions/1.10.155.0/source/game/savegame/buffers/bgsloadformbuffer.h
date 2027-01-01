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
    BGSLoadFormData * CreateDataCopy() const;
    void LoadHeader(BGSSaveLoadFile * apFile);
    void SkipData(BGSSaveLoadFile * apFile, unsigned int auiAlreadyLoadedAmount);
    unsigned int GetCompressedSize() const;
    unsigned int QUncompressedSize() const;
    unsigned int QSize() const;
    unsigned int GetFormID();
    void SetForm(TESForm * apForm);
    void SetFormID(unsigned int auiFormID);
    TESForm * GetForm();
    TESObjectREFR * GetReference();
    Actor * GetActor();
    ENUM_FORM_ID GetFormType();
    BGSChangeFlags GetChangeFlags();
    void SetChangeFlags(BGSChangeFlags aiChangeFlags);
    BGSChangeFlags GetOldChangeFlags();
    void SetOldChangeFlags(BGSChangeFlags aiChangeFlags);
    void SetVersion(unsigned char acVersion);
    unsigned char QVersion() const;
    void SetSkipForm(bool abValue);
    bool GetSkipForm();
    void SetFormPending(bool abValue);
    bool GetFormPending();
    void SetRevertOnly(bool abValue);
    bool GetRevertOnly();
    void SetReconstructedForm(bool abValue);
    bool GetReconstructedForm();
    void SetCellChanged(bool abValue);
    bool GetCellChanged();
    void SetLoadingPackageFromExtraData(bool abValue);
    bool GetLoadingPackageFromExtraData();
protected:
    unsigned int iFormID;  // 0x0
    unsigned int uiDataSize;  // 0x4
    unsigned int uiUncompressedSize;  // 0x8
    TESForm * pForm;  // 0x10
    BGSChangeFlags iChangeFlags;  // 0x18
    BGSChangeFlags iOldChangeFlags;  // 0x1c
    unsigned short usFlags;  // 0x20
    BGSSaveLoadFormInfo FormInfo;  // 0x22
    unsigned char cVersion;  // 0x23
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {
public:
    BGSLoadFormBuffer(const BGSLoadFormData &);
    BGSLoadFormBuffer();
    virtual unsigned char GetVersion();
    void SetFormData(const BGSLoadFormData & arData);
    void LoadDataFromFile(BGSSaveLoadFile * apFile);
};
