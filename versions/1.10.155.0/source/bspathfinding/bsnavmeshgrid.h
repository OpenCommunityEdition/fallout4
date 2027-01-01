#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
struct BSNavmeshGrid;
template <class T, class U> class BSTArray;
template <class T> class BSScrapArray;

struct BSNavmeshGrid {
    BSNavmeshGrid();
    void Clear();
    bool IsValid() const { return iGridSize != 0 || FLT_MAX != GridBoundsMin.x; }
    void GetGridRowAndColumn(const NiPoint3 & aLoc, unsigned int * apRetRow, unsigned int * apRetCol) const;
    unsigned int GetGridIndex(const NiPoint3 & aLoc) const;
    void GetTriangleData(const NiPoint3 & aLoc, const BSTArray<unsigned short, BSTArrayHeapAllocator> *& apArray) const;
    void GetTriangleDataForAABB(const NiPoint3 & aLocStart, const NiPoint3 & aLocEnd, BSScrapArray<unsigned short> & arReturnArray) const;
    void GetTriangleDataForAABB(const NiPoint3 & aLocStart, const NiPoint3 & aLocEnd, BSTArray<unsigned short, BSTArrayHeapAllocator> & arReturnArray) const;
    void GetAllTriangleDataSorted(const NiPoint3 & aLocStart, BSTArray<const BSTArray<unsigned short, BSTArrayHeapAllocator> *, BSTArrayHeapAllocator> * apReturnArray) const;
private:
    BSTArray<unsigned short, BSTArrayHeapAllocator> * GetTriangleArray(unsigned int aiColumn, unsigned int aiRow) {
        return &GridData[iGridSize * aiRow + aiColumn];
    }
public:
    const BSTArray<unsigned short, BSTArrayHeapAllocator> * GetTriangleArray(unsigned int aiGridIndex) const {
        if (aiGridIndex >= iGridSize * iGridSize)
            return 0;
        return &GridData[aiGridIndex];
    }
    const BSTArray<unsigned short, BSTArrayHeapAllocator> * GetTriangleArray(unsigned int aiColumn, unsigned int aiRow) const {
        return &GridData[iGridSize * aiRow + aiColumn];
    }
    bool IsTriangleInGridCell(unsigned short aiTriangle, unsigned int aiIndex) const;
    bool IsTriangleInGridCell(unsigned short aiTriangle, unsigned int aiColumn, unsigned int aiRow) const {
        return IsTriangleInGridCell(aiTriangle, iGridSize * aiRow + aiColumn);
    }
    void GetMeshBounds(NiPoint3 & aMin, NiPoint3 & aMax) const {
        aMin.x = GridBoundsMin.x;
        aMin.y = GridBoundsMin.y;
        aMin.z = GridBoundsMin.z;
        aMax.x = GridBoundsMax.x;
        aMax.y = GridBoundsMax.y;
        aMax.z = GridBoundsMax.z;
    }
    unsigned int GetGridSize() const { return iGridSize; }
    NiPoint3 GetGridPosition(unsigned int aiColumn, unsigned int aiRow);
    void SetTriangleData(unsigned short aiTriangle, unsigned int aiColumn, unsigned int aiRow);
    void SetBoundingExtents(const NiPoint3 & aMin, const NiPoint3 & aMax, unsigned int aiNumTriangles);
    void Write(BSPathingStreamWrite & arStream);
    void Read(BSPathingStreamRead & arStream);
    void CopyTo(BSNavmeshGrid * apGrid) const;
private:
    unsigned int iGridSize;  // 0x0
    float fColumnSectionLen;  // 0x4
    float fRowSectionLen;  // 0x8
    NiPoint3 GridBoundsMin;  // 0xc
    NiPoint3 GridBoundsMax;  // 0x18
    BSTArray<unsigned short, BSTArrayHeapAllocator> * GridData;  // 0x28
};
