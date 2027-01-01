#include "f4_common.h"
#include "Setting.h"

// @f4 0x142af5fe0
// NVHBAO::`dynamic initializer for 'fBackgroundAOViewDepth''   bsgraphicsrenderer.cpp:106
namespace f4m_142af5ff0 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

// SettingT<INIPrefSettingCollection>::InitCollection (src: f4decomp symbol map)
void SettingT_InitCollection();
// SettingT<INIPrefSettingCollection>::pCollection (src: f4decomp symbol map)
extern INIPrefSettingCollection* SettingT_pCollection;
extern SettingT<INIPrefSettingCollection> NVHBAO_fBackgroundAOViewDepth;
void NVHBAO_destroy_fBackgroundAOViewDepth();
int atexit_f(void (*destructor)());

class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS)
    {
        etMemContextS = context;
    }

    ~MemoryContextScope()
    {
        etMemContextS = saved;
    }

private:
    uint32_t saved;
};

void NVHBAO_init_fBackgroundAOViewDepth()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            MemoryContextScope scope(99);
            SettingT_InitCollection();
            SettingT_pCollection->Add(&NVHBAO_fBackgroundAOViewDepth);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fBackgroundAOViewDepth).SettingInit::SettingInit();
    atexit_f(NVHBAO_destroy_fBackgroundAOViewDepth);
}
}   // namespace f4m_142af5ff0

// @f4 0x142af6060
// NVHBAO::`dynamic initializer for 'fBias''   bsgraphicsrenderer.cpp:86
namespace f4m_142af6070 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

void NVHBAO_destroy_fBias();
extern Setting NVHBAO_fBias; // src: fBias:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemoryContext() { etMemContextS = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void NVHBAO_init_fBias();
};

// src: dynamic initializer of the INI preference setting fBias:NVHBAO
void SettingInitializer::NVHBAO_init_fBias()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&NVHBAO_fBias);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fBias).SettingInit::SettingInit();
    atexit(NVHBAO_destroy_fBias);
}
}   // namespace f4m_142af6070

// @f4 0x142af60e0
// NVHBAO::`dynamic initializer for 'fBlurSharpness''   bsgraphicsrenderer.cpp:91
namespace f4m_142af60f0 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

void NVHBAO_destroy_fBlurSharpness();
extern Setting NVHBAO_fBlurSharpness; // src: fBlurSharpness:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemoryContext() { etMemContextS = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void NVHBAO_init_fBlurSharpness();
};

// src: dynamic initializer of the INI preference setting fBlurSharpness:NVHBAO
void SettingInitializer::NVHBAO_init_fBlurSharpness()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&NVHBAO_fBlurSharpness);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fBlurSharpness).SettingInit::SettingInit();
    atexit(NVHBAO_destroy_fBlurSharpness);
}
}   // namespace f4m_142af60f0

// @f4 0x142af6160
// NVHBAO::`dynamic initializer for 'fBlurSharpnessProfileBackgroundViewDepth''   bsgraphicsrenderer.cpp:95
namespace f4m_142af6170 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

void NVHBAO_destroy_fBlurSharpnessProfileBackgroundViewDepth();
extern Setting NVHBAO_fBlurSharpnessProfileBackgroundViewDepth; // src: fBlurSharpnessProfileBackgroundViewDepth:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemoryContext() { etMemContextS = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void NVHBAO_init_fBlurSharpnessProfileBackgroundViewDepth();
};

// src: dynamic initializer of the INI preference setting fBlurSharpnessProfileBackgroundViewDepth:NVHBAO
void SettingInitializer::NVHBAO_init_fBlurSharpnessProfileBackgroundViewDepth()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&NVHBAO_fBlurSharpnessProfileBackgroundViewDepth);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fBlurSharpnessProfileBackgroundViewDepth).SettingInit::SettingInit();
    atexit(NVHBAO_destroy_fBlurSharpnessProfileBackgroundViewDepth);
}
}   // namespace f4m_142af6170

// @f4 0x142af61e0
// NVHBAO::`dynamic initializer for 'fBlurSharpnessProfileForegroundSharpnessScale''   bsgraphicsrenderer.cpp:93
namespace f4m_142af61f0 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

void NVHBAO_destroy_fBlurSharpnessProfileForegroundSharpnessScale();
extern Setting NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale; // src: fBlurSharpnessProfileForegroundSharpnessScale:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemoryContext() { etMemContextS = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void NVHBAO_init_fBlurSharpnessProfileForegroundSharpnessScale();
};

// src: dynamic initializer of the INI preference setting fBlurSharpnessProfileForegroundSharpnessScale:NVHBAO
void SettingInitializer::NVHBAO_init_fBlurSharpnessProfileForegroundSharpnessScale()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale).SettingInit::SettingInit();
    atexit(NVHBAO_destroy_fBlurSharpnessProfileForegroundSharpnessScale);
}
}   // namespace f4m_142af61f0

// @f4 0x142af6260
// NVHBAO::`dynamic initializer for 'fBlurSharpnessProfileForegroundViewDepth''   bsgraphicsrenderer.cpp:94
namespace f4m_142af6270 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

void NVHBAO_destroy_fBlurSharpnessProfileForegroundViewDepth();
extern Setting NVHBAO_fBlurSharpnessProfileForegroundViewDepth; // src: fBlurSharpnessProfileForegroundViewDepth:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemoryContext() { etMemContextS = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void NVHBAO_init_fBlurSharpnessProfileForegroundViewDepth();
};

// src: dynamic initializer of the INI preference setting fBlurSharpnessProfileForegroundViewDepth:NVHBAO
void SettingInitializer::NVHBAO_init_fBlurSharpnessProfileForegroundViewDepth()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&NVHBAO_fBlurSharpnessProfileForegroundViewDepth);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fBlurSharpnessProfileForegroundViewDepth).SettingInit::SettingInit();
    atexit(NVHBAO_destroy_fBlurSharpnessProfileForegroundViewDepth);
}
}   // namespace f4m_142af6270

// @f4 0x142af62e0
// NVHBAO::`dynamic initializer for 'fCoarseAO''   bsgraphicsrenderer.cpp:99
namespace f4m_142af62f0 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

void NVHBAO_destroy_fCoarseAO();
extern Setting NVHBAO_fCoarseAO; // src: fCoarseAO:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemoryContext() { etMemContextS = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void NVHBAO_init_fCoarseAO();
};

// src: dynamic initializer of the INI preference setting fCoarseAO:NVHBAO
void SettingInitializer::NVHBAO_init_fCoarseAO()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&NVHBAO_fCoarseAO);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fCoarseAO).SettingInit::SettingInit();
    atexit(NVHBAO_destroy_fCoarseAO);
}
}   // namespace f4m_142af62f0

// @f4 0x142af6360
// NVHBAO::`dynamic initializer for 'fDepthThresholdMaxViewDepth''   bsgraphicsrenderer.cpp:102
namespace f4m_142af6370 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

void NVHBAO_destroy_fDepthThresholdMaxViewDepth();
extern Setting NVHBAO_fDepthThresholdMaxViewDepth; // src: fDepthThresholdMaxViewDepth:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemoryContext() { etMemContextS = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void NVHBAO_init_fDepthThresholdMaxViewDepth();
};

// src: dynamic initializer of the INI preference setting fDepthThresholdMaxViewDepth:NVHBAO
void SettingInitializer::NVHBAO_init_fDepthThresholdMaxViewDepth()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&NVHBAO_fDepthThresholdMaxViewDepth);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fDepthThresholdMaxViewDepth).SettingInit::SettingInit();
    atexit(NVHBAO_destroy_fDepthThresholdMaxViewDepth);
}
}   // namespace f4m_142af6370

// @f4 0x142af63e0
// NVHBAO::`dynamic initializer for 'fDepthThresholdSharpness''   bsgraphicsrenderer.cpp:103
namespace f4m_142af63f0 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

void NVHBAO_destroy_fDepthThresholdSharpness();
extern Setting NVHBAO_fDepthThresholdSharpness; // src: fDepthThresholdSharpness:NVHBAO

// src: reasoned name, restores the thread memory context on scope exit
struct AutoMemoryContext {
    uint32_t previous;
    AutoMemoryContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemoryContext() { etMemContextS = previous; }
};

// src: reasoned name, derives to reach SettingT's protected statics
struct SettingInitializer : SettingT<INIPrefSettingCollection> {
    static void NVHBAO_init_fDepthThresholdSharpness();
};

// src: dynamic initializer of the INI preference setting fDepthThresholdSharpness:NVHBAO
void SettingInitializer::NVHBAO_init_fDepthThresholdSharpness()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            AutoMemoryContext context(99);
            InitCollection();
            pCollection->Add(&NVHBAO_fDepthThresholdSharpness);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fDepthThresholdSharpness).SettingInit::SettingInit();
    atexit(NVHBAO_destroy_fDepthThresholdSharpness);
}
}   // namespace f4m_142af63f0

// @f4 0x142af6460
// NVHBAO::`dynamic initializer for 'fDetailAO''   bsgraphicsrenderer.cpp:98
namespace f4m_142af6470 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

extern Setting NVHBAO_fDetailAO;
extern INIPrefSettingCollection* SettingT_pCollection;
__declspec(noalias) unsigned int SettingT_InitCollection() throw();
void NVHBAO_destroy_fDetailAO();
int atexit_f(void (*apFunc)());

struct MemoryContextScope
{
    unsigned int m_saved;
    MemoryContextScope(uint32_t context) : m_saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = m_saved; }
    MemoryContextScope& operator=(const MemoryContextScope& rhs_) { m_saved = rhs_.m_saved; return *this; }
};

static inline void Help_1()
{
    atexit_f(NVHBAO_destroy_fDetailAO);
}

void NVHBAO_init_fDetailAO()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            MemoryContextScope scope(99);
            SettingT_InitCollection();
            SettingT_pCollection->Add(&NVHBAO_fDetailAO);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fDetailAO).SettingInit::SettingInit();
    {
        atexit_f(NVHBAO_destroy_fDetailAO);
    }
}
}   // namespace f4m_142af6470

// @f4 0x142af64e0
// NVHBAO::`dynamic initializer for 'fPowerExponent''   bsgraphicsrenderer.cpp:87
namespace f4m_142af64f0 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

extern Setting NVHBAO_fPowerExponent;
extern INIPrefSettingCollection* SettingT_pCollection;
__declspec(noalias) unsigned int SettingT_InitCollection() throw();
void NVHBAO_destroy_fPowerExponent();
int atexit_f(void (*apFunc)());

struct MemoryContextScope
{
    unsigned int m_saved;
    MemoryContextScope(uint32_t context) : m_saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = m_saved; }
    MemoryContextScope& operator=(const MemoryContextScope& rhs_) { m_saved = rhs_.m_saved; return *this; }
};

static inline void Help_1()
{
    atexit_f(NVHBAO_destroy_fPowerExponent);
}

void NVHBAO_init_fPowerExponent()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            MemoryContextScope scope(99);
            SettingT_InitCollection();
            SettingT_pCollection->Add(&NVHBAO_fPowerExponent);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fPowerExponent).SettingInit::SettingInit();
    {
        atexit_f(NVHBAO_destroy_fPowerExponent);
    }
}
}   // namespace f4m_142af64f0

// @f4 0x142af6560
// NVHBAO::`dynamic initializer for 'fRadius''   bsgraphicsrenderer.cpp:85
namespace f4m_142af6570 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

extern Setting NVHBAO_fRadius;
extern INIPrefSettingCollection* SettingT_pCollection;
__declspec(noalias) unsigned int SettingT_InitCollection() throw();
void NVHBAO_destroy_fRadius();
int atexit_f(void (*apFunc)());

struct MemoryContextScope
{
    unsigned int m_saved;
    MemoryContextScope(uint32_t context) : m_saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = m_saved; }
    MemoryContextScope& operator=(const MemoryContextScope& rhs_) { m_saved = rhs_.m_saved; return *this; }
};

static inline void Help_1()
{
    atexit_f(NVHBAO_destroy_fRadius);
}

void NVHBAO_init_fRadius()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            MemoryContextScope scope(99);
            SettingT_InitCollection();
            SettingT_pCollection->Add(&NVHBAO_fRadius);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_fRadius).SettingInit::SettingInit();
    {
        atexit_f(NVHBAO_destroy_fRadius);
    }
}
}   // namespace f4m_142af6570
