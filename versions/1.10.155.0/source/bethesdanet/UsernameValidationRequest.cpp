#include "f4_common.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x14265cc30
// ??1UsernameValidationRequest@bnet@@UEAA@XZ
namespace f4m_14265cc40 {
struct Member_14265cc40 {
    ~Member_14265cc40();   // 0x14260c2a0
};

struct Base_14265cc40 {
    virtual ~Base_14265cc40();   // 0x14260c030
};

struct HttpRequest_14265cc40 : public Base_14265cc40 {
    char unk08[0x215d0];
    Member_14265cc40 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14265cc40();
};

// src: PDB 1.10.155
HttpRequest_14265cc40::~HttpRequest_14265cc40() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14265cc40

// @f4 0x14265cc90
// ??_GUsernameValidationRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14265cca0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14265cca0 {
    ~Member_14265cca0();   // 0x14260c2a0
};

struct Base_14265cca0 {
    virtual ~Base_14265cca0();   // 0x14260c030
};

struct HttpRequest_14265cca0 : public Base_14265cca0 {
    char unk08[0x215d0];
    Member_14265cca0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14265cca0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14265cca0(HttpRequest_14265cca0* p, unsigned int flags) {
    p->HttpRequest_14265cca0::~HttpRequest_14265cca0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14265cca0

// @f4 0x14265ce20
// ?GetAdditionalInfo@UsernameValidationRequest@bnet@@MEBAPEBDHH@Z
namespace f4m_14265ce30 {
// The text returned for the special message kind.
// src: string in the executable ("Possible causes:")
extern "C" char DAT_14305c3a0[];

// Looks up the message text of a child object.
// src: reasoned name
extern "C" char* bnet_BaseHttpRequest_GetAdditionalInfo(void* self, int32_t kind);

// A child object whose message text starts at 0x248.
// src: reasoned name
struct ChildText {
    uint8_t pad00[0x248];
    char text[1];  // 0x248
};

// An object that caches its child at 0x22648.
// src: reasoned name
struct MessageOwner {
    uint8_t pad00[0x22648];
    ChildText* child;  // 0x22648
};

// Returns the message text for the requested kind.
// src: reasoned name
char* MessageOwner_GetText(MessageOwner* self, int32_t kind)
{
    if (kind == 0x191)
        return DAT_14305c3a0;

    ChildText* child = self->child;
    if (child != NULL) {
        char* text = child->text;
        return text;
    }

    char* text = bnet_BaseHttpRequest_GetAdditionalInfo(self, kind);
    return text;
}
}   // namespace f4m_14265ce30
