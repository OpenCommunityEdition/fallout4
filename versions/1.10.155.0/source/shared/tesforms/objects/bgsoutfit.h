#pragma once
#include "bscore/bstarray.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"

class BSTArrayHeapAllocator;
class TESFile;

class BGSOutfit : public TESForm {
public:
    BGSOutfit();
    virtual ~BGSOutfit();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    static bool CanFormTypeBeInOutfit(ENUM_FORM_ID aeType);

    template <class Functor>
    void ForEachItem(Functor &aFunc) { OutfitItemA.ForEach(aFunc); }

    static const unsigned int uiTypeID = OTFT_ID;
protected:
    BSTArray<TESForm *, BSTArrayHeapAllocator> OutfitItemA;
};
