#pragma once
#include "bscore/bstset.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/types/hkrefptr.h"

class BSRagdollContactListenerModifier;
class bhkPhysicsSystem;
class hknpRagdoll;
template <class T> class NiPointer;
template <class T> struct BSTScatterTableDefaultHashPolicy;

namespace `anonymous-namespace' {

struct ContactListenerData {
    ContactListenerData();
    BSTSet<NiPointer<bhkPhysicsSystem>, BSTScatterTableDefaultHashPolicy> SystemSet;  // 0x0
    hkRefPtr<hknpRagdoll> spRagdoll;  // 0x30
    hkRefPtr<BSRagdollContactListenerModifier> spModifier;  // 0x38
    hkBitField ManifoldProcessedFlagSet;  // 0x40
};

}  // namespace `anonymous-namespace'
