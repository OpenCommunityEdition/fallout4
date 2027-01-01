// The inline functions and templates of headers that the original's compiler wrote out for hkpExtendedMeshShapehkpExtendedMeshShapeReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpExtendedMeshShape;

#include <new>
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/shape/convex/hkpconvexshape.h"
#include "havok/source/common/base/types/hkbasetypes.h"



// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkpExtendedMeshShape::Subpart(a0); }
void EmitCall2(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkpExtendedMeshShape::TrianglesSubpart(a0); }
#pragma inline_depth()
