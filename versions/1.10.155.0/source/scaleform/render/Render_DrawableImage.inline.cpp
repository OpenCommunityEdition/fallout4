// The inline functions and templates of headers that the original's compiler wrote out for Render_DrawableImage.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { namespace ContextImpl { class __declspec(dllexport) ContextCaptureNotify; } } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_ApplyFilter; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_Clear; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_ColorTransform; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_Compare; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_CopyChannel; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_CopyPixels; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_CreateTexture; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_Draw; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_FillRect; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_FloodFill; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_GetColorBoundsRect; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_GetPixel32; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_GetPixels; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_Histogram; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_HitTest; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_Merge; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_Noise; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_PaletteMap; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_PerlinNoise; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_PixelDissolve; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_Scroll; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_SetPixel32; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_SetPixels; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_SourceRect; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) DICommand_Threshold; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) Interfaces; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) DrawableImage; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) DrawableImageContext; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) HAL; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Fence; } }
namespace Scaleform { namespace Render { namespace ContextImpl { class __declspec(dllexport) Context; } } }

#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_buffer.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_drawableimage.h"
#include "scaleform/render/render_drawableimage.local.h"
#include "scaleform/render/render_drawableimage_queue.h"
#include "scaleform/render/render_filters.h"
#include "scaleform/render/render_hal.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_shapedatafloatmp.h"
#include "scaleform/render/render_sync.h"
#include "scaleform/render/render_threadcommandqueue.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/render_types2d.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template Scaleform::Ptr<Scaleform::Render::ImageBase>::Ptr(Scaleform::Ptr<Scaleform::Render::ImageBase> &);
template struct EmitConversion<Scaleform::Render::Rect<long>, Scaleform::Render::Rect<int>>;
template struct EmitConversion<Scaleform::Render::Size<unsigned long>, Scaleform::Render::Size<long>>;
template bool Scaleform::Render::DICommandQueue::AddCommand<Scaleform::Render::DICommand_ColorTransform>(Scaleform::Render::DICommand_ColorTransform const &);
template bool Scaleform::Render::DICommandQueue::AddCommand<Scaleform::Render::DICommand_Threshold>(Scaleform::Render::DICommand_Threshold const &);
template Scaleform::Render::DICommand_ApplyFilter * Scaleform::Construct<Scaleform::Render::DICommand_ApplyFilter>(void *, Scaleform::Render::DICommand_ApplyFilter const &);
template Scaleform::Render::DICommand_Clear * Scaleform::Construct<Scaleform::Render::DICommand_Clear>(void *, Scaleform::Render::DICommand_Clear const &);
template Scaleform::Render::DICommand_ColorTransform * Scaleform::Construct<Scaleform::Render::DICommand_ColorTransform>(void *, Scaleform::Render::DICommand_ColorTransform const &);
template Scaleform::Render::DICommand_Compare * Scaleform::Construct<Scaleform::Render::DICommand_Compare>(void *, Scaleform::Render::DICommand_Compare const &);
template Scaleform::Render::DICommand_CopyChannel * Scaleform::Construct<Scaleform::Render::DICommand_CopyChannel>(void *, Scaleform::Render::DICommand_CopyChannel const &);
template Scaleform::Render::DICommand_CopyPixels * Scaleform::Construct<Scaleform::Render::DICommand_CopyPixels>(void *, Scaleform::Render::DICommand_CopyPixels const &);
template Scaleform::Render::DICommand_CreateTexture * Scaleform::Construct<Scaleform::Render::DICommand_CreateTexture>(void *, Scaleform::Render::DICommand_CreateTexture const &);
template Scaleform::Render::DICommand_Draw * Scaleform::Construct<Scaleform::Render::DICommand_Draw>(void *, Scaleform::Render::DICommand_Draw const &);
template Scaleform::Render::DICommand_FillRect * Scaleform::Construct<Scaleform::Render::DICommand_FillRect>(void *, Scaleform::Render::DICommand_FillRect const &);
template Scaleform::Render::DICommand_FloodFill * Scaleform::Construct<Scaleform::Render::DICommand_FloodFill>(void *, Scaleform::Render::DICommand_FloodFill const &);
template Scaleform::Render::DICommand_GetColorBoundsRect * Scaleform::Construct<Scaleform::Render::DICommand_GetColorBoundsRect>(void *, Scaleform::Render::DICommand_GetColorBoundsRect const &);
template Scaleform::Render::DICommand_GetPixel32 * Scaleform::Construct<Scaleform::Render::DICommand_GetPixel32>(void *, Scaleform::Render::DICommand_GetPixel32 const &);
template Scaleform::Render::DICommand_GetPixels * Scaleform::Construct<Scaleform::Render::DICommand_GetPixels>(void *, Scaleform::Render::DICommand_GetPixels const &);
template Scaleform::Render::DICommand_Histogram * Scaleform::Construct<Scaleform::Render::DICommand_Histogram>(void *, Scaleform::Render::DICommand_Histogram const &);
template Scaleform::Render::DICommand_HitTest * Scaleform::Construct<Scaleform::Render::DICommand_HitTest>(void *, Scaleform::Render::DICommand_HitTest const &);
template Scaleform::Render::DICommand_Merge * Scaleform::Construct<Scaleform::Render::DICommand_Merge>(void *, Scaleform::Render::DICommand_Merge const &);
template Scaleform::Render::DICommand_Noise * Scaleform::Construct<Scaleform::Render::DICommand_Noise>(void *, Scaleform::Render::DICommand_Noise const &);
template Scaleform::Render::DICommand_PaletteMap * Scaleform::Construct<Scaleform::Render::DICommand_PaletteMap>(void *, Scaleform::Render::DICommand_PaletteMap const &);
template Scaleform::Render::DICommand_PerlinNoise * Scaleform::Construct<Scaleform::Render::DICommand_PerlinNoise>(void *, Scaleform::Render::DICommand_PerlinNoise const &);
template Scaleform::Render::DICommand_PixelDissolve * Scaleform::Construct<Scaleform::Render::DICommand_PixelDissolve>(void *, Scaleform::Render::DICommand_PixelDissolve const &);
template Scaleform::Render::DICommand_Scroll * Scaleform::Construct<Scaleform::Render::DICommand_Scroll>(void *, Scaleform::Render::DICommand_Scroll const &);
template Scaleform::Render::DICommand_SetPixel32 * Scaleform::Construct<Scaleform::Render::DICommand_SetPixel32>(void *, Scaleform::Render::DICommand_SetPixel32 const &);
template Scaleform::Render::DICommand_SetPixels * Scaleform::Construct<Scaleform::Render::DICommand_SetPixels>(void *, Scaleform::Render::DICommand_SetPixels const &);
template Scaleform::Render::DICommand_Threshold * Scaleform::Construct<Scaleform::Render::DICommand_Threshold>(void *, Scaleform::Render::DICommand_Threshold const &);
template unsigned long const Scaleform::Alg::UpperPowerOfTwo<unsigned long>(unsigned long);
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TreeRoot *, Scaleform::AllocatorLH<Scaleform::Render::TreeRoot *, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<Scaleform::Render::TreeRoot *, Scaleform::AllocatorLH<Scaleform::Render::TreeRoot *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::TreeRoot *, Scaleform::AllocatorLH<Scaleform::Render::TreeRoot *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::Render::TreeRoot *, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Clear, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Clear, Scaleform::Render::DICommand> const &);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Clear, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DrawableImage *);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_CreateTexture, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_CreateTexture, Scaleform::Render::DICommand> const &);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_CreateTexture, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DrawableImage *);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Draw, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Draw, Scaleform::Render::DICommand> const &);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Draw, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DrawableImage *);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_FillRect, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_FillRect, Scaleform::Render::DICommand> const &);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_FillRect, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DrawableImage *);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_FloodFill, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_FloodFill, Scaleform::Render::DICommand> const &);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_FloodFill, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DrawableImage *);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetColorBoundsRect, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetColorBoundsRect, Scaleform::Render::DICommand> const &);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetColorBoundsRect, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DrawableImage *);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetPixel32, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetPixel32, Scaleform::Render::DICommand> const &);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetPixel32, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DrawableImage *);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetPixels, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetPixels, Scaleform::Render::DICommand> const &);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetPixels, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DrawableImage *);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Histogram, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Histogram, Scaleform::Render::DICommand> const &);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Histogram, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DrawableImage *);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_HitTest, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_HitTest, Scaleform::Render::DICommand> const &);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_HitTest, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DrawableImage *);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Noise, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Noise, Scaleform::Render::DICommand> const &);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Noise, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DrawableImage *);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_PerlinNoise, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_PerlinNoise, Scaleform::Render::DICommand> const &);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_PerlinNoise, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DrawableImage *);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_PixelDissolve, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_PixelDissolve, Scaleform::Render::DICommand> const &);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_PixelDissolve, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DrawableImage *);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixel32, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixel32, Scaleform::Render::DICommand> const &);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixel32, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DrawableImage *);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixels, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixels, Scaleform::Render::DICommand> const &);
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixels, Scaleform::Render::DICommand>::DICommandImpl(Scaleform::Render::DrawableImage *);
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>::DICommand_SourceRectImpl(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter> const &);
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>::DICommand_SourceRectImpl(Scaleform::Render::DrawableImage *, Scaleform::Render::DrawableImage *, Scaleform::Render::Rect<long> const &, Scaleform::Render::Point<long> const &);
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>::DICommand_SourceRectImpl(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform> const &);
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>::DICommand_SourceRectImpl(Scaleform::Render::DrawableImage *, Scaleform::Render::DrawableImage *, Scaleform::Render::Rect<long> const &, Scaleform::Render::Point<long> const &);
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>::DICommand_SourceRectImpl(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare> const &);
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>::DICommand_SourceRectImpl(Scaleform::Render::DrawableImage *, Scaleform::Render::DrawableImage *, Scaleform::Render::Rect<long> const &, Scaleform::Render::Point<long> const &);
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>::DICommand_SourceRectImpl(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel> const &);
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>::DICommand_SourceRectImpl(Scaleform::Render::DrawableImage *, Scaleform::Render::DrawableImage *, Scaleform::Render::Rect<long> const &, Scaleform::Render::Point<long> const &);
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>::DICommand_SourceRectImpl(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels> const &);
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>::DICommand_SourceRectImpl(Scaleform::Render::DrawableImage *, Scaleform::Render::DrawableImage *, Scaleform::Render::Rect<long> const &, Scaleform::Render::Point<long> const &);
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>::DICommand_SourceRectImpl(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge> const &);
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>::DICommand_SourceRectImpl(Scaleform::Render::DrawableImage *, Scaleform::Render::DrawableImage *, Scaleform::Render::Rect<long> const &, Scaleform::Render::Point<long> const &);
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>::DICommand_SourceRectImpl(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap> const &);
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>::DICommand_SourceRectImpl(Scaleform::Render::DrawableImage *, Scaleform::Render::DrawableImage *, Scaleform::Render::Rect<long> const &, Scaleform::Render::Point<long> const &);
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>::DICommand_SourceRectImpl(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll> const &);
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>::DICommand_SourceRectImpl(Scaleform::Render::DrawableImage *, Scaleform::Render::DrawableImage *, Scaleform::Render::Rect<long> const &, Scaleform::Render::Point<long> const &);
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>::DICommand_SourceRectImpl(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold> const &);
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>::DICommand_SourceRectImpl(Scaleform::Render::DrawableImage *, Scaleform::Render::DrawableImage *, Scaleform::Render::Rect<long> const &, Scaleform::Render::Point<long> const &);
template Scaleform::Render::Point<long>::Point(Scaleform::Render::Point<long> const &);
template Scaleform::Render::Point<long>::Point(long);
template Scaleform::Ptr<Scaleform::Render::DICommandQueue>::Ptr(Scaleform::Render::DICommandQueue *);
template Scaleform::Ptr<Scaleform::Render::DICommandQueue>::Ptr();
template Scaleform::Ptr<Scaleform::Render::DestroyDrawableImageThreadCommand>::Ptr(Scaleform::Render::DestroyDrawableImageThreadCommand &);
template Scaleform::Ptr<Scaleform::Render::DrawableImage>::Ptr(Scaleform::Ptr<Scaleform::Render::DrawableImage> const &);
template Scaleform::Ptr<Scaleform::Render::DrawableImage>::Ptr(Scaleform::Render::DrawableImage *);
template Scaleform::Ptr<Scaleform::Render::DrawableImageContext>::Ptr();
template Scaleform::Ptr<Scaleform::Render::Fence>::Ptr(Scaleform::Render::Fence *);
template Scaleform::Ptr<Scaleform::Render::Fence>::Ptr();
template Scaleform::Ptr<Scaleform::Render::Filter>::Ptr(Scaleform::Ptr<Scaleform::Render::Filter> const &);
template Scaleform::Ptr<Scaleform::Render::Filter>::Ptr(Scaleform::Render::Filter *);
template Scaleform::Ptr<Scaleform::Render::ImageBase>::Ptr(Scaleform::Render::ImageBase *);
template Scaleform::Ptr<Scaleform::Render::ShapeDataFloatMP>::Ptr(Scaleform::Render::ShapeDataFloatMP &);
template Scaleform::Ptr<Scaleform::Render::TreeRoot>::Ptr(Scaleform::Render::TreeRoot &);
template Scaleform::Render::Rect<int>::Rect(int, int, int, int);
template Scaleform::Render::Rect<long>::Rect(Scaleform::Render::Rect<long> const &);
template Scaleform::Render::Rect<long>::Rect(Scaleform::Render::Size<long> const &);
template Scaleform::RefCountBase<Scaleform::Render::DrawableImageContext, 2>::RefCountBase();
template Scaleform::Render::Size<float>::Size(Scaleform::Render::Size<float> const &);
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TreeRoot *, Scaleform::AllocatorLH<Scaleform::Render::TreeRoot *, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::Render::TreeRoot *, Scaleform::AllocatorLH<Scaleform::Render::TreeRoot *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::TreeRoot *, Scaleform::AllocatorLH<Scaleform::Render::TreeRoot *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::Render::TreeRoot *, 2, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Clear, Scaleform::Render::DICommand>::~DICommandImpl();
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_CreateTexture, Scaleform::Render::DICommand>::~DICommandImpl();
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Draw, Scaleform::Render::DICommand>::~DICommandImpl();
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_FillRect, Scaleform::Render::DICommand>::~DICommandImpl();
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_FloodFill, Scaleform::Render::DICommand>::~DICommandImpl();
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetColorBoundsRect, Scaleform::Render::DICommand>::~DICommandImpl();
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetPixel32, Scaleform::Render::DICommand>::~DICommandImpl();
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetPixels, Scaleform::Render::DICommand>::~DICommandImpl();
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Histogram, Scaleform::Render::DICommand>::~DICommandImpl();
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_HitTest, Scaleform::Render::DICommand>::~DICommandImpl();
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Noise, Scaleform::Render::DICommand>::~DICommandImpl();
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_PerlinNoise, Scaleform::Render::DICommand>::~DICommandImpl();
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_PixelDissolve, Scaleform::Render::DICommand>::~DICommandImpl();
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixel32, Scaleform::Render::DICommand>::~DICommandImpl();
template Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixels, Scaleform::Render::DICommand>::~DICommandImpl();
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>::~DICommand_SourceRectImpl();
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>::~DICommand_SourceRectImpl();
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>::~DICommand_SourceRectImpl();
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>::~DICommand_SourceRectImpl();
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>::~DICommand_SourceRectImpl();
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>::~DICommand_SourceRectImpl();
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>::~DICommand_SourceRectImpl();
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>::~DICommand_SourceRectImpl();
template Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>::~DICommand_SourceRectImpl();
template Scaleform::Ptr<Scaleform::Render::DICommandQueue>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::DestroyDrawableImageThreadCommand>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::DrawableImage>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::Fence>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::ShapeDataFloatMP>::~Ptr();
template Scaleform::RefCountBase<Scaleform::Render::DrawableImageContext, 2>::~RefCountBase();
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 71>::operator new(unsigned __int64);
template Scaleform::Ptr<Scaleform::Render::DICommandQueue> const & Scaleform::Ptr<Scaleform::Render::DICommandQueue>::operator=(Scaleform::Render::DICommandQueue &);
template Scaleform::Ptr<Scaleform::Render::DICommandQueue> const & Scaleform::Ptr<Scaleform::Render::DICommandQueue>::operator=(Scaleform::Ptr<Scaleform::Render::DICommandQueue> const &);
template Scaleform::Ptr<Scaleform::Render::DrawableImage> const & Scaleform::Ptr<Scaleform::Render::DrawableImage>::operator=(Scaleform::Ptr<Scaleform::Render::DrawableImage> const &);
template Scaleform::Ptr<Scaleform::Render::DrawableImage> const & Scaleform::Ptr<Scaleform::Render::DrawableImage>::operator=(Scaleform::Render::DrawableImage *);
template Scaleform::Ptr<Scaleform::Render::DrawableImageContext> const & Scaleform::Ptr<Scaleform::Render::DrawableImageContext>::operator=(Scaleform::Render::DrawableImageContext *);
template Scaleform::Render::Size<float> const & Scaleform::Render::Size<float>::operator=(Scaleform::Render::Size<float> const &);
template bool Scaleform::Ptr<Scaleform::Render::DrawableImage>::operator==(Scaleform::Ptr<Scaleform::Render::DrawableImage> const &) const;
template bool Scaleform::Ptr<Scaleform::Render::Fence>::operator!=(Scaleform::Render::Fence *) const;
template bool Scaleform::Ptr<Scaleform::Render::RenderTarget>::operator!=(Scaleform::Render::RenderTarget *) const;
template Scaleform::Render::TreeRoot *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TreeRoot *, Scaleform::AllocatorLH<Scaleform::Render::TreeRoot *, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::DICommandQueue>, Scaleform::Render::DICommandQueue *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::DestroyDrawableImageThreadCommand>, Scaleform::Render::DestroyDrawableImageThreadCommand *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::DrawableImage>, Scaleform::Render::DrawableImage *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::Fence>, Scaleform::Render::Fence *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::ShapeDataFloatMP>, Scaleform::Render::ShapeDataFloatMP *>;
template Scaleform::Render::DICommandQueue * Scaleform::Ptr<Scaleform::Render::DICommandQueue>::operator->() const;
template Scaleform::Render::DrawableImage * Scaleform::Ptr<Scaleform::Render::DrawableImage>::operator->() const;
template Scaleform::Render::Fence * Scaleform::Ptr<Scaleform::Render::Fence>::operator->() const;
template Scaleform::Render::ShapeDataFloatMP * Scaleform::Ptr<Scaleform::Render::ShapeDataFloatMP>::operator->() const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TreeRoot *, Scaleform::AllocatorLH<Scaleform::Render::TreeRoot *, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::Ptr<Scaleform::Render::DICommandQueue>::Clear();
template void Scaleform::Ptr<Scaleform::Render::ImageBase>::Clear();
template void Scaleform::ConstructorMov<Scaleform::Render::TreeRoot *>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::TreeRoot *>::Construct(void *, Scaleform::Render::TreeRoot *const &);
template void Scaleform::ConstructorMov<Scaleform::Render::TreeRoot *>::ConstructArray(void *, unsigned __int64);
template bool Scaleform::Render::Rect<long>::Contains(Scaleform::Render::Rect<long> const &) const;
template bool Scaleform::Render::Rect<long>::Contains(long, long) const;
template void Scaleform::ConstructorMov<Scaleform::Render::TreeRoot *>::Destruct(Scaleform::Render::TreeRoot **);
template void Scaleform::ConstructorMov<Scaleform::Render::TreeRoot *>::DestructArray(Scaleform::Render::TreeRoot **, unsigned __int64);
template void Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>::ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, Scaleform::Render::Matrix2x4<float> const *) const;
template void Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>::ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, Scaleform::Render::Matrix2x4<float> const *) const;
template void Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>::ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, Scaleform::Render::Matrix2x4<float> const *) const;
template void Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>::ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, Scaleform::Render::Matrix2x4<float> const *) const;
template void Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>::ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, Scaleform::Render::Matrix2x4<float> const *) const;
template void Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>::ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, Scaleform::Render::Matrix2x4<float> const *) const;
template void Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>::ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, Scaleform::Render::Matrix2x4<float> const *) const;
template void Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>::ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, Scaleform::Render::Matrix2x4<float> const *) const;
template void Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>::ExecuteHWCopyAction(Scaleform::Render::DICommandContext &, Scaleform::Render::Texture **, Scaleform::Render::Matrix2x4<float> const *) const;
template void Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>::ExecuteHWGetImages(Scaleform::Render::DrawableImage **, Scaleform::Render::Size<float> *) const;
template void Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>::ExecuteHWGetImages(Scaleform::Render::DrawableImage **, Scaleform::Render::Size<float> *) const;
template void Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>::ExecuteHWGetImages(Scaleform::Render::DrawableImage **, Scaleform::Render::Size<float> *) const;
template void Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>::ExecuteHWGetImages(Scaleform::Render::DrawableImage **, Scaleform::Render::Size<float> *) const;
template void Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>::ExecuteHWGetImages(Scaleform::Render::DrawableImage **, Scaleform::Render::Size<float> *) const;
template void Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>::ExecuteHWGetImages(Scaleform::Render::DrawableImage **, Scaleform::Render::Size<float> *) const;
template void Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>::ExecuteHWGetImages(Scaleform::Render::DrawableImage **, Scaleform::Render::Size<float> *) const;
template void Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>::ExecuteHWGetImages(Scaleform::Render::DrawableImage **, Scaleform::Render::Size<float> *) const;
template void Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>::ExecuteHWGetImages(Scaleform::Render::DrawableImage **, Scaleform::Render::Size<float> *) const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::TreeRoot *, Scaleform::AllocatorLH<Scaleform::Render::TreeRoot *, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template bool Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>::GetRequireSourceRead() const;
template bool Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>::GetRequireSourceRead() const;
template bool Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>::GetRequireSourceRead() const;
template bool Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>::GetRequireSourceRead() const;
template bool Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>::GetRequireSourceRead() const;
template bool Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>::GetRequireSourceRead() const;
template bool Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>::GetRequireSourceRead() const;
template bool Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>::GetRequireSourceRead() const;
template bool Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>::GetRequireSourceRead() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TreeRoot *, Scaleform::AllocatorLH<Scaleform::Render::TreeRoot *, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned int Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Clear, Scaleform::Render::DICommand>::GetSize() const;
template unsigned int Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_CreateTexture, Scaleform::Render::DICommand>::GetSize() const;
template unsigned int Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Draw, Scaleform::Render::DICommand>::GetSize() const;
template unsigned int Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_FillRect, Scaleform::Render::DICommand>::GetSize() const;
template unsigned int Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_FloodFill, Scaleform::Render::DICommand>::GetSize() const;
template unsigned int Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetColorBoundsRect, Scaleform::Render::DICommand>::GetSize() const;
template unsigned int Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetPixel32, Scaleform::Render::DICommand>::GetSize() const;
template unsigned int Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_GetPixels, Scaleform::Render::DICommand>::GetSize() const;
template unsigned int Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Histogram, Scaleform::Render::DICommand>::GetSize() const;
template unsigned int Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_HitTest, Scaleform::Render::DICommand>::GetSize() const;
template unsigned int Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Noise, Scaleform::Render::DICommand>::GetSize() const;
template unsigned int Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_PerlinNoise, Scaleform::Render::DICommand>::GetSize() const;
template unsigned int Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_PixelDissolve, Scaleform::Render::DICommand>::GetSize() const;
template unsigned int Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixel32, Scaleform::Render::DICommand>::GetSize() const;
template unsigned int Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixels, Scaleform::Render::DICommand>::GetSize() const;
template unsigned int Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>::GetSize() const;
template unsigned int Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>::GetSize() const;
template unsigned int Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>::GetSize() const;
template unsigned int Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>::GetSize() const;
template unsigned int Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>::GetSize() const;
template unsigned int Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>::GetSize() const;
template unsigned int Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>::GetSize() const;
template unsigned int Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>::GetSize() const;
template unsigned int Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>::GetSize() const;
template bool Scaleform::Render::Rect<long>::IntersectRect(Scaleform::Render::Rect<long> *, Scaleform::Render::Rect<long> const &) const;
template bool Scaleform::Render::Rect<long>::Intersects(Scaleform::Render::Rect<long> const &) const;
template bool Scaleform::ConstructorMov<Scaleform::Render::TreeRoot *>::IsMovable();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TreeRoot *, Scaleform::AllocatorLH<Scaleform::Render::TreeRoot *, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Render::TreeRoot *const &);
template void Scaleform::ArrayData<Scaleform::Render::TreeRoot *, Scaleform::AllocatorLH<Scaleform::Render::TreeRoot *, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Render::TreeRoot *const &);
template void Scaleform::ArrayDataBase<Scaleform::Render::TreeRoot *, Scaleform::AllocatorLH<Scaleform::Render::TreeRoot *, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::TreeRoot *, Scaleform::AllocatorLH<Scaleform::Render::TreeRoot *, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::TreeRoot *, Scaleform::AllocatorLH<Scaleform::Render::TreeRoot *, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::Render::Size<unsigned long>::SetHeight(unsigned long);
template void Scaleform::Render::Point<long>::SetPoint(long);
template void Scaleform::Render::Rect<long>::SetRect(Scaleform::Render::Size<long> const &);
template void Scaleform::Render::Size<float>::SetSize(Scaleform::Render::Size<float> const &);
template void Scaleform::Render::Size<unsigned long>::SetWidth(unsigned long);
template Scaleform::Render::Point<long> Scaleform::Render::Rect<long>::TopLeft() const;
