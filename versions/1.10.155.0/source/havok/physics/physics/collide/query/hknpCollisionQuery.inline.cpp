// The inline functions and templates of headers that the original's compiler wrote out for hknpCollisionQuery.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<const hknpShapeTagCodec * (hknpWorld::*)() const, &hknpWorld::getShapeTagCodec>;
