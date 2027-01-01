// The inline functions and templates of headers that the original's compiler wrote out for GFx_ImageSupport.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) MemoryBufferZlibImage; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ZlibImageSource; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MemoryBufferImage; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) ImageCreateArgs; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ImageScanlineBufferImpl; } }

#include "scaleform/gfx/gfx_imagesupport.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/imagefiles/render_imagefileutil.h"
#include "scaleform/render/render_image.h"

template void Scaleform::Alg::Swap<Scaleform::Render::ImageScanlineBuffer<2048> *>(Scaleform::Render::ImageScanlineBuffer<2048> *&, Scaleform::Render::ImageScanlineBuffer<2048> *&);
template Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase>::Ptr(Scaleform::GFx::ZlibSupportBase *);
template Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorLH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayLH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
template unsigned char const & Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
