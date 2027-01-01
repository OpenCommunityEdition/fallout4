#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "bshavokmigration/bhkphantom.h"

class NiPoint3;
class NiRTTI;
class NiStream;
class NiTransform;
class bhkShape;
class hkTransformf;
class hkVector4f;
class hkpCdBodyPairCollector;
class hkpCdPointCollector;
class hkpShape;
class hkpShapePhantom;
class hkpWorldObject;
struct hkpLinearCastInput;
template <class T> class NiTPrimitiveArray;

struct hkShapePhantomCinfo : public hkPhantomCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    hkShapePhantomCinfo();
    void WriteCInfo(NiStream &arStream) const;
    __declspec(align(16)) bhkTransform m_transform;
};

class bhkShapePhantom : public bhkPhantom {
public:
    virtual const NiRTTI *GetRTTI() const;
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkShapePhantom();
    virtual ~bhkShapePhantom();
    hkpShapePhantom *Gethk() const;
    hkpShapePhantom *operator*() const;
    hkShapePhantomCinfo &GetCinfo();
    static bhkShapePhantom *Getbhk(const hkpWorldObject *);
    void SetShape(hkpShape *);
    void SetShape(bhkShape *);
    void GetTransform(NiTransform &arTrans);
    void GetTransform(hkTransformf &arTrans);
    void SetTransform(const NiTransform &arTrans);
    void SetTransform(const hkTransformf &arTrans);
    void SetPosition(const NiPoint3 &arPos);
    void SetPosition(const hkVector4f &arPos);
    void SetPositionAndLinearCast(const hkVector4f &arPos, const hkpLinearCastInput &arIn, hkpCdPointCollector &arPnts, hkpCdPointCollector *apStart);
    void GetClosestPoints(hkpCdPointCollector &arCollector);
    void GetPenetrations(hkpCdBodyPairCollector &arCollector);
    virtual void LinkObject(NiStream &arStream);
    virtual bool WriteCInfo(NiStream &arStream);
protected:
    void CopyCinfo(hkShapePhantomCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
