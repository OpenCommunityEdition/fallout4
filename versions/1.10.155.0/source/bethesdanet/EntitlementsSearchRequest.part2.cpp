#include "f4_common.h"
#include <vector>
#include <stdint.h>
#include <string.h>

// @f4 0x142674600
// ??1SearchRequest@Entitlements@bnet@@UEAA@XZ
namespace f4m_142674610 {
struct Member_142674610 {
    ~Member_142674610();   // 0x14260c2a0
};

struct Base_142674610 {
    virtual ~Base_142674610();   // 0x14260c030
};

struct HttpRequest_142674610 : public Base_142674610 {
    char unk08[0x215d0];
    Member_142674610 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142674610();
};

// src: PDB 1.10.155
HttpRequest_142674610::~HttpRequest_142674610() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142674610

// @f4 0x142674660
// ??_GSearchRequest@Entitlements@bnet@@UEAAPEAXI@Z
namespace f4m_142674670 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142674670 {
    ~Member_142674670();   // 0x14260c2a0
};

struct Base_142674670 {
    virtual ~Base_142674670();   // 0x14260c030
};

struct HttpRequest_142674670 : public Base_142674670 {
    char unk08[0x215d0];
    Member_142674670 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142674670() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142674670(HttpRequest_142674670* p, unsigned int flags) {
    p->HttpRequest_142674670::~HttpRequest_142674670();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142674670
