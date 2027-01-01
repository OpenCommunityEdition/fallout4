// The inline functions and templates of headers that the original's compiler wrote out for BGSMod_Filter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BGSMod { namespace Filter { class __declspec(dllexport) Value; } }
namespace BGSMod { namespace Filter { class __declspec(dllexport) Source; } }

#include "bscore/bsstring.h"
#include "bscore/bststaticprimitivearray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/formcomponents/bgsmod_filter.h"

template BSTStaticPrimitiveArray<char>::BSTStaticPrimitiveArray(unsigned int);
template void BSTStaticPrimitiveArray<char>::Copy(char const *);
template BSTStaticPrimitiveArray<char> * BSTStaticPrimitiveArray<char>::Create(unsigned int, char const *);
template char * BSTStaticPrimitiveArray<char>::QBuffer();
template char const * BSTStaticPrimitiveArray<char>::QBuffer() const;
template unsigned int BSTStaticPrimitiveArray<char>::QSize() const;
template char const * BSStringT<char, -1, ::DynamicMemoryManagementPol>::QString() const;
