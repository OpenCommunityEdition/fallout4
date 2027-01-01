#include "f4_common.h"
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x142af5af0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142af5b00 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142af5b00

// @f4 0x142af5b00
// `anonymous namespace'::`dynamic initializer for 'EventQueryPool''   bsgraphicsrenderer.cpp:199
namespace f4m_142af5b10 {
extern "C" void* memset_f(void* dest, int value, size_t count);
extern "C" uint8_t DAT_1461dff00;
extern "C" uint32_t DAT_1461e0700;
extern "C" uint32_t DAT_1461e0800;
extern "C" uint32_t DAT_1461e0780;
extern "C" uint32_t DAT_1461e0880;

extern "C" void init_EventQueryPool()
{
    memset_f(&DAT_1461dff00, 0, 0x800);
    DAT_1461e0700 = 0;
    DAT_1461e0800 = 0;
    DAT_1461e0780 = 0;
    DAT_1461e0880 = 0;
}
}   // namespace f4m_142af5b10

// @f4 0x142af5b40
// `anonymous namespace'::`dynamic initializer for 'FreeCubeMapRenderTargets''   bsgraphicsrenderer.cpp:160
namespace f4m_142af5b50 {
extern unsigned char DAT_1461df980[];
void BSTLocklessQueue_ObjQueueBase_ctor(void*);

void init_FreeCubeMapRenderTargets()
{
    BSTLocklessQueue_ObjQueueBase_ctor(DAT_1461df980);
}
}   // namespace f4m_142af5b50

// @f4 0x142af5b50
// `anonymous namespace'::`dynamic initializer for 'FreeDepthStencilTargets''   bsgraphicsrenderer.cpp:159
namespace f4m_142af5b60 {
extern unsigned char DAT_1461df300[];
void BSTLocklessQueue_ObjQueueBase_ctor_2(void*);

void init_FreeDepthStencilTargets()
{
    BSTLocklessQueue_ObjQueueBase_ctor_2(DAT_1461df300);
}
}   // namespace f4m_142af5b60

// @f4 0x142af5b60
// `anonymous namespace'::`dynamic initializer for 'FreeRenderTargets''   bsgraphicsrenderer.cpp:158
namespace f4m_142af5b70 {
extern unsigned char DAT_1461ddd00[];
void BSTLocklessQueue_ObjQueueBase_ctor_3(void*);

void init_FreeRenderTargets()
{
    BSTLocklessQueue_ObjQueueBase_ctor_3(DAT_1461ddd00);
}
}   // namespace f4m_142af5b70

// @f4 0x142af5bc0
// BSGraphics::`dynamic initializer for 'InputLayoutLock''   bsgraphicsrenderer.cpp:235
namespace f4m_142af5bd0 {
extern unsigned char BSGraphics_InputLayoutLock[];
extern unsigned char BSGraphics_destroy_InputLayoutLock[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_f(void (*)());

void BSGraphics_init_InputLayoutLock()
{
    InitializeCriticalSection(&BSGraphics_InputLayoutLock);
    atexit_f((void (*)())&BSGraphics_destroy_InputLayoutLock);
}
}   // namespace f4m_142af5bd0

// @f4 0x142af5bf0
// BSGraphics::`dynamic initializer for 'OcclusionQueryA''   bsgraphicsrenderer.cpp:8195
namespace f4m_142af5c00 {
struct FUN_142af5c00_Entry
{
    void*    value; // 0x00
    uint32_t count; // 0x08
    uint32_t unk0c;
};

extern FUN_142af5c00_Entry BSGraphics_OcclusionQueryA[256];

// Static initialiser: empty entries with count 1.
void BSGraphics_init_OcclusionQueryA()
{
    FUN_142af5c00_Entry* entry = BSGraphics_OcclusionQueryA;
    for (int32_t i = 0xff; i >= 0; --i)
    {
        entry->value = NULL;
        entry->count = 1;
        ++entry;
    }
}
}   // namespace f4m_142af5c00

// @f4 0x142af5c20
// BSGraphics::`dynamic initializer for 'OcclusionQueryPool''   bsgraphicsrenderer.cpp:8196
namespace f4m_142af5c30 {
extern char BSGraphics_OcclusionQueryPool[0x1000];
extern uint32_t DAT_1461e5100;
extern uint32_t DAT_1461e5180;
extern uint32_t DAT_1461e5200;
extern uint32_t DAT_1461e5280;

// Clears the 4 KB block at 0x1461e4100 and the four counters after it.
void BSGraphics_init_OcclusionQueryPool()
{
    memset(BSGraphics_OcclusionQueryPool, 0, sizeof(BSGraphics_OcclusionQueryPool));
    DAT_1461e5100 = 0;
    DAT_1461e5200 = 0;
    DAT_1461e5180 = 0;
    DAT_1461e5280 = 0;
}
}   // namespace f4m_142af5c30

// @f4 0x142af5c60
// NVHBAO::`dynamic initializer for 'bBackgroundAOEnable''   bsgraphicsrenderer.cpp:105
namespace f4m_142af5c70 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// Dynamic initializer of NVHBAO::bBackgroundAOEnable: files the allocation under context 99 and adds the
// setting to its INI preference collection.
// src: PDB 1.10.155 (0x142af5c70; object at 0x14384f850)

extern SettingT<INIPrefSettingCollection> NVHBAO_bBackgroundAOEnable;   // NVHBAO::bBackgroundAOEnable

void NVHBAO_destroy_bBackgroundAOEnable();   // the setting's dynamic atexit destructor

// The constructor body the game wrote for every setting.
class SettingInitializer : public SettingT<INIPrefSettingCollection>
{
public:
    static void AddToCollection(SettingT<INIPrefSettingCollection>* setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

// The engine files a setting's allocation under memory context 99 for the duration of the call.
struct MemoryContextScope
{
    uint32_t previousContext;
    MemoryContextScope() : previousContext(etMemContextS) { etMemContextS = 99; }
    ~MemoryContextScope() { etMemContextS = previousContext; }
};

void NVHBAO_init_bBackgroundAOEnable()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            MemoryContextScope scope;
            SettingInitializer::AddToCollection(&NVHBAO_bBackgroundAOEnable);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_bBackgroundAOEnable).SettingInit::SettingInit();
    atexit(NVHBAO_destroy_bBackgroundAOEnable);
}
}   // namespace f4m_142af5c70

// @f4 0x142af5cd0
// NVHBAO::`dynamic initializer for 'bBlurEnable''   bsgraphicsrenderer.cpp:89
namespace f4m_142af5ce0 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name NVHBAO_init_bBlurEnable (dynamic initializer for 'bBlurEnable', PC_PDB_2019 0x142af5ce0)

extern SettingT<INIPrefSettingCollection> NVHBAO_bBlurEnable;
extern void NVHBAO_destroy_bBlurEnable();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int NVHBAO_init_bBlurEnable()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&NVHBAO_bBlurEnable);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_bBlurEnable).SettingInit::SettingInit();
    return atexit(NVHBAO_destroy_bBlurEnable);
}
}   // namespace f4m_142af5ce0

// @f4 0x142af5d40
// NVHBAO::`dynamic initializer for 'bBlurSharpnessProfileEnable''   bsgraphicsrenderer.cpp:92
namespace f4m_142af5d50 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name NVHBAO_init_bBlurSharpnessProfileEnable (dynamic initializer for 'bBlurSharpnessProfileEnable', PC_PDB_2019 0x142af5d50)

extern SettingT<INIPrefSettingCollection> NVHBAO_bBlurSharpnessProfileEnable;
extern void NVHBAO_destroy_bBlurSharpnessProfileEnable();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int NVHBAO_init_bBlurSharpnessProfileEnable()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&NVHBAO_bBlurSharpnessProfileEnable);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_bBlurSharpnessProfileEnable).SettingInit::SettingInit();
    return atexit(NVHBAO_destroy_bBlurSharpnessProfileEnable);
}
}   // namespace f4m_142af5d50

// @f4 0x142af5db0
// NVHBAO::`dynamic initializer for 'bDepthThresholdEnable''   bsgraphicsrenderer.cpp:101
namespace f4m_142af5dc0 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name NVHBAO_init_bDepthThresholdEnable (dynamic initializer for 'bDepthThresholdEnable', PC_PDB_2019 0x142af5dc0)

extern SettingT<INIPrefSettingCollection> NVHBAO_bDepthThresholdEnable;
extern void NVHBAO_destroy_bDepthThresholdEnable();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int NVHBAO_init_bDepthThresholdEnable()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&NVHBAO_bDepthThresholdEnable);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_bDepthThresholdEnable).SettingInit::SettingInit();
    return atexit(NVHBAO_destroy_bDepthThresholdEnable);
}
}   // namespace f4m_142af5dc0

// @f4 0x142af5e20
// NVHBAO::`dynamic initializer for 'bEnable''   bsgraphicsrenderer.cpp:84
namespace f4m_142af5e30 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name NVHBAO_init_bEnable (dynamic initializer for 'bEnable', PC_PDB_2019 0x142af5e30)

extern SettingT<INIPrefSettingCollection> NVHBAO_bEnable;
extern void NVHBAO_destroy_bEnable();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int NVHBAO_init_bEnable()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&NVHBAO_bEnable);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_bEnable).SettingInit::SettingInit();
    return atexit(NVHBAO_destroy_bEnable);
}
}   // namespace f4m_142af5e30

// @f4 0x142af5e90
// BSGraphics::`dynamic initializer for 'bShaderCache''   bsgraphicsrenderer.cpp:208
namespace f4m_142af5ea0 {
// src: placeholder name BSGraphics_init_bShaderCache (dynamic initializer for 'bShaderCache', PC_PDB_2019 0x142af5ea0)

extern SettingT<INISettingCollection> BSGraphics_bShaderCache;
extern void BSGraphics_destroy_bShaderCache();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&BSGraphics_bShaderCache);
    }
};

int BSGraphics_init_bShaderCache()
{
    reinterpret_cast<SettingInit &>(BSGraphics_bShaderCache).SettingInit::SettingInit();
    return atexit(BSGraphics_destroy_bShaderCache);
}
}   // namespace f4m_142af5ea0

// @f4 0x142af5f00
// NVHBAO::`dynamic initializer for 'eBlurRadius''   bsgraphicsrenderer.cpp:90
namespace f4m_142af5f10 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name NVHBAO_init_eBlurRadius (dynamic initializer for 'eBlurRadius', PC_PDB_2019 0x142af5f10)

extern SettingT<INIPrefSettingCollection> NVHBAO_eBlurRadius;
extern void NVHBAO_destroy_eBlurRadius();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int NVHBAO_init_eBlurRadius()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&NVHBAO_eBlurRadius);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_eBlurRadius).SettingInit::SettingInit();
    return atexit(NVHBAO_destroy_eBlurRadius);
}
}   // namespace f4m_142af5f10

// @f4 0x142af5f70
// NVHBAO::`dynamic initializer for 'eDepthClampMode''   bsgraphicsrenderer.cpp:100
namespace f4m_142af5f80 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name NVHBAO_init_eDepthClampMode (dynamic initializer for 'eDepthClampMode', PC_PDB_2019 0x142af5f80)

extern SettingT<INIPrefSettingCollection> NVHBAO_eDepthClampMode;
extern void NVHBAO_destroy_eDepthClampMode();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int NVHBAO_init_eDepthClampMode()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&NVHBAO_eDepthClampMode);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_eDepthClampMode).SettingInit::SettingInit();
    return atexit(NVHBAO_destroy_eDepthClampMode);
}
}   // namespace f4m_142af5f80
