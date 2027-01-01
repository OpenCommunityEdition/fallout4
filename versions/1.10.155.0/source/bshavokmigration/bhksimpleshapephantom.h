#pragma once
#include "bshavokmigration/bhkshapephantom.h"
#include "havok/physics2012/dynamics/phantom/hkpsimpleshapephantom.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class hkSerializableCinfo;
class hkpFixedBufferCdPointCollector;
class hkpWorldObject;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;
template <class T> class NiTPrimitiveArray;

struct __declspec(align(16)) hkSimpleShapePhantomCinfo : public hkShapePhantomCinfo {
    hkSimpleShapePhantomCinfo() {}
};

class bhkSimpleShapePhantom : public bhkShapePhantom {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkSimpleShapePhantom(const hkSimpleShapePhantomCinfo &);
    bhkSimpleShapePhantom() { ++iCount; }
    virtual ~bhkSimpleShapePhantom();
    hkpSimpleShapePhantom *Gethk() const { return static_cast<hkpSimpleShapePhantom *>(phkObject); }
    hkpSimpleShapePhantom *operator*() const { return static_cast<hkpSimpleShapePhantom *>(phkObject); }
    hkSimpleShapePhantomCinfo &GetCinfo() {
        bool bResult;
        return static_cast<hkSimpleShapePhantomCinfo &>(CreateCinfo(bResult));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    hkArray<hkpSimpleShapePhantom::CollisionDetail, hkContainerHeapAllocator> &GetCollisionDetails();
    void GetFixedClosestPoints(hkpFixedBufferCdPointCollector &arCollector);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const { return 112; }
    virtual int LoadCInfo(NiStream &arStream);
    virtual void LoadBinary(NiStream &arStream);
    static bhkSimpleShapePhantom *Getbhk(const hkpWorldObject *);
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
