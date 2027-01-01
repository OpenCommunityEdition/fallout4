// The inline functions and templates of headers that the original's compiler wrote out for BSNavmeshMath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) AngleSinCos;
class __declspec(dllexport) NiPoint2;
struct __declspec(dllexport) Segment;

#include <new>
#include "bscore/bscoremath.h"
#include "bspathfinding/anglesincos.h"
#include "bspathfinding/bsnavmeshmath.h"
#include "bspathfinding/bsnavmeshprimitives.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"


// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BSNavmeshMath::AxisAlignedBoundingBox(); }
#pragma inline_depth()
