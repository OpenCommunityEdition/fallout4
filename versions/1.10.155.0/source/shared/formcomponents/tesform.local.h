#pragma once
#include "bscore/bscoretypes.h"
#include "bsmain/iomanager.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/tesobjectdef.h"

class TESFile;

namespace `anonymous-namespace' {

struct ObjectFactoryVisitor : public IFormFactory::IFactoryVisitor {
private:
    ObjectFactoryVisitor(const `anonymous-namespace'::ObjectFactoryVisitor &);
public:
    ObjectFactoryVisitor(IFormFactory::IFactoryVisitor &);
    virtual BSContainer::ForEachResult VisitFactory(const IFormFactory &);
private:
    `anonymous-namespace'::ObjectFactoryVisitor & operator=(const `anonymous-namespace'::ObjectFactoryVisitor &);
public:
    IFormFactory::IFactoryVisitor & rVisitor;  // 0x8
};

struct ObjectTypeFinder : public IFormFactory::IFactoryVisitor {
    ObjectTypeFinder(OBJECT_TYPE);
    virtual BSContainer::ForEachResult VisitFactory(const IFormFactory &);
    OBJECT_TYPE eType;  // 0x8
    IFormFactory * pFactory;  // 0x10
};

}  // namespace `anonymous-namespace'

class BSVMLoadTask : public IOTask {
public:
    BSVMLoadTask(void * apBuffer, unsigned int auiBufferSize, unsigned __int64 akObjHandle, TESFile * apDestFile, bool abReference);
    virtual bool GetDescription(char * apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish();
    virtual void PostProcess();
private:
    void * pBuffer;  // 0x40
    TESFile * pDestFile;  // 0x48
    unsigned __int64 uiBufferSize;  // 0x50
    unsigned __int64 kObjHandle;  // 0x58
};

namespace BGSTypedFormValuePair {

struct OLD_FILE_DATA {
    OLD_FILE_DATA();
    unsigned int uiFormID;  // 0x0
    unsigned short uiValue;  // 0x4
};

struct FILE_DATA {
    FILE_DATA(unsigned int, unsigned int);
    FILE_DATA();
    unsigned int uiFormID;  // 0x0
    unsigned int uiValue;  // 0x4
};

}  // namespace BGSTypedFormValuePair
