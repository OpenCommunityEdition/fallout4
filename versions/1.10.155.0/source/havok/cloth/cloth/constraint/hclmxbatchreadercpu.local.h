#pragma once

struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

template <class T>
struct hclMxBatchReaderCpu {
    hclMxBatchReaderCpu(const hkArray<T, hkContainerHeapAllocator> &);
    const T * getBatch();
private:
    const T * m_currentBatch;
};
