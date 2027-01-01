#pragma once
#include "bscore/bscoretypes.h"
#include "bsmain/iomanager.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/tesobjectdef.h"

class TESFile;

namespace {

struct ObjectFactoryVisitor : public IFormFactory::IFactoryVisitor {
private:
    ObjectFactoryVisitor(const ObjectFactoryVisitor &);
public:
    ObjectFactoryVisitor(IFormFactory::IFactoryVisitor &);
    virtual BSContainer::ForEachResult VisitFactory(const IFormFactory &);
private:
    ObjectFactoryVisitor &operator=(const ObjectFactoryVisitor &);
public:
    IFormFactory::IFactoryVisitor &rVisitor;
};

struct ObjectTypeFinder : public IFormFactory::IFactoryVisitor {
    ObjectTypeFinder(OBJECT_TYPE);
    virtual BSContainer::ForEachResult VisitFactory(const IFormFactory &);
    OBJECT_TYPE eType;
    IFormFactory *pFactory;
};

}

class BSVMLoadTask : public IOTask {
public:
    BSVMLoadTask(void *apBuffer, unsigned int auiBufferSize, unsigned __int64 akObjHandle, TESFile *apDestFile, bool abReference);
    virtual bool GetDescription(char *apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish();
    virtual void PostProcess();
private:
    void *pBuffer;
    TESFile *pDestFile;
    unsigned __int64 uiBufferSize;
    unsigned __int64 kObjHandle;
};

namespace BGSTypedFormValuePair {

struct OLD_FILE_DATA {
    OLD_FILE_DATA();
    unsigned int uiFormID;
    unsigned short uiValue;
};

struct FILE_DATA {
    FILE_DATA(unsigned int, unsigned int);
    FILE_DATA();
    unsigned int uiFormID;
    unsigned int uiValue;
};

}  // namespace BGSTypedFormValuePair
