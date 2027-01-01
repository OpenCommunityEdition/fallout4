#pragma once

struct BSTSmallIndexScatterTableUtil {
    static unsigned int RoundUp(unsigned int auiSize);
    static void InitializeToUnoccupied(unsigned int * apTableA, unsigned int auiCount);
    static unsigned int ResizeTable(unsigned int *& arpTableA, unsigned int auiOldSize, unsigned int auiNewSize);
    static unsigned int * NewTable(unsigned int auiSize);
    static void DeleteTable(unsigned int * apTable);
    static bool QValidIndex(unsigned int auiChain);
    static bool QValidNext(unsigned int auiChain);
    static unsigned int QIndex(unsigned int auiChain) { return auiChain >> 16; }
    static unsigned int CalcSize(unsigned int auiSize);
    static const unsigned int uiTableIndexMaskC;
    static const unsigned int uiExternalIndexMaskC;
    static const unsigned int uiExternalIndexShiftC;
    static const unsigned int uiInvalidIndexC;
    static const unsigned int uiUnoccupiedSlotC;
    static const unsigned int uiInvalidTableSizeC;
    static unsigned int uiInvalidTableA[2];
};

template <class T>
class BSTSmallIndexScatterTable : public BSTSmallIndexScatterTableUtil, protected DEPENDENT {
    // TODO typedef DEPENDENT ContainerType
    // TODO typedef DEPENDENT ContainerAccess
    // TODO BaseInsert: bool BaseInsert(unsigned int, const DEPENDENT &)
    // TODO Resize: void Resize(const DEPENDENT &)
public:
    BSTSmallIndexScatterTable(unsigned short ausInitalSize);
    BSTSmallIndexScatterTable();
    ~BSTSmallIndexScatterTable();
    unsigned int QSize() const;
    void Clear(bool abFreeMemory);
    // TODO Insert: void Insert(unsigned int, const DEPENDENT &)
    // TODO InitFrom: void InitFrom(const DEPENDENT &, unsigned short)
    unsigned int GetFirst(unsigned int auiKey) const;
    unsigned int GetNext(unsigned int auiChain) const;
private:
    unsigned int * pTableA;
    unsigned int uiSize;
    unsigned int uiMask;
    unsigned int uiAvail;
    unsigned int uiLastFree;
};

template <class T, class U>
struct BSTSmallIndexScatterTableTraits {
    typedef T ContainerType;
    typedef U ContainerAccess;
};
