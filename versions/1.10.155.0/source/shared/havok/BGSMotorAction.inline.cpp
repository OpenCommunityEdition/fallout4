// The inline functions and templates of headers that the original's compiler wrote out for BGSMotorAction.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

template bool hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::operator==(hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>) const;
template unsigned int hkFlags<void, int>::anyIsSet(int) const;
template bool hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::isValid() const;
template unsigned int hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::value() const;
