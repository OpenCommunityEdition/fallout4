// The inline functions and templates of headers that the original's compiler wrote out for NiSmallObjectAllocator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <new>
#include "gamebryo/corelibs/nisystem/nismallobjectallocator.h"


// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) NiFixedAllocator::Chunk(); }
#pragma inline_depth()
