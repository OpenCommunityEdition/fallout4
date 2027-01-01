#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1426c2ba0
// ??1SessionQuickCreateRequest@bnet@@UEAA@XZ
namespace f4m_1426c2bb0 {
struct Member_1426c2bb0 {
    ~Member_1426c2bb0();   // 0x14260c2a0
};

struct Base_1426c2bb0 {
    virtual ~Base_1426c2bb0();   // 0x14260c030
};

struct HttpRequest_1426c2bb0 : public Base_1426c2bb0 {
    char unk08[0x215d0];
    Member_1426c2bb0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c2bb0();
};

// src: PDB 1.10.155
HttpRequest_1426c2bb0::~HttpRequest_1426c2bb0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c2bb0

// @f4 0x1426c2c00
// ??_GSessionQuickCreateRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426c2c10 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426c2c10 {
    ~Member_1426c2c10();   // 0x14260c2a0
};

struct Base_1426c2c10 {
    virtual ~Base_1426c2c10();   // 0x14260c030
};

struct HttpRequest_1426c2c10 : public Base_1426c2c10 {
    char unk08[0x215d0];
    Member_1426c2c10 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c2c10() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c2c10(HttpRequest_1426c2c10* p, unsigned int flags) {
    p->HttpRequest_1426c2c10::~HttpRequest_1426c2c10();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426c2c10
