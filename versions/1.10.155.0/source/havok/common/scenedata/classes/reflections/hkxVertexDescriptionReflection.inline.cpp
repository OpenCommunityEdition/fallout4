// The inline functions and templates of headers that the original's compiler wrote out for hkxVertexDescriptionReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkxVertexDescription;

#include <new>
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/scenedata/mesh/hkxvertexdescription.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/scenedata/mesh/hkxvertexdescription.h"

template hkEnum<hkxVertexDescription::DataType, unsigned short>::hkEnum();
template hkEnum<hkxVertexDescription::DataUsage, unsigned short>::hkEnum();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkxVertexDescription::ElementDecl(a0); }
#pragma inline_depth()
