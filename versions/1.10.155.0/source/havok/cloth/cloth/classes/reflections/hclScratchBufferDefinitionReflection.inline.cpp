// The inline functions and templates of headers that the original's compiler wrote out for hclScratchBufferDefinitionReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclScratchBufferDefinition;
#ifdef BETAVERSION
class __declspec(dllexport) hclBufferDefinition;
struct __declspec(dllexport) hclBufferLayout;
#endif

#include "havok/source/cloth/cloth/buffer/scratchbuffer/hclscratchbufferdefinition.h"
#ifdef BETAVERSION
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"
#include "havok/source/cloth/cloth/buffer/hclbufferlayout.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#endif

#ifdef BETAVERSION
template hkEnum<hclBufferLayout::SlotFlags, unsigned char>::hkEnum<hclBufferLayout::SlotFlags, unsigned char>();
template hkEnum<hclBufferLayout::TriangleFormat, unsigned char>::hkEnum<hclBufferLayout::TriangleFormat, unsigned char>();
#endif
