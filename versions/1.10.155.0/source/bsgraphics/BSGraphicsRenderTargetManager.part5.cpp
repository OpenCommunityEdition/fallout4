// @f4 0x141d33d80
// BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *,BSTArrayHeapAllocator>::ForEach<<lambda_ee2d7e17ed611ea2e99a1f60a5e77184> >   bstarray.h:700
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

namespace BSGraphics
{
// The description of a depth-stencil target; two targets are the same when every field is.
struct DepthStencilTargetProperties
{
    unsigned int uiWidth;          // 0x00
    unsigned int uiHeight;         // 0x04
    unsigned int uiArraySize;      // 0x08
    unsigned int uiMipLevel;       // 0x0C
    unsigned int uiDepthFormat;    // 0x10
    bool bStencil;                 // 0x14
    bool bUseTextureArray;         // 0x15
    bool bReadOnly;                // 0x16
    bool bCreateSRV;               // 0x17

    bool operator==(const DepthStencilTargetProperties& arOther) const
    {
        return uiWidth == arOther.uiWidth && uiHeight == arOther.uiHeight && uiArraySize == arOther.uiArraySize
            && uiMipLevel == arOther.uiMipLevel && uiDepthFormat == arOther.uiDepthFormat && bStencil == arOther.bStencil
            && bUseTextureArray == arOther.bUseTextureArray && bReadOnly == arOther.bReadOnly && bCreateSRV == arOther.bCreateSRV;
    }
};

class RenderTargetManager
{
public:
    template <class P>
    struct TTargetHandles
    {
        P Properties;  // 0x00
    };
};
}

typedef BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> DepthStencilHandles;

template <>
class BSTArray<DepthStencilHandles*, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(DepthStencilHandles** apItem) : pItem(apItem) {}
        DepthStencilHandles*& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }

        DepthStencilHandles** pItem;
    };

    iterator BSTArray_begin();  // begin
    iterator BSTArray_end();  // end

    // ForEach with the lambda of the depth-stencil target lookup.
    BSContainer::ForEachResult BSTArray_ForEach(const struct FindDepthStencilTarget& functor);
};

// Finds the handles whose properties equal the requested ones.
struct FindDepthStencilTarget
{
    BSContainer::ForEachResult operator()(DepthStencilHandles* apHandles) const
    {
        if (apHandles->Properties == *pProperties)
        {
            *ppFound = apHandles;
            return BSContainer::FER_STOP;
        }
        return BSContainer::FER_CONTINUE;
    }

    const BSGraphics::DepthStencilTargetProperties* pProperties;  // 0x00
    DepthStencilHandles** ppFound;                                // 0x08
};

// src: PC_PDB_2019 0x141d33d90
BSContainer::ForEachResult BSTArray<DepthStencilHandles*, BSTArrayHeapAllocator>::BSTArray_ForEach(const FindDepthStencilTarget& functor)
{
    BSTArray& rkArray = *this;
    const iterator itBegin = rkArray.BSTArray_begin();
    const iterator itEnd = rkArray.BSTArray_end();
    for (iterator it = itBegin; it != itEnd; ++it)
    {
        if (functor(*it) == BSContainer::FER_STOP)
            return BSContainer::FER_STOP;
    }
    return BSContainer::FER_CONTINUE;
}
