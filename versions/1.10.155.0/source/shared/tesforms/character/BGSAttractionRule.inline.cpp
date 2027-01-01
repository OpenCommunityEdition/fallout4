// The inline functions and templates of headers that the original's compiler wrote out for BGSAttractionRule.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSAttractionRule;

#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/bgsattractionrule.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template bool TESFile::GetChunkDataStruct<BGSAttractionRule::ATTRACTION_RULE_DATA>(BGSAttractionRule::ATTRACTION_RULE_DATA &);
template bool TESFile::GetChunkDataStruct<BGSAttractionRule::ATTRACTION_RULE_DATA_OLD>(BGSAttractionRule::ATTRACTION_RULE_DATA_OLD &);
template ConcreteFormFactory<BGSAttractionRule, 151>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSAttractionRule, 151, 120, 4>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSAttractionRule, 151>::~ConcreteFormFactory<BGSAttractionRule, 151>();
template ConcreteObjectFormFactory<BGSAttractionRule, 151, 120, 4>::~ConcreteObjectFormFactory<BGSAttractionRule, 151, 120, 4>();
template ENUM_FORM_ID ConcreteFormFactory<BGSAttractionRule, 151>::GetFormID() const;
template char const * ConcreteFormFactory<BGSAttractionRule, 151>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSAttractionRule, 151, 120, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSAttractionRule, 151, 120, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSAttractionRule, 151, 120, 4>::GetObjectType() const;
