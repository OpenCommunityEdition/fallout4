#pragma once
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"

#ifdef BETAVERSION
#include "game/debug/overlay/basicoverlay.h"

class BSTArrayHeapAllocator;
class IBSTextWidget;

namespace {

class ConsoleOverlay : public BasicOverlay {
public:
    ConsoleOverlay();
    void AddLine(const char *);
protected:
    virtual void Update();
    virtual void ShowHide();
    IBSTextWidget *pText;
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol> > TextArray;
    unsigned __int64 uiLastUpdateTime;
};

}  // namespace
#endif
