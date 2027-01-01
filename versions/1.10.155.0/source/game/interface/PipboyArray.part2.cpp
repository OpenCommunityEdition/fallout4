#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140c041c0
// PipboyArray::~PipboyArray   pipboyarray.cpp:30
namespace f4m_140c041d0 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSTScatterTableBaseUInt;
void BSTScatterTableBase_dtor(BSTScatterTableBaseUInt* table);

// The scatter table behind BSTSet<unsigned int>; its destructor is out of line.
class BSTScatterTableBaseUInt
{
public:
    ~BSTScatterTableBaseUInt() { BSTScatterTableBase_dtor(this); }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiGood;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
};

class BSTSetUInt
{
public:
    unsigned __int64 uiPolicy;
    BSTScatterTableBaseUInt table;
};

class PipboyValue
{
public:
    virtual ~PipboyValue();

    unsigned int uiID;
    bool bIsDirtyGame;
    bool bIsDirtyFrontEnd;
    PipboyValue* pParentValue;
};

class PipboyArray : public PipboyValue
{
public:
    virtual ~PipboyArray();

    void Clear();

    BSTArray<PipboyValue*> Elements;
    BSTSetUInt AddedElementsIds;
    BSTArray<unsigned int> RemovedElementIds;
    bool bNewlyCreated;
};

// src: PC_PDB_2019 0x140c041d0
PipboyArray::~PipboyArray()
{
    Clear();
}
}   // namespace f4m_140c041d0
