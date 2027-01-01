#include <string.h>
#include "havok/cloth/internal/cloth/utilities/landscape/hcllandscapeutil.local.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"

void hclAabb16Sorter::setEndMarker(hkAabb16 &arAabb16) {
    arAabb16.m_min[0] = 0xFFFF;
}

IteratorAB::IteratorAB(const hkAabb16 *pa, int numA, const hkAabb16 *pb, int numB) : m_pa(pa), m_pb(pb), m_numA(numA), m_numB(numB) {
    m_aIsBigger = pa->m_min[0] > pb->m_min[0];
    const hkAabb16 *current = pa;
    if (m_aIsBigger)
        current = pb;
    m_currentPtr = current;
    const hkAabb16 *potential;
    if (m_aIsBigger)
        potential = pa;
    else
        potential = pb;
    m_potentialPtr = potential;
    unsigned int aIsBigger = m_aIsBigger;
    do {
        int maxX = current->m_max[0];
        if (potential->m_min[0] < maxX) {
            unsigned int currentMinYZ;
            unsigned int currentMaxYZ;
            memcpy(&currentMinYZ, &current->m_min[1], 4);
            memcpy(&currentMaxYZ, &current->m_max[1], 4);
            do {
                unsigned int potentialMinYZ;
                unsigned int potentialMaxYZ;
                memcpy(&potentialMinYZ, &potential->m_min[1], 4);
                memcpy(&potentialMaxYZ, &potential->m_max[1], 4);
                if ((currentMaxYZ - potentialMinYZ | potentialMaxYZ - currentMinYZ) & 0x80008000) {
                    ++potential;
                } else {
                    m_potentialPtr = potential;
                    m_currentPtr = current;
                    m_aIsBigger = aIsBigger;
                    return;
                }
            } while (potential->m_min[0] < maxX);
        }
        ++(aIsBigger ? m_pb : m_pa);
        --(aIsBigger ? m_numB : m_numA);
        aIsBigger = m_pa->m_min[0] > m_pb->m_min[0];
        if (aIsBigger)
            current = m_pb;
        else
            current = m_pa;
        if (aIsBigger)
            potential = m_pa;
        else
            potential = m_pb;
    } while (m_numA > 0 && m_numB > 0);
}
