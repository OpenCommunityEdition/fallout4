// The inline functions and templates of headers that the original's compiler wrote out for hkbProjectData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbProjectData;

#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/behavior/behavior/project/hkbprojectdata.h"
#include "havok/source/behavior/behavior/project/hkbprojectstringdata.h"
#include "havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkEnum<hkbTransitionEffect::EventMode, signed char>::hkEnum(hkbTransitionEffect::EventMode);
template hkRefPtr<hkbProjectStringData>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbProjectStringData>::hkRefPtr();
template hkRefPtr<hkbProjectStringData>::~hkRefPtr();
template void hkRefPtr<hkbProjectStringData>::operator=(hkbProjectStringData *);
