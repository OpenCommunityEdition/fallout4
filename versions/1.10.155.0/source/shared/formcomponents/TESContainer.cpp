#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "shared/extradata/containeritemextra.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesobject.h"

ContainerObject::~ContainerObject() {
    ContainerItemExtra *pItemExtra2 = pItemExtra;
    delete pItemExtra2;
}

void ContainerObject::Copy(ContainerObject *apCopy) {
    AutoMemContext tempMemContext(MC_GAME_FORMS, true, "..\\Shared\\FormComponents\\TESContainer.cpp", 297);
    if (apCopy) {
        pObj = apCopy->pObj;
        i_count = apCopy->i_count;
        if (apCopy->pItemExtra && !apCopy->pItemExtra->IsDefault()) {
            pItemExtra = new ContainerItemExtra;
            pItemExtra->Copy(apCopy->pItemExtra);
        }
    }
}

TESContainer::TESContainer() : pContainerObjectsA(0), uiNumContainerObjects(0) {}

TESContainer::~TESContainer() {
    FreeObjectList();
}

void TESContainer::InitializeDataComponent() {}

void TESContainer::ClearDataComponent() {
    FreeObjectList();
}

ContainerObject *TESContainer::GetFirstContainerObject() {
    if (uiNumContainerObjects != 0)
        return *pContainerObjectsA;
    return 0;
}

void TESContainer::AddToHead(ContainerObject *apObject) {
    ContainerObject **ppnewobjects = new ContainerObject *[uiNumContainerObjects + 1];
    ppnewobjects[0] = apObject;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
        ppnewobjects[i + 1] = pContainerObjectsA[i];
    delete[] pContainerObjectsA;
    ++uiNumContainerObjects;
    pContainerObjectsA = ppnewobjects;
}

void TESContainer::AddDuplicateObject(ContainerObject *pCObj) {
    if (pCObj) {
        AutoMemContext tempMemContext39(MC_GAME_FORMS, false, __FILE__, __LINE__);
        ContainerObject *pnewobj = new ContainerObject;
        pnewobj->Copy(pCObj);
        AddToHead(pnewobj);
    }
}

void TESContainer::CopyComponent(BaseFormComponent *apCopyFC) {
    TESContainer *pCopy = dynamic_cast<TESContainer *>(apCopyFC);
    if (pCopy) {
        FreeObjectList();
        unsigned int uicopy = pCopy->uiNumContainerObjects;
        if (uicopy) {
            // The copy has them in the reverse order.
            ContainerObject **ppnewobjects = new ContainerObject *[uicopy];
            unsigned int j = uicopy - 1;
            for (unsigned int i = 0; i < uicopy; ++i, --j) {
                ContainerObject *pnewObj = new ContainerObject;
                pnewObj->Copy(pCopy->pContainerObjectsA[i]);
                ppnewobjects[j] = pnewObj;
            }
            pContainerObjectsA = ppnewobjects;
            uiNumContainerObjects = uicopy;
        }
    }
}

bool TESContainer::HasObject(TESObject *apObj) const {
    if (apObj) {
        unsigned int i = uiNumContainerObjects;
        unsigned int wanted = apObj->GetFormID();
        bool bresult = false;
        for (unsigned int index = 0; index < i; ++index) {
            if (pContainerObjectsA[index]->pObj->GetFormID() == wanted) {
                bresult = true;
                index = i;
            }
        }
        return bresult;
    }
    return false;
}

bool TESContainer::HasObject(unsigned int aiFormID) const {
    bool bresult = false;
    unsigned int i = 0;
    if (uiNumContainerObjects) {
        do {
            if (pContainerObjectsA[i]->pObj->GetFormID() == aiFormID) {
                bresult = true;
                i = uiNumContainerObjects;
            }
            ++i;
        } while (i < uiNumContainerObjects);
    }
    return bresult;
}

bool TESContainer::IsGold(const TESObject *pObj) {
    return pObj != 0 && pObj->GetFormID() == 15;
}

bool TESContainer::ContainerCanHoldType(ENUM_FORM_ID aType) {
    switch (aType) {
    case SCRL_ID:
    case ARMO_ID:
    case BOOK_ID:
    case INGR_ID:
    case LIGH_ID:
    case MISC_ID:
    case WEAP_ID:
    case AMMO_ID:
    case KEYM_ID:
    case ALCH_ID:
    case NOTE_ID:
    case SLGM_ID:
    case LVLI_ID:
    case COBJ_ID:
        return true;
    default:
        return false;
    }
}

void TESContainer::ReplaceObject(TESObject *apObject, TESObject *apReplace) {
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
        if (pContainerObjectsA[i]->pObj == apObject)
            pContainerObjectsA[i]->pObj = static_cast<TESBoundObject *>(apReplace);
    }
}
