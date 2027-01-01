#pragma once
#include "shared/formcomponents/baseformcomponent.h"

class BGSMenuDisplayObject;
class TESBoundObject;
class TESForm;

class BGSMenuDisplayObject : public BaseFormComponent {
public:
    virtual TESBoundObject *GetMenuDisplayObject() const { return pMenuDispObject; }
    BGSMenuDisplayObject();
    virtual ~BGSMenuDisplayObject();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    virtual void InitComponent(TESForm *apOwner);
    static TESBoundObject *GetMenuDisplayObjectForForm(TESForm *apForm);
    static BGSMenuDisplayObject *GetFormAsMenuDisplayObject(TESForm *apForm);
    static const unsigned int uiComponentType = 'ODMC';
protected:
    TESBoundObject *pMenuDispObject;
};
