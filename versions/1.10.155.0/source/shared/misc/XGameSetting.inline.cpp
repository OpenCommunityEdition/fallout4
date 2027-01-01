// The inline functions and templates of headers that the original's compiler wrote out for XGameSetting.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Setting;
class __declspec(dllexport) GameSettingCollection;

#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "shared/misc/xgamesetting.h"
#ifdef BETAVERSION
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#endif

template bool SettingCollectionMap<Setting>::Get(BSFixedString const &, Setting *&);
template void SettingCollection<Setting>::SetFileHandle(void *);
template void SettingCollection<Setting>::SetFileName(char const *);

#ifdef BETAVERSION
template unsigned int BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::Add<char const *>(char const *);
template void BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::ConstructItems<char const *>(unsigned int, unsigned int, char const *);
template unsigned int BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::Add(BSStringT<char, -1, ::DynamicMemoryManagementPol> &&);
template unsigned int BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::AddUninitialized();
#endif
