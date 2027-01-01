// The inline functions and templates of headers that the original's compiler wrote out for GFx_LoadProcess.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { struct __declspec(dllexport) FontDataUseNode; } }
namespace Scaleform { namespace GFx { struct __declspec(dllexport) FrameBindData; } }
namespace Scaleform { namespace GFx { struct __declspec(dllexport) ImageFileInfo; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) MovieDefBindStates; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ResourceData; } }
namespace Scaleform { namespace GFx { struct __declspec(dllexport) ResourceDataNode; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) SubImageResource; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) WrapperImageSource; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) LoadProcess; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ParseControl; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) LoaderImpl; } }
namespace Scaleform { namespace GFx { struct __declspec(dllexport) SWFProcessInfo; } }

#include "scaleform/gfx/gfx_imagecreator.h"
#include "scaleform/gfx/gfx_imageresource.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_loaderimpl.h"
#include "scaleform/gfx/gfx_loadprocess.h"
#include "scaleform/gfx/gfx_log.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/gfx/gfx_resourcehandle.h"
#include "scaleform/gfx/gfx_taskmanager.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/imagefiles/jpeg_imagefile.h"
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

template Scaleform::Ptr<Scaleform::GFx::Resource> const & Scaleform::Ptr<Scaleform::GFx::Resource>::operator=<Scaleform::GFx::ImageResource>(Scaleform::Ptr<Scaleform::GFx::ImageResource> const &);
template Scaleform::GFx::FontDataUseNode * Scaleform::Construct<Scaleform::GFx::FontDataUseNode>(void *);
template Scaleform::GFx::FrameBindData * Scaleform::Construct<Scaleform::GFx::FrameBindData>(void *);
template Scaleform::GFx::ResourceDataNode * Scaleform::Construct<Scaleform::GFx::ResourceDataNode>(void *);
template Scaleform::Array<Scaleform::GFx::ExecuteTag *, 2, Scaleform::ArrayConstPolicy<32, 16, 0>>::Array();
template Scaleform::Array<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 2, Scaleform::ArrayDefaultPolicy>::Array();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayConstPolicy<32, 16, 0>::ArrayConstPolicy();
template Scaleform::ArrayData<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>::ArrayData();
template Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::GFx::LogBase<Scaleform::GFx::LoadProcess>::LogBase();
template Scaleform::Ptr<Scaleform::Render::JPEG::TablesHeader>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::ASSupport>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::FontCompactorParams>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::FontPackParams>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::ImageFileHandlerRegistry>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::ImagePackParamsBase>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::ImportVisitor>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::MovieDefBindStates>::Ptr(Scaleform::GFx::MovieDefBindStates &);
template Scaleform::Ptr<Scaleform::GFx::ParseControl>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::ProgressHandler>::Ptr(Scaleform::GFx::ProgressHandler &);
template Scaleform::Ptr<Scaleform::GFx::ProgressHandler>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::TaskManager>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::URLBuilder>::Ptr();
template Scaleform::Ptr<Scaleform::Render::WrapperImageSource>::Ptr(Scaleform::Render::WrapperImageSource &);
template Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase>::Ptr();
template Scaleform::RefCountBase<Scaleform::GFx::LoadStates, 2>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::GFx::MovieDefBindStates, 2>::RefCountBase();
template Scaleform::Array<Scaleform::GFx::ExecuteTag *, 2, Scaleform::ArrayConstPolicy<32, 16, 0>>::~Array();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayData<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>::~ArrayData();
template Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::GFx::LogBase<Scaleform::GFx::LoadProcess>::~LogBase();
template Scaleform::Ptr<Scaleform::GFx::FontCompactorParams>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::FontPackParams>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::ImagePackParamsBase>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::ImportVisitor>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::ProgressHandler>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::URLBuilder>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::WrapperImageSource>::~Ptr();
template Scaleform::RefCountBase<Scaleform::GFx::LoadStates, 2>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::GFx::MovieDefBindStates, 2>::~RefCountBase();
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountVImpl, 3>::operator new(unsigned __int64, Scaleform::MemAddressStub *);
template Scaleform::GFx::FontDataUseNode * Scaleform::AtomicPtr<Scaleform::GFx::FontDataUseNode>::operator=(Scaleform::GFx::FontDataUseNode *);
template Scaleform::GFx::ResourceDataNode * Scaleform::AtomicPtr<Scaleform::GFx::ResourceDataNode>::operator=(Scaleform::GFx::ResourceDataNode *);
template Scaleform::GFx::ImportData * Scaleform::AtomicPtr<Scaleform::GFx::ImportData>::operator=(Scaleform::GFx::ImportData *);
template Scaleform::Ptr<Scaleform::GFx::ASSupport> const & Scaleform::Ptr<Scaleform::GFx::ASSupport>::operator=(Scaleform::Ptr<Scaleform::GFx::ASSupport> const &);
template Scaleform::Ptr<Scaleform::GFx::FileOpener> const & Scaleform::Ptr<Scaleform::GFx::FileOpener>::operator=(Scaleform::GFx::FileOpener &);
template Scaleform::Ptr<Scaleform::GFx::FileOpener> const & Scaleform::Ptr<Scaleform::GFx::FileOpener>::operator=(Scaleform::Ptr<Scaleform::GFx::FileOpener> const &);
template Scaleform::Ptr<Scaleform::GFx::FontCompactorParams> const & Scaleform::Ptr<Scaleform::GFx::FontCompactorParams>::operator=(Scaleform::GFx::FontCompactorParams &);
template Scaleform::Ptr<Scaleform::GFx::FontCompactorParams> const & Scaleform::Ptr<Scaleform::GFx::FontCompactorParams>::operator=(Scaleform::Ptr<Scaleform::GFx::FontCompactorParams> const &);
template Scaleform::Ptr<Scaleform::GFx::FontPackParams> const & Scaleform::Ptr<Scaleform::GFx::FontPackParams>::operator=(Scaleform::GFx::FontPackParams &);
template Scaleform::Ptr<Scaleform::GFx::FontPackParams> const & Scaleform::Ptr<Scaleform::GFx::FontPackParams>::operator=(Scaleform::Ptr<Scaleform::GFx::FontPackParams> const &);
template Scaleform::Ptr<Scaleform::GFx::ImageCreator> const & Scaleform::Ptr<Scaleform::GFx::ImageCreator>::operator=(Scaleform::GFx::ImageCreator &);
template Scaleform::Ptr<Scaleform::GFx::ImageCreator> const & Scaleform::Ptr<Scaleform::GFx::ImageCreator>::operator=(Scaleform::Ptr<Scaleform::GFx::ImageCreator> const &);
template Scaleform::Ptr<Scaleform::GFx::ImageFileHandlerRegistry> const & Scaleform::Ptr<Scaleform::GFx::ImageFileHandlerRegistry>::operator=(Scaleform::Ptr<Scaleform::GFx::ImageFileHandlerRegistry> const &);
template Scaleform::Ptr<Scaleform::GFx::ImagePackParamsBase> const & Scaleform::Ptr<Scaleform::GFx::ImagePackParamsBase>::operator=(Scaleform::GFx::ImagePackParamsBase &);
template Scaleform::Ptr<Scaleform::GFx::ImagePackParamsBase> const & Scaleform::Ptr<Scaleform::GFx::ImagePackParamsBase>::operator=(Scaleform::Ptr<Scaleform::GFx::ImagePackParamsBase> const &);
template Scaleform::Ptr<Scaleform::GFx::ImportVisitor> const & Scaleform::Ptr<Scaleform::GFx::ImportVisitor>::operator=(Scaleform::GFx::ImportVisitor &);
template Scaleform::Ptr<Scaleform::GFx::ImportVisitor> const & Scaleform::Ptr<Scaleform::GFx::ImportVisitor>::operator=(Scaleform::Ptr<Scaleform::GFx::ImportVisitor> const &);
template Scaleform::Ptr<Scaleform::GFx::MovieDataDef::LoadTaskData> const & Scaleform::Ptr<Scaleform::GFx::MovieDataDef::LoadTaskData>::operator=(Scaleform::Ptr<Scaleform::GFx::MovieDataDef::LoadTaskData> const &);
template Scaleform::Ptr<Scaleform::GFx::LoaderImpl> const & Scaleform::Ptr<Scaleform::GFx::LoaderImpl>::operator=(Scaleform::Ptr<Scaleform::GFx::LoaderImpl> const &);
template Scaleform::Ptr<Scaleform::GFx::LogState> const & Scaleform::Ptr<Scaleform::GFx::LogState>::operator=(Scaleform::Ptr<Scaleform::GFx::LogState> const &);
template Scaleform::Ptr<Scaleform::GFx::MovieDefBindStates> const & Scaleform::Ptr<Scaleform::GFx::MovieDefBindStates>::operator=(Scaleform::GFx::MovieDefBindStates &);
template Scaleform::Ptr<Scaleform::GFx::MovieDefBindStates> const & Scaleform::Ptr<Scaleform::GFx::MovieDefBindStates>::operator=(Scaleform::Ptr<Scaleform::GFx::MovieDefBindStates> const &);
template Scaleform::Ptr<Scaleform::GFx::ParseControl> const & Scaleform::Ptr<Scaleform::GFx::ParseControl>::operator=(Scaleform::Ptr<Scaleform::GFx::ParseControl> const &);
template Scaleform::Ptr<Scaleform::GFx::ProgressHandler> const & Scaleform::Ptr<Scaleform::GFx::ProgressHandler>::operator=(Scaleform::Ptr<Scaleform::GFx::ProgressHandler> const &);
template Scaleform::Ptr<Scaleform::GFx::ResourceWeakLib> const & Scaleform::Ptr<Scaleform::GFx::ResourceWeakLib>::operator=(Scaleform::Ptr<Scaleform::GFx::ResourceWeakLib> const &);
template Scaleform::Ptr<Scaleform::GFx::TaskManager> const & Scaleform::Ptr<Scaleform::GFx::TaskManager>::operator=(Scaleform::Ptr<Scaleform::GFx::TaskManager> const &);
template Scaleform::Ptr<Scaleform::GFx::URLBuilder> const & Scaleform::Ptr<Scaleform::GFx::URLBuilder>::operator=(Scaleform::GFx::URLBuilder &);
template Scaleform::Ptr<Scaleform::GFx::URLBuilder> const & Scaleform::Ptr<Scaleform::GFx::URLBuilder>::operator=(Scaleform::Ptr<Scaleform::GFx::URLBuilder> const &);
template Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase> const & Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase>::operator=(Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase> const &);
template Scaleform::GFx::ExecuteTag *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>>::operator[](unsigned __int64);
template Scaleform::Ptr<Scaleform::GFx::MovieDefImpl> & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::URLBuilder>, Scaleform::GFx::URLBuilder *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::WrapperImageSource>, Scaleform::Render::WrapperImageSource *>;
template Scaleform::GFx::FileOpener * Scaleform::Ptr<Scaleform::GFx::FileOpener>::operator->() const;
template Scaleform::GFx::FontCompactorParams * Scaleform::Ptr<Scaleform::GFx::FontCompactorParams>::operator->() const;
template Scaleform::GFx::FontPackParams * Scaleform::Ptr<Scaleform::GFx::FontPackParams>::operator->() const;
template Scaleform::GFx::ImagePackParamsBase * Scaleform::Ptr<Scaleform::GFx::ImagePackParamsBase>::operator->() const;
template Scaleform::GFx::ImportVisitor * Scaleform::Ptr<Scaleform::GFx::ImportVisitor>::operator->() const;
template Scaleform::GFx::ParseControl * Scaleform::Ptr<Scaleform::GFx::ParseControl>::operator->() const;
template Scaleform::GFx::URLBuilder * Scaleform::Ptr<Scaleform::GFx::URLBuilder>::operator->() const;
template Scaleform::GFx::ZlibSupportBase * Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase>::operator->() const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>>::Clear();
template void Scaleform::Ptr<Scaleform::GFx::MovieDataDef::LoadTaskData>::Clear();
template void Scaleform::Ptr<Scaleform::GFx::MovieBindProcess>::Clear();
template void Scaleform::ConstructorMov<Scaleform::GFx::ExecuteTag *>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::GFx::ExecuteTag *>::ConstructArray(void *, unsigned __int64);
template struct Emit<Scaleform::GFx::LoadUpdateSync * (Scaleform::GFx::MovieDataDef::LoadTaskData::*)() const, &Scaleform::GFx::MovieDataDef::LoadTaskData::GetFrameUpdateSync>;
template struct Emit<Scaleform::Ptr<Scaleform::GFx::ParseControl> (Scaleform::GFx::StateBag::*)() const, &Scaleform::GFx::StateBag::GetParseControl>;
template struct Emit<Scaleform::Ptr<Scaleform::GFx::ProgressHandler> (Scaleform::GFx::StateBag::*)() const, &Scaleform::GFx::StateBag::GetProgressHandler>;
template Scaleform::GFx::ParseControl * Scaleform::Ptr<Scaleform::GFx::ParseControl>::GetPtr() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template struct Emit<Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase> (Scaleform::GFx::StateBag::*)() const, &Scaleform::GFx::StateBag::GetZlibSupport>;
template bool Scaleform::GFx::LogBase<Scaleform::GFx::LoadProcess>::IsVerboseActionErrors() const;
template void Scaleform::ArrayData<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>::Resize(unsigned __int64);
template void Scaleform::AtomicOps<Scaleform::GFx::FontDataUseNode *>::Store_Release(Scaleform::GFx::FontDataUseNode *volatile *, Scaleform::GFx::FontDataUseNode *);
template void Scaleform::AtomicOps<Scaleform::GFx::ResourceDataNode *>::Store_Release(Scaleform::GFx::ResourceDataNode *volatile *, Scaleform::GFx::ResourceDataNode *);
template void Scaleform::AtomicOps<Scaleform::GFx::ImportData *>::Store_Release(Scaleform::GFx::ImportData *volatile *, Scaleform::GFx::ImportData *);
template void Scaleform::AtomicValueBase<Scaleform::GFx::FontDataUseNode *>::Store_Release(Scaleform::GFx::FontDataUseNode *);
template void Scaleform::AtomicValueBase<Scaleform::GFx::ResourceDataNode *>::Store_Release(Scaleform::GFx::ResourceDataNode *);
template void Scaleform::AtomicValueBase<Scaleform::GFx::ImportData *>::Store_Release(Scaleform::GFx::ImportData *);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(Scaleform::GFx::ResourceData::DataInterface *p) { p->Scaleform::GFx::ResourceData::DataInterface::~DataInterface(); }
void EmitCall2(Scaleform::GFx::ResourceData::DataInterface *p, void * a0) { p->Scaleform::GFx::ResourceData::DataInterface::AddRef(a0); }
void EmitCall3(Scaleform::GFx::ResourceData::DataInterface *p, void * a0) { p->Scaleform::GFx::ResourceData::DataInterface::Release(a0); }
#ifndef SF_BUILD_SHIPPING
void EmitCall4(Scaleform::GFx::LoadProcess *p) { p->Scaleform::GFx::LoadProcess::Execute(); }
void EmitCall5(Scaleform::GFx::LoadProcess *p, bool a0) { p->Scaleform::GFx::LoadProcess::OnAbandon(a0); }
#endif
#pragma inline_depth()
