#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsmenudisplayobject.h"

BGSMenuDisplayObject::BGSMenuDisplayObject() : pMenuDispObject(0) {}

BGSMenuDisplayObject::~BGSMenuDisplayObject() {}

void BGSMenuDisplayObject::InitializeDataComponent() {
    pMenuDispObject = 0;
}

void BGSMenuDisplayObject::ClearDataComponent() {}

void BGSMenuDisplayObject::CopyComponent(BaseFormComponent *apCopyFC) {
    BGSMenuDisplayObject *pMenuDisplayObject = dynamic_cast<BGSMenuDisplayObject *>(apCopyFC);
    if (pMenuDisplayObject)
        pMenuDispObject = pMenuDisplayObject->pMenuDispObject;
}
