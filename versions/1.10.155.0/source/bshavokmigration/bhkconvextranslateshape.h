#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkconvexshape.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics2012/collide/shape/convex/convextranslate/hkpconvextranslateshape.h"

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
class hkpShape;
template <class T> class NiTPrimitiveArray;

struct hkConvexTranslateShapeCinfo : public hkConvexShapeCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    hkConvexTranslateShapeCinfo() : m_childShape(0) { m_translation = hkVector4f::getZero(); }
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
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkConvexTranslateShape(const hkConvexTranslateShapeCinfo &);
    bhkConvexTranslateShape() { ++iCount; }
    virtual ~bhkConvexTranslateShape();
    hkpConvexTranslateShape *Gethk() const { return static_cast<hkpConvexTranslateShape *>(phkObject); }
    hkpConvexTranslateShape *operator*() const { return Gethk(); }
    hkConvexTranslateShapeCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkConvexTranslateShapeCinfo &>(CreateCinfo(bc));
    }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const { return sizeof(hkConvexTranslateShapeCinfo); }
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual bool WriteCInfo(NiStream &arStream);
    virtual bool CanShare(NiCloningProcess &arCloneData) const;
    virtual void BuildDisplayGeometry(NiNode *apNode, const NiColor &arDefColor);
    const hkpConvexShape *GetChildhkShape() {
        hkpConvexTranslateShape *ps = Gethk();
        return ps ? ps->getChildShape() : 0;
    }
    bhkShape *GetChildShape() const {
        hkpConvexTranslateShape *ps = Gethk();
        return bhkShape::Getbhk(ps ? ps->getChildShape() : 0);
    }
    void GetTranslation(hkVector4f &arTrans) {
        hkpConvexTranslateShape *ps = Gethk();
        arTrans = ps ? ps->getTranslation() : hkVector4f::getZero();
    }
    const hkVector4f &GethkTranslation() {
        hkpConvexTranslateShape *ps = Gethk();
        return ps ? ps->getTranslation() : hkVector4f::getZero();
    }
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
