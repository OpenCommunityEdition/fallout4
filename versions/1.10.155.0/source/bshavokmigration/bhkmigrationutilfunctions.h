#pragma once
#include "bshavokmigration/bhkmigrationutilfunctions.local.h"

class BSFixedString;
class NiAVObject;
class hkpConstraintInstance;
class hkpRigidBody;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;
namespace bhkMigrationUtilFunctions { template <class T> class RagdollInfoCollector; }

namespace bhkMigrationUtilFunctions {

struct RagdollSkeletonData {
    static const BSFixedString sBonePrefixSC;
};

template <class T>
class RagdollInfoCollector : private RagdollCtlAddPolicy, public bhkMigrationUtilFunctions::RagdollSkeletonData {
    RagdollInfoCollector(const bhkMigrationUtilFunctions::RagdollInfoCollector<T> &);
public:
    RagdollInfoCollector(hkArray<hkpRigidBody *, hkContainerHeapAllocator> &arRigidBodies, hkArray<hkpConstraintInstance *, hkContainerHeapAllocator> &arConstraints);
    bool operator()(NiAVObject *apObject);
private:
    bhkMigrationUtilFunctions::RagdollInfoCollector<T> &operator=(const bhkMigrationUtilFunctions::RagdollInfoCollector<T> &);
    hkArray<hkpConstraintInstance *, hkContainerHeapAllocator> &rConstraints;
    hkArray<hkpRigidBody *, hkContainerHeapAllocator> &rRigidBodies;
};

}  // namespace bhkMigrationUtilFunctions
