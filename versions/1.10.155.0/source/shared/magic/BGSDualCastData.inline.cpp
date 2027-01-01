// The inline functions and templates of headers that the original's compiler wrote out for BGSDualCastData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BGSDualCastDataDEF;
class __declspec(dllexport) TESObject;
class __declspec(dllexport) TESForm;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/bgsdualcastdata.h"
#include "shared/tesforms/gameplay/bgsimpactdataset.h"
#include "shared/tesforms/objects/bgsartobject.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/teseffectshader.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template bool TESFile::GetChunkDataStructStream<BGSDualCastDataDEF>(BGSDualCastDataDEF &);
template bool TESForm::InitItemT<BGSArtObject>(BGSArtObject *&, unsigned int &);
template bool TESForm::InitItemT<BGSArtObject>(BGSArtObject *&, unsigned int &, TESForm *);
template bool TESForm::InitItemT<BGSExplosion>(BGSExplosion *&, unsigned int &);
template bool TESForm::InitItemT<BGSExplosion>(BGSExplosion *&, unsigned int &, TESForm *);
template bool TESForm::InitItemT<BGSImpactDataSet>(BGSImpactDataSet *&, unsigned int &);
template bool TESForm::InitItemT<BGSImpactDataSet>(BGSImpactDataSet *&, unsigned int &, TESForm *);
template bool TESForm::InitItemT<BGSProjectile>(BGSProjectile *&, unsigned int &);
template bool TESForm::InitItemT<BGSProjectile>(BGSProjectile *&, unsigned int &, TESForm *);
template bool TESForm::InitItemT<TESEffectShader>(TESEffectShader *&, unsigned int &);
template bool TESForm::InitItemT<TESEffectShader>(TESEffectShader *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSArtObject, TESForm::DefaultFormIDResolver<BGSArtObject>>(BGSArtObject *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSExplosion, TESForm::DefaultFormIDResolver<BGSExplosion>>(BGSExplosion *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSImpactDataSet, TESForm::DefaultFormIDResolver<BGSImpactDataSet>>(BGSImpactDataSet *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSProjectile, TESForm::DefaultFormIDResolver<BGSProjectile>>(BGSProjectile *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<TESEffectShader, TESForm::DefaultFormIDResolver<TESEffectShader>>(TESEffectShader *&, unsigned int &, TESForm *);
template ConcreteFormFactory<BGSDualCastData, 133>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSDualCastData, 133, 95, 2>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSDualCastData, 133>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSDualCastData, 133, 95, 2>::~ConcreteObjectFormFactory();
template BGSArtObject * TESForm::DefaultFormIDResolver<BGSArtObject>::operator()(unsigned int &);
template BGSExplosion * TESForm::DefaultFormIDResolver<BGSExplosion>::operator()(unsigned int &);
template BGSImpactDataSet * TESForm::DefaultFormIDResolver<BGSImpactDataSet>::operator()(unsigned int &);
template BGSProjectile * TESForm::DefaultFormIDResolver<BGSProjectile>::operator()(unsigned int &);
template TESEffectShader * TESForm::DefaultFormIDResolver<TESEffectShader>::operator()(unsigned int &);
template ENUM_FORM_ID ConcreteFormFactory<BGSDualCastData, 133>::GetFormID() const;
template char const * ConcreteFormFactory<BGSDualCastData, 133>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSDualCastData, 133, 95, 2>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSDualCastData, 133, 95, 2>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSDualCastData, 133, 95, 2>::GetObjectType() const;
