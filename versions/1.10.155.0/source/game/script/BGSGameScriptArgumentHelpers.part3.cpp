#include "f4_common.h"
#include <string>
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x1412c5830
// GameScript::SingleObjectRefrHandleArgument::SingleObjectRefrHandleArgument   bgsgamescriptargumenthelpers.cpp:22
namespace f4m_1412c5840 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameScript_SingleObjectRefrHandleArgument_ctor(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        long value3 = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x28)));
    }
    *reinterpret_cast<char**>(arg0) = value2;
    *reinterpret_cast<char**>((arg0 + 0x8)) = arg2;
    return arg0;
}
}   // namespace f4m_1412c5840

// @f4 0x1412c5860
// GameScript::SingleObjectRefrHandleArgument::SingleObjectRefrHandleArgument   bgsgamescriptargumenthelpers.cpp:31
namespace f4m_1412c5870 {
struct RefObj_1412c5870 {
    char pad[0x28];
    volatile long ref;
};

struct Handle_1412c5870 {
    RefObj_1412c5870* object;
    uint64_t extra;
    Handle_1412c5870* GameScript_SingleObjectRefrHandleArgument_ctor_2(const Handle_1412c5870* src);
};

Handle_1412c5870* Handle_1412c5870::GameScript_SingleObjectRefrHandleArgument_ctor_2(const Handle_1412c5870* src)
{
    object = src->object;
    RefObj_1412c5870* o = src->object;
    if (o)
        _InterlockedIncrement(&o->ref);
    object = o;
    extra = src->extra;
    return this;
}
}   // namespace f4m_1412c5870

// @f4 0x1412c5890
// GameScript::SingleObjectRefrHandleArgument::operator()   bgsgamescriptargumenthelpers.cpp:39
namespace f4m_1412c58a0 {
// Thread-local allocation tag (.tls + 0x9c0).  // src: PDB 1.10.155
extern unsigned tls_index;                  // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;

class TESObjectREFR;
class ScrapHeap;

// Saves the thread-local allocation tag on construction.  // src: PDB 1.10.155
struct AllocationTagScope
{
	int saved;
	AllocationTagScope(int tag) : saved(etMemContextS) { etMemContextS = tag; }
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

namespace BSScript
{
	class IComplexType;
	class IVirtualMachine;

	class TypeInfo
	{
	public:
		enum RawType : unsigned int
		{
			kNone = 0
		};

		union UData
		{
			RawType eRawType;
			IComplexType* pComplexTypeInfo;
		};

		UData uData;  // 00
	};

	// One script value: its type tag and a 64-bit payload.  // src: PDB 1.10.155
	class Variable
	{
	public:
		TypeInfo VarType;           // 00
		unsigned __int64 uiValue;   // 08

		// Exchanges the type tag and payload with another variable.  // src: PDB 1.10.155
		void Swap(Variable& a_other)
		{
			TypeInfo savedType = VarType;
			VarType = a_other.VarType;
			a_other.VarType = savedType;
			unsigned __int64 savedValue = uiValue;
			uiValue = a_other.uiValue;
			a_other.uiValue = savedValue;
		}
	};
}

// BSScrapArray<BSScript::Variable>: the array of script call arguments.  // src: PDB 1.10.155
struct BSScrapArray
{
	ScrapHeap* pScrapHeap;            // 00  BSScrapArrayAllocator::pScrapHeap
	BSScript::Variable* pBuffer;      // 08  BSScrapArrayAllocator::pBuffer
	unsigned int uiAllocSize;         // 10  BSScrapArrayAllocator::uiAllocSize
	unsigned int pad_14;
	unsigned int iSize;               // 18  BSTArrayBase::iSize
};

// BSTArray<BSScript::Variable,BSScrapArrayAllocator>::SetSize  // src: PDB 1.10.155
bool BSTArray_SetSize(BSScrapArray* apArgs, unsigned int auiSize);

// BSScript::Internal::CreateVarFromValue<TESObjectREFR>  // src: PDB 1.10.155
void BSScript_Internal_CreateVarFromValue(BSScript::Variable* apVar, TESObjectREFR* apObject, BSScript::IVirtualMachine* apVM);

// BSScript::Variable::Cleanup  // src: PDB 1.10.155
void BSScript_Variable_Cleanup(BSScript::Variable* a_var);

namespace GameScript
{
	// The callable that turns the held object reference into one script argument.  // src: PDB 1.10.155
	struct SingleObjectRefrHandleArgument
	{
		NiPointer<TESObjectREFR> pArg;   // 00
		BSScript::IVirtualMachine* rVM;  // 08
	};
}

// GameScript::SingleObjectRefrHandleArgument::operator()  // src: PDB 1.10.155
bool GameScript_SingleObjectRefrHandleArgument_op_call(GameScript::SingleObjectRefrHandleArgument* pThis, BSScrapArray* arArgs)
{
	BSScript::Variable varValue;
	AllocationTagScope scope(18);

	BSTArray_SetSize(arArgs, 1);

	BSScript_Internal_CreateVarFromValue(&varValue, pThis->pArg.m_pObject, pThis->rVM);
	BSScript::Variable& dest = arArgs->pBuffer[0];
	varValue.Swap(dest);
	BSScript_Variable_Cleanup(&varValue);

	etMemContextS = scope.saved;
	return true;
}
}   // namespace f4m_1412c58a0

// @f4 0x1412c5940
// GameScript::SingleActorArgument::SingleActorArgument   bgsgamescriptargumenthelpers.cpp:52
namespace f4m_1412c5950 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameScript_SingleActorArgument_ctor(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        long value3 = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x28)));
    }
    *reinterpret_cast<char**>(arg0) = value2;
    *reinterpret_cast<char**>((arg0 + 0x8)) = arg2;
    return arg0;
}
}   // namespace f4m_1412c5950

// @f4 0x1412c5970
// GameScript::SingleActorArgument::SingleActorArgument   bgsgamescriptargumenthelpers.cpp:61
namespace f4m_1412c5980 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameScript_SingleActorArgument_ctor_2(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        long value3 = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x28)));
    }
    *reinterpret_cast<char**>(arg0) = value2;
    char* value4 = *reinterpret_cast<char**>((arg1 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x8)) = value4;
    return arg0;
}
}   // namespace f4m_1412c5980

// @f4 0x1412c59a0
// GameScript::SingleActorArgument::operator()   bgsgamescriptargumenthelpers.cpp:69
namespace f4m_1412c59b0 {
// src: PC_PDB_2019 0x1412c59b0

extern "C" uint32_t _tls_index;
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
}

struct RefObject_1412c59b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Variable_1412c59b0
{
    uint64_t first;
    uint64_t second;
};

struct U64W_1412c59b0 { uint64_t v; };

struct GlobalVar_1412c59b0
{
    union
    {
        uint64_t all;
        uint32_t low;
    };
    uint64_t second;
};

struct Source_1412c59b0
{
    RefObject_1412c59b0* pArg;
    void* pVM;
};

struct Target_1412c59b0
{
    void* unk00;
    Variable_1412c59b0* pVar;
};

extern "C" {
    extern uint32_t DAT_145a69260;
    extern GlobalVar_1412c59b0 DAT_145a69250;
    extern char QNoneValue_2_destroy_noneVar[];
    bool BSTArray_SetSize(Target_1412c59b0* target, uint32_t count);
    void BSScript_Internal_CreateVarFromValue_2(Variable_1412c59b0* result, RefObject_1412c59b0* object, void* vm);
    void BSScript_Variable_Cleanup(Variable_1412c59b0* var);
    void BSScript_Variable_Assign(Variable_1412c59b0* var, GlobalVar_1412c59b0* global);
    int atexit_f(void* fn);
}

struct AutoAllocContext {
    unsigned int prev;
    AutoAllocContext() { prev = etMemContextS; etMemContextS = 0x12; }
    ~AutoAllocContext() { etMemContextS = prev; }
};

static inline void swap64_1412c59b0(uint64_t& a, uint64_t& b)
{
    uint64_t tmp = a;
    a = b;
    b = tmp;
}

bool GameScript_SingleActorArgument_op_call(Source_1412c59b0* source, Target_1412c59b0* target)
{
    AutoAllocContext ctx;

    BSTArray_SetSize(target, 1);

    RefObject_1412c59b0* object = source->pArg;
    RefObject_1412c59b0* form = 0;
    if (object)
        form = (object->formType == 0x41) ? object : 0;

    if (form != 0)
    {
        Variable_1412c59b0 local;
        BSScript_Internal_CreateVarFromValue_2(&local, object, source->pVM);

        Variable_1412c59b0* pair = target->pVar;
        U64W_1412c59b0 keep = { local.first };
        local.first = pair->first;
        pair->first = keep.v;
        swap64_1412c59b0(local.second, pair->second);
        BSScript_Variable_Cleanup(&local);
    }
    else
    {
        uint32_t flags = DAT_145a69260;
        if ((flags & 1) == 0)
        {
            DAT_145a69250.all = 0;
            DAT_145a69250.second = 0;
            DAT_145a69250.low = 0;
            flags |= 1;
            DAT_145a69260 = flags;
            atexit_f(QNoneValue_2_destroy_noneVar);
        }
        BSScript_Variable_Assign(target->pVar, &DAT_145a69250);
    }

    return true;
}
}   // namespace f4m_1412c59b0
