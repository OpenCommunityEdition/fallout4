#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
namespace hkcdPlanarGeometryPrimitives { template <int FREE_LIST_BITS> class Collection; }

namespace hkcdPlanarGeometryPrimitives {

template <int FREE_LIST_BITS>
class Collection : public hkReferencedObject {
public:
    struct Block {
        void setAllocated();
        int isAllocated() const;
        void setFree();
        int isFree() const;
        void setSize(int);
        unsigned int getSize() const;
        unsigned int getPrevBlockAddress() const;
        void setPrevBlockAddress(unsigned int);
        unsigned int getNextBlockAddress() const;
        void setNextBlockAddress(unsigned int);
        unsigned int m_prevBlockAddr;
        unsigned int m_nextBlockAddr;
        unsigned int m_size;
        unsigned int m_endTerminator;
    };
    static const hkClass &staticClass();
    Collection(hkFinishLoadedObjectFlag);
    Collection();
    unsigned int blockAlloc(unsigned int &);
    void blockFree(unsigned int, unsigned int);
    void blockFree(unsigned int);
    void create(int);
    void clear();
    void copy(const hkcdPlanarGeometryPrimitives::Collection<FREE_LIST_BITS> &);
    void expandStorage(unsigned int);
protected:
    const hkcdPlanarGeometryPrimitives::Collection<28>::Block *getFreeBlock(unsigned int) const;
    hkcdPlanarGeometryPrimitives::Collection<28>::Block *accessFreeBlock(unsigned int);
    void computeMapIndicesAlloc(unsigned int, unsigned int &, unsigned int &) const;
    unsigned int searchForSuitableBlock(unsigned int &, unsigned int &) const;
    void computeMapIndicesSearch(unsigned int, unsigned int &, unsigned int &) const;
    void insert(unsigned int);
    void remove(unsigned int, unsigned int, unsigned int);
    int isPrevPhysicalBlockFree(unsigned int) const;
    unsigned int getPrevFreePhysicalBlockSize(unsigned int) const;
    unsigned int computeBlockSize(unsigned int) const;
    unsigned int computePayloadSize(unsigned int) const;
    unsigned int getNextAllocatedAddress(unsigned int) const;
    unsigned int getPrevAllocatedAddress(int) const;
public:
    static const hkInternalClassMember Members[];
protected:
    hkArray<int, hkContainerHeapAllocator> m_storage;
    unsigned int m_primaryBitmap;
    unsigned int m_secondaryBitmaps[26];
    unsigned int m_freeBlocks[26][32];
};

}  // namespace hkcdPlanarGeometryPrimitives
