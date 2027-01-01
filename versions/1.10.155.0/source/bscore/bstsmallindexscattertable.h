#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/memorymanager.h"

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSCore/BSTSmallIndexScatterTable.h"

// An entry of a table is the index of an object in an external container in its upper half, and the index of the next entry in its lower one.
struct BSTSmallIndexScatterTableUtil {
    static const unsigned int uiTableIndexMaskC = 0xFFFF;
    static const unsigned int uiExternalIndexMaskC = 0xFFFF0000;
    static const unsigned int uiExternalIndexShiftC = 16;
    static const unsigned int uiInvalidIndexC = 0xFFFF;
    static const unsigned int uiUnoccupiedSlotC = 0xFFFFFFFF;
    static const unsigned int uiInvalidTableSizeC = 2;
    static unsigned int uiInvalidTableA[uiInvalidTableSizeC];

    static unsigned int RoundUp(unsigned int auiSize);
    static void InitializeToUnoccupied(unsigned int *apTableA, unsigned int auiCount);
    static unsigned int ResizeTable(unsigned int *&arpTableA, unsigned int auiOldSize, unsigned int auiNewSize);
    static unsigned int *NewTable(unsigned int auiSize);
    static void DeleteTable(unsigned int *apTable);

    static bool QValidIndex(unsigned int auiChain) { return (auiChain & uiExternalIndexMaskC) != uiExternalIndexMaskC; }
    static bool QValidNext(unsigned int auiChain) { return (auiChain & uiTableIndexMaskC) != uiTableIndexMaskC; }
    static unsigned int QIndex(unsigned int auiChain) { return auiChain >> uiExternalIndexShiftC; }
    static unsigned int CalcSize(unsigned int auiSize) { return auiSize > uiInvalidTableSizeC ? RoundUp(auiSize) : uiInvalidTableSizeC; }
};

template <class T, class U>
struct BSTSmallIndexScatterTableTraits {
    typedef T ContainerType;
    typedef U ContainerAccess;
};

// Finds the objects of a container by key. ContainerAccess::QKeyHash gives the hash of the object at an index.
template <class Traits>
class BSTSmallIndexScatterTable : public BSTSmallIndexScatterTableUtil, protected Traits::ContainerAccess {
    typedef typename Traits::ContainerType ContainerType;
    typedef typename Traits::ContainerAccess ContainerAccess;

    bool BaseInsert(unsigned int auiIndex, const ContainerType &arContainer) {
        bool bResult = false;
        unsigned int uiHead = ContainerAccess::QKeyHash(arContainer, auiIndex) & uiMask;
        if (pTableA[uiHead] == uiUnoccupiedSlotC) {
            pTableA[uiHead] = (auiIndex << uiExternalIndexShiftC) | uiTableIndexMaskC;
            --uiAvail;
            bResult = true;
        } else if (uiAvail) {
            do {
                uiLastFree = (uiLastFree - 1) & uiMask;
            } while (pTableA[uiLastFree] != uiUnoccupiedSlotC);
            unsigned int uiFree = uiLastFree;

            unsigned int uiColl = ContainerAccess::QKeyHash(arContainer, QIndex(pTableA[uiHead])) & uiMask;
            if (uiColl == uiHead) {
                pTableA[uiFree] = (auiIndex << uiExternalIndexShiftC) | (pTableA[uiHead] & uiTableIndexMaskC);
                pTableA[uiHead] = (pTableA[uiHead] & uiExternalIndexMaskC) | uiFree;
            } else {
                // The entry here belongs to another chain: it makes room.
                unsigned int uiNext = pTableA[uiColl] & uiTableIndexMaskC;
                while (uiNext != uiHead) {
                    uiColl = uiNext;
                    uiNext = pTableA[uiNext] & uiTableIndexMaskC;
                }
                pTableA[uiFree] = pTableA[uiHead];
                pTableA[uiColl] = (pTableA[uiColl] & uiExternalIndexMaskC) | uiFree;
                pTableA[uiHead] = (auiIndex << uiExternalIndexShiftC) | uiTableIndexMaskC;
            }
            --uiAvail;
            bResult = true;
        }
        return bResult;
    }

    void Resize(const ContainerType &arContainer) {
        unsigned int uiNewSize = BSMAX(uiSize * 2, uiInvalidTableSizeC);
        BSASSERT(166, uiNewSize <= 0x8000, "Table size overflow. Switch to using regular hashamp.");
        unsigned int *puiTempTableA = pTableA;
        unsigned int uiOldSize = uiSize;
        pTableA = NewTable(uiNewSize);
        uiSize = uiAvail = uiNewSize;
        uiLastFree = uiMask = uiNewSize - 1;
        for (unsigned int ui = 0; ui < uiOldSize; ++ui) {
            unsigned int uiIndex = QIndex(puiTempTableA[ui]);
            if (uiIndex != uiInvalidIndexC)
                BaseInsert(uiIndex, arContainer);
        }
        DeleteTable(puiTempTableA);
    }

public:
    BSTSmallIndexScatterTable() : pTableA(uiInvalidTableA), uiSize(uiInvalidTableSizeC), uiMask(1), uiAvail(0), uiLastFree(0) {}
    BSTSmallIndexScatterTable(unsigned short ausInitalSize)
        : pTableA(ausInitalSize ? static_cast<unsigned int *>(MemoryManager::Instance().Allocate(sizeof(unsigned int) * CalcSize(ausInitalSize)))
                                : uiInvalidTableA),
          uiSize(CalcSize(ausInitalSize)), uiMask(uiSize - 1), uiAvail(uiSize), uiLastFree(uiSize - 1) {
        if (pTableA != uiInvalidTableA)
            InitializeToUnoccupied(pTableA, uiSize);
    }
    ~BSTSmallIndexScatterTable() { DeleteTable(pTableA); }

    unsigned int QSize() const { return uiSize - uiAvail; }

    void Clear(bool abFreeMemory) {
        if (pTableA != uiInvalidTableA) {
            if (abFreeMemory) {
                DeleteTable(pTableA);
                pTableA = uiInvalidTableA;
                uiMask = 1;
                uiSize = uiInvalidTableSizeC;
                uiAvail = 0;
                uiLastFree = 1;
            } else {
                InitializeToUnoccupied(pTableA, uiSize);
                uiAvail = uiSize;
                uiLastFree = uiSize - 1;
            }
        }
    }

    void Insert(unsigned int auiIndex, const ContainerType &arContainer) {
        BSASSERT(251, auiIndex < uiInvalidIndexC, "Index overflow.");
        if (pTableA == uiInvalidTableA) {
            pTableA = NewTable(uiInvalidTableSizeC);
            uiAvail = uiInvalidTableSizeC;
        } else {
            if (BaseInsert(auiIndex, arContainer))
                return;
            Resize(arContainer);
        }
        BaseInsert(auiIndex, arContainer);
    }

    void InitFrom(const ContainerType &arContainer, unsigned short ausContainerSize) {
        if (ausContainerSize) {
            unsigned int uiNewSize = ResizeTable(pTableA, uiSize, ausContainerSize);
            uiSize = uiNewSize;
            uiAvail = uiNewSize;
            uiMask = uiNewSize - 1;
            uiLastFree = uiNewSize - 1;
            for (unsigned int ui = 0; ui < ausContainerSize; ++ui)
                BaseInsert(ui, arContainer);
        } else if (pTableA != uiInvalidTableA) {
            InitializeToUnoccupied(pTableA, uiSize);
        }
    }

    // The chain of a key's hash, and the next entry of a chain: QIndex gives its index, QValidIndex and QValidNext tell where it ends.
    unsigned int GetFirst(unsigned int auiKey) const { return pTableA[auiKey & uiMask]; }
    unsigned int GetNext(unsigned int auiChain) const { return pTableA[auiChain & uiTableIndexMaskC]; }

private:
    unsigned int *pTableA;
    unsigned int uiSize;
    unsigned int uiMask;
    unsigned int uiAvail;
    unsigned int uiLastFree;
};
