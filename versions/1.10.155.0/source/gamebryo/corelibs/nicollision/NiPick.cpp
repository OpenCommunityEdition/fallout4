#include <intrin.h>
#include "gamebryo/corelibs/nicollision/nipick.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

namespace NiCollisionTraversals { bool FindIntersections(const NiPoint3 &kOrigin, const NiPoint3 &kDir, NiPick &kPick, NiAVObject *pkRoot); }

NiPick::~NiPick() {
}

void NiPick::ClearResultsArray(bool bDeallocateRecords) {
    m_pickResults.ClearArray(bDeallocateRecords);
}

bool NiPick::PickObjects(const NiPoint3 &kOrigin, const NiPoint3 &kDir, bool bAppend) {
    if (!bAppend)
        m_pickResults.ClearArray(false);
    bool bRet = NiCollisionTraversals::FindIntersections(kOrigin, kDir, *this, m_spRoot);
    if (bRet && m_pickResults.GetSize() > 0) {
        if (m_eSortType != NO_SORT && m_eIntersectType && m_pickResults.GetSize() > 1) {
            if (!m_ePickType)
                m_pickResults.SortResults();
            else
                m_pickResults.FindClosest();
        }
        return true;
    }
    return false;
}
