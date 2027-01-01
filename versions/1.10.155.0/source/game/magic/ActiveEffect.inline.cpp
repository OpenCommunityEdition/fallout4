// The inline functions and templates of headers that the original's compiler wrote out for ActiveEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) MagicItem;
class __declspec(dllexport) EffectSetting;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicitem.h"

template BSScrapArray<unsigned short>::BSScrapArray(unsigned int);
template BSTArray<unsigned short, BSScrapArrayAllocator>::BSTArray(unsigned int);
template unsigned int BSTArray<unsigned short, BSScrapArrayAllocator>::Add(unsigned short &&);
template bool BSTArray<unsigned short, BSScrapArrayAllocator>::InitialReserve(unsigned int);
