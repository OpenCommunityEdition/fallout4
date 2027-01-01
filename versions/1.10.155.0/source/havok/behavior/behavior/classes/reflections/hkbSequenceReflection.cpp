#include "havok/behavior/behavior/sequence/hkbsequence.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbSequenceClass;

const hkClass &hkbSequence::staticClass() {
    return hkbSequenceClass;
}
