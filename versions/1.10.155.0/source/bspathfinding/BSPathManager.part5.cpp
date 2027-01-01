#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <windows.h>
#include "BSReadWriteLock.h"
#include "BSNonReentrantSpinLock.h"
#include <stdint.h>
#include <new>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <string.h>
#include <Windows.h>
#include <xlocale>

// @f4 0x1424abb60
// BSTArray<BSActorPathingMessage,BSTSmallArrayHeapAllocator<24> >::Remove   bstarray.inl:1040
namespace f4m_1424abb70 {
// BSTSmallArrayHeapAllocatorCore::<unnamed_type_Buffer>  // src: PDB 1.10.155
union SmallArrayBuffer {
    unsigned char InternalA[8];
    void* pExternal;
};

// BSTSmallArrayHeapAllocatorCore  // src: PDB 1.10.155
struct SmallArrayCore {
    uint32_t uiUsingInternalBuffer;
    SmallArrayBuffer Buffer;
};

// BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24>>  // src: PDB 1.10.155
struct BSTArray_BSActorPathingMessage {
    SmallArrayCore Core;
    char pad[0x10];
    BSTArrayBase Base;
};

extern "C" {
// BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24>>::DestructItems  // src: PDB 1.10.155
void BSTArray_DestructItems_2(BSTArray_BSActorPathingMessage* pThis, uint32_t aiIndex, uint32_t aiHowMany);
}

// BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24>>::Remove  // src: PDB 1.10.155
void BSTArray_Remove(BSTArray_BSActorPathingMessage* pThis, uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t iSize = pThis->Base.size;
    if (aiHowMany == iSize) {
        void* pBuffer;
        if (pThis->Core.uiUsingInternalBuffer & 0x80000000)
            pBuffer = (void*)&pThis->Core.Buffer;
        else
            pBuffer = pThis->Core.Buffer.pExternal;

        if (pBuffer != nullptr) {
            BSTArray_DestructItems_2(pThis, 0, iSize);
            pThis->Base.size = 0;
        }
    } else {
        BSTArray_DestructItems_2(pThis, aiIndex, aiHowMany);
        uint32_t count = pThis->Base.size - aiIndex - aiHowMany;
        unsigned __int64 pExternal;
        if (pThis->Core.uiUsingInternalBuffer & 0x80000000)
            pExternal = reinterpret_cast<unsigned __int64>(&pThis->Core.Buffer);
        else
            pExternal = reinterpret_cast<unsigned __int64>(pThis->Core.Buffer.pExternal);

        pThis->Base.MoveItems(reinterpret_cast<void*>(pExternal), aiIndex, aiIndex + aiHowMany, count, 0x18u);
        pThis->Base.size -= aiHowMany;
    }
}
}   // namespace f4m_1424abb70
