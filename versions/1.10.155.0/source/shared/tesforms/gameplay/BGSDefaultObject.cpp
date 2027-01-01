#include "bscore/memorymanager.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.local.h"
#include "shared/tesforms/objects/tesobjectdef.h"

namespace {

DefaultObjectFormFactory::DefaultObjectFormFactory() {
    IFormFactory::RegisterFormFactory(111, this);
}

DefaultObjectFormFactory::~DefaultObjectFormFactory() {
    IFormFactory::UnregisterFormFactory(111);
}

TESForm *DefaultObjectFormFactory::Create() {
    return new BGSDefaultObject("", 0, "");
}

const char *DefaultObjectFormFactory::GetFormName() const {
    return "DefaultObject";
}

ENUM_FORM_ID DefaultObjectFormFactory::GetFormID() const {
    return DFOB_ID;
}

const char *DefaultObjectFormFactory::GetObjectName() const {
    return "DefaultObject";
}

OBJECT_TYPE DefaultObjectFormFactory::GetObjectType() const {
    return OBJECT_DEFAULTOBJECT;
}

OBJECT_CATEGORY_TYPE DefaultObjectFormFactory::GetObjectCategory() const {
    return CATEGORY_MISC;
}

DefaultObjectFormFactory DOFactory;

}  // namespace

void BGSDefaultObject::ClearDataComponent() {
    pForm = 0;
}
