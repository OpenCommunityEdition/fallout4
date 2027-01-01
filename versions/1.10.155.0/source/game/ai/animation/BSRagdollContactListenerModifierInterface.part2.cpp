#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140f9d560
// BSTArray<`anonymous namespace'::ContactListenerData,BSTSmallArrayHeapAllocator<1760> >::ConditionalRemove<<lambda_fc862017817b60e70c7ccb610d65d68a> >   bstarray.h:614
namespace f4m_140f9d570 {
// src: PDB 1.10.155 (function name, parameter names; class, member and method names, iterator and array layouts)

class bhkPhysicsSystem;
class NiAVObject;

// Private stand-ins until include/ has the types.

namespace
{
// src: PDB 1.10.155 (the size, 0x58)
struct ContactListenerData
{
    uint8_t unknown000[0x58];
};
}

// src: PDB 1.10.155 (members; QBuffer): the buffer is the allocator's own storage while uiUsingInternalBuffer is set,
// else the heap block it points to
class BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aOther) const { return pCurrent != aOther.pCurrent; }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor and dereference with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }

    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }

    BSTArrayIterator operator+(unsigned int aIndex) const
    {
        return BSTArrayIterator(const_cast<T*>(this->pCurrent) + aIndex);
    }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end and GetIndex with
// their parameters); an empty array gives a null iterator
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }

    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    unsigned int GetIndex(BSTArrayIterator<T> aWhere)
    {
        return static_cast<unsigned int>(&*aWhere - static_cast<T*>(this->QBuffer()));
    }

    void BSTArray_Remove(unsigned int aiIndex, unsigned int aiHowMany);  // Remove (src: PDB 1.10.155)
    void BSTArray_RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);  // RemoveFast (src: PDB 1.10.155)
};

struct BSTScrapSetNode
{
    bhkPhysicsSystem* values[6];
    BSTScrapSetNode* children[7];
    unsigned int count;
    uint32_t unknown06c;
};

// The nested functor the scrap set walk calls for each physics system (src: PDB 1.10.155 for its
// out-of-line call operator at the placeholder address, and for the captures its construction stores)
struct ScrapSetWalkFunctor
{
    bool& releasedRagdoll;
    bool& bshouldDelete;
    ContactListenerData& data;
    NiAVObject* ap3d;

    int lambda_b0481963_op_call(bhkPhysicsSystem* apPhysicsSystem);  // its call operator (src: PDB 1.10.155)
};

int BSTBTreePolicy_IterateNode(BSTScrapSetNode* apNode, ScrapSetWalkFunctor*& aFunctor);  // IterateNode (src: PDB 1.10.155)

struct BSTScrapSet
{
    void ForEach(ScrapSetWalkFunctor& aFunctor) const
    {
        ScrapSetWalkFunctor* pFunctor = &aFunctor;
        BSTScrapSetNode* node = pRootNode;
        if (node == 0 || node->count == 0)
            return;

        unsigned int count = node->count;
        BSTScrapSetNode** entry = node->children;
        bhkPhysicsSystem** value = node->values;
        do
        {
            if (*entry != 0 && BSTBTreePolicy_IterateNode(*entry, pFunctor) != 1)
                return;
            if (pFunctor->lambda_b0481963_op_call(*value) != 1)
                return;
            ++entry;
            ++value;
        }
        while (--count != 0);

        if (*entry != 0)
            BSTBTreePolicy_IterateNode(*entry, pFunctor);
    }

    uint8_t unknown000[0x10];
    BSTScrapSetNode* pRootNode;
};

// src: PDB 1.10.155 (the captures, in offset order)
struct ReleaseRagdollFunctor
{
    bool& releasedRagdoll;
    BSTScrapSet& physicsSystemSet;
    NiAVObject* ap3d;

    bool operator()(ContactListenerData& aData, bool& bshouldDelete) const
    {
        ScrapSetWalkFunctor functor = { releasedRagdoll, bshouldDelete, aData, ap3d };
        physicsSystemSet.ForEach(functor);
        return !bshouldDelete;
    }
};

// src: PC_PDB_2019 0x140f9d570
void BSTArray_ConditionalRemove(BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760>>* apArray,
                   const ReleaseRagdollFunctor& aFunctor,
                   bool abRemoveFast)
{
    BSTArrayIterator<ContactListenerData> it = apArray->begin();
    int bContinue = 1;  // Q14: holds the functor's continuation result, kept for the bytes (the PDB lists no such local); 566 B with it, 493 B without
    while (it != apArray->end() && bContinue == 1)
    {
        bool bshouldDelete = false;
        bContinue = aFunctor(*it, bshouldDelete);
        if (bshouldDelete)
        {
            if (abRemoveFast)
            {
                unsigned int index = apArray->GetIndex(it);  // Q14: holds the element index for the removal call and the iterator reset, kept for the bytes (the PDB lists no such local); 566 B with both index locals, 631 B with the index inlined
                apArray->BSTArray_RemoveFast(index, 1);
                if (apArray->QEmpty())
                    it = apArray->end();
                else
                    it = apArray->begin() + index;
            }
            else
            {
                unsigned int index = apArray->GetIndex(it);  // Q14: holds the element index for the removal call and the iterator reset, kept for the bytes (the PDB lists no such local); 566 B with both index locals, 631 B with the index inlined
                apArray->BSTArray_Remove(index, 1);
                if (apArray->QEmpty())
                    it = apArray->end();
                else
                    it = apArray->begin() + index;
            }
        }
        else
        {
            ++it;
        }
    }
}
}   // namespace f4m_140f9d570

// @f4 0x140fa0220
// BSTArray<`anonymous namespace'::ContactListenerData,BSTSmallArrayHeapAllocator<1760> >::RemoveAt   bstarray.inl:1076
namespace f4m_140fa0230 {
// src: PDB 1.10.155 (function name, parameter name; class, member, method and parameter names, layouts)

// Private stand-ins until include/ has the types.

namespace
{
// src: PDB 1.10.155 (the size, 0x58)
struct ContactListenerData
{
    uint8_t unknown000[0x58];
};
}

// src: PDB 1.10.155 (members; QBuffer): the buffer is the allocator's own storage while uiUsingInternalBuffer is set,
// else the heap block it points to
class BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy constructor
// member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor and dereference with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, end, GetIndex, Remove and RemoveAt with
// their parameters); the inline members with their bodies as the template defines them; an empty array gives a null
// iterator
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    unsigned int GetIndex(BSTArrayIterator<T> aWhere)
    {
        return static_cast<unsigned int>(&*aWhere - static_cast<T*>(this->QBuffer()));
    }

    void BSTArray_Remove(unsigned int aiIndex, unsigned int aiHowMany);  // Remove (src: PDB 1.10.155)

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere);
};

// src: PDB 1.10.155
template <>
BSTArrayIterator<ContactListenerData> BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >::RemoveAt(
    BSTArrayIterator<ContactListenerData> aWhere)
{
    const unsigned int uiIndex = GetIndex(aWhere);
    BSTArray_Remove(uiIndex, 1);  // Remove
    if (QEmpty())
        return end();
    return BSTArrayIterator<ContactListenerData>(static_cast<ContactListenerData*>(QBuffer()) + uiIndex);
}
}   // namespace f4m_140fa0230

// @f4 0x140fa02c0
// BSTArray<`anonymous namespace'::ContactListenerData,BSTSmallArrayHeapAllocator<1760> >::RemoveFast   bstarray.inl:1121
namespace f4m_140fa02d0 {
// src: PDB 1.10.155 (function name, parameter name; class, member, method and parameter names, layouts)

// Private stand-ins until include/ has the types.

namespace
{
// src: PDB 1.10.155 (the size, 0x58)
struct ContactListenerData
{
    uint8_t unknown000[0x58];
};
}

// src: PDB 1.10.155 (members; QBuffer): the buffer is the allocator's own storage while uiUsingInternalBuffer is set,
// else the heap block it points to
class BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy constructor
// member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor and dereference with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, end, GetIndex and the two RemoveFast
// with their parameters); the inline members with their bodies as the template defines them; an empty array gives a null
// iterator
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    unsigned int GetIndex(BSTArrayIterator<T> aWhere)
    {
        return static_cast<unsigned int>(&*aWhere - static_cast<T*>(this->QBuffer()));
    }

    void BSTArray_RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);  // RemoveFast (src: PDB 1.10.155)

    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};

// src: PDB 1.10.155
template <>
BSTArrayIterator<ContactListenerData> BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >::RemoveFast(
    BSTArrayIterator<ContactListenerData> aWhere)
{
    const unsigned int uiIndex = GetIndex(aWhere);
    BSTArray_RemoveFast(uiIndex, 1);  // RemoveFast
    if (QEmpty())
        return end();
    return BSTArrayIterator<ContactListenerData>(static_cast<ContactListenerData*>(QBuffer()) + uiIndex);
}
}   // namespace f4m_140fa02d0
