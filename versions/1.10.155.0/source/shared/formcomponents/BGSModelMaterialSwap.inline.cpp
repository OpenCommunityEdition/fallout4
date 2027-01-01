// The inline functions and templates of headers that the original's compiler wrote out for BGSModelMaterialSwap.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Setting;
class __declspec(dllexport) BSShaderProperty;
class __declspec(dllexport) BGSModelMaterialSwap;
class __declspec(dllexport) NiRTTI;
class __declspec(dllexport) TESModel;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) NiObject;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) BSGeometry;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceentryqueue.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsshaderdata.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshadertextureset.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/tesforms/gameplay/bgsmaterialswap.h"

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

template bool TESFile::GetChunkData<float>(float &);
template bool TESForm::InitItemT<BGSMaterialSwap>(BGSMaterialSwap *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSMaterialSwap, TESForm::DefaultFormIDResolver<BGSMaterialSwap>>(BGSMaterialSwap *&, unsigned int &, TESForm *);
template BSTArrayConstIterator<BGSMaterialSwap *>::BSTArrayConstIterator(BGSMaterialSwap *const *);
template BSTArrayIterator<BGSMaterialSwap *>::BSTArrayIterator(BGSMaterialSwap **);
template BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>::RHandleType();
template BSTArrayConstIterator<BGSMaterialSwap *>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSMaterialSwap *>::~BSTArrayIterator();
template BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>::~RHandleType();
template bool BSTArrayConstIterator<BGSMaterialSwap *>::operator!=(BSTArrayConstIterator<BGSMaterialSwap *> const &) const;
template struct EmitConversion<NiPointer<NiProperty>, NiProperty *>;
template BSShaderTextureSet * NiPointer<BSShaderTextureSet>::operator->() const;
template BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> * BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>::operator->() const;
template BGSMaterialSwap *& BSTArrayIterator<BGSMaterialSwap *>::operator*() const;
template BSTArrayIterator<BGSMaterialSwap *> & BSTArrayIterator<BGSMaterialSwap *>::operator++();
template BGSMaterialSwap * TESForm::DefaultFormIDResolver<BGSMaterialSwap>::operator()(unsigned int &);
template struct Emit<const char * (*)(const char *, const char *), &BSstristr>;
template struct Emit<bool (TESDataHandler::*)(), &TESDataHandler::GetSaveLoad>;
template void BSResource::EntryBucketQueue<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, 32>::Push(BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> *, unsigned int);
template void BSResource::EntryQueue<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>>::Push(BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> *);
template void BSResource::EntryBucketQueue<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, 32>::PushAbsolute(BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> *, unsigned int);
template BSShaderData *const & BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>::QData() const;
template BSResource::EntryDB<BSMaterialDB::DBTraits> & BSTSingletonSDM<BSResource::EntryDB<BSMaterialDB::DBTraits>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template TESDataHandler & BSTSingletonSDM<TESDataHandler, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSResource::EntryDB<BSMaterialDB::DBTraits> & BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSMaterialDB::DBTraits>, BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSMaterialDB::DBTraits>>>>::QInstance();
template TESDataHandler & BSTSingletonSDMBase<BSTSDMTraits<TESDataHandler, BSTSingletonSDMOpStaticBuffer<TESDataHandler>>>::QInstance();
template BSResource::EntryDB<BSMaterialDB::DBTraits> *& BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSMaterialDB::DBTraits>, BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSMaterialDB::DBTraits>>>>::QInstancePtr();
template TESDataHandler *& BSTSingletonSDMBase<BSTSDMTraits<TESDataHandler, BSTSingletonSDMOpStaticBuffer<TESDataHandler>>>::QInstancePtr();
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>>::QueueRelease(BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> *);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>>::Release(BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> *);
template void BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>::Release(BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> *);
template BSTArrayIterator<BGSMaterialSwap *> BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSMaterialSwap *> BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator>::end();
