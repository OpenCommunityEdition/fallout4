#include "havok/common/base/math/util/hkvector2futil.local.h"
#include "havok/common/base/math/vector/hkvector2f.h"
#include "havok/source/common/base/container/array/hkarray.h"

namespace hkVector2Util { namespace {

IndexedLess::IndexedLess(const hkArrayBase<hkVector2f> &arArrayBase) : m_a(arArrayBase) {}

}}  // namespace hkVector2Util
