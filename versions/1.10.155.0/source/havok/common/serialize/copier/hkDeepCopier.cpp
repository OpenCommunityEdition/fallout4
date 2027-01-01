#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/serialize/copier/hkdeepcopier.local.h"

namespace {

Copy::Copy(int aiValue, void *apBuffer, const hkClass *apClass) {
    copyOffset = aiValue;
    original = apBuffer;
    klass = apClass;
}

}  // namespace
