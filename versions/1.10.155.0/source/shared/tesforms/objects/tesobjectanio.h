#pragma once
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/tesform.h"

class TESFile;

class TESObjectANIO : public TESForm, public BGSModelMaterialSwap {
public:
    TESObjectANIO();
    virtual ~TESObjectANIO();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    const BSFixedString & GetUnloadEventName() const;
    const char * GetUnloadEventNameString() const;
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char * GetFormEditorID() const;
    virtual bool SetFormEditorID(const char *);
private:
    BSFixedString cFormEditorID;  // 0x60
    BSFixedString UnloadEventName;  // 0x68
};
