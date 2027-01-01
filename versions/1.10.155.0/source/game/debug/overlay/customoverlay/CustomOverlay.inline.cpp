// The inline functions and templates of headers that the original's compiler wrote out for CustomOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BSPrecisionTimer;
class __declspec(dllexport) BasicOverlay;
#endif

#ifdef BETAVERSION
#include <functional>
#include <iosfwd>
#include <xlocale>
#include <xtr1common>
#include "bscore/bsprecisiontimer.h"
#include "bscore/bsstring.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstscattertable.h"
#include "bsmenu/bsguioverlay.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/formcomponents/tesform.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template char *&& std::_Move<char *&>(char *&);
template std::locale *&& std::_Move<std::locale *&>(std::locale *&);
template std::basic_ifstream<char, std::char_traits<char>> && std::forward<std::basic_ifstream<char, std::char_traits<char>>>(std::basic_ifstream<char, std::char_traits<char>> &);
template std::function<TESForm * ()> && std::forward<std::function<TESForm * ()>>(std::function<TESForm * ()> &);
template std::function<void (char const *)> && std::forward<std::function<void (char const *)>>(std::function<void (char const *)> &);
template std::function<TESForm * ()> && std::move<std::function<TESForm * ()> &>(std::function<TESForm * ()> &);
template std::function<void (char const *)> && std::move<std::function<void (char const *)> &>(std::function<void (char const *)> &);
template void std::swap<char *>(char *&, char *&);
template void std::swap<std::locale *>(std::locale *&, std::locale *&);
template BSStaticStringT<520>::BSStaticStringT();
template BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::BSStringT();
template FixedLengthMemoryManagementPol<char, 520>::FixedLengthMemoryManagementPol();
template std::function<TESForm * ()>::function(std::function<TESForm * ()> &&);
template std::function<TESForm * ()>::function(std::function<TESForm * ()> &);
template std::function<TESForm * ()>::function();
template std::function<void (char const *)>::function(std::function<void (char const *)> &&);
template std::function<void (char const *)>::function(std::function<void (char const *)> &);
template std::function<void (char const *)>::function();
template BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::~BSStringT();
template FixedLengthMemoryManagementPol<char, 520>::~FixedLengthMemoryManagementPol();
#ifndef BETAVERSION
template std::basic_ifstream<char, std::char_traits<char>> & std::basic_ifstream<char, std::char_traits<char>>::operator=(std::basic_ifstream<char, std::char_traits<char>> &&);
#endif
template std::function<TESForm * ()> & std::function<TESForm * ()>::operator=(std::function<TESForm * ()> &&);
template std::function<TESForm * ()> & std::function<TESForm * ()>::operator=(std::nullptr_t);
template std::function<void (char const *)> & std::function<void (char const *)>::operator=(std::function<void (char const *)> &&);
template bool BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>>::operator==(BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>> const &) const;
template bool BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSGUIOverlay const *) const;
template bool BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>>::operator!=(BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>> const &) const;
template bool BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSGUIOverlay const *) const;
template TESForm * std::_Func_class<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()() const;
template void std::_Func_class<void, char const *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(char const *) const;
template unsigned __int64 FixedLengthMemoryManagementPol<char, 520>::Allocate(unsigned __int64, char *&);
template void BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template void FixedLengthMemoryManagementPol<char, 520>::Deallocate(char *&);
template BSGUIOverlay * BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template void BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::Init();
template unsigned __int64 BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::QMaxLength() const;
#ifndef BETAVERSION
template struct Emit<const BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int> > & (BasicOverlay::*)() const, &BasicOverlay::QSize>;
#endif
template char const * BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::QString() const;
template int BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::SPrintF(char const *, ...);
template bool BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::Set(char const *, unsigned __int64);
template void BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::SetMaxLength(unsigned __int64);
template int BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::VSPrintF(char const *, char *);
#ifndef BETAVERSION
template void std::basic_ifstream<char, std::char_traits<char>>::_Assign_rv(std::basic_ifstream<char, std::char_traits<char>> &&);
#endif
template bool std::_Func_class<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Empty() const;
template bool std::_Func_class<void, char const *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Empty() const;
template void std::_Func_class<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Reset(std::_Func_class<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> const &);
template void std::_Func_class<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Reset();
template void std::_Func_class<void, char const *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Reset(std::_Func_class<void, char const *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> const &);
template void std::_Func_class<void, char const *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Reset();
template void std::_Func_class<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Resetm(std::_Func_class<TESForm *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> &&);
template void std::_Func_class<void, char const *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Resetm(std::_Func_class<void, char const *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> &&);
#ifndef BETAVERSION
template void std::basic_ifstream<char, std::char_traits<char>>::swap(std::basic_ifstream<char, std::char_traits<char>> &);
#endif
#endif
