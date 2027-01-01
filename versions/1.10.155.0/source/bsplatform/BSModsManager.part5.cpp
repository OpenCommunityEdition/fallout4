#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include "BSTArray.h"
#include <new>
#include <type_traits>
#include <utility>
#include <xutility>

// @f4 0x142593480
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >,16,1,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,
namespace f4m_142593490 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_142593490 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142593490() {}
};

struct Callback_142593490 : public CallbackBase_142593490 {
    virtual ~Callback_142593490() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593490
void* scalar_dtor_142593490(Callback_142593490* p, unsigned int flags) {
    p->Callback_142593490::~Callback_142593490();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_142593490

// @f4 0x142593510
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::`sc
namespace f4m_142593520 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_142593520 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142593520() {}
};

struct Callback_142593520 : public CallbackBase_142593520 {
    virtual ~Callback_142593520() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593520
void* scalar_dtor_142593520(Callback_142593520* p, unsigned int flags) {
    p->Callback_142593520::~Callback_142593520();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_142593520

// @f4 0x1425935a0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::`scalar deleting destructor'
namespace f4m_1425935b0 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_1425935b0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425935b0() {}
};

struct Callback_1425935b0 : public CallbackBase_1425935b0 {
    virtual ~Callback_1425935b0() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425935b0
void* scalar_dtor_1425935b0(Callback_1425935b0* p, unsigned int flags) {
    p->Callback_1425935b0::~Callback_1425935b0();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425935b0

// @f4 0x142593630
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::`scalar deleting destructor'
namespace f4m_142593640 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_142593640 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142593640() {}
};

struct Callback_142593640 : public CallbackBase_142593640 {
    virtual ~Callback_142593640() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593640
void* scalar_dtor_142593640(Callback_142593640* p, unsigned int flags) {
    p->Callback_142593640::~Callback_142593640();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_142593640

// @f4 0x1425936c0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::`scalar deleting destructor'
namespace f4m_1425936d0 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_1425936d0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425936d0() {}
};

struct Callback_1425936d0 : public CallbackBase_1425936d0 {
    virtual ~Callback_1425936d0() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425936d0
void* scalar_dtor_1425936d0(Callback_1425936d0* p, unsigned int flags) {
    p->Callback_1425936d0::~Callback_1425936d0();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425936d0

// @f4 0x142593750
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::`scalar deleting destructor'
namespace f4m_142593760 {
class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
};
extern char DAT_1438cc980[];       // MemoryManager singleton buffer
extern uint32_t DAT_1438cce00;     // MemoryManager init fence
inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSPlatform { class BSModsManager; }
namespace bnet {
class HttpResponseInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
};
class UgcCreationResult;
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);
    UniquePtr() : m_ptr(0), m_deleter(0) {}
    UniquePtr(UniquePtr&& o) : m_ptr(o.m_ptr), m_deleter(o.m_deleter) { o.m_ptr = 0; o.m_deleter = 0; }
    ~UniquePtr() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
    T* m_ptr;          // 00
    Deleter m_deleter; // 08
};
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    uint64_t m_operationId;   // 08
};
template <class T, class S>
class Callback : public BaseCallback {
public:
    virtual ~Callback() {}
    T&& MoveData();
    bool m_dataSet;     // 10
    T m_data;           // 18
    uint64_t m_error;   // 28
    S m_status;         // 30
};
}

namespace bnet {
template <class CB, class L>
class CallbackBind : public CB {
public:
    static void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    void* bnet_CallbackBind_scalar_deleting_destructor(unsigned int auiFlags);
    L* m_listener;   // 458
    void* m_fct;     // 460
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>, bnet::HttpResponseInfo>, BSPlatform::BSModsManager> UgcCallbackBind;

// src: PC_PDB_2019 0x142593760 (CallbackBind::`scalar deleting destructor')
template <>
void* UgcCallbackBind::bnet_CallbackBind_scalar_deleting_destructor(unsigned int auiFlags) {
    this->UgcCallbackBind::~CallbackBind();
    if (auiFlags & 1)
        UgcCallbackBind::operator delete(this);
    return this;
}
}   // namespace f4m_142593760

// @f4 0x1425937e0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::`scalar deleting destructor'
namespace f4m_1425937f0 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_1425937f0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425937f0() {}
};

struct Callback_1425937f0 : public CallbackBase_1425937f0 {
    virtual ~Callback_1425937f0() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425937f0
void* scalar_dtor_1425937f0(Callback_1425937f0* p, unsigned int flags) {
    p->Callback_1425937f0::~Callback_1425937f0();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425937f0

// @f4 0x142593870
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::`scalar deleting destructor'
namespace f4m_142593880 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_142593880 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142593880() {}
};

struct Callback_142593880 : public CallbackBase_142593880 {
    virtual ~Callback_142593880() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593880
void* scalar_dtor_142593880(Callback_142593880* p, unsigned int flags) {
    p->Callback_142593880::~Callback_142593880();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_142593880
