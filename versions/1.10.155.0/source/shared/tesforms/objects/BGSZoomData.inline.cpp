// The inline functions and templates of headers that the original's compiler wrote out for BGSZoomData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/bgszoomdata.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template bool TESFile::GetChunkDataStruct<BGSZoomData::Data>(BGSZoomData::Data &);
template ConcreteFormFactory<BGSZoomData, 146>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSZoomData, 146, 113, 4>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSZoomData, 146>::~ConcreteFormFactory<BGSZoomData, 146>();
template ConcreteObjectFormFactory<BGSZoomData, 146, 113, 4>::~ConcreteObjectFormFactory<BGSZoomData, 146, 113, 4>();
template ENUM_FORM_ID ConcreteFormFactory<BGSZoomData, 146>::GetFormID() const;
template char const * ConcreteFormFactory<BGSZoomData, 146>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSZoomData, 146, 113, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSZoomData, 146, 113, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSZoomData, 146, 113, 4>::GetObjectType() const;
