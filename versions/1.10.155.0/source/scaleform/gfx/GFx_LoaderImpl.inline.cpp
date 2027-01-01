// The inline functions and templates of headers that the original's compiler wrote out for GFx_LoaderImpl.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) ExporterInfoImpl; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) ImageCreateArgs; } }
namespace Scaleform { namespace GFx { struct __declspec(dllexport) LoadProcessNode; } }
namespace Scaleform { namespace GFx { struct __declspec(dllexport) MovieHeaderData; } }
namespace Scaleform { namespace GFx { struct __declspec(dllexport) SWFProcessInfo; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) Task; } }
namespace Scaleform { class __declspec(dllexport) String; }
namespace Scaleform { class __declspec(dllexport) StringBuffer; }
namespace Scaleform { namespace GFx { class __declspec(dllexport) Stream; } }
namespace Scaleform { namespace GFx { struct __declspec(dllexport) MovieInfo; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) StateBagImpl; } }
namespace Scaleform { class __declspec(dllexport) WStringBuffer; }
namespace Scaleform { namespace GFx { class __declspec(dllexport) MovieDataDef; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ResourceWeakLib; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) LoadStates; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) LoaderImpl; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) MovieBindProcess; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ParseControl; } }
namespace Scaleform { class __declspec(dllexport) Log; }
namespace Scaleform { namespace GFx { class __declspec(dllexport) LoadProcess; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) StateBag; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ImageResource; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) MovieDefImpl; } }

#include <new>
#include "scaleform/gfx/gfx_imagecreator.h"
#include "scaleform/gfx/gfx_imagepacker.h"
#include "scaleform/gfx/gfx_imageresource.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_loaderimpl.h"
#include "scaleform/gfx/gfx_loaderimpl.local.h"
#include "scaleform/gfx/gfx_loadprocess.h"
#include "scaleform/gfx/gfx_log.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/gfx/gfx_stream.h"
#include "scaleform/gfx/gfx_taskmanager.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_log.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/kernel/sf_stringhash.h"
#include "scaleform/kernel/sf_wstring.h"
#include "scaleform/render/render_image.h"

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

template Scaleform::Ptr<Scaleform::GFx::ResourceWeakLib>::Ptr(Scaleform::Ptr<Scaleform::GFx::ResourceWeakLib> &);
template Scaleform::Array<unsigned long, 2, Scaleform::ArrayDefaultPolicy>::Array();
template Scaleform::ArrayBase<Scaleform::ArrayData<unsigned long, Scaleform::AllocatorGH<unsigned long, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayData<unsigned long, Scaleform::AllocatorGH<unsigned long, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<unsigned long, Scaleform::AllocatorGH<unsigned long, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::HashSet<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>::NodeHashF, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>::NodeHashF>>::HashSet();
template Scaleform::HashSetBase<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>::NodeHashF, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>::NodeHashF>>::HashSetBase();
template Scaleform::List<Scaleform::GFx::LoadProcessNode, Scaleform::GFx::LoadProcessNode>::List();
template Scaleform::GFx::LogBase<Scaleform::GFx::LoaderImpl>::LogBase();
template Scaleform::Ptr<Scaleform::GFx::Clipboard>::Ptr(Scaleform::GFx::Clipboard &);
template Scaleform::Ptr<Scaleform::File>::Ptr(Scaleform::File *);
template Scaleform::Ptr<Scaleform::GFx::ImageFileHandlerRegistry>::Ptr(Scaleform::GFx::ImageFileHandlerRegistry *);
template Scaleform::Ptr<Scaleform::Render::ImageSource>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::LoadProcess>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::LoadStates>::Ptr(Scaleform::GFx::LoadStates *);
template Scaleform::Ptr<Scaleform::Log>::Ptr(Scaleform::Log &);
template Scaleform::Ptr<Scaleform::GFx::MovieBindProcess>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::MovieDataDef>::Ptr(Scaleform::GFx::MovieDataDef *);
template Scaleform::Ptr<Scaleform::GFx::MovieDataDef>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::MovieImageLoadTask>::Ptr(Scaleform::GFx::MovieImageLoadTask &);
template Scaleform::Ptr<Scaleform::GFx::TextKeyMap>::Ptr(Scaleform::GFx::TextKeyMap &);
template Scaleform::RefCountBase<Scaleform::GFx::LoaderImpl, 2>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::GFx::Task, 2>::RefCountBase();
template Scaleform::StringHashLH<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, 2, Scaleform::String::NoCaseHashFunctor, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>::NodeHashF>>::StringHashLH();
template Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::ConstIterator::ConstIterator(Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>> const *, __int64);
template Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::Iterator::Iterator(Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>> const *, __int64);
template Scaleform::Array<unsigned long, 2, Scaleform::ArrayDefaultPolicy>::~Array();
template Scaleform::ArrayBase<Scaleform::ArrayData<unsigned long, Scaleform::AllocatorGH<unsigned long, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<unsigned long, Scaleform::AllocatorGH<unsigned long, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<unsigned long, Scaleform::AllocatorGH<unsigned long, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::HashSet<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>::NodeHashF, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>::NodeHashF>>::~HashSet();
template Scaleform::HashSetBase<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>::NodeHashF, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>::NodeHashF>>::~HashSetBase();
template Scaleform::GFx::LogBase<Scaleform::GFx::LoaderImpl>::~LogBase();
template Scaleform::Ptr<Scaleform::GFx::Clipboard>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::ImageSource>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::LoadProcess>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::MovieBindProcess>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::MovieImageLoadTask>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::TextKeyMap>::~Ptr();
template Scaleform::RefCountBase<Scaleform::GFx::LoaderImpl, 2>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::GFx::Task, 2>::~RefCountBase();
template Scaleform::StringHashLH<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, 2, Scaleform::String::NoCaseHashFunctor, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>::NodeHashF>>::~StringHashLH();
template Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>::~StringLH_HashNode();
template Scaleform::Array<unsigned long, 2, Scaleform::ArrayDefaultPolicy> const & Scaleform::Array<unsigned long, 2, Scaleform::ArrayDefaultPolicy>::operator=(Scaleform::Array<unsigned long, 2, Scaleform::ArrayDefaultPolicy> const &);
template Scaleform::ArrayBase<Scaleform::ArrayData<unsigned long, Scaleform::AllocatorGH<unsigned long, 2>, Scaleform::ArrayDefaultPolicy>> const & Scaleform::ArrayBase<Scaleform::ArrayData<unsigned long, Scaleform::AllocatorGH<unsigned long, 2>, Scaleform::ArrayDefaultPolicy>>::operator=(Scaleform::ArrayBase<Scaleform::ArrayData<unsigned long, Scaleform::AllocatorGH<unsigned long, 2>, Scaleform::ArrayDefaultPolicy>> const &);
template void Scaleform::HashSet<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::operator=(Scaleform::HashSet<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>> const &);
template Scaleform::Ptr<Scaleform::File> const & Scaleform::Ptr<Scaleform::File>::operator=(Scaleform::File *);
template Scaleform::Ptr<Scaleform::Render::ImageSource> const & Scaleform::Ptr<Scaleform::Render::ImageSource>::operator=(Scaleform::Render::ImageSource &);
template Scaleform::Ptr<Scaleform::GFx::LoadProcess> const & Scaleform::Ptr<Scaleform::GFx::LoadProcess>::operator=(Scaleform::GFx::LoadProcess &);
template Scaleform::Ptr<Scaleform::GFx::LoadProcess> const & Scaleform::Ptr<Scaleform::GFx::LoadProcess>::operator=(Scaleform::GFx::LoadProcess *);
template Scaleform::Ptr<Scaleform::GFx::MovieBindProcess> const & Scaleform::Ptr<Scaleform::GFx::MovieBindProcess>::operator=(Scaleform::GFx::MovieBindProcess *);
template Scaleform::Ptr<Scaleform::GFx::MovieDataDef> const & Scaleform::Ptr<Scaleform::GFx::MovieDataDef>::operator=(Scaleform::GFx::MovieDataDef &);
template Scaleform::Ptr<Scaleform::GFx::MovieDataDef> const & Scaleform::Ptr<Scaleform::GFx::MovieDataDef>::operator=(Scaleform::GFx::MovieDataDef *);
template Scaleform::Ptr<Scaleform::GFx::Resource> const & Scaleform::Ptr<Scaleform::GFx::Resource>::operator=(Scaleform::GFx::Resource &);
template bool Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::ConstIterator::operator==(Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::ConstIterator const &) const;
template bool Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::ConstIterator::operator!=(Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::ConstIterator const &) const;
template unsigned long const & Scaleform::ArrayBase<Scaleform::ArrayData<unsigned long, Scaleform::AllocatorGH<unsigned long, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::Clipboard>, Scaleform::GFx::Clipboard *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::ImagePackParamsBase>, Scaleform::GFx::ImagePackParamsBase *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::ImageSource>, Scaleform::Render::ImageSource *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::LoadProcess>, Scaleform::GFx::LoadProcess *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::MovieBindProcess>, Scaleform::GFx::MovieBindProcess *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::MovieImageLoadTask>, Scaleform::GFx::MovieImageLoadTask *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::TextKeyMap>, Scaleform::GFx::TextKeyMap *>;
template Scaleform::File * Scaleform::Ptr<Scaleform::File>::operator->() const;
template Scaleform::GFx::ImageFileHandlerRegistry * Scaleform::Ptr<Scaleform::GFx::ImageFileHandlerRegistry>::operator->() const;
template Scaleform::GFx::LoadProcess * Scaleform::Ptr<Scaleform::GFx::LoadProcess>::operator->() const;
template Scaleform::GFx::LoadStates * Scaleform::Ptr<Scaleform::GFx::LoadStates>::operator->() const;
template Scaleform::GFx::LoaderImpl * Scaleform::Ptr<Scaleform::GFx::LoaderImpl>::operator->() const;
template Scaleform::GFx::MovieBindProcess * Scaleform::Ptr<Scaleform::GFx::MovieBindProcess>::operator->() const;
template Scaleform::GFx::MovieImageLoadTask * Scaleform::Ptr<Scaleform::GFx::MovieImageLoadTask>::operator->() const;
template Scaleform::GFx::StateBagImpl::StatePtr const & Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::ConstIterator::operator*() const;
template void Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::ConstIterator::operator++();
template void Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::Assign(void *, Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>> const &);
template Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::Iterator Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::Begin();
template Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::ConstIterator Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::Begin() const;
template struct Emit<void (Scaleform::GFx::ResourceLib::BindHandle::*)(const char *), &Scaleform::GFx::ResourceLib::BindHandle::CancelResolve>;
template void Scaleform::ArrayBase<Scaleform::ArrayData<unsigned long, Scaleform::AllocatorGH<unsigned long, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>::NodeHashF>::Clear();
template void Scaleform::ConstructorMov<unsigned long>::Construct(void *);
template void Scaleform::ConstructorMov<unsigned long>::Construct(void *, unsigned long const &);
template void Scaleform::ConstructorMov<unsigned long>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<unsigned long>::Destruct(unsigned long *);
template void Scaleform::ConstructorMov<unsigned long>::DestructArray(unsigned long *, unsigned __int64);
template Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>::NodeHashF> & Scaleform::HashSetBase<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>::NodeHashF, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, 2>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>::NodeHashF>>::E(unsigned __int64);
template Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::Iterator Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::End();
template Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::ConstIterator Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::End() const;
template void Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>::NodeHashF>::Free();
template unsigned __int64 Scaleform::ArrayDataBase<unsigned long, Scaleform::AllocatorGH<unsigned long, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned char const * Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorGH_POD<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::GetDataPtr() const;
template struct Emit<const char * (Scaleform::GFx::MovieDataDef::LoadTaskData::*)() const, &Scaleform::GFx::MovieDataDef::LoadTaskData::GetFileURL>;
template Scaleform::GFx::LoadProcessNode * Scaleform::List<Scaleform::GFx::LoadProcessNode, Scaleform::GFx::LoadProcessNode>::GetFirst();
template Scaleform::GFx::ImageResource * Scaleform::Ptr<Scaleform::GFx::ImageResource>::GetPtr() const;
template Scaleform::MemoryHeap * Scaleform::Ptr<Scaleform::MemoryHeap>::GetPtr() const;
template Scaleform::GFx::MovieBindProcess * Scaleform::Ptr<Scaleform::GFx::MovieBindProcess>::GetPtr() const;
template Scaleform::GFx::MovieDataDef * Scaleform::Ptr<Scaleform::GFx::MovieDataDef>::GetPtr() const;
template Scaleform::GFx::ResourceWeakLib * Scaleform::Ptr<Scaleform::GFx::ResourceWeakLib>::GetPtr() const;
template Scaleform::GFx::MovieBindProcess *& Scaleform::Ptr<Scaleform::GFx::MovieBindProcess>::GetRawRef();
template struct Emit<const char * (Scaleform::GFx::ResourceLib::BindHandle::*)() const, &Scaleform::GFx::ResourceLib::BindHandle::GetResolveError>;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<unsigned long, Scaleform::AllocatorGH<unsigned long, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::GetSize() const;
template bool Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::IsEmpty() const;
template bool Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::GFx::LoaderImpl::HttpFileCache>, Scaleform::String::NoCaseHashFunctor>::NodeHashF>::IsEmpty() const;
template bool Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::ConstIterator::IsEnd() const;
template bool Scaleform::GFx::LogBase<Scaleform::GFx::Stream>::IsLogNotNull() const;
template bool Scaleform::ConstructorMov<unsigned long>::IsMovable();
template bool Scaleform::List<Scaleform::GFx::LoadProcessNode, Scaleform::GFx::LoadProcessNode>::IsNull(Scaleform::GFx::LoadProcessNode const *) const;
template bool Scaleform::GFx::LogBase<Scaleform::GFx::LoaderImpl>::IsVerboseActionErrors() const;
template void Scaleform::GFx::LogBase<Scaleform::GFx::Stream>::LogParse(char const *, ...) const;
template bool Scaleform::GFx::LogBase<Scaleform::GFx::Stream>::P_IsVerboseParse() const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<unsigned long, Scaleform::AllocatorGH<unsigned long, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(unsigned long const &);
template void Scaleform::ArrayData<unsigned long, Scaleform::AllocatorGH<unsigned long, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(unsigned long const &);
template void Scaleform::List<Scaleform::GFx::LoadProcessNode, Scaleform::GFx::LoadProcessNode>::PushBack(Scaleform::GFx::LoadProcessNode *);
template void Scaleform::List<Scaleform::GFx::LoadProcessNode, Scaleform::GFx::LoadProcessNode>::Remove(Scaleform::GFx::LoadProcessNode *);
template void Scaleform::ArrayDataBase<unsigned long, Scaleform::AllocatorGH<unsigned long, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<unsigned long, Scaleform::AllocatorGH<unsigned long, 2>, Scaleform::ArrayDefaultPolicy>>::Resize(unsigned __int64);
template void Scaleform::ArrayData<unsigned long, Scaleform::AllocatorGH<unsigned long, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<unsigned long, Scaleform::AllocatorGH<unsigned long, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template struct Emit<void (Scaleform::GFx::ResourceLib::BindHandle::*)(Scaleform::GFx::Resource *), &Scaleform::GFx::ResourceLib::BindHandle::ResolveResource>;
template void Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::SetCapacity(void *, unsigned __int64);

#ifndef SF_BUILD_SHIPPING
template Scaleform::RefCountBase<Scaleform::Log, 2>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::Log, 2>::~RefCountBase();
template struct Emit<void (Scaleform::GFx::Stream::*)(), &Scaleform::GFx::Stream::Align>;
template struct Emit<bool (Scaleform::GFx::Stream::*)(int), &Scaleform::GFx::Stream::EnsureBufferSize>;
template struct Emit<unsigned short (Scaleform::GFx::Stream::*)(), &Scaleform::GFx::Stream::ReadU16>;
template struct Emit<unsigned long (Scaleform::GFx::Stream::*)(), &Scaleform::GFx::Stream::ReadU32>;
template struct Emit<void (Scaleform::GFx::LoadProcess::*)(Scaleform::GFx::MovieBindProcess *), &Scaleform::GFx::LoadProcess::SetBindProcess>;
template struct Emit<void (Scaleform::GFx::LoadProcess::*)(Scaleform::GFx::TempBindData *), &Scaleform::GFx::LoadProcess::SetTempBindData>;
template struct Emit<int (Scaleform::GFx::Stream::*)(), &Scaleform::GFx::Stream::Tell>;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) Scaleform::GFx::ResourceLib::BindHandle(); }
void EmitCall2(Scaleform::GFx::ResourceLib::BindHandle *p) { p->Scaleform::GFx::ResourceLib::BindHandle::~BindHandle(); }
#pragma inline_depth()
