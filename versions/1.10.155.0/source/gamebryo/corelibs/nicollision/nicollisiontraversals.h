#pragma once
#include "bssystem/bstsmartpointer.h"

class NiNode;
class NiPick;
class NiPoint3;

namespace NiCollisionTraversals {

class IFindIntersections : public BSIntrusiveRefCounted {
public:
    virtual ~IFindIntersections();
    virtual bool TestApplies(NiNode *) const = 0;
    virtual bool FindIntersections(const NiPoint3 &, const NiPoint3 &, NiPick &, NiNode *) = 0;
    IFindIntersections();
};

}  // namespace NiCollisionTraversals
