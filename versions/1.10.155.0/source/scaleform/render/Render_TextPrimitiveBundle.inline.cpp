// The inline functions and templates of headers that the original's compiler wrote out for Render_TextPrimitiveBundle.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { struct __declspec(dllexport) TextLayerPrimitive; } }
namespace Scaleform { namespace Render { namespace MatrixPoolImpl { class __declspec(dllexport) HMatrix; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TextMeshProvider; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) RQEmitBuffer; } }

#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_bundle.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_matrixpool.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_queue.h"
#include "scaleform/render/render_textmeshprovider.h"
#include "scaleform/render/render_textprimitivebundle.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive> * Scaleform::ConstructAlt<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>, Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>>(void *, Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive> const &);
template void Scaleform::Destruct<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>>(Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive> *);
template void Scaleform::DestructArray<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>>(Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive> *, unsigned __int64);
template Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>, 2>::ArrayReserveLH_Mov();
template Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>::Ptr(Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive> const &);
template Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>::Ptr(Scaleform::Render::TextLayerPrimitive *);
template Scaleform::Ptr<Scaleform::Render::TextPrimitiveBundle>::Ptr(Scaleform::Render::TextPrimitiveBundle &);
template Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>, 2>::~ArrayReserveLH_Mov();
template Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::TextPrimitiveBundle>::~Ptr();
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 67>::operator new(unsigned __int64, Scaleform::MemAddressStub *);
template Scaleform::Ptr<Scaleform::Render::MaskPrimitive> const & Scaleform::Ptr<Scaleform::Render::MaskPrimitive>::operator=(Scaleform::Render::MaskPrimitive &);
template Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive> & Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>, 2>::operator[](unsigned __int64);
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>, Scaleform::Render::TextLayerPrimitive *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::TextPrimitiveBundle>, Scaleform::Render::TextPrimitiveBundle *>;
template Scaleform::Render::TextLayerPrimitive * Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>::operator->() const;
template Scaleform::Render::MaskPrimitive * Scaleform::Ptr<Scaleform::Render::MaskPrimitive>::operator->() const;
template void Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>, 2>::Clear();
template void Scaleform::Ptr<Scaleform::Render::MaskPrimitive>::Clear();
template unsigned __int64 Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>, 2>::GetAllocSize(unsigned __int64);
template Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive> * Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>, 2>::GetBuffer();
template unsigned __int64 Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>, 2>::GetSize() const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::BundleEntry *, Scaleform::AllocatorLH<Scaleform::Render::BundleEntry *, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Render::BundleEntry *const &);
template void Scaleform::ArrayData<Scaleform::Render::BundleEntry *, Scaleform::AllocatorLH<Scaleform::Render::BundleEntry *, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Render::BundleEntry *const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::BundleEntry *, Scaleform::AllocatorLH<Scaleform::Render::BundleEntry *, 2>, Scaleform::ArrayDefaultPolicy>>::RemoveAt(unsigned __int64);
template void Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>, 2>::RemoveAt(unsigned __int64);
template Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive> * Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>, 2>::allocInsertCopy(unsigned __int64, Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive> *, unsigned __int64, unsigned __int64);
template void Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>, 2>::insertMemorySpot(unsigned __int64, Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive> *, unsigned __int64);
template Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive> * Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>, 2>::insertSpot(unsigned __int64);
