// The inline functions and templates of headers that the original's compiler wrote out for HUDModes.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) HUDModeInitParams;
class __declspec(dllexport) HUDModeType;

#include "bscore/bstarray.h"
#include "game/interface/hud/hudmodes.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

template HUDModeType && std::move<HUDModeType &>(HUDModeType &);
template BSTArray<HUDModeType, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<HUDModeType, BSTArrayHeapAllocator>::BSTArray();
template unsigned int BSTArray<HUDModeType, BSTArrayHeapAllocator>::Add(HUDModeType &&);
template unsigned int BSTArray<HUDModeType, BSTArrayHeapAllocator>::AddUninitialized();
template HUDModeType const & BSTArray<HUDModeType, BSTArrayHeapAllocator>::GetLast() const;
template bool BSTArray<HUDModeType, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<HUDModeType, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);

#ifdef BETAVERSION
template HUDModeType const & mustDerefHelper::mustDerefT<HUDModeType>(HUDModeType const *, char const *);
#endif
