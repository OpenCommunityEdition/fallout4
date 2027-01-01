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
        void setSize(int size);
        unsigned int getSize() const;
        unsigned int getPrevBlockAddress() const;
        void setPrevBlockAddress(unsigned int address);
        unsigned int getNextBlockAddress() const;
        void setNextBlockAddress(unsigned int address);
        unsigned int m_prevBlockAddr;
        unsigned int m_nextBlockAddr;
        unsigned int m_size;
        unsigned int m_endTerminator;
    };
    static const hkClass &staticClass();
    Collection(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_storage(flag) {}
    Collection() {}
    unsigned int blockAlloc(unsigned int &size);
    void blockFree(unsigned int address, unsigned int payloadSize);
    void blockFree(unsigned int address);
    void create(int);
    void clear();
    void copy(const hkcdPlanarGeometryPrimitives::Collection<FREE_LIST_BITS> &);
    void expandStorage(unsigned int);
protected:
    const Block *getFreeBlock(unsigned int address) const;
    Block *accessFreeBlock(unsigned int address);
    void computeMapIndicesAlloc(unsigned int size, unsigned int &primaryIndex, unsigned int &secondaryIndex) const;
    unsigned int searchForSuitableBlock(unsigned int &primaryIndex, unsigned int &secondaryIndex) const;
    void computeMapIndicesSearch(unsigned int size, unsigned int &primaryIndex, unsigned int &secondaryIndex) const;
    void insert(unsigned int address);
    void remove(unsigned int address, unsigned int primaryIndex, unsigned int secondaryIndex);
    int isPrevPhysicalBlockFree(unsigned int address) const;
    unsigned int getPrevFreePhysicalBlockSize(unsigned int address) const;
    unsigned int computeBlockSize(unsigned int address) const;
    unsigned int computePayloadSize(unsigned int address) const;
    unsigned int getNextAllocatedAddress(unsigned int address) const;
    unsigned int getPrevAllocatedAddress(int address) const;
public:
    static const hkInternalClassMember Members[];
protected:
    hkArray<int, hkContainerHeapAllocator> m_storage;
    unsigned int m_primaryBitmap;
    unsigned int m_secondaryBitmaps[26];
    unsigned int m_freeBlocks[26][32];
};

}  // namespace hkcdPlanarGeometryPrimitives

#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryprimitivescollection.inl"
