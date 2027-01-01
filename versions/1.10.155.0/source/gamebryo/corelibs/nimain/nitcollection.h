#pragma once
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

namespace NiBSScrapAdapter {
    void *AllocateFromBSScrap(unsigned int auiSize);
    void DeallocateFromScrap(void *apMem);
}

// How the containers get their arrays. This one is for elements without constructor and destructor.
template <class T>
class NiTMallocInterface {
public:
    static T *Allocate(unsigned int uiNumElements) { return NiAlloc(T, uiNumElements); }
    static void Deallocate(T *pArray) { NiFree(pArray); }
};

template <class T>
class NiTNewInterface {
public:
    static T *Allocate(unsigned int uiNumElements) { return NiNew T[uiNumElements]; }
    static void Deallocate(T *pArray) { NiDelete[] pArray; }
};

// For short-lived arrays, from the thread's scrap heap.
template <class T>
class NiTScrapHeapInterface {
public:
    static T *Allocate(unsigned int auiNumElements) {
        return (T *)NiBSScrapAdapter::AllocateFromBSScrap(auiNumElements *sizeof(T));
    }
    static void Deallocate(T *apArray) { NiBSScrapAdapter::DeallocateFromScrap(apArray); }
};
