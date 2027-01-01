#include "f4_common.h"
#include <algorithm>
#include <utility>

// @f4 0x1426de740
// ??RConvertBoolT@ConversionUtil@bnet@@QEBA_NPEBDAEA_N_N@Z
namespace f4m_1426de750 {
extern "C" int bnet_ElementNode_GetBool(void* self);
extern "C" void detail_FixedString_format(void* self, const char* fmt, void* arg1, void* arg2);

struct Obj_1426de750 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" bool ConversionUtil_ConvertBoolT_operator(Obj_1426de750* self, void* arg_rdx, void* arg_r8, uint8_t arg_r9b)
{
    if (bnet_ElementNode_GetBool(self->unk08) == 0) {
        return true;
    }
    if (arg_r9b == 0) {
        detail_FixedString_format(self->unk18, "%s: \"%s\" not found in JSON", self->unk00, arg_rdx);
        uint64_t* p = static_cast<uint64_t*>(self->unk10);
        *p = 0x2000000000005ULL;
    }
    return false;
}
}   // namespace f4m_1426de750

// @f4 0x1426de7c0
// ??RConvertDoubleT@ConversionUtil@bnet@@QEBA_NPEBDAEAN_N2@Z
namespace f4m_1426de7d0 {
// Reads one named value out of a JSON object and records a diagnostic on failure.
// The context pointer is forwarded to the lookup helper.

int bnet_ElementNode_GetDouble(void* value, const char* name, void* context);
void detail_FixedString_format(void* errorLog, const char* format, const char* owner, const char* name);

struct JSONField
{
    const char* owner;   // 0x00
    void* value;         // 0x08
    uint64_t* result;    // 0x10
    void* errorLog;      // 0x18
};

bool ConversionUtil_ConvertDoubleT_operator(JSONField* field, const char* name, void* context, bool optional, bool allowNull)
{
    int status = bnet_ElementNode_GetDouble(field->value, name, context);
    if (status == 0)
        return true;
    if (status == 0x22) {
        if (!allowNull) {
            detail_FixedString_format(field->errorLog, "%s: \"%s\" was null in JSON", field->owner, name);
            *field->result = 0x2000000000006;
        }
    } else if (!optional) {
        if (status == 0x21) {
            detail_FixedString_format(field->errorLog, "%s: \"%s\" not found in JSON", field->owner, name);
            *field->result = 0x2000000000005;
        } else {
            detail_FixedString_format(field->errorLog, "%s: \"%s\" was invalid in JSON", field->owner, name);
            *field->result = 0x2000000000006;
        }
    }
    return false;
}
}   // namespace f4m_1426de7d0

// @f4 0x1426de880
// ??RConvertInteger64T@ConversionUtil@bnet@@QEBA_NPEBDAEA_J_N@Z
namespace f4m_1426de890 {
extern "C" int bnet_ElementNode_GetLongLong(void* self);
extern "C" void detail_FixedString_format(void* self, const char* fmt, void* arg1, void* arg2);

struct Obj_1426de750 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" bool ConversionUtil_ConvertInteger64T_operator(Obj_1426de750* self, void* arg_rdx, void* arg_r8, uint8_t arg_r9b)
{
    if (bnet_ElementNode_GetLongLong(self->unk08) == 0) {
        return true;
    }
    if (arg_r9b == 0) {
        detail_FixedString_format(self->unk18, "%s: \"%s\" not found in JSON", self->unk00, arg_rdx);
        uint64_t* p = static_cast<uint64_t*>(self->unk10);
        *p = 0x2000000000005ULL;
    }
    return false;
}
}   // namespace f4m_1426de890

// @f4 0x1426de900
// ??RConvertIntegerT@ConversionUtil@bnet@@QEBA_NPEBDAEAH_N@Z
namespace f4m_1426de910 {
union Status_1426de910 {
    struct { uint32_t code; uint32_t sub; };
    uint64_t raw;
};

struct Json_1426de910 {
    const char* name;           // 0x00
    void* node;                 // 0x08
    Status_1426de910* status;   // 0x10
    void* log;                  // 0x18
};

int bnet_ElementNode_GetInteger(void* node, const char* key, uint64_t extra);
void detail_FixedString_format(void* log, const char* fmt, const char* a, const char* b);

extern const char DAT_14306a278[];

bool ConversionUtil_ConvertIntegerT_operator(Json_1426de910* self, const char* key, uint64_t extra, bool optional)
{
    if (bnet_ElementNode_GetInteger(self->node, key, extra) == 0)
        return true;
    if (!optional)
    {
        detail_FixedString_format(self->log, DAT_14306a278, self->name, key);
        self->status->raw = 0x2000000000005ull;
    }
    return false;
}
}   // namespace f4m_1426de910

// @f4 0x1426de980
// ??RConvertSizeTypeT@ConversionUtil@bnet@@QEBA_NPEBDAEA_K_N@Z
namespace f4m_1426de990 {
int bnet_ElementNode_GetSizeType(void* json, const char* key, void* value);              // 0 when found
void detail_FixedString_format(void* log, const char* format, ...);

// Reads named values from a JSON object, logging missing required keys.
class JsonReader_1426de990
{
public:
    bool ConversionUtil_ConvertSizeTypeT_operator(const char* key, void* value, bool optional);

    const char* name;       // 0x00
    void* json;             // 0x08
    uint64_t* error;        // 0x10
    void* log;              // 0x18
};

// True when the key was read; a missing required key logs and sets error 0x0002000000000005.
bool JsonReader_1426de990::ConversionUtil_ConvertSizeTypeT_operator(const char* key, void* value, bool optional)
{
    if (bnet_ElementNode_GetSizeType(json, key, value) == 0)
        return true;
    if (!optional)
    {
        detail_FixedString_format(log, "%s: \"%s\" not found in JSON", name, key);
        *error = 0x0002000000000005ULL;
    }
    return false;
}
}   // namespace f4m_1426de990

// @f4 0x1426dea00
// ??RConvertUnsignedInteger64T@ConversionUtil@bnet@@QEBA_NPEBDAEA_K_N2@Z
namespace f4m_1426dea10 {
// Reads one named value out of a JSON object and records a diagnostic on failure.
// The context pointer is forwarded to the lookup helper.

int bnet_ElementNode_GetUnsignedLongLong(void* value, const char* name, void* context);
void detail_FixedString_format(void* errorLog, const char* format, const char* owner, const char* name);

struct JSONField
{
    const char* owner;   // 0x00
    void* value;         // 0x08
    uint64_t* result;    // 0x10
    void* errorLog;      // 0x18
};

bool ConversionUtil_ConvertUnsignedInteger64T_operator(JSONField* field, const char* name, void* context, bool optional, bool allowNull)
{
    int status = bnet_ElementNode_GetUnsignedLongLong(field->value, name, context);
    if (status == 0)
        return true;
    if (status == 0x22) {
        if (!allowNull) {
            detail_FixedString_format(field->errorLog, "%s: \"%s\" was null in JSON", field->owner, name);
            *field->result = 0x2000000000006;
        }
    } else if (!optional) {
        if (status == 0x21) {
            detail_FixedString_format(field->errorLog, "%s: \"%s\" not found in JSON", field->owner, name);
            *field->result = 0x2000000000005;
        } else {
            detail_FixedString_format(field->errorLog, "%s: \"%s\" was invalid in JSON", field->owner, name);
            *field->result = 0x2000000000006;
        }
    }
    return false;
}
}   // namespace f4m_1426dea10
