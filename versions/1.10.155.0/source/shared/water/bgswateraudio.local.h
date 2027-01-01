#pragma once
#include "bscore/bscoretypes.h"

class BSSoundHandle;
class BSTArrayHeapAllocator;
class NiNode;
class TESForm;
template <class T, class U> class BSTArray;

namespace {

struct SoundIDReleaseFunc {
private:
    SoundIDReleaseFunc(const SoundIDReleaseFunc &);
public:
    SoundIDReleaseFunc();
    BSContainer::ForEachResult operator()(BSSoundHandle &);
    void operator()(NiNode *, BSTArray<BSSoundHandle, BSTArrayHeapAllocator> *);
private:
    SoundIDReleaseFunc & operator=(const SoundIDReleaseFunc &);
};

struct UnderwaterCategoryManipulator {
    UnderwaterCategoryManipulator(bool);
    BSContainer::ForEachResult operator()(TESForm *) const;
private:
    bool bMute;  // 0x0
};

}  // namespace
