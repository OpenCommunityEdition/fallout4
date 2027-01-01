// The inline functions and templates of headers that the original's compiler wrote out for GFx_TagLoaders.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) ConstShapeWithStyles; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) GFxInitImportActions; } }
namespace Scaleform { namespace GFx { struct __declspec(dllexport) ImageFileInfo; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ImportData; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) PlaceObject2Tag; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) PlaceObject2Taga; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) PlaceObject3Tag; } }
namespace Scaleform { class __declspec(dllexport) RefCountImplCore; }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ResourceHandle; } }
namespace Scaleform { namespace GFx { struct __declspec(dllexport) Scale9Grid; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ShapeDataBase; } }
namespace Scaleform { class __declspec(dllexport) StringDH; }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ExecuteTag; } }
namespace Scaleform { namespace Render { namespace JPEG { struct __declspec(dllexport) ExtraData; } } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ResourceData; } }
namespace Scaleform { class __declspec(dllexport) StringLH; }
namespace Scaleform { namespace GFx { class __declspec(dllexport) DataAllocator; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) RemoveObject2Tag; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) LoadStates; } }
namespace Scaleform { namespace Render { namespace JPEG { struct __declspec(dllexport) TablesHeader; } } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) CharacterDef; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ButtonDef; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) SpriteDef; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) TextureGlyphData; } }

#include <new>
#include "scaleform/gfx/gfx_buttondef.h"
#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/gfx/gfx_fontresource.h"
#include "scaleform/gfx/gfx_imageresource.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_loadprocess.h"
#include "scaleform/gfx/gfx_log.h"
#include "scaleform/gfx/gfx_morphcharacter.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/gfx/gfx_resourcehandle.h"
#include "scaleform/gfx/gfx_shapeswf.h"
#include "scaleform/gfx/gfx_spritedef.h"
#include "scaleform/gfx/gfx_stream.h"
#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_autoptr.h"
#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_log.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/imagefiles/jpeg_imagefile.h"
#include "scaleform/render/render_font.h"
#include "scaleform/render/render_glyphparam.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_types2d.h"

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

template Scaleform::GFx::GFxInitImportActions * Scaleform::Construct<Scaleform::GFx::GFxInitImportActions>(void *);
template Scaleform::GFx::ImportData * Scaleform::Construct<Scaleform::GFx::ImportData>(void *);
template Scaleform::GFx::PlaceObject2Tag * Scaleform::Construct<Scaleform::GFx::PlaceObject2Tag>(void *);
template Scaleform::GFx::PlaceObject2Taga * Scaleform::Construct<Scaleform::GFx::PlaceObject2Taga>(void *);
template Scaleform::GFx::PlaceObject3Tag * Scaleform::Construct<Scaleform::GFx::PlaceObject3Tag>(void *);
template Scaleform::GFx::PlaceObjectTag * Scaleform::Construct<Scaleform::GFx::PlaceObjectTag>(void *);
template Scaleform::GFx::RemoveObject2Tag * Scaleform::Construct<Scaleform::GFx::RemoveObject2Tag>(void *);
template Scaleform::GFx::RemoveObjectTag * Scaleform::Construct<Scaleform::GFx::RemoveObjectTag>(void *);
template Scaleform::GFx::SetBackgroundColorTag * Scaleform::Construct<Scaleform::GFx::SetBackgroundColorTag>(void *);
template int const Scaleform::Alg::Min<int>(int, int);
template Scaleform::Array<Scaleform::Render::TextureGlyph, 2, Scaleform::ArrayDefaultPolicy>::Array();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::ImportData::Symbol, Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TextureGlyph, Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TextureGlyph, Scaleform::AllocatorLH<Scaleform::Render::TextureGlyph, 261>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<Scaleform::GFx::ImportData::Symbol, Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::Render::TextureGlyph, Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::Render::TextureGlyph, Scaleform::AllocatorLH<Scaleform::Render::TextureGlyph, 261>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::GFx::ImportData::Symbol, Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::TextureGlyph, Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::TextureGlyph, Scaleform::AllocatorLH<Scaleform::Render::TextureGlyph, 261>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::GFx::ImportData::Symbol, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::Render::TextureGlyph, 261, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::AtomicPtr<Scaleform::GFx::ImportData>::AtomicPtr();
template Scaleform::AtomicValueBase<Scaleform::GFx::ImportData *>::AtomicValueBase();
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
template Scaleform::Ptr<Scaleform::GFx::SpriteDef>::Ptr(Scaleform::GFx::SpriteDef &);
template Scaleform::Ptr<Scaleform::GFx::SwfShapeCharacterDef>::Ptr(Scaleform::GFx::SwfShapeCharacterDef &);
template Scaleform::Ptr<Scaleform::GFx::TextureGlyphData>::Ptr(Scaleform::GFx::TextureGlyphData *);
template Scaleform::Render::Rect<unsigned long>::Rect(unsigned long, unsigned long, unsigned long, unsigned long);
template Scaleform::Render::Rect<unsigned long>::Rect();
template Scaleform::RefCountBase<Scaleform::Render::JPEG::ExtraData, 2>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::TextureGlyph, 2>::RefCountBase(Scaleform::RefCountBase<Scaleform::Render::TextureGlyph, 2> const &);
template Scaleform::RefCountBase<Scaleform::Render::TextureGlyph, 2>::RefCountBase();
template Scaleform::RefCountBaseNTS<Scaleform::GFx::SubImageResourceInfo, 2>::RefCountBaseNTS();
template Scaleform::RefCountBaseNTS<Scaleform::GFx::TextureGlyphData, 261>::RefCountBaseNTS();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 2>::RefCountBaseStatImpl(Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 2> const &);
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 261>::RefCountBaseStatImpl();
template Scaleform::Render::Size<unsigned long>::Size(unsigned long, unsigned long);
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::ImportData::Symbol, Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TextureGlyph, Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TextureGlyph, Scaleform::AllocatorLH<Scaleform::Render::TextureGlyph, 261>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::GFx::ImportData::Symbol, Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<Scaleform::Render::TextureGlyph, Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<Scaleform::Render::TextureGlyph, Scaleform::AllocatorLH<Scaleform::Render::TextureGlyph, 261>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::GFx::ImportData::Symbol, Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::TextureGlyph, Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Render::TextureGlyph, Scaleform::AllocatorLH<Scaleform::Render::TextureGlyph, 261>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::GFx::ImportData::Symbol, 2, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
template Scaleform::ArrayLH<Scaleform::Render::TextureGlyph, 261, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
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
template Scaleform::Ptr<Scaleform::GFx::SpriteDef>::~Ptr();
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
template Scaleform::Render::TextureGlyph & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TextureGlyph, Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template struct EmitConversion<Scaleform::AutoPtr<Scaleform::ArrayLH<Scaleform::GFx::MovieDataDef::SceneInfo, 2, Scaleform::ArrayDefaultPolicy>>, bool>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::ImageFileInfo>, Scaleform::GFx::ImageFileInfo *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::SubImageResourceInfo>, Scaleform::GFx::SubImageResourceInfo *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::JPEG::TablesHeader>, Scaleform::Render::JPEG::TablesHeader *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::ButtonDef>, Scaleform::GFx::ButtonDef *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::ConstShapeWithStyles>, Scaleform::GFx::ConstShapeWithStyles *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::FontCompactorParams>, Scaleform::GFx::FontCompactorParams *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::MorphCharacterDef>, Scaleform::GFx::MorphCharacterDef *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::SpriteDef>, Scaleform::GFx::SpriteDef *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::TextureGlyphData>, Scaleform::GFx::TextureGlyphData *>;
template Scaleform::GFx::ImageFileInfo * Scaleform::Ptr<Scaleform::GFx::ImageFileInfo>::operator->() const;
template Scaleform::GFx::SubImageResourceInfo * Scaleform::Ptr<Scaleform::GFx::SubImageResourceInfo>::operator->() const;
template Scaleform::Render::JPEG::TablesHeader * Scaleform::Ptr<Scaleform::Render::JPEG::TablesHeader>::operator->() const;
template Scaleform::GFx::ASSupport * Scaleform::Ptr<Scaleform::GFx::ASSupport>::operator->() const;
template Scaleform::GFx::ButtonDef * Scaleform::Ptr<Scaleform::GFx::ButtonDef>::operator->() const;
template Scaleform::GFx::ConstShapeWithStyles * Scaleform::Ptr<Scaleform::GFx::ConstShapeWithStyles>::operator->() const;
template Scaleform::GFx::MorphCharacterDef * Scaleform::Ptr<Scaleform::GFx::MorphCharacterDef>::operator->() const;
template Scaleform::GFx::SpriteDef * Scaleform::Ptr<Scaleform::GFx::SpriteDef>::operator->() const;
template Scaleform::GFx::SwfShapeCharacterDef * Scaleform::Ptr<Scaleform::GFx::SwfShapeCharacterDef>::operator->() const;
template Scaleform::GFx::TextureGlyphData * Scaleform::Ptr<Scaleform::GFx::TextureGlyphData>::operator->() const;
template struct Emit<void (Scaleform::GFx::MovieDataDef::LoadTaskData::*)(Scaleform::GFx::ResourceId, Scaleform::GFx::CharacterDef *), &Scaleform::GFx::MovieDataDef::LoadTaskData::AddCharacter>;
template struct Emit<void (Scaleform::GFx::MovieDataDef::SceneInfo::*)(const Scaleform::String &, unsigned long), &Scaleform::GFx::MovieDataDef::SceneInfo::AddFrameLabel>;
template void * Scaleform::AllocatorBaseLH<261>::Alloc(void const *, unsigned __int64, char const *, unsigned int);
template struct Emit<void * (Scaleform::GFx::MovieDataDef::LoadTaskData::*)(unsigned __int64), &Scaleform::GFx::MovieDataDef::LoadTaskData::AllocTagMemory>;
template void Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF>::Clear();
template void Scaleform::ConstructorMov<Scaleform::GFx::ExecuteTag *>::Construct(void *, Scaleform::GFx::ExecuteTag *const &);
template void Scaleform::ConstructorMov<Scaleform::GFx::MovieDataDef::FrameLabelInfo>::Construct(void *, Scaleform::GFx::MovieDataDef::FrameLabelInfo const &);
template void Scaleform::ConstructorMov<Scaleform::GFx::ImportData::Symbol>::Construct(void *, Scaleform::GFx::ImportData::Symbol const &);
template void Scaleform::ConstructorMov<Scaleform::Render::TextureGlyph>::Construct(void *, Scaleform::Render::TextureGlyph const &);
template void Scaleform::ConstructorMov<Scaleform::GFx::ExecuteTag *>::Destruct(Scaleform::GFx::ExecuteTag **);
template void Scaleform::ConstructorMov<Scaleform::GFx::MovieDataDef::FrameLabelInfo>::Destruct(Scaleform::GFx::MovieDataDef::FrameLabelInfo *);
template void Scaleform::ConstructorMov<Scaleform::GFx::ImportData::Symbol>::Destruct(Scaleform::GFx::ImportData::Symbol *);
template void Scaleform::ConstructorMov<Scaleform::Render::TextureGlyph>::Destruct(Scaleform::Render::TextureGlyph *);
template void Scaleform::ConstructorMov<Scaleform::GFx::ExecuteTag *>::DestructArray(Scaleform::GFx::ExecuteTag **, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::MovieDataDef::FrameLabelInfo>::DestructArray(Scaleform::GFx::MovieDataDef::FrameLabelInfo *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::ImportData::Symbol>::DestructArray(Scaleform::GFx::ImportData::Symbol *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::TextureGlyph>::DestructArray(Scaleform::Render::TextureGlyph *, unsigned __int64);
template Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF> & Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ResourceId, 261>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF>>::E(unsigned __int64);
template void Scaleform::AllocatorBaseLH<261>::Free(void *);
template void Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF>::Free();
template unsigned __int64 Scaleform::ArrayConstPolicy<32, 16, 0>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::FrameLabelInfo, Scaleform::AllocatorDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::ImportData::Symbol, Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::TextureGlyph, Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::TextureGlyph, Scaleform::AllocatorLH<Scaleform::Render::TextureGlyph, 261>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template struct Emit<const Scaleform::GFx::ExporterInfo * (Scaleform::GFx::MovieDataDef::LoadTaskData::*)() const, &Scaleform::GFx::MovieDataDef::LoadTaskData::GetExporterInfo>;
template struct Emit<unsigned int (Scaleform::GFx::MovieDataDef::LoadTaskData::*)() const, &Scaleform::GFx::MovieDataDef::LoadTaskData::GetFileAttributesA>;
template unsigned __int64 Scaleform::ArrayConstPolicy<32, 16, 0>::GetGranularity() const;
template struct Emit<Scaleform::MemoryHeap * (Scaleform::GFx::MovieDataDef::LoadTaskData::*)() const, &Scaleform::GFx::MovieDataDef::LoadTaskData::GetHeap>;
template unsigned __int64 Scaleform::ArrayConstPolicy<32, 16, 0>::GetMinCapacity() const;
template Scaleform::GFx::SwfShapeCharacterDef * Scaleform::Ptr<Scaleform::GFx::SwfShapeCharacterDef>::GetPtr() const;
template struct Emit<unsigned int (Scaleform::GFx::MovieDataDef::LoadTaskData::*)() const, &Scaleform::GFx::MovieDataDef::LoadTaskData::GetTotalFrames>;
template struct Emit<unsigned int (Scaleform::GFx::MovieDataDef::LoadTaskData::*)() const, &Scaleform::GFx::MovieDataDef::LoadTaskData::GetVersion>;
template struct Emit<bool (Scaleform::GFx::MovieDataDef::LoadTaskData::*)() const, &Scaleform::GFx::MovieDataDef::LoadTaskData::HasScenes>;
template bool Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>, Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>>::NodeHashF>::IsEmpty() const;
template bool Scaleform::GFx::LogBase<Scaleform::GFx::LoadProcess>::IsLogNotNull() const;
template bool Scaleform::ConstructorMov<Scaleform::GFx::ExecuteTag *>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::GFx::MovieDataDef::FrameLabelInfo>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::GFx::ImportData::Symbol>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::Render::TextureGlyph>::IsMovable();
template void Scaleform::GFx::LogBase<Scaleform::GFx::LoadProcess>::LogParse(char const *, ...) const;
template bool Scaleform::ArrayConstPolicy<32, 16, 0>::NeverShrinking() const;
template bool Scaleform::GFx::LogBase<Scaleform::GFx::LoadProcess>::P_IsVerboseParse() const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>>::PushBack(Scaleform::GFx::ExecuteTag *const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::ImportData::Symbol, Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::GFx::ImportData::Symbol const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TextureGlyph, Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Render::TextureGlyph const &);
template void Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo, Scaleform::AllocatorDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::GFx::MovieDataDef::FrameLabelInfo const &);
template void Scaleform::ArrayData<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>::PushBack(Scaleform::GFx::ExecuteTag *const &);
template void Scaleform::ArrayData<Scaleform::GFx::ImportData::Symbol, Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::GFx::ImportData::Symbol const &);
template void Scaleform::ArrayData<Scaleform::Render::TextureGlyph, Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Render::TextureGlyph const &);
template void Scaleform::ArrayDataDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo, Scaleform::AllocatorDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::GFx::MovieDataDef::FrameLabelInfo const &);
template void * Scaleform::AllocatorBaseLH<261>::Realloc(void *, unsigned __int64, char const *, unsigned int);
template void Scaleform::ArrayDataBase<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::FrameLabelInfo, Scaleform::AllocatorDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::ImportData::Symbol, Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::TextureGlyph, Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::TextureGlyph, Scaleform::AllocatorLH<Scaleform::Render::TextureGlyph, 261>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::FrameLabelInfo, Scaleform::AllocatorDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::ImportData::Symbol, Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::TextureGlyph, Scaleform::AllocatorGH<Scaleform::Render::TextureGlyph, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::TextureGlyph, Scaleform::AllocatorLH<Scaleform::Render::TextureGlyph, 261>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayConstPolicy<32, 16, 0>::SetCapacity(unsigned __int64);
template struct Emit<void (Scaleform::GFx::MovieDataDef::LoadTaskData::*)(unsigned int), &Scaleform::GFx::MovieDataDef::LoadTaskData::SetFileAttributesA>;
template void Scaleform::Render::Rect<unsigned long>::SetRect(Scaleform::Render::Rect<unsigned long> const &);
template void Scaleform::Render::Size<unsigned long>::SetSize(unsigned long, unsigned long);
template struct Emit<void (Scaleform::GFx::LoadProcess::*)(Scaleform::GFx::ExecuteTag *), &Scaleform::GFx::LoadProcess::AddExecuteTag>;
template struct Emit<void (Scaleform::GFx::LoadProcess::*)(const Scaleform::String &, Scaleform::GFx::LogState *), &Scaleform::GFx::LoadProcess::AddFrameName>;
template struct Emit<void (Scaleform::GFx::LoadProcess::*)(Scaleform::GFx::ResourceId, Scaleform::GFx::ExecuteTag *), &Scaleform::GFx::LoadProcess::AddInitAction>;
template struct Emit<Scaleform::GFx::ResourceHandle (Scaleform::GFx::LoadProcess::*)(Scaleform::GFx::ResourceId), &Scaleform::GFx::LoadProcess::AddNewResourceHandle>;
template struct Emit<void (Scaleform::GFx::LoadProcess::*)(Scaleform::GFx::ResourceId, Scaleform::GFx::Resource *), &Scaleform::GFx::LoadProcess::AddResource>;
template struct Emit<void (Scaleform::GFx::LoadProcess::*)(const Scaleform::String &, unsigned int), &Scaleform::GFx::LoadProcess::AddScene>;
template struct Emit<void * (Scaleform::GFx::LoadProcess::*)(unsigned __int64), &Scaleform::GFx::LoadProcess::AllocTagMemory>;
template struct Emit<bool (Scaleform::GFx::Stream::*)(), &Scaleform::GFx::Stream::EnsureBufferSize1>;
template struct Emit<void (Scaleform::GFx::LoadProcess::*)(const Scaleform::String &, Scaleform::GFx::ResourceId, const Scaleform::GFx::ResourceHandle &), &Scaleform::GFx::LoadProcess::ExportResource>;
template struct Emit<Scaleform::GFx::MovieDataDef * (Scaleform::GFx::LoadProcess::*)() const, &Scaleform::GFx::LoadProcess::GetDataDef_Unsafe>;
template struct Emit<const Scaleform::GFx::ExporterInfo * (Scaleform::GFx::LoadProcess::*)() const, &Scaleform::GFx::LoadProcess::GetExporterInfo>;
template struct Emit<unsigned int (Scaleform::GFx::LoadProcess::*)() const, &Scaleform::GFx::LoadProcess::GetFileAttributesA>;
template struct Emit<Scaleform::Render::Font * (Scaleform::GFx::LoadProcess::*)(Scaleform::GFx::ResourceId), &Scaleform::GFx::LoadProcess::GetFontData>;
template struct Emit<Scaleform::Render::JPEG::TablesHeader * (Scaleform::GFx::LoadProcess::*)() const, &Scaleform::GFx::LoadProcess::GetJpegHeader>;
template struct Emit<Scaleform::MemoryHeap * (Scaleform::GFx::LoadProcess::*)() const, &Scaleform::GFx::LoadProcess::GetLoadHeap>;
template struct Emit<Scaleform::GFx::LoadStates * (Scaleform::GFx::LoadProcess::*)() const, &Scaleform::GFx::LoadProcess::GetLoadStates>;
template struct Emit<unsigned int (Scaleform::GFx::LoadProcess::*)() const, &Scaleform::GFx::LoadProcess::GetLoadingFrame>;
template struct Emit<Scaleform::Log * (Scaleform::GFx::LoadProcess::*)() const, &Scaleform::GFx::LoadProcess::GetLog>;
template struct Emit<Scaleform::GFx::LogState * (Scaleform::GFx::LoadProcess::*)() const, &Scaleform::GFx::LoadProcess::GetLogState>;
template struct Emit<bool (Scaleform::GFx::LoadProcess::*)(Scaleform::GFx::ResourceHandle *, Scaleform::GFx::ResourceId) const, &Scaleform::GFx::LoadProcess::GetResourceHandle>;
template struct Emit<Scaleform::GFx::MovieDataDef::SceneInfo * (Scaleform::GFx::LoadProcess::*)(unsigned __int64), &Scaleform::GFx::LoadProcess::GetScene>;
template struct Emit<Scaleform::GFx::Stream * (Scaleform::GFx::LoadProcess::*)(), &Scaleform::GFx::LoadProcess::GetStream>;
template struct Emit<int (Scaleform::GFx::LoadProcess::*)(), &Scaleform::GFx::LoadProcess::GetTagEndPosition>;
template struct Emit<unsigned int (Scaleform::GFx::LoadProcess::*)() const, &Scaleform::GFx::LoadProcess::GetTotalFrames>;
template struct Emit<Scaleform::File * (Scaleform::GFx::LoadProcess::*)(), &Scaleform::GFx::LoadProcess::GetUnderlyingFile>;
template struct Emit<Scaleform::File * (Scaleform::GFx::Stream::*)(), &Scaleform::GFx::Stream::GetUnderlyingFile>;
template struct Emit<unsigned int (Scaleform::GFx::LoadProcess::*)() const, &Scaleform::GFx::LoadProcess::GetVersion>;
template struct Emit<bool (Scaleform::GFx::LoadProcess::*)() const, &Scaleform::GFx::LoadProcess::HasScenes>;
template struct Emit<bool (Scaleform::GFx::LoadProcess::*)() const, &Scaleform::GFx::LoadProcess::IsLoadingImageData>;
template struct Emit<bool (Scaleform::GFx::LoadProcess::*)() const, &Scaleform::GFx::LoadProcess::IsVerboseParse>;
template struct Emit<void (Scaleform::GFx::Stream::*)(const Scaleform::Render::Rect<float> &), &Scaleform::GFx::Stream::LogParseClass>;
template struct Emit<void (Scaleform::GFx::Stream::*)(), &Scaleform::GFx::Stream::LogTagBytes>;
template struct Emit<unsigned short (Scaleform::GFx::LoadProcess::*)(), &Scaleform::GFx::LoadProcess::ReadU16>;
template struct Emit<unsigned char (Scaleform::GFx::LoadProcess::*)(), &Scaleform::GFx::LoadProcess::ReadU8>;
template struct Emit<unsigned char (Scaleform::GFx::Stream::*)(), &Scaleform::GFx::Stream::ReadU8>;
template struct Emit<void (Scaleform::GFx::LoadProcess::*)(unsigned int), &Scaleform::GFx::LoadProcess::SetFileAttributesA>;
template struct Emit<void (Scaleform::GFx::LoadProcess::*)(Scaleform::Render::JPEG::TablesHeader *), &Scaleform::GFx::LoadProcess::SetJpegHeader>;
template struct Emit<void (Scaleform::GFx::LoadProcess::*)(unsigned char *, unsigned int), &Scaleform::GFx::LoadProcess::SetMetadata>;
template struct Emit<int (Scaleform::GFx::LoadProcess::*)(), &Scaleform::GFx::LoadProcess::Tell>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, Scaleform::MemoryHeap * a0, const Scaleform::String & a1, unsigned long a2) { ::new (p) Scaleform::GFx::MovieDataDef::FrameLabelInfo(a0, a1, a2); }
void EmitCall2(void *p) { ::new (p) Scaleform::GFx::FontPackParams::TextureConfig(); }
#pragma inline_depth()
