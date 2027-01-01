#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsmenudisplayobject.h"

BGSMenuDisplayObject::BGSMenuDisplayObject() : pMenuDispObject(0) {}

BGSMenuDisplayObject::~BGSMenuDisplayObject() {}

void BGSMenuDisplayObject::InitializeDataComponent() {
    pMenuDispObject = 0;
}

void BGSMenuDisplayObject::ClearDataComponent() {}

void BGSMenuDisplayObject::CopyComponent(BaseFormComponent *apCopyFC) {
    BGSMenuDisplayObject *pcopy = dynamic_cast<BGSMenuDisplayObject *>(apCopyFC);
    if (pcopy)
        pMenuDispObject = pcopy->pMenuDispObject;
}
