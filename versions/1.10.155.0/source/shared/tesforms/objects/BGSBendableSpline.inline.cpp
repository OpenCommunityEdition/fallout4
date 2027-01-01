// The inline functions and templates of headers that the original's compiler wrote out for BGSBendableSpline.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgstextureset.h"
#include "shared/tesforms/objects/bgsbendablespline.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template bool TESFile::GetChunkDataStruct<BGSBendableSpline::SplineData>(BGSBendableSpline::SplineData &);
template bool TESFile::GetChunkDataStruct<BGSBendableSpline::SplineData_Untilv130>(BGSBendableSpline::SplineData_Untilv130 &);
template bool TESForm::InitItemT<BGSTextureSet>(BGSTextureSet *&, unsigned int &);
template bool TESForm::InitItemT<BGSTextureSet>(BGSTextureSet *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSTextureSet, TESForm::DefaultFormIDResolver<BGSTextureSet>>(BGSTextureSet *&, unsigned int &, TESForm *);
template ConcreteFormFactory<BGSBendableSpline, 53>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSBendableSpline, 53, 105, 4>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSBendableSpline, 53>::~ConcreteFormFactory<BGSBendableSpline, 53>();
template ConcreteObjectFormFactory<BGSBendableSpline, 53, 105, 4>::~ConcreteObjectFormFactory<BGSBendableSpline, 53, 105, 4>();
template BGSTextureSet * TESForm::DefaultFormIDResolver<BGSTextureSet>::operator()(unsigned int &);
template TESForm * ConcreteFormFactory<BGSBendableSpline, 53>::Create();
template ENUM_FORM_ID ConcreteFormFactory<BGSBendableSpline, 53>::GetFormID() const;
template char const * ConcreteFormFactory<BGSBendableSpline, 53>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSBendableSpline, 53, 105, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSBendableSpline, 53, 105, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSBendableSpline, 53, 105, 4>::GetObjectType() const;
