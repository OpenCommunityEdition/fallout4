// The inline functions and templates of headers that the original's compiler wrote out for BSGFxFunctionHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmenu/components/bsgfxfunctionhandler.h"
#include "scaleform/kernel/sf_refcount.h"

template Scaleform::Ptr<BSGFxFunctionHandler>::Ptr(BSGFxFunctionHandler &);
template Scaleform::Ptr<BSGFxFunctionHandler>::~Ptr<BSGFxFunctionHandler>();
template BSGFxFunctionHandler * Scaleform::Ptr<BSGFxFunctionHandler>::GetPtr() const;
