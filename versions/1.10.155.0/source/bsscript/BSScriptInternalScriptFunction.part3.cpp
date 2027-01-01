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

// @f4 0x142c07e20
// `anonymous namespace'::`dynamic atexit destructor for 'sUnknownC''
namespace f4m_142c07e30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUnknownC_f;
void BSFixedString_dtor(void *object);

void destroy_sUnknownC() { BSFixedString_dtor(&sUnknownC_f); }
}   // namespace f4m_142c07e30
