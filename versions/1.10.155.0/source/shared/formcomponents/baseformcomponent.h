#pragma once

class BaseFormComponent;
class TESForm;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
    virtual unsigned int GetFormComponentType() const { return 0; }
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent(TESForm *);
    virtual void CopyComponent(BaseFormComponent *);
    virtual void CopyComponent(BaseFormComponent *, TESForm *);
};
