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
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    int GetItemIndex(const TESForm *apForm) const;
    bool ContainsItem(const TESForm *apForm) const { return GetItemIndex(apForm) >= 0; }
    const TESForm *GetItemAtIndex(unsigned int auiIndex) const;
    TESForm *GetItemAtIndex(unsigned int auiIndex);
    TESForm *GetItemAtFormListIndex(unsigned int auiIndex);
    bool ContainsOnlyType(ENUM_FORM_ID aeType) const;
    unsigned int QSizeOfArray() const;
    static bool IsInListFilterFunc(TESForm *, __int64);
    void RemoveAllScriptAddedForms();
    void AddScriptAddedForm(TESForm *apAddedForm);
    void RemoveScriptAddedForm(TESForm *apAddedForm);
    unsigned int QScriptAddedTempFormCount() const {
        if (pScriptAddedTempFormA)
            return pScriptAddedTempFormA->QSize();
        return 0;
    }
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
protected:
    BSContainer::ForEachResult SaveGameFormIDByID(const unsigned int &, unsigned int) const;
    TESForm *FindItemAtIndex(unsigned int auiIndex) const;

public:
    template <class Functor>
    void ForEachInList(Functor &arFunc) {
        for (TESForm *pform : ArrayOfForms) {
            if (arFunc(pform) == BSContainer::Stop)
                break;
        }
    }

    template <class Functor>
    void ForEachInList(const Functor &arFunc) {
        for (TESForm *pform : ArrayOfForms) {
            if (arFunc(pform) == BSContainer::Stop)
                break;
        }
    }

    template <class Functor>
    void ForEachInList(const Functor &arFunc) const {
        for (TESForm *pform : ArrayOfForms) {
            if (arFunc(pform) == BSContainer::Stop)
                break;
        }
    }

    // Also the forms that scripts added and that may not be loaded: for these the form can be null.
    template <class Functor>
    void ForEachIDAndItemInList(const Functor &arFunc) const {
        BSContainer::ForEachResult eval = BSContainer::Continue;
        for (unsigned int i = 0; i < ArrayOfForms.QSize() && eval == BSContainer::Continue; ++i) {
            TESForm *pform = ArrayOfForms[i];
            unsigned int uiid = pform ? pform->GetFormID() : 0;
            eval = arFunc(uiid, pform);
        }
        if (pScriptAddedTempFormA && eval == BSContainer::Continue) {
            for (unsigned int i = 0; i < pScriptAddedTempFormA->QSize() && eval == BSContainer::Continue; ++i) {
                unsigned int uiid = pScriptAddedTempFormA->GetAt(i);
                eval = arFunc(uiid, TESForm::GetFormByNumericID(uiid));
            }
        }
    }

    static const unsigned int uiTypeID = FLST_ID;
protected:
    BSTArray<TESForm *, BSTArrayHeapAllocator> ArrayOfForms;
    BSTArray<unsigned int, BSTArrayHeapAllocator> *pScriptAddedTempFormA;
    unsigned int iScriptAddedFormCount;
};
