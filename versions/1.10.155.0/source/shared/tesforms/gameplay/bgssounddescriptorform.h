#pragma once
#include "bsaudio/bsisounddescriptor.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#ifdef BETAVERSION
namespace Json { class Value; }
#endif

class BGSSoundDescriptor;
class TESFile;
template <class T> class BSScrapArray;

class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {
public:
    BGSSoundDescriptorForm();
    virtual ~BGSSoundDescriptorForm();
    virtual void InitItemImpl();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    static void InitSDM();
    static ENUM_FORM_ID GetClassFormType();
    float GetMaxAudibleDistance() const;
    bool GetIsLoop() const;
    bool HasChildForm(const TESForm *apFormToLookFor, unsigned int auiRecursionLimit) const;
#ifndef BETAVERSION
    virtual bool SetFormEditorID(const char *apEditorID);
#endif
protected:
    virtual bool DoAudibilityTest(float afDistance) const;
    virtual bool DoResolve(BSISoundDescriptor::Resolution &arResolution, float afDistance,
                           BSISoundDescriptor::ExtraResolutionData *apData) const;
    virtual bool DoMultiResolve(BSScrapArray<BSISoundDescriptor::Resolution> &arResolutionA,
                                BSISoundDescriptor::ExtraResolutionData *apData) const;
    virtual bool DoGetMultiResolves() const;
public:
    static const unsigned int uiTypeID = SNDR_ID;
protected:
    BGSSoundDescriptor *pImpl;
#ifdef BETAVERSION
public:
    void SetFromJSON(const Json::Value &arRoot);
    void GetJSON(Json::Value &arRoot) const;
#endif
};
