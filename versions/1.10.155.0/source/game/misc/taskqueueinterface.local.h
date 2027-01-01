#pragma once
#include "bshavok/bhkcollisionfilterdefs.h"
#include "bshavok/bhkworld.h"

class bhkNPCollisionObject;

namespace {

template <class T>
struct NiNodeSetHashPolicy {
    static unsigned int Hash(const T &aKey);
};

struct FilterBipedPartOnAdd : public bhkIAddToWorld {
    FilterBipedPartOnAdd(const BIPED_PART);
    virtual bool ShouldAddToWorld(bhkNPCollisionObject *) const;
    BIPED_PART FilteredBipedPart;  // 0x8
};

}  // namespace
