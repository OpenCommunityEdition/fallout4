// The inline functions and templates of headers that the original's compiler wrote out for InternalhkcdDynamicTreeStoragesReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkcdDynamicTree { struct __declspec(dllexport) DynamicStorage16; }
namespace hkcdDynamicTree { struct __declspec(dllexport) DynamicStorage32; }
namespace hkcdDynamicTree { struct __declspec(dllexport) DynamicStorageInt16; }
namespace hkcdDynamicTree { struct __declspec(dllexport) DynamicStoragePtr; }

#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreemetrics.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h"

template void * hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::Codec32>::operator new(unsigned __int64, void *);
template void * hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecInt16>::operator new(unsigned __int64, void *);
template void * hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>::operator new(unsigned __int64, void *);
template void * hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong>::operator new(unsigned __int64, void *);
template void * hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::Codec32>::operator new(unsigned __int64, void *);
template void * hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecInt16>::operator new(unsigned __int64, void *);
template void * hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>::operator new(unsigned __int64, void *);
template void * hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUlong>::operator new(unsigned __int64, void *);
template void hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::Codec32>::operator delete(void *, unsigned __int64);
template void hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecInt16>::operator delete(void *, unsigned __int64);
template void hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>::operator delete(void *, unsigned __int64);
template void hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong>::operator delete(void *, unsigned __int64);
template void hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::Codec32>::operator delete(void *, unsigned __int64);
template void hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecInt16>::operator delete(void *, unsigned __int64);
template void hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>::operator delete(void *, unsigned __int64);
template void hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUlong>::operator delete(void *, unsigned __int64);
