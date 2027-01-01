// The inline functions and templates of headers that the original's compiler wrote out for BGSAimModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/bgsaimmodel.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template bool TESFile::GetChunkDataStruct<BGSAimModel::Data>(BGSAimModel::Data &);
template ConcreteFormFactory<BGSAimModel, 141>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSAimModel, 141, 108, 4>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSAimModel, 141>::~ConcreteFormFactory<BGSAimModel, 141>();
template ConcreteObjectFormFactory<BGSAimModel, 141, 108, 4>::~ConcreteObjectFormFactory<BGSAimModel, 141, 108, 4>();
template TESForm * ConcreteFormFactory<BGSAimModel, 141>::Create();
template ENUM_FORM_ID ConcreteFormFactory<BGSAimModel, 141>::GetFormID() const;
template char const * ConcreteFormFactory<BGSAimModel, 141>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSAimModel, 141, 108, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSAimModel, 141, 108, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSAimModel, 141, 108, 4>::GetObjectType() const;
