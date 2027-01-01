#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/collide/util/shapeshrinker/hkpshapeshrinker.h"

class NiAVObject;
class bhkRigidBody;
class bhkShape;
class hkpConstraintInstance;
class hkpRigidBody;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

namespace {

struct ShapeShrinkInfo {
    ShapeShrinkInfo(const ShapeShrinkInfo &);
    ShapeShrinkInfo();
    ShapeShrinkInfo(bhkShape *, hkpShape *, hkpShapeShrinker::ShapePair);
    ~ShapeShrinkInfo();
    const ShapeShrinkInfo &operator=(const ShapeShrinkInfo &);
    NiPointer<bhkShape> spShapeWrapper;
    hkRefPtr<hkpShape> spReplacementShape;
    hkpShapeShrinker::ShapePair Pair;
};

struct AVLevel {
    NiAVObject *pObj;
    unsigned int uiLevel;
};

class RagdollCtlAddPolicy {
public:
    void AddRagdollData(bhkRigidBody *, hkArray<hkpRigidBody *, hkContainerHeapAllocator> &, hkArray<hkpConstraintInstance *, hkContainerHeapAllocator> &);
};

}  // namespace `anonymous-namespace'
