// The inline functions and templates of headers that the original's compiler wrote out for TESWeather.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESTexture1024;
class __declspec(dllexport) BGSDirectionalAmbientLightingColors;
class __declspec(dllexport) TESWeather;

#include <new>
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsbasicstreamer.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/testexture1024.h"
#include "shared/misc/bgsdirectionalambientlightingcolors.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/bgslensflare.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/objects/tesobjectstat.h"
#include "shared/tesforms/world/tesweather.h"
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "sdk/jsoncpp/include/json/json.h"
#include "shared/misc/bgsjsonutil.h"
#include "shared/tesforms/world/tesweather.local.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><TESWeather::SoundType>(TESWeather::SoundType &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><TESWeather::SpellContext>(TESWeather::SpellContext &) const;
template bool TESFile::GetChunkDataStructArrayStream<TESWeather::SpellData>(TESWeather::SpellData *, unsigned int);
template bool TESFile::GetChunkDataStructStream<TESWeather::SpellData>(TESWeather::SpellData &);
template bool TESForm::InitItemT<BGSLensFlare>(BGSLensFlare *&, unsigned int &);
template bool TESForm::InitItemT<BGSSoundDescriptorForm>(BGSSoundDescriptorForm *&, unsigned int &);
template unsigned int RemoveAllEqual<TESObjectSTAT *, ArrayEqualFunctor<TESObjectSTAT *, TESObjectSTAT const *>, BSTArrayHeapAllocator, TESObjectSTAT const *>(BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator> &, TESObjectSTAT const *const &, ArrayEqualFunctor<TESObjectSTAT *, TESObjectSTAT const *> const &);
template unsigned int RemoveAllEqual<TESObjectSTAT *, BSTArrayHeapAllocator, TESObjectSTAT const *>(BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator> &, TESObjectSTAT const *const &);
template TESObjectSTAT *&& std::move<TESObjectSTAT *&>(TESObjectSTAT *&);
template BSSimpleList<TESWeather::WeatherSound *>::BSSimpleList(TESWeather::WeatherSound *const &);
template BSSimpleList<TESWeather::WeatherSound *>::BSSimpleList();
template BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<TESObjectSTAT *>::BSTArrayConstIterator(TESObjectSTAT *const *);
template BSTArrayConstIterator<TESObjectSTAT *>::BSTArrayConstIterator(BSTArrayConstIterator<TESObjectSTAT *> const &);
template BSTArrayIterator<TESObjectSTAT *>::BSTArrayIterator(TESObjectSTAT **);
template BSTArrayIterator<TESObjectSTAT *>::BSTArrayIterator(BSTArrayIterator<TESObjectSTAT *> const &);
template ConcreteFormFactory<TESWeather, 57>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESWeather, 57, 55, 7>::ConcreteObjectFormFactory(char const *);
template BSSimpleList<TESWeather::WeatherSound *>::~BSSimpleList();
template BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<TESObjectSTAT *>::~BSTArrayConstIterator();
template BSTArrayIterator<TESObjectSTAT *>::~BSTArrayIterator();
template ConcreteFormFactory<TESWeather, 57>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESWeather, 57, 55, 7>::~ConcreteObjectFormFactory();
template BSTArrayIterator<TESObjectSTAT *> const & BSTArrayIterator<TESObjectSTAT *>::operator=(BSTArrayIterator<TESObjectSTAT *> const &);
template bool BSTArrayConstIterator<TESObjectSTAT *>::operator!=(BSTArrayConstIterator<TESObjectSTAT *> const &) const;
template TESObjectSTAT *& BSTArrayIterator<TESObjectSTAT *>::operator*() const;
template BSTArrayIterator<TESObjectSTAT *> & BSTArrayIterator<TESObjectSTAT *>::operator++();
template bool ArrayEqualFunctor<TESObjectSTAT *, TESObjectSTAT const *>::operator()(TESObjectSTAT *const &, TESObjectSTAT const *const &) const;
template unsigned int BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::Add(TESObjectSTAT *&&);
template void BSSimpleList<TESWeather::WeatherSound *>::AddTail(TESWeather::WeatherSound *const &, BSSimpleList<TESWeather::WeatherSound *> * (*)(TESWeather::WeatherSound *, void *), void *);
template unsigned int BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::Clear(bool);
template struct Emit<void (TESWeather::SpellData::*)(), &TESWeather::SpellData::Clear>;
template TESForm * ConcreteFormFactory<TESWeather, 57>::Create();
template void BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template ENUM_FORM_ID ConcreteFormFactory<TESWeather, 57>::GetFormID() const;
template char const * ConcreteFormFactory<TESWeather, 57>::GetFormName() const;
template unsigned int BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<TESObjectSTAT *>);
template TESWeather::WeatherSound *const & BSSimpleList<TESWeather::WeatherSound *>::GetItem() const;
template BSSimpleList<TESWeather::WeatherSound *> * BSSimpleList<TESWeather::WeatherSound *>::GetNext() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESWeather, 57, 55, 7>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESWeather, 57, 55, 7>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESWeather, 57, 55, 7>::GetObjectType() const;
template void BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSSimpleList<TESWeather::WeatherSound *>::RemoveAll(void (*)(BSSimpleList<TESWeather::WeatherSound *> *, void *), void *);
template BSTArrayIterator<TESObjectSTAT *> BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<TESObjectSTAT *>);
template BSTArrayIterator<TESObjectSTAT *> BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<TESObjectSTAT *> BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template void BGSJSONUtil::ArrayFromValue<unsigned char>(Json::Value const &, unsigned char *, unsigned int);
template void BGSJSONUtil::ArrayFromValue<unsigned int>(Json::Value const &, unsigned int *, unsigned int);
template void BGSJSONUtil::ArrayFromValue<float>(Json::Value const &, float *, unsigned int);
template BSContainer::ForEachResult BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator>::ForEach<SkyStaticFunctors::InitSkyStaticFunctor>(SkyStaticFunctors::InitSkyStaticFunctor &);
template void BGSJSONUtil::ValueFromArray<unsigned char>(Json::Value &, unsigned char const *, unsigned int);
template void BGSJSONUtil::ValueFromArray<float>(Json::Value &, float const *, unsigned int);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) TESWeather::SpellData(); }
void EmitCall2(void *p) { ::new (p) TESWeather::WeatherSound(); }
#pragma inline_depth()
