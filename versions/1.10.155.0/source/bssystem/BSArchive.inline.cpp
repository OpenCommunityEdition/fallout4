// The inline functions and templates of headers that the original's compiler wrote out for BSArchive.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <new>
#include "bssystem/bsarchive.h"


// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BSArchiveHeader::ArchiveFlag(); }
#pragma inline_depth()
