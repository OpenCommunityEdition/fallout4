// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureFind.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcessContext;
class __declspec(dllexport) BGSProcessParams;

#include "bssystem/bsfixedstring.h"
#include "shared/ai/bgspackagedataobjectlist.h"
#include "shared/ai/bgsprocedurefind.local.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/ipackagedata.h"
#include "shared/misc/bgsinventorylist.h"

template BGSPackageDataObjectList * BSBetaDyncast<BGSPackageDataObjectList *, IPackageData *>(IPackageData *);
template void BGSInventoryList::ForEach<ValidateAndAddToObjectListFunctor>(ValidateAndAddToObjectListFunctor &) const;
template BGSPackageDataTypeCheck<BGSPackageDataObjectList, BGSPackageDataObjectList>::BGSPackageDataTypeCheck<BGSPackageDataObjectList, BGSPackageDataObjectList>();
template BGSPackageDataTypeCheck<BGSPackageDataObjectList, BGSPackageDataObjectList>::~BGSPackageDataTypeCheck<BGSPackageDataObjectList, BGSPackageDataObjectList>();
template BSFixedString const & BGSPackageDataTypeCheck<BGSPackageDataObjectList, BGSPackageDataObjectList>::GetDefaultTypeName() const;
template BSFixedString const & BGSPackageDataTypeCheck<BGSPackageDataObjectList, BGSPackageDataObjectList>::GetTypeName() const;
template BGSPackageDataTypeCheck<BGSPackageDataObjectList, BGSPackageDataObjectList> const * BGSPackageDataTypeCheck<BGSPackageDataObjectList, BGSPackageDataObjectList>::QInstanceS();
