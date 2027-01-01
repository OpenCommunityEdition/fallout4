// The inline functions and templates of headers that the original's compiler wrote out for BSGameSound.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSGameSound;
class __declspec(dllexport) BSISoundOutputModel;

#include "bsaudio/bsaudiodatasrc.h"
#include "bsaudio/bsgamesound.h"
#include "bsaudio/bsisoundoutputmodel.h"
#include "bsaudio/bssoundmessagecontainers.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bssystem/bstsmartpointer.h"
#ifdef BETAVERSION
#include "bsaudio/bsiaudioeffect.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int FindFirstGreaterThanSorted<unsigned int, ArrayQuickSortFunctor<unsigned int>, BSTArrayHeapAllocator, unsigned int>(BSTArray<unsigned int, BSTArrayHeapAllocator> const &, unsigned int const &, ArrayQuickSortFunctor<unsigned int> const &);
template unsigned int FindFirstGreaterThanSorted<unsigned int, BSTArrayHeapAllocator>(BSTArray<unsigned int, BSTArrayHeapAllocator> const &, unsigned int const &);
template BSTSmartPointer<BSAudioDataSrcBase, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<BSAudioDataSrcBase, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSAudioDataSrcBase, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSAudioDataSrcBase, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSAudioDataSrcBase *);
template BSAudioDataSrcBase * BSTSmartPointerIntrusiveRefCount<BSAudioDataSrcBase>::Acquire(BSAudioDataSrcBase *);
template unsigned int const & BSTArray<unsigned int, BSTArrayHeapAllocator>::GetLast() const;
template void BSTSmartPointerIntrusiveRefCount<BSAudioDataSrcBase>::Release(BSAudioDataSrcBase *);

#ifdef BETAVERSION
template struct Emit<bool (BSISoundOutputModel::*)() const, &BSISoundOutputModel::GetAttenuatesWithDistance>;
template struct Emit<const BSIAudioEffectChain * (BSISoundOutputModel::*)() const, &BSISoundOutputModel::GetEffectChain>;
template struct Emit<bool (BSISoundOutputModel::*)() const, &BSISoundOutputModel::GetHasSpeakerBias>;
template struct Emit<bool (BSISoundOutputModel::*)() const, &BSISoundOutputModel::GetUsesHRTF>;
template struct Emit<bool (BSGameSound::*)() const, &BSGameSound::IsEnvelopeLoopFast>;
template struct Emit<bool (BSGameSound::*)() const, &BSGameSound::IsLoopingSound>;
template struct Emit<const NiPoint3 & (BSGameSound::*)() const, &BSGameSound::QBackupPosition>;
template struct Emit<bool (BSGameSound::*)() const, &BSGameSound::QFreqDirty>;
template struct Emit<void (BSGameSound::*)(), &BSGameSound::RecalcAttenuationCurve>;
template struct Emit<void (BSGameSound::*)(const NiPoint3 &), &BSGameSound::SaveBackupPosition>;
template struct Emit<void (BSGameSound::*)(bool), &BSGameSound::SetInaudible>;
template struct Emit<void (BSGameSound::*)(bool), &BSGameSound::SetOpened>;
template struct Emit<void (BSGameSound::*)(bool), &BSGameSound::SetValid>;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
#ifdef BETAVERSION
void EmitCall1(BSGameSound *p) { p->BSGameSound::DoApplyFrequency(); }
void EmitCall2(const BSGameSound *p, BSGameSound * a0) { p->BSGameSound::PriorityTest(a0); }
#endif
#pragma inline_depth()
