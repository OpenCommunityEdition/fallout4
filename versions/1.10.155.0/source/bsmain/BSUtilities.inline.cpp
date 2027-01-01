// The inline functions and templates of headers that the original's compiler wrote out for BSUtilities.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSGraphics { class __declspec(dllexport) Renderer; }

#include <xmmintrin.h>
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsmain/bsnodevisitation.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<void (*)(const __m128 &, const __m128 &, const __m128 &, NiMatrix3 &), &NiMatrixStoreTranspose>;
