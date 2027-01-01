#include "f4_common.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x1422fcc00
// Scaleform::GFx::ImageCreator::ImageCreator   gfx_imagecreator.cpp:48
namespace f4m_1422fcc10 {
extern void* DAT_142ee9160[];
extern void Scaleform_RefCountImpl_AddRef(void*);

struct TextureManager_1422fcc10;

namespace Scaleform {
class RefCountImplCore {
public:
    volatile int RefCount;
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();
};
}

class ImageCreator_1422fcc10 : public Scaleform::RefCountImplCore {
public:
    int unk10;
    TextureManager_1422fcc10* pTextureManager;
    ImageCreator_1422fcc10(TextureManager_1422fcc10* textureManager);
};

// src: PC_PDB_2019 0x1422fcc10
ImageCreator_1422fcc10::ImageCreator_1422fcc10(TextureManager_1422fcc10* textureManager)
{
    unk10 = 14;
    *(void***)this = DAT_142ee9160;
    if (textureManager)
        Scaleform_RefCountImpl_AddRef(textureManager);
    pTextureManager = textureManager;
}
}   // namespace f4m_1422fcc10

// @f4 0x1422fcc70
// Scaleform::GFx::ImageFileHandlerRegistry::ImageFileHandlerRegistry   gfx_imagecreator.cpp:168
namespace f4m_1422fcc80 {
// vftables of GFx::ImageFileHandlerRegistry (State part, Render::ImageFileHandlerRegistry part)
extern const void* const DAT_142ee9190[];
extern const void* const DAT_142ee9198[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class T>
    class ArrayLH
    {
    public:
        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    namespace Render
    {
        class ImageFileHandler
        {
        public:
            virtual ~ImageFileHandler();
        };

        class ImageFileHandlerRegistry
        {
        public:
            ImageFileHandlerRegistry(unsigned handlerCount, ...);
            virtual ~ImageFileHandlerRegistry();

            void AddHandler(ImageFileHandler* handler);

            ArrayLH<ImageFileHandler*> Handlers;
        };
    }
}

// the built-in image file readers' singleton instances
extern Scaleform::Render::ImageFileHandler SIF_FileReader_Instance;
extern Scaleform::Render::ImageFileHandler TGA_FileReader_Instance;
extern Scaleform::Render::ImageFileHandler PNG_FileReader_Instance;
extern Scaleform::Render::ImageFileHandler DDS_FileReader_Instance;

namespace Scaleform
{
    namespace GFx
    {
        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_ImageFileHandlerRegistry = 15
            };

            State(StateType st) : SType(st) {}
            virtual ~State();

            StateType SType;
        };

        // The game's vftables for this class (DAT_142ee9190 / DAT_142ee9198) have no
        // symbol-map names, so the ctor stores them by hand.
        class __declspec(novtable) ImageFileHandlerRegistry : public State, public Render::ImageFileHandlerRegistry
        {
        public:
            enum InitType
            {
                InitNone,
                InitDefault
            };

            ImageFileHandlerRegistry(InitType init = InitDefault);
        };

        // src: PC_PDB_2019 0x1422fcc80
        ImageFileHandlerRegistry::ImageFileHandlerRegistry(InitType init) : State(State_ImageFileHandlerRegistry), Render::ImageFileHandlerRegistry(0)
        {
            *reinterpret_cast<const void* const**>(static_cast<State*>(this)) = DAT_142ee9190;
            *reinterpret_cast<const void* const**>(static_cast<Render::ImageFileHandlerRegistry*>(this)) = DAT_142ee9198;
            switch (init)
            {
            case InitDefault:
                AddHandler(&SIF_FileReader_Instance);
                AddHandler(&TGA_FileReader_Instance);
                AddHandler(&PNG_FileReader_Instance);
                AddHandler(&DDS_FileReader_Instance);
                break;
            default:
                break;
            }
        }
    }
}
}   // namespace f4m_1422fcc80

// @f4 0x1422fcd20
// Scaleform::GFx::ImageFileHandlerRegistry::~ImageFileHandlerRegistry
namespace f4m_1422fcd30 {
namespace Scaleform {

// The global allocator interface; Free is its thirteenth virtual function.
class MemoryHeap {
public:
    virtual void Unknown00() = 0;
    virtual void Unknown01() = 0;
    virtual void Unknown02() = 0;
    virtual void Unknown03() = 0;
    virtual void Unknown04() = 0;
    virtual void Unknown05() = 0;
    virtual void Unknown06() = 0;
    virtual void Unknown07() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown09() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown11() = 0;
    virtual void Free(void* block) = 0;
};

// Memory::pGlobalHeap
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The reference count base of GFx::State; its destructor lives in another unit.
class RefCountImpl_FUN_14210ead0 {
public:
    virtual ~RefCountImpl_FUN_14210ead0();

    int32_t refCount;
};

namespace GFx {

class State : public RefCountImpl_FUN_14210ead0 {
public:
    virtual ~State() {}

    uint32_t stateType;
};

}   // namespace GFx

namespace Render {

class ImageFileHandler;

// The virtual function table of Render::ImageFileHandlerRegistry
extern const void* DAT_142ee9150[];

// Render::ImageFileHandlerRegistry: the list of image file handlers. Its virtual function table pointer is a plain
// field until the shared symbol map names that table.
class ImageFileHandlerRegistry {
public:
    ~ImageFileHandlerRegistry()
    {
        vtable = DAT_142ee9150;
    }

    const void* const* vtable;

    struct HandlerArray {
        ~HandlerArray()
        {
            if (data)
                Scaleform_Memory_pGlobalHeap->Free(data);
        }
        ImageFileHandler** data;
        uint64_t size;
        uint64_t capacity;
    } handlers;
};

}   // namespace Render

namespace GFx {

// The destructor is the implicit one: it defines no virtual function table store of its own.
// src: PC_PDB_2019 0x1422fcd30
class ImageFileHandlerRegistry : public State, public Render::ImageFileHandlerRegistry {
};

}   // namespace GFx

// The unit creates its registries on the heap; creating one defines the class's destructor here.
template <class T>
T* NewState()
{
    return new T;
}

template GFx::ImageFileHandlerRegistry* NewState<GFx::ImageFileHandlerRegistry>();

}   // namespace Scaleform
}   // namespace f4m_1422fcd30

