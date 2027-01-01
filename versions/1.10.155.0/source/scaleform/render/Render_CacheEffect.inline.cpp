// The inline functions and templates of headers that the original's compiler wrote out for Render_CacheEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) CacheEffect; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) SortKey; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) BundleEntry; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) BlendModeEffect; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) FilterEffect; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MaskEffect; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ProjectionMatrix3DEffect; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) UserDataEffect; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ViewMatrix3DEffect; } }
namespace Scaleform { namespace Render { namespace MatrixPoolImpl { class __declspec(dllexport) HMatrix; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) BundleEntryRange; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) StateBag; } }

#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/render/render_bundle.h"
#include "scaleform/render/render_cacheeffect.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_matrixpool.h"
#include "scaleform/render/render_statebag.h"

template bool Scaleform::Alg::ToleranceEqual<float>(float, float, float);
template Scaleform::Render::Matrix2x4<float>::Matrix2x4(float const *);
