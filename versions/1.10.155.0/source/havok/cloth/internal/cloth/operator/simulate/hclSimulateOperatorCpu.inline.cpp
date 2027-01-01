// The inline functions and templates of headers that the original's compiler wrote out for hclSimulateOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/collide/shape/hclshape.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/action/hclaction.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkBool hkEnum<hclShapeType, int>::operator==(hclShapeType) const;
template hclAction const *const & hkArrayBase<hclAction const *>::operator[](int) const;
