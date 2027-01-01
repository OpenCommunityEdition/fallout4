#include "havok/source/common/base/container/blockstream/hkblockstreambaseiterators.h"

void hkBlockStreamBase::Writer::batchReserveAndAdvance(int numElements, int elementSize) {
    int byteLocation = m_currentByteLocation;
    int b = (4064 - byteLocation) / elementSize;
    int numInBlock = numElements < b ? numElements : b;
    if (numInBlock > 0) {
        m_currentByteLocation = numInBlock * elementSize + byteLocation;
        m_currentBlockNumElems += numInBlock;
        numElements -= numInBlock;
    }
    int perBlock = 4064 / elementSize;
    while (numElements > 0) {
        int num = numElements < perBlock ? numElements : perBlock;
        allocateAndAccessNewBlock();
        m_currentBlockNumElems += num;
        m_currentByteLocation += num * elementSize;
        numElements -= num;
    }
}
