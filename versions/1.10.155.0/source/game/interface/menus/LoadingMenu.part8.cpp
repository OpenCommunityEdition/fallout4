#include "f4_common.h"
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include <limits.h>

// @f4 0x1412989d0
// LoadingMenu::PopulateLoadScreens   loadingmenu.cpp:638
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1412989e0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS


class TESLoadScreen;
class BGSLocation;
struct PlayerCharacter
{
    char playerState[0xcc8];
    BGSLocation* pCurrentLocation;
};
template <class T> struct SingletonStorage
{
    T* instance;
    T* Get() const { return instance; }
};
extern SingletonStorage<PlayerCharacter> pPlayer;

template <class T, class Allocator> struct ScreenArray : BSTArray<T, Allocator>
{
    using BSTArrayBase::size;
    struct Iterator
    {
        T* current;
        Iterator(T* p) : current(p) {}
        T& operator*() const { return *current; }
        bool operator!=(const Iterator& next) const { return current != next.current; }
        void operator++() { ++current; }
    };
    bool empty() const { return size == 0; }
    Iterator begin() const { return Iterator(empty() ? 0 : entries()); }
    Iterator end() const { return Iterator(empty() ? 0 : entries() + size); }
    T* entries() const { return static_cast<T*>(this->data); }
    void clear()
    {
        if (this->data)
        {
            this->Deallocate();
            size = 0;
        }
    }
    ~ScreenArray() { clear(); }
};
typedef ScreenArray<TESLoadScreen*, BSTArrayHeapAllocator> Screens;
typedef ScreenArray<TESLoadScreen*, BSScrapArrayAllocator> ScrapScreens;
struct TESDataHandler
{
    char formArraysBeforeScreens[0x848];
    ScreenArray<TESForm*, BSTArrayHeapAllocator> loadScreens;
};
extern TESDataHandler* DAT_1458cf080;
class LoadingMenu
{
    char menuBase[0xe0];
    BGSLocation* pLoadLocation;
    TESLoadScreen* pArtScreen;
    char Upgrader[16];
    Screens ValidScreensA;
    void* hForegroundModel;
    class NiAVObject* pZoomTarget;
    char LUT[112];
    unsigned uiNumNonDefaultScreens;
    char modelState[212];
    bool bLoadingIntoInterior;
    char controls[7];
    bool bLoadScreenShown;

  protected:
    void PopulateLoadScreens();
};
struct CollectGoodLoadingScreensFunctor
{
    LoadingMenu* menu;
    unsigned* nonDefaultScreens;
    ScrapScreens* artScreens;
    Screens* validScreens;
    unsigned nonDefaultArtScreens;
};
class LoadScreenSortFunc
{
};
class Main
{
public:
    void* methods;
    char sortedVisibleHighActorsA[24];
    unsigned uiLocalMapRenderDelay;
    bool bQuitGame, bResetGame;
};
extern Main* appMain;

class TESLoadScreen : public TESForm
{
public:
    struct LoadNIFData { TESForm* pForm; };
    class TESConditionItem* Conditions;
    LoadNIFData* pLoadNIFData;

    bool CanDisplay() const;
    bool IsDefaultLoadScreen() const;
    bool HasArt() const { return pLoadNIFData && pLoadNIFData->pForm; }
    bool ShowOnReset() const { return ((iFormFlags >> 10) & 1) != 0; }
};

template<class Allocator>
static __forceinline void AppendScreen(ScreenArray<TESLoadScreen*, Allocator>& screens, TESLoadScreen* screen)
{
    BSTArrayAllocatorFunctor<Allocator> allocator(&screens);
    unsigned index = screens.AddUninitialized(allocator, screens.capacity, sizeof(screen));
    if (index != UINT_MAX)
    {
        TESLoadScreen** slot = screens.entries() + index;
        if (slot)
            *slot = screen;
    }
}

namespace BSContainer { enum ForEachResult : int { Stop, Continue }; }
// The loop passes the collector first and tests the full return code for zero.
// @f4-second-body 0x14129b7c0
BSContainer::ForEachResult CollectGoodLoadingScreensFunctor_op_call(CollectGoodLoadingScreensFunctor* self, TESForm* apForm)
{
    TESLoadScreen* screen = static_cast<TESLoadScreen*>(apForm);
    if (appMain->bResetGame ? screen->ShowOnReset() : screen->CanDisplay())
    {
        if (!screen->IsDefaultLoadScreen())
        {
            ++*self->nonDefaultScreens;
            if (screen->HasArt())
            {
                AppendScreen(*self->artScreens, screen);
                ++self->nonDefaultArtScreens;
            }
        }
        else if (screen->HasArt())
        {
            AppendScreen(*self->artScreens, screen);
        }
        AppendScreen(*self->validScreens, screen);
    }
    return BSContainer::Continue;
}

extern unsigned ArrayPartitionRecursive(BSTArray<TESLoadScreen*, BSTArrayHeapAllocator>&, const LoadScreenSortFunc&, unsigned, unsigned);
extern void ArrayQuickSortRecursive(BSTArray<TESLoadScreen*, BSTArrayHeapAllocator>&, const LoadScreenSortFunc&, unsigned, unsigned);
extern unsigned ArrayPartitionRecursive_2(BSTArray<TESLoadScreen*, BSScrapArrayAllocator>&, const LoadScreenSortFunc&, unsigned, unsigned);
extern void ArrayQuickSortRecursive_2(BSTArray<TESLoadScreen*, BSScrapArrayAllocator>&, const LoadScreenSortFunc&, unsigned, unsigned);
namespace BSRandom
{
unsigned UnsignedInt(unsigned aMax);
}
extern bool RemoveFirstEqual(BSTArray<TESLoadScreen*, BSTArrayHeapAllocator>&, TESLoadScreen* const&);

static inline void sortScreens(Screens& screens, LoadScreenSortFunc& sortFunc)
{
    if (screens.size > 1)
    {
        unsigned high = screens.size - 1;
        if (high)
        {
            unsigned pivot = ArrayPartitionRecursive(screens, sortFunc, 0, high);
            if (pivot)
                ArrayQuickSortRecursive(screens, sortFunc, 0, pivot - 1);
            if (pivot < screens.size - 1)
                ArrayQuickSortRecursive(screens, sortFunc, pivot + 1, high);
        }
    }
}
static inline void sortScreens(ScrapScreens& screens, LoadScreenSortFunc& sortFunc)
{
    if (screens.size > 1)
    {
        unsigned high = screens.size - 1;
        if (high)
        {
            unsigned pivot = ArrayPartitionRecursive_2(screens, sortFunc, 0, high);
            if (pivot)
                ArrayQuickSortRecursive_2(screens, sortFunc, 0, pivot - 1);
            if (pivot < screens.size - 1)
                ArrayQuickSortRecursive_2(screens, sortFunc, pivot + 1, high);
        }
    }
}

// src: PC_PDB_2019 0x1412989e0
void LoadingMenu::PopulateLoadScreens()
{
    if (bLoadingIntoInterior)
        return;
    BGSLocation* savedLocation = 0;
    if (pPlayer.Get())
    {
        savedLocation = pPlayer.Get()->pCurrentLocation;
        pPlayer.Get()->pCurrentLocation = pLoadLocation;
    }
    pArtScreen = 0;
    ValidScreensA.clear();
    ScrapScreens artscreensA;
    CollectGoodLoadingScreensFunctor func = {this, &uiNumNonDefaultScreens, &artscreensA, &ValidScreensA, 0};
    const ScreenArray<TESForm*, BSTArrayHeapAllocator>& forms = DAT_1458cf080->loadScreens;
    for (TESForm* form : forms)
    {
        if (form && !CollectGoodLoadingScreensFunctor_op_call(&func, form))
            break;
    }
    unsigned nonDefaultArt = func.nonDefaultArtScreens;
    LoadScreenSortFunc sortFunc;
    sortScreens(ValidScreensA, sortFunc);
    sortScreens(artscreensA, sortFunc);
    if (artscreensA.size)
    {
        unsigned count = nonDefaultArt ? nonDefaultArt : artscreensA.size;
        TESLoadScreen* screen = static_cast<TESLoadScreen**>(artscreensA.data)[BSRandom::UnsignedInt(count)];
        if (screen && !bLoadScreenShown)
        {
            pArtScreen = screen;
            RemoveFirstEqual(ValidScreensA, pArtScreen);
        }
    }
    if (pPlayer.Get())
        pPlayer.Get()->pCurrentLocation = savedLocation;
}
}   // namespace f4m_1412989e0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
