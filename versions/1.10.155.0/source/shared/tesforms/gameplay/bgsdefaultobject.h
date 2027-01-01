#pragma once
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesform.h"

class BGSDefaultObject;
class BSTArrayHeapAllocator;
class TESFile;
template <class T, class U> class BSTArray;

class BGSDefaultObject : public TESForm {
    BGSDefaultObject();
public:
    BGSDefaultObject(const char * apEditorID, unsigned char aeType, const char * apDescription);
    virtual ~BGSDefaultObject();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual void ClearDataComponent();
    static void ClearAllDefaultObjects();
    static void KillSDM();
    TESForm * QForm() const;
    void SetForm(TESForm * apForm);
    virtual bool SetFormEditorID(const char *);
    virtual const char * GetFormEditorID() const;
private:
    static BSTArray<BGSDefaultObject *, BSTArrayHeapAllocator> * pAllObjectsA;
    TESForm * pForm;  // 0x20
    unsigned char eType;  // 0x28
    BSFixedString cFormEditorID;  // 0x30
};
