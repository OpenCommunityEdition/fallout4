#pragma once
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesobjectdef.h"

class Actor;
class TESForm;
class TESObject;

class PackageCreator : public IFormFactory {
public:
    PackageCreator();
    virtual ~PackageCreator();
    virtual TESForm * Create();
    virtual const char * GetFormName() const;
    virtual ENUM_FORM_ID GetFormID() const;
    virtual OBJECT_TYPE GetObjectType() const;
    virtual OBJECT_CATEGORY_TYPE GetObjectCategory() const;
    virtual const char * GetObjectName() const;
};

struct TESEvaluateEscortContext {
    TESObject * pObject;  // 0x0
    Actor * pRequester;  // 0x8
    bool bSkipExistingFollowers;  // 0x10
};

enum PACKAGE_SAVE_FLAGS {
    PACKAGE_SAVE_FLAG_LOCATION = 1,
    PACKAGE_SAVE_FLAG_TARGET,
    PACKAGE_SAVE_FLAG_DATA = 4,
};
