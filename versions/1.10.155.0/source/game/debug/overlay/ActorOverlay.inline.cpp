// The inline functions and templates of headers that the original's compiler wrote out for ActorOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) WidgetTabGroup;
class __declspec(dllexport) ProcessLists;
namespace BShkbHkxDB { class __declspec(dllexport) hkxDBData; }
class __declspec(dllexport) BSGUIWidget;
#endif

#ifdef BETAVERSION
#include <new>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bsanimationdbdata.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguiwidget.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/processlists.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template void BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>::ConstructItems<BSGUIWidget *const &>(unsigned int, unsigned int, BSGUIWidget *const &);
#ifndef BETAVERSION
template void BSTArray<WidgetTabGroup::Tab *, BSTArrayHeapAllocator>::ConstructItems<WidgetTabGroup::Tab *const &>(unsigned int, unsigned int, WidgetTabGroup::Tab *const &);
#endif
template BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>::BSTArray();
#ifndef BETAVERSION
template BSTArray<IBSTextWidget *, BSTArrayHeapAllocator>::BSTArray(unsigned int);
#endif
#ifndef BETAVERSION
template SettingT<DPageSettingCollection>::SettingT(char const *, float);
#endif
template BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>::~BSTArray();
#ifndef BETAVERSION
template IBSTextWidget *& BSTArray<IBSTextWidget *, BSTArrayHeapAllocator>::operator[](unsigned int);
#endif
#ifndef BETAVERSION
template WidgetTabGroup::Tab *const & BSTArray<WidgetTabGroup::Tab *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
#endif
template BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> const & BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>::Add(BSGUIWidget *const &);
#ifndef BETAVERSION
template unsigned int BSTArray<WidgetTabGroup::Tab *, BSTArrayHeapAllocator>::Add(WidgetTabGroup::Tab *const &);
#endif
#ifndef BETAVERSION
template struct Emit<void (WidgetTabGroup::Tab::*)(BSGUIWidget *), &WidgetTabGroup::Tab::Add>;
#endif
template unsigned int BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>::AddUninitialized();
#ifndef BETAVERSION
template unsigned int BSTArray<WidgetTabGroup::Tab *, BSTArrayHeapAllocator>::AddUninitialized();
#endif
template void BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSGUIWidget *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const & BSSimpleList<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::GetItem() const;
template BSSimpleList<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> * BSSimpleList<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::GetNext() const;
#ifndef BETAVERSION
template bool BSTArray<IBSTextWidget *, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
#endif
template unsigned int BSSimpleList<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::ItemsInList() const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
#ifdef BETAVERSION
void EmitCall1(void *p) { ::new (p) WidgetTabGroup::Tab(); }
void EmitCall2(WidgetTabGroup::Tab *p) { p->WidgetTabGroup::Tab::~Tab(); }
void EmitCall3(WidgetTabGroup::Tab *p, BasicOverlay * a0, const BSFixedString & a1) { p->WidgetTabGroup::Tab::ProcessInput(a0, a1); }
void EmitCall4(WidgetTabGroup::Tab *p, bool a0) { p->WidgetTabGroup::Tab::Update(a0); }
#endif
#pragma inline_depth()
