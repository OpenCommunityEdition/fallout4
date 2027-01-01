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
    BGSDefaultObject(const char *apEditorID, unsigned char aeType, const char *apDescription);
    virtual ~BGSDefaultObject();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual void ClearDataComponent();
    static void ClearAllDefaultObjects() {
        if (pAllObjectsA) {
            for (unsigned int i = 0; i < pAllObjectsA->QSize(); ++i)
                pAllObjectsA->GetAt(i)->pForm = 0;
        }
    }
    static void KillSDM() {
        if (pAllObjectsA) {
            delete pAllObjectsA;
            pAllObjectsA = 0;
        }
    }
    TESForm *QForm() const { return pForm; }
    void SetForm(TESForm *apForm) { pForm = apForm; }
#ifndef BETAVERSION
    virtual bool SetFormEditorID(const char *apEditorID) {
        cFormEditorID = BSFixedString(apEditorID);
        return true;
    }
    virtual const char *GetFormEditorID() const { return cFormEditorID.QString(); }
#endif

    template <class Functor>
    static void ForEachDefaultObject(Functor &arFunc) {
        if (pAllObjectsA)
            pAllObjectsA->ForEach(arFunc);
    }

    template <class T>
    T *QFormT() const { return static_cast<T *>(pForm); }
private:
    static BSTArray<BGSDefaultObject *, BSTArrayHeapAllocator> *pAllObjectsA;
    TESForm *pForm;
    unsigned char eType;
#ifndef BETAVERSION
    BSFixedString cFormEditorID;
#endif
};
