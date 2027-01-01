#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"

extern hkClass hkBitFieldClass;
extern hkClass hkOffsetBitFieldClass;

const hkClass &hkBitField::staticClass() {
    return hkBitFieldClass;
}

const hkClass &hkOffsetBitField::staticClass() {
    return hkOffsetBitFieldClass;
}
