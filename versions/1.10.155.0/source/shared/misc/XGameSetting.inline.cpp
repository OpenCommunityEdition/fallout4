// The inline functions and templates of headers that the original's compiler wrote out for XGameSetting.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Setting;

#include "bsmain/setting.h"
#include "bssystem/bsfixedstring.h"

template bool SettingCollectionMap<Setting>::Get(BSFixedString const &, Setting *&);
template void SettingCollection<Setting>::SetFileHandle(void *);
template void SettingCollection<Setting>::SetFileName(char const *);
