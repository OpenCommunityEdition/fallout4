#pragma once
#include "bshavokmigration/bhkshape.h"

class NiCloningProcess;
class NiColor;
class NiNode;
class NiRTTI;
class NiStream;
class bhkSerializable;
class bhkShapeCollection;
class hkpBvTreeShape;
class hkpShape;
class hkpShapeCollection;
template <class T> class NiTPrimitiveArray;

struct hkBvTreeShapeCinfo : public hkShapeCinfo {
    hkBvTreeShapeCinfo();
    void WriteCInfo(NiStream &arStream) const;
    const hkpShapeCollection *m_shapeCollection;
};

class bhkBvTreeShape : public bhkShape {
public:
    virtual const NiRTTI *GetRTTI() const;
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    bhkBvTreeShape();
    hkpBvTreeShape *Gethk() const;
    hkpBvTreeShape *operator*() const;
    virtual ~bhkBvTreeShape();
    hkBvTreeShapeCinfo &GetCinfo();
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
