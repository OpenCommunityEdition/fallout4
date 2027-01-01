#pragma once
#include "sdk/directx/include/xapobase.h"

class BSFixedString;
class BSIAudioEffectParameters;
struct XAPO_REGISTRATION_PROPERTIES;

class BSCXAPOWrapper : public CXAPOBase {
public:
    virtual unsigned int GetKey() const = 0;
    virtual const BSFixedString & GetName() const = 0;
    virtual void ResetState() = 0;
protected:
    virtual void DoApplyParams(const BSIAudioEffectParameters &) = 0;
public:
    BSCXAPOWrapper(const XAPO_REGISTRATION_PROPERTIES * apRegProps) : CXAPOBase(apRegProps) {}
    virtual ~BSCXAPOWrapper() {}
    unsigned int QRefCount() const { return m_lReferenceCount; }
    void ApplyParams(const BSIAudioEffectParameters & arParams);
};
