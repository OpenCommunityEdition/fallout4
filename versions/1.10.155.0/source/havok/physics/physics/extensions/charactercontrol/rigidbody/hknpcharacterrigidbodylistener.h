#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbody.h"

class hknpSolverData;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hknpCharacterRigidBodyListener : public hkReferencedObject {
public:
    virtual unsigned int filterContactPoint(hknpCharacterRigidBody *characterRB, hknpCharacterRigidBody::ContactPointInfo &contactInOut) {
        return 1;
    }
    virtual void onPostCollide(hknpCharacterRigidBody *characterRB, hknpSolverData &solverData, hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator> &newContactPoints) {
    }
    virtual void onPostSolve(hknpCharacterRigidBody *characterRB) {}
    HK_DECLARE_CLASS_ALLOCATOR(hknpCharacterRigidBodyListener);
};
