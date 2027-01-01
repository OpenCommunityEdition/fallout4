#pragma once
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/imagefiles/render_imagefile.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { class Log; class MemoryHeap; class RefCountImpl; class String; }
namespace Scaleform { namespace GFx { class FileOpener; class ImageCreateInfo; class ImageFileHandlerRegistry; class Movie; struct ExporterInfo; struct ImageCreateExportInfo; }}
namespace Scaleform { namespace Render { class Image; class ImageFileHandler; class ImageSource; class TextureManager; }}

namespace Scaleform {

namespace GFx {

class ImageCreateInfo {
public:
    enum CreateType {
        Create_Protocol,
        Create_FileImage,
        Create_ExportImage,
        Create_SourceImage,
    };
    ImageCreateInfo(Scaleform::GFx::ImageCreateInfo::CreateType aeCreateType, Scaleform::MemoryHeap *apMemoryHeap, unsigned int auiValue, Scaleform::GFx::Resource::ResourceUse aeResourceUse) :
        Type(aeCreateType),
        pHeap(apMemoryHeap),
        Use(auiValue),
        RUse(aeResourceUse),
        pLog(0),
        pFileOpener(0),
        pIFHRegistry(0),
        pMovie(0) {
    }
    void SetStates(Scaleform::Log * plog, Scaleform::GFx::FileOpener * pfileOpener, Scaleform::GFx::ImageFileHandlerRegistry * pifhRegistry) {
        pFileOpener = pfileOpener;
        pLog = plog;
        pIFHRegistry = pifhRegistry;
    }
    Scaleform::MemoryHeap * GetHeap() const;
    Scaleform::Log * GetLog() const;
    Scaleform::GFx::FileOpener * GetFileOpener() const { return pFileOpener; }
    Scaleform::GFx::ImageFileHandlerRegistry * GetImageFileHandlerRegistry() const { return pIFHRegistry; }
    Scaleform::GFx::ImageCreateInfo::CreateType Type;  // 0x0
    Scaleform::MemoryHeap * pHeap;  // 0x8
    unsigned int Use;  // 0x10
    Scaleform::GFx::Resource::ResourceUse RUse;  // 0x14
    Scaleform::Log * pLog;  // 0x18
    Scaleform::GFx::FileOpener * pFileOpener;  // 0x20
    Scaleform::GFx::ImageFileHandlerRegistry * pIFHRegistry;  // 0x28
    Scaleform::GFx::Movie * pMovie;  // 0x30
};

struct ImageCreateExportInfo : public Scaleform::GFx::ImageCreateInfo {
    ImageCreateExportInfo(Scaleform::MemoryHeap *apMemoryHeap, unsigned int auiValue, Scaleform::GFx::Resource::ResourceUse aeResourceUse) :
        Scaleform::GFx::ImageCreateInfo(Scaleform::GFx::ImageCreateInfo::Create_ExportImage, apMemoryHeap, auiValue, aeResourceUse) {
    }
    Scaleform::Render::ImageFileFormat Format;  // 0x38
    const Scaleform::GFx::ExporterInfo * pExporterInfo;  // 0x40
    Scaleform::String ExportName;  // 0x48
    Scaleform::Render::Size<unsigned long> TargetSize;  // 0x50
};

class ImageCreator : public Scaleform::GFx::State {
public:
    enum LoadStage {
        Stage_Load,
        Stage_Bind,
    };
    virtual Scaleform::Render::Image * LoadProtocolImage(const Scaleform::GFx::ImageCreateInfo &, const Scaleform::String &);
    virtual Scaleform::Render::Image * LoadImageFile(const Scaleform::GFx::ImageCreateInfo &, const Scaleform::String &);
    virtual Scaleform::Render::Image * LoadExportedImage(const Scaleform::GFx::ImageCreateExportInfo &, const Scaleform::String &);
    virtual Scaleform::Render::Image * CreateImage(const Scaleform::GFx::ImageCreateInfo &, Scaleform::Render::ImageSource *);
    virtual Scaleform::RefCountImpl * GetBindKey(Scaleform::GFx::ImageCreator::LoadStage) { return 0; }
    ImageCreator(Scaleform::Render::TextureManager *);
    Scaleform::Render::TextureManager * GetTextureManager() const;
private:
    Scaleform::Ptr<Scaleform::Render::TextureManager> pTextureManager;  // 0x18
};

class ImageFileHandlerRegistry : public Scaleform::GFx::State, public Scaleform::Render::ImageFileHandlerRegistry {
public:
    enum InitType {
        NoInit,
        AddDefaultHandlers,
    };
    ImageFileHandlerRegistry(Scaleform::GFx::ImageFileHandlerRegistry::InitType);
    void AddHandler(Scaleform::Render::ImageFileHandler *);
};

}  // namespace GFx

}  // namespace Scaleform
