// The inline functions and templates of headers that the original's compiler wrote out for InternalhkcdDynamicTreeCodecsReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkcdDynamicTree { struct __declspec(dllexport) Codec32; }
namespace hkcdDynamicTree { struct __declspec(dllexport) CodecRawUint; }
namespace hkcdDynamicTree { struct __declspec(dllexport) CodecRawUlong; }
namespace hkcdDynamicTree { struct __declspec(dllexport) Codec18; }
namespace hkcdDynamicTree { struct __declspec(dllexport) CodecInt16; }

#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h"

template hkcdDynamicTree::CodecRaw<unsigned int>::CodecRaw(hkFinishLoadedObjectFlag);
template hkcdDynamicTree::CodecRaw<unsigned __int64>::CodecRaw(hkFinishLoadedObjectFlag);
template void * hkcdDynamicTree::CodecRaw<unsigned int>::operator new(unsigned __int64, void *);
template void * hkcdDynamicTree::CodecRaw<unsigned __int64>::operator new(unsigned __int64, void *);
