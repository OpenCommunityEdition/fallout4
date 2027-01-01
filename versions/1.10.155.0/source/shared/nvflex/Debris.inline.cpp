// The inline functions and templates of headers that the original's compiler wrote out for Debris.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace NVFlex { struct __declspec(dllexport) CreatureTemplate; }
namespace NVFlex { struct __declspec(dllexport) DebrisTemplate; }
namespace NVFlex { struct __declspec(dllexport) ExplosionTemplate; }
class __declspec(dllexport) BSGeometry;

#include <fstream>
#include <iosfwd>
#include <stdio.h>
#include <streambuf>
#include <xlocale>
#include <xmemory0>
#include <xstring>
#include <xutility>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/newoverloads.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/gamebryoenums.h"
#include "shared/nvflex/debris.h"
#include "shared/nvflex/debris.local.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void BSTArray<NVFlex::CreatureTemplate *, BSTArrayHeapAllocator>::ConstructItems<NVFlex::CreatureTemplate *const &>(unsigned int, unsigned int, NVFlex::CreatureTemplate *const &);
template void BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator>::ConstructItems<NVFlex::DebrisTemplate *const &>(unsigned int, unsigned int, NVFlex::DebrisTemplate *const &);
template void BSTArray<NVFlex::ExplosionTemplate *, BSTArrayHeapAllocator>::ConstructItems<NVFlex::ExplosionTemplate *const &>(unsigned int, unsigned int, NVFlex::ExplosionTemplate *const &);
template void BSTArray<BSTriShape *, BSTArrayHeapAllocator>::ConstructItems<BSTriShape *const &>(unsigned int, unsigned int, BSTriShape *const &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphAVObjects<NVFlex::CollectMeshes>(NiAVObject *, NVFlex::CollectMeshes &);
template char * std::_Allocate<char>(unsigned __int64, char *);
template struct Emit<bool (*)(char &, _iobuf *), &std::_Fgetc<char>>;
template struct Emit<bool (*)(char, _iobuf *), &std::_Fputc<char>>;
template struct Emit<bool (*)(const char &, _iobuf *), &std::_Ungetc<char>>;
template void std::_Wrap_alloc<std::allocator<char>>::construct<char *, char *&>(char **, char *&);
template void std::allocator<char>::construct<char *, char *&>(char **, char *&);
template void std::allocator_traits<std::allocator<char>>::construct<char *, char *&>(std::allocator<char> &, char **, char *&);
template char *& std::forward<char *&>(char *&);
template BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator> && std::move<BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator> &>(BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator> &);
template NiPoint3 && std::move<NiPoint3 &>(NiPoint3 &);
template BSTArray<NVFlex::CreatureTemplate *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator>::BSTArray(BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator> const &);
template BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NVFlex::ExplosionTemplate *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTriShape *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<NVFlex::DebrisTemplate *>::BSTArrayConstIterator(NVFlex::DebrisTemplate *const *);
template std::_String_alloc<0, std::_String_base_types<char, std::allocator<char>>>::_String_alloc(std::allocator<char> const &);
template std::_String_const_iterator<std::_String_val<std::_Simple_types<char>>>::_String_const_iterator(char const *, std::_Container_base0 const *);
template std::_String_iterator<std::_String_val<std::_Simple_types<char>>>::_String_iterator(char *, std::_Container_base0 const *);
template std::_String_val<std::_Simple_types<char>>::_String_val();
template std::basic_filebuf<char, std::char_traits<char>>::basic_filebuf(_iobuf *);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>>::basic_string(char const *);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>>::basic_string();
template std::basic_string<char, std::char_traits<char>, std::allocator<char>>::basic_string(unsigned __int64, char);
template std::fpos<int>::fpos(int, __int64);
template std::fpos<int>::fpos(__int64);
template BSTArray<NVFlex::CreatureTemplate *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NVFlex::ExplosionTemplate *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTriShape *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<NVFlex::DebrisTemplate *>::~BSTArrayConstIterator();
template bool BSTArrayConstIterator<NVFlex::DebrisTemplate *>::operator!=(BSTArrayConstIterator<NVFlex::DebrisTemplate *> const &) const;
template NVFlex::CreatureTemplate *& BSTArray<NVFlex::CreatureTemplate *, BSTArrayHeapAllocator>::operator[](unsigned int);
template NVFlex::DebrisTemplate *& BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator>::operator[](unsigned int);
template NVFlex::ExplosionTemplate *& BSTArray<NVFlex::ExplosionTemplate *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTriShape *& BSTArray<BSTriShape *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator> & BSTArray<BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPoint3 & BSTArray<NiPoint3, BSTArrayHeapAllocator>::operator[](unsigned int);
template struct EmitConversion<std::fpos<int>, __int64>;
template NVFlex::DebrisTemplate *const & BSTArrayConstIterator<NVFlex::DebrisTemplate *>::operator*() const;
template char const & std::_String_const_iterator<std::_String_val<std::_Simple_types<char>>>::operator*() const;
template char & std::_String_iterator<std::_String_val<std::_Simple_types<char>>>::operator*() const;
template BSTArrayConstIterator<NVFlex::DebrisTemplate *> & BSTArrayConstIterator<NVFlex::DebrisTemplate *>::operator++();
template unsigned int BSTArray<NVFlex::CreatureTemplate *, BSTArrayHeapAllocator>::Add(NVFlex::CreatureTemplate *const &);
template unsigned int BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator>::Add(NVFlex::DebrisTemplate *const &);
template unsigned int BSTArray<NVFlex::ExplosionTemplate *, BSTArrayHeapAllocator>::Add(NVFlex::ExplosionTemplate *const &);
template unsigned int BSTArray<BSTriShape *, BSTArrayHeapAllocator>::Add(BSTriShape *const &);
template unsigned int BSTArray<BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::Add(BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator> &&);
template unsigned int BSTArray<NiPoint3, BSTArrayHeapAllocator>::Add(NiPoint3 &&);
template unsigned int BSTArray<NVFlex::CreatureTemplate *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NVFlex::ExplosionTemplate *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTriShape *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPoint3, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<NVFlex::CreatureTemplate *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NVFlex::ExplosionTemplate *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTriShape *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NVFlex::CreatureTemplate *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NVFlex::ExplosionTemplate *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTriShape *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Chassign(unsigned __int64, unsigned __int64, char);
template bool std::basic_filebuf<char, std::char_traits<char>>::_Endwrite();
template bool std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Grow(unsigned __int64, bool);
template void std::basic_filebuf<char, std::char_traits<char>>::_Init(_iobuf *, std::basic_filebuf<char, std::char_traits<char>>::_Initfl);
template void std::basic_filebuf<char, std::char_traits<char>>::_Initcvt(std::codecvt<char, char, int> const *);
template bool std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Inside(char const *);
template void std::basic_filebuf<char, std::char_traits<char>>::_Lock();
template char const * std::_String_val<std::_Simple_types<char>>::_Myptr() const;
template void std::basic_filebuf<char, std::char_traits<char>>::_Unlock();
template void std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Xlen() const;
template void std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Xran() const;
template char * std::_Wrap_alloc<std::allocator<char>>::allocate(unsigned __int64);
template char * std::allocator<char>::allocate(unsigned __int64);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::append(unsigned __int64, char);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::assign(std::basic_string<char, std::char_traits<char>, std::allocator<char>> const &, unsigned __int64, unsigned __int64);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::assign(char const *);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::assign(char const *, unsigned __int64);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::assign(unsigned __int64, char);
template struct Emit<char * (*)(char *, unsigned __int64, char), &std::char_traits<char>::assign>;
template BSTArrayConstIterator<NVFlex::DebrisTemplate *> BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator>::begin() const;
template std::_String_iterator<std::_String_val<std::_Simple_types<char>>> std::basic_string<char, std::char_traits<char>, std::allocator<char>>::begin();
template std::basic_filebuf<char, std::char_traits<char>> * std::basic_filebuf<char, std::char_traits<char>>::close();
template BSTArrayConstIterator<NVFlex::DebrisTemplate *> BSTArray<NVFlex::DebrisTemplate *, BSTArrayHeapAllocator>::end() const;
template struct Emit<int (*)(), &std::char_traits<char>::eof>;
template struct Emit<bool (*)(const int &, const int &), &std::char_traits<char>::eq_int_type>;
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::erase(unsigned __int64, unsigned __int64);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::erase(unsigned __int64);
template void std::basic_filebuf<char, std::char_traits<char>>::imbue(std::locale const &);
template struct Emit<unsigned __int64 (*)(const char *), &std::char_traits<char>::length>;
template unsigned __int64 std::_Wrap_alloc<std::allocator<char>>::max_size() const;
template unsigned __int64 std::allocator<char>::max_size() const;
template unsigned __int64 std::allocator_traits<std::allocator<char>>::max_size(std::allocator<char> const &);
template unsigned __int64 std::basic_string<char, std::char_traits<char>, std::allocator<char>>::max_size() const;
template struct Emit<char * (*)(char *, const char *, unsigned __int64), &std::char_traits<char>::move>;
template struct Emit<int (*)(const int &), &std::char_traits<char>::not_eof>;
template std::basic_filebuf<char, std::char_traits<char>> * std::basic_filebuf<char, std::char_traits<char>>::open(char const *, int, int);
template struct Emit<char * (*)(char *, const char *), &ourStrcpy>;
template std::fpos<int> std::basic_filebuf<char, std::char_traits<char>>::seekpos(std::fpos<int>, int);
template __int64 std::fpos<int>::seekpos() const;
template std::basic_streambuf<char, std::char_traits<char>> * std::basic_filebuf<char, std::char_traits<char>>::setbuf(char *, __int64);
template unsigned __int64 std::basic_string<char, std::char_traits<char>, std::allocator<char>>::size() const;
template int std::fpos<int>::state() const;
template int std::basic_filebuf<char, std::char_traits<char>>::sync();
template struct Emit<char (*)(const int &), &std::char_traits<char>::to_char_type>;
template struct Emit<int (*)(const char &), &std::char_traits<char>::to_int_type>;
