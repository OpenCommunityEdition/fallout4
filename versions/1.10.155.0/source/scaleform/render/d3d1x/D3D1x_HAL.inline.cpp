// The inline functions and templates of headers that the original's compiler wrote out for D3D1x_HAL.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { struct __declspec(dllexport) BlurFilterParams; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) ImageFillMode; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RenderBuffer; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ScopedRenderEvent; } }
namespace Scaleform { namespace Render { namespace D3D1x { class __declspec(dllexport) ShaderInterface; } } }
namespace Scaleform { namespace Render { namespace D3D1x { struct __declspec(dllexport) ShaderPair; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) DepthStencilBuffer; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) FenceWrapperList; } }
namespace Scaleform { namespace Render { namespace D3D1x { struct __declspec(dllexport) FragShader; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ProfileModifier; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ProfileViews; } }
namespace Scaleform { namespace Render { namespace D3D1x { struct __declspec(dllexport) VertexShader; } } }
namespace Scaleform { class __declspec(dllexport) RefCountImplCore; }
namespace Scaleform { namespace Render { class __declspec(dllexport) ColorMatrixFilter; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Fence; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RenderSync; } }
namespace Scaleform { namespace Render { namespace D3D1x { class __declspec(dllexport) RenderSync; } } }
namespace Scaleform { namespace Render { namespace MatrixPoolImpl { class __declspec(dllexport) DataHeader; } } }
namespace Scaleform { namespace Render { namespace MatrixPoolImpl { struct __declspec(dllexport) EntryHandle; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Color; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) CacheablePrimitive; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) BlendPrimitive; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ComplexMesh; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) PrimitiveBatch; } }
namespace Scaleform { namespace Render { namespace MatrixPoolImpl { class __declspec(dllexport) HMatrix; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) HAL; } }
namespace Scaleform { namespace Render { namespace D3D1x { class __declspec(dllexport) ShaderManager; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Primitive; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) PrimitiveFill; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Filter; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) FilterPrimitive; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) BlurFilterImpl; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RenderQueueProcessor; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RenderTarget; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) PrimitiveFillData; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Texture; } }
namespace Scaleform { namespace Render { namespace D3D1x { class __declspec(dllexport) RenderEvent; } } }
namespace Scaleform { namespace Render { namespace D3D1x { class __declspec(dllexport) FenceWrapper; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshCacheItem; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshCacheListSet; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Cxform; } }
namespace Scaleform { namespace Render { namespace D3D1x { class __declspec(dllexport) FenceWrapperList; } } }
#ifndef SF_BUILD_SHIPPING
namespace Scaleform { namespace Render { class __declspec(dllexport) RenderEvent; } }
#endif

#include <d3d11.h>
#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_listalloc.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/d3d1x/d3d1x_events.h"
#include "scaleform/render/d3d1x/d3d1x_meshcache.h"
#include "scaleform/render/d3d1x/d3d1x_shader.h"
#include "scaleform/render/d3d1x/d3d1x_shaderdescs.h"
#include "scaleform/render/d3d1x/d3d1x_sync.h"
#include "scaleform/render/d3d1x/d3d1x_texture.h"
#include "scaleform/render/render_buffer.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_cxform.h"
#include "scaleform/render/render_events.h"
#include "scaleform/render/render_filterparams.h"
#include "scaleform/render/render_filters.h"
#include "scaleform/render/render_filtersle.h"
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
#include "scaleform/render/render_threadcommandqueue.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/render_vertex.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template Scaleform::Ptr<Scaleform::Render::RenderTarget>::Ptr(Scaleform::Ptr<Scaleform::Render::RenderTarget> &);
template struct EmitConversion<Scaleform::Render::Size<unsigned long>, Scaleform::Render::Size<int>>;
template struct EmitConversion<Scaleform::Render::Rect<int>, Scaleform::Render::Rect<float>>;
template struct EmitConversion<Scaleform::Render::Size<unsigned long>, Scaleform::Render::Size<float>>;
template Scaleform::Render::D3D1x::Uniform::UniformType const Scaleform::Alg::Max<Scaleform::Render::D3D1x::Uniform::UniformType>(Scaleform::Render::D3D1x::Uniform::UniformType, Scaleform::Render::D3D1x::Uniform::UniformType);
template void Scaleform::Alg::Swap<Scaleform::Ptr<Scaleform::Render::RenderTarget>>(Scaleform::Ptr<Scaleform::Render::RenderTarget> &, Scaleform::Ptr<Scaleform::Render::RenderTarget> &);
template Scaleform::List<Scaleform::Render::FenceFrame, Scaleform::Render::FenceFrame>::List();
template Scaleform::List<Scaleform::Render::FenceWrapper, Scaleform::Render::FenceWrapper>::List();
template Scaleform::ListAllocBase<Scaleform::Render::Fence, 127, Scaleform::AllocatorLH<Scaleform::Render::Fence, 2>>::ListAllocBase();
template Scaleform::ListAllocBase<Scaleform::Render::FenceFrame, 127, Scaleform::AllocatorLH<Scaleform::Render::FenceFrame, 2>>::ListAllocBase();
template Scaleform::ListAllocBase<Scaleform::Render::FenceImpl, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::FenceImpl, 2>>::ListAllocBase();
template Scaleform::Render::Matrix2x4<float>::Matrix2x4(Scaleform::Render::Matrix2x4<float> const &, Scaleform::Render::Matrix2x4<float> const &, Scaleform::Render::Matrix2x4<float> const &);
template Scaleform::Render::Matrix2x4<float>::Matrix2x4(Scaleform::Render::Matrix2x4<float> const &, Scaleform::Render::Matrix2x4<float> const &);
template Scaleform::Render::Matrix2x4<float>::Matrix2x4(float, float, float, float, float, float);
template Scaleform::Render::Matrix3x4<float>::Matrix3x4(Scaleform::Render::Matrix3x4<float> const &, Scaleform::Render::Matrix2x4<float> const &);
template Scaleform::Render::Matrix4x4<float>::Matrix4x4(Scaleform::Render::Matrix4x4<float> const &);
template Scaleform::Render::Matrix4x4<float>::Matrix4x4(Scaleform::Render::Matrix4x4<float> const &, Scaleform::Render::Matrix3x4<float> const &);
template Scaleform::Ptr<ID3D11DepthStencilView>::Ptr(ID3D11DepthStencilView *);
template Scaleform::Ptr<ID3D11DepthStencilView>::Ptr();
template Scaleform::Ptr<ID3D11Device>::Ptr();
template Scaleform::Ptr<ID3D11DeviceContext>::Ptr();
template Scaleform::Ptr<ID3D11Query>::Ptr();
template Scaleform::Ptr<ID3D11RenderTargetView>::Ptr(ID3D11RenderTargetView *);
template Scaleform::Ptr<ID3D11RenderTargetView>::Ptr();
template Scaleform::Ptr<ID3D11Texture2D>::Ptr();
template Scaleform::Ptr<Scaleform::Render::BlendPrimitive>::Ptr(Scaleform::Ptr<Scaleform::Render::BlendPrimitive> const &);
template Scaleform::Ptr<Scaleform::Render::BlendPrimitive>::Ptr(Scaleform::Render::BlendPrimitive *);
template Scaleform::Ptr<Scaleform::Render::BlendPrimitive>::Ptr();
template Scaleform::Ptr<Scaleform::Render::D3D1x::FenceWrapper>::Ptr(Scaleform::Render::D3D1x::FenceWrapper *);
template Scaleform::Ptr<Scaleform::Render::RenderTarget>::Ptr(Scaleform::Render::RenderTarget &);
template Scaleform::Ptr<Scaleform::Render::RenderTarget>::Ptr(Scaleform::Ptr<Scaleform::Render::RenderTarget> const &);
template Scaleform::Ptr<Scaleform::Render::RenderTarget>::Ptr(Scaleform::Render::RenderTarget *);
template Scaleform::Ptr<Scaleform::Render::RenderTarget>::Ptr();
template Scaleform::Ptr<Scaleform::Render::StereoImplBase>::Ptr(Scaleform::Ptr<Scaleform::Render::StereoImplBase> const &);
template Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager>::Ptr();
template Scaleform::Render::Rect<int>::Rect(Scaleform::Render::Rect<int> const &);
template Scaleform::Render::Rect<int>::Rect(int, int);
template Scaleform::Render::Rect<int>::Rect();
template Scaleform::Render::Rect<float>::Rect(Scaleform::Render::Size<float> const &);
template Scaleform::Render::Rect<float>::Rect(float, float);
template Scaleform::RefCountBase<Scaleform::Render::FenceWrapper, 65>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::MatrixState, 65>::RefCountBase(Scaleform::RefCountBase<Scaleform::Render::MatrixState, 65> const &);
template Scaleform::RefCountBase<Scaleform::Render::RenderSync, 2>::RefCountBase();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 65>::RefCountBaseStatImpl(Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 65> const &);
template Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::ShaderHAL(Scaleform::Render::ThreadCommandQueue *);
template Scaleform::Render::ShaderInterfaceBase<Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderPair>::ShaderInterfaceBase();
template Scaleform::Render::Size<int>::Size(Scaleform::Render::Size<int> const &);
template Scaleform::Render::Size<int>::Size(int, int);
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::UserDataState::Data const *, Scaleform::AllocatorLH<Scaleform::Render::UserDataState::Data const *, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::FilterStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::MaskStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::MaskStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix3x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix4x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::Render::UserDataState::Data const *, Scaleform::AllocatorLH<Scaleform::Render::UserDataState::Data const *, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayData();
template Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayData();
template Scaleform::ArrayData<Scaleform::Render::HAL::FilterStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayData();
template Scaleform::ArrayData<Scaleform::Render::HAL::MaskStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::MaskStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayData();
template Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayData();
template Scaleform::ArrayData<Scaleform::Render::Matrix3x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayData();
template Scaleform::ArrayData<Scaleform::Render::Matrix4x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::UserDataState::Data const *, Scaleform::AllocatorLH<Scaleform::Render::UserDataState::Data const *, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::HAL::FilterStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::HAL::MaskStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::MaskStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::Matrix3x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::Matrix4x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::Render::UserDataState::Data const *, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayLH();
template Scaleform::ArrayLH<Scaleform::Render::HAL::BlendStackEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayLH();
template Scaleform::ArrayLH<Scaleform::Render::HAL::FilterStackEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayLH();
template Scaleform::ArrayLH<Scaleform::Render::HAL::MaskStackEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayLH();
template Scaleform::ArrayLH<Scaleform::Render::HAL::RenderTargetEntry, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayLH();
template Scaleform::ArrayLH<Scaleform::Render::Matrix3x4<float>, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayLH();
template Scaleform::ArrayLH<Scaleform::Render::Matrix4x4<float>, 2, Scaleform::ArrayConstPolicy<0, 8, 1>>::~ArrayLH();
template Scaleform::Hash<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>, Scaleform::AllocatorLH<Scaleform::Render::SourceFormatHash, 2>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF>, Scaleform::HashSet<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::Render::SourceFormatHash, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF>>>::~Hash();
template Scaleform::HashLH<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>, 2, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF>>::~HashLH();
template Scaleform::HashSet<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::Render::SourceFormatHash, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF>>::~HashSet();
template Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::Render::SourceFormatHash, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF>>::~HashSetBase();
template Scaleform::ListAllocBase<Scaleform::Render::BeginDisplayData, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::BeginDisplayData, 2>>::~ListAllocBase();
template Scaleform::ListAllocBase<Scaleform::Render::Fence, 127, Scaleform::AllocatorLH<Scaleform::Render::Fence, 2>>::~ListAllocBase();
template Scaleform::ListAllocBase<Scaleform::Render::FenceFrame, 127, Scaleform::AllocatorLH<Scaleform::Render::FenceFrame, 2>>::~ListAllocBase();
template Scaleform::ListAllocBase<Scaleform::Render::FenceImpl, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::FenceImpl, 2>>::~ListAllocBase();
template Scaleform::ListAllocLH_POD<Scaleform::Render::BeginDisplayData, 127, 2>::~ListAllocLH_POD();
template Scaleform::Render::MultiKeyCollection<Scaleform::Render::VertexElement, Scaleform::Render::VertexFormat, 32, 8>::~MultiKeyCollection();
template Scaleform::Render::PagedItemBuffer<Scaleform::Render::MultiKeyCollection<Scaleform::Render::VertexElement, Scaleform::Render::VertexFormat, 32, 8>::ValueItem, 8>::~PagedItemBuffer();
template Scaleform::Render::PagedItemBuffer<Scaleform::Render::VertexElement, 32>::~PagedItemBuffer();
template Scaleform::Ptr<ID3D11DepthStencilView>::~Ptr();
template Scaleform::Ptr<ID3D11PixelShader>::~Ptr();
template Scaleform::Ptr<ID3D11Query>::~Ptr();
template Scaleform::Ptr<ID3D11RenderTargetView>::~Ptr();
template Scaleform::Ptr<ID3D11Texture2D>::~Ptr();
template Scaleform::Ptr<ID3D11VertexShader>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::BlendPrimitive>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::D3D1x::FenceWrapper>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::FilterPrimitive>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::MaskPrimitive>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::MatrixState>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::RenderTarget>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::StereoImplBase>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::SystemVertexFormat>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager>::~Ptr();
template Scaleform::RefCountBase<Scaleform::Render::FenceWrapper, 65>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::HAL, 65>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::MatrixState, 65>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::RenderSync, 2>::~RefCountBase();
template Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::~ShaderHAL();
template Scaleform::Render::StaticShaderManager<Scaleform::Render::D3D1x::ShaderDesc, Scaleform::Render::D3D1x::VertexShaderDesc, Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderInterface, Scaleform::Render::D3D1x::Texture>::~StaticShaderManager();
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
template Scaleform::Render::HAL::RenderTargetEntry & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::operator[](unsigned __int64);
template Scaleform::Render::Matrix2x4<float> const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix2x4<float>, Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template Scaleform::Render::MatrixPoolImpl::HMatrix const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::MatrixPoolImpl::HMatrix, Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template Scaleform::Render::MatrixPoolImpl::HMatrix const & Scaleform::Render::StrideArray<Scaleform::Render::MatrixPoolImpl::HMatrix>::operator[](unsigned __int64) const;
template struct EmitConversion<Scaleform::Render::Matrix4x4<float>, float const *>;
template struct EmitConversion<Scaleform::Ptr<ID3D11DepthStencilView>, ID3D11DepthStencilView *>;
template struct EmitConversion<Scaleform::Ptr<ID3D11Device>, ID3D11Device *>;
template struct EmitConversion<Scaleform::Ptr<ID3D11DeviceContext>, ID3D11DeviceContext *>;
template struct EmitConversion<Scaleform::Ptr<ID3D11PixelShader>, ID3D11PixelShader *>;
template struct EmitConversion<Scaleform::Ptr<ID3D11Query>, ID3D11Query *>;
template struct EmitConversion<Scaleform::Ptr<ID3D11RenderTargetView>, ID3D11RenderTargetView *>;
template struct EmitConversion<Scaleform::Ptr<ID3D11VertexShader>, ID3D11VertexShader *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::BlendPrimitive>, Scaleform::Render::BlendPrimitive *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::DepthStencilBuffer>, Scaleform::Render::DepthStencilBuffer *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::D3D1x::FenceWrapper>, Scaleform::Render::D3D1x::FenceWrapper *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::FilterPrimitive>, Scaleform::Render::FilterPrimitive *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::MatrixState>, Scaleform::Render::MatrixState *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::PrimitiveFill>, Scaleform::Render::PrimitiveFill *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::RenderBufferManager>, Scaleform::Render::RenderBufferManager *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::RenderTarget>, Scaleform::Render::RenderTarget *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::StereoImplBase>, Scaleform::Render::StereoImplBase *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager>, Scaleform::Render::D3D1x::TextureManager *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::TextureManager>, Scaleform::Render::TextureManager *>;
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
template Scaleform::Render::HAL::RenderTargetEntry & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::At(unsigned __int64);
template Scaleform::Render::HAL::BlendStackEntry & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::Back();
template Scaleform::Render::HAL::RenderTargetEntry & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::Back();
template void Scaleform::Render::ShaderInterfaceBase<Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderPair>::BeginPrimitive();
template bool Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::BeginScene();
template void Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF>::Clear();
template void Scaleform::Ptr<Scaleform::Render::RenderBufferManager>::Clear();
template void Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager>::Clear();
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::BlendStackEntry>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::BlendStackEntry>::Construct(void *, Scaleform::Render::HAL::BlendStackEntry const &);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::RenderTargetEntry>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::RenderTargetEntry>::Construct(void *, Scaleform::Render::HAL::RenderTargetEntry const &);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::BlendStackEntry>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::RenderTargetEntry>::ConstructArray(void *, unsigned __int64);
template float * Scaleform::Render::Matrix4x4<float>::Data();
template float const * Scaleform::Render::Matrix4x4<float>::Data() const;
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::BlendStackEntry>::Destruct(Scaleform::Render::HAL::BlendStackEntry *);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::RenderTargetEntry>::Destruct(Scaleform::Render::HAL::RenderTargetEntry *);
template void Scaleform::ConstructorMov<Scaleform::Render::UserDataState::Data const *>::DestructArray(Scaleform::Render::UserDataState::Data const **, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::BlendStackEntry>::DestructArray(Scaleform::Render::HAL::BlendStackEntry *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::FilterStackEntry>::DestructArray(Scaleform::Render::HAL::FilterStackEntry *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::MaskStackEntry>::DestructArray(Scaleform::Render::HAL::MaskStackEntry *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::HAL::RenderTargetEntry>::DestructArray(Scaleform::Render::HAL::RenderTargetEntry *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Matrix3x4<float>>::DestructArray(Scaleform::Render::Matrix3x4<float> *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::Matrix4x4<float>>::DestructArray(Scaleform::Render::Matrix4x4<float> *, unsigned __int64);
template void Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::DrawProcessedPrimitive(Scaleform::Render::Primitive *, Scaleform::Render::PrimitiveBatch *, Scaleform::Render::PrimitiveBatch *);
template void Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::DrawableCompare(Scaleform::Render::Texture **, Scaleform::Render::Matrix2x4<float> const *);
template void Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::DrawableCopyChannel(Scaleform::Render::Texture **, Scaleform::Render::Matrix2x4<float> const *, Scaleform::Render::Matrix4x4<float> const *);
template void Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::DrawableCopyPixels(Scaleform::Render::Texture **, Scaleform::Render::Matrix2x4<float> const *, Scaleform::Render::Matrix2x4<float> const &, bool, bool);
template void Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::DrawableCxform(Scaleform::Render::Texture **, Scaleform::Render::Matrix2x4<float> const *, Scaleform::Render::Cxform const *);
template void Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::DrawableMerge(Scaleform::Render::Texture **, Scaleform::Render::Matrix2x4<float> const *, Scaleform::Render::Matrix4x4<float> const *);
template Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF> & Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::Render::SourceFormatHash, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF>>::E(unsigned __int64);
template bool Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::EndScene();
template void Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>, Scaleform::HashNode<Scaleform::Render::SourceFormatHash, Scaleform::Render::ResultFormat, Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>>::NodeHashF>::Free();
template struct Emit<const Scaleform::Render::Size<unsigned long> & (Scaleform::Render::RenderBuffer::*)() const, &Scaleform::Render::RenderBuffer::GetBufferSize>;
template unsigned __int64 Scaleform::ArrayConstPolicy<0, 8, 1>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::GetCapacity() const;
template struct Emit<const Scaleform::Render::Matrix2x4<float> * (Scaleform::Render::ComplexMesh::*)() const, &Scaleform::Render::ComplexMesh::GetFillMatrixCache>;
template Scaleform::Render::FenceWrapper * Scaleform::List<Scaleform::Render::FenceWrapper, Scaleform::Render::FenceWrapper>::GetFirst();
template Scaleform::Render::HALNotify * Scaleform::List<Scaleform::Render::HALNotify, Scaleform::Render::HALNotify>::GetFirst();
template Scaleform::Render::PrimitiveBatch * Scaleform::List<Scaleform::Render::PrimitiveBatch, Scaleform::Render::PrimitiveBatch>::GetFirst();
template unsigned __int64 Scaleform::ArrayConstPolicy<0, 8, 1>::GetGranularity() const;
template ID3D11Buffer * Scaleform::Render::D3D1x::MeshBufferImpl<ID3D11Buffer, Scaleform::Render::D3D1x::IndexBuffer>::GetHWBuffer() const;
template ID3D11Buffer * Scaleform::Render::D3D1x::MeshBufferImpl<ID3D11Buffer, Scaleform::Render::D3D1x::VertexBuffer>::GetHWBuffer() const;
template struct Emit<const Scaleform::Render::Matrix2x4<float> & (Scaleform::Render::MatrixPoolImpl::HMatrix::*)() const, &Scaleform::Render::MatrixPoolImpl::HMatrix::GetMatrix2D>;
template struct Emit<const Scaleform::Render::Matrix3x4<float> & (Scaleform::Render::MatrixPoolImpl::HMatrix::*)() const, &Scaleform::Render::MatrixPoolImpl::HMatrix::GetMatrix3D>;
template struct Emit<Scaleform::Render::Matrix3x4<float> * (Scaleform::Render::MatrixPoolImpl::DataHeader::*)(), &Scaleform::Render::MatrixPoolImpl::DataHeader::GetMatrix3DPtr>;
template struct Emit<Scaleform::Render::Matrix3x4<float> * (Scaleform::Render::MatrixPoolImpl::EntryHandle::*)(), &Scaleform::Render::MatrixPoolImpl::EntryHandle::GetMatrix3DPtr>;
template struct Emit<Scaleform::Render::Matrix2x4<float> * (Scaleform::Render::MatrixPoolImpl::DataHeader::*)(), &Scaleform::Render::MatrixPoolImpl::DataHeader::GetMatrixPtr>;
template struct Emit<Scaleform::Render::Matrix2x4<float> * (Scaleform::Render::MatrixPoolImpl::EntryHandle::*)(), &Scaleform::Render::MatrixPoolImpl::EntryHandle::GetMatrixPtr>;
template unsigned int Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::GetMaximumBatchCount(Scaleform::Render::Primitive *);
template unsigned __int64 Scaleform::ArrayConstPolicy<0, 8, 1>::GetMinCapacity() const;
template unsigned int Scaleform::Render::StaticShaderManager<Scaleform::Render::D3D1x::ShaderDesc, Scaleform::Render::D3D1x::VertexShaderDesc, Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderInterface, Scaleform::Render::D3D1x::Texture>::GetNumberOfUniforms() const;
template ID3D11Buffer * Scaleform::Ptr<ID3D11Buffer>::GetPtr() const;
template Scaleform::Render::BlendPrimitive * Scaleform::Ptr<Scaleform::Render::BlendPrimitive>::GetPtr() const;
template Scaleform::Render::D3D1x::FenceWrapper * Scaleform::Ptr<Scaleform::Render::D3D1x::FenceWrapper>::GetPtr() const;
template Scaleform::Render::FilterPrimitive * Scaleform::Ptr<Scaleform::Render::FilterPrimitive>::GetPtr() const;
template Scaleform::Render::D3D1x::TextureManager * Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager>::GetPtr() const;
template ID3D11DepthStencilView *& Scaleform::Ptr<ID3D11DepthStencilView>::GetRawRef();
template ID3D11Query *& Scaleform::Ptr<ID3D11Query>::GetRawRef();
template ID3D11RenderTargetView *& Scaleform::Ptr<ID3D11RenderTargetView>::GetRawRef();
template ID3D11Texture2D *& Scaleform::Ptr<ID3D11Texture2D>::GetRawRef();
template struct Emit<const Scaleform::Render::Rect<int> & (Scaleform::Render::RenderTarget::*)() const, &Scaleform::Render::RenderTarget::GetRect>;
template Scaleform::Render::D3D1x::ShaderDesc::ShaderVersion Scaleform::Render::StaticShaderManager<Scaleform::Render::D3D1x::ShaderDesc, Scaleform::Render::D3D1x::VertexShaderDesc, Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderInterface, Scaleform::Render::D3D1x::Texture>::GetShaderVersion() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ComplexMesh::FillRecord, Scaleform::AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Primitive::MeshEntry, Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::GetSize() const;
template unsigned __int64 Scaleform::Render::StrideArray<Scaleform::Render::MatrixPoolImpl::HMatrix>::GetSize() const;
template struct Emit<const Scaleform::Render::Size<unsigned long> (Scaleform::Render::RenderTarget::*)() const, &Scaleform::Render::RenderTarget::GetSize>;
template struct Emit<const Scaleform::Render::Matrix2x4<float> & (Scaleform::Render::MatrixPoolImpl::HMatrix::*)(unsigned int) const, &Scaleform::Render::MatrixPoolImpl::HMatrix::GetTextureMatrix>;
template struct Emit<Scaleform::Render::Matrix2x4<float> * (Scaleform::Render::MatrixPoolImpl::DataHeader::*)(Scaleform::Render::MatrixPoolImpl::HMatrixConstants::ElementIndex), &Scaleform::Render::MatrixPoolImpl::DataHeader::GetTextureMatrixPtr>;
template struct Emit<Scaleform::Render::Matrix2x4<float> * (Scaleform::Render::MatrixPoolImpl::EntryHandle::*)(Scaleform::Render::MatrixPoolImpl::HMatrixConstants::ElementIndex), &Scaleform::Render::MatrixPoolImpl::EntryHandle::GetTextureMatrixPtr>;
template struct Emit<const Scaleform::Render::Matrix2x4<float> & (Scaleform::Render::ComplexMesh::*)() const, &Scaleform::Render::ComplexMesh::GetVertexMatrix>;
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
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::PopBack(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::PushBack(Scaleform::Render::HAL::BlendStackEntry const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>>::PushBack(Scaleform::Render::HAL::RenderTargetEntry const &);
template void Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::PushBack(Scaleform::Render::HAL::BlendStackEntry const &);
template void Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::PushBack(Scaleform::Render::HAL::RenderTargetEntry const &);
template void Scaleform::List<Scaleform::Render::FenceWrapper, Scaleform::Render::FenceWrapper>::PushBack(Scaleform::Render::FenceWrapper *);
template void Scaleform::List<Scaleform::Render::MeshCacheItem, Scaleform::Render::MeshCacheItem>::PushFront(Scaleform::Render::MeshCacheItem *);
template void Scaleform::ListNode<Scaleform::Render::FenceWrapper>::RemoveNode();
template void Scaleform::ListNode<Scaleform::Render::MeshCacheItem>::RemoveNode();
template void Scaleform::ArrayDataBase<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::HAL::BlendStackEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::HAL::RenderTargetEntry, Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry, 2>, Scaleform::ArrayConstPolicy<0, 8, 1>>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::Render::StaticShaderManager<Scaleform::Render::D3D1x::ShaderDesc, Scaleform::Render::D3D1x::VertexShaderDesc, Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderInterface, Scaleform::Render::D3D1x::Texture>::SetBlendFill(Scaleform::Render::BlendMode, Scaleform::Render::Matrix2x4<float> const &, Scaleform::Render::Texture **, Scaleform::Render::Matrix2x4<float> const *, Scaleform::Render::VertexFormat const *, Scaleform::Render::D3D1x::ShaderInterface *);
template void Scaleform::ArrayConstPolicy<0, 8, 1>::SetCapacity(unsigned __int64);
template void Scaleform::Render::ShaderInterfaceBase<Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderPair>::SetColor(Scaleform::Render::D3D1x::ShaderPair const &, unsigned int, Scaleform::Render::Color, unsigned int, unsigned int);
template void Scaleform::Render::ShaderInterfaceBase<Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderPair>::SetCxform(Scaleform::Render::D3D1x::ShaderPair const &, Scaleform::Render::Cxform const &, unsigned int, unsigned int);
template bool Scaleform::Render::StaticShaderManager<Scaleform::Render::D3D1x::ShaderDesc, Scaleform::Render::D3D1x::VertexShaderDesc, Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderInterface, Scaleform::Render::D3D1x::Texture>::SetDrawableCopyPixelsFill(Scaleform::Render::Texture **, Scaleform::Render::Matrix2x4<float> const *, Scaleform::Render::Size<int>, Scaleform::Render::Matrix2x4<float> const &, bool, bool, Scaleform::Render::VertexFormat const *, Scaleform::Render::D3D1x::ShaderInterface *, unsigned int);
template bool Scaleform::Render::StaticShaderManager<Scaleform::Render::D3D1x::ShaderDesc, Scaleform::Render::D3D1x::VertexShaderDesc, Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderInterface, Scaleform::Render::D3D1x::Texture>::SetDrawablePaletteMap(Scaleform::Render::Texture **, Scaleform::Render::Matrix2x4<float> const *, Scaleform::Render::Size<int>, Scaleform::Render::Matrix2x4<float> const &, Scaleform::Render::Texture *, Scaleform::Render::VertexFormat const *, Scaleform::Render::D3D1x::ShaderInterface *, unsigned int);
template Scaleform::Render::D3D1x::ShaderPair const & Scaleform::Render::StaticShaderManager<Scaleform::Render::D3D1x::ShaderDesc, Scaleform::Render::D3D1x::VertexShaderDesc, Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderInterface, Scaleform::Render::D3D1x::Texture>::SetFill(Scaleform::Render::PrimitiveFillType, unsigned int &, unsigned int, Scaleform::Render::VertexFormat const *, Scaleform::Render::D3D1x::ShaderInterface *);
template void Scaleform::Render::Matrix2x4<float>::SetMatrix(float, float, float, float, float, float);
template void Scaleform::Render::ShaderInterfaceBase<Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderPair>::SetMatrix(Scaleform::Render::D3D1x::ShaderPair const &, unsigned int, Scaleform::Render::Matrix2x4<float> const &, Scaleform::Render::MatrixPoolImpl::HMatrix const &, Scaleform::Render::MatrixState const *, unsigned int, unsigned int);
template void Scaleform::Render::ShaderInterfaceBase<Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderPair>::SetMatrix(Scaleform::Render::D3D1x::ShaderPair const &, unsigned int, Scaleform::Render::Matrix2x4<float> const &, unsigned int, unsigned int);
template void Scaleform::Render::Rect<int>::SetRect(Scaleform::Render::Rect<int> const &);
template void Scaleform::Render::Rect<int>::SetRect(int, int);
template void Scaleform::Render::Rect<int>::SetRect(int, int, int, int);
template void Scaleform::Render::Rect<float>::SetRect(Scaleform::Render::Size<float> const &);
template void Scaleform::Render::Size<int>::SetSize(int, int);
template void Scaleform::Render::ShaderInterfaceBase<Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderPair>::SetUniform0(Scaleform::Render::D3D1x::ShaderPair const &, unsigned int, float const *, unsigned int, unsigned int, unsigned int);
template void Scaleform::Render::ShaderInterfaceBase<Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderPair>::SetUserUniforms(Scaleform::Render::D3D1x::ShaderPair const &, Scaleform::Render::MatrixPoolImpl::HMatrix const &, int);
template unsigned int Scaleform::Render::StaticShaderManager<Scaleform::Render::D3D1x::ShaderDesc, Scaleform::Render::D3D1x::VertexShaderDesc, Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderInterface, Scaleform::Render::D3D1x::Texture>::SetupFilter(Scaleform::Render::Filter const *, unsigned int, unsigned int *, Scaleform::Render::BlurFilterState &) const;
template Scaleform::Render::D3D1x::ShaderDesc::ShaderType Scaleform::Render::StaticShaderManager<Scaleform::Render::D3D1x::ShaderDesc, Scaleform::Render::D3D1x::VertexShaderDesc, Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderInterface, Scaleform::Render::D3D1x::Texture>::StaticShaderForFill(Scaleform::Render::PrimitiveFillType, unsigned int &, unsigned int);
template int Scaleform::Render::Rect<int>::Width() const;
template void Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::clearSolidRectangle(Scaleform::Render::Rect<int> const &, Scaleform::Render::Color, bool);
template void Scaleform::ListAllocBase<Scaleform::Render::BeginDisplayData, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::BeginDisplayData, 2>>::freeMem();
template void Scaleform::ListAllocBase<Scaleform::Render::Fence, 127, Scaleform::AllocatorLH<Scaleform::Render::Fence, 2>>::freeMem();
template void Scaleform::ListAllocBase<Scaleform::Render::FenceFrame, 127, Scaleform::AllocatorLH<Scaleform::Render::FenceFrame, 2>>::freeMem();
template void Scaleform::ListAllocBase<Scaleform::Render::FenceImpl, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::FenceImpl, 2>>::freeMem();
template void Scaleform::Render::PagedItemBuffer<Scaleform::Render::MultiKeyCollection<Scaleform::Render::VertexElement, Scaleform::Render::VertexFormat, 32, 8>::ValueItem, 8>::freePages(bool);
template void Scaleform::Render::PagedItemBuffer<Scaleform::Render::VertexElement, 32>::freePages(bool);
template bool Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::initHAL(Scaleform::Render::HALInitParams const &);
template void Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::profilerApplyUniform(Scaleform::Render::ProfilerUniform, unsigned int, float *);
template void Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::setBatchUnitSquareVertexStreamPerDraw();
template void Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::setInstancedStreamSource(unsigned __int64, unsigned __int64);
template void Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::setLinearStreamSource(Scaleform::Render::PrimitiveBatch::BatchType);
template bool Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::shutdownHAL();

#ifndef SF_BUILD_SHIPPING
template int mbstowcs_s<256>(unsigned __int64 *, wchar_t (&)[256], char const *, unsigned __int64);
#ifdef SF_BUILD_SHIPPING
template Scaleform::Ptr<ID3DUserDefinedAnnotation>::Ptr();
#endif
#ifdef SF_BUILD_SHIPPING
template Scaleform::Ptr<ID3DUserDefinedAnnotation>::~Ptr();
#endif
#ifdef SF_BUILD_SHIPPING
template ID3DUserDefinedAnnotation * Scaleform::Ptr<ID3DUserDefinedAnnotation>::operator->() const;
#endif
#ifdef SF_BUILD_SHIPPING
template ID3DUserDefinedAnnotation *& Scaleform::Ptr<ID3DUserDefinedAnnotation>::GetRawRef();
#endif
#endif
