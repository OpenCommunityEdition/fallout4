// The inline functions and templates of headers that the original's compiler wrote out for hclVolumeConstraintCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclVolumeConstraintInstanceData;

#include "havok/cloth/cloth/constraint/volume/hclvolumeconstraint.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hclVolumeConstraint::ApplyData, hkContainerHeapAllocator>::hkArray();
template hkArray<hclVolumeConstraint::FrameData, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclVolumeConstraint::ApplyData>::hkArrayBase();
template hkArrayBase<hclVolumeConstraint::FrameData>::hkArrayBase();
template hclVolumeConstraint::ApplyData const * hkArrayBase<hclVolumeConstraint::ApplyData>::begin() const;
template int hkArrayBase<hclVolumeConstraint::ApplyData>::getSize() const;
template int hkArrayBase<hclVolumeConstraint::FrameData>::getSize() const;
