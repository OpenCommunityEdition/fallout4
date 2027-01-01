// The inline functions and templates of headers that the original's compiler wrote out for StartMenuBase.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) StartMenuBase;
class __declspec(dllexport) BGSSaveLoadManager;
class __declspec(dllexport) UISaveLoadManager;

#include <memory>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstoptional.h"
#include "bscore/bstscattertable.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/uishaderfxinfo.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/startmenubase.h"
#include "game/interface/uisaveloadmanager.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/ai/actorvalue.h"

template void BSTGlobalEvent::Notify<ColorUpdateEvent>(ColorUpdateEvent const &);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[17]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[17]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[18]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[18]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[19]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[19]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[20]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[20]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[23]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[23]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[27]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[27]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[28]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[28]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[29]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[29]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[35]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[35]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[39]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[39]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[40]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[40]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[41]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[41]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[47]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[47]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[57]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[57]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[12]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[12]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[14]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[14]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Value, char const[15]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Value &, char const (&)[15]);
template DifficultyLevel && std::move<DifficultyLevel &>(DifficultyLevel &);
template BSTArrayConstIterator<BSTEventSink<ColorUpdateEvent> *>::BSTArrayConstIterator(BSTEventSink<ColorUpdateEvent> *const *);
template BSTArrayIterator<BSTEventSink<ColorUpdateEvent> *>::BSTArrayIterator(BSTEventSink<ColorUpdateEvent> **);
template BSTOptional<DifficultyLevel>::BSTOptional();
template BSTArrayConstIterator<BSTEventSink<ColorUpdateEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<ColorUpdateEvent> *>::~BSTArrayIterator();
template BSTOptional<DifficultyLevel>::~BSTOptional();
template bool BSTArrayConstIterator<BSTEventSink<ColorUpdateEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ColorUpdateEvent> *> const &) const;
template BSTEventSink<ColorUpdateEvent> *& BSTArrayIterator<BSTEventSink<ColorUpdateEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<ColorUpdateEvent> *> & BSTArrayIterator<BSTEventSink<ColorUpdateEvent> *>::operator++();
template void BSTOptional<DifficultyLevel>::Create(DifficultyLevel &&);
template void BSTEventSource<ColorUpdateEvent>::Notify(ColorUpdateEvent const &);
template void BSTOptional<DifficultyLevel>::OnCreated();
template unsigned int BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BSFixedString, BSTDefaultScatterTable<unsigned __int64, BSFixedString>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template void BSTOptional<DifficultyLevel>::SetValue(DifficultyLevel &&);
template BSTArrayIterator<BSTEventSink<ColorUpdateEvent> *> BSTArray<BSTEventSink<ColorUpdateEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<ColorUpdateEvent> *> BSTArray<BSTEventSink<ColorUpdateEvent> *, BSTArrayHeapAllocator>::end();
