#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/visualize/shape/hkdisplaywireframe.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkDisplayWireframe::getWireframeGeometry(hkArrayBase<hkVector4f> &arArrayBase, hkMemoryAllocator &arMemoryAllocator) {
    arArrayBase._append(arMemoryAllocator, &m_lines[0], m_lines.getSize());
}
