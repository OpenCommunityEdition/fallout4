// The inline functions and templates of headers that the original's compiler wrote out for GFx_Log.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) LogState; } }

#include "scaleform/gfx/gfx_log.h"
#include "scaleform/kernel/sf_log.h"
#include "scaleform/kernel/sf_msgformat.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_matrix2x4.h"

template unsigned __int64 Scaleform::Format<int, int, int, int>(Scaleform::MsgFormat::Sink const &, char const *, int const &, int const &, int const &, int const &);
template unsigned __int64 Scaleform::Format<float, float, float, float, float, float>(Scaleform::MsgFormat::Sink const &, char const *, float const &, float const &, float const &, float const &, float const &, float const &);
template unsigned __int64 Scaleform::Format<float, float, float, float, float, float, float, float>(Scaleform::MsgFormat::Sink const &, char const *, float const &, float const &, float const &, float const &, float const &, float const &, float const &, float const &);
template void Scaleform::MsgFormat::FormatD1<float>(float const &);
template Scaleform::GFx::LogBase<Scaleform::GFx::LogState>::LogBase();
template Scaleform::Ptr<Scaleform::Log>::Ptr(Scaleform::Log *);
template Scaleform::Ptr<Scaleform::GFx::LogState>::Ptr(Scaleform::GFx::LogState &);
template Scaleform::GFx::LogBase<Scaleform::GFx::LogState>::~LogBase();
template bool Scaleform::GFx::LogBase<Scaleform::GFx::LogState>::IsVerboseActionErrors() const;
template float const & Scaleform::Render::Matrix2x4<float>::Shx() const;
template float const & Scaleform::Render::Matrix2x4<float>::Shy() const;
template float const & Scaleform::Render::Matrix2x4<float>::Sx() const;
template float const & Scaleform::Render::Matrix2x4<float>::Sy() const;
