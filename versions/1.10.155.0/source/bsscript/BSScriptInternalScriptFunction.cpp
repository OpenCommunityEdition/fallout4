#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1427ac7d0
// BSScript::Internal::ScriptFunction::CreationParameters::CreationParameters   bsscriptinternalscriptfunction.cpp:31
namespace f4m_1427ac7e0 {
class BSFixedString {
public:
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);
    void* data;
};

struct CachedString_FUN_141b41ca0 {
    CachedString_FUN_141b41ca0();
    BSFixedString str;
};

union QwordDword {
    QwordDword() { q = 0; d = 0; }
    void* q;
    uint32_t d;
};

struct Part_FUN_142793f90 {
    Part_FUN_142793f90();
    void* field00;
    void* field08;
};

struct Part_FUN_14278a040 {
    Part_FUN_14278a040();
    void* field00;
    void* field08;
};

struct Part_FUN_141b10d00 {
    Part_FUN_141b10d00();
    void* field00;
};

extern BSFixedString sUnknownC_f;

class Record_FUN_1427ac7e0 {
public:
    Record_FUN_1427ac7e0();
    CachedString_FUN_141b41ca0 name00;
    CachedString_FUN_141b41ca0 name08;
    CachedString_FUN_141b41ca0 name10;
    QwordDword field18;
    Part_FUN_142793f90 part20;
    uint8_t flag30;
    uint8_t flag31;
    uint8_t flag32;
    uint8_t flag33;
    uint32_t field34;
    void* field38;
    CachedString_FUN_141b41ca0 name40;
    Part_FUN_14278a040 part48;
    BSFixedString text58;
    void* field60;
    void* field68;
    uint32_t field70;
    uint32_t field74;
    Part_FUN_141b10d00 part78;
};

Record_FUN_1427ac7e0::Record_FUN_1427ac7e0()
    : flag30(0), text58(sUnknownC_f), field60(0), field68(0), field70(0)
{
}
}   // namespace f4m_1427ac7e0

// @f4 0x1427ac860
// BSScript::Internal::ScriptFunction::ScriptFunction   bsscriptinternalscriptfunction.cpp:52
namespace f4m_1427ac870 {
class BSFixedString {
public:
    const char* data;
    BSFixedString(const BSFixedString& other);
};
namespace BSScript {
struct TypeInfo { uint64_t raw; };
namespace ByteCode {
class PackedInstructionStream {
public:
    void* body[2];
    PackedInstructionStream();
    void Adopt(PackedInstructionStream& other);
};
}
namespace Internal {
class VDescTable {
public:
    void* body[2];
    VDescTable();
    void Adopt(VDescTable& other);
};
}
}
class MemoryManager {
public:
    void* Allocate(size_t size, unsigned alignment, bool aligned);
    friend void* operator new[](size_t size);
protected:
    static void UpdateInitState(char* name, unsigned* fence);
};
extern MemoryManager DAT_1438cc980;  // cbuffer
extern unsigned DAT_1438cce00;       // DAT_1438cce00
template <class T> struct BSScrapArray {
    void* allocator;
    T* data;
    unsigned capacity;
    unsigned pad_;
    unsigned count;
};

namespace BSScript {
struct RefCountField {
    unsigned refCount;
    RefCountField() : refCount(0) {}
};
class IFunction {
public:
    virtual unsigned GetRefCount();
    RefCountField refs;
    unsigned pad_;
    enum FunctionType { kNormal };
};
namespace Internal {
class ScriptFunction : IFunction {
public:
    struct CreationParameters {
        BSFixedString sName;
        BSFixedString sObjName;
        BSFixedString sStateName;
        TypeInfo kRetType;
        VDescTable kDescTable;
        bool bStatic;
        IFunction::FunctionType eFunctionType;
        unsigned uiUserFlags;
        BSFixedString sDocString;
        ByteCode::PackedInstructionStream kInstructions;
        BSFixedString sSourceFilename;
        BSScrapArray<unsigned> kLineNumbers;
    };
    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    VDescTable kDescTable;
    unsigned uiUserFlags;
    ByteCode::PackedInstructionStream kInstructions;
    unsigned short uiFunctionType;
    bool bStatic;
    BSFixedString sDocString;
    BSFixedString sSourceFilename;
    unsigned uiLineNumberCount;
    unsigned short* pLineNumbersA;
    ScriptFunction(CreationParameters& akParams);
};
}
}

inline void* operator new[](size_t size) {
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

// src: PC_PDB_2019 0x1427ac870
BSScript::Internal::ScriptFunction::ScriptFunction(CreationParameters& akParams)
    : sName(akParams.sName), sObjName(akParams.sObjName), sStateName(akParams.sStateName),
      kRetType(akParams.kRetType), uiUserFlags(akParams.uiUserFlags),
      uiFunctionType((unsigned short)akParams.eFunctionType), bStatic(akParams.bStatic),
      sDocString(akParams.sDocString), sSourceFilename(akParams.sSourceFilename) {
    kInstructions.Adopt(akParams.kInstructions);
    kDescTable.Adopt(akParams.kDescTable);
    unsigned count = akParams.kLineNumbers.count;
    if (count) {
        uiLineNumberCount = count;
        pLineNumbersA = new unsigned short[count];
        for (unsigned i = 0; i < uiLineNumberCount; i++) {
            unsigned v = akParams.kLineNumbers.data[i];
            unsigned short clamped = 0xffff;
            clamped = v < clamped ? (unsigned short)v : clamped;
            pLineNumbersA[i] = clamped;
        }
    } else {
        uiLineNumberCount = 0;
        pLineNumbersA = 0;
    }
}
}   // namespace f4m_1427ac870

// @f4 0x1427ac9e0
// BSScript::Internal::ScriptFunction::~ScriptFunction   bsscriptinternalscriptfunction.cpp:80
namespace f4m_1427ac9f0 {
struct Object;

class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct Member30_Object
{
	char data[0x18];
};

struct Member48_Object
{
	char data[0x18];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	BSFixedString k10;
	BSFixedString k18;
	BSFixedString k20;
	char pad28[0x8];
	Member30_Object k30;
	Member48_Object k48;
	BSFixedString k60;
	BSFixedString k68;
	char pad70[0x8];
	unsigned __int64 u78;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_1430835b8[];
extern void* DAT_14307b7c8[];
void MemoryManager_UpdateInitState(void*, void*);
void ByteCode_PackedInstructionStream_dtor(void*);
void Internal_VDescTable_dtor(void*);

void Internal_ScriptFunction_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u78;
	apThis->pVtable = DAT_1430835b8;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->k68.~BSFixedString();
	apThis->k60.~BSFixedString();
	ByteCode_PackedInstructionStream_dtor(&apThis->k48);
	Internal_VDescTable_dtor(&apThis->k30);
	apThis->k20.~BSFixedString();
	apThis->k18.~BSFixedString();
	apThis->k10.~BSFixedString();
	apThis->pVtable = DAT_14307b7c8;
}
}   // namespace f4m_1427ac9f0

// @f4 0x1427aca90
// BSScript::Internal::ScriptFunction::GetName   bsscriptinternalscriptfunction.cpp:88
namespace f4m_1427acaa0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* Internal_ScriptFunction_GetName(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1427acaa0

// @f4 0x1427acaa0
// BSScript::Internal::ScriptFunction::GetObjectTypeName   bsscriptinternalscriptfunction.cpp:92
namespace f4m_1427acab0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* Internal_ScriptFunction_GetObjectTypeName(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_1427acab0

// @f4 0x1427acab0
// BSScript::Internal::ScriptFunction::GetStateName   bsscriptinternalscriptfunction.cpp:96
namespace f4m_1427acac0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* Internal_ScriptFunction_GetStateName(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_1427acac0

// @f4 0x1427acac0
// BSScript::Internal::ScriptFunction::GetReturnType   bsscriptinternalscriptfunction.cpp:100
namespace f4m_1427acad0 {
// An eight-byte value returned through memory.
struct Value_1427acad0
{
    Value_1427acad0(const Value_1427acad0& other) : value(other.value) {}

    uint64_t value;
};

struct Object_1427acad0
{
    Value_1427acad0 Internal_ScriptFunction_GetReturnType() const;

    uint8_t unk00[0x28];
    Value_1427acad0 value; // 0x28
};

// Returns a copy of the value.
Value_1427acad0 Object_1427acad0::Internal_ScriptFunction_GetReturnType() const
{
    return value;
}
}   // namespace f4m_1427acad0

// @f4 0x1427acae0
// BSScript::Internal::ScriptFunction::GetParamCount   bsscriptinternalscriptfunction.cpp:104
namespace f4m_1427acaf0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    unsigned short unk38;
};

unsigned short Internal_ScriptFunction_GetParamCount(C* self)
{
    return self->unk38;
}
}   // namespace f4m_1427acaf0

// @f4 0x1427acaf0
// BSScript::Internal::ScriptFunction::GetParam   bsscriptinternalscriptfunction.cpp:158
namespace f4m_1427acb00 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void Internal_VDescTable_GetParam(void*);

void Internal_ScriptFunction_GetParam(Object* apArg1)
{
    Internal_VDescTable_GetParam(&apArg1->m30);
}
}   // namespace f4m_1427acb00

// @f4 0x1427acb00
// BSScript::Internal::ScriptFunction::GetStackFrameSize   bsscriptinternalscriptfunction.cpp:108
namespace f4m_1427acb10 {
class Object_1427acb10 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual int32_t Base();  // slot 5
    char pad08[0x30];
    uint16_t first;  // 38
    uint16_t last;   // 3A
};

// Slot 5 plus the span last - first.
int32_t Internal_ScriptFunction_GetStackFrameSize(Object_1427acb10* object)
{
    int32_t span = object->last - object->first;
    return object->Base() + span;
}
}   // namespace f4m_1427acb10

// @f4 0x1427acb30
// BSScript::Internal::ScriptFunction::GetIsNative   bsscriptinternalscriptfunction.cpp:112
namespace f4m_1427acb40 {
namespace BSScript {
namespace Internal {
class ScriptFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsNative(const ScriptFunction*)
{
    return false;
}
}
}
}   // namespace f4m_1427acb40

// @f4 0x1427acb40
// BSScript::Internal::ScriptFunction::GetIsStatic   bsscriptinternalscriptfunction.cpp:116
namespace f4m_1427acb50 {
struct UnkObject {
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
    uint16_t unk58;
    uint8_t unk5A;
};

unsigned int Internal_ScriptFunction_GetIsStatic(UnkObject* self) {
    return self->unk5A;
}
}   // namespace f4m_1427acb50

// @f4 0x1427acb50
// BSScript::Internal::ScriptFunction::GetIsEmpty   bsscriptinternalscriptfunction.cpp:120
namespace f4m_1427acb60 {
struct Object_1427acb60
{
    bool Internal_ScriptFunction_GetIsEmpty() const;

    uint8_t unk00[0x48];
    uint32_t value; // 0x48
};

// Compares the field with zero.
bool Object_1427acb60::Internal_ScriptFunction_GetIsEmpty() const
{
    return value == 0;
}
}   // namespace f4m_1427acb60

// @f4 0x1427acb60
// BSScript::Internal::ScriptFunction::GetFunctionType   bsscriptinternalscriptfunction.cpp:124
namespace f4m_1427acb70 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    unsigned short unk58;
};

unsigned short Internal_ScriptFunction_GetFunctionType(C* self)
{
    return self->unk58;
}
}   // namespace f4m_1427acb70

// @f4 0x1427acb70
// BSScript::Internal::ScriptFunction::GetUserFlags   bsscriptinternalscriptfunction.cpp:129
namespace f4m_1427acb80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int unk40;
};

int Internal_ScriptFunction_GetUserFlags(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1427acb80

// @f4 0x1427acb80
// BSScript::Internal::ScriptFunction::GetDocString   bsscriptinternalscriptfunction.cpp:137
namespace f4m_1427acb90 {
struct UnkObject {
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
    uint8_t unk60;
};

void* Internal_ScriptFunction_GetDocString(UnkObject* self) {
    return &self->unk60;
}
}   // namespace f4m_1427acb90

// @f4 0x1427acb90
// BSScript::Internal::ScriptFunction::InsertLocals   bsscriptinternalscriptfunction.cpp:165
namespace f4m_1427acba0 {
class BSFixedString {
public:
	BSFixedString() throw();
	~BSFixedString() throw();
	const char* data;
};

namespace BSScript {
class Stack;
class StackFrame;
namespace Internal {
class ScriptFunction;
}

struct TypeInfo {
	union {
		unsigned long long rawType;
		unsigned int type;
	};
	TypeInfo() { rawType = 0; type = 0; }
};

class Variable {
public:
	TypeInfo varType;
	unsigned long long value;
	explicit Variable(const TypeInfo& t) : varType(t), value(0) {}

private:
	friend class Internal::ScriptFunction;
	void Cleanup();
};

class StackFrame {
public:
	Stack* rkParent;
};

class Stack {
public:
	unsigned int GetPageForFrame(const StackFrame* frame) const;
	Variable& GetStackFrameVariable(const StackFrame* frame, unsigned int index, unsigned int page);
};

namespace Internal {
struct VDescEntry {
	BSFixedString name;
	TypeInfo type;
};

extern VDescEntry DAT_14671e6e8;
extern unsigned int DAT_14671e6f8;
extern void QEmpty_2_destroy_instance();

class VDescTable {
public:
	VDescEntry* entries;
	unsigned short paramCount;
	unsigned short totalCount;

	const VDescEntry& Get(unsigned int i) const
	{
		if (i < totalCount)
			return entries[i];
		if (!(DAT_14671e6f8 & 1)) {
			DAT_14671e6f8 |= 1;
			new (&DAT_14671e6e8) VDescEntry();
			atexit(QEmpty_2_destroy_instance);
		}
		return DAT_14671e6e8;
	}

};

class IFunction {
public:
	virtual ~IFunction();
	void* refCount;
};

class ScriptFunction : public IFunction {
public:
	BSFixedString sName;
	BSFixedString sObjName;
	BSFixedString sStateName;
	TypeInfo kRetType;
	VDescTable kDescTable;
	virtual void InsertLocals(StackFrame& arFrame) const;
};

// src: PC_PDB_2019 0x1427acba0
void ScriptFunction::InsertLocals(StackFrame& arFrame) const
{
	unsigned int page = arFrame.rkParent->GetPageForFrame(&arFrame);
	for (unsigned int i = kDescTable.paramCount; i < kDescTable.totalCount; ++i) {
		const VDescEntry& entry = kDescTable.Get(i);
		Variable local(entry.type);
		Variable& slot = arFrame.rkParent->GetStackFrameVariable(&arFrame, i, page);
		TypeInfo t = local.varType;
		local.varType = slot.varType;
		slot.varType = t;
		unsigned long long v = local.value;
		local.value = slot.value;
		slot.value = v;
		local.Cleanup();
	}
}
}
}
}   // namespace f4m_1427acba0

// @f4 0x1427acca0
// BSScript::Internal::ScriptFunction::Call   bsscriptinternalscriptfunction.cpp:179
namespace f4m_1427accb0 {
struct Object
{
    uint8_t unknown000[0x58];
    uint32_t count;
};

extern "C" bool Internal_VirtualMachine_StartScriptExecution(void* context, Object* inner);

int Internal_ScriptFunction_Call(void* object, Object* const& source, void* data, void* context, bool flag)
{
    Object* inner = source;
    if (inner != nullptr && inner->count > 0)
    {
        if (flag)
            return 1;
        return Internal_VirtualMachine_StartScriptExecution(context, inner) ? 2 : 3;
    }
    return 4;
}
}   // namespace f4m_1427accb0

// @f4 0x1427accf0
// BSScript::Internal::ScriptFunction::GetSourceFilename   bsscriptinternalscriptfunction.cpp:141
namespace f4m_1427acd00 {
// Stand-in for the object whose member at +0x68 is handed out by address.
struct OwnerAt68 {
    void* unk00;    // +0x00
    void* unk08;    // +0x08
    void* unk10;    // +0x10
    void* unk18;    // +0x18
    void* unk20;    // +0x20
    void* unk28;    // +0x28
    void* unk30;    // +0x30
    void* unk38;    // +0x38
    void* unk40;    // +0x40
    void* unk48;    // +0x48
    void* unk50;    // +0x50
    void* unk58;    // +0x58
    void* unk60;    // +0x60
    uint8_t mem68;  // +0x68
};

void* Internal_ScriptFunction_GetSourceFilename(OwnerAt68* self)
{
    return &self->mem68;
}
}   // namespace f4m_1427acd00

// @f4 0x1427acd00
// BSScript::Internal::ScriptFunction::TranslateIPToLineNumber   bsscriptinternalscriptfunction.cpp:212
namespace f4m_1427acd10 {
namespace BSScript
{
    namespace ByteCode
    {
        class PackedInstructionStream
        {
        public:
            int GetInstructionNumberForOffset(uint32_t auiOffset) const;

            uint32_t uiSize;            // 0x00
            uint32_t pad04;
            void* pData;                // 0x08
        };
    }

    class IFunction
    {
    public:
        virtual ~IFunction();
        virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
        virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
        virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16();
        virtual bool TranslateIPToLineNumber(unsigned int auiIP, unsigned int& aruiLineNumber) const = 0;   // slot 17

        volatile long uiRefCount;       // 0x08
    };

    namespace Internal
    {
        class ScriptFunction : public IFunction
        {
        public:
            virtual bool TranslateIPToLineNumber(unsigned int auiIP, unsigned int& aruiLineNumber) const;

            char pad10[0x48 - 0x10];
            ByteCode::PackedInstructionStream kInstructions;    // 0x48
            char pad58[0x70 - 0x58];
            unsigned int uiLineNumberCount;                     // 0x70
            unsigned short* pLineNumbersA;                      // 0x78
        };
    }
}


// src: PC_PDB_2019 0x1427acd10
bool BSScript::Internal::ScriptFunction::TranslateIPToLineNumber(unsigned int auiIP, unsigned int& aruiLineNumber) const
{
    bool bResult = pLineNumbersA && uiLineNumberCount;
    if (bResult)
    {
        unsigned int uiLast = uiLineNumberCount - 1;
        unsigned int uiInstruction = kInstructions.GetInstructionNumberForOffset(auiIP);
        aruiLineNumber = pLineNumbersA[uiInstruction < uiLast ? uiInstruction : uiLast];
    }
    else
    {
        aruiLineNumber = 0;
    }
    return bResult;
}
}   // namespace f4m_1427acd10

// @f4 0x1427ace60
// BSScript::Internal::ScriptFunction::CanBeCalledFromTasklets   bsscriptinternalscriptfunction.cpp:251
namespace f4m_1427ace70 {
namespace BSScript {
namespace Internal {
class ScriptFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
bool CanBeCalledFromTasklets(const ScriptFunction*)
{
    return true;
}
}
}
}   // namespace f4m_1427ace70

// @f4 0x1427ace70
// BSScript::Internal::ScriptFunction::SetCallableFromTasklets   bsscriptinternalscriptfunction.cpp:259
namespace f4m_1427ace80 {
namespace BSScript {
namespace Internal {
class ScriptFunction;

// src: RTTI and the Fallout 4 modding community scripting interface
void SetCallableFromTasklets(ScriptFunction*, bool)
{
}
}
}
}   // namespace f4m_1427ace80

// @f4 0x1427ace80
// BSTSmartPointer<BSScript::Internal::CodeTasklet,BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<BSScript::Internal::CodeTasklet,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:112
namespace f4m_1427ace90 {
void* BSTSmartPointer_ctor(void** self) { *self = NULL; return self; }
}   // namespace f4m_1427ace90

// @f4 0x1427ace90
// BSScript::Internal::ScriptFunction::`scalar deleting destructor'
namespace f4m_1427acea0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initializationState);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct ScriptFunction
{
    ScriptFunction* Internal_ScriptFunction_scalar_deleting_destructor(uint32_t destructionFlags);
};

void Internal_ScriptFunction_dtor(ScriptFunction* function);

ScriptFunction* ScriptFunction::Internal_ScriptFunction_scalar_deleting_destructor(uint32_t destructionFlags)
{
    Internal_ScriptFunction_dtor(this);
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427acea0

// @f4 0x142b497e0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142b497f0 {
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
}   // namespace f4m_142b497f0

// @f4 0x142b49810
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142b49820 {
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
}   // namespace f4m_142b49820

// @f4 0x142b49840
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142b49850 {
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
}   // namespace f4m_142b49850

// @f4 0x142b49870
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142b49880 {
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
}   // namespace f4m_142b49880

// @f4 0x142b498a0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142b498b0 {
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
}   // namespace f4m_142b498b0

// @f4 0x142b498d0
// `anonymous namespace'::`dynamic initializer for 'sUnknownC''   bsscriptinternalscriptfunction.cpp:18
namespace f4m_142b498e0 {
class BSFixedString;

extern BSFixedString sUnknownC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_sUnknownC();
extern int atexit_f(void (*cleanup)());

void init_sUnknownC()
{
    BSFixedString_ctor(&sUnknownC_f, "<unknown>");
    atexit_f(destroy_sUnknownC);
}
}   // namespace f4m_142b498e0

// @f4 0x142c07dd0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142c07de0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142c07de0

// @f4 0x142c07de0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142c07df0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142c07df0

// @f4 0x142c07df0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142c07e00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142c07e00

// @f4 0x142c07e00
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142c07e10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142c07e10

// @f4 0x142c07e10
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142c07e20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142c07e20

// @f4 0x142c07e20
// `anonymous namespace'::`dynamic atexit destructor for 'sUnknownC''
namespace f4m_142c07e30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUnknownC_f;
void BSFixedString_dtor(void *object);

void destroy_sUnknownC() { BSFixedString_dtor(&sUnknownC_f); }
}   // namespace f4m_142c07e30
