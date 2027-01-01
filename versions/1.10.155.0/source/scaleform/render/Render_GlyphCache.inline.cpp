// The inline functions and templates of headers that the original's compiler wrote out for Render_GlyphCache.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) GlyphRaster; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) GlyphShape; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) StrokeScaler; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TextureUpdatePacker; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) VectorGlyphKey; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) CacheBase; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) FontCacheHandleManager; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) GlyphCacheConfig; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) GlyphEvictNotifier; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TextMeshProvider; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) GlyphScanlineFilter; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) GlyphParam; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) GlyphTextureMapper; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Rasterizer; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) GlyphFitter; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) GlyphCache; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Font; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshKeySet; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RQCacheInterface; } }

#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_arraypaged.h"
#include "scaleform/kernel/sf_arrayunsafe.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_listalloc.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_font.h"
#include "scaleform/render/render_fontcachehandle.h"
#include "scaleform/render/render_glyphcache.h"
#include "scaleform/render/render_glyphcacheconfig.h"
#include "scaleform/render/render_glyphfitter.h"
#include "scaleform/render/render_glyphparam.h"
#include "scaleform/render/render_glyphqueue.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_meshkey.h"
#include "scaleform/render/render_pathdatapacker.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_rasterizer.h"
#include "scaleform/render/render_shapedatadefs.h"
#include "scaleform/render/render_shapedatapacked.h"
#include "scaleform/render/render_stroker.h"
#include "scaleform/render/render_textmeshprovider.h"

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

template void Scaleform::HashSet<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>>::Add<Scaleform::Render::VectorGlyphShape *>(Scaleform::Render::VectorGlyphShape *const &);
template void Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>>::Add<Scaleform::Render::VectorGlyphShape *>(void *, Scaleform::Render::VectorGlyphShape *const &);
template void Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>>::Add<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>>(void *, Scaleform::Ptr<Scaleform::Render::VectorGlyphShape> const &);
template Scaleform::Ptr<Scaleform::Render::VectorGlyphShape> * Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>>::GetAlt<Scaleform::Render::VectorGlyphKey>(Scaleform::Render::VectorGlyphKey const &);
template void Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>>::Remove<Scaleform::Render::VectorGlyphShape *>(Scaleform::Render::VectorGlyphShape *const &);
template void Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>>::RemoveAlt<Scaleform::Render::VectorGlyphShape *>(Scaleform::Render::VectorGlyphShape *const &);
template void Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>>::add<Scaleform::Render::VectorGlyphShape *>(void *, Scaleform::Render::VectorGlyphShape *const &, unsigned __int64);
template void Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>>::add<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>>(void *, Scaleform::Ptr<Scaleform::Render::VectorGlyphShape> const &, unsigned __int64);
template __int64 Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>>::findIndexAlt<Scaleform::Render::VectorGlyphKey>(Scaleform::Render::VectorGlyphKey const &) const;
template __int64 Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>>::findIndexCore<Scaleform::Render::VectorGlyphKey>(Scaleform::Render::VectorGlyphKey const &, unsigned __int64) const;
template Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 75>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<float, Scaleform::AllocatorLH_POD<float, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 75>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<float, Scaleform::AllocatorLH_POD<float, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 75>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<float, Scaleform::AllocatorLH_POD<float, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayLH_POD<unsigned char, 75, Scaleform::ArrayDefaultPolicy>::ArrayLH_POD();
template Scaleform::ArrayLH_POD<float, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH_POD();
template Scaleform::ArrayPagedBase<Scaleform::Render::GlyphCache::UpdateRect, 6, 16, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::GlyphCache::UpdateRect, 2>>::ArrayPagedBase();
template Scaleform::ArrayUnsafeBase<Scaleform::Render::Texture::UpdateDesc, Scaleform::AllocatorLH_POD<Scaleform::Render::Texture::UpdateDesc, 2>>::ArrayUnsafeBase();
template Scaleform::ArrayUnsafeLH_POD<Scaleform::Render::Texture::UpdateDesc, 2>::ArrayUnsafeLH_POD();
template Scaleform::HashSet<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>>::HashSet();
template Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>>::HashSetBase();
template Scaleform::HashSetLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, 2, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>>::HashSetLH();
template Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>::HashsetCachedEntry(Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor> const &);
template Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>::HashsetCachedEntry(Scaleform::Ptr<Scaleform::Render::VectorGlyphShape> const &, __int64);
template Scaleform::List<Scaleform::Render::VectorGlyphShape, Scaleform::Render::VectorGlyphShape>::List();
template Scaleform::List<Scaleform::Render::FontCacheHandle, Scaleform::Render::FontCacheHandle>::List();
template Scaleform::List<Scaleform::Render::TextMeshProvider, Scaleform::Render::TextMeshProvider>::List();
template Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>::Ptr(Scaleform::Ptr<Scaleform::Render::VectorGlyphShape> const &);
template Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>::Ptr(Scaleform::Render::VectorGlyphShape *);
template Scaleform::Ptr<Scaleform::Render::FontCacheHandleManager>::Ptr();
template Scaleform::Ptr<Scaleform::Render::GlyphRaster>::Ptr();
template Scaleform::Ptr<Scaleform::Render::GlyphShape>::Ptr(Scaleform::Render::GlyphShape &);
template Scaleform::Ptr<Scaleform::Render::GlyphShape>::Ptr();
template Scaleform::Ptr<Scaleform::Render::GlyphTextureImage>::Ptr();
template Scaleform::RefCountBase<Scaleform::Render::FontCacheHandleManager, 75>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::GlyphCache, 2>::RefCountBase();
template Scaleform::RefCountBaseNTS<Scaleform::Render::GlyphRaster, 75>::RefCountBaseNTS();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 75>::RefCountBaseStatImpl();
template Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ShapeDataPacked(Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> *, unsigned int, float);
template Scaleform::Render::ShapeDataPackedDecoder<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ShapeDataPackedDecoder(Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> const *, float);
template Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 75>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<float, Scaleform::AllocatorLH_POD<float, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 75>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<float, Scaleform::AllocatorLH_POD<float, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 75>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<float, Scaleform::AllocatorLH_POD<float, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayLH_POD<unsigned char, 75, Scaleform::ArrayDefaultPolicy>::~ArrayLH_POD();
template Scaleform::ArrayPagedBase<Scaleform::Render::GlyphCache::UpdateRect, 6, 16, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::GlyphCache::UpdateRect, 2>>::~ArrayPagedBase();
template Scaleform::Hash<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash, Scaleform::AllocatorLH<Scaleform::Render::GlyphParamHash, 75>, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>::NodeHashF>, Scaleform::HashSet<Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>::NodeHashF, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::Render::GlyphParamHash, 75>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>::NodeHashF>>>::~Hash();
template Scaleform::HashLH<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash, 75, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>::NodeHashF>>::~HashLH();
template Scaleform::HashSet<Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>::NodeHashF, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::Render::GlyphParamHash, 75>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>::NodeHashF>>::~HashSet();
template Scaleform::HashSet<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>>::~HashSet();
template Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>::NodeHashF, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::Render::GlyphParamHash, 75>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>::NodeHashF>>::~HashSetBase();
template Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>>::~HashSetBase();
template Scaleform::HashSetLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, 2, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>>::~HashSetLH();
template Scaleform::ListAllocBase<Scaleform::Render::GlyphNode, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::GlyphNode, 75>>::~ListAllocBase();
template Scaleform::ListAllocBase<Scaleform::Render::GlyphSlot, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::GlyphSlot, 75>>::~ListAllocBase();
template Scaleform::ListAllocBase<Scaleform::Render::TextNotifier, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::TextNotifier, 75>>::~ListAllocBase();
template Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::FontCacheHandleManager>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::GlyphRaster>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::GlyphShape>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::GlyphTextureImage>::~Ptr();
template Scaleform::RefCountBase<Scaleform::Render::FontCacheHandleManager, 75>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::GlyphCache, 2>::~RefCountBase();
template Scaleform::RefCountBaseNTS<Scaleform::Render::GlyphRaster, 75>::~RefCountBaseNTS();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 75>::~RefCountBaseStatImpl();
template Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::~ShapeDataPacked();
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 75>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 75>::operator delete(void *);
template Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>> const & Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::operator=(Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>> const &);
template Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> const & Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>::operator=(Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> const &);
template Scaleform::Ptr<Scaleform::Render::VectorGlyphShape> const & Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>::operator=(Scaleform::Ptr<Scaleform::Render::VectorGlyphShape> const &);
template Scaleform::Ptr<Scaleform::Render::VectorGlyphShape> const & Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>::operator=(Scaleform::Render::VectorGlyphShape *);
template Scaleform::Ptr<Scaleform::Render::FontCacheHandleManager> const & Scaleform::Ptr<Scaleform::Render::FontCacheHandleManager>::operator=(Scaleform::Render::FontCacheHandleManager &);
template Scaleform::Ptr<Scaleform::Render::GlyphRaster> const & Scaleform::Ptr<Scaleform::Render::GlyphRaster>::operator=(Scaleform::Render::GlyphRaster &);
template Scaleform::Ptr<Scaleform::Render::GlyphShape> const & Scaleform::Ptr<Scaleform::Render::GlyphShape>::operator=(Scaleform::Render::GlyphShape &);
template Scaleform::Ptr<Scaleform::Render::GlyphTextureImage> const & Scaleform::Ptr<Scaleform::Render::GlyphTextureImage>::operator=(Scaleform::Render::GlyphTextureImage &);
template Scaleform::Ptr<Scaleform::Render::GlyphTextureImage> const & Scaleform::Ptr<Scaleform::Render::GlyphTextureImage>::operator=(Scaleform::Render::GlyphTextureImage *);
template Scaleform::Ptr<Scaleform::Render::RawImage> const & Scaleform::Ptr<Scaleform::Render::RawImage>::operator=(Scaleform::Render::RawImage *);
template bool Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>::operator==(Scaleform::Render::VectorGlyphShape *) const;
template bool Scaleform::Ptr<Scaleform::Render::FontCacheHandleManager>::operator!=(Scaleform::Render::FontCacheHandleManager *) const;
template unsigned char const & Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 75>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template float & Scaleform::ArrayBase<Scaleform::ArrayData<float, Scaleform::AllocatorLH_POD<float, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Render::GlyphFitter::ContourType const & Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::ContourType, 2, 4>::operator[](unsigned __int64) const;
template Scaleform::Render::GlyphFitter::VertexType const & Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::VertexType, 4, 16>::operator[](unsigned __int64) const;
template Scaleform::Render::GlyphCache::UpdateRect & Scaleform::ArrayPagedBase<Scaleform::Render::GlyphCache::UpdateRect, 6, 16, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::GlyphCache::UpdateRect, 2>>::operator[](unsigned __int64);
template short & Scaleform::Render::ArrayUnsafe<short>::operator[](unsigned __int64);
template Scaleform::Render::Texture::UpdateDesc & Scaleform::ArrayUnsafeBase<Scaleform::Render::Texture::UpdateDesc, Scaleform::AllocatorLH_POD<Scaleform::Render::Texture::UpdateDesc, 2>>::operator[](unsigned __int64);
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::FontCacheHandleManager>, Scaleform::Render::FontCacheHandleManager *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::GlyphRaster>, Scaleform::Render::GlyphRaster *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::GlyphShape>, Scaleform::Render::GlyphShape *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::GlyphTextureImage>, Scaleform::Render::GlyphTextureImage *>;
template Scaleform::Render::VectorGlyphShape * Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>::operator->() const;
template Scaleform::Render::FontCacheHandleManager * Scaleform::Ptr<Scaleform::Render::FontCacheHandleManager>::operator->() const;
template Scaleform::Render::GlyphRaster * Scaleform::Ptr<Scaleform::Render::GlyphRaster>::operator->() const;
template Scaleform::Render::GlyphShape * Scaleform::Ptr<Scaleform::Render::GlyphShape>::operator->() const;
template Scaleform::Render::GlyphTextureImage * Scaleform::Ptr<Scaleform::Render::GlyphTextureImage>::operator->() const;
template struct Emit<unsigned __int64 (Scaleform::Render::VectorGlyphShape::PtrHashFunctor::*)(const Scaleform::Render::VectorGlyphKey &) const, &Scaleform::Render::VectorGlyphShape::PtrHashFunctor::operator()>;
template struct Emit<unsigned __int64 (Scaleform::Render::VectorGlyphShape::PtrHashFunctor::*)(const Scaleform::Render::VectorGlyphShape *) const, &Scaleform::Render::VectorGlyphShape::PtrHashFunctor::operator()>;
template Scaleform::Render::Matrix2x4<float> & Scaleform::Render::Matrix2x4<float>::AppendShearing(float, float);
template void Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>>::CheckExpand(void *);
template void Scaleform::ArrayPagedBase<Scaleform::Render::GlyphCache::UpdateRect, 6, 16, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::GlyphCache::UpdateRect, 2>>::Clear();
template void Scaleform::ArrayUnsafeBase<Scaleform::Render::Texture::UpdateDesc, Scaleform::AllocatorLH_POD<Scaleform::Render::Texture::UpdateDesc, 2>>::Clear();
template void Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>>::Clear();
template void Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>::Clear();
template void Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>::NodeHashF>::Clear();
template void Scaleform::List<Scaleform::Render::VectorGlyphShape, Scaleform::Render::VectorGlyphShape>::Clear();
template void Scaleform::List<Scaleform::Render::TextMeshProvider, Scaleform::Render::TextMeshProvider>::Clear();
template void Scaleform::Ptr<Scaleform::Render::FontCacheHandleManager>::Clear();
template void Scaleform::ArrayPagedBase<Scaleform::Render::GlyphCache::UpdateRect, 6, 16, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::GlyphCache::UpdateRect, 2>>::ClearAndRelease();
template void Scaleform::ConstructorPOD<float>::Construct(void *, float const &);
template void Scaleform::ConstructorPOD<Scaleform::Render::GlyphCache::UpdateRect>::Construct(void *, Scaleform::Render::GlyphCache::UpdateRect const &);
template void Scaleform::ConstructorPOD<float>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorPOD<Scaleform::Render::Texture::UpdateDesc>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ArrayPagedBase<Scaleform::Render::GlyphCache::UpdateRect, 6, 16, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::GlyphCache::UpdateRect, 2>>::CutAt(unsigned __int64);
template void Scaleform::ConstructorPOD<float>::Destruct(float *);
template void Scaleform::ConstructorPOD<float>::DestructArray(float *, unsigned __int64);
template void Scaleform::ConstructorPOD<Scaleform::Render::GlyphBand>::DestructArray(Scaleform::Render::GlyphBand *, unsigned __int64);
template void Scaleform::ConstructorPOD<Scaleform::Render::Texture::UpdateDesc>::DestructArray(Scaleform::Render::Texture::UpdateDesc *, unsigned __int64);
template void Scaleform::ConstructorPOD<Scaleform::Render::GlyphCache::UpdateRect>::DestructArray(Scaleform::Render::GlyphCache::UpdateRect *, unsigned __int64);
template void Scaleform::ConstructorPagedPOD<Scaleform::Render::GlyphCache::UpdateRect>::DestructArrayPaged(Scaleform::Render::GlyphCache::UpdateRect **, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
template Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>::NodeHashF> & Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>::NodeHashF, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::Render::GlyphParamHash, 75>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>::NodeHashF>>::E(unsigned __int64);
template Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor> & Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>>::E(unsigned __int64);
template Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor> const & Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>>::E(unsigned __int64) const;
template void Scaleform::AllocatorBaseLH<75>::Free(void *);
template void Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>::Free();
template void Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>::NodeHashF>::Free();
template unsigned __int64 Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>::GetCachedHash(unsigned __int64) const;
template unsigned __int64 Scaleform::ArrayDataBase<float, Scaleform::AllocatorLH_POD<float, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template void Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetFillStyle(unsigned int, Scaleform::Render::FillStyleType *) const;
template unsigned int Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetFillStyleCount() const;
template Scaleform::Render::VectorGlyphShape * Scaleform::List<Scaleform::Render::VectorGlyphShape, Scaleform::Render::VectorGlyphShape>::GetFirst();
template Scaleform::Render::TextMeshProvider * Scaleform::List<Scaleform::Render::TextMeshProvider, Scaleform::Render::TextMeshProvider>::GetFirst();
template Scaleform::Render::GlyphTextureImage * Scaleform::Ptr<Scaleform::Render::GlyphTextureImage>::GetPtr() const;
template unsigned __int64 Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::ContourType, 2, 4>::GetSize() const;
template unsigned __int64 Scaleform::ArrayPagedBase<Scaleform::Render::GlyphCache::UpdateRect, 6, 16, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::GlyphCache::UpdateRect, 2>>::GetSize() const;
template unsigned __int64 Scaleform::Render::ArrayUnsafe<short>::GetSize() const;
template unsigned __int64 Scaleform::Render::ArrayUnsafe<Scaleform::Render::Rasterizer::SortedY>::GetSize() const;
template unsigned __int64 Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>>::GetSize() const;
template unsigned int Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStartingPos() const;
template void Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyle(unsigned int, Scaleform::Render::StrokeStyleType *) const;
template unsigned int Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyleCount() const;
template bool Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>::IsEmpty() const;
template bool Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>, Scaleform::HashNode<Scaleform::Render::GlyphParamHash, Scaleform::Render::GlyphNode *, Scaleform::Render::GlyphParamHash>::NodeHashF>::IsEmpty() const;
template bool Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::IsEmpty() const;
template bool Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>::IsEndOfChain() const;
template bool Scaleform::ConstructorPOD<float>::IsMovable();
template bool Scaleform::List<Scaleform::Render::VectorGlyphShape, Scaleform::Render::VectorGlyphShape>::IsNull(Scaleform::Render::VectorGlyphShape const *) const;
template bool Scaleform::List<Scaleform::Render::TextMeshProvider, Scaleform::Render::TextMeshProvider>::IsNull(Scaleform::Render::TextMeshProvider const *) const;
template void Scaleform::ArrayPagedBase<Scaleform::Render::GlyphCache::UpdateRect, 6, 16, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::GlyphCache::UpdateRect, 2>>::PushBack(Scaleform::Render::GlyphCache::UpdateRect const &);
template void Scaleform::List<Scaleform::Render::VectorGlyphShape, Scaleform::Render::VectorGlyphShape>::PushBack(Scaleform::Render::VectorGlyphShape *);
template void Scaleform::List<Scaleform::Render::TextMeshProvider, Scaleform::Render::TextMeshProvider>::PushBack(Scaleform::Render::TextMeshProvider *);
template unsigned int Scaleform::Render::PathDataDecoder<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ReadEdge(unsigned int, int *) const;
template Scaleform::Render::PathEdgeType Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ReadEdge(Scaleform::Render::ShapePosInfo *, float *) const;
template Scaleform::Render::ShapePathType Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ReadPathInfo(Scaleform::Render::ShapePosInfo *, float *, unsigned int *) const;
template Scaleform::Render::ShapePathType Scaleform::Render::ShapeDataPackedDecoder<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ReadPathInfo(Scaleform::Render::ShapePosInfo *, float *, unsigned int *) const;
template unsigned int Scaleform::Render::PathDataDecoder<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ReadRawEdge(unsigned int, unsigned char *) const;
template unsigned int Scaleform::Render::PathDataDecoder<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ReadSInt30(unsigned int, int *) const;
template unsigned int Scaleform::Render::PathDataDecoder<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::ReadUInt15(unsigned int, unsigned int *) const;
template void Scaleform::List<Scaleform::Render::VectorGlyphShape, Scaleform::Render::VectorGlyphShape>::Remove(Scaleform::Render::VectorGlyphShape *);
template void Scaleform::ListNode<Scaleform::Render::TextMeshProvider>::RemoveNode();
template void Scaleform::ArrayDataBase<float, Scaleform::AllocatorLH_POD<float, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<float, Scaleform::AllocatorLH_POD<float, 2>, Scaleform::ArrayDefaultPolicy>>::Resize(unsigned __int64);
template void Scaleform::ArrayData<float, Scaleform::AllocatorLH_POD<float, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayUnsafeBase<Scaleform::Render::Texture::UpdateDesc, Scaleform::AllocatorLH_POD<Scaleform::Render::Texture::UpdateDesc, 2>>::Resize(unsigned __int64, unsigned __int64);
template void Scaleform::ArrayDataBase<float, Scaleform::AllocatorLH_POD<float, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::List<Scaleform::Render::VectorGlyphShape, Scaleform::Render::VectorGlyphShape>::SendToBack(Scaleform::Render::VectorGlyphShape *);
template void Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>::SetCachedHash(unsigned __int64);
template Scaleform::Render::Matrix2x4<float> Scaleform::Render::Matrix2x4<float>::Shearing(float, float);
template float Scaleform::Render::Matrix2x4<float>::_tan(float);
template Scaleform::Render::GlyphCache::UpdateRect * Scaleform::ArrayPagedBase<Scaleform::Render::GlyphCache::UpdateRect, 6, 16, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::GlyphCache::UpdateRect, 2>>::acquireDataPtr();
template void Scaleform::ArrayPagedBase<Scaleform::Render::GlyphCache::UpdateRect, 6, 16, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::GlyphCache::UpdateRect, 2>>::allocatePage(unsigned __int64);
template void Scaleform::ListAllocBase<Scaleform::Render::GlyphNode, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::GlyphNode, 75>>::freeMem();
template void Scaleform::ListAllocBase<Scaleform::Render::GlyphSlot, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::GlyphSlot, 75>>::freeMem();
template void Scaleform::ListAllocBase<Scaleform::Render::TextNotifier, 127, Scaleform::AllocatorLH_POD<Scaleform::Render::TextNotifier, 75>>::freeMem();
template void Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor>>::setRawCapacity(void *, unsigned __int64);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(Scaleform::Render::GlyphCache::EvictNotifier *p) { p->Scaleform::Render::GlyphCache::EvictNotifier::ApplyInUseList(); }
void EmitCall2(Scaleform::Render::GlyphCache::EvictNotifier *p, Scaleform::Render::TextMeshProvider * a0) { p->Scaleform::Render::GlyphCache::EvictNotifier::Evict(a0); }
void EmitCall3(Scaleform::Render::GlyphCache::EvictNotifier *p) { p->Scaleform::Render::GlyphCache::EvictNotifier::UpdatePinList(); }
#pragma inline_depth()
