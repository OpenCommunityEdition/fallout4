#pragma once
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesobjectdef.h"

class TESForm;

namespace `anonymous-namespace' {

class DefaultObjectFormFactory : public IFormFactory {
public:
    DefaultObjectFormFactory();
    virtual ~DefaultObjectFormFactory();
    virtual TESForm * Create();
    virtual const char * GetFormName() const;
    virtual ENUM_FORM_ID GetFormID() const;
    virtual const char * GetObjectName() const;
    virtual OBJECT_TYPE GetObjectType() const;
    virtual OBJECT_CATEGORY_TYPE GetObjectCategory() const;
};

}  // namespace `anonymous-namespace'
