// The inline functions and templates of headers that the original's compiler wrote out for EffectItem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) EffectItemData;
class __declspec(dllexport) EffectItem;
class __declspec(dllexport) EffectSetting;
class __declspec(dllexport) TESFullName;
class __declspec(dllexport) TESGlobal;
class __declspec(dllexport) ActorValueInfo;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsstring.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/ai/actorvalue.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectitem.local.h"
#include "shared/magic/effectsetting.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/tesglobal.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool TESFile::GetChunkDataStruct<EFFECT_ITEM_PRE_22>(EFFECT_ITEM_PRE_22 &);
template bool TESFile::GetChunkDataStruct<EffectItemData>(EffectItemData &);
template bool BGSLoadGameBuffer::LoadFormID<EffectSetting>(EffectSetting *&);
template void ReplaceTagsWithText<EffectItemReplaceTagsFunc>(BSStringT<char, -1, ::DynamicMemoryManagementPol> &, EffectItemReplaceTagsFunc &);
template BSStringT<char, -1, ::DynamicMemoryManagementPol>::BSStringT();
template DynamicMemoryManagementPol<char, -1>::DynamicMemoryManagementPol();
template SettingT<GameSettingCollection>::SettingT(char const *, char const *);
template BSStringT<char, -1, ::DynamicMemoryManagementPol>::~BSStringT();
template DynamicMemoryManagementPol<char, -1>::~DynamicMemoryManagementPol();
template BSStringT<char, -1, ::DynamicMemoryManagementPol> & BSStringT<char, -1, ::DynamicMemoryManagementPol>::operator+=(char const *);
template struct Emit<void (*)(void *, int, unsigned __int64), &BSmemset>;
template void BSStringT<char, -1, ::DynamicMemoryManagementPol>::Init();
template unsigned __int64 BSStringT<char, -1, ::DynamicMemoryManagementPol>::QLength() const;
template int BSStringT<char, -1, ::DynamicMemoryManagementPol>::SPrintF(char const *, ...);
template void BSStringT<char, -1, ::DynamicMemoryManagementPol>::SetChar(unsigned __int64, char const &);
template int BSStringT<char, -1, ::DynamicMemoryManagementPol>::VSPrintF(char const *, char *);
template struct Emit<void * (*)(void *, int, unsigned __int64), &ourMemset>;
template struct Emit<char * (*)(char *, int), &strchr>;
template struct Emit<char * (*)(char *, const char *), &strstr>;
