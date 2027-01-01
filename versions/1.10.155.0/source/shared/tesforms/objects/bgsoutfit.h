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
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    static bool CanFormTypeBeInOutfit(ENUM_FORM_ID aeType);
    static const unsigned int uiTypeID;
protected:
    BSTArray<TESForm *, BSTArrayHeapAllocator> OutfitItemA;  // 0x20
};
