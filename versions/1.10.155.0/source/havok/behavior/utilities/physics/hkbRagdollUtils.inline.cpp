// The inline functions and templates of headers that the original's compiler wrote out for hkbRagdollUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkSimplePropertyValue;

#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/properties/hksimpleproperty.h"

template hkFixedArray<hkBool>::hkFixedArray();
template hkLocalBuffer<hkBool>::hkLocalBuffer(int, char const *);
template hkPadSpu<hkBool *>::hkPadSpu();
template hkLocalBuffer<hkBool>::~hkLocalBuffer();
template void hkPadSpu<hkBool *>::operator=(hkBool *);
template hkBool & hkFixedArray<hkBool>::operator[](int);
template hkPadSpu<hkBool *>::operator hkBool *() const;
template hkBool * hkPadSpu<hkBool *>::val() const;
