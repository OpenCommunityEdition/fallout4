// The inline functions and templates of headers that the original's compiler wrote out for TESConditionItem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESConditionItem;
struct __declspec(dllexport) CONDITION_ITEM_DATA;

#include "shared/ai/iaitarget.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/tesconditionitem.h"

template IAITarget const * BSBetaDyncast<IAITarget const *, IPackageData const *>(IPackageData const *);
