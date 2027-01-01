#pragma once
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/tesforms/character/bgskeyword.h"

class BGSKeyword;
class TESFile;
class TESForm;
template <class T> class BSScrapArray;
namespace BSStreamer { class ScrapStreamer; }

class BGSAttachParentArray : public BaseFormComponent, public BGSTypedKeywordValueArray<2> {
public:
    BGSAttachParentArray();
    virtual ~BGSAttachParentArray();
    virtual unsigned int GetFormComponentType() const { return 'APPA'; }
    virtual void InitializeDataComponent() {}
    virtual void ClearDataComponent();
    unsigned int GetParentGroupNumber(BGSKeyword *apParent) const;
    void SetParentGroupNumber(BGSKeyword *apParent, unsigned int auiGroupID);
    bool GetParentGroup(BGSKeyword *apParent, BSScrapArray<BGSKeyword *> &arOutArray) const;
    void ClearAllParentGroups();
    void Load(BSStreamer::ScrapStreamer &apFile, TESForm *apOwner);
    void Load(TESFile *apFile, TESForm *apOwner);
    virtual void CopyComponent(BaseFormComponent *apCopyFC, TESForm *apOwner);
    virtual void CopyComponent(BaseFormComponent *) {}
    static const unsigned int uiComponentType = 'APPA';
};
