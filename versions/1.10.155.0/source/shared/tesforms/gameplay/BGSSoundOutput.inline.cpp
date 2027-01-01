// The inline functions and templates of headers that the original's compiler wrote out for BGSSoundOutput.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSSoundOutput;

#include <new>
#include "bsaudio/bsisoundoutputmodel.h"
#include "bscore/bstobjectarena.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgsaudioeffectchain.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"
#include "shared/tesforms/gameplay/bgssoundoutput.local.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Add<float, float>(float, float);
template bool TESFile::GetChunkDataStruct<BGSSoundOutput::DynamicAttenuationCharacteristics::DataType>(BGSSoundOutput::DynamicAttenuationCharacteristics::DataType &);
template bool TESFile::GetChunkDataStruct<OLD_ATTN_DATA>(OLD_ATTN_DATA &);
template bool TESFile::GetChunkFormID<BGSAudioEffectChain>(BGSAudioEffectChain *&);
template bool TESForm::InitItemT<BGSAudioEffectChain>(BGSAudioEffectChain *&, unsigned int &);
template bool TESForm::InitItemT<BGSAudioEffectChain>(BGSAudioEffectChain *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSAudioEffectChain, TESForm::DefaultFormIDResolver<BGSAudioEffectChain>>(BGSAudioEffectChain *&, unsigned int &, TESForm *);
template BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template ConcreteFormFactory<BGSSoundOutput, 135>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSSoundOutput, 135, 98, 8>::ConcreteObjectFormFactory(char const *);
template BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSISoundOutputModel::BSAttenuationCurvePoint *, BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template ConcreteFormFactory<BGSSoundOutput, 135>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSSoundOutput, 135, 98, 8>::~ConcreteObjectFormFactory();
template bool BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSISoundOutputModel::BSAttenuationCurvePoint * BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Iterator::operator->();
template BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BGSAudioEffectChain * TESForm::DefaultFormIDResolver<BGSAudioEffectChain>::operator()(unsigned int &);
template BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::End() const;
template ENUM_FORM_ID ConcreteFormFactory<BGSSoundOutput, 135>::GetFormID() const;
template char const * ConcreteFormFactory<BGSSoundOutput, 135>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSSoundOutput, 135, 98, 8>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSSoundOutput, 135, 98, 8>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSSoundOutput, 135, 98, 8>::GetObjectType() const;
template char const * BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSISoundOutputModel::BSAttenuationCurvePoint const * BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Page const *);
template struct Emit<const BGSSoundOutput::SpeakerArrays::SOURCE (BGSSoundOutput::SpeakerArrays::*)(unsigned int, unsigned int) const, &BGSSoundOutput::SpeakerArrays::QArrayIndexForChannel>;
template bool BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned int BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template struct Emit<bool (BGSSoundOutput::DynamicAttenuationCharacteristics::*)() const, &BGSSoundOutput::DynamicAttenuationCharacteristics::QUsesFadeInCurve>;
template void BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Reserve();

#ifdef BETAVERSION
template void BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, float a0, float a1) { ::new (p) BSISoundOutputModel::BSAttenuationCurvePoint(a0, a1); }
void EmitCall2(void *p) { ::new (p) BGSSoundOutput::SpeakerArrays(); }
#pragma inline_depth()
