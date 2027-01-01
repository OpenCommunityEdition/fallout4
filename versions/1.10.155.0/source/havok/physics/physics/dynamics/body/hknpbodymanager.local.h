#pragma once
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"

namespace hknpBodyManagerImpl {

struct Pointers {
    hknpBodyId m_nextFreeBodyId;
};

}  // namespace hknpBodyManagerImpl
