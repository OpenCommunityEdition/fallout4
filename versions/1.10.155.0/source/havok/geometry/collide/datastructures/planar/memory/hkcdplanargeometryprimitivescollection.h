#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
struct hkInternalClassMember;

namespace hkcdPlanarGeometryPrimitives {

template <int T>
class Collection : public hkReferencedObject {
public:
    struct Block {
        // TODO setAllocated: DEPENDENT setAllocated()
        // TODO isAllocated: DEPENDENT isAllocated()
        // TODO setFree: DEPENDENT setFree()
        // TODO isFree: DEPENDENT isFree()
        // TODO setSize: DEPENDENT setSize(DEPENDENT)
        // TODO getSize: DEPENDENT getSize()
        // TODO getPrevBlockAddress: DEPENDENT getPrevBlockAddress()
        // TODO setPrevBlockAddress: DEPENDENT setPrevBlockAddress(DEPENDENT)
        // TODO getNextBlockAddress: DEPENDENT getNextBlockAddress()
        // TODO setNextBlockAddress: DEPENDENT setNextBlockAddress(DEPENDENT)
        // TODO m_prevBlockAddr: its type differs between instantiations, such as unsigned int
        // TODO m_nextBlockAddr: its type differs between instantiations, such as unsigned int
        // TODO m_size: its type differs between instantiations, such as unsigned int
        // TODO m_endTerminator: its type differs between instantiations, such as unsigned int
    };
    static const hkClass & staticClass();
    // TODO Collection: DEPENDENT Collection(hkFinishLoadedObjectFlag)
    // TODO Collection: DEPENDENT Collection()
    // TODO blockAlloc: DEPENDENT blockAlloc(DEPENDENT &)
    // TODO blockFree: DEPENDENT blockFree(DEPENDENT, DEPENDENT)
    // TODO blockFree: DEPENDENT blockFree(DEPENDENT)
    // TODO create: DEPENDENT create(DEPENDENT)
    // TODO clear: DEPENDENT clear()
    // TODO copy: DEPENDENT copy(const hkcdPlanarGeometryPrimitives::Collection<T> &)
    // TODO expandStorage: DEPENDENT expandStorage(DEPENDENT)
    // TODO getFreeBlock: const hkcdPlanarGeometryPrimitives::Collection<28>::Block * getFreeBlock(DEPENDENT)
    // TODO accessFreeBlock: hkcdPlanarGeometryPrimitives::Collection<28>::Block * accessFreeBlock(DEPENDENT)
    // TODO computeMapIndicesAlloc: DEPENDENT computeMapIndicesAlloc(DEPENDENT, DEPENDENT &, DEPENDENT &)
    // TODO searchForSuitableBlock: DEPENDENT searchForSuitableBlock(DEPENDENT &, DEPENDENT &)
    // TODO computeMapIndicesSearch: DEPENDENT computeMapIndicesSearch(DEPENDENT, DEPENDENT &, DEPENDENT &)
    // TODO insert: DEPENDENT insert(DEPENDENT)
    // TODO remove: DEPENDENT remove(DEPENDENT, DEPENDENT, DEPENDENT)
    // TODO isPrevPhysicalBlockFree: DEPENDENT isPrevPhysicalBlockFree(DEPENDENT)
    // TODO getPrevFreePhysicalBlockSize: DEPENDENT getPrevFreePhysicalBlockSize(DEPENDENT)
    // TODO computeBlockSize: DEPENDENT computeBlockSize(DEPENDENT)
    // TODO computePayloadSize: DEPENDENT computePayloadSize(DEPENDENT)
    // TODO getNextAllocatedAddress: DEPENDENT getNextAllocatedAddress(DEPENDENT)
    // TODO getPrevAllocatedAddress: DEPENDENT getPrevAllocatedAddress(DEPENDENT)
    static const hkInternalClassMember Members[0];
    // TODO m_storage: its type differs between instantiations, such as ?
    // TODO m_primaryBitmap: its type differs between instantiations, such as unsigned int
    // TODO m_secondaryBitmaps: its type differs between instantiations, such as ?
    // TODO m_freeBlocks: its type differs between instantiations, such as ?
};

}  // namespace hkcdPlanarGeometryPrimitives
