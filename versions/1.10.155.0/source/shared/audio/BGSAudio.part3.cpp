#include "f4_common.h"
#include "BSTArray.h"
#include <ctype.h>
#include <stdlib.h>
#include "Setting.h"
#include <new>

// @f4 0x14082ff90
// `anonymous namespace'::PrepareKeywordArray   bgsaudio.cpp:103
namespace f4m_14082ffa0 {
class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14082ffa0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, InitialReserve and destructor.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown14082ffa0Functor& functor, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// src: f4decomp_symbols.json
namespace BSTArrayInternal {
void SwapElements(void* apA, void* apB, void* apTemp, uint32_t auiSize);
}

// A keyword form.  src: PC_PDB_2019 BGSKeyword (TESForm virtual GetFormEditorID at 0x1d0)
class BGSKeyword {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual const char* GetFormEditorID() const;
};

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray(uint32_t auiReserve)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
        Unknown14082ffa0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, auiReserve, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T* GetData() { return static_cast<T*>(pBuffer); }

    BSTArrayIterator<T> begin()
    {
        T* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<T*>(pBuffer);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(pBuffer) + size;
        }
        return BSTArrayIterator<T>(last);
    }
};

// A keyword and its rank.  src: PC_PDB_2019 BSTTuple<unsigned int,BGSKeyword const *>
struct Unknown14082ffa0Tuple {
    uint32_t first;
    const BGSKeyword* second;
};

typedef BSScrapArray<Unknown14082ffa0Tuple> Unknown14082ffa0TupleArray;

// The lambda that orders the tuples by their ranks.
struct Unknown14082ffa0Compare {
    int32_t operator()(const Unknown14082ffa0Tuple& arA, const Unknown14082ffa0Tuple& arB) const { return arA.first - arB.first; }
};

// ArrayQuickSortRecursive<BSTTuple<unsigned int,BGSKeyword const *>, lambda, BSScrapArrayAllocator>.
// src: PC_PDB_2019 0x140830ba0
void ArrayQuickSortRecursive_f(Unknown14082ffa0TupleArray& arArray, const Unknown14082ffa0Compare& arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex);

// Sorts the keywords by the number in their editor IDs; a later keyword replaces an earlier one of the same number.
// src: PC_PDB_2019 0x14082ffa0 (PrepareKeywordArray, in an anonymous namespace)
void PrepareKeywordArray_f(BSScrapArray<const BGSKeyword*>& arArrayToPrep)
{
    Unknown14082ffa0TupleArray rankedKeywordA(arArrayToPrep.size);
    for (const BGSKeyword* pKeyword : arArrayToPrep) {
        const char* pID = pKeyword->GetFormEditorID();
        if (!pID) {
            pID = "";
        }
        while (!isdigit(static_cast<unsigned char>(*pID)) && *pID != '\0') {
            ++pID;
        }
        int32_t iRank = atoi(pID);
        if (iRank < 0) {
            iRank = -iRank;
        }
        uint32_t uiRank = static_cast<uint32_t>(iRank);
        uint32_t index = 0xffffffff;
        for (int32_t i = 0; static_cast<uint32_t>(i) < rankedKeywordA.size && index == 0xffffffff; ++i) {
            if (rankedKeywordA.GetData()[i].first == uiRank) {
                index = i;
            }
        }
        if (index != 0xffffffff) {
            rankedKeywordA.GetData()[index].second = pKeyword;
        } else {
            Unknown14082ffa0Functor functor;
            functor.vtable = DAT_142c49db8;
            functor.allocator = &rankedKeywordA;
            uint32_t slotIndex = rankedKeywordA.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), rankedKeywordA.uiAllocSize, sizeof(Unknown14082ffa0Tuple));
            functor.vtable = DAT_142c496c8;
            if (slotIndex != 0xffffffff) {
                Unknown14082ffa0Tuple* slot = rankedKeywordA.GetData() + slotIndex;
                if (slot) {
                    slot->first = uiRank;
                    slot->second = pKeyword;
                }
            }
        }
    }
    {
        Unknown14082ffa0Compare kCompare = {};
        if (rankedKeywordA.size > 1) {
            uint32_t uiEnd = rankedKeywordA.size - 1;
            if (0 < uiEnd) {
                uint32_t i = 0;
                uint32_t j = uiEnd;
                const Unknown14082ffa0Tuple& kPivot = rankedKeywordA.GetData()[0];
                while (i < j) {
                    while (i < j && kCompare(kPivot, rankedKeywordA.GetData()[j]) > 0) {
                        --j;
                    }
                    while (i < j && kCompare(kPivot, rankedKeywordA.GetData()[i]) <= 0) {
                        ++i;
                    }
                    if (i < j) {
                        Unknown14082ffa0Tuple kTemp;
                        BSTArrayInternal::SwapElements(&rankedKeywordA.GetData()[i], &rankedKeywordA.GetData()[j], &kTemp, sizeof(Unknown14082ffa0Tuple));
                    }
                }
                Unknown14082ffa0Tuple kTemp;
                BSTArrayInternal::SwapElements(&rankedKeywordA.GetData()[0], &rankedKeywordA.GetData()[j], &kTemp, sizeof(Unknown14082ffa0Tuple));
                uint32_t uiPivot = j;
                if (uiPivot > 0) {
                    ArrayQuickSortRecursive_f(rankedKeywordA, kCompare, 0, uiPivot - 1);
                }
                if (uiPivot < rankedKeywordA.size - 1) {
                    ArrayQuickSortRecursive_f(rankedKeywordA, kCompare, uiPivot + 1, uiEnd);
                }
            }
        }
    }
    if (arArrayToPrep.pBuffer) {
        arArrayToPrep.Deallocate();
        arArrayToPrep.size = 0;
    }
    for (BSTArrayIterator<Unknown14082ffa0Tuple> it = rankedKeywordA.begin(), last = rankedKeywordA.end(); it != last; ++it) {
        Unknown14082ffa0Functor addFunctor;
        addFunctor.vtable = DAT_142c49db8;
        addFunctor.allocator = &arArrayToPrep;
        uint32_t index = arArrayToPrep.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(addFunctor), arArrayToPrep.uiAllocSize, sizeof(const BGSKeyword*));
        addFunctor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            const BGSKeyword** slot = arArrayToPrep.GetData() + index;
            if (slot) {
                *slot = (*it).second;
            }
        }
    }
}
}   // namespace f4m_14082ffa0

// @f4 0x140831ae0
// `anonymous namespace'::KeywordStringSearchNode::AddChild   bgsaudio.cpp:160
namespace f4m_140831af0 {
class BGSKeyword;

extern char DAT_1438cc980[];       // cbuffer
extern unsigned int DAT_1438cce00; // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

// Scope guard name inferred from its use.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

private:
    uint32_t previous;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }

    unsigned int Add(const T& item)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned int index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != ~0u)
            new (static_cast<T*>(data) + index) T(item);
        return index;
    }
};

namespace
{
class KeywordStringSearchNode
{
public:
    explicit KeywordStringSearchNode(const BGSKeyword* keyword) :
        pKeyword(keyword), uiUnknown20(0) {}

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

    unsigned int AddChild(const BGSKeyword* apKeyword);

private:
    BSTArray<KeywordStringSearchNode*> children; // name inferred
    const BGSKeyword* pKeyword; // name inferred
    uint64_t uiUnknown20; // meaning unknown
};

// src: PC_PDB_2019 0x140831af0
unsigned int KeywordStringSearchNode::AddChild(const BGSKeyword* apKeyword)
{
    MemoryContextScope context(47);
    return children.Add(new KeywordStringSearchNode(apKeyword));
}
}
}   // namespace f4m_140831af0
