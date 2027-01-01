#pragma once
#include "shared/formcomponents/baseformcomponent.h"

class BGSPerkRankArray;
class PerkRankVisitor;
class TESFile;
class TESForm;
struct PerkRankData;

class BGSPerkRankArray : public BaseFormComponent {
public:
    BGSPerkRankArray();
    virtual ~BGSPerkRankArray();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent * apCopyFC);
    void Load(TESFile * apFile);
    virtual void InitComponent(TESForm * apOwner);
    void ForEachPerk(PerkRankVisitor & arVisitor);
    static BGSPerkRankArray * GetFormAsPerkRankArray(TESForm * apForm);
protected:
    void ClearPerks(bool abRemoveFormUser);
private:
    void AllocatePerkRankArray(unsigned int auiCount);
public:
    static const unsigned int uiComponentType;
private:
    PerkRankData * pPerksA;  // 0x8
    unsigned int uiPerkCount;  // 0x10
};
