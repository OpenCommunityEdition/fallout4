#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkphantom.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/physics2012/dynamics/phantom/hkpaabbphantom.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class hkAabb;
class hkSerializableCinfo;
class hkpCollidable;
class hkpRayHitCollector;
class hkpWorldObject;
struct hkContainerHeapAllocator;
struct hkpWorldRayCastInput;
struct hkpWorldRayCastOutput;
template <class T, class U> class hkArray;
template <class T> class NiTPrimitiveArray;

struct hkAabbPhantomCinfo : public hkPhantomCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    hkAabbPhantomCinfo() {}
    void WriteCInfo(NiStream &arStream) const;
    hkAabb aabb;
};

class bhkAabbPhantom : public bhkPhantom {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkAabbPhantom(const hkAabbPhantomCinfo &);
    bhkAabbPhantom() { ++iCount; }
    virtual ~bhkAabbPhantom();
    hkpAabbPhantom *Gethk() const { return static_cast<hkpAabbPhantom *>(phkObject); }
    hkpAabbPhantom *operator*() const { return Gethk(); }
    hkAabbPhantomCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkAabbPhantomCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const { return sizeof(hkAabbPhantomCinfo); }
    virtual bool WriteCInfo(NiStream &arStream);
    static bhkAabbPhantom *Getbhk(const hkpWorldObject *);
    void SetAabb(const hkAabb &arB);
    void GetAabb(hkAabb &arB) const;
    void CastRay(const hkpWorldRayCastInput &, hkpWorldRayCastOutput &);
    void CastRay(const hkpWorldRayCastInput &, hkpRayHitCollector &);
    hkArray<hkpCollidable *, hkContainerHeapAllocator> *GetOverlappingCollidables();
protected:
    void CopyCinfo(hkAabbPhantomCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
