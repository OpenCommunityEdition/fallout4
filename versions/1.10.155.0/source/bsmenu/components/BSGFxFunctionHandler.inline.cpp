// The inline functions and templates of headers that the original's compiler wrote out for BSGFxFunctionHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmenu/components/bsgfxfunctionhandler.h"
#include "scaleform/kernel/sf_refcount.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

template Scaleform::Ptr<BSGFxFunctionHandler>::Ptr(BSGFxFunctionHandler &);
template Scaleform::Ptr<BSGFxFunctionHandler>::~Ptr();
template BSGFxFunctionHandler * Scaleform::Ptr<BSGFxFunctionHandler>::GetPtr() const;

#ifdef BETAVERSION
template BSGFxFunctionBase & mustDerefHelper::mustDerefT<BSGFxFunctionBase>(BSGFxFunctionBase *, char const *);
template BSGFxFunctionHandler & mustDerefHelper::mustDerefT<BSGFxFunctionHandler>(BSGFxFunctionHandler *, char const *);
#endif
