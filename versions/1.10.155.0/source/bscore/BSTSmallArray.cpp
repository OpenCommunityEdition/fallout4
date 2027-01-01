#include "bscore/bstsmallarray.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.h"

bool BSTSmallArrayHeapAllocatorCore::Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize,
    unsigned int auiActualInternalBufferSize) {
    bool bsuccess = true;
    if (auiMinNewSize * auiElemSize <= auiActualInternalBufferSize) {
        uiAllocSize = auiActualInternalBufferSize / auiElemSize;
    } else {
        unsigned int uiallocItems = (16 + auiElemSize - 1) / auiElemSize;
        if (auiMinNewSize > uiallocItems)
            uiallocItems = auiMinNewSize;
        unsigned int uiallocBytes = uiallocItems * auiElemSize;
        void *pBuffer = ourMalloc(uiallocBytes);
        Buffer.pExternal = pBuffer;
        if (pBuffer) {
            uiAllocSize = uiallocItems;
            uiUsingInternalBuffer = 0;
        } else {
            bsuccess = false;
        }
    }
    return bsuccess;
}
