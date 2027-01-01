// The inline functions and templates of headers that the original's compiler wrote out for D3D1x_HAL.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { class __declspec(dllexport) RefCountImplCore; }
namespace Scaleform { namespace Render { class __declspec(dllexport) Fence; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RenderBuffer; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ProfileModifier; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RenderSync; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Color; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ProfileViews; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Filter; } }
namespace Scaleform { namespace Render { namespace MatrixPoolImpl { class __declspec(dllexport) DataHeader; } } }
namespace Scaleform { namespace Render { namespace MatrixPoolImpl { class __declspec(dllexport) HMatrix; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) BlurFilterImpl; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RenderQueueProcessor; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RenderTarget; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) DepthStencilBuffer; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Texture; } }
#ifdef BETAVERSION
namespace Scaleform { namespace Render { class __declspec(dllexport) RenderEvent; } }
#endif

#include <d3d11.h>
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_listalloc.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/d3d1x/d3d1x_shader.h"
#include "scaleform/render/d3d1x/d3d1x_shaderdescs.h"
#include "scaleform/render/d3d1x/d3d1x_sync.h"
#include "scaleform/render/d3d1x/d3d1x_texture.h"
#include "scaleform/render/render_buffer.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_filters.h"
#include "scaleform/render/render_hal.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_matrix3x4.h"
#include "scaleform/render/render_matrix4x4.h"
#include "scaleform/render/render_matrixpool.h"
#include "scaleform/render/render_meshcache.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_profiler.h"
#include "scaleform/render/render_queue.h"
#include "scaleform/render/render_shader.h"
#include "scaleform/render/render_shaderhal.h"
#include "scaleform/render/render_states.h"
#include "scaleform/render/render_sync.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/render_vertex.h"
#ifdef BETAVERSION
#include "scaleform/render/render_events.h"
#endif

template Scaleform::Render::D3D1x::Uniform::UniformType const Scaleform::Alg::Max<Scaleform::Render::D3D1x::Uniform::UniformType>(Scaleform::Render::D3D1x::Uniform::UniformType, Scaleform::Render::D3D1x::Uniform::UniformType);
template void Scaleform::Alg::Swap<Scaleform::Ptr<Scaleform::Render::RenderTarget>>(Scaleform::Ptr<Scaleform::Render::RenderTarget> &, Scaleform::Ptr<Scaleform::Render::RenderTarget> &);
template Scaleform::List<Scaleform::Render::FenceFrame, Scaleform::Render::FenceFrame>::List<Scaleform::Render::FenceFrame, Scaleform::Render::FenceFrame>();
template Scaleform::List<Scaleform::Render::FenceWrapper, Scaleform::Render::FenceWrapper>::List<Scaleform::Render::FenceWrapper, Scaleform::Render::FenceWrapper>();
template Scaleform::ListAllocBase<Scaleform::Render::Fence, 127, Scaleform::AllocatorLH<Scaleform::Render::Fence, 2>>::ListAllocBase<Scaleform::Render::Fence, 127, Scaleform::AllocatorLH<Scaleform::Render::Fence, 2>>();
template Scaleform::ListAllocBase<Scaleform::Render::FenceFrame, 127, Scaleform::AllocatorLH<Scaleform::Render::FenceFrame, 2>>::ListAllocBase<Scaleform::Render::FenceFrame, 127, Scaleform::AllocatorLH<Scaleform::Render::FenceFrame, 2>>();
template Scaleform::ListAllocBase<Scaleform::Render::FenceImpl, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::FenceImpl, 2>>::ListAllocBase<Scaleform::Render::FenceImpl, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::FenceImpl, 2>>();
template Scaleform::Render::Matrix2x4<float>::Matrix2x4(Scaleform::Render::Matrix2x4<float> const &, Scaleform::Render::Matrix2x4<float> const &, Scaleform::Render::Matrix2x4<float> const &);
template Scaleform::Render::Matrix2x4<float>::Matrix2x4(Scaleform::Render::Matrix2x4<float> const &, Scaleform::Render::Matrix2x4<float> const &);
template Scaleform::Render::Matrix2x4<float>::Matrix2x4(float, float, float, float, float, float);
template Scaleform::Ptr<ID3D11DepthStencilView>::Ptr(ID3D11DepthStencilView *);
template Scaleform::Ptr<ID3D11DepthStencilView>::Ptr<ID3D11DepthStencilView>();
template Scaleform::Ptr<ID3D11Device>::Ptr<ID3D11Device>();
template Scaleform::Ptr<ID3D11DeviceContext>::Ptr<ID3D11DeviceContext>();
template Scaleform::Ptr<ID3D11Query>::Ptr<ID3D11Query>();
template Scaleform::Ptr<ID3D11RenderTargetView>::Ptr(ID3D11RenderTargetView *);
template Scaleform::Ptr<ID3D11RenderTargetView>::Ptr<ID3D11RenderTargetView>();
template Scaleform::Ptr<ID3D11Texture2D>::Ptr<ID3D11Texture2D>();
template Scaleform::Ptr<Scaleform::Render::BlendPrimitive>::Ptr(Scaleform::Ptr<Scaleform::Render::BlendPrimitive> const &);
template Scaleform::Ptr<Scaleform::Render::BlendPrimitive>::Ptr(Scaleform::Render::BlendPrimitive *);
template Scaleform::Ptr<Scaleform::Render::BlendPrimitive>::Ptr<Scaleform::Render::BlendPrimitive>();
template Scaleform::Ptr<Scaleform::Render::D3D1x::FenceWrapper>::Ptr(Scaleform::Render::D3D1x::FenceWrapper *);
template Scaleform::Ptr<Scaleform::Render::RenderTarget>::Ptr(Scaleform::Render::RenderTarget &);
template Scaleform::Ptr<Scaleform::Render::RenderTarget>::Ptr(Scaleform::Ptr<Scaleform::Render::RenderTarget> const &);
template Scaleform::Ptr<Scaleform::Render::RenderTarget>::Ptr(Scaleform::Render::RenderTarget *);
template Scaleform::Ptr<Scaleform::Render::RenderTarget>::Ptr<Scaleform::Render::RenderTarget>();
template Scaleform::Ptr<Scaleform::Render::StereoImplBase>::Ptr(Scaleform::Ptr<Scaleform::Render::StereoImplBase> const &);
template Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager>::Ptr<Scaleform::Render::D3D1x::TextureManager>();
template Scaleform::Render::Rect<int>::Rect(Scaleform::Render::Rect<int> const &);
template Scaleform::Render::Rect<int>::Rect(int, int);
template Scaleform::Render::Rect<float>::Rect(Scaleform::Render::Size<float> const &);
template Scaleform::Render::Rect<float>::Rect(float, float);
template Scaleform::RefCountBase<Scaleform::Render::FenceWrapper, 65>::RefCountBase<Scaleform::Render::FenceWrapper, 65>();
template Scaleform::RefCountBase<Scaleform::Render::MatrixState, 65>::RefCountBase(Scaleform::RefCountBase<Scaleform::Render::MatrixState, 65> const &);
template Scaleform::RefCountBase<Scaleform::Render::RenderSync, 2>::RefCountBase<Scaleform::Render::RenderSync, 2>();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 65>::RefCountBaseStatImpl(Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 65> const &);
template Scaleform::Render::ShaderInterfaceBase<Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderPair>::ShaderInterfaceBase<Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderPair>();
template Scaleform::Render::Size<int>::Size(Scaleform::Render::Size<int> const &);
template Scaleform::Render::Size<int>::Size(int, int);
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::UserDataState::Data const *, Scaleform::AllocatorLH<Scaleform::Render::UserDataState::Data const *, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::~ArrayBase<Scaleform::ArrayData<Scaleform::Render::UserDataState::Data const *, Scaleform::AllocatorLH<Scaleform::Render::UserDataState::Data const *, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::~ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::FilterStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::~ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::FilterStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::MaskStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::MaskStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::~ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::MaskStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::MaskStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::~ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix3x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::~ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix3x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix4x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::~ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix4x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>();
template Scaleform::ArrayData<Scaleform::Render::UserDataState::Data const *, Scaleform::AllocatorLH<Scaleform::Render::UserDataState::Data const *, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayData<Scaleform::Render::UserDataState::Data const *, Scaleform::AllocatorLH<Scaleform::Render::UserDataState::Data const *, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>();
template Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayData<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>();
template Scaleform::ArrayData<Scaleform::Render::HAL::FilterStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayData<Scaleform::Render::HAL::FilterStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>();
template Scaleform::ArrayData<Scaleform::Render::HAL::MaskStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::MaskStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayData<Scaleform::Render::HAL::MaskStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::MaskStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>();
template Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayData<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>();
template Scaleform::ArrayData<Scaleform::Render::Matrix3x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayData<Scaleform::Render::Matrix3x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>();
template Scaleform::ArrayData<Scaleform::Render::Matrix4x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayData<Scaleform::Render::Matrix4x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>();
template Scaleform::ArrayDataBase<Scaleform::Render::UserDataState::Data const *, Scaleform::AllocatorLH<Scaleform::Render::UserDataState::Data const *, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayDataBase<Scaleform::Render::UserDataState::Data const *, Scaleform::AllocatorLH<Scaleform::Render::UserDataState::Data const *, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>();
template Scaleform::ArrayDataBase<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayDataBase<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>();
template Scaleform::ArrayDataBase<Scaleform::Render::HAL::FilterStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayDataBase<Scaleform::Render::HAL::FilterStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>();
template Scaleform::ArrayDataBase<Scaleform::Render::HAL::MaskStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::MaskStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayDataBase<Scaleform::Render::HAL::MaskStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::MaskStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>();
template Scaleform::ArrayDataBase<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayDataBase<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>();
template Scaleform::ArrayDataBase<Scaleform::Render::Matrix3x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayDataBase<Scaleform::Render::Matrix3x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>();
template Scaleform::ArrayDataBase<Scaleform::Render::Matrix4x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayDataBase<Scaleform::Render::Matrix4x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>();
template Scaleform::ArrayLH<Scaleform::Render::UserDataState::Data const *, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayLH<Scaleform::Render::UserDataState::Data const *, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>();
template Scaleform::ArrayLH<Scaleform::Render::HAL::BlendStackEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayLH<Scaleform::Render::HAL::BlendStackEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>();
template Scaleform::ArrayLH<Scaleform::Render::HAL::FilterStackEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayLH<Scaleform::Render::HAL::FilterStackEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>();
template Scaleform::ArrayLH<Scaleform::Render::HAL::MaskStackEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayLH<Scaleform::Render::HAL::MaskStackEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>();
template Scaleform::ArrayLH<Scaleform::Render::HAL::RenderTargetEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayLH<Scaleform::Render::HAL::RenderTargetEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>();
template Scaleform::ArrayLH<Scaleform::Render::Matrix3x4<float>, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayLH<Scaleform::Render::Matrix3x4<float>, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>();
template Scaleform::ArrayLH<Scaleform::Render::Matrix4x4<float>, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayLH<Scaleform::Render::Matrix4x4<float>, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>();
template Scaleform::Hash<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>, Scaleform::AllocatorLH<Scaleform::Render::SourceFormatHash, 2>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF>, Scaleform::HashSet<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::Render::SourceFormatHash, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF>>>::~Hash<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>, Scaleform::AllocatorLH<Scaleform::Render::SourceFormatHash, 2>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF>, Scaleform::HashSet<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::Render::SourceFormatHash, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF>>>();
template Scaleform::HashLH<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>, 2, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF>>::~HashLH<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>, 2, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF>>();
template Scaleform::HashSet<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::Render::SourceFormatHash, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF>>::~HashSet<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::Render::SourceFormatHash, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF>>();
template Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::Render::SourceFormatHash, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF>>::~HashSetBase<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::Render::SourceFormatHash, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF>>();
template Scaleform::ListAllocBase<Scaleform::Render::BeginDisplayData, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::BeginDisplayData, 2>>::~ListAllocBase<Scaleform::Render::BeginDisplayData, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::BeginDisplayData, 2>>();
template Scaleform::ListAllocBase<Scaleform::Render::Fence, 127, Scaleform::AllocatorLH<Scaleform::Render::Fence, 2>>::~ListAllocBase<Scaleform::Render::Fence, 127, Scaleform::AllocatorLH<Scaleform::Render::Fence, 2>>();
template Scaleform::ListAllocBase<Scaleform::Render::FenceFrame, 127, Scaleform::AllocatorLH<Scaleform::Render::FenceFrame, 2>>::~ListAllocBase<Scaleform::Render::FenceFrame, 127, Scaleform::AllocatorLH<Scaleform::Render::FenceFrame, 2>>();
template Scaleform::ListAllocBase<Scaleform::Render::FenceImpl, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::FenceImpl, 2>>::~ListAllocBase<Scaleform::Render::FenceImpl, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::FenceImpl, 2>>();
template Scaleform::ListAllocLH_POD<Scaleform::Render::BeginDisplayData, 127, 2>::~ListAllocLH_POD<Scaleform::Render::BeginDisplayData, 127, 2>();
template Scaleform::Render::MultiKeyCollection<Scaleform::Render::VertexElement, Scaleform::Render::VertexFormat, 32, 8>::~MultiKeyCollection<Scaleform::Render::VertexElement, Scaleform::Render::VertexFormat, 32, 8>();
template Scaleform::Render::PagedItemBuffer<Scaleform::Render::MultiKeyCollection<Scaleform::Render::VertexElement, Scaleform::Render::VertexFormat, 32, 8>::ValueItem, 8>::~PagedItemBuffer<Scaleform::Render::MultiKeyCollection<Scaleform::Render::VertexElement, Scaleform::Render::VertexFormat, 32, 8>::ValueItem, 8>();
template Scaleform::Render::PagedItemBuffer<Scaleform::Render::VertexElement, 32>::~PagedItemBuffer<Scaleform::Render::VertexElement, 32>();
template Scaleform::Ptr<ID3D11DepthStencilView>::~Ptr<ID3D11DepthStencilView>();
template Scaleform::Ptr<ID3D11PixelShader>::~Ptr<ID3D11PixelShader>();
template Scaleform::Ptr<ID3D11Query>::~Ptr<ID3D11Query>();
template Scaleform::Ptr<ID3D11RenderTargetView>::~Ptr<ID3D11RenderTargetView>();
template Scaleform::Ptr<ID3D11Texture2D>::~Ptr<ID3D11Texture2D>();
template Scaleform::Ptr<ID3D11VertexShader>::~Ptr<ID3D11VertexShader>();
template Scaleform::Ptr<Scaleform::Render::BlendPrimitive>::~Ptr<Scaleform::Render::BlendPrimitive>();
template Scaleform::Ptr<Scaleform::Render::D3D1x::FenceWrapper>::~Ptr<Scaleform::Render::D3D1x::FenceWrapper>();
template Scaleform::Ptr<Scaleform::Render::FilterPrimitive>::~Ptr<Scaleform::Render::FilterPrimitive>();
template Scaleform::Ptr<Scaleform::Render::MaskPrimitive>::~Ptr<Scaleform::Render::MaskPrimitive>();
template Scaleform::Ptr<Scaleform::Render::MatrixState>::~Ptr<Scaleform::Render::MatrixState>();
template Scaleform::Ptr<Scaleform::Render::RenderTarget>::~Ptr<Scaleform::Render::RenderTarget>();
template Scaleform::Ptr<Scaleform::Render::StereoImplBase>::~Ptr<Scaleform::Render::StereoImplBase>();
template Scaleform::Ptr<Scaleform::Render::SystemVertexFormat>::~Ptr<Scaleform::Render::SystemVertexFormat>();
template Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager>::~Ptr<Scaleform::Render::D3D1x::TextureManager>();
template Scaleform::RefCountBase<Scaleform::Render::FenceWrapper, 65>::~RefCountBase<Scaleform::Render::FenceWrapper, 65>();
template Scaleform::RefCountBase<Scaleform::Render::HAL, 65>::~RefCountBase<Scaleform::Render::HAL, 65>();
template Scaleform::RefCountBase<Scaleform::Render::MatrixState, 65>::~RefCountBase<Scaleform::Render::MatrixState, 65>();
template Scaleform::RefCountBase<Scaleform::Render::RenderSync, 2>::~RefCountBase<Scaleform::Render::RenderSync, 2>();
template Scaleform::Render::StaticShaderManager<Scaleform::Render::D3D1x::ShaderDesc, Scaleform::Render::D3D1x::VertexShaderDesc, Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderInterface, Scaleform::Render::D3D1x::Texture>::~StaticShaderManager<Scaleform::Render::D3D1x::ShaderDesc, Scaleform::Render::D3D1x::VertexShaderDesc, Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderInterface, Scaleform::Render::D3D1x::Texture>();
template Scaleform::Render::MultiKeyCollection<Scaleform::Render::VertexElement, Scaleform::Render::VertexFormat, 32, 8>::ValueItem::~ValueItem();
template void Scaleform::NewOverrideBase<65>::operator delete(void *);
template Scaleform::Ptr<ID3D11DepthStencilView> const & Scaleform::Ptr<ID3D11DepthStencilView>::operator=(ID3D11DepthStencilView *);
template Scaleform::Ptr<ID3D11Device> const & Scaleform::Ptr<ID3D11Device>::operator=(ID3D11Device *);
template Scaleform::Ptr<ID3D11DeviceContext> const & Scaleform::Ptr<ID3D11DeviceContext>::operator=(ID3D11DeviceContext *);
template Scaleform::Ptr<ID3D11Query> const & Scaleform::Ptr<ID3D11Query>::operator=(ID3D11Query *);
template Scaleform::Ptr<ID3D11RenderTargetView> const & Scaleform::Ptr<ID3D11RenderTargetView>::operator=(ID3D11RenderTargetView *);
template Scaleform::Ptr<Scaleform::Render::DepthStencilBuffer> const & Scaleform::Ptr<Scaleform::Render::DepthStencilBuffer>::operator=(Scaleform::Render::DepthStencilBuffer &);
template Scaleform::Ptr<Scaleform::Render::Fence> const & Scaleform::Ptr<Scaleform::Render::Fence>::operator=(Scaleform::Render::Fence *);
template Scaleform::Ptr<Scaleform::Render::D3D1x::FenceWrapper> const & Scaleform::Ptr<Scaleform::Render::D3D1x::FenceWrapper>::operator=(Scaleform::Render::D3D1x::FenceWrapper &);
template Scaleform::Ptr<Scaleform::Render::D3D1x::FenceWrapper> const & Scaleform::Ptr<Scaleform::Render::D3D1x::FenceWrapper>::operator=(Scaleform::Render::D3D1x::FenceWrapper *);
template Scaleform::Ptr<Scaleform::Render::RenderBufferManager> const & Scaleform::Ptr<Scaleform::Render::RenderBufferManager>::operator=(Scaleform::Render::RenderBufferManager &);
template Scaleform::Ptr<Scaleform::Render::RenderBufferManager> const & Scaleform::Ptr<Scaleform::Render::RenderBufferManager>::operator=(Scaleform::Ptr<Scaleform::Render::RenderBufferManager> const &);
template Scaleform::Ptr<Scaleform::Render::RenderTarget> const & Scaleform::Ptr<Scaleform::Render::RenderTarget>::operator=(Scaleform::Render::RenderTarget &);
template Scaleform::Ptr<Scaleform::Render::RenderTarget> const & Scaleform::Ptr<Scaleform::Render::RenderTarget>::operator=(Scaleform::Ptr<Scaleform::Render::RenderTarget> const &);
template Scaleform::Ptr<Scaleform::Render::RenderTarget> const & Scaleform::Ptr<Scaleform::Render::RenderTarget>::operator=(Scaleform::Render::RenderTarget *);
template Scaleform::Ptr<Scaleform::Render::StereoImplBase> const & Scaleform::Ptr<Scaleform::Render::StereoImplBase>::operator=(Scaleform::Ptr<Scaleform::Render::StereoImplBase> const &);
template Scaleform::Ptr<Scaleform::Render::StereoImplBase> const & Scaleform::Ptr<Scaleform::Render::StereoImplBase>::operator=(Scaleform::Render::StereoImplBase *);
template Scaleform::Ptr<Scaleform::Render::SystemVertexFormat> const & Scaleform::Ptr<Scaleform::Render::SystemVertexFormat>::operator=(Scaleform::Render::SystemVertexFormat *);
template Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager> const & Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager>::operator=(Scaleform::Render::D3D1x::TextureManager &);
template Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager> const & Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager>::operator=(Scaleform::Render::D3D1x::TextureManager *);
template Scaleform::Render::Rect<int> const & Scaleform::Render::Rect<int>::operator=(Scaleform::Render::Rect<int> const &);
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 65> & Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 65>::operator=(Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 65> const &);
template bool Scaleform::Ptr<Scaleform::Render::RenderTarget>::operator==(Scaleform::Render::RenderTarget *) const;
template bool Scaleform::Ptr<Scaleform::Render::RenderTarget>::operator!=(Scaleform::Ptr<Scaleform::Render::RenderTarget> const &) const;
template Scaleform::Render::HAL::BlendStackEntry & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::operator[](unsigned __int64);
template Scaleform::Render::ComplexMesh::FillRecord const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ComplexMesh::FillRecord, Scaleform::AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template Scaleform::Render::Primitive::MeshEntry & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Primitive::MeshEntry, Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Render::Matrix2x4<float> const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix2x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template Scaleform::Render::MatrixPoolImpl::HMatrix const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::MatrixPoolImpl::HMatrix, Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template Scaleform::Render::MatrixPoolImpl::HMatrix const & Scaleform::Render::StrideArray<Scaleform::Render::MatrixPoolImpl::HMatrix>::operator[](unsigned __int64) const;
template Scaleform::Ptr<ID3D11Device>::operator ID3D11Device *() const;
template Scaleform::Ptr<ID3D11DeviceContext>::operator ID3D11DeviceContext *() const;
template Scaleform::Ptr<ID3D11PixelShader>::operator ID3D11PixelShader *() const;
template Scaleform::Ptr<ID3D11Query>::operator ID3D11Query *() const;
template Scaleform::Ptr<ID3D11VertexShader>::operator ID3D11VertexShader *() const;
template Scaleform::Ptr<Scaleform::Render::PrimitiveFill>::operator Scaleform::Render::PrimitiveFill *() const;
template Scaleform::Ptr<Scaleform::Render::RenderBufferManager>::operator Scaleform::Render::RenderBufferManager *() const;
template Scaleform::Ptr<Scaleform::Render::RenderTarget>::operator Scaleform::Render::RenderTarget *() const;
template Scaleform::Ptr<Scaleform::Render::StereoImplBase>::operator Scaleform::Render::StereoImplBase *() const;
template Scaleform::Ptr<Scaleform::Render::TextureManager>::operator Scaleform::Render::TextureManager *() const;
template ID3D11DepthStencilView * Scaleform::Ptr<ID3D11DepthStencilView>::operator->() const;
template ID3D11RenderTargetView * Scaleform::Ptr<ID3D11RenderTargetView>::operator->() const;
template ID3D11Texture2D * Scaleform::Ptr<ID3D11Texture2D>::operator->() const;
template Scaleform::Render::BlendPrimitive * Scaleform::Ptr<Scaleform::Render::BlendPrimitive>::operator->() const;
template Scaleform::Render::DepthStencilBuffer * Scaleform::Ptr<Scaleform::Render::DepthStencilBuffer>::operator->() const;
template Scaleform::Render::D3D1x::FenceWrapper * Scaleform::Ptr<Scaleform::Render::D3D1x::FenceWrapper>::operator->() const;
template Scaleform::Render::FilterPrimitive * Scaleform::Ptr<Scaleform::Render::FilterPrimitive>::operator->() const;
template Scaleform::Render::MatrixState * Scaleform::Ptr<Scaleform::Render::MatrixState>::operator->() const;
template Scaleform::Render::Mesh * Scaleform::Ptr<Scaleform::Render::Mesh>::operator->() const;
template Scaleform::Render::PrimitiveFill * Scaleform::Ptr<Scaleform::Render::PrimitiveFill>::operator->() const;
template Scaleform::Render::RenderBufferManager * Scaleform::Ptr<Scaleform::Render::RenderBufferManager>::operator->() const;
template Scaleform::Render::RenderTarget * Scaleform::Ptr<Scaleform::Render::RenderTarget>::operator->() const;
template Scaleform::Render::StereoImplBase * Scaleform::Ptr<Scaleform::Render::StereoImplBase>::operator->() const;
template Scaleform::Render::Texture * Scaleform::Ptr<Scaleform::Render::Texture>::operator->() const;
template Scaleform::Render::D3D1x::TextureManager * Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager>::operator->() const;
template Scaleform::Render::Size<float> const Scaleform::Render::Size<float>::operator/(Scaleform::Render::Size<float> const &) const;
template Scaleform::Render::Matrix2x4<float> & Scaleform::Render::Matrix2x4<float>::AppendScaling(Scaleform::Render::Size<float>);
template Scaleform::Render::HAL::BlendStackEntry & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::At(unsigned __int64);
template Scaleform::Render::HAL::BlendStackEntry & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::Back();
template void Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF>::Clear();
template void Scaleform::Ptr<Scaleform::Render::RenderBufferManager>::Clear();
template void Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager>::Clear();
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::BlendStackEntry>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::BlendStackEntry>::Construct(void *, Scaleform::Render::HAL::BlendStackEntry const &);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::RenderTargetEntry>::Construct(void *, Scaleform::Render::HAL::RenderTargetEntry const &);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::BlendStackEntry>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::BlendStackEntry>::Destruct(Scaleform::Render::HAL::BlendStackEntry *);
template void Scaleform::ConstructorMov<Scaleform::Render::UserDataState::Data const *>::DestructArray(Scaleform::Render::UserDataState::Data const **, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::BlendStackEntry>::DestructArray(Scaleform::Render::HAL::BlendStackEntry *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::FilterStackEntry>::DestructArray(Scaleform::Render::HAL::FilterStackEntry *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::MaskStackEntry>::DestructArray(Scaleform::Render::HAL::MaskStackEntry *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Matrix3x4<float>>::DestructArray(Scaleform::Render::Matrix3x4<float> *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Matrix4x4<float>>::DestructArray(Scaleform::Render::Matrix4x4<float> *, unsigned __int64);
template void Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::DrawableCopyChannel(Scaleform::Render::Texture **, Scaleform::Render::Matrix2x4<float> const *, Scaleform::Render::Matrix4x4<float> const *);
template Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF> & Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::Render::SourceFormatHash, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF>>::E(unsigned __int64);
template void Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF>::Free();
template unsigned __int64 Scaleform::ArrayConstPolicy<0, 8, 1>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::GetCapacity() const;
template Scaleform::Render::FenceWrapper * Scaleform::List<Scaleform::Render::FenceWrapper, Scaleform::Render::FenceWrapper>::GetFirst();
template Scaleform::Render::HALNotify * Scaleform::List<Scaleform::Render::HALNotify, Scaleform::Render::HALNotify>::GetFirst();
template Scaleform::Render::PrimitiveBatch * Scaleform::List<Scaleform::Render::PrimitiveBatch, Scaleform::Render::PrimitiveBatch>::GetFirst();
template unsigned __int64 Scaleform::ArrayConstPolicy<0, 8, 1>::GetGranularity() const;
template unsigned __int64 Scaleform::ArrayConstPolicy<0, 8, 1>::GetMinCapacity() const;
template ID3D11Buffer * Scaleform::Ptr<ID3D11Buffer>::GetPtr() const;
template Scaleform::Render::BlendPrimitive * Scaleform::Ptr<Scaleform::Render::BlendPrimitive>::GetPtr() const;
template Scaleform::Render::D3D1x::FenceWrapper * Scaleform::Ptr<Scaleform::Render::D3D1x::FenceWrapper>::GetPtr() const;
template Scaleform::Render::FilterPrimitive * Scaleform::Ptr<Scaleform::Render::FilterPrimitive>::GetPtr() const;
template Scaleform::Render::D3D1x::TextureManager * Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager>::GetPtr() const;
template ID3D11DepthStencilView *& Scaleform::Ptr<ID3D11DepthStencilView>::GetRawRef();
template ID3D11Query *& Scaleform::Ptr<ID3D11Query>::GetRawRef();
template ID3D11RenderTargetView *& Scaleform::Ptr<ID3D11RenderTargetView>::GetRawRef();
template ID3D11Texture2D *& Scaleform::Ptr<ID3D11Texture2D>::GetRawRef();
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ComplexMesh::FillRecord, Scaleform::AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Primitive::MeshEntry, Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::GetSize() const;
template unsigned __int64 Scaleform::Render::StrideArray<Scaleform::Render::MatrixPoolImpl::HMatrix>::GetSize() const;
template int Scaleform::Render::Rect<int>::Height() const;
template bool Scaleform::Render::ShaderInterfaceBase<Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderPair>::IsBuiltinUniform(unsigned int);
template bool Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF>::IsEmpty() const;
template bool Scaleform::List<Scaleform::Render::FenceFrame, Scaleform::Render::FenceFrame>::IsEmpty() const;
template bool Scaleform::List<Scaleform::Render::FenceWrapper, Scaleform::Render::FenceWrapper>::IsEmpty() const;
template bool Scaleform::ConstructorMov<Scaleform::Render::HAL::BlendStackEntry>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::Render::HAL::RenderTargetEntry>::IsMovable();
template bool Scaleform::List<Scaleform::Render::HALNotify, Scaleform::Render::HALNotify>::IsNull(Scaleform::Render::HALNotify const *) const;
template bool Scaleform::ArrayConstPolicy<0, 8, 1>::NeverShrinking() const;
template Scaleform::Render::Rect<int> & Scaleform::Render::Rect<int>::Offset(int, int);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::PopBack(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::PushBack(Scaleform::Render::HAL::BlendStackEntry const &);
template void Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::PushBack(Scaleform::Render::HAL::BlendStackEntry const &);
template void Scaleform::List<Scaleform::Render::FenceWrapper, Scaleform::Render::FenceWrapper>::PushBack(Scaleform::Render::FenceWrapper *);
template void Scaleform::List<Scaleform::Render::MeshCacheItem, Scaleform::Render::MeshCacheItem>::PushFront(Scaleform::Render::MeshCacheItem *);
template void Scaleform::ListNode<Scaleform::Render::FenceWrapper>::RemoveNode();
template void Scaleform::ListNode<Scaleform::Render::MeshCacheItem>::RemoveNode();
template void Scaleform::ArrayDataBase<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayConstPolicy<0, 8, 1>::SetCapacity(unsigned __int64);
template void Scaleform::Render::Matrix2x4<float>::SetMatrix(float, float, float, float, float, float);
template void Scaleform::Render::Rect<int>::SetRect(Scaleform::Render::Rect<int> const &);
template void Scaleform::Render::Rect<int>::SetRect(int, int);
template void Scaleform::Render::Rect<int>::SetRect(int, int, int, int);
template void Scaleform::Render::Rect<float>::SetRect(Scaleform::Render::Size<float> const &);
template void Scaleform::Render::Size<int>::SetSize(int, int);
template int Scaleform::Render::Rect<int>::Width() const;
template void Scaleform::ListAllocBase<Scaleform::Render::BeginDisplayData, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::BeginDisplayData, 2>>::freeMem();
template void Scaleform::ListAllocBase<Scaleform::Render::Fence, 127, Scaleform::AllocatorLH<Scaleform::Render::Fence, 2>>::freeMem();
template void Scaleform::ListAllocBase<Scaleform::Render::FenceFrame, 127, Scaleform::AllocatorLH<Scaleform::Render::FenceFrame, 2>>::freeMem();
template void Scaleform::ListAllocBase<Scaleform::Render::FenceImpl, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::FenceImpl, 2>>::freeMem();
template void Scaleform::Render::PagedItemBuffer<Scaleform::Render::MultiKeyCollection<Scaleform::Render::VertexElement, Scaleform::Render::VertexFormat, 32, 8>::ValueItem, 8>::freePages(bool);
template void Scaleform::Render::PagedItemBuffer<Scaleform::Render::VertexElement, 32>::freePages(bool);
template void Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::setBatchUnitSquareVertexStreamPerDraw();
template void Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::setInstancedStreamSource(unsigned __int64, unsigned __int64);
template void Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::setLinearStreamSource(Scaleform::Render::PrimitiveBatch::BatchType);

#ifdef BETAVERSION
template int mbstowcs_s<256>(unsigned __int64 *, wchar_t (&)[256], char const *, unsigned __int64);
#endif
