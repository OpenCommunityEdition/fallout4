#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/copier/hkobjectcopier.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/serialize/util/hkstructurelayout.h"

namespace {

bool inRange(int aiValue, int aiValue2, int aiValue3) {
    return (aiValue >= aiValue2 && aiValue < aiValue3) ? true : false;
}

}  // namespace

hkObjectCopier::hkObjectCopier(const hkStructureLayout &arStructureLayout, const hkStructureLayout &arStructureLayout2,
                               hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int> aFlags) : m_layoutIn(arStructureLayout),
                               m_layoutOut(arStructureLayout2), m_flags(aFlags),
                               m_byteSwap(m_layoutIn.getRules().m_littleEndian != m_layoutOut.getRules().m_littleEndian) {}

hkObjectCopier::~hkObjectCopier() {}
