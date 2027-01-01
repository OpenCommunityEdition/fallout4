#pragma once
#include "bshavokmigration/bhkshapecollection.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/physics2012/collide/shape/compound/collection/list/hkplistshape.h"

class NiCloningProcess;
class NiColor;
class NiNode;
class NiObject;
class NiRTTI;
class NiStream;
class bhkSerializable;
class bhkShape;
class hkSerializableCinfo;
class hkpShape;
struct hkContainerHeapAllocator;
template <class T> class NiTPrimitiveArray;

class hkListShapeCinfo : public hkShapeCollectionCinfo {
public:
    hkListShapeCinfo() {}
    void WriteCInfo(NiStream &arStream) const;
    hkArray<hkpShape *, hkContainerHeapAllocator> m_childShapes;
    hkArray<unsigned int, hkContainerHeapAllocator> m_childShapeFilterInfo;
};

class bhkListShape : public bhkShapeCollection {
public:
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    static NiObject *CreateObject();
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkListShape(const hkListShapeCinfo &);
    bhkListShape() : bContainsChildWithContainer(false) { ++iCount; }
    virtual ~bhkListShape();
    hkpListShape *Gethk() const { return static_cast<hkpListShape *>(phkObject); }
    hkpListShape *operator*() const { return Gethk(); }
    hkListShapeCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkListShapeCinfo &>(CreateCinfo(bc));
    }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    bool QChildContainer() const;
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const { return sizeof(hkListShapeCinfo); }
    virtual int LoadCInfo(NiStream &arStream);
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual bool WriteCInfo(NiStream &arStream);
    virtual bool CanShare(NiCloningProcess &arCloneData) const;
    virtual void BuildDisplayGeometry(NiNode *apNode, const NiColor &arDefColor);
    virtual unsigned int QSubMaterial(unsigned int aiKey) const;
    int GetNumChildShapes(bool abIncludeDisabled) const;
    hkpShape *GetChildhkShape(int aiAt) const;
    bhkShape *GetChildShape(int aiAt) const;
    unsigned int GetFirstKey() const;
    unsigned int GetNextKey(unsigned int aiOldKey) const;
    unsigned int GetCollisionFilterInfo(unsigned int aiKey) const;
    void SetCollisionFilterInfo(unsigned int, unsigned int);
    static bhkListShape *Getbhk(const hkpShape *);
protected:
    void AddbhkShapeRef();
    void RembhkShapeRef();
    void CopyCinfo(hkListShapeCinfo &arInfo);
    virtual void Link(bool abAttach);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
protected:
    bool bContainsChildWithContainer;
};
