#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <memory>
#include <stdint.h>
#include <utility>

// @f4 0x142790290
// BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo *,BSScrapArrayAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::FunctionDebugInfo> >   bstarray.h:676
namespace f4m_1427902a0 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

namespace BSContainer {
    // Deletes each element it visits.  src: PC_PDB_2019 (class name)
    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& arpElement)
        {
            delete arpElement;
            return Continue;
        }
    };
}

class ScrapHeap;

// The scrap-heap block of a BSTArray: its heap, then the data and capacity.  src: PC_PDB_2019 (class and member names)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// BSTArrayBase::~BSTArrayBase (shared code, called by placeholder as BSTArray.h says)
void BSTArrayBase_dtor(BSTArrayBase* apBase);

// src: PC_PDB_2019 (class and member names)
class BSFixedString {
public:
    ~BSFixedString();

    const char* pData;
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray()
    {
        if (data) {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

namespace BSScript {
    namespace UnlinkedTypes {
        // src: PC_PDB_2019 (class name).  Reasoned fields: object, state and function names, then the line numbers.
        struct FunctionDebugInfo {
            static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

            unsigned int uiType;
            BSFixedString sObjectName;
            BSFixedString sStateName;
            BSFixedString sFunctionName;
            BSScrapArray<unsigned short> kLineNumbers;
        };
    }
}

// src: PC_PDB_2019 0x1427902a0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo*, BSScrapArrayAllocator>::ForEach(BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::FunctionDebugInfo>&);
}   // namespace f4m_1427902a0

// @f4 0x1427920a0
// BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::FunctionDebugInfo>::operator()   bstarrayalg.h:114
namespace f4m_1427920b0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class BSFixedString
{
public:
    ~BSFixedString();
    void* pData;
};

class BSScrapArrayAllocator
{
public:
    void Deallocate();
    void* allocator;
    uint32_t* data;
    uint32_t capacity;
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

struct ScrapArrayU32
{
    ~ScrapArrayU32()
    {
        if (alloc.data) {
            alloc.Deallocate();
            base.size = 0;
        }
    }
    BSScrapArrayAllocator alloc;
    BSTArrayBase_FUN_141b10fc0 base;
};

struct FunctionDebugInfo
{
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    int eFunctionType;
    BSFixedString sObjectName;
    BSFixedString sStateName;
    BSFixedString sFunctionName;
    ScrapArrayU32 InstructionLineNumberA;
};

namespace BSContainer
{
    enum ForEachResult { kContinue = 1, kStop = 0 };

    template <class T>
    struct ArrayElementDeleter
    {
        ForEachResult operator()(T* apThing);
    };
}

// src: PC_PDB_2019 0x1427920b0
template <>
BSContainer::ForEachResult BSContainer::ArrayElementDeleter<FunctionDebugInfo>::operator()(FunctionDebugInfo* apThing)
{
    delete apThing;
    return kContinue;
}
}   // namespace f4m_1427920b0
