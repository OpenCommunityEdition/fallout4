#pragma once
#include "bsmusic/bsimusictype.h"
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesform.h"

class TESFile;

class BGSMusicType : public TESForm, public BSIMusicType {
    virtual void DoUpdate();
    virtual void DoPrepare();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool abImmediate);
    virtual void DoApplyDuckingAttenuation(unsigned short ausDucking);
    virtual void DoClearDucking();
public:
    BGSMusicType();
    virtual ~BGSMusicType();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
#ifdef BETAVERSION
    virtual const char *GetDebugName() const;
#else
    virtual unsigned int GetFormEditorIDLength() const { return cFormEditorID.QLength(); }
    virtual const char *GetFormEditorID() const;
    virtual bool SetFormEditorID(const char *apEditorID);
#endif
    static const unsigned int uiTypeID = MUSC_ID;
private:
#ifndef BETAVERSION
    BSFixedString cFormEditorID;
#endif
};
