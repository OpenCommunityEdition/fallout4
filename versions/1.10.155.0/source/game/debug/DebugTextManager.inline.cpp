// The inline functions and templates of headers that the original's compiler wrote out for DebugTextManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "scaleform/render/render_matrix2x4.h"
#endif

#ifdef BETAVERSION
template float Scaleform::Render::Matrix2x4<float>::GetXScale() const;
template float Scaleform::Render::Matrix2x4<float>::GetYScale() const;
template float Scaleform::Render::Matrix2x4<float>::_sqrt(float);
#endif
