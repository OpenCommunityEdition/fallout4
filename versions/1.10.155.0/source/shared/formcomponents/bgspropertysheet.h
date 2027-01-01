#pragma once
#include "bscore/bsttuple.h"
#include "shared/formcomponents/baseformcomponent.h"

class ActorValueInfo;
class BGSPropertySheet;
class BSTArrayHeapAllocator;
class TESFile;
class TESForm;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTTuple;
namespace BGSTypedFormValuePair { union SharedVal; }

class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : pProperties(0) {}
    virtual ~BGSPropertySheet();
    static unsigned int GetComponentType();
    virtual unsigned int GetFormComponentType() const { return 'SRPC'; }
    float GetPropertyValue(const ActorValueInfo &arActorValue) const;
    void SetPropertyValue(const ActorValueInfo &arActorValue, float afValue);
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *apCopyFC, TESForm *apOwner);
    virtual void CopyComponent(BaseFormComponent *) {}
    static void Load(BGSPropertySheet *apSheet, TESFile *apFile);
    virtual void InitComponent(TESForm *apOwner);
    static const unsigned int uiComponentType = 'SRPC';
private:
    BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *pProperties;
};
