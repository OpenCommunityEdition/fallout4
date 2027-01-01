#include "bscore/bstarray.h"
#include "bsshader/debrisinstancedata.h"

namespace NVFlex {

bool DebrisInstanceData::QEmpty() const {
    return m_array.QSize() == 0;
}

DebrisInstanceDataOwner::~DebrisInstanceDataOwner() {}

}  // namespace NVFlex
