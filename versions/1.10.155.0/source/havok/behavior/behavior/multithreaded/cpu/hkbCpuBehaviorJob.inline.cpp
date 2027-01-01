// The inline functions and templates of headers that the original's compiler wrote out for hkbCpuBehaviorJob.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkbModifier ** hkAllocateStack<hkbModifier *>(int, char const *);
template void hkDeallocateStack<hkbModifier *>(hkbModifier **, int);
template hkLocalArray<hkbModifier *>::hkLocalArray(int);
template hkLocalArray<hkbModifier *>::~hkLocalArray<hkbModifier *>();
template void hkEnum<hkbNodeType, int>::operator=(hkbNodeType);
template hkBool hkEnum<hkbNodeType, int>::operator==(hkbNodeType) const;
template hkBool hkLocalArray<hkbModifier *>::wasReallocated() const;
