// The inline functions and templates of headers that the original's compiler wrote out for BSGameHTMLServer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include <iosfwd>
#include <sstream>
#include <xmemory0>
#include <xstring>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "shared/facegen/bsfacegenninode.h"
#endif

#ifdef BETAVERSION
template void BSTArray<BSFaceGenNiNode *, BSScrapArrayAllocator>::ConstructItems<BSFaceGenNiNode *const &>(unsigned int, unsigned int, BSFaceGenNiNode *const &);
template BSScrapArray<BSFaceGenNiNode *>::BSScrapArray<BSFaceGenNiNode *>();
template BSTArray<BSFaceGenNiNode *, BSScrapArrayAllocator>::BSTArray<BSFaceGenNiNode *, BSScrapArrayAllocator>();
template std::basic_stringbuf<char, std::char_traits<char>, std::allocator<char>>::basic_stringbuf(std::basic_string<char, std::char_traits<char>, std::allocator<char>> const &, int);
template BSTArray<BSFaceGenNiNode *, BSScrapArrayAllocator>::~BSTArray<BSFaceGenNiNode *, BSScrapArrayAllocator>();
template std::basic_istringstream<char, std::char_traits<char>, std::allocator<char>>::~basic_istringstream<char, std::char_traits<char>, std::allocator<char>>();
template BSFaceGenNiNode *& BSTArray<BSFaceGenNiNode *, BSScrapArrayAllocator>::operator[](unsigned int);
template unsigned int BSTArray<BSFaceGenNiNode *, BSScrapArrayAllocator>::Add(BSFaceGenNiNode *const &);
template unsigned int BSTArray<BSFaceGenNiNode *, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BSFaceGenNiNode *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSFaceGenNiNode *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
#endif
