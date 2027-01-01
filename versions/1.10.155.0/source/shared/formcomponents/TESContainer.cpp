#include <stdlib.h>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "shared/extradata/containeritemextra.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesweightform.h"
#include "shared/tesforms/objects/tesobject.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\FormComponents\\TESContainer.cpp"

ContainerObject::~ContainerObject() {
    ContainerItemExtra *pItemExtra2 = pItemExtra;
    delete pItemExtra2;
}

bool ContainerObject::Compare(ContainerObject *apCompare) {
    if (!apCompare)
        return true;
    if (i_count != apCompare->i_count)
        return true;
    if (pObj != apCompare->pObj)
        return true;
    ContainerItemExtra *pContainerItemExtra = pItemExtra;
    if (pContainerItemExtra) {
        if (!pContainerItemExtra->IsDefault()) {
            if (!apCompare->pItemExtra)
                return true;
        }
    }
    if (!pItemExtra) {
        ContainerItemExtra *pOtherContainerItemExtra = apCompare->pItemExtra;
        if (pOtherContainerItemExtra) {
            if (!pOtherContainerItemExtra->IsDefault())
                return true;
        }
    }
    ContainerItemExtra *pNewContainerItemExtra = pItemExtra;
    if (pNewContainerItemExtra) {
        ContainerItemExtra *pNextContainerItemExtra = apCompare->pItemExtra;
        if (pNextContainerItemExtra) {
            if (pNewContainerItemExtra->Compare(pNextContainerItemExtra))
                return true;
        }
    }
    return false;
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

void TESContainer::FreeObjectList() {
    ContainerObject *pContainerObject;
    ContainerItemExtra *pContainerItemExtra;
    AutoMemContext tempMemContext(MC_GAME_FORMS, true, BS_FILE, 805);
    for (unsigned int i = 0; i < uiNumContainerObjects; i += 1) {
        pContainerObject = pContainerObjectsA[i];
        if (pContainerObject) {
            pContainerItemExtra = pContainerObject->pItemExtra;
            delete pContainerItemExtra;
            MemoryManager::Instance().Deallocate(pContainerObject);
        }
    }
    pContainerObject = reinterpret_cast<ContainerObject *>(pContainerObjectsA);
    MemoryManager::Instance().Deallocate(pContainerObject);
    pContainerObjectsA = 0;
    uiNumContainerObjects = 0;
}

void TESContainer::RemoveContainerObject(ContainerObject *apCObj) {
    AutoMemContext tempMemContext(MC_GAME_FORMS, true, BS_FILE, 819);
    if (apCObj) {
        for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
            if (pContainerObjectsA[i] == apCObj) {
                for (; i < uiNumContainerObjects - 1; ++i)
                    pContainerObjectsA[i] = pContainerObjectsA[i + 1];
                unsigned int j = uiNumContainerObjects;
                uiNumContainerObjects = j - 1;
                i = j;
            }
        }
        ContainerItemExtra *extra = apCObj->pItemExtra;
        delete extra;
        MemoryManager::Instance().Deallocate(apCObj);
    }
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

void TESContainer::InitComponent(TESForm *apOwner) {
    AutoMemContext tempMemContext(MC_GAME_FORMS, false, __FILE__, __LINE__);
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
        ContainerObject *pobj = pContainerObjectsA[i];
        if (pobj) {
            pobj->InitItem(apOwner);
            if (pobj->pObj)
                continue;
        }
        unsigned int j = i;
        if (i < uiNumContainerObjects - 1) {
            do {
                unsigned int next = j + 1;
                pContainerObjectsA[j] = pContainerObjectsA[next];
                j = next;
            } while (j < uiNumContainerObjects - 1);
        }
        --uiNumContainerObjects;
        --i;
        if (pobj) {
            ContainerItemExtra *extra = pobj->pItemExtra;
            delete extra;
            MemoryManager::Instance().Deallocate(pobj);
        }
    }
    if (!uiNumContainerObjects) {
        ContainerObject **objects = pContainerObjectsA;
        delete[] objects;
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

float TESContainer::GetContainerWeight() const {
    float weight = 0.0f;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
        ContainerObject *pobj = pContainerObjectsA[i];
        if (!pobj->pObj->GetDelete())
            weight += TESWeightForm::GetFormWeight(pobj->pObj, 0) * abs(pobj->i_count);
    }
    return weight;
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

void TESContainer::GetFilteredObjects(BSScrapArray<ContainerObject *> &arDestArray) const {
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
        for (unsigned int j = 0; i < arDestArray.QSize(); ++j) {
            if (pContainerObjectsA[i]->pObj == (&arDestArray.GetFirst())[j]->pObj)
                j = arDestArray.QSize();
        }
        arDestArray.Add(pContainerObjectsA[i]);
    }
}
