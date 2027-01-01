#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/base/debugutil/multithreadcheck/hkmultithreadcheck.h"

extern hkClass hkMultiThreadCheckClass;

const hkClass &hkMultiThreadCheck::staticClass() {
    return hkMultiThreadCheckClass;
}
