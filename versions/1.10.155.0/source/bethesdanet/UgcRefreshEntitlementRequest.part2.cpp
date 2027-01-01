#include "f4_common.h"
#include <intrin.h>

// @f4 0x14263faa0
// ??0RefreshEntitlementRequest@Ugc@bnet@@QEAA@AEBVInternalUser@2@AEBVGlobalInfo@2@V?$ArrayView@PEBD@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_14263fab0 {
// src: PC_PDB_2019 0x14260aed0
struct _FUN_14260aed0
{
    _FUN_14260aed0(unsigned, const void*, const void*, unsigned, const void*, bool);
    virtual ~_FUN_14260aed0();
};

// A declared-only destructor gives the construction an unwind state.
struct UnwindBase_14263fab0 { ~UnwindBase_14263fab0(); };

// src: PC_PDB_2019 0x142674f30
struct ToValue_14263fab0
{
    const char* data;
    unsigned char gap08[8];
    const char* inlineEnd;
    unsigned char gap18[8];
    char inlineBuffer[0x10];
    unsigned char tail[0x700];

};

struct ArrayView_14263fab0
{
    const char** data;
    size_t count;
    ArrayView_14263fab0(const ArrayView_14263fab0&);
};

struct Params_14263fab0
{
};

namespace bnet { namespace Ugc {

// src: PC_PDB_2019 0x14263fab0
struct RefreshEntitlementRequest : UnwindBase_14263fab0, _FUN_14260aed0
{
    unsigned char pad[0x215d0];
    Params_14263fab0 params;

    RefreshEntitlementRequest(const void* user, const void* global,
                              ArrayView_14263fab0 products, const void* callback);
};

}}

extern "C" void bnet_BaseHttpRequest_AddBNETKey(void*);
extern "C" void bnet_BaseHttpRequest_AddFingerprint(void*);
extern "C" void bnet_BaseHttpRequest_AddUserToken(void*, const void*);
extern "C" void bnet_BaseHttpRequest_AddContentType(void*, const char*);
extern "C" void impl_JsonBuilder_ObjectBegin(void*);
extern "C" void impl_JsonBuilder_ArrayBegin(void*, const char*);
extern "C" void impl_JsonBuilder_AddSeparator(void*);
extern "C" void* detail_ToValue_ctor(void*, const char*);
extern "C" size_t impl_StringUtil_CodePointLength(const char*);
extern "C" void detail_FixedString_Append(void*, const char*, size_t);
extern "C" void impl_JsonBuilder_ArrayEnd(void*);
extern "C" void impl_JsonBuilder_ObjectEnd(void*);
extern "C" void bnet_Logger_Log(int, const char*, const char*);
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char DAT_1430383c0[];
extern void (*DAT_1465a34c0)(const char*);
extern unsigned char DAT_1430575b8[];

bnet::Ugc::RefreshEntitlementRequest::RefreshEntitlementRequest(
    const void* user, const void* global, ArrayView_14263fab0 products, const void* callback)
    : UnwindBase_14263fab0(),
      _FUN_14260aed0(6, global, "/ugc-content/refresh-entitlement", 2, callback, false)
{
    *(void**)this = DAT_1430575b8;
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken(this, user);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
    void* json = &this->params;
    impl_JsonBuilder_ObjectBegin(json);
    impl_JsonBuilder_ArrayBegin(json, "products");

    const char** item = products.data;
    const char** end = item + products.count;
    while (item != end)
    {
        const char* productId = *item;
        impl_JsonBuilder_AddSeparator(json);
        ToValue_14263fab0 value;
        ToValue_14263fab0* str = (ToValue_14263fab0*)detail_ToValue_ctor(&value, productId);
        __nop();
        const char* text = str->data;
        if (str->inlineEnd == text)
            text = str->inlineBuffer;
        if (text == 0)
        {
            if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
                bnet_Logger_Log((int)(size_t)text + 4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        else
        {
            size_t hash = impl_StringUtil_CodePointLength(text);
            detail_FixedString_Append(json, text, hash);
            __nop();
        }
        if (value.data)
            DAT_1465a34c0(value.data);
        ++item;
    }
    impl_JsonBuilder_ArrayEnd(json);
    impl_JsonBuilder_ObjectEnd(json);
    __nop();
}
}   // namespace f4m_14263fab0
