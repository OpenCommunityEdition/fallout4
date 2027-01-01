// The inline functions and templates of headers that the original's compiler wrote out for BSSegmentedTriShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiGeometry;
class __declspec(dllexport) BSSegmentedTriShape;
class __declspec(dllexport) NiTriBasedGeom;
class __declspec(dllexport) NiTriShape;

#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/bssegmentedtrishape.h"
#include "gamebryo/corelibs/nimain/nigeometry.h"
#include "gamebryo/corelibs/nimain/nitribasedgeom.h"
#include "gamebryo/corelibs/nimain/nitrishape.h"

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

template BSTSmartPointer<BSGeometrySegmentSharedData, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<BSGeometrySegmentSharedData, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<BSGeometrySegmentSharedData, BSTSmartPointerIntrusiveRefCount> &);
