// The inline functions and templates of headers that the original's compiler wrote out for BGSReverbParameters.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgsreverbparameters.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template bool TESFile::GetChunkDataStruct<BGSReverbParameters::ReverbParams>(BGSReverbParameters::ReverbParams &);
template ConcreteFormFactory<BGSReverbParameters, 138>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSReverbParameters, 138, 102, 8>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSReverbParameters, 138>::~ConcreteFormFactory<BGSReverbParameters, 138>();
template ConcreteObjectFormFactory<BGSReverbParameters, 138, 102, 8>::~ConcreteObjectFormFactory<BGSReverbParameters, 138, 102, 8>();
template ENUM_FORM_ID ConcreteFormFactory<BGSReverbParameters, 138>::GetFormID() const;
template char const * ConcreteFormFactory<BGSReverbParameters, 138>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSReverbParameters, 138, 102, 8>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSReverbParameters, 138, 102, 8>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSReverbParameters, 138, 102, 8>::GetObjectType() const;
