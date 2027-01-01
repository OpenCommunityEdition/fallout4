// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureRange.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bscrc32.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbtree.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/bstobjectarena.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/movementmessagenewpath.h"
#include "bspathfinding/movementparameters.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "shared/ai/bgspackagedata.h"
#include "shared/ai/bgsprocedurerange.h"
#include "shared/ai/ipackagedata.h"
#include "shared/misc/handletypes.h"
#include "shared/tesforms/world/tesobjectrefr.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<MovementParameters, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const & BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>::operator=<Actor>(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template bool BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator!=<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template BGSPackageDataInt * BSBetaDyncast<BGSPackageDataInt *, IPackageData *>(IPackageData *);
template void BSClamp<float>(float &, float, float);
template float BSLimit<float>(float, float, float);
template unsigned int BSCRC32::CRC<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, unsigned int);
template unsigned int BSCRC32::CRC<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, unsigned int, BSIntToType<4>);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::Node **, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::ConditionalRemoveAtImpl<BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor>(BSFixedString const &, BSTBTreePolicy<BSFixedString, Setting *, SettingCollectionMap<Setting>::Entry, BSTObjectArenaHeapAlloc, 128, 0>::NoOpFunctor &);
template void BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<MovementMessageUpdateRequestImmediate> *const &>(unsigned int, unsigned int, BSTEventSink<MovementMessageUpdateRequestImmediate> *const &);
template void BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::ConstructItems<BGSProcedureRangeExecState::WaypointRecord const &>(unsigned int, unsigned int, BGSProcedureRangeExecState::WaypointRecord const &);
template void BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &>(unsigned int, unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template void BSTArray<BSPathingNode, BSTArrayHeapAllocator>::ConstructItems<BSPathingNode const &>(unsigned int, unsigned int, BSPathingNode const &);
template unsigned int Find<BSTEventSink<MovementMessageUpdateRequestImmediate> *, ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTEventSink<MovementMessageUpdateRequestImmediate> *>, BSTArrayHeapAllocator, BSTEventSink<MovementMessageUpdateRequestImmediate> *>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator> const &, BSTEventSink<MovementMessageUpdateRequestImmediate> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTEventSink<MovementMessageUpdateRequestImmediate> *> const &);
template unsigned int Find<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator, BSTEventSink<MovementMessageUpdateRequestImmediate> *>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *, BSTArrayHeapAllocator> const &, BSTEventSink<MovementMessageUpdateRequestImmediate> *const &);
template unsigned int Find<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ArrayEqualFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, unsigned int, ArrayEqualFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> const &);

#ifdef BETAVERSION
template bool BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::CopyTo<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>(BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator> &) const;
#endif
