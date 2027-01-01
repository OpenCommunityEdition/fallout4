#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aa4560
// printStatisticsByType   hkmonitorstreamanalyzer.cpp:1409
namespace f4m_141aa4570 {
struct hkStringMapOperations {};
class Dummy;

template <typename Ops, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap {
public:
    typedef Dummy* Iterator;

    void* m_elem;
    int m_numElems;
    int m_hashMod;
    hkUint8 m_pad[0x08];

    hkCachedHashMap(Ops ops = Ops());
    ~hkCachedHashMap();
    Iterator getIterator() const;
    hkBool isValid(Iterator it) const;
    Iterator getNext(Iterator it) const;
    hkUlong getValue(Iterator it) const;
    inline int getSize() const { return m_numElems; }
};

struct hkMonitorNode {
    hkUint32 m_pad0;
    float m_totalTime; // +0x04
    hkUint8 m_pad1[0x90];
}; // size 0x98

struct hkMonitorStreamAnalyzerPrintByTypeInfo : public hkMonitorNode {
    hkArray<hkMonitorNode> m_parents;  // +0x98
    hkArray<hkMonitorNode> m_children; // +0xa8

    ~hkMonitorStreamAnalyzerPrintByTypeInfo();

    void operator delete(void* p) {
        hkMemoryRouter::getInstance().debug().blockFree(p, sizeof(hkMonitorStreamAnalyzerPrintByTypeInfo));
    }
}; // size 0xb8

namespace hkAlgorithm {
    template <typename T, typename Less>
    void quickSortRecursive(T* pArr, int d, int h, Less cmp);
}

extern "C" bool hkCompareInfosBySize(const hkMonitorStreamAnalyzerPrintByTypeInfo* a, const hkMonitorStreamAnalyzerPrintByTypeInfo* b);
extern "C" void hkBuildSizePerName(const hkMonitorNode* root, hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* map);
extern "C" void printSingleNodeValues(hkOstream* os, float totalTime, const hkMonitorNode* node);

void printByType(hkOstream* os, const hkMonitorNode* root, float minPercent) {
    hkArray<hkMonitorStreamAnalyzerPrintByTypeInfo*, hkContainerTempAllocator> arr;
    {
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> map;
        hkBuildSizePerName(root, &map);
        arr.reserve(map.getSize());
        for (hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::Iterator it = map.getIterator(); ; it = map.getNext(it)) {
            hkBool valid = map.isValid(it);
            if (!valid) break;
            arr.pushBackUnchecked((hkMonitorStreamAnalyzerPrintByTypeInfo*)map.getValue(it));
        }
        if (arr.getSize() > 1) {
            hkAlgorithm::quickSortRecursive<hkMonitorStreamAnalyzerPrintByTypeInfo*, bool (*)(const hkMonitorStreamAnalyzerPrintByTypeInfo*, const hkMonitorStreamAnalyzerPrintByTypeInfo*)>(arr.begin(), 0, arr.getSize() - 1, (bool (*)(const hkMonitorStreamAnalyzerPrintByTypeInfo*, const hkMonitorStreamAnalyzerPrintByTypeInfo*))&hkCompareInfosBySize);
        }
    }

    float totalTime = arr[arr.getSize() - 1]->m_totalTime;
    os->printf("\n\n");
    os->printf("************************************\n");
    os->printf("********** Per Type Times    *******\n");
    os->printf("************************************\n");

    for (int i = arr.getSize() - 1; i >= 0; --i) {
        hkMonitorStreamAnalyzerPrintByTypeInfo* info = arr[i];
        if (info->m_totalTime > totalTime * minPercent) {
            os->printf("\n");
            os->printf("************************************\n\n");
            for (int j = 0; j < info->m_parents.getSize(); ++j) {
                os->printf("\t\t");
                printSingleNodeValues(os, 0.0f, &info->m_parents[j]);
            }
            printSingleNodeValues(os, totalTime, info);
            for (int j = 0; j < info->m_children.getSize(); ++j) {
                os->printf("\t\t");
                printSingleNodeValues(os, 0.0f, &info->m_children[j]);
            }
        }
        delete info;
    }
}
}   // namespace f4m_141aa4570

// @f4 0x141aa4cb0
// drawNumber   hkmonitorstreamanalyzer.cpp:2519
namespace f4m_141aa4cc0 {
extern const int* numbers_f[10];   // the 7-row bitmaps of the digits 0-9, 4 bits a column

// drawDigit (0x141aa4bc0): plots one 8x7 digit into a 32-bit texture
static void drawDigit_f(int digit, int currentY, int outputPixelWidth, int* texture)
{
    const int* glyph = numbers_f[digit];
    __int64 x = 0;
    for (int shift = 0; shift < 32; shift += 4, ++x)
    {
        for (int row = 0; row < 7; ++row)
        {
            if ((glyph[6 - row] << shift) & 0xf0000000)
                texture[x + outputPixelWidth * row] = 0xff000000;
        }
    }
}

// src: PC_PDB_2019 0x141aa4cc0
void drawNumber(int nr, int currentY, int outputPixelWidth, int* texture)
{
    int index = 0;
    for (int divisor = 1000; divisor >= 1; divisor /= 10)
    {
        drawDigit_f((nr / divisor) % 10, currentY, outputPixelWidth, texture + index);
        index += 7;
    }
}
}   // namespace f4m_141aa4cc0
