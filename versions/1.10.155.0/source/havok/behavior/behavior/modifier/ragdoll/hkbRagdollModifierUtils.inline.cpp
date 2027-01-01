// The inline functions and templates of headers that the original's compiler wrote out for hkbRagdollModifierUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/modifier/ragdoll/hkbworldfrommodelmodedata.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"

int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template hkEnum<hkbGeneratorOutput::TrackTypes, signed char>::hkEnum();
template hkFlags<hkbGeneratorOutput::TrackFlags, signed char>::hkFlags();
template hkPointerMap<int, int, hkContainerHeapAllocator>::hkPointerMap(void *, int);
template void hkEnum<hkbGeneratorOutput::TrackTypes, signed char>::operator=(hkbGeneratorOutput::TrackTypes);
template hkBool hkEnum<hkbWorldFromModelModeData::WorldFromModelMode, signed char>::operator!=(hkbWorldFromModelModeData::WorldFromModelMode) const;
template int hkPointerMap<int, int, hkContainerHeapAllocator>::getSizeInBytesFor(int);
template int hkPointerMap<float, int, hkContainerHeapAllocator>::getSizeInBytesFor(int);
