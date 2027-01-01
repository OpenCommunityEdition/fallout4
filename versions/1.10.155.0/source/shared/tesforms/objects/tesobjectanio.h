#pragma once
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/tesform.h"

class TESFile;

class TESObjectANIO : public TESForm, public BGSModelMaterialSwap {
public:
    TESObjectANIO();
    virtual ~TESObjectANIO();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    const BSFixedString &GetUnloadEventName() const { return UnloadEventName; }
    const char *GetUnloadEventNameString() const;
#ifndef BETAVERSION
    virtual unsigned int GetFormEditorIDLength() const { return cFormEditorID.QLength(); }
    virtual const char *GetFormEditorID() const {
        if (cFormEditorID.QString())
            return cFormEditorID.QString();
        return "";
    }
    virtual bool SetFormEditorID(const char *apEditorID);
#endif
private:
#ifndef BETAVERSION
    BSFixedString cFormEditorID;
#endif
    BSFixedString UnloadEventName;
};
