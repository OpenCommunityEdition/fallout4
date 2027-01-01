#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140c04150
// PipboyArray::PipboyArray   pipboyarray.cpp:26
namespace f4m_140c04160 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
template<class T> class PipboyElementArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    PipboyElementArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};
template<class T> struct NiPointer { T* pObject; NiPointer() : pObject(0) {} };
struct PipboyMapTraits {};
struct PipboyHashPolicy {};
class PipboyMapKernel : public PipboyMapTraits, public PipboyHashPolicy {
public:
    unsigned int uiSize, uiFree, uiLastFree;
    void* pTerminator;
    PipboyMapKernel(void* terminator) : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(terminator) {}
};
struct PipboyMapAllocator {};
class PipboyScatterTable : public PipboyMapKernel, public PipboyMapAllocator {
public:
    void* pTable;
    PipboyScatterTable(void* terminator) : PipboyMapKernel(terminator), pTable(0) {}
};
struct PipboyHashMapTraits {};
class PipboyIdSet : public PipboyHashMapTraits, public PipboyScatterTable {
public:
    PipboyIdSet(void* terminator) : PipboyScatterTable(terminator) {}
};
class PipboyValue {
public:
    virtual ~PipboyValue();
    unsigned int uiId;
    bool IsDirtyToGame, IsDirtyToCompanion;
    PipboyValue* pParentValue;
    PipboyValue(unsigned __int64 parentValue);
};
extern unsigned int DAT_1436d13e4;
class PipboyArray : public PipboyValue {
public:
    PipboyElementArray<PipboyValue*> Elements;
    PipboyIdSet AddedElementsIds;
    PipboyElementArray<unsigned int> RemovedElementIds;
    bool bNewlyCreated;
    PipboyArray(PipboyValue* apParent);
    virtual ~PipboyArray();
};
// src: PC_PDB_2019 0x140c04160
PipboyArray::PipboyArray(PipboyValue* apParent)
    : PipboyValue(reinterpret_cast<unsigned __int64>(apParent)), AddedElementsIds(&DAT_1436d13e4)
{
    bNewlyCreated = true;
}


}   // namespace f4m_140c04160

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
