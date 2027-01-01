#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include "BSTArray.h"
#include <new>
#include <type_traits>
#include <utility>
#include <xutility>

// @f4 0x142593040
// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>::`scalar deleting destructor'
namespace f4m_142593050 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_142593050 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142593050() {}
};

struct Callback_142593050 : public CallbackBase_142593050 {
    virtual ~Callback_142593050() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593050
void* scalar_dtor_142593050(Callback_142593050* p, unsigned int flags) {
    p->Callback_142593050::~Callback_142593050();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_142593050

// @f4 0x1425930d0
// bnet::Callback<bnet::UniquePtr<bnet::FileChunk>,bnet::HttpResponseInfo>::`scalar deleting destructor'
namespace f4m_1425930e0 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_1425930e0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425930e0() {}
};

struct Callback_1425930e0 : public CallbackBase_1425930e0 {
    virtual ~Callback_1425930e0() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425930e0
void* scalar_dtor_1425930e0(Callback_1425930e0* p, unsigned int flags) {
    p->Callback_1425930e0::~Callback_1425930e0();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425930e0

// @f4 0x142593160
// bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>,bnet::HttpResponseInfo>::`scalar deleting destructor'
namespace f4m_142593170 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_142593170 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142593170() {}
};

struct Callback_142593170 : public CallbackBase_142593170 {
    virtual ~Callback_142593170() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593170
void* scalar_dtor_142593170(Callback_142593170* p, unsigned int flags) {
    p->Callback_142593170::~Callback_142593170();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_142593170

// @f4 0x1425931f0
// bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>::`scalar deleting destructor'
namespace f4m_142593200 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_142593200 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142593200() {}
};

struct Callback_142593200 : public CallbackBase_142593200 {
    virtual ~Callback_142593200() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593200
void* scalar_dtor_142593200(Callback_142593200* p, unsigned int flags) {
    p->Callback_142593200::~Callback_142593200();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_142593200

// @f4 0x142593280
// bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>::`scalar deleting destructor'
namespace f4m_142593290 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_142593290 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142593290() {}
};

struct Callback_142593290 : public CallbackBase_142593290 {
    virtual ~Callback_142593290() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593290
void* scalar_dtor_142593290(Callback_142593290* p, unsigned int flags) {
    p->Callback_142593290::~Callback_142593290();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_142593290

// @f4 0x142593310
// bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>::`scalar deleting destructor'
namespace f4m_142593320 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_142593320 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142593320() {}
};

struct Callback_142593320 : public CallbackBase_142593320 {
    virtual ~Callback_142593320() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593320
void* scalar_dtor_142593320(Callback_142593320* p, unsigned int flags) {
    p->Callback_142593320::~Callback_142593320();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_142593320

// @f4 0x1425933a0
// bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>,bnet::HttpResponseInfo>::`scalar deleting destructor'
namespace f4m_1425933b0 {
extern "C" {
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct CallbackBase_1425933b0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1425933b0() {}
};

struct Callback_1425933b0 : public CallbackBase_1425933b0 {
    virtual ~Callback_1425933b0() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425933b0
void* scalar_dtor_1425933b0(Callback_1425933b0* p, unsigned int flags) {
    p->Callback_1425933b0::~Callback_1425933b0();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425933b0

// @f4 0x142593430
// bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSModsManager>::`scalar deleting destructor'
namespace f4m_142593440 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143038348[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* bnet_CallbackBind_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_143038348;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142593440
