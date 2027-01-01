// The inline functions and templates of headers that the original's compiler wrote out for ButtonHintBar.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ButtonHintBar;

#include <memory>
#include "bscore/bstarray.h"
#include "bsmenu/components/bsgfxfunctionhandler.h"
#include "game/interface/components/buttonhintbar.h"

template unsigned int BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>::Add<BSTFunction<ButtonHintBar> *>(BSTFunction<ButtonHintBar> *);
template void BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>::ConstructItems<BSTFunction<ButtonHintBar> *>(unsigned int, unsigned int, BSTFunction<ButtonHintBar> *);
template std::_Unique_ptr_base<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>, 1>::_Unique_ptr_base(BSGFxFunctionBase *);
template std::default_delete<BSGFxFunctionBase>::default_delete<BSGFxFunctionBase>();
template std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>::unique_ptr(BSGFxFunctionBase *);
template unsigned int BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>::AddUninitialized();
