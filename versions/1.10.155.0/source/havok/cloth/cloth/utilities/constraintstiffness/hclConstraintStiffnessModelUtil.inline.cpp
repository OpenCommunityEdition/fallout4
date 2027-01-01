// The inline functions and templates of headers that the original's compiler wrote out for hclConstraintStiffnessModelUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclConstraintSet;

#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"
#include "havok/source/common/base/types/hkbasetypes.h"

float (*phkMath_pow)(const float, const float) = &hkMath::pow;
template hkEnum<hclConstraintSetType, unsigned int>::operator hclConstraintSetType() const;
