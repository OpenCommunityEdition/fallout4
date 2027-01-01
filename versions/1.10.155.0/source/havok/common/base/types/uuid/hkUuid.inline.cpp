// The inline functions and templates of headers that the original's compiler wrote out for hkUuid.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/base/types/uuid/hkuuid.local.h"
#include "havok/source/common/base/object/hksingleton.h"

template hkSingleton<hkUuidPseudoRandomGenerator>::hkSingleton();
template hkUuidPseudoRandomGenerator & hkSingleton<hkUuidPseudoRandomGenerator>::getInstance();
