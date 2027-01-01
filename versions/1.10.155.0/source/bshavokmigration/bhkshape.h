#pragma once
#include "bshavokmigration/bhkrefobject.h"
#include "bshavokmigration/bhkserializable.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/collide/shape/hkpshape.h"

class BSFixedString;
class NiCloningProcess;
class NiColor;
class NiNode;
class NiObject;
class NiRTTI;
class NiStream;
class bhkSerializable;
class bhkShapeCollection;
class hkpCdBody;
class hkpRayHitCollector;
struct hkGeometry;
struct hkMassProperties;
struct hkResult;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;
template <class T> class NiTPrimitiveArray;

struct hkShapeCinfo : public hkSerializableCinfo {
    hkShapeCinfo() : m_userData(0) {}
    void WriteCInfo(NiStream &arStream) const;
    int m_userData;
};

class bhkShape : public bhkRefObject {
public:
    enum DEBUG_DISPLAY_TYPE {
        DDT_MATERIAL,
        DDT_LAYER,
        DDT_STAIRS,
    };
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual hkResult CalcMass(hkMassProperties &arProp);
    virtual bhkShapeCollection *FindShapeCollection() { return 0; }
    virtual bool CanShare(NiCloningProcess &arCloneData) const;
    virtual void BuildDisplayGeometry(NiNode *, const NiColor &) {}
    virtual void DestroyDisplayGeometry() {}
    virtual void BuildDisplayFromhkGeometry(NiNode *apNode, hkGeometry *apGeom, const NiColor &arDefColor, const char *apName);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    bhkShape() : uiMaterialCRC(0) { ++iCount; }
    virtual ~bhkShape();
    hkpShape *Gethk() const { return static_cast<hkpShape *>(phkObject); }
    hkpShape *operator*() const { return Gethk(); }
    hkShapeCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkShapeCinfo &>(CreateCinfo(bc));
    }
    bool CastRay(const hkpShapeRayCastInput &, hkpShapeRayCastOutput &);
    void CastRayWithCollector(const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &);
    static bhkShape *Getbhk(const hkpShape *apShape) { return apShape ? reinterpret_cast<bhkShape *>(apShape->getUserData()) : 0; }
    hkcdShapeType::ShapeTypeEnum GetType() const;
    static void GetMaterialColor(unsigned int aeType, NiColor &arColor);
    static bool GetMaterialName(unsigned int aeType, BSFixedString &arName);
    void SetMaterial(unsigned int auiMaterial) { uiMaterialCRC = auiMaterial; }
    unsigned int QMaterial() const { return uiMaterialCRC; }
    unsigned int GetSubshapeMaterial(unsigned int aiKey);
    static void SetCallbackGetColorByMat(const NiColor &(*)(unsigned int));
    static void SetCallbackGetMaterialName(bool (*)(unsigned int, BSFixedString &));
protected:
    virtual void Link(bool abAttach);
    void CopyCinfo(hkShapeCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
    static DEBUG_DISPLAY_TYPE eDebugDisplayTypeS;
protected:
    static const NiColor &(*pfGetColorByMatCallback)(unsigned int);
    static bool (*pfGetMaterialNameCallback)(unsigned int, BSFixedString &);
    unsigned int uiMaterialCRC;
};
