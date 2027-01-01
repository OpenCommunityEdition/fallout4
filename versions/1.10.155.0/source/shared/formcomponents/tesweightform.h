#pragma once
#include "shared/formcomponents/baseformcomponent.h"

class TBO_InstanceData;
class TESForm;

class TESWeightForm : public BaseFormComponent {
public:
    TESWeightForm();
    virtual ~TESWeightForm();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent * apCopyFC);
    static float GetFormWeight(const TESForm * apForm, const TBO_InstanceData * apData);
    float GetFormWeight() const;
    void SetFormWeight(float afWeight);
    static const unsigned int uiComponentType;
private:
    float fWeight;  // 0x8
};
