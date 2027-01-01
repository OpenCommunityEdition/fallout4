// The inline functions and templates of headers that the original's compiler wrote out for GFx_LoadProcess.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) ResourceData; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ParseControl; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) LoaderImpl; } }
namespace Scaleform { namespace GFx { struct __declspec(dllexport) SWFProcessInfo; } }

#include "scaleform/gfx/gfx_imagecreator.h"
#include "scaleform/gfx/gfx_imageresource.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_loaderimpl.h"
#include "scaleform/gfx/gfx_log.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/gfx/gfx_resourcehandle.h"
#include "scaleform/gfx/gfx_taskmanager.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/imagefiles/jpeg_imagefile.h"
#include "scaleform/render/render_image.h"

template Scaleform::Ptr<Scaleform::GFx::Resource> const & Scaleform::Ptr<Scaleform::GFx::Resource>::operator=<Scaleform::GFx::ImageResource>(Scaleform::Ptr<Scaleform::GFx::ImageResource> const &);
template Scaleform::ArrayConstPolicy<32, 16, 0>::ArrayConstPolicy();
template Scaleform::Ptr<Scaleform::Render::JPEG::TablesHeader>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::ASSupport>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::FontCompactorParams>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::FontPackParams>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::ImageFileHandlerRegistry>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::ImagePackParamsBase>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::ImportVisitor>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::ParseControl>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::ProgressHandler>::Ptr(Scaleform::GFx::ProgressHandler &);
template Scaleform::Ptr<Scaleform::GFx::ProgressHandler>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::TaskManager>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::URLBuilder>::Ptr();
template Scaleform::Ptr<Scaleform::Render::WrapperImageSource>::Ptr(Scaleform::Render::WrapperImageSource &);
template Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::FontCompactorParams>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::FontPackParams>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::ImagePackParamsBase>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::ImportVisitor>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::ProgressHandler>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::URLBuilder>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::WrapperImageSource>::~Ptr();
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountVImpl, 3>::operator new(unsigned __int64, Scaleform::MemAddressStub *);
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
template Scaleform::Ptr<Scaleform::GFx::LoaderImpl> const & Scaleform::Ptr<Scaleform::GFx::LoaderImpl>::operator=(Scaleform::Ptr<Scaleform::GFx::LoaderImpl> const &);
template Scaleform::Ptr<Scaleform::GFx::LogState> const & Scaleform::Ptr<Scaleform::GFx::LogState>::operator=(Scaleform::Ptr<Scaleform::GFx::LogState> const &);
template Scaleform::Ptr<Scaleform::GFx::ParseControl> const & Scaleform::Ptr<Scaleform::GFx::ParseControl>::operator=(Scaleform::Ptr<Scaleform::GFx::ParseControl> const &);
template Scaleform::Ptr<Scaleform::GFx::ProgressHandler> const & Scaleform::Ptr<Scaleform::GFx::ProgressHandler>::operator=(Scaleform::Ptr<Scaleform::GFx::ProgressHandler> const &);
template Scaleform::Ptr<Scaleform::GFx::ResourceWeakLib> const & Scaleform::Ptr<Scaleform::GFx::ResourceWeakLib>::operator=(Scaleform::Ptr<Scaleform::GFx::ResourceWeakLib> const &);
template Scaleform::Ptr<Scaleform::GFx::TaskManager> const & Scaleform::Ptr<Scaleform::GFx::TaskManager>::operator=(Scaleform::Ptr<Scaleform::GFx::TaskManager> const &);
template Scaleform::Ptr<Scaleform::GFx::URLBuilder> const & Scaleform::Ptr<Scaleform::GFx::URLBuilder>::operator=(Scaleform::GFx::URLBuilder &);
template Scaleform::Ptr<Scaleform::GFx::URLBuilder> const & Scaleform::Ptr<Scaleform::GFx::URLBuilder>::operator=(Scaleform::Ptr<Scaleform::GFx::URLBuilder> const &);
template Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase> const & Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase>::operator=(Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase> const &);
template Scaleform::Ptr<Scaleform::GFx::URLBuilder>::operator Scaleform::GFx::URLBuilder *() const;
template Scaleform::GFx::FileOpener * Scaleform::Ptr<Scaleform::GFx::FileOpener>::operator->() const;
template Scaleform::GFx::FontCompactorParams * Scaleform::Ptr<Scaleform::GFx::FontCompactorParams>::operator->() const;
template Scaleform::GFx::FontPackParams * Scaleform::Ptr<Scaleform::GFx::FontPackParams>::operator->() const;
template Scaleform::GFx::ImagePackParamsBase * Scaleform::Ptr<Scaleform::GFx::ImagePackParamsBase>::operator->() const;
template Scaleform::GFx::ImportVisitor * Scaleform::Ptr<Scaleform::GFx::ImportVisitor>::operator->() const;
template Scaleform::GFx::ParseControl * Scaleform::Ptr<Scaleform::GFx::ParseControl>::operator->() const;
template Scaleform::GFx::URLBuilder * Scaleform::Ptr<Scaleform::GFx::URLBuilder>::operator->() const;
template Scaleform::GFx::ZlibSupportBase * Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase>::operator->() const;
template Scaleform::GFx::ParseControl * Scaleform::Ptr<Scaleform::GFx::ParseControl>::GetPtr() const;
