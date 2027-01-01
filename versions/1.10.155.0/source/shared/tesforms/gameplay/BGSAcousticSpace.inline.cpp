// The inline functions and templates of headers that the original's compiler wrote out for BGSAcousticSpace.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSAcousticSpace;

#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/regions/tesregion.h"
#include "shared/tesforms/gameplay/bgsacousticspace.h"
#include "shared/tesforms/gameplay/bgsreverbparameters.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template bool TESForm::InitItemT<BGSReverbParameters>(BGSReverbParameters *&, unsigned int &);
template bool TESForm::InitItemT<BGSReverbParameters>(BGSReverbParameters *&, unsigned int &, TESForm *);
template bool TESForm::InitItemT<TESRegion>(TESRegion *&, unsigned int &);
template bool TESForm::InitItemT<TESRegion>(TESRegion *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSReverbParameters, TESForm::DefaultFormIDResolver<BGSReverbParameters>>(BGSReverbParameters *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<TESRegion, TESForm::DefaultFormIDResolver<TESRegion>>(TESRegion *&, unsigned int &, TESForm *);
template ConcreteFormFactory<BGSAcousticSpace, 19>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSAcousticSpace, 19, 64, 8>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSAcousticSpace, 19>::~ConcreteFormFactory<BGSAcousticSpace, 19>();
template ConcreteObjectFormFactory<BGSAcousticSpace, 19, 64, 8>::~ConcreteObjectFormFactory<BGSAcousticSpace, 19, 64, 8>();
template BGSReverbParameters * TESForm::DefaultFormIDResolver<BGSReverbParameters>::operator()(unsigned int &);
template TESRegion * TESForm::DefaultFormIDResolver<TESRegion>::operator()(unsigned int &);
template ENUM_FORM_ID ConcreteFormFactory<BGSAcousticSpace, 19>::GetFormID() const;
template char const * ConcreteFormFactory<BGSAcousticSpace, 19>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSAcousticSpace, 19, 64, 8>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSAcousticSpace, 19, 64, 8>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSAcousticSpace, 19, 64, 8>::GetObjectType() const;
