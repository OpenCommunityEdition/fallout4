#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbody.h"

class hknpSolverData;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hknpCharacterRigidBodyListener : public hkReferencedObject {
public:
    virtual unsigned int filterContactPoint(hknpCharacterRigidBody * characterRB, hknpCharacterRigidBody::ContactPointInfo & contactInOut);
    virtual void onPostCollide(hknpCharacterRigidBody * characterRB, hknpSolverData & solverData, hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator> & newContactPoints);
    virtual void onPostSolve(hknpCharacterRigidBody * characterRB);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};
