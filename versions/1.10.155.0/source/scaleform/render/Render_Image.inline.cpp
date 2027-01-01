// The inline functions and templates of headers that the original's compiler wrote out for Render_Image.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { struct __declspec(dllexport) ImagePlane; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RawImage; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) SubImage; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TextureImage; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TextureManagerLocks; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ImageSwizzler; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ImageUpdateSync; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Palette; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TextureManager; } }
namespace Scaleform { struct __declspec(dllexport) AtomicOpsRaw_8ByteImpl; }
namespace Scaleform { namespace Render { class __declspec(dllexport) ImageData; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ImageBase; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Texture; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) ImageCreateArgs; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ImageUpdate; } }
namespace Scaleform { class __declspec(dllexport) File; }
namespace Scaleform { namespace Render { class __declspec(dllexport) MappedTextureBase; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Color; } }

#include <new>
#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_texturecache.h"
#include "scaleform/render/render_threadcommandqueue.h"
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

template unsigned long const Scaleform::Alg::Max<unsigned long>(unsigned long, unsigned long);
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TextureFormat *, Scaleform::AllocatorLH<Scaleform::Render::TextureFormat *, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<unsigned __int64, Scaleform::AllocatorLH<unsigned __int64, 72>, Scaleform::ArrayConstPolicy<4, 4, 0>>>::ArrayBase();
template Scaleform::ArrayConstPolicy<4, 4, 0>::ArrayConstPolicy();
template Scaleform::ArrayData<Scaleform::Render::TextureFormat *, Scaleform::AllocatorLH<Scaleform::Render::TextureFormat *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<unsigned __int64, Scaleform::AllocatorLH<unsigned __int64, 72>, Scaleform::ArrayConstPolicy<4, 4, 0>>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::TextureFormat *, Scaleform::AllocatorLH<Scaleform::Render::TextureFormat *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<unsigned __int64, Scaleform::AllocatorLH<unsigned __int64, 72>, Scaleform::ArrayConstPolicy<4, 4, 0>>::ArrayDataBase();
template Scaleform::ArrayLH<Scaleform::Render::TextureFormat *, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayLH<unsigned __int64, 72, Scaleform::ArrayConstPolicy<4, 4, 0>>::ArrayLH();
template Scaleform::List<Scaleform::Render::DepthStencilSurface, Scaleform::Render::DepthStencilSurface>::List();
template Scaleform::List<Scaleform::Render::Texture, Scaleform::Render::Texture>::List();
template Scaleform::Ptr<Scaleform::Render::Image>::Ptr(Scaleform::Render::Image *);
template Scaleform::Ptr<Scaleform::Render::RawImage>::Ptr();
template Scaleform::Ptr<Scaleform::Render::Texture>::Ptr(Scaleform::Render::Texture &);
template Scaleform::Ptr<Scaleform::Render::TextureCache>::Ptr(Scaleform::Render::TextureCache *);
template Scaleform::Ptr<Scaleform::Render::TextureManagerLocks>::Ptr(Scaleform::Render::TextureManagerLocks *);
template Scaleform::Render::Rect<unsigned long>::Rect(Scaleform::Render::Rect<unsigned long> const &);
template Scaleform::Render::Rect<unsigned long>::Rect(Scaleform::Render::Size<unsigned long> const &);
template Scaleform::RefCountBase<Scaleform::Render::ImageUpdate, 2>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::TextureManager, 72>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::TextureManagerLocks, 72>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::ThreadCommand, 2>::RefCountBase();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 72>::RefCountBaseStatImpl();
template Scaleform::Render::Size<unsigned long>::Size(Scaleform::Render::Size<unsigned long> const &);
template Scaleform::Render::Size<unsigned long>::Size(unsigned long);
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TextureFormat *, Scaleform::AllocatorLH<Scaleform::Render::TextureFormat *, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<unsigned __int64, Scaleform::AllocatorLH<unsigned __int64, 72>, Scaleform::ArrayConstPolicy<4, 4, 0>>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::Render::TextureFormat *, Scaleform::AllocatorLH<Scaleform::Render::TextureFormat *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<unsigned __int64, Scaleform::AllocatorLH<unsigned __int64, 72>, Scaleform::ArrayConstPolicy<4, 4, 0>>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::Render::TextureFormat *, Scaleform::AllocatorLH<Scaleform::Render::TextureFormat *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<unsigned __int64, Scaleform::AllocatorLH<unsigned __int64, 72>, Scaleform::ArrayConstPolicy<4, 4, 0>>::~ArrayDataBase();
template Scaleform::Ptr<Scaleform::Render::RawImage>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::Texture>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::TextureCache>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::TextureManagerLocks>::~Ptr();
template Scaleform::RefCountBase<Scaleform::Render::ImageUpdate, 2>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::TextureManager, 72>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::TextureManagerLocks, 72>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::Render::ThreadCommand, 2>::~RefCountBase();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 72>::~RefCountBaseStatImpl();
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 72>::operator new(unsigned __int64, Scaleform::MemAddressStub *);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountVImpl, 3>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template int Scaleform::AtomicInt<int>::operator=(int);
template Scaleform::Render::Texture * Scaleform::AtomicPtr<Scaleform::Render::Texture>::operator=(Scaleform::Render::Texture *);
template Scaleform::Ptr<Scaleform::Render::Palette> const & Scaleform::Ptr<Scaleform::Render::Palette>::operator=(Scaleform::Ptr<Scaleform::Render::Palette> const &);
template Scaleform::Ptr<Scaleform::Render::Palette> const & Scaleform::Ptr<Scaleform::Render::Palette>::operator=(Scaleform::Render::Palette *);
template Scaleform::Ptr<Scaleform::Render::RawImage> const & Scaleform::Ptr<Scaleform::Render::RawImage>::operator=(Scaleform::Render::RawImage &);
template Scaleform::Ptr<Scaleform::Render::TextureManagerLocks> const & Scaleform::Ptr<Scaleform::Render::TextureManagerLocks>::operator=(Scaleform::Render::TextureManagerLocks &);
template Scaleform::Render::Size<unsigned long> const & Scaleform::Render::Size<unsigned long>::operator=(Scaleform::Render::Size<unsigned long> const &);
template bool Scaleform::Render::Size<unsigned long>::operator!=(Scaleform::Render::Size<unsigned long> const &) const;
template Scaleform::Render::TextureFormat *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TextureFormat *, Scaleform::AllocatorLH<Scaleform::Render::TextureFormat *, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Render::TextureFormat *const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TextureFormat *, Scaleform::AllocatorLH<Scaleform::Render::TextureFormat *, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template unsigned __int64 & Scaleform::ArrayBase<Scaleform::ArrayData<unsigned __int64, Scaleform::AllocatorLH<unsigned __int64, 72>, Scaleform::ArrayConstPolicy<4, 4, 0>>>::operator[](unsigned __int64);
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::Palette>, Scaleform::Render::Palette *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::RawImage>, Scaleform::Render::RawImage *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::Texture>, Scaleform::Render::Texture *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::TextureCache>, Scaleform::Render::TextureCache *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::TextureManagerLocks>, Scaleform::Render::TextureManagerLocks *>;
template Scaleform::Render::Texture * Scaleform::AtomicPtr<Scaleform::Render::Texture>::operator->() const;
template Scaleform::Render::Palette * Scaleform::Ptr<Scaleform::Render::Palette>::operator->() const;
template Scaleform::Render::RawImage * Scaleform::Ptr<Scaleform::Render::RawImage>::operator->() const;
template Scaleform::Render::TextureCache * Scaleform::Ptr<Scaleform::Render::TextureCache>::operator->() const;
template Scaleform::Render::TextureManagerLocks * Scaleform::Ptr<Scaleform::Render::TextureManagerLocks>::operator->() const;
template Scaleform::Render::Palette & Scaleform::Ptr<Scaleform::Render::Palette>::operator*() const;
template int Scaleform::AtomicInt<int>::operator++(int);
template void * Scaleform::AllocatorBaseLH<72>::Alloc(void const *, unsigned __int64, char const *, unsigned int);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TextureFormat *, Scaleform::AllocatorLH<Scaleform::Render::TextureFormat *, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<unsigned __int64, Scaleform::AllocatorLH<unsigned __int64, 72>, Scaleform::ArrayConstPolicy<4, 4, 0>>>::Clear();
template void Scaleform::Ptr<Scaleform::Render::Palette>::Clear();
template bool Scaleform::AtomicOps<int>::CompareAndSet_Sync(int volatile *, int, int);
template void Scaleform::ConstructorMov<Scaleform::Render::TextureFormat *>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Render::TextureFormat *>::Construct(void *, Scaleform::Render::TextureFormat *const &);
template void Scaleform::ConstructorMov<unsigned __int64>::Construct(void *);
template void Scaleform::ConstructorMov<unsigned __int64>::Construct(void *, unsigned __int64 const &);
template void Scaleform::ConstructorMov<Scaleform::Render::TextureFormat *>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<unsigned __int64>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Render::TextureFormat *>::Destruct(Scaleform::Render::TextureFormat **);
template void Scaleform::ConstructorMov<unsigned __int64>::Destruct(unsigned __int64 *);
template void Scaleform::ConstructorMov<Scaleform::Render::TextureFormat *>::DestructArray(Scaleform::Render::TextureFormat **, unsigned __int64);
template void Scaleform::ConstructorMov<unsigned __int64>::DestructArray(unsigned __int64 *, unsigned __int64);
template int Scaleform::AtomicInt<int>::ExchangeAdd_Sync(int);
template int Scaleform::AtomicOps<int>::ExchangeAdd_Sync(int volatile *, int);
template Scaleform::Render::Texture * Scaleform::AtomicOps<Scaleform::Render::Texture *>::Exchange_NoSync(Scaleform::Render::Texture *volatile *, Scaleform::Render::Texture *);
template Scaleform::Render::Texture * Scaleform::AtomicValueBase<Scaleform::Render::Texture *>::Exchange_NoSync(Scaleform::Render::Texture *);
template void Scaleform::AllocatorBaseLH<72>::Free(void *);
template unsigned __int64 Scaleform::ArrayConstPolicy<4, 4, 0>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::TextureFormat *, Scaleform::AllocatorLH<Scaleform::Render::TextureFormat *, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<unsigned __int64, Scaleform::AllocatorLH<unsigned __int64, 72>, Scaleform::ArrayConstPolicy<4, 4, 0>>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayConstPolicy<4, 4, 0>::GetGranularity() const;
template unsigned __int64 Scaleform::ArrayConstPolicy<4, 4, 0>::GetMinCapacity() const;
template Scaleform::Render::Palette * Scaleform::Ptr<Scaleform::Render::Palette>::GetPtr() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TextureFormat *, Scaleform::AllocatorLH<Scaleform::Render::TextureFormat *, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<unsigned __int64, Scaleform::AllocatorLH<unsigned __int64, 72>, Scaleform::ArrayConstPolicy<4, 4, 0>>>::GetSize() const;
template Scaleform::Render::Size<unsigned long> Scaleform::Render::Rect<unsigned long>::GetSize() const;
template struct Emit<Scaleform::Render::Size<unsigned long> (Scaleform::Render::ImageData::*)() const, &Scaleform::Render::ImageData::GetSize>;
template struct Emit<Scaleform::Render::Size<unsigned long> (Scaleform::Render::ImagePlane::*)() const, &Scaleform::Render::ImagePlane::GetSize>;
template struct Emit<Scaleform::Render::Size<unsigned long> (Scaleform::Render::Texture::*)() const, &Scaleform::Render::Texture::GetSize>;
template bool Scaleform::ConstructorMov<Scaleform::Render::TextureFormat *>::IsMovable();
template bool Scaleform::ConstructorMov<unsigned __int64>::IsMovable();
template bool Scaleform::ArrayConstPolicy<4, 4, 0>::NeverShrinking() const;
template Scaleform::Render::Matrix2x4<float> & Scaleform::Render::Matrix2x4<float>::PrependTranslation(float, float);
template void Scaleform::ArrayBase<Scaleform::ArrayData<unsigned __int64, Scaleform::AllocatorLH<unsigned __int64, 72>, Scaleform::ArrayConstPolicy<4, 4, 0>>>::PushBack(unsigned __int64 const &);
template void Scaleform::ArrayData<unsigned __int64, Scaleform::AllocatorLH<unsigned __int64, 72>, Scaleform::ArrayConstPolicy<4, 4, 0>>::PushBack(unsigned __int64 const &);
template void Scaleform::List<Scaleform::Render::DepthStencilSurface, Scaleform::Render::DepthStencilSurface>::PushBack(Scaleform::Render::DepthStencilSurface *);
template void Scaleform::List<Scaleform::Render::Texture, Scaleform::Render::Texture>::PushBack(Scaleform::Render::Texture *);
template void * Scaleform::AllocatorBaseLH<72>::Realloc(void *, unsigned __int64, char const *, unsigned int);
template void Scaleform::ListNode<Scaleform::Render::Texture>::RemoveNode();
template void Scaleform::ArrayDataBase<Scaleform::Render::TextureFormat *, Scaleform::AllocatorLH<Scaleform::Render::TextureFormat *, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<unsigned __int64, Scaleform::AllocatorLH<unsigned __int64, 72>, Scaleform::ArrayConstPolicy<4, 4, 0>>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Render::TextureFormat *, Scaleform::AllocatorLH<Scaleform::Render::TextureFormat *, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<unsigned __int64, Scaleform::AllocatorLH<unsigned __int64, 72>, Scaleform::ArrayConstPolicy<4, 4, 0>>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::TextureFormat *, Scaleform::AllocatorLH<Scaleform::Render::TextureFormat *, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<unsigned __int64, Scaleform::AllocatorLH<unsigned __int64, 72>, Scaleform::ArrayConstPolicy<4, 4, 0>>::ResizeNoConstruct(void const *, unsigned __int64);
template Scaleform::Render::Matrix2x4<float> Scaleform::Render::Matrix2x4<float>::Scaling(float, float);
template void Scaleform::ArrayConstPolicy<4, 4, 0>::SetCapacity(unsigned __int64);
template void Scaleform::Render::Rect<unsigned long>::SetRect(Scaleform::Render::Size<unsigned long> const &);
template void Scaleform::Render::Size<unsigned long>::SetSize(Scaleform::Render::Size<unsigned long> const &);
template void Scaleform::Render::Size<unsigned long>::SetSize(unsigned long);
template void Scaleform::AtomicOps<int>::Store_Release(int volatile *, int);
template void Scaleform::AtomicValueBase<int>::Store_Release(int);
template void Scaleform::AtomicValueBase<Scaleform::Render::Texture *>::Store_Release(Scaleform::Render::Texture *);

#ifndef SF_BUILD_SHIPPING
template unsigned char const Scaleform::Alg::Min<unsigned char>(unsigned char, unsigned char);
template Scaleform::Render::Matrix2x4<float>::Matrix2x4(float, float, float, float, float, float, float, float);
template Scaleform::Render::Rect<unsigned long>::Rect();
template Scaleform::Render::Size<unsigned long>::Size(unsigned long, unsigned long);
template Scaleform::Render::Rect<unsigned long> const & Scaleform::Render::Rect<unsigned long>::operator=(Scaleform::Render::Rect<unsigned long> const &);
template void Scaleform::Render::Matrix2x4<float>::SetMatrix(float, float, float, float, float, float, float, float);
template void Scaleform::Render::Rect<unsigned long>::SetRect(Scaleform::Render::Rect<unsigned long> const &);
template void Scaleform::Render::Size<unsigned long>::SetSize(unsigned long, unsigned long);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, Scaleform::Render::TextureManager * a0) { ::new (p) Scaleform::Render::TextureManager::ServiceCommand(a0); }
void EmitCall2(Scaleform::Render::TextureManager::ServiceCommand *p) { p->Scaleform::Render::TextureManager::ServiceCommand::Execute(); }
#pragma inline_depth()
