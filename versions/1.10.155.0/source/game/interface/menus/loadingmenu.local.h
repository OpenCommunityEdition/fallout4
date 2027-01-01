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

namespace `anonymous-namespace' {

class LoadScreenSortFunc {
public:
    int operator()(TESLoadScreen * const &, TESLoadScreen * const &) const;
};

struct CollectGoodLoadingScreensFunctor {
private:
    CollectGoodLoadingScreensFunctor(const `anonymous-namespace'::CollectGoodLoadingScreensFunctor &);
public:
    CollectGoodLoadingScreensFunctor(LoadingMenu *, unsigned int &, BSScrapArray<TESLoadScreen *> &, BSTArray<TESLoadScreen *, BSTArrayHeapAllocator> &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    `anonymous-namespace'::CollectGoodLoadingScreensFunctor & operator=(const `anonymous-namespace'::CollectGoodLoadingScreensFunctor &);
public:
    LoadingMenu * pLoad;  // 0x0
    unsigned int & rNumNonDefaultScreens;  // 0x8
    BSScrapArray<TESLoadScreen *> & rArtScreensA;  // 0x10
    BSTArray<TESLoadScreen *, BSTArrayHeapAllocator> & rValidScreensA;  // 0x18
    unsigned int uiArtNonDefault;  // 0x20
};

}  // namespace `anonymous-namespace'
