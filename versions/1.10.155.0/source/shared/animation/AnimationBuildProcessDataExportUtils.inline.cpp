// The inline functions and templates of headers that the original's compiler wrote out for AnimationBuildProcessDataExportUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BGSEquipIndex;
namespace BSResource { struct __declspec(dllexport) FileID; }
namespace BShkbUtils { struct __declspec(dllexport) GraphInspectionConfiguration; }
namespace BShkbUtils { class __declspec(dllexport) GraphInspectionFunctor; }
class __declspec(dllexport) IAnimationEventDataForEachFunctor;
namespace BSResource { struct __declspec(dllexport) ID; }
class __declspec(dllexport) IRaceSubGraphDataFunctor;
namespace BSResource { struct __declspec(dllexport) Info; }
namespace BSResource { class __declspec(dllexport) Location; }
namespace BSResource { class __declspec(dllexport) LooseFileLocation; }
class __declspec(dllexport) NiPoint2;
class __declspec(dllexport) NiQuaternion;
namespace BShkbUtils { class __declspec(dllexport) SearchAllStateMachineChildrenFunctor; }
class __declspec(dllexport) Setting;
namespace BShkbUtils { struct __declspec(dllexport) StateMachineActivated; }
class __declspec(dllexport) hkBitField;
class __declspec(dllexport) hkBool;
class __declspec(dllexport) hkMatrix3f;
class __declspec(dllexport) hkQsTransformf;
class __declspec(dllexport) hkQuaternionf;
class __declspec(dllexport) hkReferencedObject;
struct __declspec(dllexport) hkResult;
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) hkTransformf;
class __declspec(dllexport) hkbEvent;
class __declspec(dllexport) hkbEventBase;
class __declspec(dllexport) hkbEventQueue;
class __declspec(dllexport) hkbSymbolLinker;
namespace BSResource { class __declspec(dllexport) NameContext; }
namespace BShkbHkxDB { class __declspec(dllexport) NameContext; }
class __declspec(dllexport) hkbAnimationBindingSet;
class __declspec(dllexport) hkbAnimationBindingWithTriggers;
class __declspec(dllexport) hkbGeneratorOutput;
class __declspec(dllexport) hkStringPtr;
struct __declspec(dllexport) SubgraphIdentifier;
class __declspec(dllexport) NiPoint3;
namespace AnimationSpeedInformationTypes { struct __declspec(dllexport) GraphSpeedInput; }
namespace AnimationSpeedInformationTypes { struct __declspec(dllexport) RequestedSpeed; }
class __declspec(dllexport) hkVector4f;
namespace BSResource { class __declspec(dllexport) StreamBase; }
class __declspec(dllexport) TESConditionItem;
class __declspec(dllexport) TESIdleForm;
class __declspec(dllexport) MemoryManager;
class __declspec(dllexport) AnimationSpeedContour;
class __declspec(dllexport) BSAnimationDBData;
class __declspec(dllexport) BGSDefaultObjectManager;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) TESRaceForm;
class __declspec(dllexport) BSIDirectAtModifierSingleton;
class __declspec(dllexport) TESNPC;
class __declspec(dllexport) ActionInput;
class __declspec(dllexport) BSTAlignedHeapArrayAllocatorBase;
class __declspec(dllexport) ClipGeneratorData;
class __declspec(dllexport) BSScrapArrayAllocator;
class __declspec(dllexport) BSTSmallArrayHeapAllocatorCore;
namespace BShkbHkxDB { class __declspec(dllexport) hkxDBData; }
class __declspec(dllexport) BSSystemDir;
class __declspec(dllexport) BoundAnimationData;
class __declspec(dllexport) BSFixedString;
struct __declspec(dllexport) CONDITION_ITEM_DATA;
class __declspec(dllexport) BGSAction;
class __declspec(dllexport) SpeedSampledAnimationSpeedContour;
class __declspec(dllexport) BGSBodyPart;
class __declspec(dllexport) ActionOutput;
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) NiPoint4;
class __declspec(dllexport) NiBinaryStream;
class __declspec(dllexport) hkbCharacter;
class __declspec(dllexport) hkbBehaviorGraph;
class __declspec(dllexport) hkLifoAllocator;
struct __declspec(dllexport) hkContainerHeapAllocator;
class __declspec(dllexport) hkbContext;
class __declspec(dllexport) hkbVariableBindingSet;
class __declspec(dllexport) hkbCharacterSetup;
class __declspec(dllexport) hkbStateMachine;
class __declspec(dllexport) hkbVariableValueSet;
class __declspec(dllexport) hkbBehaviorGraphData;
class __declspec(dllexport) hkbCharacterData;
class __declspec(dllexport) hkbNode;
class __declspec(dllexport) hkbBindable;
class __declspec(dllexport) hkaAnimation;
class __declspec(dllexport) hkVector4fComparison;
class __declspec(dllexport) hkbClipGenerator;
class __declspec(dllexport) hkMemoryRouter;
#endif

#ifdef BETAVERSION
#include <new>
#include <xmmintrin.h>
#include "bsanimation/animationclipdatasingleton.h"
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/animationspeedinformationconcreteclasses.h"
#include "bsanimation/animationstancedata.h"
#include "bsanimation/bsanimationdbdata.h"
#include "bsanimation/bsanimationgraphdata.h"
#include "bsanimation/bshkbgraphinspection.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bshkbutils.h"
#include "bsanimation/bslinearinterpolator.h"
#include "bsanimation/bsloadedbehavior.h"
#include "bsanimation/bsspeedsampledata.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoremessage.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bscrc32.h"
#include "bscore/bssafesleep.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bsstringutilities.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bststatichashmap.h"
#include "bscore/bsttuple.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bscore/win32/bsstring_win32.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bsutilities.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourcearchive2.local.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrycache.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceentryqueue.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcelocation.h"
#include "bsresource/bsresourceloosefiles.h"
#include "bsresource/bsresourcesdirectory.h"
#include "bsresource/bsresourcestreambase.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsresource/bsresourceutil.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssystemdir.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/behavior/behavior/event/hkbeventqueue.h"
#include "havok/behavior/behavior/generator/blender/hkbblendergeneratorchild.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/allocator/lifo/hklifoallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/animation/animation/animation/hkaannotationtrack.h"
#include "havok/source/animation/animation/motion/hkaanimatedreferenceframe.h"
#include "havok/source/animation/animation/rig/hkabone.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphstringdata.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/character/hkbcharacterdata.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"
#include "havok/source/behavior/behavior/character/hkbcharacterstringdata.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/event/hkbeventqueue.h"
#include "havok/source/behavior/behavior/generator/clip/hkbclipgenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/linker/hkbsymbolidmap.h"
#include "havok/source/behavior/behavior/linker/hkbsymbollinker.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/node/hkbnodeinfo.h"
#include "havok/source/behavior/behavior/project/hkbprojectdata.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalueset.h"
#include "havok/source/behavior/custom/modifier/bsdirectat/bsidirectatmodifiersingleton.h"
#include "havok/source/behavior/utilities/utils/hkbassetloader.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/container/queue/hkqueue.h"
#include "havok/source/common/base/container/stringmap/hkstringmap.h"
#include "havok/source/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/source/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "shared/ai/tesconditionitem.h"
#include "shared/animation/animationeventlookupsingleton.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"
#include "shared/animation/bgssynchronizedanimationmanager.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesraceform.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsaction.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/tesidlemanager.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
bool (*phkMath_clamp_bool_bool_bool)(bool, bool, bool) = &hkMath::clamp<bool, bool, bool>;
template BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount> &);
template bool operator==<float, float>(BSTTuple<float, float> const &, BSTTuple<float, float> const &);
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::Add<BSFixedString const &, AnimationClipDataSingleton::AnimationClipData const &>(BSFixedString const &, AnimationClipDataSingleton::AnimationClipData const &);
template unsigned int BSTArray<BSTTuple<int, int>, BSScrapArrayAllocator>::Add<int, int>(int, int);
template unsigned int BSTArray<NiPoint2, BSTArrayHeapAllocator>::Add<float, float>(float, float);
template unsigned int BSTArray<BSTTuple<float, NiPoint3>, BSScrapArrayAllocator>::Add<float, NiPoint3>(float, NiPoint3);
template unsigned int BSTArray<BSTTuple<float, NiQuaternion>, BSScrapArrayAllocator>::Add<float, NiQuaternion>(float, NiQuaternion);
template unsigned int BSTArray<hkbStateMachine::TransitionInfo const *, BSScrapArrayAllocator>::Add<hkbStateMachine::TransitionInfo *>(hkbStateMachine::TransitionInfo *);
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::Add<char const *>(char const *);
template unsigned int BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Add<char const *>(char const *);
template unsigned int BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::Add<char const *, int>(char const *, int);
template unsigned int BSTArray<BSTTuple<BGSVoiceType const *, TESNPC *>, BSTArrayHeapAllocator>::Add<BGSVoiceType const *, TESNPC *>(BGSVoiceType const *, TESNPC *);
template unsigned int AddUnique<IDLE_ANIM_ROOT const *, BSScrapArrayAllocator>(BSTArray<IDLE_ANIM_ROOT const *, BSScrapArrayAllocator> &, IDLE_ANIM_ROOT const *const &);
template unsigned int AddUnique<BSTTuple<BSFixedString, SubgraphIdentifier>, TupleUtils::BothObjectsComparisonFunctor<BSFixedString, SubgraphIdentifier>, BSScrapArrayAllocator>(BSTArray<BSTTuple<BSFixedString, SubgraphIdentifier>, BSScrapArrayAllocator> &, BSTTuple<BSFixedString, SubgraphIdentifier> const &, TupleUtils::BothObjectsComparisonFunctor<BSFixedString, SubgraphIdentifier> const &);
template unsigned int AddUnique<ImportantEventData, BSTArrayHeapAllocator>(BSTArray<ImportantEventData, BSTArrayHeapAllocator> &, ImportantEventData const &);
template unsigned int AddUnique<BSFixedString, BSTObjectArenaScrapAlloc, 32>(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &, BSFixedString const &);
template void AllocateSufficient<int, BSScrapArrayAllocator>(BSTArray<int, BSScrapArrayAllocator> &, unsigned int);
template void AllocateSufficient<NiPoint2, BSTArrayHeapAllocator>(BSTArray<NiPoint2, BSTArrayHeapAllocator> &, unsigned int);
template bool BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTArrayHeapAllocator>::AppendTo<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTObjectArenaScrapAlloc, 32>(BSTObjectArena<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTObjectArenaScrapAlloc, 32> &) const;
template void ArrayReverse<BSTTuple<int, int>, BSScrapArrayAllocator>(BSTArray<BSTTuple<int, int>, BSScrapArrayAllocator> &, unsigned int, unsigned int);
template unsigned __int64 BSStrrchr<char, 260, ::FixedLengthMemoryManagementPol>(BSStringT<char, 260, ::FixedLengthMemoryManagementPol> const &, char);
template void BSSwap<unsigned int>(unsigned int &, unsigned int &);
template void BSSwap<char *>(char *&, char *&);
template void BSSwap<void *>(void *&, void *&);
template unsigned int BSCRC32::CRC<SubgraphIdentifier>(SubgraphIdentifier const &, unsigned int);
template unsigned int BSCRC32::CRC<SubgraphIdentifier>(SubgraphIdentifier const &, unsigned int, BSIntToType<8>);
template unsigned int BSCRC32::CRC<unsigned __int64>(unsigned __int64 const &, unsigned int);
template unsigned int BSCRC32::CRC<unsigned __int64>(unsigned __int64 const &, unsigned int, BSIntToType<8>);
template void BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTArray<unsigned short, BSScrapArrayAllocator>::ConstructItems<unsigned short const &>(unsigned int, unsigned int, unsigned short const &);
template void BSTArray<int, BSScrapArrayAllocator>::ConstructItems<int const &>(unsigned int, unsigned int, int const &);
template void BSTArray<IDLE_ANIM_ROOT const *, BSScrapArrayAllocator>::ConstructItems<IDLE_ANIM_ROOT const *const &>(unsigned int, unsigned int, IDLE_ANIM_ROOT const *const &);
template void BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::ConstructItems<TESIdleForm const *const &>(unsigned int, unsigned int, TESIdleForm const *const &);
template void BSTArray<BSTTuple<float, float>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<float, float> const &>(unsigned int, unsigned int, BSTTuple<float, float> const &);
template void BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<float, BSFixedString> const &>(unsigned int, unsigned int, BSTTuple<float, BSFixedString> const &);
template void BSTArray<BSTTuple<BSFixedString, SubgraphIdentifier>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<BSFixedString, SubgraphIdentifier> const &>(unsigned int, unsigned int, BSTTuple<BSFixedString, SubgraphIdentifier> const &);
template void BSTArray<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<hkbNodeType, BSFixedString> const &>(unsigned int, unsigned int, BSTTuple<hkbNodeType, BSFixedString> const &);
template void BSTArray<ImportantEventData, BSTArrayHeapAllocator>::ConstructItems<ImportantEventData const &>(unsigned int, unsigned int, ImportantEventData const &);
template void BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<16>>::ConstructItems<LoadedBehavior const &>(unsigned int, unsigned int, LoadedBehavior const &);
template void BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::ConstructItems<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<BSTSmartPointer<BoundAnimationData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<BoundAnimationData, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<BoundAnimationData, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSScrapArrayAllocator>::ConstructItems<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> const &>(unsigned int, unsigned int, BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> const &);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::ConstructItems<BSFixedString const &>(unsigned int, unsigned int, BSFixedString const &);
template void BSTArray<NiPoint2, BSTArrayHeapAllocator>::ConstructItems<NiPoint2 const &>(unsigned int, unsigned int, NiPoint2 const &);
template void BSTArray<hkQsTransformf, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<hkQsTransformf const &>(unsigned int, unsigned int, hkQsTransformf const &);
template void BSTArray<BSTTuple<int, int>, BSScrapArrayAllocator>::ConstructItems<int, int>(unsigned int, unsigned int, int, int);
template void BSTArray<NiPoint2, BSTArrayHeapAllocator>::ConstructItems<float, float>(unsigned int, unsigned int, float, float);
template void BSTArray<BSTTuple<float, NiPoint3>, BSScrapArrayAllocator>::ConstructItems<float, NiPoint3>(unsigned int, unsigned int, float, NiPoint3);
template void BSTArray<BSTTuple<float, NiQuaternion>, BSScrapArrayAllocator>::ConstructItems<float, NiQuaternion>(unsigned int, unsigned int, float, NiQuaternion);
template void BSTArray<hkbStateMachine::TransitionInfo const *, BSScrapArrayAllocator>::ConstructItems<hkbStateMachine::TransitionInfo *>(unsigned int, unsigned int, hkbStateMachine::TransitionInfo *);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::ConstructItems<char const *>(unsigned int, unsigned int, char const *);
template void BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::ConstructItems<char const *, int>(unsigned int, unsigned int, char const *, int);
template void BSTArray<BSTTuple<BGSVoiceType const *, TESNPC *>, BSTArrayHeapAllocator>::ConstructItems<BGSVoiceType const *, TESNPC *>(unsigned int, unsigned int, BGSVoiceType const *, TESNPC *);
template bool BSTArray<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator>::CopyTo<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator>(BSTArray<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator> &) const;
template unsigned int Find<unsigned short, ArrayEqualFunctor<unsigned short, unsigned short>, BSScrapArrayAllocator, unsigned short>(BSTArray<unsigned short, BSScrapArrayAllocator> const &, unsigned short const &, unsigned int, ArrayEqualFunctor<unsigned short, unsigned short> const &);
template unsigned int Find<int, ArrayEqualFunctor<int, int>, BSScrapArrayAllocator, int>(BSTArray<int, BSScrapArrayAllocator> const &, int const &, unsigned int, ArrayEqualFunctor<int, int> const &);
template unsigned int Find<IDLE_ANIM_ROOT const *, ArrayEqualFunctor<IDLE_ANIM_ROOT const *, IDLE_ANIM_ROOT const *>, BSScrapArrayAllocator, IDLE_ANIM_ROOT const *>(BSTArray<IDLE_ANIM_ROOT const *, BSScrapArrayAllocator> const &, IDLE_ANIM_ROOT const *const &, unsigned int, ArrayEqualFunctor<IDLE_ANIM_ROOT const *, IDLE_ANIM_ROOT const *> const &);
template unsigned int Find<IDLE_ANIM_ROOT const *, BSScrapArrayAllocator, IDLE_ANIM_ROOT const *>(BSTArray<IDLE_ANIM_ROOT const *, BSScrapArrayAllocator> const &, IDLE_ANIM_ROOT const *const &);
template unsigned int Find<BSTTuple<float, float>, ArrayEqualFunctor<BSTTuple<float, float>, BSTTuple<float, float>>, BSScrapArrayAllocator, BSTTuple<float, float>>(BSTArray<BSTTuple<float, float>, BSScrapArrayAllocator> const &, BSTTuple<float, float> const &, unsigned int, ArrayEqualFunctor<BSTTuple<float, float>, BSTTuple<float, float>> const &);
template unsigned int Find<BSTTuple<float, float>, BSScrapArrayAllocator, BSTTuple<float, float>>(BSTArray<BSTTuple<float, float>, BSScrapArrayAllocator> const &, BSTTuple<float, float> const &);
template unsigned int Find<BSTTuple<BSFixedString, SubgraphIdentifier>, TupleUtils::BothObjectsComparisonFunctor<BSFixedString, SubgraphIdentifier>, BSScrapArrayAllocator, BSTTuple<BSFixedString, SubgraphIdentifier>>(BSTArray<BSTTuple<BSFixedString, SubgraphIdentifier>, BSScrapArrayAllocator> const &, BSTTuple<BSFixedString, SubgraphIdentifier> const &, unsigned int, TupleUtils::BothObjectsComparisonFunctor<BSFixedString, SubgraphIdentifier> const &);
template unsigned int Find<BSTTuple<hkbNodeType, BSFixedString>, TupleUtils::SecondObjectComparisonFunctor<hkbNodeType, BSFixedString>, BSScrapArrayAllocator, BSFixedString>(BSTArray<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator> const &, BSFixedString const &, unsigned int, TupleUtils::SecondObjectComparisonFunctor<hkbNodeType, BSFixedString> const &);
template unsigned int Find<ImportantEventData, ArrayEqualFunctor<ImportantEventData, ImportantEventData>, BSTArrayHeapAllocator, ImportantEventData>(BSTArray<ImportantEventData, BSTArrayHeapAllocator> const &, ImportantEventData const &, unsigned int, ArrayEqualFunctor<ImportantEventData, ImportantEventData> const &);
template unsigned int Find<ImportantEventData, BSTArrayHeapAllocator, ImportantEventData>(BSTArray<ImportantEventData, BSTArrayHeapAllocator> const &, ImportantEventData const &);
template unsigned int Find<SubgraphIdentifier, ArrayEqualFunctor<SubgraphIdentifier, SubgraphIdentifier>, BSTArrayHeapAllocator, SubgraphIdentifier>(BSTArray<SubgraphIdentifier, BSTArrayHeapAllocator> const &, SubgraphIdentifier const &, unsigned int, ArrayEqualFunctor<SubgraphIdentifier, SubgraphIdentifier> const &);
template unsigned int Find<BSFixedString, ArrayEqualFunctor<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, BSFixedString, 32>(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const &, BSFixedString const &, ArrayEqualFunctor<BSFixedString, BSFixedString> const &);
template unsigned int Find<BSFixedString, BSTObjectArenaScrapAlloc, BSFixedString, 32>(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const &, BSFixedString const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<float, BSFixedString>, TupleUtils::FirstObjectSortingFunctor<float, BSFixedString>, BSScrapArrayAllocator, BSTTuple<float, BSFixedString>>(BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator> const &, BSTTuple<float, BSFixedString> const &, TupleUtils::FirstObjectSortingFunctor<float, BSFixedString> const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<float, BSFixedString>, TupleUtils::FirstObjectSortingFunctor<float, BSFixedString>, BSScrapArrayAllocator, BSTTuple<float, BSFixedString>>(BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator> const &, BSTTuple<float, BSFixedString> const &, TupleUtils::FirstObjectSortingFunctor<float, BSFixedString> const &, bool &);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTTuple<float, bool>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>>>::ForEach<BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTTuple<float, bool>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>>>::CopyKV<BSTHashMapTraits<BSFixedString, BSTTuple<float, bool>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>>>>(BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTTuple<float, bool>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>>>::CopyKV<BSTHashMapTraits<BSFixedString, BSTTuple<float, bool>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>>> const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ForEachImpl<BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTTuple<float, bool>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>>>::CopyKV<BSTHashMapTraits<BSFixedString, BSTTuple<float, bool>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>>>>(BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTTuple<float, bool>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>>>::CopyKV<BSTHashMapTraits<BSFixedString, BSTTuple<float, bool>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>>> const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<short>(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, short &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned short>(BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, unsigned short &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<int>(BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, int &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BoundAnimationData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BoundAnimationData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BoundAnimationData *>(BSTScatterTableEntry<BSFixedString, BoundAnimationData *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, BoundAnimationData *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::GetAt<IBSTCreator<AnimationSpeedContour> const *>(BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, IBSTCreator<AnimationSpeedContour> const *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<IBSTCreator<IAnimationStanceData> const *>(BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, IBSTCreator<IAnimationStanceData> const *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTTuple<float, bool>>(BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, BSTTuple<float, bool> &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>>(BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned __int64 const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<NiPoint3>(BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned __int64 const &, NiPoint3 &) const;
template TESIdleForm * GetFormAsTypeChecked<TESIdleForm>(TESForm *);
template TESRace * GetFormAsTypeChecked<TESRace>(TESForm *);
template bool BSResource::SDirectory2::Goto<BSResource::SDirectory2::ReaderHandlePolicy>(BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> const &, BSResource::ID const &);
template bool BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, BSFixedString const &, BSFixedString const &, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSFixedString const &, BSFixedString const &, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool IsInArray<unsigned short, ArrayEqualFunctor<unsigned short, unsigned short>, BSScrapArrayAllocator, unsigned short>(BSTArray<unsigned short, BSScrapArrayAllocator> const &, unsigned short const &, ArrayEqualFunctor<unsigned short, unsigned short> const &);
template bool IsInArray<unsigned short, BSScrapArrayAllocator, unsigned short>(BSTArray<unsigned short, BSScrapArrayAllocator> const &, unsigned short const &);
template bool IsInArray<int, ArrayEqualFunctor<int, int>, BSScrapArrayAllocator, int>(BSTArray<int, BSScrapArrayAllocator> const &, int const &, ArrayEqualFunctor<int, int> const &);
template bool IsInArray<int, BSScrapArrayAllocator, int>(BSTArray<int, BSScrapArrayAllocator> const &, int const &);
template bool IsInArray<BSTTuple<hkbNodeType, BSFixedString>, TupleUtils::SecondObjectComparisonFunctor<hkbNodeType, BSFixedString>, BSScrapArrayAllocator, BSFixedString>(BSTArray<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator> const &, BSFixedString const &, TupleUtils::SecondObjectComparisonFunctor<hkbNodeType, BSFixedString> const &);
template bool IsInArray<SubgraphIdentifier, ArrayEqualFunctor<SubgraphIdentifier, SubgraphIdentifier>, BSTArrayHeapAllocator, SubgraphIdentifier>(BSTArray<SubgraphIdentifier, BSTArrayHeapAllocator> const &, SubgraphIdentifier const &, ArrayEqualFunctor<SubgraphIdentifier, SubgraphIdentifier> const &);
template bool IsInArray<SubgraphIdentifier, BSTArrayHeapAllocator, SubgraphIdentifier>(BSTArray<SubgraphIdentifier, BSTArrayHeapAllocator> const &, SubgraphIdentifier const &);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, BSFixedString const &)>(void (&)(BSFixedString const &, BSFixedString const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, short const &)>(void (&)(BSFixedString const &, short const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, unsigned short const &)>(void (&)(BSFixedString const &, unsigned short const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, int const &)>(void (&)(BSFixedString const &, int const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::KillTable<void (BSFixedString const &, IBSTCreator<AnimationSpeedContour> const *const &)>(void (&)(BSFixedString const &, IBSTCreator<AnimationSpeedContour> const *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, IBSTCreator<IAnimationStanceData> const *const &)>(void (&)(BSFixedString const &, IBSTCreator<IAnimationStanceData> const *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, BSTTuple<float, bool> const &)>(void (&)(BSFixedString const &, BSTTuple<float, bool> const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> const &)>(void (&)(BSFixedString const &, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned __int64 const &, NiPoint3 const &)>(void (&)(unsigned __int64 const &, NiPoint3 const &), bool);
template short hkPointerMap<int, short, hkContainerHeapAllocator>::LoadCast<short>(unsigned __int64);
template int hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template int hkPointerMap<hkbStateMachine *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template hkArray<int, hkContainerHeapAllocator> * hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::LoadCast<hkArray<int, hkContainerHeapAllocator> *>(unsigned __int64);
template bool BSResource::SDirectory2::Next<BSResource::SDirectory2::ReaderHandlePolicy>(BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> const &, BSResource::ID &);
template void NiBinaryStreamSave<unsigned int>(NiBinaryStream &, unsigned int const *, unsigned int);
template void NiBinaryStreamSave<float>(NiBinaryStream &, float const *, unsigned int);
template void NiBinaryStreamSave<bool>(NiBinaryStream &, bool const *, unsigned int);
template void NiStreamSaveBinary<unsigned int const>(NiBinaryStream &, unsigned int const &);
template void NiStreamSaveBinary<float const>(NiBinaryStream &, float const &);
template void NiStreamSaveBinary<bool const>(NiBinaryStream &, bool const &);
template BSFixedString const & BSResource::SDirectory2::QName<BSResource::SDirectory2::ReaderHandlePolicy>(BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> const &);
template bool RemoveFirstEqual<BSTTuple<hkbNodeType, BSFixedString>, TupleUtils::SecondObjectComparisonFunctor<hkbNodeType, BSFixedString>, BSScrapArrayAllocator, BSFixedString>(BSTArray<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator> &, BSFixedString const &, TupleUtils::SecondObjectComparisonFunctor<hkbNodeType, BSFixedString> const &);
template void Reverse<BSTTuple<int, int>, BSScrapArrayAllocator>(BSTArray<BSTTuple<int, int>, BSScrapArrayAllocator> &);
template bool BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Search<BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node const *, BSFixedString const &, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SearchAtRoot<BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSFixedString const &, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, short const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, unsigned short const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, BSTTuple<float, bool> const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned __int64 const &, NiPoint3 const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtIfNotPresentImpl<BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSFixedString const &, BSFixedString const &, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSFixedString const &, short const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSFixedString const &, unsigned short const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSFixedString const &, BSTTuple<float, bool> const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSFixedString const &, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSFixedString const &, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned __int64 const &, NiPoint3 const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template unsigned int SortedInsert<BSTTuple<float, BSFixedString>, TupleUtils::FirstObjectSortingFunctor<float, BSFixedString>, BSScrapArrayAllocator>(BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator> &, BSTTuple<float, BSFixedString> const &, TupleUtils::FirstObjectSortingFunctor<float, BSFixedString> const &);
template void BSStringUtilities::Split<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>(char const *, char const *, BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator> &, bool);
template unsigned __int64 hkPointerMap<int, short, hkContainerHeapAllocator>::StoreCast<short>(short);
template unsigned __int64 hkPointerMap<int, short, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<hkbStateMachine *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<hkbStateMachine *, int, hkContainerHeapAllocator>::StoreCast<hkbStateMachine *>(hkbStateMachine *);
template unsigned int * hkMemoryAllocator::_bufAlloc<unsigned int>(int &);
template unsigned int hkVector4fComparison::allAreSet<7>() const;
template unsigned int hkVector4f::allEqualZero<3>(hkSimdFloat32 const &) const;
template void hkCheckDeterminismUtil::checkMt<int>(int, int const &);
template void hkArrayUtil::construct<unsigned int>(unsigned int *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbAnimationBindingWithTriggers *>(hkbAnimationBindingWithTriggers **, int, hkbAnimationBindingWithTriggers *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<unsigned int>(unsigned int *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbAnimationBindingWithTriggers *>(hkbAnimationBindingWithTriggers **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbNodeChildInfo>(hkbNodeChildInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hkbAssetBundle>>(hkRefPtr<hkbAssetBundle> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkStringPtr>(hkStringPtr *, int, hkTrait::TraitBool<0>);
template hkSimdFloat32 const hkVector4f::dot<3>(hkVector4f const &) const;
template hkSimdFloat32 const hkVector4f::dot<4>(hkVector4f const &) const;
template int hkbVariableValue::get<int>() const;
template struct Emit<float (hkbVariableValue::*)() const, &hkbVariableValue::get<float>>;
template struct Emit<hkBool (hkbVariableValue::*)() const, &hkbVariableValue::get<class hkBool>>;
template struct Emit<bool (hkbVariableValue::*)() const, &hkbVariableValue::get<bool>>;
template hkVector4f const & hkMatrix3f::getColumn<1>() const;
template hkVector4f const & hkMatrix3f::getColumn<2>() const;
template hkVector4f const & hkMatrix3f::getColumn<0>() const;
template hkSimdFloat32 const hkVector4f::getComponent<3>() const;
template hkVector4f const & hkVector4f::getConstant<3>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<18>();
template hkVector4f const & hkVector4f::getConstant<32>();
template int hkbVariableValueSet::getWord<int>(int) const;
template float hkbVariableValueSet::getWord<float>(int) const;
template hkBool hkbVariableValueSet::getWord<hkBool>(int) const;
template bool hkbVariableValueSet::getWord<bool>(int) const;
template hkbNodeChildInfo * hkAllocateStack<hkbNodeChildInfo>(int, char const *);
template char const * hkClearBits<char const *, hkStringPtr::StringFlags>(char const *, hkStringPtr::StringFlags);
template void hkDeallocate<hkVector4f>(hkVector4f *);
template void hkDeallocateChunk<hkbEvent>(hkbEvent *, int, int);
template void hkDeallocateStack<hkbNodeChildInfo>(hkbNodeChildInfo *, int);
template unsigned int hkVector4f::isOk<3>() const;
template hkSimdFloat32 const hkVector4f::length<3, (hkMathAccuracyMode)1, (hkMathNegSqrtMode)1>() const;
template hkSimdFloat32 const hkVector4f::length<3>() const;
template hkSimdFloat32 const hkVector4f::lengthSquared<3>() const;
template hkSimdFloat32 const hkVector4f::lengthSquared<4>() const;
template int && std::move<int &>(int &);
template unsigned int && std::move<unsigned int &>(unsigned int &);
template char *&& std::move<char *&>(char *&);
template void *&& std::move<void *&>(void *&);
template ImportantEventData const *&& std::move<ImportantEventData const *&>(ImportantEventData const *&);
template ClipGeneratorData const *&& std::move<ClipGeneratorData const *&>(ClipGeneratorData const *&);
template hkbStateMachine::TransitionInfo const *&& std::move<hkbStateMachine::TransitionInfo const *&>(hkbStateMachine::TransitionInfo const *&);
template BSTTuple<BSFixedString, ClipGeneratorData const *> && std::move<BSTTuple<BSFixedString, ClipGeneratorData const *> &>(BSTTuple<BSFixedString, ClipGeneratorData const *> &);
template BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData> && std::move<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData> &>(BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData> &);
template BSTTuple<BSFixedString, BSFixedString> && std::move<BSTTuple<BSFixedString, BSFixedString> &>(BSTTuple<BSFixedString, BSFixedString> &);
template BSTTuple<hkbNodeType, BSFixedString> && std::move<BSTTuple<hkbNodeType, BSFixedString> &>(BSTTuple<hkbNodeType, BSFixedString> &);
template BGSSynchronizedAnimationManager::SceneEventData && std::move<BGSSynchronizedAnimationManager::SceneEventData &>(BGSSynchronizedAnimationManager::SceneEventData &);
template BSStringT<char, -1, ::DynamicMemoryManagementPol> && std::move<BSStringT<char, -1, ::DynamicMemoryManagementPol> &>(BSStringT<char, -1, ::DynamicMemoryManagementPol> &);
template BSFixedString && std::move<BSFixedString &>(BSFixedString &);
template hkbNodeType && std::move<hkbNodeType &>(hkbNodeType &);
template void hkbVariableValue::set<int>(int);
template struct Emit<void (hkbVariableValue::*)(float), &hkbVariableValue::set<float>>;
template void hkbVariableValue::set<bool>(bool);
template void hkbBehaviorGraph::setVariableValueWord<bool>(int, bool, bool);
template void hkbVariableValueSet::setWord<int>(int, int);
template void hkbVariableValueSet::setWord<float>(int, float);
template void hkbVariableValueSet::setWord<bool>(int, bool);
template hkSimdFloat32 const hkSimdFloat32::sqrt<(hkMathAccuracyMode)1, (hkMathNegSqrtMode)1>() const;
template BSScrapArray<unsigned short>::BSScrapArray(unsigned int);
template BSScrapArray<int>::BSScrapArray(unsigned int);
template BSScrapArray<int>::BSScrapArray();
template BSScrapArray<IDLE_ANIM_ROOT const *>::BSScrapArray();
template BSScrapArray<TESIdleForm const *>::BSScrapArray(unsigned int);
template BSScrapArray<hkbStateMachine::TransitionInfo const *>::BSScrapArray(unsigned int);
template BSScrapArray<BSTTuple<int, int>>::BSScrapArray();
template BSScrapArray<BSTTuple<float, float>>::BSScrapArray(unsigned int);
template BSScrapArray<BSTTuple<float, BSFixedString>>::BSScrapArray(unsigned int);
template BSScrapArray<BSTTuple<float, NiPoint3>>::BSScrapArray(unsigned int);
template BSScrapArray<BSTTuple<float, NiQuaternion>>::BSScrapArray(unsigned int);
template BSScrapArray<BSTTuple<char const *, unsigned int>>::BSScrapArray(unsigned int);
template BSScrapArray<BSTTuple<BSSpeedSampleStateData, bool>>::BSScrapArray(unsigned int);
template BSScrapArray<BSTTuple<BSFixedString, SubgraphIdentifier>>::BSScrapArray(unsigned int);
template BSScrapArray<BSTTuple<hkbNodeType, BSFixedString>>::BSScrapArray();
template BSScrapArray<AnimationSpeedInformationTypes::RequestedSpeed>::BSScrapArray(unsigned int);
template BSScrapArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>>::BSScrapArray();
template BSScrapArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>>::BSScrapArray(unsigned int);
template BSScrapArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>>::BSScrapArray();
template BSScrapArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>>::BSScrapArray(unsigned int);
template BSStaticStringT<260>::BSStaticStringT(BSStaticStringT<260> const &);
template BSStaticStringT<260>::BSStaticStringT(char const *);
template BSStaticStringT<260>::BSStaticStringT();
template BSStringT<char, -1, ::DynamicMemoryManagementPol>::BSStringT(BSStringT<char, -1, ::DynamicMemoryManagementPol> &&);
template BSStringT<char, -1, ::DynamicMemoryManagementPol>::BSStringT(char const *);
template BSStringT<char, -1, ::DynamicMemoryManagementPol>::BSStringT();
template BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::BSStringT(BSStringT<char, 260, ::FixedLengthMemoryManagementPol> const &);
template BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::BSStringT(char const *);
template BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::BSStringT();
template BSTArray<unsigned short, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<int, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<int, BSScrapArrayAllocator>::BSTArray();
template BSTArray<IDLE_ANIM_ROOT const *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<hkbStateMachine::TransitionInfo const *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<int, int>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSTTuple<float, float>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<float, NiPoint3>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<float, NiQuaternion>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<BGSVoiceType const *, TESNPC *>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<BSSpeedSampleStateData, bool>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<BSFixedString, SubgraphIdentifier>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<ImportantEventData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<16>>::BSTArray();
template BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<SubgraphIdentifier, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSTSmartPointer<BoundAnimationData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::BSTArray();
template BSTArray<BSFixedString, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPoint2, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<hkQsTransformf, BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray(unsigned int);
template BSTArray<hkQsTransformf, BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<8> *);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<16> *);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<640>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<640> *);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<192>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<192> *);
template BSTArrayConstIterator<BGSKeyword *>::BSTArrayConstIterator(BGSKeyword *const *);
template BSTArrayConstIterator<TESForm *>::BSTArrayConstIterator(TESForm *const *);
template BSTArrayConstIterator<IDLE_ANIM_ROOT const *>::BSTArrayConstIterator(IDLE_ANIM_ROOT const *const *);
template BSTArrayConstIterator<BSTTuple<float, BSFixedString>>::BSTArrayConstIterator(BSTTuple<float, BSFixedString> const *);
template BSTArrayConstIterator<BSTTuple<char const *, unsigned int>>::BSTArrayConstIterator(BSTTuple<char const *, unsigned int> const *);
template BSTArrayConstIterator<BSTTuple<BSFixedString, SubgraphIdentifier>>::BSTArrayConstIterator(BSTTuple<BSFixedString, SubgraphIdentifier> const *);
template BSTArrayConstIterator<BSTTuple<hkbNodeType, BSFixedString>>::BSTArrayConstIterator(BSTTuple<hkbNodeType, BSFixedString> const *);
template BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayConstIterator<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>>::BSTArrayConstIterator(BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> const *);
template BSTArrayConstIterator<BSFixedString>::BSTArrayConstIterator(BSFixedString const *);
template BSTArrayIterator<BGSKeyword *>::BSTArrayIterator(BGSKeyword **);
template BSTArrayIterator<TESForm *>::BSTArrayIterator(TESForm **);
template BSTArrayIterator<IDLE_ANIM_ROOT const *>::BSTArrayIterator(IDLE_ANIM_ROOT const **);
template BSTArrayIterator<BSTTuple<float, BSFixedString>>::BSTArrayIterator(BSTTuple<float, BSFixedString> *);
template BSTArrayIterator<BSTTuple<char const *, unsigned int>>::BSTArrayIterator(BSTTuple<char const *, unsigned int> *);
template BSTArrayIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTBTree<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree();
template BSTBTree<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree();
template BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy();
template BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy();
template BSTDefaultScatterTable<BSFixedString, int>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedString, BSFixedString>::BSTDefaultScatterTable();
template BSTDefaultScrapScatterTable<BSFixedString, short>::BSTDefaultScrapScatterTable(unsigned int);
template BSTDefaultScrapScatterTable<BSFixedString, unsigned short>::BSTDefaultScrapScatterTable(unsigned int);
template BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>::BSTDefaultScrapScatterTable(unsigned int);
template BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>::BSTDefaultScrapScatterTable();
template BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>>::BSTDefaultScrapScatterTable(unsigned int);
template BSTDefaultScrapScatterTable<unsigned __int64, NiPoint3>::BSTDefaultScrapScatterTable();
template BSTFactoryManager<BSFixedString, IBSTCreator<AnimationSpeedContour>, 32, ::BSTSingletonImplicit>::BSTFactoryManager();
template BSTFactoryManager<BSFixedString, IBSTCreator<IAnimationStanceData>, 4, ::BSTSingletonImplicit>::BSTFactoryManager();
template BSTHashMap<BSFixedString, int, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType>::BSTHashMap();
template BSTHashMap<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType>::BSTHashMap();
template BSTHashMap<BSFixedString, BSFixedString, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<SubgraphIdentifier, SubgraphIdentifier, BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, short, BSTDefaultScrapScatterTable<BSFixedString, short>>>::BSTHashMapBase(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned short, BSTDefaultScrapScatterTable<BSFixedString, unsigned short>>>::BSTHashMapBase(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<AnimationSpeedContour> const *>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IAnimationStanceData> const *>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTTuple<float, bool>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>>>::BSTHashMapBase(BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTTuple<float, bool>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>>> const &);
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTTuple<float, bool>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>>>>::BSTHashMapBase(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTDefaultScatterTable<BSFixedString, BSFixedString>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, NiPoint3, BSTDefaultScrapScatterTable<unsigned __int64, NiPoint3>>>::BSTHashMapBase();
template BSTObjectArena<ImportantEventData const *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<BSTTuple<BSFixedString, ClipGeneratorData const *>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::BSTObjectArena();
template BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::BSTObjectArena();
template BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArenaScrapAlignAlloc<16>::BSTObjectArenaScrapAlignAlloc();
template BSTPoint2<char, BSTPointDefaultOps<char>>::BSTPoint2(char, char);
template BSTPoint2<float, BSTPointDefaultOps<float>>::BSTPoint2(float, float);
template BSTPoint2Base<char>::BSTPoint2Base(BSTPoint2Base<char> const &);
template BSTPoint2Base<char>::BSTPoint2Base(char, char);
template BSTPoint2Base<float>::BSTPoint2Base(BSTPoint2Base<float> const &);
template BSTPoint2Base<float>::BSTPoint2Base(float, float);
template BSTScatterTable<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator, 32>::BSTScatterTable();
template BSTScatterTable<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator, 8>::BSTScatterTable();
template BSTScatterTable<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<unsigned __int64>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BSFixedString, short>::BSTScatterTableDefaultKVStorage(BSFixedString const &, short const &);
template BSTScatterTableDefaultKVStorage<BSFixedString, unsigned short>::BSTScatterTableDefaultKVStorage(BSFixedString const &, unsigned short const &);
template BSTScatterTableDefaultKVStorage<BSFixedString, BSTTuple<float, bool>>::BSTScatterTableDefaultKVStorage(BSFixedString const &, BSTTuple<float, bool> const &);
template BSTScatterTableDefaultKVStorage<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>>::BSTScatterTableDefaultKVStorage(BSFixedString const &, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> const &);
template BSTScatterTableDefaultKVStorage<BSFixedString, BSFixedString>::BSTScatterTableDefaultKVStorage(BSFixedString const &, BSFixedString const &);
template BSTScatterTableDefaultKVStorage<unsigned __int64, NiPoint3>::BSTScatterTableDefaultKVStorage(unsigned __int64 const &, NiPoint3 const &);
template BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, short const &);
template BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, unsigned short const &);
template BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, BSTTuple<float, bool> const &);
template BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> const &);
template BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, BSFixedString const &);
template BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage> *, unsigned __int64 const &, NiPoint3 const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<BSFixedString, short>::BSTScrapHashMap(unsigned int);
template BSTScrapHashMap<BSFixedString, unsigned short>::BSTScrapHashMap(unsigned int);
template BSTScrapHashMap<BSFixedString, BSTTuple<float, bool>>::BSTScrapHashMap(BSTScrapHashMap<BSFixedString, BSTTuple<float, bool>> const &);
template BSTScrapHashMap<BSFixedString, BSTTuple<float, bool>>::BSTScrapHashMap();
template BSTScrapHashMap<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>>::BSTScrapHashMap(unsigned int);
template BSTScrapHashMap<unsigned __int64, NiPoint3>::BSTScrapHashMap();
template BSTScrapSet<SubgraphIdentifier>::BSTScrapSet();
template BSTScrapSet<BSFixedString>::BSTScrapSet();
template BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<AnimationSpeedContour>, 32, ::BSTSingletonImplicit>>::BSTSingletonImplicit();
template BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<IAnimationStanceData>, 4, ::BSTSingletonImplicit>>::BSTSingletonImplicit();
template BSTSmallArray<LoadedBehavior, 1>::BSTSmallArray();
template BSTSmallArray<BSFixedString, 1>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<8>::BSTSmallArrayHeapAllocator();
template BSTSmallArrayHeapAllocator<16>::BSTSmallArrayHeapAllocator();
template BSTSmallArrayHeapAllocator<640>::BSTSmallArrayHeapAllocator();
template BSTSmallArrayHeapAllocator<192>::BSTSmallArrayHeapAllocator();
template BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<BoundAnimationData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<IAnimationStanceData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(IAnimationStanceData *);
template BSTStaticHashMap<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::BSTStaticHashMap();
template BSTStaticHashMap<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::BSTStaticHashMap();
template BSTTuple<hkQuaternionf const, hkQuaternionf const>::BSTTuple(hkQuaternionf const &, hkQuaternionf const &);
template BSTTuple<hkVector4f const, hkVector4f const>::BSTTuple(hkVector4f const &, hkVector4f const &);
template BSTTuple<int, int>::BSTTuple(int const &, int const &);
template BSTTuple<float, float>::BSTTuple(float const &, float const &);
template BSTTuple<float, float>::BSTTuple(BSTTuple<float, float> const &);
template BSTTuple<float, BSFixedString>::BSTTuple(float const &, BSFixedString const &);
template BSTTuple<float, BSFixedString>::BSTTuple(BSTTuple<float, BSFixedString> const &);
template BSTTuple<float, NiPoint3>::BSTTuple(float const &, NiPoint3 const &);
template BSTTuple<float, NiQuaternion>::BSTTuple(float const &, NiQuaternion const &);
template BSTTuple<float, bool>::BSTTuple(float const &, bool const &);
template BSTTuple<float, bool>::BSTTuple(BSTTuple<float, bool> const &);
template BSTTuple<char const *, unsigned int>::BSTTuple(char const *const &, unsigned int const &);
template BSTTuple<BGSVoiceType const *, TESNPC *>::BSTTuple(BGSVoiceType const *const &, TESNPC *const &);
template BSTTuple<BSSpeedSampleStateData, bool>::BSTTuple();
template BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>::BSTTuple(BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> const &);
template BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>::BSTTuple();
template BSTTuple<BSFixedString, ClipGeneratorData const *>::BSTTuple(BSTTuple<BSFixedString, ClipGeneratorData const *> &&);
template BSTTuple<BSFixedString, ClipGeneratorData const *>::BSTTuple(BSFixedString const &, ClipGeneratorData const *const &);
template BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>::BSTTuple(BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData> &&);
template BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>::BSTTuple(BSFixedString const &, BGSSynchronizedAnimationManager::SceneEventData const &);
template BSTTuple<BSFixedString, SubgraphIdentifier>::BSTTuple(BSTTuple<BSFixedString, SubgraphIdentifier> const &);
template BSTTuple<BSFixedString, SubgraphIdentifier>::BSTTuple(BSFixedString const &, SubgraphIdentifier const &);
template BSTTuple<BSFixedString, BSFixedString>::BSTTuple(BSTTuple<BSFixedString, BSFixedString> &&);
template BSTTuple<BSFixedString, BSFixedString>::BSTTuple(BSFixedString const &, BSFixedString const &);
template BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>::BSTTuple(BSFixedString const &, AnimationClipDataSingleton::AnimationClipData const &);
template BSTTuple<hkbNodeType, BSFixedString>::BSTTuple(BSTTuple<hkbNodeType, BSFixedString> &&);
template BSTTuple<hkbNodeType, BSFixedString>::BSTTuple(BSTTuple<hkbNodeType, BSFixedString> const &);
template BSTTuple<hkbNodeType, BSFixedString>::BSTTuple(hkbNodeType const &, BSFixedString const &);
template BSTTuple<hkbNodeType, BSFixedString>::BSTTuple();
template TupleUtils::BothObjectsComparisonFunctor<BSFixedString, SubgraphIdentifier>::BothObjectsComparisonFunctor();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTTuple<float, bool>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>>>::CopyKV<BSTHashMapTraits<BSFixedString, BSTTuple<float, bool>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>>>::CopyKV(BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTTuple<float, bool>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>>> *);
template DynamicMemoryManagementPol<char, -1>::DynamicMemoryManagementPol();
template TupleUtils::FirstObjectSortingFunctor<float, BSFixedString>::FirstObjectSortingFunctor();
template FixedLengthMemoryManagementPol<char, 260>::FixedLengthMemoryManagementPol();
template BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::RHandleType(BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> const &);
template BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::RHandleType();
template BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<AnimationSpeedContour> const *>::ScatterTableType();
template BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IAnimationStanceData> const *>::ScatterTableType();
template TupleUtils::SecondObjectComparisonFunctor<hkbNodeType, BSFixedString>::SecondObjectComparisonFunctor();
template SettingT<INISettingCollection>::SettingT(char const *, char const *);
template SettingT<INISettingCollection>::SettingT(char const *, int);
template SettingT<INISettingCollection>::SettingT(char const *, unsigned int);
template hkArray<unsigned int, hkContainerHeapAllocator>::hkArray(int);
template hkArray<hkbAnimationBindingWithTriggers *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRefPtr<hkbAssetBundle>, hkContainerHeapAllocator>::hkArray();
template hkArray<hkStringPtr, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<unsigned int>::hkArrayBase();
template hkArrayBase<hkbAnimationBindingWithTriggers *>::hkArrayBase();
template hkArrayBase<hkbNodeChildInfo>::hkArrayBase();
template hkArrayBase<hkRefPtr<hkbAssetBundle>>::hkArrayBase();
template hkArrayBase<hkStringPtr>::hkArrayBase();
template hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::hkBitFieldBase();
template hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::hkBitFieldStorage();
template hkQueue<hkbEvent>::hkQueue();
template hkRefPtr<hkaAnimationBinding>::hkRefPtr(hkRefPtr<hkaAnimationBinding> const &);
template hkRefPtr<hkaAnimationBinding>::hkRefPtr(hkaAnimationBinding *);
template hkRefPtr<hkbAnimationBindingSet>::hkRefPtr();
template hkRefPtr<hkbAnimationBindingWithTriggers>::hkRefPtr(hkRefPtr<hkbAnimationBindingWithTriggers> const &);
template hkRefPtr<hkbAnimationBindingWithTriggers>::hkRefPtr();
template hkRefPtr<hkbBehaviorGraph>::hkRefPtr();
template hkRefPtr<hkbCharacterSetup>::hkRefPtr(hkRefPtr<hkbCharacterSetup> const &);
template hkRefPtr<hkbCharacterSetup>::hkRefPtr();
template hkRefPtr<hkbProjectData>::hkRefPtr(hkRefPtr<hkbProjectData> const &);
template hkRefPtr<hkbProjectData>::hkRefPtr();
template hkStringMap<int, hkContainerHeapAllocator>::hkStringMap();
template BSTAlignedHeapArrayAllocator<16>::Allocator::Allocator();
template BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor::AllocatorFunctor(BSTAlignedHeapArrayAllocatorBase *);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScrapSet<BSFixedString>::Entry::Entry(BSTScrapSet<BSFixedString>::Entry const &);
template BSTScrapSet<BSFixedString>::Entry::Entry();
template BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTTuple<BSFixedString, BSFixedString> *, BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData> *, BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator::Iterator(AnimationSpeedInformationTypes::AnimationStateAdjustment *, BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Page *);
template BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator::Iterator(BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator const &);
template BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(AnimationClipDataSingleton::ClipGeneratorOutputData *, BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(LoadedBehavior *, BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSFixedString *, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<ImportantEventData const *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<ImportantEventData const *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSTTuple<BSFixedString, ClipGeneratorData const *>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSFixedString, ClipGeneratorData const *>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page::Page(BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page **&);
template BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSStringT<char, -1, ::DynamicMemoryManagementPol>::~BSStringT();
template BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::~BSStringT();
template BSTArray<unsigned short, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<int, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>>::~BSTArray();
template BSTArray<IDLE_ANIM_ROOT const *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<hkbStateMachine::TransitionInfo const *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<int, int>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<float, float>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<float, NiPoint3>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<float, NiQuaternion>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<BGSVoiceType const *, TESNPC *>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<BSSpeedSampleStateData, bool>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<BSFixedString, SubgraphIdentifier>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<ImportantEventData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<16>>::~BSTArray();
template BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<SubgraphIdentifier, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTSmartPointer<BoundAnimationData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::~BSTArray();
template BSTArray<BSFixedString, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPoint2, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<hkQsTransformf, BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>>::~BSTArrayAllocatorFunctor();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>>::~BSTArrayAllocatorFunctor();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<640>>::~BSTArrayAllocatorFunctor();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<192>>::~BSTArrayAllocatorFunctor();
template BSTArrayConstIterator<BGSKeyword *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<TESForm *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<IDLE_ANIM_ROOT const *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<float, BSFixedString>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<char const *, unsigned int>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<BSFixedString, SubgraphIdentifier>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<hkbNodeType, BSFixedString>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSFixedString>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSKeyword *>::~BSTArrayIterator();
template BSTArrayIterator<TESForm *>::~BSTArrayIterator();
template BSTArrayIterator<IDLE_ANIM_ROOT const *>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<float, BSFixedString>>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<char const *, unsigned int>>::~BSTArrayIterator();
template BSTArrayIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template BSTBTree<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree();
template BSTBTree<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree();
template BSTBTree<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree();
template BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy();
template BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy();
template BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy();
template BSTDefaultScatterTable<BSFixedString, int>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedString, BSFixedString>::~BSTDefaultScatterTable();
template BSTDefaultScrapScatterTable<BSFixedString, short>::~BSTDefaultScrapScatterTable();
template BSTDefaultScrapScatterTable<BSFixedString, unsigned short>::~BSTDefaultScrapScatterTable();
template BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>::~BSTDefaultScrapScatterTable();
template BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>>::~BSTDefaultScrapScatterTable();
template BSTDefaultScrapScatterTable<unsigned __int64, NiPoint3>::~BSTDefaultScrapScatterTable();
template BSTFactoryManager<BSFixedString, IBSTCreator<AnimationSpeedContour>, 32, ::BSTSingletonImplicit>::~BSTFactoryManager();
template BSTFactoryManager<BSFixedString, IBSTCreator<IAnimationStanceData>, 4, ::BSTSingletonImplicit>::~BSTFactoryManager();
template BSTHashMap<BSFixedString, int, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType>::~BSTHashMap();
template BSTHashMap<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType>::~BSTHashMap();
template BSTHashMap<BSFixedString, BSFixedString, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<hkbNode *, hkbNode *, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<SubgraphIdentifier, SubgraphIdentifier, BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, short, BSTDefaultScrapScatterTable<BSFixedString, short>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned short, BSTDefaultScrapScatterTable<BSFixedString, unsigned short>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<AnimationSpeedContour> const *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IAnimationStanceData> const *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTTuple<float, bool>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTDefaultScatterTable<BSFixedString, BSFixedString>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, NiPoint3, BSTDefaultScrapScatterTable<unsigned __int64, NiPoint3>>>::~BSTHashMapBase();
template BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<ImportantEventData const *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<BSTTuple<BSFixedString, ClipGeneratorData const *>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::~BSTObjectArena();
template BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::~BSTObjectArena();
template BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArenaScrapAlignAlloc<16>::~BSTObjectArenaScrapAlignAlloc();
template BSTScatterTable<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator, 32>::~BSTScatterTable();
template BSTScatterTable<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<unsigned __int64>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BSFixedString, short>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<BSFixedString, unsigned short>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<BSFixedString, int>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<AnimationSpeedContour> const *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IAnimationStanceData> const *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<BSFixedString, BSTTuple<float, bool>>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<BSFixedString, BSFixedString>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<BSFixedString, short>::~BSTScrapHashMap();
template BSTScrapHashMap<BSFixedString, unsigned short>::~BSTScrapHashMap();
template BSTScrapHashMap<BSFixedString, BSTTuple<float, bool>>::~BSTScrapHashMap();
template BSTScrapHashMap<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>>::~BSTScrapHashMap();
template BSTScrapHashMap<unsigned __int64, NiPoint3>::~BSTScrapHashMap();
template BSTScrapSet<hkbNode *>::~BSTScrapSet();
template BSTScrapSet<SubgraphIdentifier>::~BSTScrapSet();
template BSTScrapSet<BSFixedString>::~BSTScrapSet();
template BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<AnimationSpeedContour>, 32, ::BSTSingletonImplicit>>::~BSTSingletonImplicit();
template BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<IAnimationStanceData>, 4, ::BSTSingletonImplicit>>::~BSTSingletonImplicit();
template BSTSmallArray<BSFixedString, 1>::~BSTSmallArray();
template BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BoundAnimationData, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>::~BSTSmartPointer();
template BSTSmartPointer<IAnimationStanceData, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount>::~BSTSmartPointer();
template BSTStaticHashMap<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::~BSTStaticHashMap();
template BSTStaticHashMap<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::~BSTStaticHashMap();
template BSTTuple<float, BSFixedString>::~BSTTuple();
template BSTTuple<BSSpeedSampleStateData, bool>::~BSTTuple();
template BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>::~BSTTuple();
template BSTTuple<BSFixedString, ClipGeneratorData const *>::~BSTTuple();
template BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>::~BSTTuple();
template BSTTuple<BSFixedString, SubgraphIdentifier>::~BSTTuple();
template BSTTuple<BSFixedString, BSFixedString>::~BSTTuple();
template BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>::~BSTTuple();
template BSTTuple<hkbNodeType, BSFixedString>::~BSTTuple();
template DynamicMemoryManagementPol<char, -1>::~DynamicMemoryManagementPol();
template FixedLengthMemoryManagementPol<char, 260>::~FixedLengthMemoryManagementPol();
template BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<AnimationSpeedContour> const *>::~ScatterTableType();
template BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IAnimationStanceData> const *>::~ScatterTableType();
template hkArray<unsigned int, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbAnimationBindingWithTriggers *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hkbAssetBundle>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkStringPtr, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<unsigned int>::~hkArrayBase();
template hkArrayBase<hkbAnimationBindingWithTriggers *>::~hkArrayBase();
template hkArrayBase<hkbNodeChildInfo>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hkbAssetBundle>>::~hkArrayBase();
template hkArrayBase<hkStringPtr>::~hkArrayBase();
template hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::~hkBitFieldBase();
template hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::~hkBitFieldStorage();
template hkLocalArray<hkbNodeChildInfo>::~hkLocalArray();
template hkQueue<hkbEvent>::~hkQueue();
template hkRefPtr<hkaAnimationBinding>::~hkRefPtr();
template hkRefPtr<hkbAnimationBindingSet>::~hkRefPtr();
template hkRefPtr<hkbAnimationBindingWithTriggers>::~hkRefPtr();
template hkRefPtr<hkbAssetBundle>::~hkRefPtr();
template hkRefPtr<hkbBehaviorGraph>::~hkRefPtr();
template hkRefPtr<hkbCharacterSetup>::~hkRefPtr();
template hkRefPtr<hkbProjectData>::~hkRefPtr();
template hkStringMap<int, hkContainerHeapAllocator>::~hkStringMap();
template BSTAlignedHeapArrayAllocator<16>::Allocator::~Allocator();
template BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor::~AllocatorFunctor();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScrapSet<hkbNode *>::Entry::~Entry();
template BSTScrapSet<SubgraphIdentifier>::Entry::~Entry();
template BSTScrapSet<BSFixedString>::Entry::~Entry();
template BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template void hkRefPtr<hkbAssetBundle>::operator delete(void *, unsigned __int64);
template BSStaticStringT<260> & BSStaticStringT<260>::operator=(char const *);
template BSTPoint2Base<char> & BSTPoint2Base<char>::operator=(BSTPoint2Base<char> const &);
template BSTPoint2Base<float> & BSTPoint2Base<float>::operator=(BSTPoint2Base<float> const &);
template BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>::operator=(AnimationSpeedContour *);
template BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount> const & BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount>::operator=(BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount> const &);
template BSTTuple<float, bool> & BSTTuple<float, bool>::operator=(BSTTuple<float, bool> const &);
template BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> & BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>::operator=(BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> const &);
template BSTTuple<hkbNodeType, BSFixedString> & BSTTuple<hkbNodeType, BSFixedString>::operator=(BSTTuple<hkbNodeType, BSFixedString> const &);
template BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(BSFixedString const &);
template BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> & BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::operator=(BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs> *);
template void hkRefPtr<hkaAnimationBinding>::operator=(hkaAnimationBinding *);
template void hkRefPtr<hkbAnimationBindingSet>::operator=(hkbAnimationBindingSet *);
template void hkRefPtr<hkbAnimationBindingWithTriggers>::operator=(hkRefPtr<hkbAnimationBindingWithTriggers> const &);
template void hkRefPtr<hkbBehaviorGraph>::operator=(hkbBehaviorGraph *);
template void hkRefPtr<hkbCharacterSetup>::operator=(hkRefPtr<hkbCharacterSetup> const &);
template void hkRefPtr<hkbCharacterSetup>::operator=(hkbCharacterSetup *);
template void hkRefPtr<hkbProjectData>::operator=(hkRefPtr<hkbProjectData> const &);
template void hkRefPtr<hkbProjectData>::operator=(hkbProjectData *);
template BSTScrapSet<BSFixedString>::Entry const & BSTScrapSet<BSFixedString>::Entry::operator=(BSTScrapSet<BSFixedString>::Entry const &);
template BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(BSFixedString const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(short const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned short const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSTTuple<float, bool> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSFixedString const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(NiPoint3 const &);
template bool BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>::operator==(AnimationSpeedContour const *) const;
template bool BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>::operator==(BSResource::SDirectory2::Cursor const *) const;
template bool BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount>::operator==(hkbBehaviorGraph const *) const;
template hkBool hkEnum<hkbVariableBindingSet::Binding::BindingType, signed char>::operator==(hkbVariableBindingSet::Binding::BindingType) const;
template hkBool hkEnum<hkbStateMachine::StartStateMode, signed char>::operator==(hkbStateMachine::StartStateMode) const;
template bool BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator::operator==(BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator const &) const;
template bool BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<BGSKeyword *>::operator!=(BSTArrayConstIterator<BGSKeyword *> const &) const;
template bool BSTArrayConstIterator<TESForm *>::operator!=(BSTArrayConstIterator<TESForm *> const &) const;
template bool BSTArrayConstIterator<IDLE_ANIM_ROOT const *>::operator!=(BSTArrayConstIterator<IDLE_ANIM_ROOT const *> const &) const;
template bool BSTArrayConstIterator<BSTTuple<float, BSFixedString>>::operator!=(BSTArrayConstIterator<BSTTuple<float, BSFixedString>> const &) const;
template bool BSTArrayConstIterator<BSTTuple<char const *, unsigned int>>::operator!=(BSTArrayConstIterator<BSTTuple<char const *, unsigned int>> const &) const;
template bool BSTArrayConstIterator<BSTTuple<BSFixedString, SubgraphIdentifier>>::operator!=(BSTArrayConstIterator<BSTTuple<BSFixedString, SubgraphIdentifier>> const &) const;
template bool BSTArrayConstIterator<BSTTuple<hkbNodeType, BSFixedString>>::operator!=(BSTArrayConstIterator<BSTTuple<hkbNodeType, BSFixedString>> const &) const;
template bool BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTArrayConstIterator<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>>::operator!=(BSTArrayConstIterator<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>> const &) const;
template bool BSTArrayConstIterator<BSFixedString>::operator!=(BSTArrayConstIterator<BSFixedString> const &) const;
template bool BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>::operator!=(AnimationSpeedContour const *) const;
template bool BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>::operator!=(BSResource::SDirectory2::Cursor const *) const;
template bool BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount>::operator!=(hkbBehaviorGraph const *) const;
template bool BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::operator!=(BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs> const *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator::operator!=(BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator const &) const;
template bool BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template unsigned short const & BSTArray<unsigned short, BSScrapArrayAllocator>::operator[](unsigned int) const;
template int & BSTArray<int, BSScrapArrayAllocator>::operator[](unsigned int);
template int const & BSTArray<int, BSScrapArrayAllocator>::operator[](unsigned int) const;
template IDLE_ANIM_ROOT const *const & BSTArray<IDLE_ANIM_ROOT const *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template TESIdleForm const *& BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::operator[](unsigned int);
template hkbStateMachine::TransitionInfo const *& BSTArray<hkbStateMachine::TransitionInfo const *, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<int, int> const & BSTArray<BSTTuple<int, int>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<float, float> const & BSTArray<BSTTuple<float, float>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<float, BSFixedString> const & BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<char const *, unsigned int> & BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<BGSVoiceType const *, TESNPC *> & BSTArray<BSTTuple<BGSVoiceType const *, TESNPC *>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<BGSVoiceType const *, TESNPC *> const & BSTArray<BSTTuple<BGSVoiceType const *, TESNPC *>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<BSSpeedSampleStateData, bool> & BSTArray<BSTTuple<BSSpeedSampleStateData, bool>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<BSSpeedSampleStateData, bool> const & BSTArray<BSTTuple<BSSpeedSampleStateData, bool>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<BSFixedString, SubgraphIdentifier> const & BSTArray<BSTTuple<BSFixedString, SubgraphIdentifier>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<hkbNodeType, BSFixedString> & BSTArray<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<hkbNodeType, BSFixedString> const & BSTArray<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSSpeedSampleStateData::DirectionSampleData & BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::operator[](unsigned int);
template ImportantEventData const & BSTArray<ImportantEventData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template LoadedBehavior & BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<16>>::operator[](unsigned int);
template AnimationSpeedInformationTypes::RequestedSpeed & BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>::operator[](unsigned int);
template BShkbUtils::StateRecursionData & BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::operator[](unsigned int);
template SubgraphIdentifier & BSTArray<SubgraphIdentifier, BSTArrayHeapAllocator>::operator[](unsigned int);
template SubgraphIdentifier const & BSTArray<SubgraphIdentifier, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSStringT<char, -1, ::DynamicMemoryManagementPol> & BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSFixedString & BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int);
template BSFixedString const & BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int) const;
template BSFixedString const & BSTArray<BSFixedString, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiPoint2 & BSTArray<NiPoint2, BSTArrayHeapAllocator>::operator[](unsigned int);
template hkQsTransformf & BSTArray<hkQsTransformf, BSTAlignedHeapArrayAllocator<16>::Allocator>::operator[](unsigned int);
template short const & hkArrayBase<short>::operator[](int) const;
template int & hkArrayBase<int>::operator[](int);
template int const & hkArrayBase<int>::operator[](int) const;
template hkbNodeInfo *& hkArrayBase<hkbNodeInfo *>::operator[](int);
template hkbStateMachine::StateInfo *& hkArrayBase<hkbStateMachine::StateInfo *>::operator[](int);
template hkbBlenderGeneratorChild *& hkArrayBase<hkbBlenderGeneratorChild *>::operator[](int);
template hkbBlenderGeneratorChild *const & hkArrayBase<hkbBlenderGeneratorChild *>::operator[](int) const;
template hkaAnnotationTrack::Annotation const & hkArrayBase<hkaAnnotationTrack::Annotation>::operator[](int) const;
template hkbVariableBindingSet::Binding & hkArrayBase<hkbVariableBindingSet::Binding>::operator[](int);
template hkbBehaviorGraph::StateMachineInfo const & hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::operator[](int) const;
template hkbNodeChildInfo & hkArrayBase<hkbNodeChildInfo>::operator[](int);
template hkbVariableBounds & hkArrayBase<hkbVariableBounds>::operator[](int);
template hkbStateMachine::TransitionInfo & hkArrayBase<hkbStateMachine::TransitionInfo>::operator[](int);
template hkbStateMachine::TransitionInfo const & hkArrayBase<hkbStateMachine::TransitionInfo>::operator[](int) const;
template hkStringPtr & hkArrayBase<hkStringPtr>::operator[](int);
template hkaAnnotationTrack & hkArrayBase<hkaAnnotationTrack>::operator[](int);
template hkaAnnotationTrack const & hkArrayBase<hkaAnnotationTrack>::operator[](int) const;
template hkaBone const & hkArrayBase<hkaBone>::operator[](int) const;
template hkbClipTrigger & hkArrayBase<hkbClipTrigger>::operator[](int);
template hkbVariableInfo & hkArrayBase<hkbVariableInfo>::operator[](int);
template hkbVariableValue & hkArrayBase<hkbVariableValue>::operator[](int);
template hkbVariableValue const & hkArrayBase<hkbVariableValue>::operator[](int) const;
template struct EmitConversion<BSStringT<char, -1, ::DynamicMemoryManagementPol>, char const *>;
template struct EmitConversion<BSStringT<char, 260, ::FixedLengthMemoryManagementPol>, char const *>;
template struct EmitConversion<hkEnum<hkbVariableInfo::VariableType, signed char>, hkbVariableInfo::VariableType>;
template struct EmitConversion<hkEnum<hkbNodeType, unsigned char>, hkbNodeType>;
template struct EmitConversion<hkRefPtr<hkaAnimatedReferenceFrame const>, hkaAnimatedReferenceFrame const *>;
template struct EmitConversion<hkRefPtr<hkaSkeleton const>, hkaSkeleton const *>;
template struct EmitConversion<hkRefPtr<hkbStateMachine::TransitionInfoArray>, hkbStateMachine::TransitionInfoArray *>;
template struct EmitConversion<hkRefPtr<hkaAnimation>, hkaAnimation *>;
template struct EmitConversion<hkRefPtr<hkaAnimationBinding>, hkaAnimationBinding *>;
template struct EmitConversion<hkRefPtr<hkbAnimationBindingSet>, hkbAnimationBindingSet *>;
template struct EmitConversion<hkRefPtr<hkbAnimationBindingWithTriggers>, hkbAnimationBindingWithTriggers *>;
template struct EmitConversion<hkRefPtr<hkbBehaviorGraph>, hkbBehaviorGraph *>;
template struct EmitConversion<hkRefPtr<hkbBehaviorGraphData>, hkbBehaviorGraphData *>;
template struct EmitConversion<hkRefPtr<hkbBehaviorGraphStringData>, hkbBehaviorGraphStringData *>;
template struct EmitConversion<hkRefPtr<hkbCharacterData>, hkbCharacterData *>;
template struct EmitConversion<hkRefPtr<hkbCharacterSetup>, hkbCharacterSetup *>;
template struct EmitConversion<hkRefPtr<hkbCharacterStringData>, hkbCharacterStringData *>;
template struct EmitConversion<hkRefPtr<hkbClipTriggerArray>, hkbClipTriggerArray *>;
template struct EmitConversion<hkRefPtr<hkbGenerator>, hkbGenerator *>;
template struct EmitConversion<hkRefPtr<hkbProjectData>, hkbProjectData *>;
template struct EmitConversion<hkRefPtr<hkbSymbolIdMap>, hkbSymbolIdMap *>;
template struct EmitConversion<hkRefPtr<hkbVariableBindingSet>, hkbVariableBindingSet *>;
template AnimationSpeedContour * BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template IAnimationStanceData * BSTSmartPointer<IAnimationStanceData, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs> * BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::operator->() const;
template hkaSkeleton const * hkRefPtr<hkaSkeleton const>::operator->() const;
template hkbStateMachine::TransitionInfoArray * hkRefPtr<hkbStateMachine::TransitionInfoArray>::operator->() const;
template hkaAnimation * hkRefPtr<hkaAnimation>::operator->() const;
template hkaAnimationBinding * hkRefPtr<hkaAnimationBinding>::operator->() const;
template hkbAnimationBindingSet * hkRefPtr<hkbAnimationBindingSet>::operator->() const;
template hkbAnimationBindingWithTriggers * hkRefPtr<hkbAnimationBindingWithTriggers>::operator->() const;
template hkbBehaviorGraph * hkRefPtr<hkbBehaviorGraph>::operator->() const;
template hkbBehaviorGraphData * hkRefPtr<hkbBehaviorGraphData>::operator->() const;
template hkbCharacterSetup * hkRefPtr<hkbCharacterSetup>::operator->() const;
template hkbClipTriggerArray * hkRefPtr<hkbClipTriggerArray>::operator->() const;
template hkbSymbolIdMap * hkRefPtr<hkbSymbolIdMap>::operator->() const;
template BSTTuple<BSFixedString, SubgraphIdentifier> const & BSTArrayConstIterator<BSTTuple<BSFixedString, SubgraphIdentifier>>::operator*() const;
template BSTTuple<hkbNodeType, BSFixedString> const & BSTArrayConstIterator<BSTTuple<hkbNodeType, BSFixedString>>::operator*() const;
template BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> const & BSTArrayConstIterator<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>>::operator*() const;
template BSFixedString const & BSTArrayConstIterator<BSFixedString>::operator*() const;
template BGSKeyword *& BSTArrayIterator<BGSKeyword *>::operator*() const;
template TESForm *& BSTArrayIterator<TESForm *>::operator*() const;
template IDLE_ANIM_ROOT const *& BSTArrayIterator<IDLE_ANIM_ROOT const *>::operator*() const;
template BSTTuple<float, BSFixedString> & BSTArrayIterator<BSTTuple<float, BSFixedString>>::operator*() const;
template BSTTuple<char const *, unsigned int> & BSTArrayIterator<BSTTuple<char const *, unsigned int>>::operator*() const;
template BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount> & BSTArrayIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template AnimationSpeedContour & BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template IAnimationStanceData & BSTSmartPointer<IAnimationStanceData, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSTTuple<BSFixedString, BSFixedString> & BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData> & BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template AnimationSpeedInformationTypes::AnimationStateAdjustment & BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator::operator*();
template AnimationClipDataSingleton::ClipGeneratorOutputData & BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template LoadedBehavior & BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSFixedString & BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayConstIterator<BSTTuple<BSFixedString, SubgraphIdentifier>> & BSTArrayConstIterator<BSTTuple<BSFixedString, SubgraphIdentifier>>::operator++();
template BSTArrayConstIterator<BSTTuple<hkbNodeType, BSFixedString>> & BSTArrayConstIterator<BSTTuple<hkbNodeType, BSFixedString>>::operator++();
template BSTArrayConstIterator<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>> & BSTArrayConstIterator<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>>::operator++();
template BSTArrayConstIterator<BSFixedString> & BSTArrayConstIterator<BSFixedString>::operator++();
template BSTArrayIterator<BGSKeyword *> & BSTArrayIterator<BGSKeyword *>::operator++();
template BSTArrayIterator<TESForm *> & BSTArrayIterator<TESForm *>::operator++();
template BSTArrayIterator<IDLE_ANIM_ROOT const *> & BSTArrayIterator<IDLE_ANIM_ROOT const *>::operator++();
template BSTArrayIterator<BSTTuple<float, BSFixedString>> & BSTArrayIterator<BSTTuple<float, BSFixedString>>::operator++();
template BSTArrayIterator<BSTTuple<char const *, unsigned int>> & BSTArrayIterator<BSTTuple<char const *, unsigned int>>::operator++();
template BSTArrayIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator & BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator::operator++();
template BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool ArrayEqualFunctor<unsigned short, unsigned short>::operator()(unsigned short const &, unsigned short const &) const;
template bool ArrayEqualFunctor<int, int>::operator()(int const &, int const &) const;
template bool ArrayEqualFunctor<IDLE_ANIM_ROOT const *, IDLE_ANIM_ROOT const *>::operator()(IDLE_ANIM_ROOT const *const &, IDLE_ANIM_ROOT const *const &) const;
template bool ArrayEqualFunctor<BSTTuple<float, float>, BSTTuple<float, float>>::operator()(BSTTuple<float, float> const &, BSTTuple<float, float> const &) const;
template bool ArrayEqualFunctor<ImportantEventData, ImportantEventData>::operator()(ImportantEventData const &, ImportantEventData const &) const;
template bool ArrayEqualFunctor<SubgraphIdentifier, SubgraphIdentifier>::operator()(SubgraphIdentifier const &, SubgraphIdentifier const &) const;
template bool ArrayEqualFunctor<BSFixedString, BSFixedString>::operator()(BSFixedString const &, BSFixedString const &) const;
template bool TupleUtils::BothObjectsComparisonFunctor<BSFixedString, SubgraphIdentifier>::operator()(BSTTuple<BSFixedString, SubgraphIdentifier> const &, BSTTuple<BSFixedString, SubgraphIdentifier> const &) const;
template BSContainer::ForEachResult BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTTuple<float, bool>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>>>::CopyKV<BSTHashMapTraits<BSFixedString, BSTTuple<float, bool>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>>>::operator()(BSFixedString const &, BSTTuple<float, bool> const &) const;
template int TupleUtils::FirstObjectSortingFunctor<float, BSFixedString>::operator()(BSTTuple<float, BSFixedString> const &, BSTTuple<float, BSFixedString> const &) const;
template bool TupleUtils::SecondObjectComparisonFunctor<hkbNodeType, BSFixedString>::operator()(BSTTuple<hkbNodeType, BSFixedString> const &, BSFixedString const &) const;
template BSContainer::ForEachResult BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(hkbNode *const &, hkbNode *const &);
template BSContainer::ForEachResult BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(SubgraphIdentifier const &, SubgraphIdentifier const &);
template BSContainer::ForEachResult BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(BSFixedString const &, BSFixedString const &);
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(BSFixedString const &);
template BSStaticStringT<260> & BSStaticStringT<260>::operator+=(BSStaticStringT<260> const &);
template BSStaticStringT<260> & BSStaticStringT<260>::operator+=(char const *);
template BSStringT<char, -1, ::DynamicMemoryManagementPol> & BSStringT<char, -1, ::DynamicMemoryManagementPol>::operator+=(char const *);
template BSStringT<char, 260, ::FixedLengthMemoryManagementPol> & BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::operator+=(char const *);
template hkbBehaviorGraph * BSTSmartPointerHavokRefCount<hkbBehaviorGraph>::Acquire(hkbBehaviorGraph *);
template AnimationSpeedContour * BSTSmartPointerIntrusiveRefCount<AnimationSpeedContour>::Acquire(AnimationSpeedContour *);
template BoundAnimationData * BSTSmartPointerIntrusiveRefCount<BoundAnimationData>::Acquire(BoundAnimationData *);
template IAnimationStanceData * BSTSmartPointerIntrusiveRefCount<IAnimationStanceData>::Acquire(IAnimationStanceData *);
template void BSResource::REntryCache<BSResource::EntryCacheTraits<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::AcquireWriteCtrl(BSSafeSleep &);
template unsigned int BSTArray<unsigned short, BSScrapArrayAllocator>::Add(unsigned short const &);
template unsigned int BSTArray<int, BSScrapArrayAllocator>::Add(int &&);
template unsigned int BSTArray<int, BSScrapArrayAllocator>::Add(int const &);
template unsigned int BSTArray<IDLE_ANIM_ROOT const *, BSScrapArrayAllocator>::Add(IDLE_ANIM_ROOT const *const &);
template unsigned int BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::Add(TESIdleForm const *const &);
template unsigned int BSTArray<hkbStateMachine::TransitionInfo const *, BSScrapArrayAllocator>::Add(hkbStateMachine::TransitionInfo const *&&);
template unsigned int BSTArray<BSTTuple<BSSpeedSampleStateData, bool>, BSScrapArrayAllocator>::Add();
template unsigned int BSTArray<BSTTuple<BSFixedString, SubgraphIdentifier>, BSScrapArrayAllocator>::Add(BSTTuple<BSFixedString, SubgraphIdentifier> const &);
template unsigned int BSTArray<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator>::Add(BSTTuple<hkbNodeType, BSFixedString> &&);
template unsigned int BSTArray<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator>::Add(BSTTuple<hkbNodeType, BSFixedString> const &);
template unsigned int BSTArray<ImportantEventData, BSTArrayHeapAllocator>::Add(ImportantEventData const &);
template unsigned int BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<16>>::Add(LoadedBehavior const &);
template unsigned int BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::Add(BSStringT<char, -1, ::DynamicMemoryManagementPol> &&);
template unsigned int BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Add(BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSTSmartPointer<BoundAnimationData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add(BSTSmartPointer<BoundAnimationData, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSScrapArrayAllocator>::Add(BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> const &);
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::Add(BSFixedString const &);
template unsigned int BSTArray<NiPoint2, BSTArrayHeapAllocator>::Add(NiPoint2 const &);
template unsigned int BSTArray<hkQsTransformf, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(hkQsTransformf const &);
template unsigned int BSTObjectArena<ImportantEventData const *, BSTObjectArenaScrapAlloc, 32>::Add(ImportantEventData const *&&);
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, ClipGeneratorData const *>, BSTObjectArenaScrapAlloc, 32>::Add(BSTTuple<BSFixedString, ClipGeneratorData const *> &&);
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Add(BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData> &&);
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Add(BSTTuple<BSFixedString, BSFixedString> &&);
template unsigned int BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::Add(AnimationClipDataSingleton::ClipGeneratorOutputData const &);
template unsigned int BSTObjectArena<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTObjectArenaScrapAlloc, 32>::Add(BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> const &);
template unsigned int BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Add(BSFixedString const &);
template bool BSTScrapSet<BSFixedString>::AddElementUnique(BSFixedString const &);
template unsigned int BSTArray<unsigned short, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<int, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<IDLE_ANIM_ROOT const *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<hkbStateMachine::TransitionInfo const *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<int, int>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<float, NiPoint3>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<float, NiQuaternion>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BGSVoiceType const *, TESNPC *>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BSSpeedSampleStateData, bool>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BSFixedString, SubgraphIdentifier>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<ImportantEventData, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<16>>::AddUninitialized();
template unsigned int BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTSmartPointer<BoundAnimationData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::AddUninitialized();
template unsigned int BSTArray<NiPoint2, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<hkQsTransformf, BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized();
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>>::Allocate(unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>>::Allocate(unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<640>>::Allocate(unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<192>>::Allocate(unsigned int, unsigned int) const;
template void * BSTObjectArenaScrapAlignAlloc<16>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template bool BSTSmallArrayHeapAllocator<8>::Allocate(unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<16>::Allocate(unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<640>::Allocate(unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<192>::Allocate(unsigned int, unsigned int);
template unsigned __int64 DynamicMemoryManagementPol<char, -1>::Allocate(unsigned __int64, char *&);
template unsigned __int64 FixedLengthMemoryManagementPol<char, 260>::Allocate(unsigned __int64, char *&);
template bool BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor::Allocate(unsigned int, unsigned int) const;
template struct Emit<unsigned __int64 (*)(), &BSGetTickCount>;
template struct Emit<bool (*)(), &BSIsDebuggerPresent>;
template struct Emit<unsigned __int64 (*)(unsigned __int64, unsigned __int64), &BSMAX>;
template struct Emit<unsigned __int64 (*)(unsigned __int64, unsigned __int64), &BSMIN>;
template struct Emit<float (*)(float), &BSSqrt>;
template struct Emit<void (*)(float &, float, float), &BSWrap>;
template struct Emit<void (*)(void *, int, unsigned __int64), &BSmemset>;
template struct Emit<int (*)(char *, unsigned __int64, const char *), &BSstrcat>;
template struct Emit<int (*)(char *, unsigned __int64, const char *), &BSstrcpy>;
template struct Emit<bool (*)(const char *), &BSstrempty>;
template struct Emit<const char * (*)(const char *, const char *), &BSstristr>;
template struct Emit<unsigned __int64 (*)(const char *), &BSstrlen>;
template struct Emit<int (*)(char *, unsigned __int64), &BSstrlwr>;
template struct Emit<int (*)(char *, const char *, unsigned __int64), &BSstrncpy>;
template struct Emit<int (*)(const char *, const char *, unsigned __int64), &BSstrnicmp>;
template struct Emit<char * (*)(char *, const char *, char **), &BSstrtok>;
template struct Emit<unsigned __int64 (*)(const char *, char **, int), &BSstrtoul>;
template struct Emit<int (*)(char *, unsigned __int64, const char *, char *), &BSvsprintf>;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTDefaultScatterTable<BSFixedString, BSFixedString>>>::Begin() const;
template BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Begin() const;
template BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template unsigned int BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>>::CallUserFlush(BSResource::IEntryDB::NotifyLoadDone *, unsigned int, BSIntToType<0>);
template bool BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>>::CallWaitForEntry(BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs> *, bool, unsigned int, BSResource::IEntryDB &, BSIntToType<0>);
template void BSTArray<unsigned short, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<int, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>>::Clear(bool);
template void BSTArray<IDLE_ANIM_ROOT const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<hkbStateMachine::TransitionInfo const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<int, int>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<float, float>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<float, NiPoint3>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<float, NiQuaternion>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BGSVoiceType const *, TESNPC *>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BSSpeedSampleStateData, bool>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BSFixedString, SubgraphIdentifier>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<ImportantEventData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<16>>::Clear(bool);
template void BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<SubgraphIdentifier, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<BoundAnimationData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::Clear(bool);
template void BSTArray<BSFixedString, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPoint2, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<hkQsTransformf, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>>>>::Clear(bool);
template void BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<ImportantEventData const *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, ClipGeneratorData const *>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Clear(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Clear(bool);
template void BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSResource::REntryCache<BSResource::EntryCacheTraits<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::Clear();
template void BSResource::EntryDB<BShkbHkxDB::DBTraits>::ClearCache();
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>>::ClearCache();
template void BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<ImportantEventData const *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, ClipGeneratorData const *>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::ClearFront(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::ClearFront(bool);
template void BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTArray<BSTTuple<BSSpeedSampleStateData, bool>, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<16>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<SubgraphIdentifier, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, short const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, unsigned short const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, BSTTuple<float, bool> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, BSFixedString const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage> *, unsigned __int64 const &, NiPoint3 const &);
template void BSStringT<char, -1, ::DynamicMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template void BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template AnimationSpeedContour * BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>::Create(BSFixedString const &);
template IAnimationStanceData * BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4>::Create(BSFixedString const &);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>>::Deallocate() const;
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>>::Deallocate() const;
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<640>>::Deallocate() const;
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<192>>::Deallocate() const;
template void BSTObjectArenaScrapAlignAlloc<16>::Deallocate(void *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTSmallArrayHeapAllocator<8>::Deallocate();
template void BSTSmallArrayHeapAllocator<16>::Deallocate();
template void BSTSmallArrayHeapAllocator<640>::Deallocate();
template void BSTSmallArrayHeapAllocator<192>::Deallocate();
template void DynamicMemoryManagementPol<char, -1>::Deallocate(char *&);
template void FixedLengthMemoryManagementPol<char, 260>::Deallocate(char *&);
template void StaticAllocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>, 32>::Deallocate(BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage> *) const;
template void StaticAllocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage>, 8>::Deallocate(BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTAlignedHeapArrayAllocator<16>::Allocator::Deallocate();
template void BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor::Deallocate() const;
template void BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template void BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::DestructEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<unsigned short, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<int, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSKeyword const *, BSTSmallArrayHeapAllocator<8>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<IDLE_ANIM_ROOT const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<hkbStateMachine::TransitionInfo const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<int, int>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<float, float>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<float, NiPoint3>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<float, NiQuaternion>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BGSVoiceType const *, TESNPC *>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSSpeedSampleStateData, bool>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSFixedString, SubgraphIdentifier>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<ImportantEventData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<16>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<SubgraphIdentifier, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<BoundAnimationData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSFixedString, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPoint2, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<hkQsTransformf, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTDefaultScatterTable<BSFixedString, BSFixedString>>>::End() const;
template BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::End() const;
template BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template struct Emit<float (*)(float), &FloatCeil>;
template struct Emit<int (*)(float), &FloatToIntCeil>;
template struct Emit<float (*)(float), &FloatTrim>;
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>>::FlushReleaseQueue();
template void BSResource::EntryDB<BShkbHkxDB::DBTraits>::FlushReleases(bool);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>>::ForceLoadEntry(BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs> *, BSResource::IEntryDB &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, short, BSTDefaultScrapScatterTable<BSFixedString, short>>>::GetAt(BSFixedString const &, short &) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned short, BSTDefaultScrapScatterTable<BSFixedString, unsigned short>>>::GetAt(BSFixedString const &, unsigned short &) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>::GetAt(BSFixedString const &, int &) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<AnimationSpeedContour> const *>>>::GetAt(BSFixedString const &, IBSTCreator<AnimationSpeedContour> const *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IAnimationStanceData> const *>>>::GetAt(BSFixedString const &, IBSTCreator<IAnimationStanceData> const *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTTuple<float, bool>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>>>::GetAt(BSFixedString const &, BSTTuple<float, bool> &) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>>>>::GetAt(BSFixedString const &, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> &) const;
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTDefaultScatterTable<BSFixedString, BSFixedString>>>::GetAt(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, BSFixedString &, BSFixedString &) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, NiPoint3, BSTDefaultScrapScatterTable<unsigned __int64, NiPoint3>>>::GetAt(unsigned __int64 const &, NiPoint3 &) const;
template BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template BSTScatterTableEntry<BSFixedString, BoundAnimationData *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BoundAnimationData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BoundAnimationData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, BoundAnimationData *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::GetAt(BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned __int64 const &) const;
template TESForm *const & NiTLargeArray<TESForm *, NiTMallocInterface<TESForm *>>::GetAt(unsigned int) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, short &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, unsigned short &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, int &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BoundAnimationData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BoundAnimationData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, BoundAnimationData *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::GetAtImpl(BSFixedString const &, IBSTCreator<AnimationSpeedContour> const *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, IBSTCreator<IAnimationStanceData> const *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, BSTTuple<float, bool> &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, BSFixedString &, BSFixedString &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned __int64 const &, NiPoint3 &) const;
template IBSTCreator<AnimationSpeedContour> const * BSTFactoryManager<BSFixedString, IBSTCreator<AnimationSpeedContour>, 32, ::BSTSingletonImplicit>::GetFactory(BSFixedString const &);
template IBSTCreator<IAnimationStanceData> const * BSTFactoryManager<BSFixedString, IBSTCreator<IAnimationStanceData>, 4, ::BSTSingletonImplicit>::GetFactory(BSFixedString const &);
template BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> const & BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>::GetFirst() const;
template bool BSTScrapSet<BSFixedString>::GetIsElement(BSFixedString const &) const;
template NiPoint3 const * BSTInterpolatorData<NiPoint3>::GetItemData() const;
template NiQuaternion const * BSTInterpolatorData<NiQuaternion>::GetItemData() const;
template NiPoint3 * BSTInterpolatorData<NiPoint3>::GetItemDataRW() const;
template NiQuaternion * BSTInterpolatorData<NiQuaternion>::GetItemDataRW() const;
template BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> const & BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>::GetLast() const;
template AnimationSpeedInformationTypes::RequestedSpeed & BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>::GetLast();
template BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *);
template struct Emit<hkbBehaviorGraph * (*)(const BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> &), &GetPtr>;
template unsigned int NiTLargeArray<TESForm *, NiTMallocInterface<TESForm *>>::GetSize() const;
template unsigned short const * BSTInterpolatorData<NiPoint3>::GetTimeData() const;
template unsigned short const * BSTInterpolatorData<NiQuaternion>::GetTimeData() const;
template unsigned short * BSTInterpolatorData<NiPoint3>::GetTimeDataRW() const;
template unsigned short * BSTInterpolatorData<NiQuaternion>::GetTimeDataRW() const;
template struct Emit<BGSVoiceType * (TESActorBaseData::*)() const, &TESActorBaseData::GetVoiceType>;
template struct Emit<NiMatrix3 & (*)(NiMatrix3 &, const hkRotationf &), &HK2NI>;
template struct Emit<NiQuaternion & (*)(NiQuaternion &, const hkQuaternionf &), &HK2NI>;
template struct Emit<NiPoint3 & (*)(NiPoint3 &, const hkVector4f &), &HK2NINS>;
template unsigned int BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>::Hash(SubgraphIdentifier const &) const;
template unsigned int BSTScatterTableDefaultHashPolicy<unsigned __int64>::Hash(unsigned __int64 const &) const;
template BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, BoundAnimationData *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BoundAnimationData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BoundAnimationData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BoundAnimationData *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::HashToEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BoundAnimationData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BoundAnimationData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSStringT<char, -1, ::DynamicMemoryManagementPol>::Init();
template void BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::Init();
template bool BSTArray<unsigned short, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<int, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<hkbStateMachine::TransitionInfo const *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<float, float>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<float, NiPoint3>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<float, NiQuaternion>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<BSSpeedSampleStateData, bool>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<BSFixedString, SubgraphIdentifier>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTSmartPointer<BoundAnimationData, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<hkQsTransformf, BSTAlignedHeapArrayAllocator<16>::Allocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<BSTTuple<float, float>, BSScrapArrayAllocator>::Insert(unsigned int, BSTTuple<float, float> const &);
template bool BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator>::Insert(unsigned int, BSTTuple<float, BSFixedString> const &);
template bool BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Insert(unsigned int, BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTArray<BSTTuple<float, float>, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template bool BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template bool BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template short hkPointerMapCast<short, unsigned __int64>::LoadCast(unsigned __int64);
template int hkPointerMapCast<int, unsigned __int64>::LoadCast(unsigned __int64);
template hkArray<int, hkContainerHeapAllocator> * hkPointerMapCast<hkArray<int, hkContainerHeapAllocator> *, unsigned __int64>::LoadCast(unsigned __int64);
template void BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::MakeLower();
template void BSTArray<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template struct Emit<hkVector4f & (*)(hkVector4f &, const NiPoint3 &), &NI2HKNS>;
template BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, short const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, unsigned short const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::NoOpFunctor(BSFixedString const &, IBSTCreator<AnimationSpeedContour> const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, IBSTCreator<IAnimationStanceData> const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, BSTTuple<float, bool> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, BSFixedString const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned __int64 const &, NiPoint3 const &);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>>::OnWaitForEntry(BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs> *, bool, unsigned int, BSResource::IEntryDB &);
template char const * BSTObjectArena<ImportantEventData const *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<ImportantEventData const *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<BSTTuple<BSFixedString, ClipGeneratorData const *>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTTuple<BSFixedString, ClipGeneratorData const *>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::PageEnd(BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page const *);
template char const * BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::PageEnd(BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Page const *);
template char const * BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Page const *);
template ImportantEventData const *const * BSTObjectArena<ImportantEventData const *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<ImportantEventData const *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSTTuple<BSFixedString, ClipGeneratorData const *> const * BSTObjectArena<BSTTuple<BSFixedString, ClipGeneratorData const *>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTTuple<BSFixedString, ClipGeneratorData const *>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSTTuple<BSFixedString, BSFixedString> const * BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData> const * BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template AnimationSpeedInformationTypes::AnimationStateAdjustment const * BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::PageEndT(BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Page const *);
template AnimationClipDataSingleton::ClipGeneratorOutputData const * BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::Page const *);
template LoadedBehavior const * BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Page const *);
template AnimationGraphData::WeightedClipData const * BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSFixedString const * BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSResource::EntryQueue<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>>::Pop(BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs> *&);
template unsigned int BSTArray<int, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<16>>::QAllocSize() const;
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::QAllocSize() const;
template unsigned int BSTArray<NiPoint2, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<8>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<16>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<640>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<192>::QAllocSize() const;
template struct Emit<const BSFixedString & (AnimationClipDataSingleton::ClipGeneratorOutputData::*)() const, &AnimationClipDataSingleton::ClipGeneratorOutputData::QBoundAnimation>;
template void * BSTSmallArrayHeapAllocator<8>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<8>::QBuffer() const;
template void * BSTSmallArrayHeapAllocator<16>::QBuffer();
template void * BSTSmallArrayHeapAllocator<640>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<640>::QBuffer() const;
template void * BSTSmallArrayHeapAllocator<192>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<192>::QBuffer() const;
template struct Emit<const ClipGeneratorData * (AnimationClipDataSingleton::AnimationClipData::*)() const, &AnimationClipDataSingleton::AnimationClipData::QClipData>;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned short, BSTDefaultScrapScatterTable<BSFixedString, unsigned short>>>::QContainsKey(BSFixedString const &) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTDefaultScatterTable<BSFixedString, BSFixedString>>>::QContainsKey(BSFixedString const &) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::QContainsKey(BSFixedString const &) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, NiPoint3, BSTDefaultScrapScatterTable<unsigned __int64, NiPoint3>>>::QContainsKey(unsigned __int64 const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKey(BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKey(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKey(BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned __int64 const &) const;
template bool BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::QContainsKeyImpl(BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKeyImpl(BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKeyImpl(BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKeyImpl(unsigned __int64 const &) const;
template struct Emit<float (AnimationClipDataSingleton::ClipGeneratorOutputData::*)() const, &AnimationClipDataSingleton::ClipGeneratorOutputData::QCropEndTime>;
template struct Emit<float (AnimationClipDataSingleton::ClipGeneratorOutputData::*)() const, &AnimationClipDataSingleton::ClipGeneratorOutputData::QCropStartTime>;
template BSAnimationDBData *const & BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>::QData() const;
template struct Emit<bool (AnimationClipDataSingleton::ClipGeneratorOutputData::*)() const, &AnimationClipDataSingleton::ClipGeneratorOutputData::QDynamicallyLoadedClip>;
template bool BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<ImportantEventData const *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<BSTTuple<BSFixedString, ClipGeneratorData const *>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::QEmpty() const;
template bool BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::QEmpty() const;
template bool BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template struct Emit<const char * (*)(), &BSStringHelperStruct::EmptyString<char>::QEmpty>;
template BSTFactoryManager<BSFixedString, IBSTCreator<AnimationSpeedContour>, 32, ::BSTSingletonImplicit> & BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<AnimationSpeedContour>, 32, ::BSTSingletonImplicit>>::QInstance();
template BSTFactoryManager<BSFixedString, IBSTCreator<IAnimationStanceData>, 4, ::BSTSingletonImplicit> & BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<IAnimationStanceData>, 4, ::BSTSingletonImplicit>>::QInstance();
template BGSDefaultObjectManager & BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
template BSResource::EntryDB<LipSynchAnimDB::DBTraits> & BSTSingletonSDM<BSResource::EntryDB<LipSynchAnimDB::DBTraits>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template AnimationClipDataSingleton & BSTSingletonSDM<AnimationClipDataSingleton, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSAnimationSubGraphDataSingleton & BSTSingletonSDM<BGSAnimationSubGraphDataSingleton, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSSynchronizedAnimationManager & BSTSingletonSDM<BGSSynchronizedAnimationManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template TESDataHandler & BSTSingletonSDM<TESDataHandler, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template TESIdleManager & BSTSingletonSDM<TESIdleManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSResource::EntryDB<LipSynchAnimDB::DBTraits> & BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<LipSynchAnimDB::DBTraits>, BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<LipSynchAnimDB::DBTraits>>>>::QInstance();
template AnimationClipDataSingleton & BSTSingletonSDMBase<BSTSDMTraits<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer<AnimationClipDataSingleton>>>::QInstance();
template BGSAnimationSubGraphDataSingleton & BSTSingletonSDMBase<BSTSDMTraits<BGSAnimationSubGraphDataSingleton, BSTSingletonSDMOpStaticBuffer<BGSAnimationSubGraphDataSingleton>>>::QInstance();
template BGSSynchronizedAnimationManager & BSTSingletonSDMBase<BSTSDMTraits<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer<BGSSynchronizedAnimationManager>>>::QInstance();
template TESDataHandler & BSTSingletonSDMBase<BSTSDMTraits<TESDataHandler, BSTSingletonSDMOpStaticBuffer<TESDataHandler>>>::QInstance();
template TESIdleManager & BSTSingletonSDMBase<BSTSDMTraits<TESIdleManager, BSTSingletonSDMOpStaticBuffer<TESIdleManager>>>::QInstance();
template BSResource::EntryDB<LipSynchAnimDB::DBTraits> *& BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<LipSynchAnimDB::DBTraits>, BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<LipSynchAnimDB::DBTraits>>>>::QInstancePtr();
template AnimationClipDataSingleton *& BSTSingletonSDMBase<BSTSDMTraits<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer<AnimationClipDataSingleton>>>::QInstancePtr();
template BGSAnimationSubGraphDataSingleton *& BSTSingletonSDMBase<BSTSDMTraits<BGSAnimationSubGraphDataSingleton, BSTSingletonSDMOpStaticBuffer<BGSAnimationSubGraphDataSingleton>>>::QInstancePtr();
template BGSSynchronizedAnimationManager *& BSTSingletonSDMBase<BSTSDMTraits<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer<BGSSynchronizedAnimationManager>>>::QInstancePtr();
template TESDataHandler *& BSTSingletonSDMBase<BSTSDMTraits<TESDataHandler, BSTSingletonSDMOpStaticBuffer<TESDataHandler>>>::QInstancePtr();
template TESIdleManager *& BSTSingletonSDMBase<BSTSDMTraits<TESIdleManager, BSTSingletonSDMOpStaticBuffer<TESIdleManager>>>::QInstancePtr();
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, short>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, unsigned short>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, int>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, BoundAnimationData *>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<AnimationSpeedContour> const *>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IAnimationStanceData> const *>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, BSTTuple<float, bool>>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, BSFixedString>::QKey() const;
template unsigned __int64 const & BSTScatterTableDefaultKVStorage<unsigned __int64, NiPoint3>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, BoundAnimationData *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned __int64 const & BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template hkbNode *const & BSTScrapSet<hkbNode *>::Entry::QKey() const;
template SubgraphIdentifier const & BSTScrapSet<SubgraphIdentifier>::Entry::QKey() const;
template BSFixedString const & BSTScrapSet<BSFixedString>::Entry::QKey() const;
template BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template unsigned __int64 BSStringT<char, -1, ::DynamicMemoryManagementPol>::QLength() const;
template unsigned __int64 BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::QLength() const;
template unsigned __int64 BSStringT<char, -1, ::DynamicMemoryManagementPol>::QMaxLength() const;
template unsigned __int64 BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::QMaxLength() const;
template struct Emit<bool (AnimationClipDataSingleton::ClipGeneratorOutputData::*)() const, &AnimationClipDataSingleton::ClipGeneratorOutputData::QMirrored>;
template struct Emit<unsigned int (AnimationClipDataSingleton::ClipGeneratorOutputData::*)() const, &AnimationClipDataSingleton::ClipGeneratorOutputData::QNumEvents>;
template char * BSTInterpolatorData<NiPoint3>::QPtr() const;
template char * BSTInterpolatorData<NiQuaternion>::QPtr() const;
template struct Emit<void * (MemoryManager::AutoScrapBuffer::*)() const, &MemoryManager::AutoScrapBuffer::QPtr>;
template struct Emit<const NiPointer<TESObjectREFR> & (ActionInput::*)() const, &ActionInput::QRef>;
template BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTTuple<float, bool>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>>>::QSize() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>>>>::QSize() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTDefaultScatterTable<BSFixedString, BSFixedString>>>::QSize() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::QSize() const;
template unsigned int BSTInterpolatorData<NiPoint3>::QSize() const;
template unsigned int BSTInterpolatorData<NiQuaternion>::QSize() const;
template unsigned int BSTObjectArena<ImportantEventData const *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, ClipGeneratorData const *>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::QSize() const;
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTScrapSet<BSFixedString>::QSize() const;
template unsigned int BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::QSizeImpl() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template struct Emit<float (AnimationClipDataSingleton::ClipGeneratorOutputData::*)() const, &AnimationClipDataSingleton::ClipGeneratorOutputData::QSpeed>;
template char const * BSStringT<char, -1, ::DynamicMemoryManagementPol>::QString() const;
template char const * BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::QString() const;
template BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template short const & BSTScatterTableDefaultKVStorage<BSFixedString, short>::QValue() const;
template unsigned short const & BSTScatterTableDefaultKVStorage<BSFixedString, unsigned short>::QValue() const;
template int const & BSTScatterTableDefaultKVStorage<BSFixedString, int>::QValue() const;
template BoundAnimationData *const & BSTScatterTableDefaultKVStorage<BSFixedString, BoundAnimationData *>::QValue() const;
template IBSTCreator<AnimationSpeedContour> const *const & BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<AnimationSpeedContour> const *>::QValue() const;
template IBSTCreator<IAnimationStanceData> const *const & BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IAnimationStanceData> const *>::QValue() const;
template BSTTuple<float, bool> const & BSTScatterTableDefaultKVStorage<BSFixedString, BSTTuple<float, bool>>::QValue() const;
template BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> const & BSTScatterTableDefaultKVStorage<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>>::QValue() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, BSFixedString>::QValue() const;
template NiPoint3 const & BSTScatterTableDefaultKVStorage<unsigned __int64, NiPoint3>::QValue() const;
template short const & BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template unsigned short const & BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template int const & BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BoundAnimationData *const & BSTScatterTableEntry<BSFixedString, BoundAnimationData *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template IBSTCreator<AnimationSpeedContour> const *const & BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template IBSTCreator<IAnimationStanceData> const *const & BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BSTTuple<float, bool> const & BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> const & BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template NiPoint3 const & BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template hkbNode *const & BSTScrapSet<hkbNode *>::Entry::QValue() const;
template SubgraphIdentifier const & BSTScrapSet<SubgraphIdentifier>::Entry::QValue() const;
template BSFixedString const & BSTScrapSet<BSFixedString>::Entry::QValue() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<640>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<192>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<8>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<16>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<640>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<192>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template bool BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerHavokRefCount<hkbBehaviorGraph>::Release(hkbBehaviorGraph *);
template void BSTSmartPointerIntrusiveRefCount<AnimationSpeedContour>::Release(AnimationSpeedContour *);
template void BSTSmartPointerIntrusiveRefCount<BoundAnimationData>::Release(BoundAnimationData *);
template void BSTSmartPointerIntrusiveRefCount<IAnimationStanceData>::Release(IAnimationStanceData *);
template void BSResource::SDirectory2::ReaderHandlePolicy<BSResource::SDirectory2::Cursor>::Release(BSResource::SDirectory2::Cursor *);
template void BSTArray<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template void BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<ImportantEventData const *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, ClipGeneratorData const *>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::RemoveHeadPage(bool);
template void BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<ImportantEventData const *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BSTTuple<BSFixedString, ClipGeneratorData const *>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Reserve();
template void * BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Reserve();
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template int BSStringT<char, -1, ::DynamicMemoryManagementPol>::SPrintF(char const *, ...);
template int BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::SPrintF(char const *, ...);
template bool BSStringT<char, -1, ::DynamicMemoryManagementPol>::Set(char const *, unsigned __int64);
template bool BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::Set(char const *, unsigned __int64);
template void BSTTuple<float, bool>::Set(BSTTuple<float, bool> const &);
template void BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>::Set(BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> const &);
template void BSTTuple<hkbNodeType, BSFixedString>::Set(BSTTuple<hkbNodeType, BSFixedString> const &);
template void BSTScrapSet<BSFixedString>::Entry::Set(BSFixedString const &, BSFixedString const &);
template bool BSTArray<int, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSTTuple<float, NiPoint3>, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSTTuple<float, NiQuaternion>, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<16>>::SetAllocSize(unsigned int);
template bool BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::SetAllocSize(unsigned int);
template bool BSTArray<NiPoint2, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, short, BSTDefaultScrapScatterTable<BSFixedString, short>>>::SetAt(BSFixedString const &, short const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned short, BSTDefaultScrapScatterTable<BSFixedString, unsigned short>>>::SetAt(BSFixedString const &, unsigned short const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTTuple<float, bool>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<float, bool>>>>::SetAt(BSFixedString const &, BSTTuple<float, bool> const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, BSTDefaultScrapScatterTable<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>>>>::SetAt(BSFixedString const &, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTDefaultScatterTable<BSFixedString, BSFixedString>>>::SetAt(BSFixedString const &, BSFixedString const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, NiPoint3, BSTDefaultScrapScatterTable<unsigned __int64, NiPoint3>>>::SetAt(unsigned __int64 const &, NiPoint3 const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAtIfNotPresent(BSFixedString const &, BSFixedString const &);
template bool BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtIfNotPresentImpl(BSFixedString const &, BSFixedString const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, short const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, unsigned short const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, BSTTuple<float, bool> const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, BSFixedString const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned __int64 const &, NiPoint3 const &);
template void BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::SetChar(unsigned __int64, char const &);
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSStringT<char, -1, ::DynamicMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, -1, ::DynamicMemoryManagementPol>::SetMaxLength(unsigned __int64);
template void BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::SetMaxLength(unsigned __int64);
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template bool BSTArray<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator>::SetSize(unsigned int);
template bool BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<16>>::SetSize(unsigned int);
template bool BSTArray<SubgraphIdentifier, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedString, short>::SetValue(short const &);
template void BSTScatterTableDefaultKVStorage<BSFixedString, unsigned short>::SetValue(unsigned short const &);
template void BSTScatterTableDefaultKVStorage<BSFixedString, BSTTuple<float, bool>>::SetValue(BSTTuple<float, bool> const &);
template void BSTScatterTableDefaultKVStorage<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>>::SetValue(BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> const &);
template void BSTScatterTableDefaultKVStorage<BSFixedString, BSFixedString>::SetValue(BSFixedString const &);
template void BSTScatterTableDefaultKVStorage<unsigned __int64, NiPoint3>::SetValue(NiPoint3 const &);
template void BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>::SetValue(short const &);
template void BSTScatterTableEntry<BSFixedString, unsigned short, ::BSTScatterTableDefaultKVStorage>::SetValue(unsigned short const &);
template void BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, ::BSTScatterTableDefaultKVStorage>::SetValue(BSTTuple<float, bool> const &);
template void BSTScatterTableEntry<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString>, ::BSTScatterTableDefaultKVStorage>::SetValue(BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> const &);
template void BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>::SetValue(BSFixedString const &);
template void BSTScatterTableEntry<unsigned __int64, NiPoint3, ::BSTScatterTableDefaultKVStorage>::SetValue(NiPoint3 const &);
template void BSTScrapSet<BSFixedString>::Entry::SetValue(BSFixedString const &);
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template unsigned __int64 hkPointerMapCast<short, unsigned __int64>::StoreCast(short);
template unsigned __int64 hkPointerMapCast<int, unsigned __int64>::StoreCast(int);
template unsigned __int64 hkPointerMapCast<hkbStateMachine *, unsigned __int64>::StoreCast(hkbStateMachine *);
template void BSTArray<BSTTuple<int, int>, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<NiPoint2, BSTArrayHeapAllocator>::Swap(BSTArray<NiPoint2, BSTArrayHeapAllocator> &);
template void DynamicMemoryManagementPol<char, -1>::Swap(char *&, unsigned short, char *&, unsigned short);
template void BSTArrayInternal::SwapItems<BSTTuple<int, int>, 8>::Swap(BSTTuple<int, int> *, BSTTuple<int, int> *);
template void BSTArrayInternal::SwapItems<BSTTuple<char const *, unsigned int>, 16>::Swap(BSTTuple<char const *, unsigned int> *, BSTTuple<char const *, unsigned int> *);
template unsigned int BSResource::EntryBucketQueue<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, 32>::UpdateStep();
template int BSStringT<char, -1, ::DynamicMemoryManagementPol>::VSPrintF(char const *, char *);
template int BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::VSPrintF(char const *, char *);
template BSResource::ErrorCode BSResource::EntryDB<BShkbHkxDB::DBTraits>::WaitFor(BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>> const &, bool, unsigned int);
template void hkArrayBase<unsigned int>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbAnimationBindingWithTriggers *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbNodeChildInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkbAssetBundle>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkStringPtr>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbAnimationBindingWithTriggers *>::_pushBack(hkMemoryAllocator &, hkbAnimationBindingWithTriggers *const &);
template hkResult hkArrayBase<hkbAnimationBindingWithTriggers *>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<unsigned int>::_setDataUnchecked(unsigned int *, int, int);
template struct Emit<hkQsTransformf * (hkbGeneratorOutput::Track::*)(), &hkbGeneratorOutput::Track::accessDataQsTransform>;
template BSTArrayIterator<BGSKeyword *> BSTArray<BGSKeyword *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<TESForm *> BSTArray<TESForm *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<IDLE_ANIM_ROOT const *> BSTArray<IDLE_ANIM_ROOT const *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSTTuple<float, BSFixedString>> BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSTTuple<char const *, unsigned int>> BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<BSTTuple<BSFixedString, SubgraphIdentifier>> BSTArray<BSTTuple<BSFixedString, SubgraphIdentifier>, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BSTTuple<hkbNodeType, BSFixedString>> BSTArray<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator>::begin() const;
template BSTArrayIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>> BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSFixedString> BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::begin() const;
template BSTArrayConstIterator<BSFixedString> BSTArray<BSFixedString, BSTArrayHeapAllocator>::begin() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTDefaultScatterTable<BSFixedString, BSFixedString>>>::begin() const;
template BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::begin() const;
template BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::begin() const;
template hkbBlenderGeneratorChild *const * hkArrayBase<hkbBlenderGeneratorChild *>::begin() const;
template void hkArrayBase<unsigned int>::clear();
template void hkArrayBase<hkbAnimationBindingWithTriggers *>::clear();
template void hkArrayBase<hkbNodeChildInfo>::clear();
template void hkArrayBase<hkRefPtr<hkbAssetBundle>>::clear();
template void hkArrayBase<hkStringPtr>::clear();
template void hkQueue<hkbEvent>::clear();
template void hkArray<unsigned int, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbAnimationBindingWithTriggers *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkbAssetBundle>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkStringPtr, hkContainerHeapAllocator>::clearAndDeallocate();
template BSTArrayIterator<BGSKeyword *> BSTArray<BGSKeyword *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<TESForm *> BSTArray<TESForm *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<IDLE_ANIM_ROOT const *> BSTArray<IDLE_ANIM_ROOT const *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<BSTTuple<float, BSFixedString>> BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator>::end();
template BSTArrayIterator<BSTTuple<char const *, unsigned int>> BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<BSTTuple<BSFixedString, SubgraphIdentifier>> BSTArray<BSTTuple<BSFixedString, SubgraphIdentifier>, BSScrapArrayAllocator>::end() const;
template BSTArrayConstIterator<BSTTuple<hkbNodeType, BSFixedString>> BSTArray<BSTTuple<hkbNodeType, BSFixedString>, BSScrapArrayAllocator>::end() const;
template BSTArrayIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>> BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSFixedString> BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::end() const;
template BSTArrayConstIterator<BSFixedString> BSTArray<BSFixedString, BSTArrayHeapAllocator>::end() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTDefaultScatterTable<BSFixedString, BSFixedString>>>::end() const;
template BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::end() const;
template BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, AnimationClipDataSingleton::AnimationClipData>, BSTObjectArenaScrapAlloc, 32>::end() const;
template BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Iterator BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::end() const;
template BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32>::end() const;
template BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::end() const;
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::end() const;
template hkbBlenderGeneratorChild *const * hkArrayBase<hkbBlenderGeneratorChild *>::end() const;
template short hkFlags<hkbStateMachine::TransitionInfo::TransitionFlags, short>::get() const;
template int hkArrayBase<unsigned int>::getCapacity() const;
template int hkArrayBase<hkbAnimationBindingWithTriggers *>::getCapacity() const;
template int hkArrayBase<hkbNodeChildInfo>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkbAssetBundle>>::getCapacity() const;
template int hkArrayBase<hkStringPtr>::getCapacity() const;
template struct Emit<hkbGenerator * (hkbStateMachine::StateInfo::*)() const, &hkbStateMachine::StateInfo::getGenerator>;
template Dummy * hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::getIterator() const;
template Dummy * hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::getIterator() const;
template unsigned __int64 hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::getKey(Dummy *) const;
template int hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::getKey(Dummy *) const;
template Dummy * hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::getNext(Dummy *) const;
template Dummy * hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template struct Emit<int (hkbGeneratorOutput::ConstTrack::*)() const, &hkbGeneratorOutput::ConstTrack::getNumData>;
template struct Emit<int (hkbStateMachine::StateInfo::*)() const, &hkbStateMachine::StateInfo::getNumTransitions>;
template int hkArrayBase<int>::getSize() const;
template int hkArrayBase<hkbNodeInfo *>::getSize() const;
template int hkArrayBase<hkbStateMachine::StateInfo *>::getSize() const;
template int hkArrayBase<hkbAnimationBindingWithTriggers *>::getSize() const;
template int hkArrayBase<hkbBlenderGeneratorChild *>::getSize() const;
template int hkArrayBase<hkaAnnotationTrack::Annotation>::getSize() const;
template int hkArrayBase<hkbVariableBindingSet::Binding>::getSize() const;
template int hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::getSize() const;
template int hkArrayBase<hkbNodeChildInfo>::getSize() const;
template int hkArrayBase<hkbVariableBounds>::getSize() const;
template int hkArrayBase<hkbStateMachine::TransitionInfo>::getSize() const;
template int hkArrayBase<hkStringPtr>::getSize() const;
template int hkArrayBase<hkaAnnotationTrack>::getSize() const;
template int hkArrayBase<hkaBone>::getSize() const;
template int hkArrayBase<hkbClipTrigger>::getSize() const;
template int hkArrayBase<hkbVariableInfo>::getSize() const;
template int hkArrayBase<hkbVariableValue>::getSize() const;
template int hkQueue<hkbEvent>::getSize() const;
template struct Emit<int (hkbStateMachine::StateInfo::*)() const, &hkbStateMachine::StateInfo::getStateId>;
template struct Emit<hkbStateMachine::TransitionInfo & (hkbStateMachine::StateInfo::*)(int) const, &hkbStateMachine::StateInfo::getTransitionInfo>;
template unsigned __int64 hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::getValue(Dummy *) const;
template hkArray<int, hkContainerHeapAllocator> * hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template short hkPointerMap<int, short, hkContainerHeapAllocator>::getWithDefault(int, short) const;
template int hkPointerMap<hkbStateMachine *, int, hkContainerHeapAllocator>::getWithDefault(hkbStateMachine *, int) const;
template hkBool hkQueue<hkbEvent>::isEmpty() const;
template hkBool hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::isValid(Dummy *) const;
template unsigned int hkMapOperations<unsigned __int64>::isValid(unsigned __int64);
template hkBool hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template unsigned int hkFlags<hkbGeneratorOutput::TrackFlags, signed char>::noneIsSet(signed char) const;
template struct Emit<void * (*)(void *, int, unsigned __int64), &ourMemset>;
template void hkArray<hkbAnimationBindingWithTriggers *, hkContainerHeapAllocator>::pushBack(hkbAnimationBindingWithTriggers *const &);
template void hkQueue<hkbEvent>::releaseMemory();
template hkResult hkArray<hkbAnimationBindingWithTriggers *, hkContainerHeapAllocator>::reserveExactly(int);
template void hkRefPtr<hkbAnimationBindingSet>::setAndDontIncrementRefCount(hkbAnimationBindingSet *);
template void hkRefPtr<hkbAnimationBindingWithTriggers>::setAndDontIncrementRefCount(hkbAnimationBindingWithTriggers *);
template void hkRefPtr<hkbBehaviorGraph>::setAndDontIncrementRefCount(hkbBehaviorGraph *);
template struct Emit<void (hkbGeneratorOutput::Track::*)(short), &hkbGeneratorOutput::Track::setNumData>;
template hkaAnimatedReferenceFrame const * hkRefPtr<hkaAnimatedReferenceFrame const>::val() const;
template hkaSkeleton const * hkRefPtr<hkaSkeleton const>::val() const;
template hkbStateMachine::TransitionInfoArray * hkRefPtr<hkbStateMachine::TransitionInfoArray>::val() const;
template hkaAnimation * hkRefPtr<hkaAnimation>::val() const;
template hkaAnimationBinding * hkRefPtr<hkaAnimationBinding>::val() const;
template hkbAnimationBindingSet * hkRefPtr<hkbAnimationBindingSet>::val() const;
template hkbAnimationBindingWithTriggers * hkRefPtr<hkbAnimationBindingWithTriggers>::val() const;
template hkbBehaviorGraph * hkRefPtr<hkbBehaviorGraph>::val() const;
template hkbBehaviorGraphData * hkRefPtr<hkbBehaviorGraphData>::val() const;
template hkbBehaviorGraphStringData * hkRefPtr<hkbBehaviorGraphStringData>::val() const;
template hkbCharacterData * hkRefPtr<hkbCharacterData>::val() const;
template hkbCharacterSetup * hkRefPtr<hkbCharacterSetup>::val() const;
template hkbCharacterStringData * hkRefPtr<hkbCharacterStringData>::val() const;
template hkbClipTriggerArray * hkRefPtr<hkbClipTriggerArray>::val() const;
template hkbGenerator * hkRefPtr<hkbGenerator>::val() const;
template hkbProjectData * hkRefPtr<hkbProjectData>::val() const;
template hkbSymbolIdMap * hkRefPtr<hkbSymbolIdMap>::val() const;
template hkbVariableBindingSet * hkRefPtr<hkbVariableBindingSet>::val() const;
template hkBool hkLocalArray<hkbNodeChildInfo>::wasReallocated() const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
#ifdef BETAVERSION
void EmitCall1(void *p, const AnimationClipDataSingleton::AnimationClipData & a0) { ::new (p) AnimationClipDataSingleton::AnimationClipData(a0); }
void EmitCall2(void *p) { ::new (p) AnimationClipDataSingleton::AnimationClipData(); }
void EmitCall3(void *p, hkArray<hkbNodeChildInfo, hkContainerHeapAllocator> & a0) { ::new (p) hkbNode::ChildrenInfo(a0); }
void EmitCall4(void *p, const AnimationClipDataSingleton::ClipGeneratorOutputData & a0) { ::new (p) AnimationClipDataSingleton::ClipGeneratorOutputData(a0); }
void EmitCall5(void *p, const char * a0, const BSFixedString & a1, bool a2) { ::new (p) AnimationClipDataSingleton::ClipGeneratorOutputData(a0, a1, a2); }
void EmitCall6(void *p, hkbGeneratorOutput::TrackHeader * a0, float * a1) { ::new (p) hkbGeneratorOutput::ConstTrack(a0, a1); }
void EmitCall7(void *p, unsigned int a0) { ::new (p) ActionInput::Data(a0); }
void EmitCall8(void *p) { ::new (p) hkbGeneratorOutput::OutputSetup(); }
void EmitCall9(void *p, hkbGeneratorOutput::TrackHeader * a0, float * a1) { ::new (p) hkbGeneratorOutput::Track(a0, a1); }
#endif
#pragma inline_depth()
