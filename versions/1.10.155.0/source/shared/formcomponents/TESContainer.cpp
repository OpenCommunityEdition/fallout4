#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/tesobject.h"

TESContainer::TESContainer() : pContainerObjectsA(0), uiNumContainerObjects(0) {}

TESContainer::~TESContainer() {
    FreeObjectList();
}

void TESContainer::InitializeDataComponent() {}

void TESContainer::ClearDataComponent() {
    FreeObjectList();
}

ContainerObject * TESContainer::GetFirstContainerObject() {
    if (uiNumContainerObjects != 0)
        return *pContainerObjectsA;
    return 0;
}

bool TESContainer::IsGold(const TESObject *pObj) {
    return pObj != 0 && pObj->GetFormID() == 15;
}

void TESContainer::ReplaceObject(TESObject *apObject, TESObject *apReplace) {
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
        if (pContainerObjectsA[i]->pObj == apObject)
            pContainerObjectsA[i]->pObj = static_cast<TESBoundObject *>(apReplace);
    }
}
