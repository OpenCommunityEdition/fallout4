// The inline functions and templates of headers that the original's compiler wrote out for BSLua.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace BSVM { class __declspec(dllexport) VMBase; }
#endif

#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#endif

#ifdef BETAVERSION
template BSStaticStringT<2048>::BSStaticStringT();
template BSStringT<char, 2048, ::FixedLengthMemoryManagementPol>::BSStringT();
template BSTArray<unsigned char, BSTArrayHeapAllocator>::BSTArray(unsigned int);
#ifndef BETAVERSION
template BSTSingletonSDM<BSVM::Lua::LuaMemory, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
#endif
#ifndef BETAVERSION
template BSTSingletonSDM<BSVM::Lua::LuaThread, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMBase<BSTSDMTraits<BSVM::Lua::LuaMemory, BSTSingletonSDMOpStaticBuffer<BSVM::Lua::LuaMemory>>>::BSTSingletonSDMBase();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMBase<BSTSDMTraits<BSVM::Lua::LuaThread, BSTSingletonSDMOpStaticBuffer<BSVM::Lua::LuaThread>>>::BSTSingletonSDMBase();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMOpStaticBuffer<BSVM::Lua::LuaMemory>::BSTSingletonSDMOpStaticBuffer();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMOpStaticBuffer<BSVM::Lua::LuaThread>::BSTSingletonSDMOpStaticBuffer();
#endif
template FixedLengthMemoryManagementPol<char, 2048>::FixedLengthMemoryManagementPol();
template BSStringT<char, 2048, ::FixedLengthMemoryManagementPol>::~BSStringT();
#ifndef BETAVERSION
template BSTSingletonSDM<BSVM::Lua::LuaMemory, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
#endif
#ifndef BETAVERSION
template BSTSingletonSDM<BSVM::Lua::LuaThread, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMBase<BSTSDMTraits<BSVM::Lua::LuaMemory, BSTSingletonSDMOpStaticBuffer<BSVM::Lua::LuaMemory>>>::~BSTSingletonSDMBase();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMBase<BSTSDMTraits<BSVM::Lua::LuaThread, BSTSingletonSDMOpStaticBuffer<BSVM::Lua::LuaThread>>>::~BSTSingletonSDMBase();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMOpStaticBuffer<BSVM::Lua::LuaMemory>::~BSTSingletonSDMOpStaticBuffer();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMOpStaticBuffer<BSVM::Lua::LuaThread>::~BSTSingletonSDMOpStaticBuffer();
#endif
template FixedLengthMemoryManagementPol<char, 2048>::~FixedLengthMemoryManagementPol();
template BSStaticStringT<2048> & BSStaticStringT<2048>::operator=(char const *);
template BSStringT<char, 260, ::FixedLengthMemoryManagementPol> & BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::operator<<(char const *);
template char const *const & BSTArrayConstIterator<char const *>::operator*() const;
template BSTArrayConstIterator<char const *> & BSTArrayConstIterator<char const *>::operator++();
template BSStaticStringT<2048> & BSStaticStringT<2048>::operator+=(char const *);
template BSStringT<char, 2048, ::FixedLengthMemoryManagementPol> & BSStringT<char, 2048, ::FixedLengthMemoryManagementPol>::operator+=(char const *);
template unsigned __int64 FixedLengthMemoryManagementPol<char, 2048>::Allocate(unsigned __int64, char *&);
template void BSStringT<char, 2048, ::FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
#ifndef BETAVERSION
template BSVM::Lua::LuaMemory * BSTSingletonSDMOpStaticBuffer<BSVM::Lua::LuaMemory>::Create();
#endif
#ifndef BETAVERSION
template BSVM::Lua::LuaThread * BSTSingletonSDMOpStaticBuffer<BSVM::Lua::LuaThread>::Create();
#endif
template void FixedLengthMemoryManagementPol<char, 2048>::Deallocate(char *&);
#ifndef BETAVERSION
template void BSTSingletonSDMOpStaticBuffer<BSVM::Lua::LuaMemory>::Destroy(BSVM::Lua::LuaMemory *);
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMOpStaticBuffer<BSVM::Lua::LuaThread>::Destroy(BSVM::Lua::LuaThread *);
#endif
template void BSStringT<char, 2048, ::FixedLengthMemoryManagementPol>::Init();
#ifndef BETAVERSION
template void BSTSingletonSDM<BSVM::Lua::LuaMemory, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDM<BSVM::Lua::LuaThread, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<BSVM::Lua::LuaMemory, BSTSingletonSDMOpStaticBuffer<BSVM::Lua::LuaMemory>>>::InitSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<BSVM::Lua::LuaThread, BSTSingletonSDMOpStaticBuffer<BSVM::Lua::LuaThread>>>::InitSDM();
#endif
template bool BSTArray<unsigned char, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
#ifndef BETAVERSION
template void BSTSingletonSDM<BSVM::Lua::LuaMemory, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDM<BSVM::Lua::LuaThread, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<BSVM::Lua::LuaMemory, BSTSingletonSDMOpStaticBuffer<BSVM::Lua::LuaMemory>>>::KillSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<BSVM::Lua::LuaThread, BSTSingletonSDMOpStaticBuffer<BSVM::Lua::LuaThread>>>::KillSDM();
#endif
#ifndef BETAVERSION
template void * BSTSingletonSDMOpStaticBuffer<BSVM::Lua::LuaMemory>::QBuffer();
#endif
#ifndef BETAVERSION
template void * BSTSingletonSDMOpStaticBuffer<BSVM::Lua::LuaThread>::QBuffer();
#endif
#ifndef BETAVERSION
template bool BSTSingletonSDMBase<BSTSDMTraits<BSVM::Lua::LuaThread, BSTSingletonSDMOpStaticBuffer<BSVM::Lua::LuaThread>>>::QInitialized();
#endif
#ifndef BETAVERSION
template BSVM::Lua::LuaMemory & BSTSingletonSDM<BSVM::Lua::LuaMemory, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
#endif
#ifndef BETAVERSION
template BSVM::Lua::LuaThread & BSTSingletonSDM<BSVM::Lua::LuaThread, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
#endif
#ifndef BETAVERSION
template BSVM::Lua::LuaMemory & BSTSingletonSDMBase<BSTSDMTraits<BSVM::Lua::LuaMemory, BSTSingletonSDMOpStaticBuffer<BSVM::Lua::LuaMemory>>>::QInstance();
#endif
#ifndef BETAVERSION
template BSVM::Lua::LuaThread & BSTSingletonSDMBase<BSTSDMTraits<BSVM::Lua::LuaThread, BSTSingletonSDMOpStaticBuffer<BSVM::Lua::LuaThread>>>::QInstance();
#endif
#ifndef BETAVERSION
template BSVM::Lua::LuaMemory *& BSTSingletonSDMBase<BSTSDMTraits<BSVM::Lua::LuaMemory, BSTSingletonSDMOpStaticBuffer<BSVM::Lua::LuaMemory>>>::QInstancePtr();
#endif
#ifndef BETAVERSION
template BSVM::Lua::LuaThread *& BSTSingletonSDMBase<BSTSDMTraits<BSVM::Lua::LuaThread, BSTSingletonSDMOpStaticBuffer<BSVM::Lua::LuaThread>>>::QInstancePtr();
#endif
template unsigned __int64 BSStringT<char, 2048, ::FixedLengthMemoryManagementPol>::QLength() const;
template unsigned __int64 BSStringT<char, 2048, ::FixedLengthMemoryManagementPol>::QMaxLength() const;
template char const * BSStringT<char, 2048, ::FixedLengthMemoryManagementPol>::QString() const;
template bool BSStringT<char, 2048, ::FixedLengthMemoryManagementPol>::Set(char const *, unsigned __int64);
template void BSStringT<char, 2048, ::FixedLengthMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, 2048, ::FixedLengthMemoryManagementPol>::SetMaxLength(unsigned __int64);
template BSTArrayConstIterator<char const *> BSTArray<char const *, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BSFixedString> BSTArray<BSFixedString, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<char const *> BSTArray<char const *, BSScrapArrayAllocator>::end() const;
template BSTArrayConstIterator<BSFixedString> BSTArray<BSFixedString, BSScrapArrayAllocator>::end() const;
#endif
