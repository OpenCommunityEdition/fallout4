#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/baseformcomponent.h"

class BGSAttackDataMap;
class TESFile;
class TESForm;

class BGSAttackDataForm : public BaseFormComponent {
public:
    BGSAttackDataForm();
    virtual ~BGSAttackDataForm();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    void Load(TESForm *apOwner, TESFile *apFile);
    virtual void InitComponent(TESForm *apOwner);
    void AllocateData();
    const NiPointer<BGSAttackDataMap> &QAttackDataMap() const { return spAttackDataMap; }
    void SetAttackDataMap(BGSAttackDataMap *apAttackDataMap);
    static const unsigned int uiComponentType = 'FDAC';
protected:
    NiPointer<BGSAttackDataMap> spAttackDataMap;
};
