#pragma once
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
    unsigned int iObjectID;  // 0x0
    int iCount;  // 0x4
};

class ContainerObject {
public:
    ContainerObject();
    ~ContainerObject();
    void InitItem(TESForm * apOwner);
    bool Compare(ContainerObject * apCompare);
    void Copy(ContainerObject * apCopy);
    int i_count;  // 0x0
    TESBoundObject * pObj;  // 0x8
    ContainerItemExtra * pItemExtra;  // 0x10
};

class TESContainer : public BaseFormComponent {
public:
    TESContainer();
    virtual ~TESContainer();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent * apCopyFC);
    virtual void InitComponent(TESForm * apOwner);
    void FreeObjectList();
    ContainerObject * AddObject(CONTAINER_OBJECT_FILE * apCOFile);
    ContainerObject * AddObject(TESObject * apObj, int aiCount, ContainerItemExtra * apExtra);
    void AddDuplicateObject(ContainerObject * pCObj);
    ContainerObject * GetFirstContainerObject();
    void RemoveContainerObject(ContainerObject * apCObj);
    void ReplaceObject(TESObject * apObject, TESObject * apReplace);
    bool HasObject(unsigned int apObj) const;
    bool HasObject(TESObject * apObj) const;
    bool IsEmpty() const;
    float GetContainerWeight() const;
    int GetObjectCount(const TESObject * apObject) const;
    char Compare(ContainerObject * obj1, ContainerObject * obj2);
    static bool ContainerCanHoldType(ENUM_FORM_ID aType);
    static bool ContainerCanHoldForm(const TESForm * apForm);
    static bool IsGold(const TESObject * pObj);
    void GetFilteredObjects(BSScrapArray<ContainerObject *> & arDestArray) const;
    unsigned int QNumContainerObjects() const;
    ContainerObject ** QContainerObjectsA(unsigned int & ruiCount);
    void AllocateNewContainerArray(unsigned int auiCount);
protected:
    void AddToHead(ContainerObject * apObject);
public:
    static const unsigned int uiComponentType;
protected:
    ContainerObject ** pContainerObjectsA;  // 0x8
    unsigned int uiNumContainerObjects;  // 0x10
};
