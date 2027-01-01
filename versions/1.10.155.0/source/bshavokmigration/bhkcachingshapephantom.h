#pragma once
#include "bshavokmigration/bhkshapephantom.h"
#include "havok/physics2012/dynamics/phantom/hkpcachingshapephantom.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class hkSerializableCinfo;
class hkTransformf;
class hkpRayHitCollector;
class hkpShape;
class hkpWorldObject;
struct hkContainerHeapAllocator;
struct hkpWorldRayCastInput;
struct hkpWorldRayCastOutput;
template <class T, class U> class hkArray;
template <class T> class NiTPrimitiveArray;

class __declspec(align(16)) hkCachingShapePhantomCinfo : public hkShapePhantomCinfo {
public:
    hkCachingShapePhantomCinfo() {}
};

class bhkCachingShapePhantom : public bhkShapePhantom {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkCachingShapePhantom(const hkCachingShapePhantomCinfo &);
    bhkCachingShapePhantom() { ++iCount; }
    virtual ~bhkCachingShapePhantom();
    hkpCachingShapePhantom *Gethk() const { return static_cast<hkpCachingShapePhantom *>(phkObject); }
    hkpCachingShapePhantom *operator*() const { return Gethk(); }
    hkCachingShapePhantomCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkCachingShapePhantomCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    hkArray<hkpCachingShapePhantom::CollisionDetail, hkContainerHeapAllocator> &GetCollisionDetails();
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const { return 112; }
    static bhkCachingShapePhantom *Getbhk(const hkpWorldObject *);
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};

class hkpCachingShapePhantomRay : public hkpCachingShapePhantom {
public:
    hkpCachingShapePhantomRay(const hkpShape *, const hkTransformf &, unsigned int);
    void castRay(const hkpWorldRayCastInput &arInput, hkpWorldRayCastOutput &arCollector);
    void castRay(const hkpWorldRayCastInput &arInput, hkpRayHitCollector &arCollector);
};
