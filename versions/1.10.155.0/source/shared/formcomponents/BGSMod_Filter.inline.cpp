// The inline functions and templates of headers that the original's compiler wrote out for BGSMod_Filter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BGSMod { namespace Filter { class __declspec(dllexport) Value; } }
namespace BGSMod { namespace Filter { class __declspec(dllexport) Source; } }

#include "bscore/bsstring.h"
#include "bscore/bststaticprimitivearray.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/formcomponents/bgsmod_filter.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTStaticPrimitiveArray<char>::BSTStaticPrimitiveArray(unsigned int);
template struct Emit<int (*)(char *, unsigned __int64, const char *), &BSstrcpy>;
template void BSTStaticPrimitiveArray<char>::Copy(char const *);
template BSTStaticPrimitiveArray<char> * BSTStaticPrimitiveArray<char>::Create(unsigned int, char const *);
template char * BSTStaticPrimitiveArray<char>::QBuffer();
template char const * BSTStaticPrimitiveArray<char>::QBuffer() const;
template unsigned int BSTStaticPrimitiveArray<char>::QSize() const;
template char const * BSStringT<char, -1, ::DynamicMemoryManagementPol>::QString() const;
