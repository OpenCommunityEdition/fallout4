#include "bscore/bstarray.h"
#include "bsshader/debrisinstancedata.h"

namespace NVFlex {

DebrisInstanceData::~DebrisInstanceData() {}

bool DebrisInstanceData::QEmpty() const {
    return m_array.QSize() == 0;
}

DebrisInstanceDataOwner::DebrisInstanceDataOwner() {}

DebrisInstanceDataOwner::~DebrisInstanceDataOwner() {}

}  // namespace NVFlex
