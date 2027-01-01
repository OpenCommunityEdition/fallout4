// The inline functions and templates of headers that the original's compiler wrote out for BSScriptTypeInfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { class __declspec(dllexport) ObjectTypeInfo; }
namespace BSScript { class __declspec(dllexport) StructTypeInfo; }

#include "bscore/bscoreutils.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscriptstructtypeinfo.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bssystem/bstsmartpointer.h"

template void BSSwap<BSScript::IComplexType *>(BSScript::IComplexType *&, BSScript::IComplexType *&);
template BSScript::IComplexType *&& std::move<BSScript::IComplexType *&>(BSScript::IComplexType *&);
template BSScript::StructTypeInfo * BSTSmartPointer<BSScript::StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
