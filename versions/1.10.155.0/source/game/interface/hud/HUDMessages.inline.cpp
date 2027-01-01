// The inline functions and templates of headers that the original's compiler wrote out for HUDMessages.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <memory>
#include "bscore/bstarray.h"
#include "bscore/bstoptional.h"
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxfunctionhandler.h"
#include "bssystem/bsfixedstring.h"

template BSTOptional<BSFixedString>::BSTOptional(BSTOptional<BSFixedString> const &);
template BSTOptional<BSFixedString>::BSTOptional<BSFixedString>();
template BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>::~BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>();
template BSTOptional<BSFixedString>::~BSTOptional<BSFixedString>();
template std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>::~unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>();
template BSTOptional<BSFixedString> & BSTOptional<BSFixedString>::operator=(BSTOptional<BSFixedString> const &);
template void std::default_delete<BSGFxFunctionBase>::operator()(BSGFxFunctionBase *) const;
template void BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTOptional<BSFixedString>::ClearValue();
template void BSTOptional<BSFixedString>::Create(BSFixedString const &);
template void BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTOptional<BSFixedString>::DestructValue();
template void BSTOptional<BSFixedString>::OnCreated();
template void BSTOptional<BSFixedString>::OnDestructed();
template void * BSTOptional<BSFixedString>::QBuffer();
template void const * BSTOptional<BSFixedString>::QBuffer() const;
template BSTOptional<BSFixedString> const & BSTValueEvent<BSFixedString>::QEventValue() const;
template bool BSTOptional<BSFixedString>::QHasValue() const;
template BSFixedString & BSTOptional<BSFixedString>::QValue();
template BSFixedString const & BSTOptional<BSFixedString>::QValue() const;
template void BSTOptional<BSFixedString>::SetValue(BSFixedString const &);
template void std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>::_Delete();
template std::default_delete<BSGFxFunctionBase> & std::_Unique_ptr_base<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>, 1>::get_deleter();
