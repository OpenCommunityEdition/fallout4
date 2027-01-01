#pragma once
#include "bshavokmigration/bhkshape.h"
#include "havok/physics2012/collide/shape/compound/tree/hkpbvtreeshape.h"

class NiCloningProcess;
class NiColor;
class NiNode;
class NiRTTI;
class NiStream;
class bhkSerializable;
class bhkShapeCollection;
class hkpShape;
class hkpShapeCollection;
template <class T> class NiTPrimitiveArray;

struct hkBvTreeShapeCinfo : public hkShapeCinfo {
    hkBvTreeShapeCinfo() : m_shapeCollection(0) {}
    void WriteCInfo(NiStream &arStream) const;
    const hkpShapeCollection *m_shapeCollection;
};

class bhkBvTreeShape : public bhkShape {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    bhkBvTreeShape() { ++iCount; }
    hkpBvTreeShape *Gethk() const { return static_cast<hkpBvTreeShape *>(phkObject); }
    hkpBvTreeShape *operator*() const { return Gethk(); }
    virtual ~bhkBvTreeShape();
    hkBvTreeShapeCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkBvTreeShapeCinfo &>(CreateCinfo(bc));
    }
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual bool WriteCInfo(NiStream &arStream);
    virtual void BuildDisplayGeometry(NiNode *apNode, const NiColor &arDefColor);
    virtual void DestroyDisplayGeometry();
    virtual bool CanShare(NiCloningProcess &arCloneData) const;
    const hkpShapeCollection *GethkShapeCollection() const;
    void SethkpShapeCollection(hkpShapeCollection *apCollection);
    bhkShapeCollection *ReplaceShapeCollection(bhkShapeCollection *apCollection);
    virtual bhkShapeCollection *FindShapeCollection();
    bhkShapeCollection *GetShapeCollection() const;
    static bhkBvTreeShape *Getbhk(const hkpShape *);
protected:
    void AddbhkShapeRef();
    void RembhkShapeRef();
    void CopyCinfo(hkBvTreeShapeCinfo &arInfo);
    virtual void Link(bool abAttach);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
