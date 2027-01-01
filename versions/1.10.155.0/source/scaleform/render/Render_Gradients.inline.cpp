// The inline functions and templates of headers that the original's compiler wrote out for Render_Gradients.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) GradientRecord; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) GradientData; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) GradientImage; } }

#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_gradients.h"
#include "scaleform/render/render_matrix2x4.h"

template unsigned short const Scaleform::Alg::Min<unsigned short>(unsigned short, unsigned short);
template Scaleform::Ptr<Scaleform::Render::GradientData>::Ptr(Scaleform::Render::GradientData *);
template Scaleform::RefCountBase<Scaleform::Render::GradientData, 257>::RefCountBase();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 257>::RefCountBaseStatImpl();
template Scaleform::RefCountBase<Scaleform::Render::GradientData, 257>::~RefCountBase();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 257>::~RefCountBaseStatImpl();
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 257>::operator delete(void *);
template Scaleform::Render::Matrix2x4<float> & Scaleform::Render::Matrix2x4<float>::SetParlToRect(float const *, float, float, float, float);
