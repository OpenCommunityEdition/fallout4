#pragma once
#include "bsaudio/bsisounddescriptor.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bstarray.h"

class BSTArrayHeapAllocator;
struct BSMultisoundComponent;
template <class T> class BSScrapArray;

struct BSMultisoundComponent {
    BSMultisoundComponent() : bInitialized(false) {}
    BSISoundDescriptor::Resolution Res;  // 0x0
    BSSoundHandle Hndl;  // 0x58
    bool bInitialized;  // 0x60
};

class BSMultisound {
public:
    BSMultisound(const BSScrapArray<BSISoundDescriptor::Resolution> & arResolutionA, float afDist, unsigned int auiUsageFlags);
    unsigned int QMasterID() const;
    void GetForwardingList(unsigned int auiMultisoundID, BSScrapArray<unsigned int> & arList) const;
    bool Update(float afDistance);
private:
    static const unsigned int uiMaxActiveComponentsC;
    BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator> ComponentA;  // 0x0
    unsigned int uiMasterIndex;  // 0x18
    unsigned int uiUsageFlags;  // 0x1c
};
