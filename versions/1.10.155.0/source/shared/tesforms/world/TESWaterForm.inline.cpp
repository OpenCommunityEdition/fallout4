// The inline functions and templates of headers that the original's compiler wrote out for TESWaterForm.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiColorA;
class __declspec(dllexport) TESWaterForm;
class __declspec(dllexport) TESObjectACTI;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsmaterialmanager.h"
#include "bssystem/bsbasicstreamer.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/world/tesimagespace.h"
#include "shared/tesforms/world/teswaterform.h"

template bool TESFile::GetChunkDataStructStream<WaterShaderData>(WaterShaderData &);
template bool TESForm::InitItemT<BGSMaterialType>(BGSMaterialType *&, unsigned int &);
template bool TESForm::InitItemT<BGSMaterialType>(BGSMaterialType *&, unsigned int &, TESForm *);
template bool TESForm::InitItemT<TESImageSpace>(TESImageSpace *&, unsigned int &);
template bool TESForm::InitItemT<TESImageSpace>(TESImageSpace *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSMaterialType, TESForm::DefaultFormIDResolver<BGSMaterialType>>(BGSMaterialType *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<TESImageSpace, TESForm::DefaultFormIDResolver<TESImageSpace>>(TESImageSpace *&, unsigned int &, TESForm *);
template ConcreteFormFactory<TESWaterForm, 87>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESWaterForm, 87, 29, 7>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESWaterForm, 87>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESWaterForm, 87, 29, 7>::~ConcreteObjectFormFactory();
template BGSMaterialType * TESForm::DefaultFormIDResolver<BGSMaterialType>::operator()(unsigned int &);
template TESImageSpace * TESForm::DefaultFormIDResolver<TESImageSpace>::operator()(unsigned int &);
template TESForm * ConcreteFormFactory<TESWaterForm, 87>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESWaterForm, 87>::GetFormID() const;
template char const * ConcreteFormFactory<TESWaterForm, 87>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESWaterForm, 87, 29, 7>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESWaterForm, 87, 29, 7>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESWaterForm, 87, 29, 7>::GetObjectType() const;
template unsigned int const BSStreamer::BaseT<BSStreamer::ScrapAllocator>::InBuffer() const;
template BSMaterialManager & BSTSingletonSDM<BSMaterialManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSMaterialManager & BSTSingletonSDMBase<BSTSDMTraits<BSMaterialManager, BSTSingletonSDMOpStaticBuffer<BSMaterialManager>>>::QInstance();
template BSMaterialManager *& BSTSingletonSDMBase<BSTSDMTraits<BSMaterialManager, BSTSingletonSDMOpStaticBuffer<BSMaterialManager>>>::QInstancePtr();
