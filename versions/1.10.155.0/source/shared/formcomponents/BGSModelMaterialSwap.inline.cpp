// The inline functions and templates of headers that the original's compiler wrote out for BGSModelMaterialSwap.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Setting;
class __declspec(dllexport) BSShaderProperty;
class __declspec(dllexport) BGSModelMaterialSwap;
class __declspec(dllexport) NiRTTI;
class __declspec(dllexport) TESModel;
class __declspec(dllexport) NiObject;
class __declspec(dllexport) NiAVObject;

#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsmain/setting.h"
#include "bsshader/bsshaderproperty.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/tesforms/gameplay/bgsmaterialswap.h"

template bool TESFile::GetChunkData<float>(float &);
template bool TESForm::InitItemT<BGSMaterialSwap>(BGSMaterialSwap *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSMaterialSwap, TESForm::DefaultFormIDResolver<BGSMaterialSwap>>(BGSMaterialSwap *&, unsigned int &, TESForm *);
template BSTArrayConstIterator<BGSMaterialSwap *>::BSTArrayConstIterator(BGSMaterialSwap *const *);
template BSTArrayIterator<BGSMaterialSwap *>::BSTArrayIterator(BGSMaterialSwap **);
template BSTArrayConstIterator<BGSMaterialSwap *>::~BSTArrayConstIterator<BGSMaterialSwap *>();
template BSTArrayIterator<BGSMaterialSwap *>::~BSTArrayIterator<BGSMaterialSwap *>();
template bool BSTArrayConstIterator<BGSMaterialSwap *>::operator!=(BSTArrayConstIterator<BGSMaterialSwap *> const &) const;
template BGSMaterialSwap *& BSTArrayIterator<BGSMaterialSwap *>::operator*() const;
template BSTArrayIterator<BGSMaterialSwap *> & BSTArrayIterator<BGSMaterialSwap *>::operator++();
template BGSMaterialSwap * TESForm::DefaultFormIDResolver<BGSMaterialSwap>::operator()(unsigned int &);
template TESDataHandler & BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>::QInstance();
template TESDataHandler & BSTSingletonSDMBase<BSTSDMTraits<TESDataHandler, BSTSingletonSDMOpStaticBuffer<TESDataHandler>>>::QInstance();
template TESDataHandler *& BSTSingletonSDMBase<BSTSDMTraits<TESDataHandler, BSTSingletonSDMOpStaticBuffer<TESDataHandler>>>::QInstancePtr();
template BSTArrayIterator<BGSMaterialSwap *> BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSMaterialSwap *> BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator>::end();
