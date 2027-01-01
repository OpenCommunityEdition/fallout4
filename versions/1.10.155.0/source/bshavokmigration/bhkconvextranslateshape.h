#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkconvexshape.h"
#include "havok/common/base/math/vector/hkvector4f.h"

class NiCloningProcess;
class NiColor;
class NiNode;
class NiObject;
class NiRTTI;
class NiStream;
class bhkSerializable;
class bhkShape;
class hkSerializableCinfo;
class hkVector4f;
class hkpConvexShape;
class hkpConvexTranslateShape;
class hkpShape;
template <class T> class NiTPrimitiveArray;

struct hkConvexTranslateShapeCinfo : public hkConvexShapeCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    hkConvexTranslateShapeCinfo();
    void Scale(float afScale);
    void WriteCInfo(NiStream &arStream) const;
    const hkpConvexShape *m_childShape;
    hkVector4f m_translation;
};

class bhkConvexTranslateShape : public bhkConvexShape {
public:
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    static NiObject *CreateObject();
    virtual const NiRTTI *GetRTTI() const;
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkConvexTranslateShape(const hkConvexTranslateShapeCinfo &);
    bhkConvexTranslateShape();
    virtual ~bhkConvexTranslateShape();
    hkpConvexTranslateShape *Gethk() const;
    hkpConvexTranslateShape *operator*() const;
    hkConvexTranslateShapeCinfo &GetCinfo();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const;
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual bool WriteCInfo(NiStream &arStream);
    virtual bool CanShare(NiCloningProcess &arCloneData) const;
    virtual void BuildDisplayGeometry(NiNode *apNode, const NiColor &arDefColor);
    const hkpConvexShape *GetChildhkShape();
    bhkShape *GetChildShape() const;
    void GetTranslation(hkVector4f &arTrans);
    const hkVector4f &GethkTranslation();
    static bhkConvexTranslateShape *Getbhk(const hkpShape *);
protected:
    void AddbhkShapeRef();
    void RembhkShapeRef();
    void CopyCinfo(hkConvexTranslateShapeCinfo &arInfo);
    virtual void Link(bool abAttach);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
