#include "havok/common/geometryutilities/misc/hkgeometryutils.local.h"

unsigned int sortByKey::operator()(const triInfo &arTriInfo, const triInfo &arTriInfo2) {
    if (arTriInfo.m_key >= arTriInfo2.m_key && (arTriInfo.m_key != arTriInfo2.m_key || arTriInfo.m_index >= arTriInfo2.m_index))
        return 0;
    return 1;
}

unsigned int sortByIndex::operator()(const triInfo &arTriInfo, const triInfo &arTriInfo2) {
    return arTriInfo.m_index < arTriInfo2.m_index;
}
