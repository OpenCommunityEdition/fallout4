#pragma once

template <class T> struct BSTArrayAllocatorFunctor;
namespace NVFlex { class PinnedArrayAllocator; }

namespace NVFlex {

class PinnedArrayAllocator {
public:
    typedef BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> AllocatorFunctorType;
    PinnedArrayAllocator() : pBuffer(0), uiAllocSize(0) {}
    unsigned int QAllocSize() const { return uiAllocSize; }
    bool Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize);
    bool Reallocate(unsigned int aMinNewSizeInItems, unsigned int aFrontCopyCount, unsigned int aShiftCount, unsigned int aBackCopyCount, unsigned int aElemSize);
    void Deallocate();
    const void * QBuffer() const;
    void * QBuffer() { return pBuffer; }
protected:
    ~PinnedArrayAllocator() {}
    void * pBuffer;  // 0x0
    unsigned int uiAllocSize;  // 0x8
};

}  // namespace NVFlex
