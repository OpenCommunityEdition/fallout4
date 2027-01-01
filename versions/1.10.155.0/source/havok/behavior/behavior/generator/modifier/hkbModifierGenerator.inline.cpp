// The inline functions and templates of headers that the original's compiler wrote out for hkbModifierGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbModifierGenerator;

#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/behavior/behavior/generator/modifier/hkbmodifiergenerator.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkRefPtr<hkbModifier>::hkRefPtr(hkRefPtr<hkbModifier> const &);
template hkRefPtr<hkbModifier>::hkRefPtr(hkbModifier *);
template hkRefPtr<hkbModifier>::hkRefPtr();
template void hkRefPtr<hkbModifier>::operator=(hkbModifier *);
