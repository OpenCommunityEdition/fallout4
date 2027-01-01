#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

void NiBound::ComputeMinimalBound(NiTPrimitiveArray<const NiBound *> &kBounds) {
    const NiBound * pkBound = *kBounds.QBase();
    m_kCenter.x = pkBound->m_kCenter.x;
    m_kCenter.y = pkBound->m_kCenter.y;
    m_kCenter.z = pkBound->m_kCenter.z;
    m_iRadiusAsInt = pkBound->m_iRadiusAsInt;
    unsigned int i = 1;
    if (i < kBounds.GetSize()) {
        do {
            const NiBound * rdx = kBounds.QBase()[i];
            Merge(rdx);
            unsigned int n = kBounds.GetSize();
            ++i;
            if (i >= n)
                break;
        } while (true);
    }
}
