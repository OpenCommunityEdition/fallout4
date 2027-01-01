#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1426560f0
// ??$SetData@AEA_N@?$Callback@_NVHttpResponseInfo@bnet@@@bnet@@QEAAXAEA_N@Z
namespace f4m_142656100 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned char u10;
	unsigned char u11;
};

struct Arg1
{
	unsigned char u0;
};



void bnet_Callback_SetData(Object* apThis, Arg1* apArg1)
{
	apThis->u10 = 1;
	unsigned char v0 = apArg1->u0;
	apThis->u11 = (unsigned char)v0;
}
}   // namespace f4m_142656100

// @f4 0x1426561f0
// ??1IsAccountLinkableRequest@bnet@@UEAA@XZ
namespace f4m_142656200 {
struct Member_142656200 {
    ~Member_142656200();   // 0x14260c2a0
};

struct Base_142656200 {
    virtual ~Base_142656200();   // 0x14260c030
};

struct HttpRequest_142656200 : public Base_142656200 {
    char unk08[0x215d0];
    Member_142656200 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142656200();
};

// src: PDB 1.10.155
HttpRequest_142656200::~HttpRequest_142656200() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142656200

// @f4 0x142656250
// ??_GIsAccountLinkableRequest@bnet@@UEAAPEAXI@Z
namespace f4m_142656260 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142656260 {
    ~Member_142656260();   // 0x14260c2a0
};

struct Base_142656260 {
    virtual ~Base_142656260();   // 0x14260c030
};

struct HttpRequest_142656260 : public Base_142656260 {
    char unk08[0x215d0];
    Member_142656260 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142656260() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142656260(HttpRequest_142656260* p, unsigned int flags) {
    p->HttpRequest_142656260::~HttpRequest_142656260();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142656260

// @f4 0x142656460
// ?GetAdditionalInfo@IsAccountLinkableRequest@bnet@@MEBAPEBDHH@Z
namespace f4m_142656470 {
// twin propagate: copied from matched 0x14264cd40 (byte-identical normalised body), references renamed positionally

struct LegalDocResponse {
  char pad0[0x248];
  char additionalInfo[1];
};

struct AcceptLegalDocRequest {
  char pad0[0x22648];
  const LegalDocResponse *response;
};

extern const char DAT_143059ea8[];
extern const char DAT_143059ef0[];
extern const char *bnet_BaseHttpRequest_GetAdditionalInfo(const AcceptLegalDocRequest *, int, int);

static const char *GetStatusInfo(int statusCode)
{
  switch (statusCode) {
  case 400:
    return DAT_143059ea8;
  case 401:
    return DAT_143059ef0;
  default:
    return 0;
  }
}

const char *bnet_IsAccountLinkableRequest_GetAdditionalInfo(const AcceptLegalDocRequest *self, int statusCode, int errorCode)
{
  const char *info = GetStatusInfo(statusCode);
  if (info) {
    return info;
  }
  if (self->response) {
    return self->response->additionalInfo;
  }
  return bnet_BaseHttpRequest_GetAdditionalInfo(self, statusCode, errorCode);
}
}   // namespace f4m_142656470
