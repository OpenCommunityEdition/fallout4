// The inline functions and templates of headers that the original's compiler wrote out for BSScriptMemoryPagePolicy.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { struct __declspec(dllexport) IMemoryPagePolicy; }
namespace BSScript { class __declspec(dllexport) MemoryPage; }

#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptmemorypagepolicy.h"
#include "bssystem/bstsmartpointer.h"

template BSTSmartPointer<BSScript::MemoryPage, ::BSTSmartPointerAutoPtr> const & BSTSmartPointer<BSScript::MemoryPage, ::BSTSmartPointerAutoPtr>::operator=(BSScript::MemoryPage *);
template bool BSTSmartPointer<BSScript::MemoryPage, ::BSTSmartPointerAutoPtr>::operator!() const;
template bool BSTSmartPointer<BSScript::MemoryPage, ::BSTSmartPointerAutoPtr>::operator==(BSScript::MemoryPage const *) const;
template bool BSTSmartPointer<BSScript::MemoryPage, ::BSTSmartPointerAutoPtr>::operator!=(BSScript::MemoryPage const *) const;
template BSScript::MemoryPage * BSTSmartPointerAutoPtr<BSScript::MemoryPage>::Acquire(BSScript::MemoryPage *&);
