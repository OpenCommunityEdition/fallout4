#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
class TESFile;

class BGSListForm : public TESForm {
public:
    BGSListForm();
    virtual ~BGSListForm();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    int GetItemIndex(const TESForm * apForm) const;
    bool ContainsItem(const TESForm * apForm) const;
    const TESForm * GetItemAtIndex(unsigned int auiIndex) const;
    TESForm * GetItemAtIndex(unsigned int auiIndex);
    TESForm * GetItemAtFormListIndex(unsigned int auiIndex);
    bool ContainsOnlyType(ENUM_FORM_ID aeType) const;
    unsigned int QSizeOfArray() const;
    static bool IsInListFilterFunc(TESForm *, __int64);
    void RemoveAllScriptAddedForms();
    void AddScriptAddedForm(TESForm * apAddedForm);
    void RemoveScriptAddedForm(TESForm * apAddedForm);
    unsigned int QScriptAddedTempFormCount() const;
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    BSContainer::ForEachResult SaveGameFormIDByID(const unsigned int &, unsigned int) const;
    TESForm * FindItemAtIndex(unsigned int auiIndex) const;
public:
    static const unsigned int uiTypeID;
protected:
    BSTArray<TESForm *, BSTArrayHeapAllocator> ArrayOfForms;  // 0x20
    BSTArray<unsigned int, BSTArrayHeapAllocator> * pScriptAddedTempFormA;  // 0x38
    unsigned int iScriptAddedFormCount;  // 0x40
};
