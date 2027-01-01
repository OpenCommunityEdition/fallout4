// The inline functions and templates of headers that the original's compiler wrote out for GFx_TagLoaders.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { class __declspec(dllexport) RefCountImplCore; }
namespace Scaleform { class __declspec(dllexport) StringDH; }
namespace Scaleform { namespace Render { namespace JPEG { struct __declspec(dllexport) ExtraData; } } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ResourceData; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ResourceHandle; } }
namespace Scaleform { class __declspec(dllexport) StringLH; }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ShapeDataBase; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ConstShapeWithStyles; } }
namespace Scaleform { namespace Render { namespace JPEG { struct __declspec(dllexport) TablesHeader; } } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) TextureGlyphData; } }

#include "scaleform/gfx/gfx_buttondef.h"
#include "scaleform/gfx/gfx_fontresource.h"
#include "scaleform/gfx/gfx_imageresource.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_morphcharacter.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/gfx/gfx_resourcehandle.h"
#include "scaleform/gfx/gfx_shapeswf.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/imagefiles/jpeg_imagefile.h"
#include "scaleform/render/render_filters.h"
#include "scaleform/render/render_font.h"
#include "scaleform/render/render_glyphparam.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_types2d.h"

template int const Scaleform::Alg::Min<int>(int, int);
template Scaleform::Array<Scaleform::Render::TextureGlyph, 2, Scaleform::ArrayDefaultPolicy>::Array();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TextureGlyph, Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TextureGlyph, Scaleform::AllocatorLH<Scaleform::Render::TextureGlyph, 261>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<Scaleform::Render::TextureGlyph, Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::Render::TextureGlyph, Scaleform::AllocatorLH<Scaleform::Render::TextureGlyph, 261>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::TextureGlyph, Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::TextureGlyph, Scaleform::AllocatorLH<Scaleform::Render::TextureGlyph, 261>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::Render::TextureGlyph, 261, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::Hash<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>, Scaleform::AllocatorLH<Scaleform::GFx::ResourceId, 261>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF>, Scaleform::HashSet<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ResourceId, 261>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF>>>::Hash();
template Scaleform::HashLH<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>, 261, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF>>::HashLH();
template Scaleform::HashSet<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ResourceId, 261>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF>>::HashSet();
template Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ResourceId, 261>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF>>::HashSetBase();
template Scaleform::Ptr<Scaleform::GFx::ImageFileInfo>::Ptr(Scaleform::GFx::ImageFileInfo &);
template Scaleform::Ptr<Scaleform::GFx::SubImageResourceInfo>::Ptr(Scaleform::GFx::SubImageResourceInfo &);
template Scaleform::Ptr<Scaleform::Render::JPEG::TablesHeader>::Ptr(Scaleform::Render::JPEG::TablesHeader &);
template Scaleform::Ptr<Scaleform::GFx::ButtonDef>::Ptr(Scaleform::GFx::ButtonDef &);
template Scaleform::Ptr<Scaleform::GFx::ConstShapeWithStyles>::Ptr(Scaleform::GFx::ConstShapeWithStyles &);
template Scaleform::Ptr<Scaleform::Render::Font>::Ptr();
template Scaleform::Ptr<Scaleform::Render::Image>::Ptr(Scaleform::Ptr<Scaleform::Render::Image> const &);
template Scaleform::Ptr<Scaleform::GFx::MorphCharacterDef>::Ptr(Scaleform::GFx::MorphCharacterDef &);
template Scaleform::Ptr<Scaleform::GFx::SwfShapeCharacterDef>::Ptr(Scaleform::GFx::SwfShapeCharacterDef &);
template Scaleform::Ptr<Scaleform::GFx::TextureGlyphData>::Ptr(Scaleform::GFx::TextureGlyphData *);
template Scaleform::Render::Rect<unsigned long>::Rect(unsigned long, unsigned long, unsigned long, unsigned long);
template Scaleform::RefCountBase<Scaleform::Render::JPEG::ExtraData, 2>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::TextureGlyph, 2>::RefCountBase(Scaleform::RefCountBase<Scaleform::Render::TextureGlyph, 2> const &);
template Scaleform::RefCountBase<Scaleform::Render::TextureGlyph, 2>::RefCountBase();
template Scaleform::RefCountBaseNTS<Scaleform::GFx::SubImageResourceInfo, 2>::RefCountBaseNTS();
template Scaleform::RefCountBaseNTS<Scaleform::GFx::TextureGlyphData, 261>::RefCountBaseNTS();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 2>::RefCountBaseStatImpl(Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 2> const &);
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 261>::RefCountBaseStatImpl();
template Scaleform::Render::Size<unsigned long>::Size(unsigned long, unsigned long);
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TextureGlyph, Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::Render::TextureGlyph, Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::Hash<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>, Scaleform::AllocatorLH<Scaleform::GFx::ResourceId, 261>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF>, Scaleform::HashSet<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ResourceId, 261>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF>>>::~Hash();
template Scaleform::HashLH<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>, 261, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF>>::~HashLH();
template Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::~HashNode();
template Scaleform::HashSet<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ResourceId, 261>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF>>::~HashSet();
template Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ResourceId, 261>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF>>::~HashSetBase();
template Scaleform::Ptr<Scaleform::GFx::ImageFileInfo>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::SubImageResourceInfo>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::JPEG::TablesHeader>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::ButtonDef>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::ConstShapeWithStyles>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::MorphCharacterDef>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::SwfShapeCharacterDef>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::TextureGlyphData>::~Ptr();
template Scaleform::RefCountBase<Scaleform::Render::JPEG::ExtraData, 2>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::TextureGlyph, 2>::~RefCountBase();
template Scaleform::RefCountBaseNTS<Scaleform::GFx::SubImageResourceInfo, 2>::~RefCountBaseNTS();
template Scaleform::RefCountBaseNTS<Scaleform::GFx::TextureGlyphData, 261>::~RefCountBaseNTS();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 261>::~RefCountBaseStatImpl();
template Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>::~ResourcePtr();
template void * Scaleform::NewOverrideBase<2>::operator new(unsigned __int64, Scaleform::MemoryHeap *, int);
template void * Scaleform::NewOverrideBase<258>::operator new(unsigned __int64, Scaleform::MemAddressStub *);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 71>::operator new(unsigned __int64, Scaleform::MemoryHeap *, int);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 75>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 261>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountVImpl, 3>::operator new(unsigned __int64);
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 261>::operator delete(void *);
template Scaleform::Ptr<Scaleform::Render::JPEG::TablesHeader> const & Scaleform::Ptr<Scaleform::Render::JPEG::TablesHeader>::operator=(Scaleform::Render::JPEG::TablesHeader *);
template Scaleform::Ptr<Scaleform::Render::Font> const & Scaleform::Ptr<Scaleform::Render::Font>::operator=(Scaleform::Render::Font &);
template Scaleform::Ptr<Scaleform::GFx::TextureGlyphData> const & Scaleform::Ptr<Scaleform::GFx::TextureGlyphData>::operator=(Scaleform::GFx::TextureGlyphData &);
template Scaleform::Render::Rect<unsigned long> const & Scaleform::Render::Rect<unsigned long>::operator=(Scaleform::Render::Rect<unsigned long> const &);
template Scaleform::GFx::ImageFileInfo * Scaleform::Ptr<Scaleform::GFx::ImageFileInfo>::operator->() const;
template Scaleform::GFx::SubImageResourceInfo * Scaleform::Ptr<Scaleform::GFx::SubImageResourceInfo>::operator->() const;
template Scaleform::Render::JPEG::TablesHeader * Scaleform::Ptr<Scaleform::Render::JPEG::TablesHeader>::operator->() const;
template Scaleform::GFx::ASSupport * Scaleform::Ptr<Scaleform::GFx::ASSupport>::operator->() const;
template Scaleform::GFx::ButtonDef * Scaleform::Ptr<Scaleform::GFx::ButtonDef>::operator->() const;
template Scaleform::GFx::ConstShapeWithStyles * Scaleform::Ptr<Scaleform::GFx::ConstShapeWithStyles>::operator->() const;
template Scaleform::GFx::MorphCharacterDef * Scaleform::Ptr<Scaleform::GFx::MorphCharacterDef>::operator->() const;
template Scaleform::GFx::SwfShapeCharacterDef * Scaleform::Ptr<Scaleform::GFx::SwfShapeCharacterDef>::operator->() const;
template Scaleform::GFx::TextureGlyphData * Scaleform::Ptr<Scaleform::GFx::TextureGlyphData>::operator->() const;
template void * Scaleform::AllocatorBaseLH<261>::Alloc(void const *, unsigned __int64, char const *, unsigned int);
template void Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF>::Clear();
template void Scaleform::ConstructorMov<Scaleform::Render::TextureGlyph>::Construct(void *, Scaleform::Render::TextureGlyph const &);
template void Scaleform::ConstructorMov<Scaleform::Render::TextureGlyph>::Destruct(Scaleform::Render::TextureGlyph *);
template Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF> & Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ResourceId, 261>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF>>::E(unsigned __int64);
template void Scaleform::AllocatorBaseLH<261>::Free(void *);
template void Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF>::Free();
template unsigned __int64 Scaleform::ArrayConstPolicy<32, 16, 0>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::TextureGlyph, Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::TextureGlyph, Scaleform::AllocatorLH<Scaleform::Render::TextureGlyph, 261>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayConstPolicy<32, 16, 0>::GetGranularity() const;
template unsigned __int64 Scaleform::ArrayConstPolicy<32, 16, 0>::GetMinCapacity() const;
template Scaleform::GFx::SwfShapeCharacterDef * Scaleform::Ptr<Scaleform::GFx::SwfShapeCharacterDef>::GetPtr() const;
template bool Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF>::IsEmpty() const;
template bool Scaleform::ConstructorMov<Scaleform::Render::TextureGlyph>::IsMovable();
template bool Scaleform::ArrayConstPolicy<32, 16, 0>::NeverShrinking() const;
template void * Scaleform::AllocatorBaseLH<261>::Realloc(void *, unsigned __int64, char const *, unsigned int);
template void Scaleform::ArrayConstPolicy<32, 16, 0>::SetCapacity(unsigned __int64);
template void Scaleform::Render::Rect<unsigned long>::SetRect(Scaleform::Render::Rect<unsigned long> const &);
template void Scaleform::Render::Size<unsigned long>::SetSize(unsigned long, unsigned long);
