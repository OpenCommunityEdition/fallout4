#pragma once
#include "bscore/bscoretypes.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesformdef.h"

class ContainerItemExtra;
class ContainerObject;
class TESBoundObject;
class TESForm;
class TESObject;
struct CONTAINER_OBJECT_FILE;
template <class T> class BSScrapArray;

struct CONTAINER_OBJECT_FILE {
    unsigned int iObjectID;
    int iCount;
};

class ContainerObject {
public:
    ContainerObject() : i_count(1), pObj(0), pItemExtra(0) {}
    ~ContainerObject();
    void InitItem(TESForm *apOwner);
    bool Compare(ContainerObject *apCompare);
    void Copy(ContainerObject *apCopy);
    int i_count;
    TESBoundObject *pObj;
    ContainerItemExtra *pItemExtra;
};

class TESContainer : public BaseFormComponent {
public:
    TESContainer();
    virtual ~TESContainer();
    virtual unsigned int GetFormComponentType() const { return 'TNCC'; }
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    virtual void InitComponent(TESForm *apOwner);
    void FreeObjectList();
    ContainerObject *AddObject(CONTAINER_OBJECT_FILE *apCOFile);
    ContainerObject *AddObject(TESObject *apObj, int aiCount, ContainerItemExtra *apExtra);
    void AddDuplicateObject(ContainerObject *pCObj);
    ContainerObject *GetFirstContainerObject();
    void RemoveContainerObject(ContainerObject *apCObj);
    void ReplaceObject(TESObject *apObject, TESObject *apReplace);
    bool HasObject(unsigned int apObj) const;
    bool HasObject(TESObject *apObj) const;
    bool IsEmpty() const { return uiNumContainerObjects == 0; }
    float GetContainerWeight() const;
    int GetObjectCount(const TESObject *apObject) const;
    char Compare(ContainerObject *obj1, ContainerObject *obj2);
    static bool ContainerCanHoldType(ENUM_FORM_ID aType);
    static bool ContainerCanHoldForm(const TESForm *apForm);
    static bool IsGold(const TESObject *pObj);
    void GetFilteredObjects(BSScrapArray<ContainerObject *> &arDestArray) const;
    unsigned int QNumContainerObjects() const { return uiNumContainerObjects; }
    ContainerObject **QContainerObjectsA(unsigned int &ruiCount) {
        ruiCount = uiNumContainerObjects;
        return pContainerObjectsA;
    }
    void AllocateNewContainerArray(unsigned int auiCount) {
        if (!pContainerObjectsA && auiCount) {
            pContainerObjectsA = new ContainerObject *[auiCount];
            memset(pContainerObjectsA, 0, auiCount * sizeof(ContainerObject *));
            uiNumContainerObjects = auiCount;
        }
    }
    // Calls arFunc(object) for what the container has until it returns Stop.
    template <class Functor>
    BSContainer::ForEachResult ForEachContainerObject(Functor &arFunc) {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
            eresult = arFunc(pContainerObjectsA[i]);
            if (eresult != BSContainer::Continue)
                i = uiNumContainerObjects;
        }
        return eresult;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachContainerObject(const Functor &arFunc) {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
            eresult = arFunc(pContainerObjectsA[i]);
            if (eresult != BSContainer::Continue)
                i = uiNumContainerObjects;
        }
        return eresult;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachContainerObject(const Functor &arFunc) const {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
            eresult = arFunc(pContainerObjectsA[i]);
            if (eresult != BSContainer::Continue)
                i = uiNumContainerObjects;
        }
        return eresult;
    }
protected:
    void AddToHead(ContainerObject *apObject);
public:
    static const unsigned int uiComponentType = 'TNCC';
protected:
    ContainerObject **pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};
