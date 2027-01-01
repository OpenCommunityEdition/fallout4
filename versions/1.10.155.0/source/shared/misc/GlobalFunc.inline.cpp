// The inline functions and templates of headers that the original's compiler wrote out for GlobalFunc.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <deque>
#include <iosfwd>
#include <xmemory0>
#include <xstring>
#include <xutility>
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "sdk/jsoncpp/include/json/json.h"
#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#endif

template char * std::addressof<char>(char &);
template void std::_Wrap_alloc<std::allocator<char>>::destroy<char *>(char **);
template void std::allocator<char>::destroy<char *>(char **);
template void std::allocator_traits<std::allocator<char>>::destroy<char *>(std::allocator<char> &, char **);
template void std::_Wrap_alloc<std::allocator<Json::Value *>>::destroy<Json::Value **>(Json::Value ***);
template void std::allocator<Json::Value *>::destroy<Json::Value **>(Json::Value ***);
template void std::allocator_traits<std::allocator<Json::Value *>>::destroy<Json::Value **>(std::allocator<Json::Value *> &, Json::Value ***);
template void std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo>>::destroy<Json::Reader::ErrorInfo *>(Json::Reader::ErrorInfo **);
template void std::allocator<Json::Reader::ErrorInfo>::destroy<Json::Reader::ErrorInfo *>(Json::Reader::ErrorInfo **);
template void std::allocator_traits<std::allocator<Json::Reader::ErrorInfo>>::destroy<Json::Reader::ErrorInfo *>(std::allocator<Json::Reader::ErrorInfo> &, Json::Reader::ErrorInfo **);
template void std::_Wrap_alloc<std::allocator<Json::Value *>>::destroy<Json::Value *>(Json::Value **);
template void std::allocator<Json::Value *>::destroy<Json::Value *>(Json::Value **);
template void std::allocator_traits<std::allocator<Json::Value *>>::destroy<Json::Value *>(std::allocator<Json::Value *> &, Json::Value **);
template void std::_Wrap_alloc<std::allocator<std::_Container_proxy>>::destroy<std::_Container_proxy>(std::_Container_proxy *);
template void std::allocator<std::_Container_proxy>::destroy<std::_Container_proxy>(std::_Container_proxy *);
template void std::allocator_traits<std::allocator<std::_Container_proxy>>::destroy<std::_Container_proxy>(std::allocator<std::_Container_proxy> &, std::_Container_proxy *);
template NiTFlags<unsigned short, NiProperty>::NiTFlags<unsigned short, NiProperty>();
template std::_Wrap_alloc<std::allocator<char>>::_Wrap_alloc<std::allocator<char>>();
template std::_Wrap_alloc<std::allocator<Json::Value *>>::_Wrap_alloc<std::allocator<Json::Value *>>();
template std::_Wrap_alloc<std::allocator<std::_Container_proxy>>::_Wrap_alloc<std::allocator<std::_Container_proxy>>();
template std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo>>::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo>>();
template std::allocator<char>::allocator<char>();
template std::allocator<Json::Value *>::allocator<Json::Value *>();
template std::allocator<std::_Container_proxy>::allocator<std::_Container_proxy>();
template std::allocator<Json::Reader::ErrorInfo>::allocator<Json::Reader::ErrorInfo>();
template NiTFlags<unsigned short, NiProperty> & NiTFlags<unsigned short, NiProperty>::operator=(unsigned short const &);
template void NiTFlags<unsigned short, NiProperty>::SetBit(bool, unsigned short);
template void NiTFlags<unsigned short, NiProperty>::SetField(unsigned short, unsigned short, unsigned short);
template void std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Eos(unsigned __int64);
template std::_Wrap_alloc<std::allocator<Json::Value *>> std::_Deque_alloc<0, std::_Deque_base_types<Json::Value *, std::allocator<Json::Value *>>>::_Getal() const;
template std::_Wrap_alloc<std::allocator<Json::Reader::ErrorInfo>> std::_Deque_alloc<0, std::_Deque_base_types<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo>>>::_Getal() const;
template std::_Wrap_alloc<std::allocator<char>> std::_String_alloc<0, std::_String_base_types<char, std::allocator<char>>>::_Getal() const;
template unsigned __int64 std::_Deque_val<std::_Deque_simple_types<Json::Value *>>::_Getblock(unsigned __int64) const;
template unsigned __int64 std::_Deque_val<std::_Deque_simple_types<Json::Reader::ErrorInfo>>::_Getblock(unsigned __int64) const;
template char * std::_String_val<std::_Simple_types<char>>::_Myptr();
template bool std::deque<Json::Value *, std::allocator<Json::Value *>>::empty() const;
template bool std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo>>::empty() const;
template void std::deque<Json::Value *, std::allocator<Json::Value *>>::pop_back();

#ifdef BETAVERSION
template unsigned int AddUnique<NiTexture *, BSScrapArrayAllocator>(BSTArray<NiTexture *, BSScrapArrayAllocator> &, NiTexture *const &);
template void BSTArray<NiTexture *, BSScrapArrayAllocator>::ConstructItems<NiTexture *const &>(unsigned int, unsigned int, NiTexture *const &);
template unsigned int Find<NiTexture *, ArrayEqualFunctor<NiTexture *, NiTexture *>, BSScrapArrayAllocator, NiTexture *>(BSTArray<NiTexture *, BSScrapArrayAllocator> const &, NiTexture *const &, unsigned int, ArrayEqualFunctor<NiTexture *, NiTexture *> const &);
template unsigned int Find<NiTexture *, BSScrapArrayAllocator, NiTexture *>(BSTArray<NiTexture *, BSScrapArrayAllocator> const &, NiTexture *const &);
template BSScrapArray<NiTexture *>::BSScrapArray<NiTexture *>();
template BSTArray<NiTexture *, BSScrapArrayAllocator>::BSTArray<NiTexture *, BSScrapArrayAllocator>();
template BSTArray<NiTexture *, BSScrapArrayAllocator>::~BSTArray<NiTexture *, BSScrapArrayAllocator>();
template NiTexture *const & BSTArray<NiTexture *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<NiTexture *, NiTexture *>::operator()(NiTexture *const &, NiTexture *const &) const;
template unsigned int BSTArray<NiTexture *, BSScrapArrayAllocator>::Add(NiTexture *const &);
template unsigned int BSTArray<NiTexture *, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<NiTexture *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NiTexture *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
#endif
