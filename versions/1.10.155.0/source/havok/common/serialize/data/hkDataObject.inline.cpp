// The inline functions and templates of headers that the original's compiler wrote out for hkDataObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<void (hkDataClass::Cinfo::Member::*)(const char *, hkTypeManager::Type *), &hkDataClass::Cinfo::Member::set>;
