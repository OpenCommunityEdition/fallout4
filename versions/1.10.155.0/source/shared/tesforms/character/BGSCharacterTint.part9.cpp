#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1402a9da0
// BGSCharacterTint::Template::Group::~Group
namespace f4m_1402a9db0 {
// src: PC_PDB_2019 0x1402a9db0
// BGSCharacterTint::Template::Group::~Group() (Shared/TESForms/Character/BGSCharacterTint.cpp): frees the entry list,
// then the localized name.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: symbol map (~BSFixedStringCS is bound)
class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    const char* data;
};

// src: PC_PDB_2019 (BGSLocalizedString)
class BGSLocalizedString
{
public:
    BSFixedStringCS kString;
};

// src: PC_PDB_2019 (BGSCharacterTint)
class BGSCharacterTint
{
public:
    class Template
    {
    public:
        class Entry;

        // src: PC_PDB_2019 (BGSCharacterTint::Template::Group)
        class Group
        {
        public:
            ~Group();

            BGSLocalizedString Name;                                    // 00
            unsigned int ID;                                            // 08
            unsigned int ChargenIndex;                                  // 0c
            BSTArray<Entry*, BSTArrayHeapAllocator> EntriesA;           // 10
        };
    };
};

BGSCharacterTint::Template::Group::~Group()
{
}
}   // namespace f4m_1402a9db0

// @f4 0x1402aa100
// BSContainer::ArrayElementDeleter<BGSCharacterTint::Template::Group>::operator()   bstarrayalg.h:114
namespace f4m_1402aa110 {
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apFence);

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    const char* pData;
};

class BGSLocalizedString : public BSFixedStringCS
{
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };

    template <class T>
    struct ArrayElementDeleter
    {
        ForEachResult operator()(T* apThing);
    };
}

namespace BGSCharacterTint
{
    class Template
    {
    public:
        class Entry;

        class Group
        {
        public:
            static void operator delete(void* apMemory)
            {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(apMemory, false);
            }

            BGSLocalizedString Name;
            unsigned int ID;
            unsigned int ChargenIndex;
            BSTArray<Entry*> EntriesA;
        };
    };
}

// src: PC_PDB_2019 0x1402aa110
template <>
BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BGSCharacterTint::Template::Group>::operator()(BGSCharacterTint::Template::Group* apThing)
{
    delete apThing;
    return kContinue;
}
}   // namespace f4m_1402aa110
