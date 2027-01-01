#pragma once
#include "bshavok/bhkcollisionfilterdefs.h"
#include "bshavok/bhkworld.h"

class bhkNPCollisionObject;

namespace `anonymous-namespace' {

template <class T>
struct NiNodeSetHashPolicy {
    // TODO Hash: DEPENDENT Hash(const T &)
};

struct FilterBipedPartOnAdd : public bhkIAddToWorld {
    FilterBipedPartOnAdd(const BIPED_PART);
    virtual bool ShouldAddToWorld(bhkNPCollisionObject *) const;
    BIPED_PART FilteredBipedPart;  // 0x8
};

}  // namespace `anonymous-namespace'
