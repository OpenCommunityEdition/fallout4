#pragma once
#include "bscore/bscoretypes.h"

class BSTArrayHeapAllocator;
class LoadingMenu;
class TESForm;
class TESLoadScreen;
template <class T, class U> class BSTArray;
template <class T> class BSScrapArray;

namespace nsLoadingMenu {

enum SWF_CODE_FUNCS {
    SCF_REQUEST_LOADING_TEXT,
};

}  // namespace nsLoadingMenu

namespace {

class LoadScreenSortFunc {
public:
    int operator()(TESLoadScreen *const &, TESLoadScreen *const &) const;
};

struct CollectGoodLoadingScreensFunctor {
private:
    CollectGoodLoadingScreensFunctor(const CollectGoodLoadingScreensFunctor &);
public:
    CollectGoodLoadingScreensFunctor(LoadingMenu *, unsigned int &, BSScrapArray<TESLoadScreen *> &,
                                     BSTArray<TESLoadScreen *, BSTArrayHeapAllocator> &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    CollectGoodLoadingScreensFunctor & operator=(const CollectGoodLoadingScreensFunctor &);
public:
    LoadingMenu *pLoad;
    unsigned int &rNumNonDefaultScreens;
    BSScrapArray<TESLoadScreen *> &rArtScreensA;
    BSTArray<TESLoadScreen *, BSTArrayHeapAllocator> &rValidScreensA;
    unsigned int uiArtNonDefault;
};

}  // namespace
