// The inline functions and templates of headers that the original's compiler wrote out for BSGFxObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <memory>
#include "bscore/bstarray.h"
#include "bsmenu/components/bsgfxfunctionhandler.h"

template BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>::BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>();
