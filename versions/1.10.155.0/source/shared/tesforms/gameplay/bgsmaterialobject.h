#pragma once
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmaterialobject.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"

class BSTArrayHeapAllocator;
class TESFile;

class BGSMaterialObject : public TESForm, public TESModel, public BSMaterialObject {
public:
    struct FILE_DATA {
        FILE_DATA() : pBuffer(0), uiBufferSize(0) {}
        ~FILE_DATA() { delete[] pBuffer; }
        char *pBuffer;
        unsigned int uiBufferSize;
    };
    struct PropertyFreeFunc {
        BSContainer::ForEachResult operator()(TESForm *apForm) {
            if (apForm && apForm->GetFormType() == MATO_ID)
                static_cast<BGSMaterialObject *>(apForm)->PropertyA.Clear(true);
            return BSContainer::Continue;
        }
    };
    BGSMaterialObject();
    virtual ~BGSMaterialObject();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    void UpdatePropertiesFromModel();
    virtual void EnsureLoaded();
    void LoadPropertiesFromFileData();
    static void ReleaseAllProperties();
private:
    BSTArray<BGSMaterialObject::FILE_DATA, BSTArrayHeapAllocator> FileDataA;
};
