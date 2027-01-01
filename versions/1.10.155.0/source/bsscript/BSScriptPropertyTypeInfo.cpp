#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x14276d6a0
// BSScript::Internal::AutoPropGetFunction::GetName   bsscriptpropertytypeinfo.cpp:33
namespace f4m_14276d6b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* Internal_AutoPropGetFunction_GetName(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_14276d6b0

// @f4 0x14276d6b0
// BSScript::Internal::AutoPropGetFunction::GetObjectTypeName   bsscriptpropertytypeinfo.cpp:40
namespace f4m_14276d6c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* Internal_AutoPropGetFunction_GetObjectTypeName(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_14276d6c0

// @f4 0x14276d6c0
// BSScript::Internal::AutoPropGetFunction::GetStateName   bsscriptpropertytypeinfo.cpp:47
namespace f4m_14276d6d0 {
extern char sEmptyStateNameC_f;

class BGSProcedureRangeExecState
{
public:
    const void* Internal_AutoPropGetFunction_GetStateName() const;
};

const void* BGSProcedureRangeExecState::Internal_AutoPropGetFunction_GetStateName() const
{
    return &sEmptyStateNameC_f;
}
}   // namespace f4m_14276d6d0

// @f4 0x14276d6d0
// BSScript::Internal::AutoPropGetFunction::GetReturnType   bsscriptpropertytypeinfo.cpp:54
namespace f4m_14276d6e0 {
// An eight-byte value returned through memory.
struct Value_14276d6e0
{
    Value_14276d6e0(const Value_14276d6e0& other) : value(other.value) {}

    uint64_t value;
};

struct Object_14276d6e0
{
    Value_14276d6e0 Internal_AutoPropGetFunction_GetReturnType() const;

    uint8_t unk00[0x20];
    Value_14276d6e0 value; // 0x20
};

// Returns a copy of the value.
Value_14276d6e0 Object_14276d6e0::Internal_AutoPropGetFunction_GetReturnType() const
{
    return value;
}
}   // namespace f4m_14276d6e0

// @f4 0x14276d6f0
// BSScript::Internal::AutoPropGetFunction::GetParamCount   bsscriptpropertytypeinfo.cpp:61
namespace f4m_14276d700 {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
uint32_t GetParamCount(const AutoPropGetFunction*)
{
    return 0;
}
}
}
}   // namespace f4m_14276d700

// @f4 0x14276d700
// BSScript::Internal::AutoPropGetFunction::GetParam   bsscriptpropertytypeinfo.cpp:71
namespace f4m_14276d710 {
// The C runtime's exit-handler registration; used to destroy a static object.
extern "C" int atexit_f(void (__cdecl* function)(void));

// An 8-byte script value: a 4-byte type tag and the payload behind it.
// src: reasoned name (BSScript value)
struct BSScriptVariable {
    union {
        uint64_t typeAndFlags;   // +0x00  the whole tag, padding included
        struct {
            uint32_t type;   // +0x00  value type plus flag bits
            uint32_t pad;    // +0x04
        };
    };

    // An unset value.
    BSScriptVariable() : typeAndFlags(0) { type = 0; }
};

// Builds a fixed string from a literal.  src: reasoned name
extern "C" void BSFixedString_ctor(BSFixedString* self, const char* name);

// Assigns a fixed string, keeping the interned entry alive.  src: reasoned name
extern "C" BSFixedString* BSFixedString_op_assign(BSFixedString* self, const BSFixedString* other);

// The one-time empty name, its construction flag and the destructor the exit handler runs.
extern "C" BSFixedString DAT_1458d4170;
extern "C" uint32_t DAT_1458d4178;
extern "C" char QEmptyString_2_destroy_empty;

namespace BSScript {
namespace Internal {

// The automatic property getter of a script object.  src: RTTI
class AutoPropGetFunction {
public:
    // Virtual function slot 6.  src: RTTI
    void GetParam(uint32_t index, BSFixedString* name, BSScriptVariable* value) const;
};

// A property getter declares no parameters, so the caller's slots are filled
// with the shared empty name and an unset value and nothing is reported.
// src: reasoned name (the setter twin's slot reports its single argument)
void AutoPropGetFunction::GetParam(uint32_t index, BSFixedString* name, BSScriptVariable* value) const
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, "");
        atexit_f(reinterpret_cast<void (__cdecl*)(void)>(&QEmptyString_2_destroy_empty));
    }
    BSFixedString_op_assign(name, &DAT_1458d4170);
    *value = BSScriptVariable();
}

}  // namespace Internal
}  // namespace BSScript
}   // namespace f4m_14276d710

// @f4 0x14276d780
// BSScript::Internal::AutoPropGetFunction::GetStackFrameSize   bsscriptpropertytypeinfo.cpp:79
namespace f4m_14276d790 {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
uint32_t GetStackFrameSize(const AutoPropGetFunction*)
{
    return 0;
}
}
}
}   // namespace f4m_14276d790

// @f4 0x14276d790
// BSScript::Internal::AutoPropGetFunction::GetIsNative   bsscriptpropertytypeinfo.cpp:86
namespace f4m_14276d7a0 {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsNative(const AutoPropGetFunction*)
{
    return true;
}
}
}
}   // namespace f4m_14276d7a0

// @f4 0x14276d7a0
// BSScript::Internal::AutoPropGetFunction::GetIsStatic   bsscriptpropertytypeinfo.cpp:93
namespace f4m_14276d7b0 {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsStatic(const AutoPropGetFunction*)
{
    return false;
}
}
}
}   // namespace f4m_14276d7b0

// @f4 0x14276d7b0
// BSScript::Internal::AutoPropGetFunction::GetIsEmpty   bsscriptpropertytypeinfo.cpp:100
namespace f4m_14276d7c0 {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsEmpty(const AutoPropGetFunction*)
{
    return false;
}
}
}
}   // namespace f4m_14276d7c0

// @f4 0x14276d7c0
// BSScript::Internal::AutoPropGetFunction::GetFunctionType   bsscriptpropertytypeinfo.cpp:107
namespace f4m_14276d7d0 {
namespace BSScript {
namespace Internal { class AutoPropGetFunction; }
class IFunction {
public:
    enum class FunctionType { kNormal, kPropertyGetter, kPropertySetter };
};

// src: RTTI and the modding community virtual interface.
IFunction::FunctionType GetFunctionType(const Internal::AutoPropGetFunction*)
{
    return IFunction::FunctionType::kPropertyGetter;
}
}
}   // namespace f4m_14276d7d0

// @f4 0x14276d7d0
// BSScript::Internal::AutoPropGetFunction::GetUserFlags   bsscriptpropertytypeinfo.cpp:114
namespace f4m_14276d7e0 {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
uint32_t GetUserFlags(const AutoPropGetFunction*)
{
    return 0;
}
}
}
}   // namespace f4m_14276d7e0

// @f4 0x14276d7e0
// BSScript::Internal::AutoPropGetFunction::GetDocString   bsscriptpropertytypeinfo.cpp:121
namespace f4m_14276d7f0 {
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void QEmptyString_2_destroy_empty_2();

void* Internal_AutoPropGetFunction_GetDocString()
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    return DAT_1458d4170;
}
}   // namespace f4m_14276d7f0

// @f4 0x14276d840
// BSScript::Internal::AutoPropGetFunction::InsertLocals   bsscriptpropertytypeinfo.cpp:128
namespace f4m_14276d850 {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;
}
}

void Internal_AutoPropGetFunction_InsertLocals(BSScript::Internal::AutoPropGetFunction*)
{
}
}   // namespace f4m_14276d850

// @f4 0x14276da20
// BSScript::Internal::AutoPropGetFunction::GetSourceFilename   bsscriptpropertytypeinfo.cpp:172
namespace f4m_14276da30 {
extern char sNativeC_f;

class BGSProcedureRangeExecState
{
public:
    const void* Internal_AutoPropGetFunction_GetSourceFilename() const;
};

const void* BGSProcedureRangeExecState::Internal_AutoPropGetFunction_GetSourceFilename() const
{
    return &sNativeC_f;
}
}   // namespace f4m_14276da30

// @f4 0x14276da30
// BSScript::Internal::AutoPropGetFunction::TranslateIPToLineNumber   bsscriptpropertytypeinfo.cpp:181
namespace f4m_14276da40 {
// Clears the result and returns false.
bool Internal_AutoPropGetFunction_TranslateIPToLineNumber(void* unk1, void* unk2, float* result)
{
    *result = 0.0f;
    return false;
}
}   // namespace f4m_14276da40

// @f4 0x14276da40
// BSScript::Internal::AutoPropGetFunction::GetVarNameForStackIndex   bsscriptpropertytypeinfo.cpp:191
namespace f4m_14276da50 {
extern const char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
extern uint32_t DAT_1458d4178;

void BSFixedString_ctor(void*, const char*);
void BSFixedString_op_assign(void*, void*);
void atexit_f(void (*)());
void QEmptyString_2_destroy_empty_2();

uint8_t Internal_AutoPropGetFunction_GetVarNameForStackIndex(void*, void*, void* object)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    BSFixedString_op_assign(object, DAT_1458d4170);
    return 0;
}
}   // namespace f4m_14276da50

// @f4 0x14276daa0
// BSScript::Internal::AutoPropGetFunction::CanBeCalledFromTasklets   bsscriptpropertytypeinfo.cpp:201
namespace f4m_14276dab0 {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool CanBeCalledFromTasklets(const AutoPropGetFunction*)
{
    return true;
}
}
}
}   // namespace f4m_14276dab0

// @f4 0x14276dab0
// BSScript::Internal::AutoPropGetFunction::SetCallableFromTasklets   bsscriptpropertytypeinfo.cpp:209
namespace f4m_14276dac0 {
namespace BSScript {
namespace Internal {
class AutoPropGetFunction;
}
}

void Internal_AutoPropGetFunction_SetCallableFromTasklets(BSScript::Internal::AutoPropGetFunction*)
{
}
}   // namespace f4m_14276dac0

// @f4 0x14276dac0
// BSScript::Internal::AutoPropSetFunction::GetName   bsscriptpropertytypeinfo.cpp:217
namespace f4m_14276dad0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* Internal_AutoPropSetFunction_GetName(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_14276dad0

// @f4 0x14276dad0
// BSScript::Internal::AutoPropSetFunction::GetObjectTypeName   bsscriptpropertytypeinfo.cpp:224
namespace f4m_14276dae0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* Internal_AutoPropSetFunction_GetObjectTypeName(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_14276dae0

// @f4 0x14276dae0
// BSScript::Internal::AutoPropSetFunction::GetStateName   bsscriptpropertytypeinfo.cpp:231
namespace f4m_14276daf0 {
extern char sEmptyStateNameC_f;

class BGSProcedureRangeExecState
{
public:
    const void* Internal_AutoPropSetFunction_GetStateName() const;
};

const void* BGSProcedureRangeExecState::Internal_AutoPropSetFunction_GetStateName() const
{
    return &sEmptyStateNameC_f;
}
}   // namespace f4m_14276daf0

// @f4 0x14276daf0
// BSScript::Internal::AutoPropSetFunction::GetReturnType   bsscriptpropertytypeinfo.cpp:238
namespace f4m_14276db00 {
// src: REASONED clears the selected fields in the output object.
uint8_t* ClearOutputFieldsAt0And0(const void*, uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint32_t*>(fields + 0) = 0;
    return fields;
}
}   // namespace f4m_14276db00

// @f4 0x14276db10
// BSScript::Internal::AutoPropSetFunction::GetParamCount   bsscriptpropertytypeinfo.cpp:245
namespace f4m_14276db20 {
namespace BSScript {
namespace Internal { class AutoPropSetFunction; }

// src: RTTI and the modding community virtual interface.
uint32_t GetParamCount(const Internal::AutoPropSetFunction*)
{
    return 1;
}
}
}   // namespace f4m_14276db20

// @f4 0x14276db20
// BSScript::Internal::AutoPropSetFunction::GetParam   bsscriptpropertytypeinfo.cpp:255
namespace f4m_14276db30 {
extern "C" {
void BSFixedString_op_assign(void* dest, const void* src);
void BSFixedString_ctor(void* dest, const void* src);
void atexit_f(void* arg);
extern char sDefaultAutoSetParamNameC_f[];
extern char DAT_142c4bb83[];
extern char DAT_1458d4170[];
extern unsigned int DAT_1458d4178;
extern char QEmptyString_2_destroy_empty[];
}

namespace BSScript { namespace Internal {

struct AutoPropSetFunction {
    char unk00[0x20];
    unsigned __int64 value;

    // Invoke the auto-property setter. src: RTTI vtable of AutoPropSetFunction, slot 6.
    void Invoke(int switchVal, void* dest, unsigned __int64* out);
};

} }

void BSScript::Internal::AutoPropSetFunction::Invoke(int switchVal, void* dest, unsigned __int64* out)
{
    if (!switchVal) {
        BSFixedString_op_assign(dest, sDefaultAutoSetParamNameC_f);
        *out = this->value;
        return;
    }
    unsigned int guard = DAT_1458d4178;
    if (!(guard & 1)) {
        DAT_1458d4178 = guard | 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    BSFixedString_op_assign(dest, DAT_1458d4170);
    union { unsigned __int64 value; unsigned int tag; } result;
    result.value = 0;
    result.tag = 0;
    *out = result.value;
}
}   // namespace f4m_14276db30

// @f4 0x14276dbd0
// BSScript::Internal::AutoPropSetFunction::GetStackFrameSize   bsscriptpropertytypeinfo.cpp:271
namespace f4m_14276dbe0 {
namespace BSScript {
namespace Internal { class AutoPropSetFunction; }

// src: RTTI and the modding community virtual interface.
uint32_t GetStackFrameSize(const Internal::AutoPropSetFunction*)
{
    return 1;
}
}
}   // namespace f4m_14276dbe0

// @f4 0x14276dbe0
// BSScript::Internal::AutoPropSetFunction::GetIsNative   bsscriptpropertytypeinfo.cpp:278
namespace f4m_14276dbf0 {
namespace BSScript {
namespace Internal {
class AutoPropSetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsNative(const AutoPropSetFunction*)
{
    return true;
}
}
}
}   // namespace f4m_14276dbf0

// @f4 0x14276dbf0
// BSScript::Internal::AutoPropSetFunction::GetIsStatic   bsscriptpropertytypeinfo.cpp:285
namespace f4m_14276dc00 {
namespace BSScript {
namespace Internal {
class AutoPropSetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsStatic(const AutoPropSetFunction*)
{
    return false;
}
}
}
}   // namespace f4m_14276dc00

// @f4 0x14276dc00
// BSScript::Internal::AutoPropSetFunction::GetIsEmpty   bsscriptpropertytypeinfo.cpp:292
namespace f4m_14276dc10 {
namespace BSScript {
namespace Internal {
class AutoPropSetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsEmpty(const AutoPropSetFunction*)
{
    return false;
}
}
}
}   // namespace f4m_14276dc10

// @f4 0x14276dc10
// BSScript::Internal::AutoPropSetFunction::GetFunctionType   bsscriptpropertytypeinfo.cpp:299
namespace f4m_14276dc20 {
namespace BSScript {
namespace Internal { class AutoPropSetFunction; }
class IFunction {
public:
    enum class FunctionType { kNormal, kPropertyGetter, kPropertySetter };
};

// src: RTTI and the modding community virtual interface.
IFunction::FunctionType GetFunctionType(const Internal::AutoPropSetFunction*)
{
    return IFunction::FunctionType::kPropertySetter;
}
}
}   // namespace f4m_14276dc20

// @f4 0x14276dc20
// BSScript::Internal::AutoPropSetFunction::GetUserFlags   bsscriptpropertytypeinfo.cpp:306
namespace f4m_14276dc30 {
namespace BSScript {
namespace Internal {
class AutoPropSetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
uint32_t GetUserFlags(const AutoPropSetFunction*)
{
    return 0;
}
}
}
}   // namespace f4m_14276dc30

// @f4 0x14276dc30
// BSScript::Internal::AutoPropSetFunction::GetDocString   bsscriptpropertytypeinfo.cpp:313
namespace f4m_14276dc40 {
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void QEmptyString_2_destroy_empty_2();

void* Internal_AutoPropSetFunction_GetDocString()
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    return DAT_1458d4170;
}
}   // namespace f4m_14276dc40

// @f4 0x14276dc90
// BSScript::Internal::AutoPropSetFunction::InsertLocals   bsscriptpropertytypeinfo.cpp:320
namespace f4m_14276dca0 {
namespace BSScript {
namespace Internal {
class AutoPropSetFunction;
}
}

void Internal_AutoPropSetFunction_InsertLocals(BSScript::Internal::AutoPropSetFunction*)
{
}
}   // namespace f4m_14276dca0

// @f4 0x14276de80
// BSScript::Internal::AutoPropSetFunction::GetSourceFilename   bsscriptpropertytypeinfo.cpp:366
namespace f4m_14276de90 {
extern char sNativeC_f;

class BGSProcedureRangeExecState
{
public:
    const void* Internal_AutoPropSetFunction_GetSourceFilename() const;
};

const void* BGSProcedureRangeExecState::Internal_AutoPropSetFunction_GetSourceFilename() const
{
    return &sNativeC_f;
}
}   // namespace f4m_14276de90

// @f4 0x14276de90
// BSScript::Internal::AutoPropSetFunction::TranslateIPToLineNumber   bsscriptpropertytypeinfo.cpp:375
namespace f4m_14276dea0 {
// Clears the result and returns false.
bool Internal_AutoPropSetFunction_TranslateIPToLineNumber(void* unk1, void* unk2, float* result)
{
    *result = 0.0f;
    return false;
}
}   // namespace f4m_14276dea0

// @f4 0x14276dea0
// BSScript::Internal::AutoPropSetFunction::GetVarNameForStackIndex   bsscriptpropertytypeinfo.cpp:384
namespace f4m_14276deb0 {
struct Object_14276deb0
{
    uint8_t unk00[0x10]; 
};

extern "C" {
extern Object_14276deb0 sDefaultAutoSetParamNameC_f;
extern Object_14276deb0 DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern uint8_t QEmptyString_2_destroy_empty;
extern uint32_t DAT_1458d4178;

void BSFixedString_ctor(Object_14276deb0* self, const char* text);
void atexit_f(void* object);
void BSFixedString_op_assign(void* target, const Object_14276deb0* name);
}

bool Internal_AutoPropSetFunction_GetVarNameForStackIndex(void* context, uint32_t flag, void* target)
{
    bool result = flag != 0;
    if (result)
    {
        BSFixedString_op_assign(target, &sDefaultAutoSetParamNameC_f);
    }
    else
    {
        if (!(DAT_1458d4178 & 1))
        {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
            atexit_f(&QEmptyString_2_destroy_empty);
        }
        BSFixedString_op_assign(target, &DAT_1458d4170);
    }
    return result;
}
}   // namespace f4m_14276deb0

// @f4 0x14276df30
// BSScript::Internal::AutoPropSetFunction::CanBeCalledFromTasklets   bsscriptpropertytypeinfo.cpp:398
namespace f4m_14276df40 {
namespace BSScript {
namespace Internal {
class AutoPropSetFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool CanBeCalledFromTasklets(const AutoPropSetFunction*)
{
    return true;
}
}
}
}   // namespace f4m_14276df40

// @f4 0x14276df40
// BSScript::Internal::AutoPropSetFunction::SetCallableFromTasklets   bsscriptpropertytypeinfo.cpp:406
namespace f4m_14276df50 {
namespace BSScript {
namespace Internal {
class AutoPropSetFunction;
}
}

void Internal_AutoPropSetFunction_SetCallableFromTasklets(BSScript::Internal::AutoPropSetFunction*)
{
}
}   // namespace f4m_14276df50

// @f4 0x14276df50
// BSScript::Internal::AutoPropGetFunction::AutoPropGetFunction   bsscriptpropertytypeinfo.h:154
namespace f4m_14276df60 {
// src: PC_PDB_2019 0x14276df60 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class BSFixedString;
namespace BSScript { class TypeInfo; }

extern char DAT_14307fc28[];

void* BSFixedString_ctor_2(void* self, BSFixedString const&);

namespace BSScript {
namespace Internal {
class AutoPropGetFunction
{
public:
    AutoPropGetFunction(BSFixedString const&, BSFixedString const&, BSScript::TypeInfo const&, unsigned int);

    void* vtable00;
    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
    uint8_t sObjName[0x8];   // 10 BSFixedString
    uint8_t sPropName[0x8];   // 18 BSFixedString
    struct { uint64_t unk00; } kRetType;   // 20 BSScript::TypeInfo
    unsigned int uiVarIndex;   // 28
};
}
}


BSScript::Internal::AutoPropGetFunction::AutoPropGetFunction(BSFixedString const& asObjName, BSFixedString const& asPropName, BSScript::TypeInfo const& akType, unsigned int auiVarIndex)
{
    unk08 = 0;
    ((void**)this)[0] = (void*)DAT_14307fc28;
    BSFixedString_ctor_2(&sObjName, asObjName);
    BSFixedString_ctor_2(&sPropName, asPropName);
    kRetType.unk00 = *(const uint64_t*)((const uint8_t*)&akType + 0x0);
    uiVarIndex = (unsigned int)auiVarIndex;
}
}   // namespace f4m_14276df60

// @f4 0x14276dfb0
// BSScript::Internal::AutoPropSetFunction::AutoPropSetFunction   bsscriptpropertytypeinfo.h:216
namespace f4m_14276dfc0 {
// src: PC_PDB_2019 0x14276dfc0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class BSFixedString;
namespace BSScript { class TypeInfo; }

extern char DAT_14307fcd8[];

void* BSFixedString_ctor_2(void* self, BSFixedString const&);

namespace BSScript {
namespace Internal {
class AutoPropSetFunction
{
public:
    AutoPropSetFunction(BSFixedString const&, BSFixedString const&, BSScript::TypeInfo const&, unsigned int);

    void* vtable00;
    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
    uint8_t sObjName[0x8];   // 10 BSFixedString
    uint8_t sPropName[0x8];   // 18 BSFixedString
    struct { uint64_t unk00; } kParamType;   // 20 BSScript::TypeInfo
    unsigned int uiVarIndex;   // 28
};
}
}


BSScript::Internal::AutoPropSetFunction::AutoPropSetFunction(BSFixedString const& asObjName, BSFixedString const& asPropName, BSScript::TypeInfo const& akType, unsigned int auiVarIndex)
{
    unk08 = 0;
    ((void**)this)[0] = (void*)DAT_14307fcd8;
    BSFixedString_ctor_2(&sObjName, asObjName);
    BSFixedString_ctor_2(&sPropName, asPropName);
    kParamType.unk00 = *(const uint64_t*)((const uint8_t*)&akType + 0x0);
    uiVarIndex = (unsigned int)auiVarIndex;
}
}   // namespace f4m_14276dfc0

// @f4 0x14276e010
// BSScript::Internal::AutoPropGetFunction::~AutoPropGetFunction
namespace f4m_14276e020 {
void BSFixedString_dtor(struct FixedString* string);

// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;

    ~FixedString() { BSFixedString_dtor(this); }
};

namespace BSScript
{
// Script-callable function interface.  src: RTTI
class IFunction
{
public:
    virtual ~IFunction() {}

    uint32_t refCount;  // 0x08
};
}

// A script function with its name and owning object type name.
class NamedScriptFunction : public BSScript::IFunction
{
public:
    void Internal_AutoPropGetFunction_dtor();

    FixedString name;      // 0x10
    FixedString typeName;  // 0x18
};

// Destructor body: releases both names, then tears down to the interface.
void NamedScriptFunction::Internal_AutoPropGetFunction_dtor()
{
    typeName.~FixedString();
    name.~FixedString();
    this->BSScript::IFunction::~IFunction();
}
}   // namespace f4m_14276e020

// @f4 0x14276e040
// BSScript::Internal::AutoPropSetFunction::~AutoPropSetFunction
namespace f4m_14276e050 {
struct BSFixedString
{
    ~BSFixedString();
};

namespace BSScript
{
    struct IFunction
    {
        virtual void unknown000();
        ~IFunction() {}
    };
}

struct Object : BSScript::IFunction
{
    uint8_t unknown008[0x8];
    BSFixedString unknown010;
    uint8_t unknown011[0x7];
    BSFixedString unknown018;
};

void Internal_AutoPropSetFunction_dtor(Object* object)
{
    object->unknown018.~BSFixedString();
    object->unknown010.~BSFixedString();
    object->IFunction::~IFunction();
}
}   // namespace f4m_14276e050

// @f4 0x14276e070
// BSScript::Internal::AutoPropGetFunction::`scalar deleting destructor'
namespace f4m_14276e080 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_14307b7c8;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct IFunction_14276e080 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" IFunction_14276e080* Internal_AutoPropGetFunction_scalar_deleting_destructor(IFunction_14276e080* self, uint32_t flags)
{
    BSFixedString_dtor(&self->unk18);
    BSFixedString_dtor(&self->unk10);
    self->vtable = &DAT_14307b7c8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14276e080

// @f4 0x14276e0e0
// BSScript::Internal::AutoPropSetFunction::`scalar deleting destructor'
namespace f4m_14276e0f0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_14307b7c8;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct IFunction_14276e080 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" IFunction_14276e080* Internal_AutoPropSetFunction_scalar_deleting_destructor(IFunction_14276e080* self, uint32_t flags)
{
    BSFixedString_dtor(&self->unk18);
    BSFixedString_dtor(&self->unk10);
    self->vtable = &DAT_14307b7c8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14276e0f0

// @f4 0x142b48e90
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142b48ea0 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142b48ea0

// @f4 0x142b48ec0
// BSScript::`anonymous namespace'::`dynamic initializer for 'sDefaultAutoSetParamNameC''   bsscriptpropertytypeinfo.cpp:25
namespace f4m_142b48ed0 {
class BSFixedString;

extern BSFixedString sDefaultAutoSetParamNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_destroy_sDefaultAutoSetParamNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_init_sDefaultAutoSetParamNameC()
{
    BSFixedString_ctor(&sDefaultAutoSetParamNameC_f, "value");
    atexit_f(BSScript_destroy_sDefaultAutoSetParamNameC);
}
}   // namespace f4m_142b48ed0

// @f4 0x142b48ef0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142b48f00 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142b48f00

// @f4 0x142b48f20
// BSScript::`anonymous namespace'::`dynamic initializer for 'sNativeC''   bsscriptpropertytypeinfo.cpp:24
namespace f4m_142b48f30 {
class BSFixedString;

extern BSFixedString sNativeC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_destroy_sNativeC();
extern int atexit_f(void (*cleanup)());

void BSScript_init_sNativeC()
{
    BSFixedString_ctor(&sNativeC_f, "native");
    atexit_f(BSScript_destroy_sNativeC);
}
}   // namespace f4m_142b48f30

// @f4 0x142b48f50
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142b48f60 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142b48f60

// @f4 0x142b48f80
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142b48f90 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142b48f90

// @f4 0x142b48fb0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142b48fc0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142b48fc0

// @f4 0x142c07a90
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142c07aa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142c07aa0

// @f4 0x142c07aa0
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sDefaultAutoSetParamNameC''
namespace f4m_142c07ab0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sDefaultAutoSetParamNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sDefaultAutoSetParamNameC() { BSFixedString_dtor(&sDefaultAutoSetParamNameC_f); }
}   // namespace f4m_142c07ab0

// @f4 0x142c07ab0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142c07ac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142c07ac0

// @f4 0x142c07ac0
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sNativeC''
namespace f4m_142c07ad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sNativeC() { BSFixedString_dtor(&sNativeC_f); }
}   // namespace f4m_142c07ad0

// @f4 0x142c07ad0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142c07ae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142c07ae0

// @f4 0x142c07ae0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142c07af0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142c07af0

// @f4 0x142c07af0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142c07b00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142c07b00
