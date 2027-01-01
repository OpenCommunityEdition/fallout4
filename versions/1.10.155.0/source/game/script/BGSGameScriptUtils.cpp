#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <memory>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <new>
#include <stdlib.h>
#include "BSScrapArray.h"
#include <functional>
#include "BSSpinLock.h"
#include <utility>
#include <cstdint>
#include <stdarg.h>
#include <string.h>
#include <stdio.h>

// @f4 0x141358ba0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_141358bb0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141358bb0

// @f4 0x141358bc0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_141358bd0 {
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool lambda_3763db3e_op_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace f4m_141358bd0

// @f4 0x141358c00
// hkMath::quadReciprocal   hkssemathfuncs.inl:74
namespace f4m_141358c10 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_141358c10

// @f4 0x141358c20
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_141358c30 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_141358c30

// @f4 0x141358c30
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141358c40 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141358c40

// @f4 0x141358c80
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141358c90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141358c90

// @f4 0x141358cd0
// <lambda_54585f80f34399220861d789d00bad3a>::operator()   bgsbasealias.h:166
namespace f4m_141358ce0 {
// An object visited by lambda_54585f80_op_call; slot 6 is the action applied to it.
struct VisitedObject141358ce0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Apply();
};

// Visitor callback: apply slot 6 to `object` when there is one; always continue (returns 1).
int32_t lambda_54585f80_op_call(void* context, VisitedObject141358ce0* object)
{
    if (object != NULL)
    {
        object->Apply();
    }
    return 1;
}
}   // namespace f4m_141358ce0

// @f4 0x141358d00
// <lambda_54585f80f34399220861d789d00bad3a>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_141358d10 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_54585f80(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_141358d10

// @f4 0x141358d30
// GameScript::SuspendedScript::Save   bgsgamescriptutils.cpp:365
namespace f4m_141358d40 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }
inline long AtomicIncrement(volatile long* v) { long count = _InterlockedIncrement(v); return count; }

namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
}

struct StreamBuffer_141358d40
{
    uint64_t base;              // 0x00
    uint64_t start;             // 0x08
    uint32_t* cursor;           // 0x10
};

class BSStorage
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const void* data);   // 0x28

    template <class T>
    BSStorageDefs::ErrorCode Write(T akValue)
    {
        BSStorageDefs::ErrorCode error;
        if (UseStreamBuffer && upStreamBuffer)
        {
            error = PrepareStreamBuffer(sizeof(T));
            if (error == BSStorageDefs::kNone)
            {
                StreamBuffer_141358d40* b = upStreamBuffer;
                *b->cursor = akValue;
                b->cursor += 1;
            }
        }
        else
        {
            error = Write(sizeof(T), &akValue);
        }
        return error;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);

    char pad08[8];
    StreamBuffer_141358d40* upStreamBuffer;     // 0x10
    bool UseStreamBuffer;                       // 0x18
};

namespace BSScript {
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    volatile long uiRefCount;       // 0x08
};
}

class GameVM
{
public:
    char pad00[0xb0];
    BSScript::IVirtualMachine* pVM;     // 0xb0
};
extern GameVM* DAT_1458d3308;

namespace GameScript {

struct SuspendedScript
{
    bool Save(BSStorage& arkStorage) const;

    unsigned int uiStackID;                 // 0x00
    BSScript::IVirtualMachine* pVM;         // 0x08
};

// src: PC_PDB_2019 0x141358d40
bool SuspendedScript::Save(BSStorage& arkStorage) const
{
    BSScript::IVirtualMachine* vm = 0;
    BSScript::IVirtualMachine* src = DAT_1458d3308->pVM;
    if (src)
    {
        vm = src;
        AtomicIncrement(&vm->uiRefCount);
    }
    bool result;
    if (vm == pVM)
    {
        if (arkStorage.Write(uiStackID) == BSStorageDefs::kNone)
            result = true;
        else
            result = false;
    }
    else
    {
        result = false;
    }
    if (vm && AtomicDecrement(&vm->uiRefCount) == 0)
        delete vm;
    return result;
}

}
}   // namespace f4m_141358d40

// @f4 0x141358df0
// GameScript::SuspendedScript::Load   bgsgamescriptutils.cpp:376
namespace f4m_141358e00 {
extern "C" void* DAT_1458d3308;

struct RefCounted_141358e00 {
    void** vtable;
    volatile long refCount;
};

struct Cls_141358e00 {
    uint32_t unk00;
    RefCounted_141358e00* unk08;
};

struct Vtbl_141358e00 {
    void* unk00[4];
    int (*unk20)(void* self, int a, void* out);
};

extern "C" bool GameScript_SuspendedScript_Load(Cls_141358e00* self, void* arg)
{
    void* rax = DAT_1458d3308;
    RefCounted_141358e00* rcx = self->unk08;
    RefCounted_141358e00* r8 = *reinterpret_cast<RefCounted_141358e00**>(
        reinterpret_cast<uint8_t*>(rax) + 0xb0);
    if (r8 != rcx) {
        if (r8 != nullptr) {
            _InterlockedIncrement(&r8->refCount);
        }
        self->unk08 = r8;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&rcx->refCount) == 0) {
                reinterpret_cast<void(*)(void*, int)>(rcx->vtable[0])(rcx, 1);
            }
        }
    }
    Vtbl_141358e00* vtbl = *reinterpret_cast<Vtbl_141358e00**>(arg);
    uint32_t out;
    int edx = vtbl->unk20(arg, 4, &out);
    if (edx == 0) {
        self->unk00 = out;
    }
    return edx == 0;
}
}   // namespace f4m_141358e00

// @f4 0x141358e70
// GameScript::SaveSuspendedScriptArray   bgsgamescriptutils.cpp:386
namespace f4m_141358e80 {
namespace BSStorageDefs
{
	enum ErrorCode
	{
		kSuccess = 0
	};

	struct StreamBuffer
	{
		char* pBegin;
		char* pEnd;
		char* pCurrent;
	};
}

class BSStorage
{
public:
	virtual ~BSStorage();
	virtual void V01();
	virtual void V02();
	virtual void V03();
	virtual void V04();
	virtual BSStorageDefs::ErrorCode Write(size_t aNumBytes, const void* apData);

	template <class T> __forceinline bool WriteData(T aData)
	{
		BSStorageDefs::ErrorCode e;
		if (UseStreamBuffer && upStreamBuffer)
		{
			e = PrepareStreamBuffer(sizeof(T));
			if (e == BSStorageDefs::kSuccess)
			{
				BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
				*(T*)pBuffer->pCurrent = aData;
				pBuffer->pCurrent += sizeof(T);
			}
		}
		else
			e = Write(sizeof(T), &aData);
		return e == BSStorageDefs::kSuccess;
	}

protected:
	BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t aNumBytes);

	unsigned int uiRefCount;
	std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
	bool UseStreamBuffer;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
	unsigned int size() const { return BSTArrayBase::size; }
	T* data() const { return (T*)A::data; }
};

namespace GameScript
{
	struct SuspendedScript
	{
		bool Save(BSStorage& arStorage) const;
		char pad[0x10];
	};

	struct It
	{
		const SuspendedScript* p;
		It(const SuspendedScript* a) : p(a) {}
		bool operator!=(const It& o) const { return p != o.p; }
		void operator++() { ++p; }
		const SuspendedScript& operator*() const { return *p; }
	};

	// src: PC_PDB_2019 0x141358e80
	bool SaveSuspendedScriptArray(BSStorage& arkStorage, BSTArray<GameScript::SuspendedScript,BSTArrayHeapAllocator> const& akSuspendedScripts)
	{
		bool bResult = arkStorage.WriteData(akSuspendedScripts.size());
		if (bResult)
		{
			bool bOk = true;
			unsigned int n = akSuspendedScripts.size();
			const SuspendedScript* b = !n ? 0 : akSuspendedScripts.data();
			const SuspendedScript* e = !n ? 0 : akSuspendedScripts.data() + n;
			if (b != e)
			{
				bOk = true;
				do
				{
					if (!b->Save(arkStorage))
					{
						bOk = false;
						break;
					}
					++b;
				} while (b != e);
			}
			bResult = bOk;
		}
		return bResult;
	}
}
}   // namespace f4m_141358e80

// @f4 0x141359100
// GameScript::LogFormError   bgsgamescriptutils.cpp:424
namespace f4m_141359110 {
// BGSBaseAlias: polymorphic alias reference.  // src: PDB 1.10.155
struct BGSBaseAlias;

// BSScript::IVirtualMachine: script VM interface.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;  // +0x00
};

// BSScript::ErrorLogger::Severity: error severity level.  // src: PDB 1.10.155
enum class Severity : int
{
    kWarning = 0,
    kError = 1,
    kFatal = 2,
};

// BSScript::ICachedErrorMessage: cached error message for lambda-based formatting.  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;         // +0x00
    const void* Functor;         // +0x08 the formatting lambda capture
    BSFixedString sCachedValue;  // +0x10 cached text
};

// Stack locals matching the original layout (0x38 bytes, plus 0x28 shadow = 0x60).
struct LogAliasErrorLocals
{
    const BGSBaseAlias* captureAlias;   // +0x00
    IVirtualMachine* captureVM;         // +0x08
    const void* capturePtr;             // +0x10
    const char* captureError;           // +0x18
    CachedErrorMessage msg;             // +0x20 (vftable at +0x28, Functor at +0x30, sCachedValue at +0x38)
};

// The lambda vtable for CachedErrorMessageImpl.  // src: PDB 1.10.155
extern const void* DAT_142d91a08;

extern "C"
{
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* apThis);  // ICachedErrorMessage ctor  // src: PDB 1.10.155
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* apThis);  // ICachedErrorMessage dtor  // src: PDB 1.10.155
void BSFixedString_ctor(BSFixedString* apThis);       // BSFixedString ctor  // src: PDB 1.10.155
void BSFixedString_dtor(BSFixedString* apThis);       // BSFixedString dtor  // src: PDB 1.10.155
}

// GameScript::LogAliasError  // src: PC_PDB_2019 0x141359110
// Logs an alias resolution error through the script VM's cached error mechanism.
extern "C" void GameScript_LogFormError(
    const BGSBaseAlias* apAlias,
    const char* apError,
    IVirtualMachine* apVM,
    unsigned int aStackID,
    Severity aSeverity)
{
    LogAliasErrorLocals locals;
    locals.captureAlias = apAlias;
    locals.captureVM = apVM;
    locals.capturePtr = &locals.captureAlias;
    locals.captureError = apError;

    BSScript_ICachedErrorMessage_ctor(&locals.msg);
    locals.msg.vftable = &DAT_142d91a08;
    locals.msg.Functor = &locals.capturePtr;
    BSFixedString_ctor(&locals.msg.sCachedValue);

    // PostCachedErrorToLogger at vtable slot 60.  // src: PDB 1.10.155
    ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, Severity))apVM->__vftable[60])(
        apVM, &locals.msg, aStackID, aSeverity);

    BSFixedString_dtor(&locals.msg.sCachedValue);
    BSScript_ICachedErrorMessage_dtor(&locals.msg);
}
}   // namespace f4m_141359110

// @f4 0x141359190
// GameScript::LogFormError   bgsgamescriptutils.cpp:451
namespace f4m_1413591a0 {
struct Object_1413591a0;

struct Vtable_1413591a0 {
    uint8_t unk00[0x1e0];                                                            
    void (*unk1e0)(void* self, void* message, uint32_t stackId, uint32_t severity);   
};

struct Object2_1413591a0 {
    Vtable_1413591a0* vtable;    
};

struct LambdaState_1413591a0 {
    const Object_1413591a0* form;    
    uint16_t uniqueId;                
    LambdaState_1413591a0* self;      
    const char* error;                
};

struct Object3_1413591a0 {
    uint64_t unk00;    
};

struct Object4_1413591a0 {
    void* vtablePtr;                
    void* callback;                 
    Object3_1413591a0 text;   
};

struct CombinedFrame_1413591a0 {
    LambdaState_1413591a0 state;             
    Object4_1413591a0 message;    
};

extern "C" {
    extern void* DAT_142d91a20;
    void GameScript_LogFormError(const Object_1413591a0* form, const char* error, Object2_1413591a0* vm, uint32_t stackId, uint32_t severity);
    void BSScript_ICachedErrorMessage_ctor(Object4_1413591a0* message);
    void BSFixedString_ctor(Object3_1413591a0* text);
    void BSFixedString_dtor(Object3_1413591a0* text);
    void BSScript_ICachedErrorMessage_dtor(Object4_1413591a0* message);
}

void GameScript_LogFormError_2(const Object_1413591a0* form, uint16_t uniqueId, const char* error, Object2_1413591a0* vm, uint32_t stackId, uint32_t severity)
{
    if (uniqueId == 0)
        GameScript_LogFormError(form, error, vm, stackId, severity);
    else {
        CombinedFrame_1413591a0 frame;
        frame.state.form = form;
        frame.state.uniqueId = uniqueId;
        frame.state.self = &frame.state;
        frame.state.error = error;

        BSScript_ICachedErrorMessage_ctor(&frame.message);
        frame.message.vtablePtr = &DAT_142d91a20;
        frame.message.callback = &frame.state.self;
        BSFixedString_ctor(&frame.message.text);

        vm->vtable->unk1e0(vm, &frame.message, stackId, severity);

        BSFixedString_dtor(&frame.message.text);
        BSScript_ICachedErrorMessage_dtor(&frame.message);
    }
}
}   // namespace f4m_1413591a0

// @f4 0x141359250
// GameScript::LogFormError   bgsgamescriptutils.cpp:476
namespace f4m_141359260 {
extern "C" void GameScript_LogFormError(void* self, void* a, void* b, uint32_t c, uint32_t d);
extern "C" void GameScript_LogFormError_2(void* a, uint16_t b, void* c, void* d, uint32_t e, uint32_t f);

struct Obj_141359260 {
    void* unk00;
    void* unk08;
    uint16_t unk10;
};

extern "C" void GameScript_LogFormError_3(Obj_141359260* self, void* a, void* b, uint32_t c, uint32_t d)
{
    void* p = self->unk00;
    if (p != nullptr) {
        GameScript_LogFormError(p, a, b, c, d);
        return;
    }
    GameScript_LogFormError_2(self->unk08, self->unk10, a, b, c, d);
}
}   // namespace f4m_141359260

// @f4 0x1413592a0
// GameScript::LogFormError   bgsgamescriptutils.cpp:491
namespace f4m_1413592b0 {
class TESForm;
class TESObjectREFR;

namespace BSScript {
class IVirtualMachine;
namespace ErrorLogger {
enum Severity { kInfo, kWarning, kError, kFatal };
}
}

namespace GameScript {

class FormOrInventoryObj
{
public:
    TESForm* GetForm() const;
    TESObjectREFR* GetContainer() const;
    uint16_t GetUniqueID() const;

    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

void LogFormError(const TESForm* aForm, const char* asError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);
void LogFormError(const TESForm* aForm, uint16_t aUniqueID, const char* asError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

// src: PC_PDB_2019 0x1413592b0
void LogFormError(const FormOrInventoryObj& aObj, const char* asError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity)
{
    TESForm* form = aObj.GetForm();
    if (form)
        LogFormError(form, asError, apVM, auiStackID, aeSeverity);
    else
        LogFormError((const TESForm*)aObj.GetContainer(), aObj.GetUniqueID(), asError, apVM, auiStackID, aeSeverity);
}

}
}   // namespace f4m_1413592b0

// @f4 0x141359340
// GameScript::LogAliasError   bgsgamescriptutils.cpp:507
namespace f4m_141359350 {
// BGSBaseAlias: polymorphic alias reference.  // src: PDB 1.10.155
struct BGSBaseAlias;

// BSScript::IVirtualMachine: script VM interface.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;  // +0x00
};

// BSScript::ErrorLogger::Severity: error severity level.  // src: PDB 1.10.155
enum class Severity : int
{
    kWarning = 0,
    kError = 1,
    kFatal = 2,
};

// BSScript::ICachedErrorMessage: cached error message for lambda-based formatting.  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;         // +0x00
    const void* Functor;         // +0x08 the formatting lambda capture
    BSFixedString sCachedValue;  // +0x10 cached text
};

// Stack locals matching the original layout (0x38 bytes, plus 0x28 shadow = 0x60).
struct LogAliasErrorLocals
{
    const BGSBaseAlias* captureAlias;   // +0x00
    IVirtualMachine* captureVM;         // +0x08
    const void* capturePtr;             // +0x10
    const char* captureError;           // +0x18
    CachedErrorMessage msg;             // +0x20 (vftable at +0x28, Functor at +0x30, sCachedValue at +0x38)
};

// The lambda vtable for CachedErrorMessageImpl.  // src: PDB 1.10.155
extern const void* DAT_142d91a38;

extern "C"
{
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* apThis);  // ICachedErrorMessage ctor  // src: PDB 1.10.155
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* apThis);  // ICachedErrorMessage dtor  // src: PDB 1.10.155
void BSFixedString_ctor(BSFixedString* apThis);       // BSFixedString ctor  // src: PDB 1.10.155
void BSFixedString_dtor(BSFixedString* apThis);       // BSFixedString dtor  // src: PDB 1.10.155
}

// GameScript::LogAliasError  // src: PC_PDB_2019 0x141359350
// Logs an alias resolution error through the script VM's cached error mechanism.
extern "C" void GameScript_LogAliasError(
    const BGSBaseAlias* apAlias,
    const char* apError,
    IVirtualMachine* apVM,
    unsigned int aStackID,
    Severity aSeverity)
{
    LogAliasErrorLocals locals;
    locals.captureAlias = apAlias;
    locals.captureVM = apVM;
    locals.capturePtr = &locals.captureAlias;
    locals.captureError = apError;

    BSScript_ICachedErrorMessage_ctor(&locals.msg);
    locals.msg.vftable = &DAT_142d91a38;
    locals.msg.Functor = &locals.capturePtr;
    BSFixedString_ctor(&locals.msg.sCachedValue);

    // PostCachedErrorToLogger at vtable slot 60.  // src: PDB 1.10.155
    ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, Severity))apVM->__vftable[60])(
        apVM, &locals.msg, aStackID, aSeverity);

    BSFixedString_dtor(&locals.msg.sCachedValue);
    BSScript_ICachedErrorMessage_dtor(&locals.msg);
}
}   // namespace f4m_141359350

// @f4 0x1413593d0
// GameScript::LogHandleError   bgsgamescriptutils.cpp:533
namespace f4m_1413593e0 {
namespace BSScript
{
    class IVirtualMachine;

    class ErrorLogger
    {
    public:
        enum Severity : int;
    };
}

struct HandleCapture
{
    BSScript::IVirtualMachine* vm;
    uint64_t handle;
};

struct ErrorFormatter
{
    HandleCapture* object;
    const char* error;
};

struct CachedHandleError
{
    const void* vtable;
    ErrorFormatter* formatter;
    const void* cachedString;
};

struct VirtualMachineMethods
{
    void* precedingMethods[60];
    void (*reportError)(BSScript::IVirtualMachine*, CachedHandleError&, uint32_t,
                        BSScript::ErrorLogger::Severity);
};

namespace BSScript
{
    class IVirtualMachine
    {
    public:
        const VirtualMachineMethods* methods;
    };
}

extern const unsigned char DAT_142d91a50[];
void BSScript_ICachedErrorMessage_ctor(CachedHandleError* message);
void BSScript_ICachedErrorMessage_dtor(CachedHandleError* message);
void BSFixedString_ctor(const void** string);
void BSFixedString_dtor(const void** string);

namespace GameScript
{
    // src: PC_PDB_2019 0x1413593e0
    void LogHandleError(uint64_t aObjHandle, const char* apError, BSScript::IVirtualMachine* apVM,
                        uint32_t aStackID, BSScript::ErrorLogger::Severity aSeverity)
    {
        HandleCapture object;
        object.handle = aObjHandle;
        object.vm = apVM;
        ErrorFormatter formatter = { &object, apError };

        CachedHandleError message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = DAT_142d91a50;
        message.formatter = &formatter;
        BSFixedString_ctor(&message.cachedString);
        apVM->methods->reportError(apVM, message, aStackID, aSeverity);
        BSFixedString_dtor(&message.cachedString);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
}
}   // namespace f4m_1413593e0

// @f4 0x141359460
// GameScript::WriteFormIDToSave   bgsgamescriptutils.cpp:547
namespace f4m_141359470 {
struct Result
{
    uint8_t unknown000;
    uint8_t unknown001;
    uint8_t unknown002;
};

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(int kind, Result* result);
};

void BGSNumericIDIndex_SetNumericID(Result* result);

bool GameScript_WriteFormIDToSave(Object* object)
{
    Result result = {0, 0, 0};
    BGSNumericIDIndex_SetNumericID(&result);
    return object->unknown028(3, &result) == 0;
}
}   // namespace f4m_141359470

// @f4 0x1413594b0
// GameScript::ReadFormIDFromSave   bgsgamescriptutils.cpp:559
namespace f4m_1413594c0 {
class BSStorage
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int Read(uint32_t auiSize, void* apBuffer) const;   // slot 4
};

class BGSNumericIDIndex
{
public:
    uint32_t GetNumericID();
    uint8_t ucData[3];
};

namespace GameScript
{
    class HandlePolicy
    {
    public:
        uint32_t GetSaveRemappedFormID(uint32_t auiFormID) const;
    };
}

class GameVM
{
public:
    char pad[0x1e0];
    GameScript::HandlePolicy HandlePolicyInst;
};

extern GameVM* DAT_1458d3308;

namespace GameScript
{
    bool ReadFormIDFromSave(const BSStorage& aStorage, uint32_t& arFormID);
}

// src: PC_PDB_2019 0x1413594c0
bool GameScript::ReadFormIDFromSave(const BSStorage& aStorage, uint32_t& arFormID)
{
    BGSNumericIDIndex index;
    index.ucData[0] = 0;
    index.ucData[1] = 0;
    index.ucData[2] = 0;
    bool bSuccess = aStorage.Read(3, &index) == 0;
    if (bSuccess)
        arFormID = DAT_1458d3308->HandlePolicyInst.GetSaveRemappedFormID(index.GetNumericID());
    return bSuccess;
}
}   // namespace f4m_1413594c0

// @f4 0x141359520
// GameScript::ReadFormIDFromSaveNoRemap   bgsgamescriptutils.cpp:576
namespace f4m_141359530 {
// Reads a three-byte packed value from the load stream and, when the read succeeds, stores its decoded form in
// a_out. Returns whether the read succeeded.

struct Packed24
{
	uint8_t byte0;  // 00
	uint8_t byte1;  // 01
	uint8_t byte2;  // 02

	uint32_t BGSNumericIDIndex_GetNumericID() const;
};

struct LoadStream
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual int32_t Read(uint32_t a_size, void* a_buffer);

	bool GameScript_ReadFormIDFromSaveNoRemap(uint32_t* a_out);
};

bool LoadStream::GameScript_ReadFormIDFromSaveNoRemap(uint32_t* a_out)
{
	Packed24 packed;
	packed.byte0 = 0;
	packed.byte1 = 0;
	packed.byte2 = 0;
	bool ok = Read(3, &packed) == 0;
	if (ok)
		*a_out = packed.BGSNumericIDIndex_GetNumericID();
	return ok;
}
}   // namespace f4m_141359530

// @f4 0x14135b670
// GameScript::DetectionLOSToTarget   bgsgamescriptutils.cpp:852
namespace f4m_14135b680 {
struct Actor;

struct Form
{
    void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;

    Actor* AsActor()
    {
        return formType == 0x41 ? reinterpret_cast<Actor*>(this) : 0;
    }
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern Actor* pPlayer;

bool PlayerCharacter_HasLOSToTarget(Actor* actor, Form* target, bool& valid);
bool Actor_RequestLOS(Actor* actor, Actor* target, uint32_t interaction);

bool GameScript_DetectionLOSToTarget(Actor* actor, Form* target, bool& valid)
{
    valid = false;
    if (actor && target)
    {
        if (actor == TESObjectREFR_pPlayerRefr)
        {
            return PlayerCharacter_HasLOSToTarget(pPlayer, target, valid);
        }
        Actor* targetActor = target->AsActor();
        if (targetActor)
        {
            valid = true;
            return Actor_RequestLOS(actor, targetActor, 3);
        }
    }
    return false;
}
}   // namespace f4m_14135b680

// @f4 0x14135ba00
// GameScript::LoadObjectReferenceHandle   bgsgamescriptutils.cpp:981
namespace f4m_14135ba10 {
// src: PDB 1.10.155
struct BSStorage;

// src: PDB 1.10.155
struct BSStorageVtbl
{
    char pad[0x20];
    unsigned int (*Read)(BSStorage* self, unsigned __int64 size, unsigned char* dst);
};

// src: PDB 1.10.155
struct BSStorage
{
    BSStorageVtbl* vtable;
};

// src: PDB 1.10.155
struct BGSNumericIDIndex
{
    unsigned char cData1;
    unsigned char cData2;
    unsigned char cData3;
};

// src: PDB 1.10.155
struct BSPointerHandle
{
    unsigned int iBits;
};

struct TESObjectREFR;
struct TESForm;

// src: PDB 1.10.155
struct TESFormVtbl
{
    char pad[0x198];
    TESObjectREFR* (*IsReference_2)(TESForm* self);
};

// src: PDB 1.10.155
struct TESForm
{
    TESFormVtbl* vtable;
};

// GetNumericID // src: PDB 1.10.155
extern unsigned int BGSNumericIDIndex_GetNumericID(BGSNumericIDIndex* index);

extern unsigned __int64 DAT_1458d3308;

// GetSaveRemappedFormID // src: PDB 1.10.155
extern unsigned int GameScript_HandlePolicy_GetSaveRemappedFormID(void* handlePolicy, unsigned int numericId);

// GetFormByNumericID // src: PDB 1.10.155
extern TESForm* TESForm_GetFormByNumericID(unsigned int formId);

// GetHandle // src: PDB 1.10.155
extern BSPointerHandle* TESObjectREFR_GetHandle(TESObjectREFR* reference, BSPointerHandle* handle);

// GameScript::LoadObjectReferenceHandle // src: PDB 1.10.155
bool GameScript_LoadObjectReferenceHandle(BSStorage* aStorage, BSPointerHandle* arObj, bool* arDataValid)
{
    BSStorageVtbl* vtable = aStorage->vtable;
    BGSNumericIDIndex numericId;
    numericId.cData1 = 0;
    numericId.cData2 = 0;
    numericId.cData3 = 0;
    unsigned int status = vtable->Read(aStorage, 3, (unsigned char*)&numericId);
    bool readOk = status == 0;

    if (readOk)
    {
        unsigned int numericID = BGSNumericIDIndex_GetNumericID(&numericId);
        void* handlePolicy = (void*)(DAT_1458d3308 + 0x1e0);
        unsigned int savedFormId = GameScript_HandlePolicy_GetSaveRemappedFormID(handlePolicy, numericID);
        if (savedFormId != 0)
        {
            TESForm* form = TESForm_GetFormByNumericID(savedFormId);
            bool valid = form != nullptr;
            if (valid)
            {
                TESObjectREFR* reference = form->vtable->IsReference_2(form);
                if (reference != nullptr)
                    arObj->iBits = TESObjectREFR_GetHandle(reference, (BSPointerHandle*)&numericId)->iBits;
                else
                    valid = false;
            }
            *arDataValid = *arDataValid && valid;
        }
    }
    return readOk;
}
}   // namespace f4m_14135ba10

// @f4 0x14135beb0
// GameScript::SortBySaveIDFunctor::operator()   bgsgamescriptutils.cpp:1051
namespace f4m_14135bec0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8(void*);
};

struct Object4
{
    void* m0;
};

int GameScript_SortBySaveIDFunctor_op_call(Object2* apArg1, Object* apArg2, Object4* apArg3)
{
    void* result = apArg1->m0->vf8(apArg2->m0);
    void* hoist0 = apArg3->m0;
    void* result2 = apArg1->m0->vf8(hoist0);
    int result3 = 0;
    if ((unsigned __int64)(void*)result < (unsigned __int64)(void*)result2)
    {
        result3 = -1;
    }
    else if ((unsigned __int64)(void*)result > (unsigned __int64)(void*)result2)
    {
        result3 = 1;
    }
    return result3;
}
}   // namespace f4m_14135bec0

// @f4 0x14135bf20
// GameScript::SaveEmptyMap   bgsgamescriptutils.cpp:1068
namespace f4m_14135bf30 {
struct WriteBuffer
{
    uint8_t unknown000[0x10];
    int* writePointer;
};

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(int count, int* value);

    uint8_t unknown008Bytes[0x8];
    WriteBuffer* buffer;
    uint8_t flag;
};

int BSStorage_PrepareStreamBuffer(Object* object, int count);

bool GameScript_SaveEmptyMap(Object* object)
{
    int value = 0;
    if (object->flag == 0 || object->buffer == 0)
        return object->unknown028(4, &value) == 0;

    int result = BSStorage_PrepareStreamBuffer(object, 4);
    if (result == 0)
    {
        WriteBuffer* buffer = object->buffer;
        *buffer->writePointer = value;
        ++buffer->writePointer;
    }
    return result == 0;
}
}   // namespace f4m_14135bf30

// @f4 0x14135bfa0
// GameScript::SaveEmptySet   bgsgamescriptutils.cpp:1077
namespace f4m_14135bfb0 {
struct WriteBuffer
{
    uint8_t unknown000[0x10];
    int* writePointer;
};

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(int count, int* value);

    uint8_t unknown008Bytes[0x8];
    WriteBuffer* buffer;
    uint8_t flag;
};

int BSStorage_PrepareStreamBuffer(Object* object, int count);

bool GameScript_SaveEmptySet(Object* object)
{
    int value = 0;
    if (object->flag == 0 || object->buffer == 0)
        return object->unknown028(4, &value) == 0;

    int result = BSStorage_PrepareStreamBuffer(object, 4);
    if (result == 0)
    {
        WriteBuffer* buffer = object->buffer;
        *buffer->writePointer = value;
        ++buffer->writePointer;
    }
    return result == 0;
}
}   // namespace f4m_14135bfb0

// @f4 0x14135c020
// GameScript::`anonymous namespace'::GetPositionWithNode   bgsgamescriptutils.cpp:345
namespace f4m_14135c030 {
// src: PC_PDB_2019 0x14135c030
// GameScript::(anonymous)::GetPositionWithNode: the world position of a named node in a reference's 3D, or the
// reference's own position when the node name is empty or the node is not found.

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    unsigned int QLength() const;

    void* pData;    // 00
};

// src: modding community (NiPoint3A: 16-byte aligned point)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3A& kPt) { _mm_store_ps(&x, _mm_load_ps(&kPt.x)); }
    NiPoint3A& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }
};

// src: NetImmerse (NiTransform)
class NiTransform
{
public:
    float rotate[3][4];     // 00
    NiPoint3 translate;     // 30
    float scale;            // 3c
};

// src: NetImmerse (NiAVObject)
class NiAVObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual NiAVObject* GetObjectByName(const BSFixedString& kName);    // 2e

    char unk08[0x68];
    NiTransform world;  // 70
};

// src: PC_PDB_2019 (OBJ_REFR)
class OBJ_REFR
{
public:
    NiPoint3A angle;        // 00
    NiPoint3A location;     // 10
    void* objectReference;  // 20
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // 8b

    char unk08[0xb8];
    OBJ_REFR data;  // c0
};

// Defined in an anonymous namespace inside GameScript in the original.
namespace GameScript {

    NiPoint3 GetPositionWithNode(const TESObjectREFR& aRefr, const BSFixedString& asNode)
    {
        NiPoint3A retVal = aRefr.data.location;
        if (asNode.QLength())
        {
            NiAVObject* p3D = aRefr.Get3D(false);
            if (p3D)
            {
                NiAVObject* pNode = p3D->GetObjectByName(asNode);
                if (pNode)
                    retVal = pNode->world.translate;
            }
        }
        return retVal;
    }

}
}   // namespace f4m_14135c030

// @f4 0x14135c1c0
// <lambda_c5ed8583cd9c561a896fa7473d7a9353>::operator()   bgsgamescriptutils.cpp:459
namespace f4m_14135c1d0 {
struct Form_14135c1d0
{
    char pad00[0x14];
    uint32_t formID;            // 0x14
};

struct EventKey_14135c1d0
{
    Form_14135c1d0* form;       // 0x00
    uint16_t type;              // 0x08
};

class Sink_14135c1d0
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual void Unknown58();
    virtual void Unknown60();
    virtual void Unknown68();
    virtual void Unknown70();
    virtual void Send(void* event, void* argument);   // 0x78
};

struct Manager_14135c1d0
{
    char pad000[0x1e0];
    Sink_14135c1d0 sink;        // 0x1E0
};

extern Manager_14135c1d0* DAT_1458d3308;

void* GameScript_HandlePolicy_GetHandleForInventoryID(uint16_t type, uint32_t formID);

// Builds the event for the key's type and form ID and sends it to the manager's sink with the argument.
void lambda_c5ed8583_op_call(EventKey_14135c1d0* key, void* argument)
{
    Sink_14135c1d0* sink = &DAT_1458d3308->sink;
    uint32_t formID = key->form ? key->form->formID : 0;
    void* event = GameScript_HandlePolicy_GetHandleForInventoryID(key->type, formID);
    sink->Send(event, argument);
}
}   // namespace f4m_14135c1d0

// @f4 0x14135c310
// <lambda_669174e3a790a9d49699230fb2e564a4>::operator()   bgsgamescriptutils.cpp:535
namespace f4m_14135c320 {
extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct Target_FUN_14135c320 {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void Apply(void* a, void* b);
};

struct Source_FUN_14135c320 {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50();
    virtual Target_FUN_14135c320* GetTarget();
};

struct Owner_FUN_14135c320 {
    Source_FUN_14135c320* source;  // +0x00
    void* value;                   // +0x08
};

void lambda_669174e3_op_call(Owner_FUN_14135c320* owner, void* arg)
{
    ContextSave context(0x12);
    Target_FUN_14135c320* target = owner->source->GetTarget();
    target->Apply(owner->value, arg);
    context.Restore();
}
}   // namespace f4m_14135c320

// @f4 0x14135c3a0
// <lambda_3f05b2284942471abef61df84649a149>::operator()   bgsgamescriptutils.cpp:1107
namespace f4m_14135c3b0 {
// Describes a tracked quest for the debug display: formats "Quest <name> (<form id>) being tracked..." into a
// 1 KB stack string (BSStringT_SPrintF) and stores it in the given BSFixedString. Real names unknown.

extern const char DAT_142c4bb83[];   // ""

// src: symbol map (BSFixedString assignment from a C string is bound)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* text);

    const char* data;
};

// A string with a 1 KB inline buffer for formatted text (name unknown).
struct DebugString14135c3b0
{
    DebugString14135c3b0() : text(0), length(0) {}
    void BSStringT_SPrintF(const char* format, ...);   // printf into the buffer
    const char* c_str() const { return text ? text : DAT_142c4bb83; }

    char buffer[0x400];   // 000
    char* text;           // 400
    uint32_t length;      // 408
};

class TESQuest14135c3b0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetName() const;   // slot 58

    char unk08[0x14 - 0x08];
    uint32_t formID;   // 14
};

struct QuestTracker14135c3b0
{
    void Describe(BSFixedString& description);

    TESQuest14135c3b0* quest;   // 00
};

void QuestTracker14135c3b0::Describe(BSFixedString& description)
{
    DebugString14135c3b0 text;
    TESQuest14135c3b0* trackedQuest = quest;
    uint32_t formID = trackedQuest->formID;
    text.BSStringT_SPrintF("Quest %s (%08X) being tracked...", trackedQuest->GetName(), formID);
    description = text.c_str();
}
}   // namespace f4m_14135c3b0

// @f4 0x14135c430
// <lambda_336031ded9834cecd57097a98ff4cd86>::operator()   bgsgamescriptutils.cpp:1116
namespace f4m_14135c440 {
extern const char DAT_142c4bb83[]; // ""
extern const char DAT_142d91920[]; // the "%s (%08X)"-style form format

class BSFixedString
{
public:
	BSFixedString& operator=(const char* apString);

	void* pData;
};

class FixedLengthMemoryManagementPol
{
public:
	char cBuffer[1024];
};

template <class T, unsigned int N, class Pol> class BSStringT : public Pol
{
public:
	BSStringT() : pString(0), uiLength(0) {}
	int SPrintF(const char* apFormat, ...);
	const T* c_str() const { return pString ? pString : DAT_142c4bb83; }

	T* pString;
	unsigned int uiLength;
};

class TESForm
{
public:
	virtual void V00();
	virtual void V01();
	virtual void V02();
	virtual void V03();
	virtual void V04();
	virtual void V05();
	virtual void V06();
	virtual void V07();
	virtual void V08();
	virtual void V09();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual const char* GetFormEditorID() const;

	char pad08[0x14 - 0x8];
	unsigned int uiFormID;
};

// The error carries the form it is about.
struct FormError
{
	TESForm* pForm;
};

// src: PC_PDB_2019 0x14135c440 (Game/Script/BGSGameScriptUtils.cpp); formats the form named in an error
void lambda_336031de_op_call(const FormError& arError, BSFixedString& arText)
{
	BSStringT<char, 1024, FixedLengthMemoryManagementPol> buffer;
	TESForm* pForm = arError.pForm;
	const unsigned int uiFormID = pForm->uiFormID;
	buffer.SPrintF(DAT_142d91920, pForm->GetFormEditorID(), uiFormID);
	arText = buffer.c_str();
}
}   // namespace f4m_14135c440

// @f4 0x14135c4c0
// <lambda_b3124df4a3043de82c08effc2d80eb75>::operator()   bgsgamescriptutils.cpp:1126
namespace f4m_14135c4d0 {
struct Name;

// A fixed text buffer with the formatted result.  src: reasoned name
struct TextBuffer {
    char data[0x400];
    const char* text;
    uint32_t length;
};

// src: string "Cannot convert ..."
extern const char DAT_142d91960[];
// The empty string.  src: reasoned name
extern const char DAT_142c4bb83[];

void BSStringT_SPrintF(TextBuffer* buffer, const char* format, const char* value);
void BSFixedString_op_shift_left(Name* name, const char* text);

// Sets the name to the "cannot convert" warning for the given text.
void lambda_b3124df4_op_call(const char* const* value, Name* name)
{
    TextBuffer buffer;
    buffer.text = 0;
    buffer.length = 0;
    BSStringT_SPrintF(&buffer, DAT_142d91960, *value);
    BSFixedString_op_shift_left(name, buffer.text ? buffer.text : DAT_142c4bb83);
}
}   // namespace f4m_14135c4d0

// @f4 0x14135c530
// <lambda_02b7b79382ae866593bd4f88b9282ded>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14135c540 {
struct Manager14135c540 {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager14135c540* DAT_1438ccfd8;
// Register (id, object) in the manager's handle table.
void BSResource_Streamer_RescheduleEntry_2(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct Visitor14135c540 {
    uint32_t id;

    bool lambda_02b7b793_op_call(void* const* object);
};

bool Visitor14135c540::lambda_02b7b793_op_call(void* const* object)
{
    if (*object != NULL)
    {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->handles, *object, id);
    }
    return false;
}
}   // namespace f4m_14135c540

// @f4 0x14135c5b0
// <lambda_4d51ef46731fb33eca67adb869f6b612>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14135c5c0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_4d51ef46_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14135c5c0

// @f4 0x14135c620
// BSScript::Internal::CreateVarFromValue<TESObjectREFR>   bsscripttypetraitsobject.inl:44
namespace f4m_14135c630 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_2(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x40, typeInfo))
                source = BSScript_TypeInfo_ctor(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            BSScript_Internal_BindCObject(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_2(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_14135c630

// @f4 0x14135ca80
// BSScript::Internal::CreateVarFromValue<BGSLocation>   bsscripttypetraitsobject.inl:44
namespace f4m_14135ca90 {
struct RefCounted {
    virtual void DeleteThis(uint32_t flag);

    long refCount;

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
};

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    TypeDesc() {}

    explicit TypeDesc(uint32_t code) { Init(code); }

    void Init(uint32_t code) {
        raw = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeDesc type;
    uint64_t data;

    Variable() : type(0) { data = 0; }
};

struct VariableValue {
    TypeDesc type;
    uint64_t data;
};

struct Info {
    uint8_t field_00[0x10];
    uint8_t field_10[8];
};

struct Factory {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void* slot_07(uint32_t code, void* name);
};

struct Context {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual bool slot_09(uint32_t code, RefCounted** out);
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void slot_0c();
    virtual void slot_0d();
    virtual void slot_0e();
    virtual void slot_0f();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual bool slot_17(void* key, RefCounted** out);
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_1a();
    virtual void slot_1b();
    virtual void slot_1c();
    virtual void slot_1d();
    virtual void slot_1e();
    virtual bool slot_1f(void* handle, void* key, void* arg, RefCounted** out, bool flag);
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_2a();
    virtual void slot_2b();
    virtual void slot_2c();
    virtual void slot_2d();
    virtual void slot_2e();
    virtual void slot_2f();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual Factory* slot_33();
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

TypeDesc* BSScript_TypeInfo_ctor(TypeDesc* result, RefCounted** object, int flag);
Info* BSScript_TypeInfo_GetObjectTypeInfo(TypeDesc* type);
void* BSFixedString_QString(void* key);
void BSScript_Internal_BindCObject_2(RefCounted** object, void* name, Factory* factory, Context* context);
TypeDesc* BSScript_TypeInfo_ctor_2(TypeDesc* result, Info* info, int flag);
void BSScript_Variable_Cleanup(VariableValue* variable);
void BSScript_Variable_FromObject(Variable* variable, RefCounted** object);
int BSScript_Object_DecRef(RefCounted* object);
void BSScript_Object_dtor(RefCounted* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Drops one reference and frees the object when it was the last.
inline void ReleaseObject(RefCounted* object)
{
    if (object != 0) {
        if (BSScript_Object_DecRef(object) == 0) {
            BSScript_Object_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, object, false);
        }
    }
}
// Finds or builds an object for a name and stores it in a variable.
Variable BSScript_Internal_CreateVarFromValue_2(void* name, Context* context)
{
    Variable result;
    if (name != 0) {
        RefCounted* owner = 0;
        TypeDesc buffer;
        TypeDesc one;
        TypeDesc* source;
        if (context->slot_09(0x6b, &owner)) {
            source = BSScript_TypeInfo_ctor(&buffer, &owner, 0);
        } else {
            one.Init(1);
            source = &one;
        }
        TypeDesc type = *source;
        if (owner != 0)
            owner->DecRef();
        Info* info = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        RefCounted* found = 0;
        void* handle = context->slot_33()->slot_07(0x6b, name);
        void* key = BSFixedString_QString(&info->field_10);
        if (!context->slot_1f(handle, key, 0, &found, false)) {
            if (context->slot_17(&info->field_10, &found)) {
                if (found != 0)
                    BSScript_Internal_BindCObject_2(&found, name, context->slot_33(), context);
            }
        }
        if (found != 0) {
            TypeDesc other;
            TypeDesc newType = *BSScript_TypeInfo_ctor_2(&other, info, 0);
            VariableValue old;
            old.type = result.type;
            result.type = newType;
            old.data = result.data;
            result.data = 0;
            BSScript_Variable_Cleanup(&old);
            BSScript_Variable_FromObject(&result, &found);
        }
        ReleaseObject(found);
    }
    return result;
}
}   // namespace f4m_14135ca90

// @f4 0x14135cf00
// <lambda_20fdb143ba4c0f0be37efbf7300fcdb5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14135cf10 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_20fdb143_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14135cf10

// @f4 0x14135cf20
// <lambda_20fdb143ba4c0f0be37efbf7300fcdb5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14135cf30 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_20fdb143(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14135cf30

// @f4 0x14135cf70
// <lambda_13ab586e6483dd4c018347a75c26a9b4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14135cf80 {
struct ScriptObjectEntry
{
    char unk00[0xc];
    volatile unsigned int uiFlags;  // 0C, state in bits 28-30
};

struct ScriptObjectManager;
extern ScriptObjectManager* DAT_1438ccfd0;
void BSResource_EntryDBBase_ForceLoadEntry_2(void* pkList, ScriptObjectEntry* pkEntry);

bool lambda_13ab586e_op_call(void*, ScriptObjectEntry* const& pkEntry)
{
    ScriptObjectEntry* pkObj = pkEntry;
    char* pkMgr = (char*)DAT_1438ccfd0;
    unsigned int uiState = pkObj->uiFlags & 0x70000000;
    if (uiState == 0x10000000 || uiState == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(pkMgr + 0x100, pkObj);
        uiState = pkObj->uiFlags;  // the state is re-read after the call; the value goes unused
    }
    return true;
}
}   // namespace f4m_14135cf80

// @f4 0x14135cfc0
// <lambda_13ab586e6483dd4c018347a75c26a9b4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14135cfd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_13ab586e(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14135cfd0

// @f4 0x14135d480
// <lambda_47dd0e5f5fa3efb6e5469630a358728e>::operator()   bgsgamescriptutils.cpp:324
namespace f4m_14135d490 {
// src: PC_PDB_2019 0x14135d490

extern "C" {
    extern uint32_t _tls_index;
    extern __declspec(thread) uint32_t etMemContextS;
    extern char DAT_142c4bb83[];
    void BSStringT_SPrintF_2(void*, const char*, const char*, const char*);
    void BSFixedString_ctor(void*);
    void BSFixedString_dtor(void*);
    void BSFixedString_op_shift_left(void*, const char*);
    const char* BSFixedString_QString(const void*);
}

struct ErrorBuffer {
    char data[520];
    const char* ptr;
    uint32_t length;
};

struct MessageObject;
struct ScriptContext;

struct Holder {
    ScriptContext* object;
    const char* name;
};

struct ScriptContext {
    virtual void p00(), p01(), p02(), p03(), p04(), p05(), p06(), p07(), p08(), p09();
    virtual void p10(), p11(), p12(), p13(), p14(), p15(), p16(), p17(), p18(), p19();
    virtual void p20(), p21(), p22(), p23(), p24(), p25(), p26(), p27(), p28(), p29();
    virtual void p30(), p31(), p32(), p33(), p34(), p35(), p36(), p37(), p38(), p39();
    virtual void p40(), p41(), p42(), p43(), p44(), p45(), p46(), p47(), p48(), p49();
    virtual void p50();
    virtual MessageObject* getMessage();
    const char* name;
};

struct MessageObject {
    virtual void q00(), q01(), q02(), q03(), q04(), q05(), q06(), q07(), q08(), q09();
    virtual void q10(), q11(), q12(), q13(), q14();
    virtual void format(const char*, BSFixedString&);
};

struct Captures {
    Holder* holder;
    const char* name;
};

void lambda_47dd0e5f_op_call(Captures* self, BSFixedString& result)
{
    BSFixedString messageBuffer;
    BSFixedString_ctor(&messageBuffer);

    Holder* holder = self->holder;
    const uint32_t previousContext = etMemContextS;
    etMemContextS = 18;

    MessageObject* messageObject = holder->object->getMessage();
    messageObject->format(holder->name, messageBuffer);

    etMemContextS = previousContext;

    char objectName[260];
    strncpy_s(objectName, sizeof(objectName), self->name, sizeof(objectName) - 1);

    objectName[259] = 0;
    ErrorBuffer errorBuffer;
    errorBuffer.ptr = 0;
    errorBuffer.length = 0;

    const char* messageText = BSFixedString_QString(&messageBuffer);
    BSStringT_SPrintF_2(&errorBuffer, "%s: %s.", messageText, objectName);

    const char* text = errorBuffer.ptr ? errorBuffer.ptr : DAT_142c4bb83;
    BSFixedString_op_shift_left(&result, text);

    errorBuffer.ptr = 0;
    BSFixedString_dtor(&messageBuffer);
}
}   // namespace f4m_14135d490

// @f4 0x14135d5a0
// BSScript::Internal::BindCObject<TESObjectREFR>   bsscripttypetraitsobject.inl:21
namespace f4m_14135d5b0 {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            BSScript_ObjectBindPolicy_BindObject(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace f4m_14135d5b0

// @f4 0x14135d670
// BSScript::Internal::BindCObject<TESForm>   bsscripttypetraitsobject.inl:21
namespace f4m_14135d680 {
// Binds a script object to the handle of a native object: if the virtual machine knows the object's script type
// and the handle is of that type (or empty), the bind policy attaches the object to the handle.

class ScriptTypeInfo
{
public:
	virtual ~ScriptTypeInfo();

	long refCount;       // 08
	BSFixedString name;  // 10
};

struct ScriptTypeInfoRef
{
	ScriptTypeInfoRef(const ScriptTypeInfoRef& a_rhs) :
		ptr(0)
	{
		if (a_rhs.ptr) {
			ptr = a_rhs.ptr;
			_InterlockedIncrement(&ptr->refCount);
		}
	}

	void Release()
	{
		if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
			delete ptr;
	}

	ScriptTypeInfo* ptr;
};

struct ScriptObject
{
	uint64_t unk00;          // 00
	ScriptTypeInfoRef type;  // 08
};

struct ScriptObjectPtr
{
	ScriptObject* ptr;  // 00
};

class IObjectHandlePolicy
{
public:
	virtual ~IObjectHandlePolicy();
	virtual bool HandleIsType(uint32_t a_typeID, uint64_t a_handle);
	virtual void Unk10();
	virtual void Unk18();
	virtual void Unk20();
	virtual void Unk28();
	virtual uint64_t EmptyHandle();
	virtual uint64_t GetHandleForObject(uint32_t a_typeID, const void* a_object);
};

struct ObjectBindPolicy
{
	void BSScript_ObjectBindPolicy_BindObject(ScriptObjectPtr& a_object, uint64_t a_handle);
};

class IVirtualMachine
{
public:
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void Unk20();
	virtual void Unk28();
	virtual void Unk30();
	virtual void Unk38();
	virtual void Unk40();
	virtual void Unk48();
	virtual void Unk50();
	virtual void Unk58();
	virtual bool GetScriptObjectType(const BSFixedString& a_name, uint32_t& a_typeID);
	virtual void Unk68();
	virtual void Unk70();
	virtual void Unk78();
	virtual void Unk80();
	virtual void Unk88();
	virtual void Unk90();
	virtual void Unk98();
	virtual void UnkA0();
	virtual void UnkA8();
	virtual void UnkB0();
	virtual void UnkB8();
	virtual void UnkC0();
	virtual void UnkC8();
	virtual void UnkD0();
	virtual void UnkD8();
	virtual void UnkE0();
	virtual void UnkE8();
	virtual void UnkF0();
	virtual void UnkF8();
	virtual void Unk100();
	virtual void Unk108();
	virtual void Unk110();
	virtual void Unk118();
	virtual void Unk120();
	virtual void Unk128();
	virtual void Unk130();
	virtual void Unk138();
	virtual void Unk140();
	virtual void Unk148();
	virtual void Unk150();
	virtual void Unk158();
	virtual void Unk160();
	virtual void Unk168();
	virtual void Unk170();
	virtual void Unk178();
	virtual void Unk180();
	virtual void Unk188();
	virtual void Unk190();
	virtual void Unk198();
	virtual void Unk1A0();
	virtual ObjectBindPolicy* GetObjectBindPolicy();
};

void BSScript_Internal_BindCObject_3(ScriptObjectPtr& a_object, const void* a_native, IObjectHandlePolicy& a_policy,
	IVirtualMachine& a_vm)
{
	uint32_t typeID = 0;
	ScriptTypeInfoRef type(a_object.ptr->type);
	if (a_vm.GetScriptObjectType(type.ptr->name, typeID)) {
		uint64_t handle = a_policy.GetHandleForObject(0, a_native);
		if (a_policy.HandleIsType(typeID, handle) || handle == a_policy.EmptyHandle()) {
			a_vm.GetObjectBindPolicy()->BSScript_ObjectBindPolicy_BindObject(a_object, handle);
		}
	}
	type.Release();
}
}   // namespace f4m_14135d680

// @f4 0x14135d740
// BSScript::Internal::BindCObject<BGSLocation>   bsscripttypetraitsobject.inl:21
namespace f4m_14135d750 {
namespace BSScript {

class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();

    volatile long refCount; // 08
    BSFixedString name;     // 10
};

class Object {
public:
    void* unk00;              // 00
    ObjectTypeInfo* typeInfo; // 08
};

class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t typeId, uint64_t handle);
    virtual bool IsHandleObjectAvailable(uint64_t handle);
    virtual bool Unk03();
    virtual bool Unk04();
    virtual bool Unk05();
    virtual uint64_t EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t typeId, const void* object);
};

class IObjectBindPolicy;

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual bool GetTypeIDForScriptObject(const BSFixedString& className, uint32_t& typeId);
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual IObjectBindPolicy* GetObjectBindPolicy();
};

} // namespace BSScript

void BSScript_ObjectBindPolicy_BindObject(BSScript::IObjectBindPolicy* policy, BSScript::Object** object, uint64_t handle);

// src: reasoned name (binds a script object to the handle of its native object when the handle fits the script type)
void BindScriptObjectToNative_14135d750(BSScript::Object** object, const void* native, BSScript::IObjectHandlePolicy* handlePolicy,
                              BSScript::IVirtualMachine* vm)
{
    uint32_t typeId = 0;
    BSScript::ObjectTypeInfo* typeInfo = 0;
    if ((*object)->typeInfo) {
        typeInfo = (*object)->typeInfo;
        _InterlockedIncrement(&typeInfo->refCount);
    }
    if (vm->GetTypeIDForScriptObject(typeInfo->name, typeId)) {
        uint64_t handle = handlePolicy->GetHandleForObject(0x6b, native);
        if (handlePolicy->HandleIsType(typeId, handle) || handle == handlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(vm->GetObjectBindPolicy(), object, handle);
        }
    }
    if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0) {
        delete typeInfo;
    }
}
}   // namespace f4m_14135d750

// @f4 0x14135d810
// BSScript::Internal::BindCObject<BGSKeyword>   bsscripttypetraitsobject.inl:21
namespace f4m_14135d820 {
class Target_14135d820
{
public:
    void BSScript_ObjectBindPolicy_BindObject(void* self, uint64_t value);
};

class Stream_14135d820
{
public:
    virtual void d0();
    virtual bool Check(uint32_t value, uint64_t pos);
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual uint64_t GetEnd();
    virtual uint64_t Seek(uint32_t count, uint64_t pos);
};

class Owner_14135d820
{
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual bool Lookup(void* key, uint32_t* out);
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual Target_14135d820* GetTarget();
};

class Counted_14135d820
{
public:
    virtual void* Destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t pad0c;
    char key[1];
};

struct Inner_14135d820
{
    uint64_t pad;
    Counted_14135d820* counted;
};

struct Holder_14135d820
{
    Inner_14135d820* inner;

    void BSScript_Internal_BindCObject_4(uint64_t pos, Stream_14135d820* stream, Owner_14135d820* owner);
};

void Holder_14135d820::BSScript_Internal_BindCObject_4(uint64_t pos, Stream_14135d820* stream, Owner_14135d820* owner)
{
    Counted_14135d820* c = 0;
    uint32_t value = 0;
    if (inner->counted)
    {
        c = inner->counted;
        _InterlockedIncrement((long*)&c->refCount);
    }
    if (owner->Lookup(c->key, &value))
    {
        uint64_t p = stream->Seek(4, pos);
        if (stream->Check(value, p) || p == stream->GetEnd())
            owner->GetTarget()->BSScript_ObjectBindPolicy_BindObject(this, p);
    }
    if (c && _InterlockedDecrement((long*)&c->refCount) == 0)
        c->Destroy(1);
}
}   // namespace f4m_14135d820

// @f4 0x14135f4d0
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_14135f4e0 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d91d28[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_14135f4e0 {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_14135f4e0(const StoryEventArgumentsCallable_14135f4e0& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_14135f4e0 {
    const void* vtable;
    StoryEventArgumentsCallable_14135f4e0 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_14135f4e0(const StoryEventArgumentsCallable_14135f4e0& source) : vtable(DAT_142d91d28), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Form_Construct_14135f4e0(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_14135f4e0& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_14135f4e0 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_14135f4e0));
    function->impl = block ? new (block) StoryEventFunctionImpl_14135f4e0(callable) : 0;
    return function;
}
}   // namespace f4m_14135f4e0

// @f4 0x14135f650
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_14135f660 {
void std_Func_class_Do_alloc(char*, void*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTThreadScrapFunction_ctor(char* arg0, char* arg1)
{
    struct Local20 {
        uint32_t f0;
        uint32_t f4;
        uint32_t f8;
        uint32_t fC;
        uint32_t f10;
        uint32_t f14;
        char* f18;
        char* f20;
        uint32_t f28;
    };
    Local20 out1;
    uint64_t out2;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    out1.f0 = value1;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x4));
    out1.f4 = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg1 + 0x8));
    out1.f8 = value3;
    uint32_t value4 = *reinterpret_cast<uint32_t*>((arg1 + 0xC));
    out1.fC = value4;
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg1 + 0x10));
    out1.f10 = value5;
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0x14));
    out1.f14 = value6;
    char* value7 = *reinterpret_cast<char**>((arg1 + 0x18));
    out1.f18 = value7;
    char* value8 = *reinterpret_cast<char**>((arg1 + 0x20));
    out1.f20 = value8;
    uint32_t value9 = *reinterpret_cast<uint32_t*>((arg1 + 0x28));
    out1.f28 = value9;
    std_Func_class_Do_alloc(arg0, &out1, &out2);
    return arg0;
}
}   // namespace f4m_14135f660

// @f4 0x14135f700
// std::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymou   functional:618
namespace f4m_14135f710 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_ctor(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_ctor(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc(this, d, &scratch);
    return this;
}
}   // namespace f4m_14135f710

// @f4 0x14135f720
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_14135f730 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<LocationStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d91b28[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<LocationStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_14135f730 {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_14135f730(const StoryEventArgumentsCallable_14135f730& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_14135f730 {
    const void* vtable;
    StoryEventArgumentsCallable_14135f730 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_14135f730(const StoryEventArgumentsCallable_14135f730& source) : vtable(DAT_142d91b28), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Location_Construct_14135f730(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_14135f730& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_14135f730 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_14135f730));
    function->impl = block ? new (block) StoryEventFunctionImpl_14135f730(callable) : 0;
    return function;
}
}   // namespace f4m_14135f730

// @f4 0x14135f8a0
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_14135f8b0 {
void BSCore_CreateThreadScrapFunction(void* apThis);

void* BSTThreadScrapFunction_ctor_2(void* apThis)
{
	BSCore_CreateThreadScrapFunction(apThis);
	return apThis;
}
}   // namespace f4m_14135f8b0

// @f4 0x14135f9a0
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_14135f9b0 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    uint8_t unknown010[0x8];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_2(Object* object, Source* request, Result* result);

Object* BSTThreadScrapFunction_ctor_3(Object* object, const Source* source)
{
    Source request;
    request.unknown000 = source->unknown000;
    request.unknown004 = source->unknown004;
    request.unknown008 = source->unknown008;
    request.unknown00c = source->unknown00c;
    request.unknown018 = source->unknown018;
    request.unknown020 = source->unknown020;
    request.unknown028 = source->unknown028;

    Result result;
    std_Func_class_Do_alloc_2(object, &request, &result);
    return object;
}
}   // namespace f4m_14135f9b0

// @f4 0x14135fa30
// std::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymou   functional:618
namespace f4m_14135fa40 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_ctor_2(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_2(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_ctor_2(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_2(this, d, &scratch);
    return this;
}
}   // namespace f4m_14135fa40

// @f4 0x14135fa50
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_14135fa60 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    uint8_t unknown00c[0x4];
    void* unknown010;
    void* unknown018;
    int unknown020;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_3(Object* object, Source* request, Result* result);

Object* BSTThreadScrapFunction_ctor_4(Object* object, const Source* source)
{
    Source request;
    request.unknown000 = source->unknown000;
    request.unknown004 = source->unknown004;
    request.unknown008 = source->unknown008;
    request.unknown010 = source->unknown010;
    request.unknown018 = source->unknown018;
    request.unknown020 = source->unknown020;

    Result result;
    std_Func_class_Do_alloc_3(object, &request, &result);
    return object;
}
}   // namespace f4m_14135fa60

// @f4 0x14135fad0
// std::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymou   functional:618
namespace f4m_14135fae0 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_ctor_3(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_3(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_ctor_3(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_3(this, d, &scratch);
    return this;
}
}   // namespace f4m_14135fae0

// @f4 0x14135faf0
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_14135fb00 {
void BSCore_CreateThreadScrapFunction_2(void* apThis);

void* BSTThreadScrapFunction_ctor_5(void* apThis)
{
	BSCore_CreateThreadScrapFunction_2(apThis);
	return apThis;
}
}   // namespace f4m_14135fb00

// @f4 0x14135fbf0
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_14135fc00 {
void BSCore_CreateThreadScrapFunction_3(void* apThis);

void* BSTThreadScrapFunction_ctor_6(void* apThis)
{
	BSCore_CreateThreadScrapFunction_3(apThis);
	return apThis;
}
}   // namespace f4m_14135fc00

// @f4 0x14135fcf0
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_14135fd00 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    int unknown010;
    uint8_t unknown014[0x4];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_4(Object* object, Source* request, Result* result);

Object* BSTThreadScrapFunction_ctor_7(Object* object, const Source* source)
{
    Source request;
    request.unknown000 = source->unknown000;
    request.unknown004 = source->unknown004;
    request.unknown008 = source->unknown008;
    request.unknown00c = source->unknown00c;
    request.unknown010 = source->unknown010;
    request.unknown018 = source->unknown018;
    request.unknown020 = source->unknown020;
    request.unknown028 = source->unknown028;

    Result result;
    std_Func_class_Do_alloc_4(object, &request, &result);
    return object;
}
}   // namespace f4m_14135fd00

// @f4 0x14135fd90
// std::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymou   functional:618
namespace f4m_14135fda0 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_ctor_4(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_4(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_ctor_4(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_4(this, d, &scratch);
    return this;
}
}   // namespace f4m_14135fda0

// @f4 0x14135fdb0
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_14135fdc0 {
extern "C" void std_Func_class_Do_alloc_5(void* self, void* src, void* out);

struct Src_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSTThreadScrapFunction_ctor_8(void* self, Src_14135fdc0* src)
{
    Tmp_14135fdc0 tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    std_Func_class_Do_alloc_5(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace f4m_14135fdc0

// @f4 0x14135fe40
// std::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymou   functional:618
namespace f4m_14135fe50 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_ctor_5(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_5(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_ctor_5(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_5(this, d, &scratch);
    return this;
}
}   // namespace f4m_14135fe50

// @f4 0x14135fe60
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_14135fe70 {
extern "C" void std_Func_class_Do_alloc_6(void* self, void* src, void* out);

struct Src_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSTThreadScrapFunction_ctor_9(void* self, Src_14135fdc0* src)
{
    Tmp_14135fdc0 tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    std_Func_class_Do_alloc_6(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace f4m_14135fe70

// @f4 0x14135fef0
// std::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymou   functional:618
namespace f4m_14135ff00 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_ctor_6(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_6(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_ctor_6(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_6(this, d, &scratch);
    return this;
}
}   // namespace f4m_14135ff00

// @f4 0x14135ff10
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_14135ff20 {
extern "C" void std_Func_class_Do_alloc_7(void* self, void* src, void* out);

struct FUN_14135ff20_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct FUN_14135ff20_Dst {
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
};

extern "C" FUN_14135ff20_Dst* BSTThreadScrapFunction_ctor_10(FUN_14135ff20_Dst* self, FUN_14135ff20_Src* src)
{
    FUN_14135ff20_Src local;
    local.unk00 = src->unk00;
    local.unk04 = src->unk04;
    local.unk08 = src->unk08;
    local.unk10 = src->unk10;
    local.unk18 = src->unk18;
    local.unk20 = src->unk20;
    std_Func_class_Do_alloc_7(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace f4m_14135ff20

// @f4 0x14135ff90
// std::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymou   functional:618
namespace f4m_14135ffa0 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_ctor_7(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_7(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_ctor_7(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_7(this, d, &scratch);
    return this;
}
}   // namespace f4m_14135ffa0

// @f4 0x14135ffb0
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_14135ffc0 {
extern "C" void std_Func_class_Do_alloc_8(void* self, void* src, void* out);

struct Src_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSTThreadScrapFunction_ctor_11(void* self, Src_14135fdc0* src)
{
    Tmp_14135fdc0 tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    std_Func_class_Do_alloc_8(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace f4m_14135ffc0

// @f4 0x141360040
// std::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymou   functional:618
namespace f4m_141360050 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_ctor_8(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_8(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_ctor_8(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_8(this, d, &scratch);
    return this;
}
}   // namespace f4m_141360050

// @f4 0x141360060
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_141360070 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    int unknown010;
    uint8_t unknown014[0x4];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_9(Object* object, Source* request, Result* result);

Object* BSTThreadScrapFunction_ctor_12(Object* object, const Source* source)
{
    Source request;
    request.unknown000 = source->unknown000;
    request.unknown004 = source->unknown004;
    request.unknown008 = source->unknown008;
    request.unknown00c = source->unknown00c;
    request.unknown010 = source->unknown010;
    request.unknown018 = source->unknown018;
    request.unknown020 = source->unknown020;
    request.unknown028 = source->unknown028;

    Result result;
    std_Func_class_Do_alloc_9(object, &request, &result);
    return object;
}
}   // namespace f4m_141360070

// @f4 0x141360100
// std::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymou   functional:618
namespace f4m_141360110 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_ctor_9(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_9(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_ctor_9(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_9(this, d, &scratch);
    return this;
}
}   // namespace f4m_141360110

// @f4 0x141360120
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_141360130 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    int unknown010;
    uint8_t unknown014[0x4];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_10(Object* object, Source* request, Result* result);

Object* BSTThreadScrapFunction_ctor_13(Object* object, const Source* source)
{
    Source request;
    request.unknown000 = source->unknown000;
    request.unknown004 = source->unknown004;
    request.unknown008 = source->unknown008;
    request.unknown00c = source->unknown00c;
    request.unknown010 = source->unknown010;
    request.unknown018 = source->unknown018;
    request.unknown020 = source->unknown020;
    request.unknown028 = source->unknown028;

    Result result;
    std_Func_class_Do_alloc_10(object, &request, &result);
    return object;
}
}   // namespace f4m_141360130

// @f4 0x1413601c0
// std::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymou   functional:618
namespace f4m_1413601d0 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_ctor_10(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_10(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_ctor_10(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_10(this, d, &scratch);
    return this;
}
}   // namespace f4m_1413601d0

// @f4 0x1413601e0
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_1413601f0 {
extern "C" void std_Func_class_Do_alloc_11(void* self, void* src, void* out);

struct Src_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSTThreadScrapFunction_ctor_14(void* self, Src_14135fdc0* src)
{
    Tmp_14135fdc0 tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    std_Func_class_Do_alloc_11(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace f4m_1413601f0

// @f4 0x141360270
// std::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymou   functional:618
namespace f4m_141360280 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_ctor_11(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_11(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_ctor_11(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_11(this, d, &scratch);
    return this;
}
}   // namespace f4m_141360280

// @f4 0x141360290
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_1413602a0 {
extern "C" void std_Func_class_Do_alloc_12(void* self, void* src, void* out);

struct Src_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSTThreadScrapFunction_ctor_15(void* self, Src_14135fdc0* src)
{
    Tmp_14135fdc0 tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    std_Func_class_Do_alloc_12(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace f4m_1413602a0

// @f4 0x141360320
// std::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymou   functional:618
namespace f4m_141360330 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_ctor_12(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_12(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_ctor_12(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_12(this, d, &scratch);
    return this;
}
}   // namespace f4m_141360330

// @f4 0x141360340
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_141360350 {
void BSCore_CreateThreadScrapFunction_4(void* apThis);

void* BSTThreadScrapFunction_ctor_16(void* apThis)
{
	BSCore_CreateThreadScrapFunction_4(apThis);
	return apThis;
}
}   // namespace f4m_141360350

// @f4 0x141360440
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_141360450 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d91e28[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_141360450 {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_141360450(const StoryEventArgumentsCallable_141360450& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_141360450 {
    const void* vtable;
    StoryEventArgumentsCallable_141360450 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_141360450(const StoryEventArgumentsCallable_141360450& source) : vtable(DAT_142d91e28), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct_141360450(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_141360450& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_141360450 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_141360450));
    function->impl = block ? new (block) StoryEventFunctionImpl_141360450(callable) : 0;
    return function;
}
}   // namespace f4m_141360450

// @f4 0x1413605c0
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_1413605d0 {
void BSCore_CreateThreadScrapFunction_5(void* apThis);

void* BSTThreadScrapFunction_ctor_17(void* apThis)
{
	BSCore_CreateThreadScrapFunction_5(apThis);
	return apThis;
}
}   // namespace f4m_1413605d0

// @f4 0x1413606c0
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_1413606d0 {
extern "C" void std_Func_class_Do_alloc_13(void* self, void* src, void* out);

struct Src_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSTThreadScrapFunction_ctor_18(void* self, Src_14135fdc0* src)
{
    Tmp_14135fdc0 tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    std_Func_class_Do_alloc_13(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace f4m_1413606d0

// @f4 0x141360750
// std::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymou   functional:618
namespace f4m_141360760 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_ctor_13(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_13(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_ctor_13(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_13(this, d, &scratch);
    return this;
}
}   // namespace f4m_141360760

// @f4 0x141360770
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_141360780 {
extern "C" void std_Func_class_Do_alloc_14(void* self, void* src, void* out);

struct FUN_14135ff20_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct FUN_14135ff20_Dst {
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
};

extern "C" FUN_14135ff20_Dst* BSTThreadScrapFunction_ctor_19(FUN_14135ff20_Dst* self, FUN_14135ff20_Src* src)
{
    FUN_14135ff20_Src local;
    local.unk00 = src->unk00;
    local.unk04 = src->unk04;
    local.unk08 = src->unk08;
    local.unk10 = src->unk10;
    local.unk18 = src->unk18;
    local.unk20 = src->unk20;
    std_Func_class_Do_alloc_14(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace f4m_141360780

// @f4 0x1413607f0
// std::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymou   functional:618
namespace f4m_141360800 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_ctor_14(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_14(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_ctor_14(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_14(this, d, &scratch);
    return this;
}
}   // namespace f4m_141360800

// @f4 0x141360810
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_141360820 {
void BSCore_CreateThreadScrapFunction_6(void* apThis);

void* BSTThreadScrapFunction_ctor_20(void* apThis)
{
	BSCore_CreateThreadScrapFunction_6(apThis);
	return apThis;
}
}   // namespace f4m_141360820

// @f4 0x141360910
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_141360920 {
extern "C" void std_Func_class_Do_alloc_15(void* self, void* src, void* out);

struct FUN_14135ff20_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct FUN_14135ff20_Dst {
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
};

extern "C" FUN_14135ff20_Dst* BSTThreadScrapFunction_ctor_21(FUN_14135ff20_Dst* self, FUN_14135ff20_Src* src)
{
    FUN_14135ff20_Src local;
    local.unk00 = src->unk00;
    local.unk04 = src->unk04;
    local.unk08 = src->unk08;
    local.unk10 = src->unk10;
    local.unk18 = src->unk18;
    local.unk20 = src->unk20;
    std_Func_class_Do_alloc_15(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace f4m_141360920

// @f4 0x141360990
// std::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymou   functional:618
namespace f4m_1413609a0 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_ctor_15(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_15(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_ctor_15(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_15(this, d, &scratch);
    return this;
}
}   // namespace f4m_1413609a0

// @f4 0x1413609b0
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_1413609c0 {
void BSCore_CreateThreadScrapFunction_7();

void *BSTThreadScrapFunction_ctor_22(void *object) {
  BSCore_CreateThreadScrapFunction_7();
  return object;
}
}   // namespace f4m_1413609c0

// @f4 0x141360ab0
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::StoryEventArgument   bstscrapfunction.h:74
namespace f4m_141360ac0 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<UIntStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d91da8[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<UIntStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_141360ac0 {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_141360ac0(const StoryEventArgumentsCallable_141360ac0& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_141360ac0 {
    const void* vtable;
    StoryEventArgumentsCallable_141360ac0 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_141360ac0(const StoryEventArgumentsCallable_141360ac0& source) : vtable(DAT_142d91da8), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_UInt_Construct_141360ac0(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_141360ac0& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_141360ac0 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_141360ac0));
    function->impl = block ? new (block) StoryEventFunctionImpl_141360ac0(callable) : 0;
    return function;
}
}   // namespace f4m_141360ac0

// @f4 0x141360e10
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::FormStoryEventArgConverter,   bstscrapfunction.h:51
namespace f4m_141360e20 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d91d28[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_141360e20 {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_141360e20(const StoryEventArgumentsCallable_141360e20& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_141360e20 {
    const void* vtable;
    StoryEventArgumentsCallable_141360e20 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_141360e20(const StoryEventArgumentsCallable_141360e20& source) : vtable(DAT_142d91d28), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Form_Construct_141360e20(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_141360e20& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_141360e20 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_141360e20));
    function->impl = block ? new (block) StoryEventFunctionImpl_141360e20(callable) : 0;
    return function;
}
}   // namespace f4m_141360e20

// @f4 0x141360ec0
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::KeywordStoryEventArgConvert   bstscrapfunction.h:51
namespace f4m_141360ed0 {
void std_Func_class_Do_alloc(char*, void*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSCore_CreateThreadScrapFunction_8(char* arg0, char* arg1)
{
    struct Local20 {
        uint32_t f0;
        uint32_t f4;
        uint32_t f8;
        uint32_t fC;
        uint32_t f10;
        uint32_t f14;
        char* f18;
        char* f20;
        uint32_t f28;
    };
    Local20 out1;
    uint64_t out2;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    out1.f0 = value1;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x4));
    out1.f4 = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg1 + 0x8));
    out1.f8 = value3;
    uint32_t value4 = *reinterpret_cast<uint32_t*>((arg1 + 0xC));
    out1.fC = value4;
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg1 + 0x10));
    out1.f10 = value5;
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0x14));
    out1.f14 = value6;
    char* value7 = *reinterpret_cast<char**>((arg1 + 0x18));
    out1.f18 = value7;
    char* value8 = *reinterpret_cast<char**>((arg1 + 0x20));
    out1.f20 = value8;
    uint32_t value9 = *reinterpret_cast<uint32_t*>((arg1 + 0x28));
    out1.f28 = value9;
    std_Func_class_Do_alloc(arg0, &out1, &out2);
    return arg0;
}
}   // namespace f4m_141360ed0

// @f4 0x141360f30
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConver   bstscrapfunction.h:51
namespace f4m_141360f40 {
// BSCore::CreateThreadScrapFunction<StoryEventArguments>  // src: PDB 1.10.155

extern const unsigned char DAT_142d91b28[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);
extern void* MemoryManager_GetThreadScrapHeap(void* buffer);
extern void* ScrapHeap_Allocate(void* heap, unsigned __int64 size, unsigned alignment);

// Guard whose zeroed state must be published before the init check.
struct Guard
{
    volatile int state;
};

struct StoryEventArguments
{
    unsigned int uiVarIndex;      // 0x00
    unsigned char pad0[0x0C];     // 0x04
    const void* TheEvent;         // 0x10
    void* rVM;                    // 0x18
    unsigned int uiArgCount;      // 0x20
    unsigned char pad1[0x0C];     // 0x24
};

struct ScrapFunctionImpl
{
    const void* vftable;          // 0x00
    unsigned int uiVarIndex;      // 0x08
    unsigned char pad0[0x0C];     // 0x0C
    const void* TheEvent;         // 0x18
    void* rVM;                    // 0x20
    unsigned int uiArgCount;      // 0x28
    unsigned char pad1[0x0C];     // 0x2C
};

struct ThreadScrapFunction
{
    unsigned char pad0[0x18];     // 0x00
    ScrapFunctionImpl* impl;      // 0x18
};

ThreadScrapFunction* BSCore_CreateThreadScrapFunction_9(ThreadScrapFunction* result, StoryEventArguments* arFunctor)
{
    Guard guard;
    guard.state = 0;

    unsigned int uiVarIndex = arFunctor->uiVarIndex;
    const void* TheEvent = arFunctor->TheEvent;
    void* rVM = arFunctor->rVM;
    unsigned int uiArgCount = arFunctor->uiArgCount;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    void* heap = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    ScrapFunctionImpl* impl = (ScrapFunctionImpl*)ScrapHeap_Allocate(heap, 0x38, 8);
    if (impl != nullptr)
    {
        const void** vt = &impl->vftable;
        *vt = DAT_142d91b28;
        impl->uiVarIndex = uiVarIndex;
        impl->TheEvent = TheEvent;
        impl->rVM = rVM;
        impl->uiArgCount = uiArgCount;
        result->impl = impl;
    }
    else
    {
        result->impl = nullptr;
    }
    return result;
}
}   // namespace f4m_141360f40

// @f4 0x141360fe0
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConver   bstscrapfunction.h:51
namespace f4m_141360ff0 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d91f68[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_141360ff0 {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_141360ff0(const StoryEventArgumentsCallable_141360ff0& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_141360ff0 {
    const void* vtable;
    StoryEventArgumentsCallable_141360ff0 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_141360ff0(const StoryEventArgumentsCallable_141360ff0& source) : vtable(DAT_142d91f68), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Location_Construct_141360ff0(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_141360ff0& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_141360ff0 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_141360ff0));
    function->impl = block ? new (block) StoryEventFunctionImpl_141360ff0(callable) : 0;
    return function;
}
}   // namespace f4m_141360ff0

// @f4 0x1413610a0
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConver   bstscrapfunction.h:51
namespace f4m_1413610b0 {
extern "C" void std_Func_class_Do_alloc_2(void* self, void* src, void* out);

struct Src_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSCore_CreateThreadScrapFunction_10(void* self, Src_14135fdc0* src)
{
    Tmp_14135fdc0 tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    std_Func_class_Do_alloc_2(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace f4m_1413610b0

// @f4 0x141361100
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConver   bstscrapfunction.h:51
namespace f4m_141361110 {
extern "C" void std_Func_class_Do_alloc_3(void* self, void* src, void* out);

struct FUN_14135ff20_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct FUN_14135ff20_Dst {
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
};

extern "C" FUN_14135ff20_Dst* BSCore_CreateThreadScrapFunction_11(FUN_14135ff20_Dst* self, FUN_14135ff20_Src* src)
{
    FUN_14135ff20_Src local;
    local.unk00 = src->unk00;
    local.unk04 = src->unk04;
    local.unk08 = src->unk08;
    local.unk10 = src->unk10;
    local.unk18 = src->unk18;
    local.unk20 = src->unk20;
    std_Func_class_Do_alloc_3(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace f4m_141361110

// @f4 0x141361150
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConver   bstscrapfunction.h:51
namespace f4m_141361160 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<LocationStoryEventArgConverter, RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d91be8[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<LocationStoryEventArgConverter, RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_141361160 {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_141361160(const StoryEventArgumentsCallable_141361160& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_141361160 {
    const void* vtable;
    StoryEventArgumentsCallable_141361160 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_141361160(const StoryEventArgumentsCallable_141361160& source) : vtable(DAT_142d91be8), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Location_Construct_141361160(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_141361160& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_141361160 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_141361160));
    function->impl = block ? new (block) StoryEventFunctionImpl_141361160(callable) : 0;
    return function;
}
}   // namespace f4m_141361160

// @f4 0x141361210
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,G   bstscrapfunction.h:51
namespace f4m_141361220 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d91ca8[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_141361220 {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_141361220(const StoryEventArgumentsCallable_141361220& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_141361220 {
    const void* vtable;
    StoryEventArgumentsCallable_141361220 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_141361220(const StoryEventArgumentsCallable_141361220& source) : vtable(DAT_142d91ca8), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct_141361220(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_141361220& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_141361220 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_141361220));
    function->impl = block ? new (block) StoryEventFunctionImpl_141361220(callable) : 0;
    return function;
}
}   // namespace f4m_141361220

// @f4 0x1413612d0
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,G   bstscrapfunction.h:51
namespace f4m_1413612e0 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    int unknown010;
    uint8_t unknown014[0x4];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_4(Object* object, Source* request, Result* result);

Object* BSCore_CreateThreadScrapFunction_12(Object* object, const Source* source)
{
    Source request;
    request.unknown000 = source->unknown000;
    request.unknown004 = source->unknown004;
    request.unknown008 = source->unknown008;
    request.unknown00c = source->unknown00c;
    request.unknown010 = source->unknown010;
    request.unknown018 = source->unknown018;
    request.unknown020 = source->unknown020;
    request.unknown028 = source->unknown028;

    Result result;
    std_Func_class_Do_alloc_4(object, &request, &result);
    return object;
}
}   // namespace f4m_1413612e0

// @f4 0x141361330
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,G   bstscrapfunction.h:51
namespace f4m_141361340 {
extern "C" void std_Func_class_Do_alloc_5(void* self, void* src, void* out);

struct Src_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSCore_CreateThreadScrapFunction_13(void* self, Src_14135fdc0* src)
{
    Tmp_14135fdc0 tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    std_Func_class_Do_alloc_5(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace f4m_141361340

// @f4 0x141361390
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,G   bstscrapfunction.h:51
namespace f4m_1413613a0 {
struct ReferenceArgument
{
    uint32_t handle;
    uint32_t formId;

    ReferenceArgument(const ReferenceArgument& source)
        : handle(source.handle), formId(source.formId) {}

};
struct EmptyArgument {};
struct Location;
struct ScriptObject;

struct StoryEventArguments
{
    ReferenceArgument subject;
    ReferenceArgument target;
    EmptyArgument placeholder;
    const Location* location;
    const ScriptObject* context;
    uint32_t condition;

    StoryEventArguments(const StoryEventArguments& source)
        : subject(source.subject), target(source.target), location(source.location),
          context(source.context), condition(source.condition)
    {
    }
};

struct StoryArgumentFunction;
struct ScrapAllocator {};

void std_Func_class_Do_alloc_6(StoryArgumentFunction* function, StoryEventArguments arguments,
                   const ScrapAllocator& allocator);

StoryArgumentFunction* BSCore_CreateThreadScrapFunction_14(StoryArgumentFunction* function,
                                    const StoryEventArguments& arguments)
{
    ScrapAllocator allocator;
    std_Func_class_Do_alloc_6(function, arguments, allocator);
    return function;
}
}   // namespace f4m_1413613a0

// @f4 0x1413613f0
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,G   bstscrapfunction.h:51
namespace f4m_141361400 {
extern "C" void std_Func_class_Do_alloc_7(void* self, void* src, void* out);

struct FUN_14135ff20_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct FUN_14135ff20_Dst {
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
};

extern "C" FUN_14135ff20_Dst* BSCore_CreateThreadScrapFunction_15(FUN_14135ff20_Dst* self, FUN_14135ff20_Src* src)
{
    FUN_14135ff20_Src local;
    local.unk00 = src->unk00;
    local.unk04 = src->unk04;
    local.unk08 = src->unk08;
    local.unk10 = src->unk10;
    local.unk18 = src->unk18;
    local.unk20 = src->unk20;
    std_Func_class_Do_alloc_7(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace f4m_141361400

// @f4 0x141361440
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,G   bstscrapfunction.h:51
namespace f4m_141361450 {
extern "C" void std_Func_class_Do_alloc_8(void* self, void* src, void* out);

struct Src_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSCore_CreateThreadScrapFunction_16(void* self, Src_14135fdc0* src)
{
    Tmp_14135fdc0 tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    std_Func_class_Do_alloc_8(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace f4m_141361450

// @f4 0x1413614a0
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,G   bstscrapfunction.h:51
namespace f4m_1413614b0 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    int unknown010;
    uint8_t unknown014[0x4];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_9(Object* object, Source* request, Result* result);

Object* BSCore_CreateThreadScrapFunction_17(Object* object, const Source* source)
{
    Source request;
    request.unknown000 = source->unknown000;
    request.unknown004 = source->unknown004;
    request.unknown008 = source->unknown008;
    request.unknown00c = source->unknown00c;
    request.unknown010 = source->unknown010;
    request.unknown018 = source->unknown018;
    request.unknown020 = source->unknown020;
    request.unknown028 = source->unknown028;

    Result result;
    std_Func_class_Do_alloc_9(object, &request, &result);
    return object;
}
}   // namespace f4m_1413614b0

// @f4 0x141361500
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,G   bstscrapfunction.h:51
namespace f4m_141361510 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    int unknown010;
    uint8_t unknown014[0x4];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_10(Object* object, Source* request, Result* result);

Object* BSCore_CreateThreadScrapFunction_18(Object* object, const Source* source)
{
    Source request;
    request.unknown000 = source->unknown000;
    request.unknown004 = source->unknown004;
    request.unknown008 = source->unknown008;
    request.unknown00c = source->unknown00c;
    request.unknown010 = source->unknown010;
    request.unknown018 = source->unknown018;
    request.unknown020 = source->unknown020;
    request.unknown028 = source->unknown028;

    Result result;
    std_Func_class_Do_alloc_10(object, &request, &result);
    return object;
}
}   // namespace f4m_141361510

// @f4 0x141361560
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,G   bstscrapfunction.h:51
namespace f4m_141361570 {
struct Params_141361570
{
    Params_141361570(const Params_141361570& other)
    {
        a = other.a;
        b = other.b;
        c = other.c;
        d = other.d;
        e = other.e;
        f = other.f;
        g = other.g;
    }

    uint32_t a;     // 0x00
    uint32_t b;     // 0x04
    uint32_t c;     // 0x08
    uint32_t d;     // 0x0c
    char pad10[8];
    uint64_t e;     // 0x18
    uint64_t f;     // 0x20
    uint32_t g;     // 0x28
};

struct Result_141361570
{
    void* value;
};

struct Target_141361570;

Target_141361570* std_Func_class_Do_alloc_11(Target_141361570* self, Params_141361570 params, Result_141361570* result);

Target_141361570* BSCore_CreateThreadScrapFunction_19(Target_141361570* self, Params_141361570 params)
{
    Result_141361570 result;
    std_Func_class_Do_alloc_11(self, params, &result);
    return self;
}
}   // namespace f4m_141361570

// @f4 0x1413615c0
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,G   bstscrapfunction.h:51
namespace f4m_1413615d0 {
extern "C" void std_Func_class_Do_alloc_12(void* self, void* src, void* out);

struct Src_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp_14135fdc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSCore_CreateThreadScrapFunction_20(void* self, Src_14135fdc0* src)
{
    Tmp_14135fdc0 tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    std_Func_class_Do_alloc_12(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace f4m_1413615d0

// @f4 0x141361620
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,G   bstscrapfunction.h:51
namespace f4m_141361630 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, BoolStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d920a8[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<RefStoryEventArgConverter, BoolStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_141361630 {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_141361630(const StoryEventArgumentsCallable_141361630& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_141361630 {
    const void* vtable;
    StoryEventArgumentsCallable_141361630 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_141361630(const StoryEventArgumentsCallable_141361630& source) : vtable(DAT_142d920a8), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct_141361630(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_141361630& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_141361630 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_141361630));
    function->impl = block ? new (block) StoryEventFunctionImpl_141361630(callable) : 0;
    return function;
}
}   // namespace f4m_141361630

// @f4 0x1413616e0
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,G   bstscrapfunction.h:51
namespace f4m_1413616f0 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d91e28[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_1413616f0 {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_1413616f0(const StoryEventArgumentsCallable_1413616f0& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_1413616f0 {
    const void* vtable;
    StoryEventArgumentsCallable_1413616f0 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_1413616f0(const StoryEventArgumentsCallable_1413616f0& source) : vtable(DAT_142d91e28), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct_1413616f0(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_1413616f0& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_1413616f0 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_1413616f0));
    function->impl = block ? new (block) StoryEventFunctionImpl_1413616f0(callable) : 0;
    return function;
}
}   // namespace f4m_1413616f0

// @f4 0x141361790
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,G   bstscrapfunction.h:51
namespace f4m_1413617a0 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d91ce8[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<RefStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_1413617a0 {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_1413617a0(const StoryEventArgumentsCallable_1413617a0& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_1413617a0 {
    const void* vtable;
    StoryEventArgumentsCallable_1413617a0 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_1413617a0(const StoryEventArgumentsCallable_1413617a0& source) : vtable(DAT_142d91ce8), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct_1413617a0(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_1413617a0& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_1413617a0 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_1413617a0));
    function->impl = block ? new (block) StoryEventFunctionImpl_1413617a0(callable) : 0;
    return function;
}
}   // namespace f4m_1413617a0

// @f4 0x141361850
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,G   bstscrapfunction.h:51
namespace f4m_141361860 {
// Request settings; the field at 0x10 is not carried over when copied.
struct Settings_141361860
{
    Settings_141361860(const Settings_141361860& other) :
        unk00(other.unk00), unk04(other.unk04), unk08(other.unk08), unk0C(other.unk0C), unk18(other.unk18), unk20(other.unk20), unk28(other.unk28)
    {
    }

    uint32_t unk00; // 0x00
    uint32_t unk04; // 0x04
    uint32_t unk08; // 0x08
    uint32_t unk0C; // 0x0C
    uint64_t unk10; // 0x10
    uint64_t unk18; // 0x18
    uint64_t unk20; // 0x20
    uint32_t unk28; // 0x28
};

struct Object_141361860
{
    Object_141361860* BSCore_CreateThreadScrapFunction_21(const Settings_141361860& settings);
    void              std_Func_class_Do_alloc_13(Settings_141361860* settings, uint32_t* result); // applies a copy of the settings
};

// Applies a copy of the settings and returns this.
Object_141361860* Object_141361860::BSCore_CreateThreadScrapFunction_21(const Settings_141361860& settings)
{
    Settings_141361860 copy(settings);
    uint32_t result;
    std_Func_class_Do_alloc_13(&copy, &result);
    return this;
}
}   // namespace f4m_141361860

// @f4 0x1413618b0
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,G   bstscrapfunction.h:51
namespace f4m_1413618c0 {
extern "C" void std_Func_class_Do_alloc_14(void* self, void* src, void* out);

struct FUN_14135ff20_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct FUN_14135ff20_Dst {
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
};

extern "C" FUN_14135ff20_Dst* BSCore_CreateThreadScrapFunction_22(FUN_14135ff20_Dst* self, FUN_14135ff20_Src* src)
{
    FUN_14135ff20_Src local;
    local.unk00 = src->unk00;
    local.unk04 = src->unk04;
    local.unk08 = src->unk08;
    local.unk10 = src->unk10;
    local.unk18 = src->unk18;
    local.unk20 = src->unk20;
    std_Func_class_Do_alloc_14(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace f4m_1413618c0

// @f4 0x141361900
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,G   bstscrapfunction.h:51
namespace f4m_141361910 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d92028[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_141361910 {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_141361910(const StoryEventArgumentsCallable_141361910& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_141361910 {
    const void* vtable;
    StoryEventArgumentsCallable_141361910 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_141361910(const StoryEventArgumentsCallable_141361910& source) : vtable(DAT_142d92028), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct_141361910(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_141361910& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_141361910 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_141361910));
    function->impl = block ? new (block) StoryEventFunctionImpl_141361910(callable) : 0;
    return function;
}
}   // namespace f4m_141361910

// @f4 0x1413619c0
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,G   bstscrapfunction.h:51
namespace f4m_1413619d0 {
extern "C" void std_Func_class_Do_alloc_15(void* self, void* src, void* out);

struct FUN_14135ff20_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct FUN_14135ff20_Dst {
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
};

extern "C" FUN_14135ff20_Dst* BSCore_CreateThreadScrapFunction_23(FUN_14135ff20_Dst* self, FUN_14135ff20_Src* src)
{
    FUN_14135ff20_Src local;
    local.unk00 = src->unk00;
    local.unk04 = src->unk04;
    local.unk08 = src->unk08;
    local.unk10 = src->unk10;
    local.unk18 = src->unk18;
    local.unk20 = src->unk20;
    std_Func_class_Do_alloc_15(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace f4m_1413619d0

// @f4 0x141361a10
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,G   bstscrapfunction.h:51
namespace f4m_141361a20 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d91e68[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<RefStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_141361a20 {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_141361a20(const StoryEventArgumentsCallable_141361a20& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_141361a20 {
    const void* vtable;
    StoryEventArgumentsCallable_141361a20 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_141361a20(const StoryEventArgumentsCallable_141361a20& source) : vtable(DAT_142d91e68), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct_141361a20(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_141361a20& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_141361a20 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_141361a20));
    function->impl = block ? new (block) StoryEventFunctionImpl_141361a20(callable) : 0;
    return function;
}
}   // namespace f4m_141361a20

// @f4 0x141361ad0
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::UIntStoryEventArgConverter,   bstscrapfunction.h:51
namespace f4m_141361ae0 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<UIntStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d91da8[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<UIntStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable_141361ae0 {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable_141361ae0(const StoryEventArgumentsCallable_141361ae0& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl_141361ae0 {
    const void* vtable;
    StoryEventArgumentsCallable_141361ae0 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl_141361ae0(const StoryEventArgumentsCallable_141361ae0& source) : vtable(DAT_142d91da8), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_UInt_Construct_141361ae0(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable_141361ae0& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable_141361ae0 callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl_141361ae0));
    function->impl = block ? new (block) StoryEventFunctionImpl_141361ae0(callable) : 0;
    return function;
}
}   // namespace f4m_141361ae0

// @f4 0x141361b80
// BSTArray<GameScript::SuspendedScript,BSTArrayHeapAllocator>::ForEach<GameScript::`anonymous namespace'::SaveSuspendedScriptArrayFunctor>   bstarray.h:688
namespace f4m_141361b90 {
class BSStorage;

namespace GameScript {
class SuspendedScript {
public:
    bool Save(BSStorage& arStorage) const;
    unsigned char pad00[0x10];
};
}

struct SaveFunctor_141361b90 {
    int operator()(const GameScript::SuspendedScript& arScript)
    {
        bOK = bOK && arScript.Save(*pStorage);
        return bOK ? 1 : 0;
    }
    bool bOK;
    BSStorage* pStorage;
};

struct ScriptArray_141361b90 {
    GameScript::SuspendedScript* pData;
    uint32_t uiCapacity;
    uint32_t uiPad0c;
    uint32_t uiSize;
};

// src: PC_PDB_2019 0x141361b90
int BSTArray_ForEach(ScriptArray_141361b90* apArray, SaveFunctor_141361b90* apFunctor)
{
    GameScript::SuspendedScript* pIter = !apArray->uiSize ? 0 : apArray->pData;
    GameScript::SuspendedScript* pEnd = !apArray->uiSize ? 0 : apArray->pData + apArray->uiSize;
    int iResult = 1;
    for (; pIter != pEnd; ++pIter) {
        iResult = (*apFunctor)(*pIter);
        if (iResult != 1)
            break;
    }
    return iResult;
}
}   // namespace f4m_141361b90

// @f4 0x141361c20
// GameScript::`anonymous namespace'::LogObjectError<<lambda_669174e3a790a9d49699230fb2e564a4> >   bgsgamescriptutils.cpp:322
namespace f4m_141361c30 {
extern char DAT_142d91a50;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void** lambda;
    void* cachedMessage;
};

struct LambdaCapture {
    void* arg0;
    void* arg1;
};

struct ErrorHandler {
    void* vtable;
};

void GameScript_LogObjectError(void* arg0, void* arg1, ErrorHandler* handler, uint32_t severity, uint32_t extra)
{
    LambdaCapture capture;
    capture.arg0 = arg0;
    capture.arg1 = arg1;

    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d91a50;
    message.lambda = (void**)&capture;
    BSFixedString_ctor(&message.cachedMessage);

    void** vtable = *(void***)handler;
    typedef void (*HandlerFn)(ErrorHandler*, void*, uint32_t, uint32_t);
    HandlerFn fn = (HandlerFn)vtable[0x1e0 / 8];
    fn(handler, &message, severity, extra);

    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141361c30

// @f4 0x141361ca0
// GameScript::`anonymous namespace'::LogObjectError<<lambda_a1c4875e7c5ac1e9e82ff680a4d329ba> >   bgsgamescriptutils.cpp:322
namespace f4m_141361cb0 {
extern char DAT_142d91a08;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void** lambda;
    void* cachedMessage;
};

struct LambdaCapture {
    void* arg0;
    void* arg1;
};

struct ErrorHandler {
    void* vtable;
};

void GameScript_LogObjectError_2(void* arg0, void* arg1, ErrorHandler* handler, uint32_t severity, uint32_t extra)
{
    LambdaCapture capture;
    capture.arg0 = arg0;
    capture.arg1 = arg1;

    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d91a08;
    message.lambda = (void**)&capture;
    BSFixedString_ctor(&message.cachedMessage);

    void** vtable = *(void***)handler;
    typedef void (*HandlerFn)(ErrorHandler*, void*, uint32_t, uint32_t);
    HandlerFn fn = (HandlerFn)vtable[0x1e0 / 8];
    fn(handler, &message, severity, extra);

    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141361cb0

// @f4 0x141361d20
// GameScript::`anonymous namespace'::LogObjectError<<lambda_c5ed8583cd9c561a896fa7473d7a9353> >   bgsgamescriptutils.cpp:322
namespace f4m_141361d30 {
extern char DAT_142d91a20;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void** lambda;
    void* cachedMessage;
};

struct LambdaCapture {
    void* arg0;
    void* arg1;
};

struct ErrorHandler {
    void* vtable;
};

void GameScript_LogObjectError_3(void* arg0, void* arg1, ErrorHandler* handler, uint32_t severity, uint32_t extra)
{
    LambdaCapture capture;
    capture.arg0 = arg0;
    capture.arg1 = arg1;

    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d91a20;
    message.lambda = (void**)&capture;
    BSFixedString_ctor(&message.cachedMessage);

    void** vtable = *(void***)handler;
    typedef void (*HandlerFn)(ErrorHandler*, void*, uint32_t, uint32_t);
    HandlerFn fn = (HandlerFn)vtable[0x1e0 / 8];
    fn(handler, &message, severity, extra);

    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141361d30

// @f4 0x141361da0
// GameScript::`anonymous namespace'::LogObjectError<<lambda_c64b4243e6ee272369864dd28396c1d2> >   bgsgamescriptutils.cpp:322
namespace f4m_141361db0 {
extern char DAT_142d91a38;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void** lambda;
    void* cachedMessage;
};

struct LambdaCapture {
    void* arg0;
    void* arg1;
};

struct ErrorHandler {
    void* vtable;
};

void GameScript_LogObjectError_4(void* arg0, void* arg1, ErrorHandler* handler, uint32_t severity, uint32_t extra)
{
    LambdaCapture capture;
    capture.arg0 = arg0;
    capture.arg1 = arg1;

    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d91a38;
    message.lambda = (void**)&capture;
    BSFixedString_ctor(&message.cachedMessage);

    void** vtable = *(void***)handler;
    typedef void (*HandlerFn)(ErrorHandler*, void*, uint32_t, uint32_t);
    HandlerFn fn = (HandlerFn)vtable[0x1e0 / 8];
    fn(handler, &message, severity, extra);

    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141361db0

// @f4 0x141361fd0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_336031ded9834cecd57097a98ff4cd86> >   bsscriptivirtualmachine.h:537
namespace f4m_141361fe0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d919d0;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d919d0;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141361fe0

// @f4 0x141362050
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_3f05b2284942471abef61df84649a149> >   bsscriptivirtualmachine.h:537
namespace f4m_141362060 {

struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d919b8;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_2(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d919b8;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141362060

// @f4 0x1413621f0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_7695dc88136222716e6de19e7a92eb2b> >   bsscriptivirtualmachine.h:548
namespace f4m_141362280 {
struct ErrorContext;
struct ScriptMachine;

struct FixedString
{
    const char* text;
};

struct CachedErrorMessage
{
    const void* dispatch;
    const ErrorContext* context;
    FixedString cachedText;
};

extern const void* const DAT_142d91a20[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void BSFixedString_ctor(FixedString* text);
void BSFixedString_dtor(FixedString* text);

struct ScriptMachine
{
    typedef void (*ReportError)(ScriptMachine*, CachedErrorMessage*, uint32_t, uint32_t);
    static const size_t reportErrorSlot = 60;
    const ReportError* dispatch;

    void BSScript_IVirtualMachine_PostErrorToLogger_3(const ErrorContext* context, uint32_t severity, uint32_t stackId);
};

void ScriptMachine::BSScript_IVirtualMachine_PostErrorToLogger_3(const ErrorContext* context, uint32_t severity, uint32_t stackId)
{
    CachedErrorMessage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.context = context;
    message.dispatch = DAT_142d91a20;
    BSFixedString_ctor(&message.cachedText);
    dispatch[reportErrorSlot](this, &message, severity, stackId);
    BSFixedString_dtor(&message.cachedText);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141362280

// @f4 0x141362280
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_b3124df4a3043de82c08effc2d80eb75> >   bsscriptivirtualmachine.h:537
namespace f4m_141362200 {

struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d919e8;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_4(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d919e8;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141362200

// @f4 0x141364be0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_336031ded9834cecd57097a98ff4cd86> >::CachedErrorMessageImpl<<lambda_336031ded9834cecd57097a98ff4cd86> >   bsscripterrorlogger.h:159
namespace f4m_141364bf0 {
extern char DAT_142d919d0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d919d0;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141364bf0

// @f4 0x141364c20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3f05b2284942471abef61df84649a149> >::CachedErrorMessageImpl<<lambda_3f05b2284942471abef61df84649a149> >   bsscripterrorlogger.h:159
namespace f4m_141364c30 {
extern char DAT_142d919b8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_2(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d919b8;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141364c30

// @f4 0x141364c60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_47dd0e5f5fa3efb6e5469630a358728e> >::CachedErrorMessageImpl<<lambda_47dd0e5f5fa3efb6e5469630a358728e> >   bsscripterrorlogger.h:159
namespace f4m_141364c70 {
extern char DAT_142d91a08;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_3(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d91a08;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141364c70

// @f4 0x141364ca0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6a687ddff64d23766f697065ce3dd808> >::CachedErrorMessageImpl<<lambda_6a687ddff64d23766f697065ce3dd808> >   bsscripterrorlogger.h:159
namespace f4m_141364cb0 {
extern char DAT_142d91a50;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_4(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d91a50;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141364cb0

// @f4 0x141364ce0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7695dc88136222716e6de19e7a92eb2b> >::CachedErrorMessageImpl<<lambda_7695dc88136222716e6de19e7a92eb2b> >   bsscripterrorlogger.h:159
namespace f4m_141364cf0 {
extern char DAT_142d919e8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_5(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d919e8;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141364cf0

// @f4 0x141364d20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b3124df4a3043de82c08effc2d80eb75> >::CachedErrorMessageImpl<<lambda_b3124df4a3043de82c08effc2d80eb75> >   bsscripterrorlogger.h:159
namespace f4m_141364d30 {
extern char DAT_142d91a20;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_6(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d91a20;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141364d30

// @f4 0x141364d60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f3c87ebe0566c6df070d3885a80e5cdb> >::CachedErrorMessageImpl<<lambda_f3c87ebe0566c6df070d3885a80e5cdb> >   bsscripterrorlogger.h:159
namespace f4m_141364d70 {
extern char DAT_142d91a38;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_7(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d91a38;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141364d70

// @f4 0x141364df0
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::FormStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConverter,GameScript::A0x72564e18::Empty   bgsgamescriptutils.cpp:231
namespace f4m_141364e00 {
struct IndexTable;

IndexTable* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_GetEventMemberIndex(IndexTable* table, uint32_t index, int value);

struct Source
{
    uint32_t unk00;
    uint32_t index;
};

struct Result
{
    int value;
    uint32_t unk04;
    uint64_t unk08;
    Source* source;
    void* context;
    uint32_t valid;
};

Result* GameScript_StoryEventArguments_ctor(Result* out, Source* source, void* context, const int8_t* bytes)
{
    uint32_t index = source->index;
    int key = (bytes[1] << 8) + bytes[0];
    int& slot = out->value;
    slot = BGSStoryEventManager_GetEventMemberIndex(BSTSingletonImplicit_QInstance(), index, key);
    out->source = source;
    out->context = context;
    out->valid = 1;
    return out;
}
}   // namespace f4m_141364e00

// @f4 0x141364ef0
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::KeywordStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgConverter,GameScript::A0x72564e18:   bgsgamescriptutils.cpp:231
namespace f4m_141364f00 {
// src: PC_PDB_2019 0x141364f00
class BGSStoryEvent
{
public:
    unsigned int uiID;
    unsigned int uiIndex;
    uint64_t MemberArray[6];
};

namespace BSScript
{
class IVirtualMachine;
}

// src: PC_PDB_2019 0x1407ed300
class BGSStoryEventManager
{
public:
    unsigned int GetEventMemberIndex(unsigned int eventIndex, unsigned int memberID) const;
};

// src: PC_PDB_2019 0x14038ad70
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

namespace GameScript
{
namespace
{
// src: reasoned from the two-character member ID and event index lookup
inline unsigned int FindStoryEventMemberIndex(unsigned int eventIndex, const char* name)
{
    return BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventMemberIndex(
        eventIndex, name[1] * 256 + name[0]);
}

// src: reasoned from the shared member-index state of the argument converters
class StoryEventArgConverter
{
public:
    StoryEventArgConverter(const BGSStoryEvent& event, const char* name)
        : memberIndex(FindStoryEventMemberIndex(event.uiIndex, name))
    {
    }

private:
    unsigned int memberIndex;
};

// src: PC_PDB_2019 0x141364f00
class KeywordStoryEventArgConverter : public StoryEventArgConverter
{
public:
    KeywordStoryEventArgConverter(const BGSStoryEvent& event, const char* name)
        : StoryEventArgConverter(event, name)
    {
    }
};

class LocationStoryEventArgConverter : public StoryEventArgConverter
{
public:
    LocationStoryEventArgConverter(const BGSStoryEvent& event, const char* name)
        : StoryEventArgConverter(event, name)
    {
    }
};

class RefStoryEventArgConverter : public StoryEventArgConverter
{
public:
    RefStoryEventArgConverter(const BGSStoryEvent& event, const char* name)
        : StoryEventArgConverter(event, name)
    {
    }
};

class UIntStoryEventArgConverter : public StoryEventArgConverter
{
public:
    UIntStoryEventArgConverter(const BGSStoryEvent& event, const char* name)
        : StoryEventArgConverter(event, name)
    {
    }
};

// src: PC_PDB_2019 0x141364f00
template <class Arg1, class Arg2, class Arg3, class Arg4, class Arg5, class Arg6>
class StoryEventArguments
{
public:
    StoryEventArguments(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM,
                        const char* asArg1Name, const char* asArg2Name, const char* asArg3Name,
                        const char* asArg4Name, const char* asArg5Name, const char* asArg6Name);

private:
    // src: reasoned from the six member lookups and the saved event and VM
    Arg1 arg1;
    Arg2 arg2;
    Arg3 arg3;
    Arg4 arg4;
    Arg5 arg5;
    Arg6 arg6;
    const BGSStoryEvent& event;
    BSScript::IVirtualMachine& vm;
    unsigned int argCount;
};

template <>
StoryEventArguments<KeywordStoryEventArgConverter, LocationStoryEventArgConverter,
                    RefStoryEventArgConverter, RefStoryEventArgConverter, UIntStoryEventArgConverter,
                    UIntStoryEventArgConverter>::StoryEventArguments(
    const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, const char* asArg1Name,
    const char* asArg2Name, const char* asArg3Name, const char* asArg4Name, const char* asArg5Name,
    const char* asArg6Name)
    : arg1(aEvent, asArg1Name),
      arg2(aEvent, asArg2Name),
      arg3(aEvent, asArg3Name),
      arg4(aEvent, asArg4Name),
      arg5(aEvent, asArg5Name),
      arg6(aEvent, asArg6Name),
      event(aEvent), vm(arVM), argCount(6)
{
}
}
}
}   // namespace f4m_141364f00

// @f4 0x141365080
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConverter,GameScript::A0x72564e18::E   bgsgamescriptutils.cpp:231
namespace f4m_141365090 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    signed char m0; // +0x0
    signed char m1; // +0x1
};

struct Object2
{
    char pad0[0x4];
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

void* BSTSingletonImplicit_QInstance(void*, Object2*, void*, Object*);
int BGSStoryEventManager_GetEventMemberIndex(void*, int, int);

void* GameScript_StoryEventArguments_ctor_2(Object3* __restrict aEvent, Object2* __restrict arVM, void* asArg1Name, Object* asArg2Name)
{
    auto t1 = asArg2Name->m0;
    int32_t value2 = arVM->m4;
    int value = t1 + (asArg2Name->m1 << 8);
    void* result;
    result = BSTSingletonImplicit_QInstance(aEvent, arVM, asArg1Name, asArg2Name);
    int result2 = BGSStoryEventManager_GetEventMemberIndex(result, value2, value);
    aEvent->m0 = result2;
    (&aEvent->m10)[0] = arVM;
    aEvent->m18 = asArg1Name;
    aEvent->m20 = 1;
    return aEvent;
}
}   // namespace f4m_141365090

// @f4 0x141365160
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgConverter,GameScript::A0x72564e18::Em   bgsgamescriptutils.cpp:231
namespace f4m_141365170 {
struct Context
{
    uint32_t field_00;
    uint32_t field_04;
};

extern void* BSTSingletonImplicit_QInstance();
extern uint32_t BGSStoryEventManager_GetEventMemberIndex(void* source, uint32_t seed, int value);

struct Entry
{
    uint32_t id;

    Entry(Context* context, const char* bytes)
    {
        uint32_t seed = context->field_04;
        int value = (bytes[1] << 8) + bytes[0];
        id = BGSStoryEventManager_GetEventMemberIndex(BSTSingletonImplicit_QInstance(), seed, value);
    }
};

struct Result
{
    Entry first;
    Entry second;
    uint64_t field_08;
    Context* context;
    void* extra;
    uint32_t kind;

    Result(Context* inContext, void* inExtra, const char* low, const char* high);
};

// Builds a result record from two 16-bit little-endian values read from signed bytes.
Result::Result(Context* inContext, void* inExtra, const char* low, const char* high)
    : first(inContext, low),
      second(inContext, high),
      context(inContext),
      extra(inExtra),
      kind(2)
{
}
}   // namespace f4m_141365170

// @f4 0x141365270
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgConverter,GameScript::A0x72564e18::UI   bgsgamescriptutils.cpp:231
namespace f4m_141365280 {
// The object whose id the four channels are resolved against.
struct ChannelSource_141365280
{
    uint32_t unk00;                  // 0x00
    uint32_t id;                     // 0x04
};

struct ChannelTable_141365280;
struct ChannelOwner_141365280;

// Holds four resolved channels, their source and owner.
struct ChannelSet_141365280
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding_141365280
    {
        void Set(ChannelSource_141365280* newSource, ChannelOwner_141365280* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        ChannelSource_141365280* source; // 0x18
        ChannelOwner_141365280* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};

ChannelTable_141365280* BSTSingletonImplicit_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable_141365280* table, uint32_t id, int32_t tag);

// Packs a two-character channel tag.
static inline int32_t PackTag_141365280(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel_141365280(uint32_t id, const char* tag)
{
    return BGSStoryEventManager_GetEventMemberIndex(BSTSingletonImplicit_QInstance(), id, PackTag_141365280(tag));
}

// Resolves the four tagged channels of source.
ChannelSet_141365280* GameScript_StoryEventArguments_ctor_3(ChannelSet_141365280* self, ChannelSource_141365280* source,
                                    ChannelOwner_141365280* owner, const char* tag0, const char* tag1,
                                    const char* tag2, const char* tag3)
{
    self->channels[0] = ResolveChannel_141365280(source->id, tag0);
    self->channels[1] = ResolveChannel_141365280(source->id, tag1);
    self->channels[2] = ResolveChannel_141365280(source->id, tag2);
    self->channels[3] = ResolveChannel_141365280(source->id, tag3);
    self->binding.Set(source, owner, 4);
    return self;
}
}   // namespace f4m_141365280

// @f4 0x1413653d0
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A0x72564e18::Ref   bgsgamescriptutils.cpp:231
namespace f4m_1413653e0 {
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" int BGSStoryEventManager_GetEventMemberIndex(void* self, int a, int b);

struct Cls_1413653e0 {
    int i00;
    int i04;
    int i08;
    uint32_t pad0c;
    void* p10;
    void* p18;
    int i20;
};

extern "C" Cls_1413653e0* GameScript_StoryEventArguments_ctor_4(Cls_1413653e0* self, void* a2, void* a3, uint8_t* a4, uint8_t* a5, uint8_t* a6)
{
    int ebx = (int)(int8_t)a4[1];
    int eax = (int)(int8_t)a4[0];
    int edi = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(a2) + 4);
    ebx = (ebx << 8) + eax;
    void* rax = BSTSingletonImplicit_QInstance();
    self->i00 = BGSStoryEventManager_GetEventMemberIndex(rax, edi, ebx);

    edi = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(a2) + 4);
    ebx = (int)(int8_t)a5[1];
    eax = (int)(int8_t)a5[0];
    ebx = (ebx << 8) + eax;
    rax = BSTSingletonImplicit_QInstance();
    self->i04 = BGSStoryEventManager_GetEventMemberIndex(rax, edi, ebx);

    edi = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(a2) + 4);
    ebx = (int)(int8_t)a6[1];
    eax = (int)(int8_t)a6[0];
    ebx = (ebx << 8) + eax;
    rax = BSTSingletonImplicit_QInstance();
    self->i08 = BGSStoryEventManager_GetEventMemberIndex(rax, edi, ebx);

    (&self->p10)[0] = a2;
    self->p18 = a3;
    self->i20 = 3;
    return self;
}
}   // namespace f4m_1413653e0

// @f4 0x141365500
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A0x72564e18::Emp   bgsgamescriptutils.cpp:231
namespace f4m_141365510 {
// The object the two-character codes are looked up in.  src: reasoned name
struct CodeTable {
    uint32_t BGSStoryEventManager_GetEventMemberIndex(uint32_t group, int code);
};
CodeTable* BSTSingletonImplicit_QInstance();

// src: reasoned name
struct CodeSource {
    uint32_t unknown00;
    uint32_t group;
};

// A pair of resolved two-character codes.  src: reasoned name
struct CodePair {
    uint32_t first;
    uint32_t second;
    char unknown08[8];
    // src: reasoned name
    struct Origin {
        CodeSource* source;
        void* context;
        uint32_t kind;
        void Set(CodeSource* s, void* c) { source = s; context = c; kind = 2; }
    } origin;

    // Looks a two-character code up in the source's group.
    static uint32_t Resolve(CodeSource* source, const char* code)
    {
        uint32_t group = source->group;
        int value = (code[1] << 8) + code[0];
        return BSTSingletonImplicit_QInstance()->BGSStoryEventManager_GetEventMemberIndex(group, value);
    }

    CodePair(CodeSource* source, void* context, const char* firstCode, const char* secondCode);
};

CodePair::CodePair(CodeSource* source, void* context, const char* firstCode, const char* secondCode)
{
    first = Resolve(source, firstCode);
    second = Resolve(source, secondCode);
    origin.Set(source, context);
}
}   // namespace f4m_141365510

// @f4 0x141365610
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A0x72564e18::EmptySto   bgsgamescriptutils.cpp:231
namespace f4m_141365620 {
struct ChannelTable_141365280;

struct BytePair_141365620
{
    int8_t low;                       
    int8_t high;                      
};

struct Source_141365620
{
    uint32_t unk00;                   
    uint32_t code;                    
};

struct Result_141365620
{
    int32_t first;                    
    int32_t second;                   
    uint64_t unk08;                   
    Source_141365620* source;         
    void* extra;                      
    int32_t count;                    
};
ChannelTable_141365280* BSTSingletonImplicit_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable_141365280*, uint32_t, int32_t);

static inline int ReadPair_141365620(const BytePair_141365620* pair)
{
    const int high = pair->high;
    const int low = pair->low;
    return (high << 8) + low;
}

Result_141365620* GameScript_StoryEventArguments_ctor_5(Result_141365620* result, Source_141365620* source, void* extra, const BytePair_141365620* firstPair, const BytePair_141365620* secondPair)
{
    uint32_t code = source->code;
    const int firstValue = ReadPair_141365620(firstPair);
    result->first = BGSStoryEventManager_GetEventMemberIndex(reinterpret_cast<ChannelTable_141365280*>(reinterpret_cast<void*>(BSTSingletonImplicit_QInstance())), code, firstValue);

    code = source->code;
    const int secondValue = (secondPair->high << 8) + secondPair->low;
    (&result->second)[0] = BGSStoryEventManager_GetEventMemberIndex(reinterpret_cast<ChannelTable_141365280*>(reinterpret_cast<void*>(BSTSingletonImplicit_QInstance())), code, secondValue);

    result->source = source;
    result->extra = extra;
    result->count = 2;
    return result;
}
}   // namespace f4m_141365620

// @f4 0x141365740
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A0x72564e18::FormStor   bgsgamescriptutils.cpp:231
namespace f4m_141365750 {
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" uint32_t BGSStoryEventManager_GetEventMemberIndex(void* self, uint32_t a, uint32_t b);

struct Src_141365750 {
    uint8_t unk00[4];
    uint32_t unk04;
};

struct Dst_141365750 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14[4];
    Src_141365750* unk18;
    void* unk20;
    uint32_t unk28;
};

extern "C" Dst_141365750* GameScript_StoryEventArguments_ctor_6(Dst_141365750* self, Src_141365750* src, void* a3, int8_t* a4, int8_t* a5, int8_t* a6, int8_t* a7, int8_t* a8)
{
    uint32_t v = src->unk04;

    int b0 = a4[1];
    int b1 = a4[0];
    uint32_t key0 = (uint32_t)((b0 << 8) + b1);
    void* h0 = BSTSingletonImplicit_QInstance();
    self->unk00 = BGSStoryEventManager_GetEventMemberIndex(h0, v, key0);

    uint32_t v1 = src->unk04;
    int c0 = a5[1];
    int c1 = a5[0];
    uint32_t key1 = (uint32_t)((c0 << 8) + c1);
    void* h1 = BSTSingletonImplicit_QInstance();
    self->unk04 = BGSStoryEventManager_GetEventMemberIndex(h1, v1, key1);

    uint32_t v2 = src->unk04;
    int d0 = a6[1];
    int d1 = a6[0];
    uint32_t key2 = (uint32_t)((d0 << 8) + d1);
    void* h2 = BSTSingletonImplicit_QInstance();
    self->unk08 = BGSStoryEventManager_GetEventMemberIndex(h2, v2, key2);

    uint32_t v3 = src->unk04;
    int e0 = a7[1];
    int e1 = a7[0];
    uint32_t key3 = (uint32_t)((e0 << 8) + e1);
    void* h3 = BSTSingletonImplicit_QInstance();
    self->unk0c = BGSStoryEventManager_GetEventMemberIndex(h3, v3, key3);

    uint32_t v4 = src->unk04;
    int f0 = a8[1];
    int f1 = a8[0];
    uint32_t key4 = (uint32_t)((f0 << 8) + f1);
    void* h4 = BSTSingletonImplicit_QInstance();
    (&self->unk10)[0] = BGSStoryEventManager_GetEventMemberIndex(h4, v4, key4);

    self->unk18 = src;
    self->unk20 = a3;
    self->unk28 = 5;
    return self;
}
}   // namespace f4m_141365750

// @f4 0x1413658c0
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A0x72564e18::FormStor   bgsgamescriptutils.cpp:231
namespace f4m_1413658d0 {
struct ChannelTable_141365280;

// The object whose id the four channels are resolved against.
struct ChannelSource_1413658d0
{
    uint32_t unk00;                  // 0x00
    uint32_t id;                     // 0x04
};

struct ChannelTable_1413658d0;
struct ChannelOwner_1413658d0;

// Holds four resolved channels, their source and owner.
struct ChannelSet_1413658d0
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding_1413658d0
    {
        void Set(ChannelSource_1413658d0* newSource, ChannelOwner_1413658d0* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        ChannelSource_1413658d0* source; // 0x18
        ChannelOwner_1413658d0* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable_141365280* BSTSingletonImplicit_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable_141365280*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag_1413658d0(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel_1413658d0(uint32_t id, const char* tag)
{
    return BGSStoryEventManager_GetEventMemberIndex((ChannelTable_141365280*)(BSTSingletonImplicit_QInstance()), id, PackTag_1413658d0(tag));
}

// Resolves the four tagged channels of source.
ChannelSet_1413658d0* GameScript_StoryEventArguments_ctor_7(ChannelSet_1413658d0* self, ChannelSource_1413658d0* source,
                                    ChannelOwner_1413658d0* owner, const char* tag0, const char* tag1,
                                    const char* tag2, const char* tag3)
{
    self->channels[0] = ResolveChannel_1413658d0(source->id, tag0);
    self->channels[1] = ResolveChannel_1413658d0(source->id, tag1);
    self->channels[2] = ResolveChannel_1413658d0(source->id, tag2);
    self->channels[3] = ResolveChannel_1413658d0(source->id, tag3);
    self->binding.Set(source, owner, 4);
    return self;
}
}   // namespace f4m_1413658d0

// @f4 0x141365a20
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A0x72564e18::Location   bgsgamescriptutils.cpp:231
namespace f4m_141365a30 {
struct ChannelTable_141365280;

// The object whose id the four channels are resolved against.
struct ChannelSource_141365a30
{
    uint32_t unk00;                  // 0x00
    uint32_t id;                     // 0x04
};

struct ChannelTable_141365a30;
struct ChannelOwner_141365a30;

// Holds four resolved channels, their source and owner.
struct ChannelSet_141365a30
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding_141365a30
    {
        void Set(ChannelSource_141365a30* newSource, ChannelOwner_141365a30* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        ChannelSource_141365a30* source; // 0x18
        ChannelOwner_141365a30* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable_141365280* BSTSingletonImplicit_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable_141365280*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag_141365a30(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel_141365a30(uint32_t id, const char* tag)
{
    return BGSStoryEventManager_GetEventMemberIndex((ChannelTable_141365280*)(BSTSingletonImplicit_QInstance()), id, PackTag_141365a30(tag));
}

// Resolves the four tagged channels of source.
ChannelSet_141365a30* GameScript_StoryEventArguments_ctor_8(ChannelSet_141365a30* self, ChannelSource_141365a30* source,
                                    ChannelOwner_141365a30* owner, const char* tag0, const char* tag1,
                                    const char* tag2, const char* tag3)
{
    self->channels[0] = ResolveChannel_141365a30(source->id, tag0);
    self->channels[1] = ResolveChannel_141365a30(source->id, tag1);
    self->channels[2] = ResolveChannel_141365a30(source->id, tag2);
    self->channels[3] = ResolveChannel_141365a30(source->id, tag3);
    self->binding.Set(source, owner, 4);
    return self;
}
}   // namespace f4m_141365a30

// @f4 0x141365b80
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A0x72564e18::Location   bgsgamescriptutils.cpp:231
namespace f4m_141365b90 {
class BGSStoryEvent {
public:
	unsigned int uiID;
	unsigned int uiIndex;
	unsigned __int64 MemberArray[6];
};

class BGSStoryEventManager {
public:
	unsigned int GetEventMemberIndex(unsigned int auiEventIndex, unsigned int auiMemberName) const;
};

template <class T>
class BSTSingletonImplicit {
public:
	static T& QInstance();
};

namespace BSScript {
	class IVirtualMachine;
}

// Converts one story event member (named by a two-character code) to a script argument.
struct StoryEventArgConverter_141365b90 {
	StoryEventArgConverter_141365b90(const BGSStoryEvent& aEvent, const char* asName)
	{
		unsigned int uiEventIndex = aEvent.uiIndex;
		unsigned int uiName = (asName[1] << 8) + asName[0];
		uiMemberIndex = BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventMemberIndex(uiEventIndex, uiName);
	}
	unsigned int uiMemberIndex;
};

// GameScript::`anonymous namespace'::StoryEventArguments<Ref, Ref, Location, Empty, Empty, Empty>
class StoryEventArguments_FUN_141365b90 {
public:
	StoryEventArguments_FUN_141365b90(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, const char* asArg1Name, const char* asArg2Name, const char* asArg3Name, const char* asArg4Name, const char* asArg5Name, const char* asArg6Name);

	StoryEventArgConverter_141365b90 Arg1;
	StoryEventArgConverter_141365b90 Arg2;
	StoryEventArgConverter_141365b90 Arg3;
	const BGSStoryEvent* pEvent;
	BSScript::IVirtualMachine* pVM;
	unsigned int uiArgCount;
};

// src: PC_PDB_2019 0x141365b90
StoryEventArguments_FUN_141365b90::StoryEventArguments_FUN_141365b90(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, const char* asArg1Name, const char* asArg2Name, const char* asArg3Name, const char* asArg4Name, const char* asArg5Name, const char* asArg6Name)
	: Arg1(aEvent, asArg1Name), Arg2(aEvent, asArg2Name), Arg3(aEvent, asArg3Name), pEvent(&aEvent), pVM(&arVM), uiArgCount(3)
{
}
}   // namespace f4m_141365b90

// @f4 0x141365cb0
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A0x72564e18::Location   bgsgamescriptutils.cpp:231
namespace f4m_141365cc0 {
struct ChannelTable_141365280;

// The object whose id the four channels are resolved against.
struct ChannelSource_141365cc0
{
    uint32_t unk00;                  // 0x00
    uint32_t id;                     // 0x04
};

struct ChannelTable_141365cc0;
struct ChannelOwner_141365cc0;

// Holds four resolved channels, their source and owner.
struct ChannelSet_141365cc0
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding_141365cc0
    {
        void Set(ChannelSource_141365cc0* newSource, ChannelOwner_141365cc0* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        ChannelSource_141365cc0* source; // 0x18
        ChannelOwner_141365cc0* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable_141365280* BSTSingletonImplicit_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable_141365280*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag_141365cc0(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel_141365cc0(uint32_t id, const char* tag)
{
    return BGSStoryEventManager_GetEventMemberIndex((ChannelTable_141365280*)(BSTSingletonImplicit_QInstance()), id, PackTag_141365cc0(tag));
}

// Resolves the four tagged channels of source.
ChannelSet_141365cc0* GameScript_StoryEventArguments_ctor_9(ChannelSet_141365cc0* self, ChannelSource_141365cc0* source,
                                    ChannelOwner_141365cc0* owner, const char* tag0, const char* tag1,
                                    const char* tag2, const char* tag3)
{
    self->channels[0] = ResolveChannel_141365cc0(source->id, tag0);
    self->channels[1] = ResolveChannel_141365cc0(source->id, tag1);
    self->channels[2] = ResolveChannel_141365cc0(source->id, tag2);
    self->channels[3] = ResolveChannel_141365cc0(source->id, tag3);
    self->binding.Set(source, owner, 4);
    return self;
}
}   // namespace f4m_141365cc0

// @f4 0x141365e30
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A0x72564e18::Location   bgsgamescriptutils.cpp:231
namespace f4m_141365e40 {
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" uint32_t BGSStoryEventManager_GetEventMemberIndex(void* self, uint32_t a, uint32_t b);

struct Src_141365750 {
    uint8_t unk00[4];
    uint32_t unk04;
};

struct Dst_141365750 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14[4];
    Src_141365750* unk18;
    void* unk20;
    uint32_t unk28;
};

extern "C" Dst_141365750* GameScript_StoryEventArguments_ctor_10(Dst_141365750* self, Src_141365750* src, void* a3, int8_t* a4, int8_t* a5, int8_t* a6, int8_t* a7, int8_t* a8)
{
    uint32_t v = src->unk04;

    int b0 = a4[1];
    int b1 = a4[0];
    uint32_t key0 = (uint32_t)((b0 << 8) + b1);
    void* h0 = BSTSingletonImplicit_QInstance();
    self->unk00 = BGSStoryEventManager_GetEventMemberIndex(h0, v, key0);

    uint32_t v1 = src->unk04;
    int c0 = a5[1];
    int c1 = a5[0];
    uint32_t key1 = (uint32_t)((c0 << 8) + c1);
    void* h1 = BSTSingletonImplicit_QInstance();
    self->unk04 = BGSStoryEventManager_GetEventMemberIndex(h1, v1, key1);

    uint32_t v2 = src->unk04;
    int d0 = a6[1];
    int d1 = a6[0];
    uint32_t key2 = (uint32_t)((d0 << 8) + d1);
    void* h2 = BSTSingletonImplicit_QInstance();
    self->unk08 = BGSStoryEventManager_GetEventMemberIndex(h2, v2, key2);

    uint32_t v3 = src->unk04;
    int e0 = a7[1];
    int e1 = a7[0];
    uint32_t key3 = (uint32_t)((e0 << 8) + e1);
    void* h3 = BSTSingletonImplicit_QInstance();
    self->unk0c = BGSStoryEventManager_GetEventMemberIndex(h3, v3, key3);

    uint32_t v4 = src->unk04;
    int f0 = a8[1];
    int f1 = a8[0];
    uint32_t key4 = (uint32_t)((f0 << 8) + f1);
    void* h4 = BSTSingletonImplicit_QInstance();
    (&self->unk10)[0] = BGSStoryEventManager_GetEventMemberIndex(h4, v4, key4);

    self->unk18 = src;
    self->unk20 = a3;
    self->unk28 = 5;
    return self;
}
}   // namespace f4m_141365e40

// @f4 0x141365fd0
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A0x72564e18::Location   bgsgamescriptutils.cpp:231
namespace f4m_141365fe0 {
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" uint32_t BGSStoryEventManager_GetEventMemberIndex(void* self, uint32_t a, uint32_t b);

struct Src_141365750 {
    uint8_t unk00[4];
    uint32_t unk04;
};

struct Dst_141365750 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14[4];
    Src_141365750* unk18;
    void* unk20;
    uint32_t unk28;
};

extern "C" Dst_141365750* GameScript_StoryEventArguments_ctor_11(Dst_141365750* self, Src_141365750* src, void* a3, int8_t* a4, int8_t* a5, int8_t* a6, int8_t* a7, int8_t* a8)
{
    uint32_t v = src->unk04;

    int b0 = a4[1];
    int b1 = a4[0];
    uint32_t key0 = (uint32_t)((b0 << 8) + b1);
    void* h0 = BSTSingletonImplicit_QInstance();
    self->unk00 = BGSStoryEventManager_GetEventMemberIndex(h0, v, key0);

    uint32_t v1 = src->unk04;
    int c0 = a5[1];
    int c1 = a5[0];
    uint32_t key1 = (uint32_t)((c0 << 8) + c1);
    void* h1 = BSTSingletonImplicit_QInstance();
    self->unk04 = BGSStoryEventManager_GetEventMemberIndex(h1, v1, key1);

    uint32_t v2 = src->unk04;
    int d0 = a6[1];
    int d1 = a6[0];
    uint32_t key2 = (uint32_t)((d0 << 8) + d1);
    void* h2 = BSTSingletonImplicit_QInstance();
    self->unk08 = BGSStoryEventManager_GetEventMemberIndex(h2, v2, key2);

    uint32_t v3 = src->unk04;
    int e0 = a7[1];
    int e1 = a7[0];
    uint32_t key3 = (uint32_t)((e0 << 8) + e1);
    void* h3 = BSTSingletonImplicit_QInstance();
    self->unk0c = BGSStoryEventManager_GetEventMemberIndex(h3, v3, key3);

    uint32_t v4 = src->unk04;
    int f0 = a8[1];
    int f1 = a8[0];
    uint32_t key4 = (uint32_t)((f0 << 8) + f1);
    void* h4 = BSTSingletonImplicit_QInstance();
    (&self->unk10)[0] = BGSStoryEventManager_GetEventMemberIndex(h4, v4, key4);

    self->unk18 = src;
    self->unk20 = a3;
    self->unk28 = 5;
    return self;
}
}   // namespace f4m_141365fe0

// @f4 0x141366150
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A0x72564e18::Location   bgsgamescriptutils.cpp:231
namespace f4m_141366160 {
struct ChannelTable_141365280;

// The object whose id the four channels are resolved against.
struct ChannelSource_141366160
{
    uint32_t unk00;                  // 0x00
    uint32_t id;                     // 0x04
};

struct ChannelTable_141366160;
struct ChannelOwner_141366160;

// Holds four resolved channels, their source and owner.
struct ChannelSet_141366160
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding_141366160
    {
        void Set(ChannelSource_141366160* newSource, ChannelOwner_141366160* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        ChannelSource_141366160* source; // 0x18
        ChannelOwner_141366160* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable_141365280* BSTSingletonImplicit_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable_141365280*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag_141366160(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel_141366160(uint32_t id, const char* tag)
{
    return BGSStoryEventManager_GetEventMemberIndex((ChannelTable_141365280*)(BSTSingletonImplicit_QInstance()), id, PackTag_141366160(tag));
}

// Resolves the four tagged channels of source.
ChannelSet_141366160* GameScript_StoryEventArguments_ctor_12(ChannelSet_141366160* self, ChannelSource_141366160* source,
                                    ChannelOwner_141366160* owner, const char* tag0, const char* tag1,
                                    const char* tag2, const char* tag3)
{
    self->channels[0] = ResolveChannel_141366160(source->id, tag0);
    self->channels[1] = ResolveChannel_141366160(source->id, tag1);
    self->channels[2] = ResolveChannel_141366160(source->id, tag2);
    self->channels[3] = ResolveChannel_141366160(source->id, tag3);
    self->binding.Set(source, owner, 4);
    return self;
}
}   // namespace f4m_141366160

// @f4 0x1413662b0
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A0x72564e18::UIntStor   bgsgamescriptutils.cpp:231
namespace f4m_1413662c0 {
struct ChannelTable_141365280;

// The object whose id the four channels are resolved against.
struct ChannelSource_1413662c0
{
    uint32_t unk00;                  // 0x00
    uint32_t id;                     // 0x04
};

struct ChannelTable_1413662c0;
struct ChannelOwner_1413662c0;

// Holds four resolved channels, their source and owner.
struct ChannelSet_1413662c0
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding_1413662c0
    {
        void Set(ChannelSource_1413662c0* newSource, ChannelOwner_1413662c0* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        ChannelSource_1413662c0* source; // 0x18
        ChannelOwner_1413662c0* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable_141365280* BSTSingletonImplicit_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable_141365280*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag_1413662c0(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel_1413662c0(uint32_t id, const char* tag)
{
    return BGSStoryEventManager_GetEventMemberIndex((ChannelTable_141365280*)(BSTSingletonImplicit_QInstance()), id, PackTag_1413662c0(tag));
}

// Resolves the four tagged channels of source.
ChannelSet_1413662c0* GameScript_StoryEventArguments_ctor_13(ChannelSet_1413662c0* self, ChannelSource_1413662c0* source,
                                    ChannelOwner_1413662c0* owner, const char* tag0, const char* tag1,
                                    const char* tag2, const char* tag3)
{
    self->channels[0] = ResolveChannel_1413662c0(source->id, tag0);
    self->channels[1] = ResolveChannel_1413662c0(source->id, tag1);
    self->channels[2] = ResolveChannel_1413662c0(source->id, tag2);
    self->channels[3] = ResolveChannel_1413662c0(source->id, tag3);
    self->binding.Set(source, owner, 4);
    return self;
}
}   // namespace f4m_1413662c0

// @f4 0x141366410
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::BoolStoryEventArgConverter,GameScript::A0x72564e18::EmptySt   bgsgamescriptutils.cpp:231
namespace f4m_141366420 {
// The object the two-character codes are looked up in.  src: reasoned name
struct CodeTable {
    uint32_t BGSStoryEventManager_GetEventMemberIndex(uint32_t group, int code);
};
CodeTable* BSTSingletonImplicit_QInstance();

// src: reasoned name
struct CodeSource {
    uint32_t unknown00;
    uint32_t group;
};

// A pair of resolved two-character codes.  src: reasoned name
struct CodePair141366420 {
    uint32_t first;
    uint32_t second;
    char unknown08[8];
    // src: reasoned name
    struct Origin {
        CodeSource* source;
        void* context;
        uint32_t kind;
        void Set(CodeSource* s, void* c) { source = s; context = c; kind = 2; }
    } origin;

    // Looks a two-character code up in the source's group.
    static uint32_t Resolve(CodeSource* source, const char* code)
    {
        uint32_t group = source->group;
        int value = (code[1] << 8) + code[0];
        return BSTSingletonImplicit_QInstance()->BGSStoryEventManager_GetEventMemberIndex(group, value);
    }

    CodePair141366420(CodeSource* source, void* context, const char* firstCode, const char* secondCode);
};

CodePair141366420::CodePair141366420(CodeSource* source, void* context, const char* firstCode, const char* secondCode)
{
    first = Resolve(source, firstCode);
    second = Resolve(source, secondCode);
    origin.Set(source, context);
}
}   // namespace f4m_141366420

// @f4 0x141366500
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConverter,GameScript::A0x72564e18::EmptyS   bgsgamescriptutils.cpp:231
namespace f4m_141366510 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    signed char m0; // +0x0
    signed char m1; // +0x1
};

struct Object2
{
    char pad0[0x4];
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

void* BSTSingletonImplicit_QInstance(void*, Object2*, void*, Object*);
int BGSStoryEventManager_GetEventMemberIndex(void*, int, int);

void* GameScript_StoryEventArguments_ctor_14(Object3* __restrict aEvent, Object2* __restrict arVM, void* asArg1Name, Object* asArg2Name)
{
    auto t1 = asArg2Name->m0;
    int32_t value2 = arVM->m4;
    int value = t1 + (asArg2Name->m1 << 8);
    void* result;
    result = BSTSingletonImplicit_QInstance(aEvent, arVM, asArg1Name, asArg2Name);
    int result2 = BGSStoryEventManager_GetEventMemberIndex(result, value2, value);
    aEvent->m0 = result2;
    (&aEvent->m10)[0] = arVM;
    aEvent->m18 = asArg1Name;
    aEvent->m20 = 1;
    return aEvent;
}
}   // namespace f4m_141366510

// @f4 0x1413665e0
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgConverter,GameScript::A0x72564e18::EmptySt   bgsgamescriptutils.cpp:231
namespace f4m_1413665f0 {
// The object the two-character codes are looked up in.  src: reasoned name
struct CodeTable {
    uint32_t BGSStoryEventManager_GetEventMemberIndex(uint32_t group, int code);
};
CodeTable* BSTSingletonImplicit_QInstance();

// src: reasoned name
struct CodeSource {
    uint32_t unknown00;
    uint32_t group;
};

// A pair of resolved two-character codes.  src: reasoned name
struct CodePair1413665f0 {
    uint32_t first;
    uint32_t second;
    char unknown08[8];
    // src: reasoned name
    struct Origin {
        CodeSource* source;
        void* context;
        uint32_t kind;
        void Set(CodeSource* s, void* c) { source = s; context = c; kind = 2; }
    } origin;

    // Looks a two-character code up in the source's group.
    static uint32_t Resolve(CodeSource* source, const char* code)
    {
        uint32_t group = source->group;
        int value = (code[1] << 8) + code[0];
        return BSTSingletonImplicit_QInstance()->BGSStoryEventManager_GetEventMemberIndex(group, value);
    }

    CodePair1413665f0(CodeSource* source, void* context, const char* firstCode, const char* secondCode);
};

CodePair1413665f0::CodePair1413665f0(CodeSource* source, void* context, const char* firstCode, const char* secondCode)
{
    first = Resolve(source, firstCode);
    second = Resolve(source, secondCode);
    origin.Set(source, context);
}
}   // namespace f4m_1413665f0

// @f4 0x1413666f0
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgConverter,GameScript::A0x72564e18::Locatio   bgsgamescriptutils.cpp:231
namespace f4m_141366700 {
struct ChannelTable_141365280;

// The object whose id the four channels are resolved against.
struct ChannelSource_141366700
{
    uint32_t unk00;                  // 0x00
    uint32_t id;                     // 0x04
};

struct ChannelTable_141366700;
struct ChannelOwner_141366700;

// Holds four resolved channels, their source and owner.
struct ChannelSet_141366700
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding_141366700
    {
        void Set(ChannelSource_141366700* newSource, ChannelOwner_141366700* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        ChannelSource_141366700* source; // 0x18
        ChannelOwner_141366700* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable_141365280* BSTSingletonImplicit_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable_141365280*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag_141366700(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel_141366700(uint32_t id, const char* tag)
{
    return BGSStoryEventManager_GetEventMemberIndex((ChannelTable_141365280*)(BSTSingletonImplicit_QInstance()), id, PackTag_141366700(tag));
}

// Resolves the four tagged channels of source.
ChannelSet_141366700* GameScript_StoryEventArguments_ctor_15(ChannelSet_141366700* self, ChannelSource_141366700* source,
                                    ChannelOwner_141366700* owner, const char* tag0, const char* tag1,
                                    const char* tag2, const char* tag3)
{
    self->channels[0] = ResolveChannel_141366700(source->id, tag0);
    self->channels[1] = ResolveChannel_141366700(source->id, tag1);
    self->channels[2] = ResolveChannel_141366700(source->id, tag2);
    self->channels[3] = ResolveChannel_141366700(source->id, tag3);
    self->binding.Set(source, owner, 4);
    return self;
}
}   // namespace f4m_141366700

// @f4 0x141366850
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgConverter,GameScript::A0x72564e18::Loc   bgsgamescriptutils.cpp:231
namespace f4m_141366860 {
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" int BGSStoryEventManager_GetEventMemberIndex(void* self, int a, int b);

struct Cls_1413653e0 {
    int i00;
    int i04;
    int i08;
    uint32_t pad0c;
    void* p10;
    void* p18;
    int i20;
};

extern "C" Cls_1413653e0* GameScript_StoryEventArguments_ctor_16(Cls_1413653e0* self, void* a2, void* a3, uint8_t* a4, uint8_t* a5, uint8_t* a6)
{
    int ebx = (int)(int8_t)a4[1];
    int eax = (int)(int8_t)a4[0];
    int edi = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(a2) + 4);
    ebx = (ebx << 8) + eax;
    void* rax = BSTSingletonImplicit_QInstance();
    self->i00 = BGSStoryEventManager_GetEventMemberIndex(rax, edi, ebx);

    edi = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(a2) + 4);
    ebx = (int)(int8_t)a5[1];
    eax = (int)(int8_t)a5[0];
    ebx = (ebx << 8) + eax;
    rax = BSTSingletonImplicit_QInstance();
    self->i04 = BGSStoryEventManager_GetEventMemberIndex(rax, edi, ebx);

    edi = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(a2) + 4);
    ebx = (int)(int8_t)a6[1];
    eax = (int)(int8_t)a6[0];
    ebx = (ebx << 8) + eax;
    rax = BSTSingletonImplicit_QInstance();
    self->i08 = BGSStoryEventManager_GetEventMemberIndex(rax, edi, ebx);

    (&self->p10)[0] = a2;
    self->p18 = a3;
    self->i20 = 3;
    return self;
}
}   // namespace f4m_141366860

// @f4 0x141366980
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgConverter,GameScript::A0x72564e18::Emp   bgsgamescriptutils.cpp:231
namespace f4m_141366990 {
// The object the two-character codes are looked up in.  src: reasoned name
struct CodeTable {
    uint32_t BGSStoryEventManager_GetEventMemberIndex(uint32_t group, int code);
};
CodeTable* BSTSingletonImplicit_QInstance();

// src: reasoned name
struct CodeSource {
    uint32_t unknown00;
    uint32_t group;
};

// A pair of resolved two-character codes.  src: reasoned name
struct CodePair141366990 {
    uint32_t first;
    uint32_t second;
    char unknown08[8];
    // src: reasoned name
    struct Origin {
        CodeSource* source;
        void* context;
        uint32_t kind;
        void Set(CodeSource* s, void* c) { source = s; context = c; kind = 2; }
    } origin;

    // Looks a two-character code up in the source's group.
    static uint32_t Resolve(CodeSource* source, const char* code)
    {
        uint32_t group = source->group;
        int value = (code[1] << 8) + code[0];
        return BSTSingletonImplicit_QInstance()->BGSStoryEventManager_GetEventMemberIndex(group, value);
    }

    CodePair141366990(CodeSource* source, void* context, const char* firstCode, const char* secondCode);
};

CodePair141366990::CodePair141366990(CodeSource* source, void* context, const char* firstCode, const char* secondCode)
{
    first = Resolve(source, firstCode);
    second = Resolve(source, secondCode);
    origin.Set(source, context);
}
}   // namespace f4m_141366990

// @f4 0x141366a90
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgConverter,GameScript::A0x72564e18::For   bgsgamescriptutils.cpp:231
namespace f4m_141366aa0 {
struct Source_141366aa0 {
    uint32_t unk00;
    uint32_t unk04;
};

struct Result_141366aa0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    Source_141366aa0* source;
    void* unk18;
    uint32_t unk20;
};

void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_GetEventMemberIndex(void* context, uint32_t index, int value);

static inline int Lookup_141366aa0(const uint8_t* pair, uint32_t index)
{
    int value = (int8_t)pair[1];
    value <<= 8;
    value += (int8_t)pair[0];
    return BGSStoryEventManager_GetEventMemberIndex(BSTSingletonImplicit_QInstance(), index, value);
}

// src: PC_PDB_2019 0x141366aa0
Result_141366aa0* GameScript_StoryEventArguments_ctor_17(Result_141366aa0* result, Source_141366aa0* source, void* arg, const uint8_t* pair0, const uint8_t* pair1, const uint8_t* pair2)
{
    result->unk00 = Lookup_141366aa0(pair0, source->unk04);
    result->unk04 = Lookup_141366aa0(pair1, source->unk04);
    (&result->unk08)[0] = Lookup_141366aa0(pair2, source->unk04);
    result->source = source;
    result->unk18 = arg;
    result->unk20 = 3;
    return result;
}
}   // namespace f4m_141366aa0

// @f4 0x141366bc0
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::UIntStoryEventArgConverter,GameScript::A0x72564e18::EmptySt   bgsgamescriptutils.cpp:231
namespace f4m_141366bd0 {
// The object the two-character codes are looked up in.  src: reasoned name
struct CodeTable {
    uint32_t BGSStoryEventManager_GetEventMemberIndex(uint32_t group, int code);
};
CodeTable* BSTSingletonImplicit_QInstance();

// src: reasoned name
struct CodeSource {
    uint32_t unknown00;
    uint32_t group;
};

// A pair of resolved two-character codes.  src: reasoned name
struct CodePair141366bd0 {
    uint32_t first;
    uint32_t second;
    char unknown08[8];
    // src: reasoned name
    struct Origin {
        CodeSource* source;
        void* context;
        uint32_t kind;
        void Set(CodeSource* s, void* c) { source = s; context = c; kind = 2; }
    } origin;

    // Looks a two-character code up in the source's group.
    static uint32_t Resolve(CodeSource* source, const char* code)
    {
        uint32_t group = source->group;
        int value = (code[1] << 8) + code[0];
        return BSTSingletonImplicit_QInstance()->BGSStoryEventManager_GetEventMemberIndex(group, value);
    }

    CodePair141366bd0(CodeSource* source, void* context, const char* firstCode, const char* secondCode);
};

CodePair141366bd0::CodePair141366bd0(CodeSource* source, void* context, const char* firstCode, const char* secondCode)
{
    first = Resolve(source, firstCode);
    second = Resolve(source, secondCode);
    origin.Set(source, context);
}
}   // namespace f4m_141366bd0

// @f4 0x141366cb0
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::UIntStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConverter,GameScript::A0x72564e18::Empty   bgsgamescriptutils.cpp:231
namespace f4m_141366cc0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    signed char m0; // +0x0
    signed char m1; // +0x1
};

struct Object2
{
    char pad0[0x4];
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

void* BSTSingletonImplicit_QInstance(void*, Object2*, void*, Object*);
int BGSStoryEventManager_GetEventMemberIndex(void*, int, int);

void* GameScript_StoryEventArguments_ctor_18(Object3* __restrict aEvent, Object2* __restrict arVM, void* asArg1Name, Object* asArg2Name)
{
    auto t1 = asArg2Name->m0;
    int32_t value2 = arVM->m4;
    int value = t1 + (asArg2Name->m1 << 8);
    void* result;
    result = BSTSingletonImplicit_QInstance(aEvent, arVM, asArg1Name, asArg2Name);
    int result2 = BGSStoryEventManager_GetEventMemberIndex(result, value2, value);
    aEvent->m0 = result2;
    (&aEvent->m10)[0] = arVM;
    aEvent->m18 = asArg1Name;
    aEvent->m20 = 1;
    return aEvent;
}
}   // namespace f4m_141366cc0

// @f4 0x141367700
// GameScript::`anonymous namespace'::BoolStoryEventArgConverter::BoolStoryEventArgConverter   bgsgamescriptutils.cpp:193
namespace f4m_141367710 {
struct Result
{
    uint32_t unknown000;
};

struct Source
{
    int8_t unknown000;
    int8_t unknown001;
};

void* BSTSingletonImplicit_QInstance(Result* result, uint32_t value, const Source* source);
uint32_t BGSStoryEventManager_GetEventMemberIndex(void* object, uint32_t value, int32_t combined);

Result* GameScript_BoolStoryEventArgConverter_ctor(Result* result, uint32_t value, const Source* source)
{
    int32_t combined = (source->unknown001 << 8) + source->unknown000;
    void* object = BSTSingletonImplicit_QInstance(result, value, source);
    result->unknown000 = BGSStoryEventManager_GetEventMemberIndex(object, value, combined);
    return result;
}
}   // namespace f4m_141367710

// @f4 0x141367780
// GameScript::`anonymous namespace'::FormStoryEventArgConverter::FormStoryEventArgConverter   bgsgamescriptutils.cpp:129
namespace f4m_141367790 {
struct Result
{
    uint32_t unknown000;
};

struct Source
{
    int8_t unknown000;
    int8_t unknown001;
};

void* BSTSingletonImplicit_QInstance(Result* result, uint32_t value, const Source* source);
uint32_t BGSStoryEventManager_GetEventMemberIndex(void* object, uint32_t value, int32_t combined);

Result* GameScript_FormStoryEventArgConverter_ctor(Result* result, uint32_t value, const Source* source)
{
    int32_t combined = (source->unknown001 << 8) + source->unknown000;
    void* object = BSTSingletonImplicit_QInstance(result, value, source);
    result->unknown000 = BGSStoryEventManager_GetEventMemberIndex(object, value, combined);
    return result;
}
}   // namespace f4m_141367790

// @f4 0x1413677e0
// GameScript::`anonymous namespace'::KeywordStoryEventArgConverter::KeywordStoryEventArgConverter   bgsgamescriptutils.cpp:161
namespace f4m_1413677f0 {
struct Result
{
    uint32_t unknown000;
};

struct Source
{
    int8_t unknown000;
    int8_t unknown001;
};

void* BSTSingletonImplicit_QInstance(Result* result, uint32_t value, const Source* source);
uint32_t BGSStoryEventManager_GetEventMemberIndex(void* object, uint32_t value, int32_t combined);

Result* GameScript_KeywordStoryEventArgConverter_ctor(Result* result, uint32_t value, const Source* source)
{
    int32_t combined = (source->unknown001 << 8) + source->unknown000;
    void* object = BSTSingletonImplicit_QInstance(result, value, source);
    result->unknown000 = BGSStoryEventManager_GetEventMemberIndex(object, value, combined);
    return result;
}
}   // namespace f4m_1413677f0

// @f4 0x141367840
// GameScript::`anonymous namespace'::LocationStoryEventArgConverter::LocationStoryEventArgConverter   bgsgamescriptutils.cpp:145
namespace f4m_141367850 {
struct LookupTable;

LookupTable* BSTSingletonImplicit_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(LookupTable* table, uint32_t category, int32_t key);

struct LookupResult
{
    int32_t index;
};

LookupResult* GameScript_LocationStoryEventArgConverter_ctor(LookupResult* result, uint32_t category, const int8_t* encodedKey)
{
    int32_t key = encodedKey[1] * 256 + encodedKey[0];
    LookupTable* table = BSTSingletonImplicit_QInstance();
    result->index = BGSStoryEventManager_GetEventMemberIndex(table, category, key);
    return result;
}
}   // namespace f4m_141367850

// @f4 0x1413678a0
// GameScript::`anonymous namespace'::RefStoryEventArgConverter::RefStoryEventArgConverter   bgsgamescriptutils.cpp:113
namespace f4m_1413678b0 {
struct Result
{
    uint32_t unknown000;
};

struct Source
{
    int8_t unknown000;
    int8_t unknown001;
};

void* BSTSingletonImplicit_QInstance(Result* result, uint32_t value, const Source* source);
uint32_t BGSStoryEventManager_GetEventMemberIndex(void* object, uint32_t value, int32_t combined);

Result* GameScript_RefStoryEventArgConverter_ctor(Result* result, uint32_t value, const Source* source)
{
    int32_t combined = (source->unknown001 << 8) + source->unknown000;
    void* object = BSTSingletonImplicit_QInstance(result, value, source);
    result->unknown000 = BGSStoryEventManager_GetEventMemberIndex(object, value, combined);
    return result;
}
}   // namespace f4m_1413678b0

// @f4 0x141367910
// GameScript::`anonymous namespace'::StoryEventArgConverterBase::StoryEventArgConverterBase   bgsgamescriptutils.cpp:94
namespace f4m_141367920 {
struct Result
{
    uint32_t unknown000;
};

struct Source
{
    int8_t unknown000;
    int8_t unknown001;
};

void* BSTSingletonImplicit_QInstance(Result* result, uint32_t value, const Source* source);
uint32_t BGSStoryEventManager_GetEventMemberIndex(void* object, uint32_t value, int32_t combined);

Result* GameScript_StoryEventArgConverterBase_ctor(Result* result, uint32_t value, const Source* source)
{
    int32_t combined = (source->unknown001 << 8) + source->unknown000;
    void* object = BSTSingletonImplicit_QInstance(result, value, source);
    result->unknown000 = BGSStoryEventManager_GetEventMemberIndex(object, value, combined);
    return result;
}
}   // namespace f4m_141367920

// @f4 0x141367980
// GameScript::`anonymous namespace'::UIntStoryEventArgConverter::UIntStoryEventArgConverter   bgsgamescriptutils.cpp:177
namespace f4m_141367990 {
struct Table141367990;

struct Handle141367990 {
    Handle141367990(uint32_t handleValue) : value(handleValue) {}

    uint32_t value;
};

Table141367990* BSTSingletonImplicit_QInstance();
uint32_t BGSStoryEventManager_GetEventMemberIndex(Table141367990* table, uint32_t id, int32_t code);

// Looks up the entry for an id and a two-letter code.
Handle141367990 GameScript_UIntStoryEventArgConverter_ctor(uint32_t id, const char* code)
{
    int32_t packed = (code[1] << 8) + code[0];
    return Handle141367990(BGSStoryEventManager_GetEventMemberIndex(BSTSingletonImplicit_QInstance(), id, packed));
}
}   // namespace f4m_141367990

// @f4 0x141367bc0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_336031ded9834cecd57097a98ff4cd86> >::~CachedErrorMessageImpl<<lambda_336031ded9834cecd57097a98ff4cd86> >
namespace f4m_141367bd0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_141367bd0

// @f4 0x141367be0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3f05b2284942471abef61df84649a149> >::~CachedErrorMessageImpl<<lambda_3f05b2284942471abef61df84649a149> >
namespace f4m_141367bf0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_2();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_2()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_141367bf0

// @f4 0x141367c00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_47dd0e5f5fa3efb6e5469630a358728e> >::~CachedErrorMessageImpl<<lambda_47dd0e5f5fa3efb6e5469630a358728e> >
namespace f4m_141367c10 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_3();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_3()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_141367c10

// @f4 0x141367c20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6a687ddff64d23766f697065ce3dd808> >::~CachedErrorMessageImpl<<lambda_6a687ddff64d23766f697065ce3dd808> >
namespace f4m_141367c30 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_4();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_4()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_141367c30

// @f4 0x141367c40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7695dc88136222716e6de19e7a92eb2b> >::~CachedErrorMessageImpl<<lambda_7695dc88136222716e6de19e7a92eb2b> >
namespace f4m_141367c50 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_5();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_5()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_141367c50

// @f4 0x141367c60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b3124df4a3043de82c08effc2d80eb75> >::~CachedErrorMessageImpl<<lambda_b3124df4a3043de82c08effc2d80eb75> >
namespace f4m_141367c70 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_6();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_6()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_141367c70

// @f4 0x141367c80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f3c87ebe0566c6df070d3885a80e5cdb> >::~CachedErrorMessageImpl<<lambda_f3c87ebe0566c6df070d3885a80e5cdb> >
namespace f4m_141367c90 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_7();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_7()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_141367c90

// @f4 0x141368d30
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A0x72564e18::EmptySto   bgsgamescriptutils.cpp:282
namespace f4m_141368d40 {
struct Object3
{
    uint8_t pad0[0x8];
    struct Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned char m10;
    uint8_t pad11[0xf];
    unsigned char m20;
    uint8_t pad21[0xf];
    unsigned char m30;
    uint8_t pad31[0xf];
    unsigned char m40;
    uint8_t pad41[0xf];
    unsigned char m50;
};

extern __declspec(thread) int etMemContextS;

struct TlsGuard
{
    int saved;
    TlsGuard(int val)
    {
        saved = etMemContextS;
        etMemContextS = val;
    }
    ~TlsGuard()
    {
        etMemContextS = saved;
    }
};

extern int DAT_145a69260;
extern void* DAT_145a69250;
extern void* DAT_145a69258;
extern unsigned char QNoneValue_2_destroy_noneVar[];
bool BSTArray_SetSize(void*, uint32_t) throw();
void* GameScript_RefStoryEventArgConverter_ConvertVariable(void*, void*, void*, void*) throw();
void BSScript_Variable_Assign(void*, void*) throw();
int atexit(void (__cdecl*)(void)) throw();

struct Object2
{
    uint8_t pad0[0x4];
    unsigned char m4;
    uint8_t pad5[0xb];
    void* m10;
    void* m18;
    unsigned int m20;

    bool GameScript_StoryEventArguments_op_call(Object3* arArgs);
};

bool Object2::GameScript_StoryEventArguments_op_call(Object3* arArgs)
{
    TlsGuard guard(0x12);
    BSTArray_SetSize(arArgs, m20);
    GameScript_RefStoryEventArgConverter_ConvertVariable(this, m10, m18, arArgs->m8);
    if (m20 > 1)
    {
        GameScript_RefStoryEventArgConverter_ConvertVariable(&m4, m10, m18, (uint8_t*)arArgs->m8 + 0x10);
    }
    if (m20 > 2)
    {
        int g = DAT_145a69260;
        Object4* p = arArgs->m8;
        if ((g & 1) == 0)
        {
            DAT_145a69250 = 0;
            *(int*)&DAT_145a69250 = 0;
            DAT_145a69258 = 0;
            DAT_145a69260 = g | 1;
            atexit((void (__cdecl*)(void))(void*)QNoneValue_2_destroy_noneVar);
        }
        BSScript_Variable_Assign(&p->m20, &DAT_145a69250);
    }
    if (m20 > 3)
    {
        int g = DAT_145a69260;
        Object4* p = arArgs->m8;
        if ((g & 1) == 0)
        {
            DAT_145a69250 = 0;
            *(int*)&DAT_145a69250 = 0;
            DAT_145a69258 = 0;
            DAT_145a69260 = g | 1;
            atexit((void (__cdecl*)(void))(void*)QNoneValue_2_destroy_noneVar);
        }
        BSScript_Variable_Assign(&p->m30, &DAT_145a69250);
    }
    if (m20 > 4)
    {
        int g = DAT_145a69260;
        Object4* p = arArgs->m8;
        if ((g & 1) == 0)
        {
            DAT_145a69250 = 0;
            *(int*)&DAT_145a69250 = 0;
            DAT_145a69258 = 0;
            DAT_145a69260 = g | 1;
            atexit((void (__cdecl*)(void))(void*)QNoneValue_2_destroy_noneVar);
        }
        BSScript_Variable_Assign(&p->m40, &DAT_145a69250);
    }
    if (m20 > 5)
    {
        int g = DAT_145a69260;
        Object4* p = arArgs->m8;
        if ((g & 1) == 0)
        {
            DAT_145a69250 = 0;
            *(int*)&DAT_145a69250 = 0;
            DAT_145a69258 = 0;
            DAT_145a69260 = g | 1;
            atexit((void (__cdecl*)(void))(void*)QNoneValue_2_destroy_noneVar);
        }
        BSScript_Variable_Assign(&p->m50, &DAT_145a69250);
    }
    return true;
}
}   // namespace f4m_141368d40

// @f4 0x141368f10
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A0x72564e18::FormStor   bgsgamescriptutils.cpp:282
namespace f4m_141368f20 {
class TESForm;
class BGSKeyword;
class BSTArrayVariableTag;

namespace GameScript {
namespace {
struct EmptyStoryEventArgConverter;
}
}

namespace BSScript {
class IVirtualMachine;

class Variable {
public:
    ~Variable() { Cleanup(); }
    friend struct GameScript::EmptyStoryEventArgConverter;

    Variable()
    {
        type.raw = 0;
        type.kind = 0;
        value = 0;
    }
    union Type {
        uint64_t raw;
        uint32_t kind;
    };
    Type type;
    uint64_t value;

private:
    void Assign(const Variable& other) throw();
    void Cleanup() throw();
};

}

// BSScript::Internal::CreateVarFromValue<TESForm>
BSScript::Variable BSScript_Internal_CreateVarFromValue_3(TESForm* form, BSScript::IVirtualMachine& vm) throw();

class BGSStoryEvent {
public:
    BGSKeyword* QKeyword(uint32_t index) const throw();
};

template <class T, class Allocator> class BSTArray;

template <> class BSTArray<BSScript::Variable, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t newSize) throw();
    BSScript::Variable* QBuffer() { return static_cast<BSScript::Variable*>(data); }
};

typedef BSTArray<BSScript::Variable, BSScrapArrayAllocator> VariableScrapArray;

// The shared "none" variable (noneVar), its init guard and its exit destructor.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
void QNoneValue_2_destroy_noneVar();

extern __declspec(thread) uint32_t etMemContextS;

namespace GameScript {
namespace {

class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

private:
    uint32_t previous;
};

inline void SwapWords(uint64_t& a, uint64_t& b)
{
    uint64_t t = b;
    b = a;
    a = t;
}

struct RefStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent& event, BSScript::IVirtualMachine& vm, BSScript::Variable& out) const throw();
    uint32_t index;
};

struct UIntStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent& event, BSScript::IVirtualMachine& vm, BSScript::Variable& out) const throw();
    uint32_t index;
};

struct FormStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent& event, BSScript::IVirtualMachine& vm, BSScript::Variable& out) const {
        BSScript::Variable var = BSScript_Internal_CreateVarFromValue_3(
            reinterpret_cast<TESForm*>(event.QKeyword(index)), vm);
        SwapWords(var.type.raw, out.type.raw);
        SwapWords(out.value, var.value);
    }
    uint32_t index;
};

struct EmptyStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& out) const {
        if (!(DAT_145a69260 & 1)) {
            DAT_145a69260 |= 1;
            new (&DAT_145a69250) BSScript::Variable();
            atexit(QNoneValue_2_destroy_noneVar);
        }
        out.Assign(DAT_145a69250);
    }
};

template <class A0, class A1, class A2, class A3, class A4, class A5>
struct StoryEventArguments {
    A0 conv0;
    A1 conv1;
    A2 conv2;
    A3 conv3;
    A4 conv4;
    A5 conv5;
    const BGSStoryEvent& event;
    BSScript::IVirtualMachine& vm;
    uint32_t count;
};

typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, FormStoryEventArgConverter,
    UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter> StoryEventArgs;

}
}

// src: PC_PDB_2019 0x141368f20
bool GameScript_StoryEventArguments_op_call_2(const GameScript::StoryEventArgs* self, VariableScrapArray& arArgs)
{
    GameScript::MemoryContextScope scope(0x12);
    arArgs.SetSize(self->count);
    self->conv0.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[0]);
    if (self->count > 1) self->conv1.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[1]);
    if (self->count > 2) self->conv2.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[2]);
    if (self->count > 3) self->conv3.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[3]);
    if (self->count > 4) self->conv4.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[4]);
    if (self->count > 5) self->conv5.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[5]);
    return true;
}
}   // namespace f4m_141368f20

// @f4 0x1413690a0
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A0x72564e18::FormStor   bgsgamescriptutils.cpp:282
namespace f4m_1413690b0 {
// src: PC_PDB_2019 0x1413690b0

extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope_1413690b0
{
    int32_t previous;                 

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct StoryEvent_1413690b0;
struct Form_1413690b0;

struct Variable_1413690b0
{
    volatile uint64_t unk00;
    volatile uint64_t unk08;
};

struct VariableArray_1413690b0
{
    void* unk00;                      
    Variable_1413690b0* data;         
};

struct Invocation_1413690b0
{
    uint32_t unk00;                   
    uint32_t unk04;                   
    uint32_t eventIndex;              
    uint32_t unk0c;                   
    uint32_t unk10;                   
    uint32_t unk14;                   
    StoryEvent_1413690b0* event;      
    void* context;                    
    uint32_t argCount;                
};

struct NoneGlobal_1413690b0
{
    union {
        uint64_t unk00;               
        uint32_t unk00Low;            
    };
    uint64_t unk08;                   
};

extern NoneGlobal_1413690b0 DAT_145a69250;
extern uint32_t DAT_145a69260;
extern char QNoneValue_2_destroy_noneVar;

bool BSTArray_SetSize(VariableArray_1413690b0* array, uint32_t count);
void GameScript_RefStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent_1413690b0* event, void* context, Variable_1413690b0* variable);
Form_1413690b0* BGSStoryEvent_QForm(StoryEvent_1413690b0* event, uint32_t index);
void BSScript_Internal_CreateVarFromValue_3(Variable_1413690b0* output, Form_1413690b0* form, void* context);
void BSScript_Variable_Cleanup(Variable_1413690b0* variable);
void GameScript_UIntStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent_1413690b0* event, void* context, Variable_1413690b0* variable);
void atexit_f(char* data);
void BSScript_Variable_Assign(Variable_1413690b0* destination, const NoneGlobal_1413690b0* source);

static inline void EnsureNoneVariable_1413690b0(uint32_t flags)
{
    if ((flags & 1) == 0)
    {
        flags |= 1;
        DAT_145a69250.unk00 = 0;
        DAT_145a69250.unk00Low = 0;
        DAT_145a69250.unk08 = 0;
        DAT_145a69260 = flags;
        atexit_f(&QNoneValue_2_destroy_noneVar);
    }
}

bool GameScript_StoryEventArguments_op_call_3(Invocation_1413690b0* invocation, VariableArray_1413690b0* arguments)
{
    AllocationContextScope_1413690b0 scope;
    scope.Enter(0x12);

    BSTArray_SetSize(arguments, invocation->argCount);

    GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk00, invocation->event, invocation->context, arguments->data);

    if (invocation->argCount > 1)
        GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk04, invocation->event, invocation->context, arguments->data + 1);

    if (invocation->argCount > 2)
    {
        uint32_t index = invocation->eventIndex;
        StoryEvent_1413690b0* event = invocation->event;
        Variable_1413690b0* data = arguments->data;
        void* context = invocation->context;

        Form_1413690b0* form = BGSStoryEvent_QForm(event, index);
        Variable_1413690b0 temp;
        BSScript_Internal_CreateVarFromValue_3(&temp, form, context);

        uint64_t held0 = data[2].unk00;
        struct BF { uint64_t v; };
        BF fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[2].unk00 = fresh0.v;
        uint64_t held1 = data[2].unk08;
        data[2].unk08 = fresh1;
        temp.unk08 = held1;

        BSScript_Variable_Cleanup(&temp);
    }

    if (invocation->argCount > 3)
        GameScript_UIntStoryEventArgConverter_ConvertVariable(&invocation->unk0c, invocation->event, invocation->context, arguments->data + 3);

    if (invocation->argCount > 4)
    {
        uint32_t flags = DAT_145a69260;
        Variable_1413690b0* data = arguments->data;
        EnsureNoneVariable_1413690b0(flags);
        BSScript_Variable_Assign(&data[4], &DAT_145a69250);
    }

    if (invocation->argCount > 5)
    {
        uint32_t flags = DAT_145a69260;
        Variable_1413690b0* data = arguments->data;
        EnsureNoneVariable_1413690b0(flags);
        BSScript_Variable_Assign(&data[5], &DAT_145a69250);
    }

    scope.Leave();
    return true;
}
}   // namespace f4m_1413690b0

// @f4 0x141369260
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A0x72564e18::Location   bgsgamescriptutils.cpp:282
namespace f4m_141369270 {
// src: PC_PDB_2019 0x141369270

extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope_141369270
{
    int32_t previous;                 

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct StoryEvent_141369270;
struct Form_141369270;

struct Variable_141369270
{
    volatile uint64_t unk00;
    volatile uint64_t unk08;
};

struct VariableArray_141369270
{
    void* unk00;                      
    Variable_141369270* data;         
};

struct Invocation_141369270
{
    uint32_t unk00;                   
    uint32_t unk04;                   
    uint32_t eventIndex;              
    uint32_t unk0c;                   
    uint32_t unk10;                   
    uint32_t unk14;                   
    StoryEvent_141369270* event;      
    void* context;                    
    uint32_t argCount;                
};

struct NoneGlobal_141369270
{
    union {
        uint64_t unk00;               
        uint32_t unk00Low;            
    };
    uint64_t unk08;                   
};

extern NoneGlobal_141369270 DAT_145a69250;
extern uint32_t DAT_145a69260;
extern char QNoneValue_2_destroy_noneVar;

bool BSTArray_SetSize(VariableArray_141369270* array, uint32_t count);
void GameScript_RefStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent_141369270* event, void* context, Variable_141369270* variable);
Form_141369270* BGSStoryEvent_QLocation(StoryEvent_141369270* event, uint32_t index);
void BSScript_Internal_CreateVarFromValue_2(Variable_141369270* output, Form_141369270* form, void* context);
void BSScript_Variable_Cleanup(Variable_141369270* variable);
void GameScript_BoolStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent_141369270* event, void* context, Variable_141369270* variable);
void atexit_f(char* data);
void BSScript_Variable_Assign(Variable_141369270* destination, const NoneGlobal_141369270* source);

static inline void EnsureNoneVariable_141369270(uint32_t flags)
{
    if ((flags & 1) == 0)
    {
        flags |= 1;
        DAT_145a69250.unk00 = 0;
        DAT_145a69250.unk00Low = 0;
        DAT_145a69250.unk08 = 0;
        DAT_145a69260 = flags;
        atexit_f(&QNoneValue_2_destroy_noneVar);
    }
}

bool GameScript_StoryEventArguments_op_call_4(Invocation_141369270* invocation, VariableArray_141369270* arguments)
{
    AllocationContextScope_141369270 scope;
    scope.Enter(0x12);

    BSTArray_SetSize(arguments, invocation->argCount);

    GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk00, invocation->event, invocation->context, arguments->data);

    if (invocation->argCount > 1)
        GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk04, invocation->event, invocation->context, arguments->data + 1);

    if (invocation->argCount > 2)
    {
        uint32_t index = invocation->eventIndex;
        StoryEvent_141369270* event = invocation->event;
        Variable_141369270* data = arguments->data;
        void* context = invocation->context;

        Form_141369270* form = BGSStoryEvent_QLocation(event, index);
        Variable_141369270 temp;
        BSScript_Internal_CreateVarFromValue_2(&temp, form, context);

        uint64_t held0 = data[2].unk00;
        struct BF { uint64_t v; };
        BF fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[2].unk00 = fresh0.v;
        uint64_t held1 = data[2].unk08;
        data[2].unk08 = fresh1;
        temp.unk08 = held1;

        BSScript_Variable_Cleanup(&temp);
    }

    if (invocation->argCount > 3)
        GameScript_BoolStoryEventArgConverter_ConvertVariable(&invocation->unk0c, invocation->event, invocation->context, arguments->data + 3);

    if (invocation->argCount > 4)
    {
        uint32_t flags = DAT_145a69260;
        Variable_141369270* data = arguments->data;
        EnsureNoneVariable_141369270(flags);
        BSScript_Variable_Assign(&data[4], &DAT_145a69250);
    }

    if (invocation->argCount > 5)
    {
        uint32_t flags = DAT_145a69260;
        Variable_141369270* data = arguments->data;
        EnsureNoneVariable_141369270(flags);
        BSScript_Variable_Assign(&data[5], &DAT_145a69250);
    }

    scope.Leave();
    return true;
}
}   // namespace f4m_141369270

// @f4 0x141369610
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A0x72564e18::Location   bgsgamescriptutils.cpp:282
namespace f4m_141369620 {
// src: PC_PDB_2019 0x141369620

extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope_141369620
{
    int32_t previous;                 

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct StoryEvent_141369620;
struct Form_141369620;

struct Variable_141369620
{
    volatile uint64_t unk00;
    volatile uint64_t unk08;
};

struct VariableArray_141369620
{
    void* unk00;                      
    Variable_141369620* data;         
};

struct Invocation_141369620
{
    uint32_t unk00;                   
    uint32_t unk04;                   
    uint32_t eventIndex;              
    uint32_t unk0c;                   
    uint32_t unk10;                   
    uint32_t unk14;                   
    StoryEvent_141369620* event;      
    void* context;                    
    uint32_t argCount;                
};

struct NoneGlobal_141369620
{
    union {
        uint64_t unk00;               
        uint32_t unk00Low;            
    };
    uint64_t unk08;                   
};

extern NoneGlobal_141369620 DAT_145a69250;
extern uint32_t DAT_145a69260;
extern char QNoneValue_2_destroy_noneVar;

bool BSTArray_SetSize(VariableArray_141369620* array, uint32_t count);
void GameScript_RefStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent_141369620* event, void* context, Variable_141369620* variable);
void* BGSStoryEvent_QLocation(void* event, uint32_t index);
void BSScript_Internal_CreateVarFromValue_2(void* output, void* form, void* context);
void BSScript_Variable_Cleanup(Variable_141369620* variable);
void* BGSStoryEvent_QForm(void* event, uint32_t index);
void BSScript_Internal_CreateVarFromValue_3(void* output, void* form, void* context);
void GameScript_BoolStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent_141369620* event, void* context, Variable_141369620* variable);
void atexit_f(char* data);
void BSScript_Variable_Assign(Variable_141369620* destination, const NoneGlobal_141369620* source);

static inline void EnsureNoneVariable_141369620(uint32_t flags)
{
    if ((flags & 1) == 0)
    {
        flags |= 1;
        DAT_145a69250.unk00 = 0;
        DAT_145a69250.unk00Low = 0;
        DAT_145a69250.unk08 = 0;
        DAT_145a69260 = flags;
        atexit_f(&QNoneValue_2_destroy_noneVar);
    }
}

bool GameScript_StoryEventArguments_op_call_5(Invocation_141369620* invocation, VariableArray_141369620* arguments)
{
    AllocationContextScope_141369620 scope;
    scope.Enter(0x12);

    BSTArray_SetSize(arguments, invocation->argCount);

    GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk00, invocation->event, invocation->context, arguments->data);

    if (invocation->argCount > 1)
        GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk04, invocation->event, invocation->context, arguments->data + 1);

    Variable_141369620 temp;

    if (invocation->argCount > 2)
    {
        uint32_t index = invocation->eventIndex;
        StoryEvent_141369620* event = invocation->event;
        Variable_141369620* data = arguments->data;
        void* context = invocation->context;

        void* form = BGSStoryEvent_QLocation(event, index);
        BSScript_Internal_CreateVarFromValue_2(&temp, form, context);

        uint64_t held0 = data[2].unk00;
        struct BF { uint64_t v; };
        BF fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[2].unk00 = fresh0.v;
        uint64_t held1 = data[2].unk08;
        data[2].unk08 = fresh1;
        temp.unk08 = held1;

        BSScript_Variable_Cleanup(&temp);
    }

    if (invocation->argCount > 3)
    {
        uint32_t index = invocation->unk0c;
        StoryEvent_141369620* event = invocation->event;
        Variable_141369620* data = arguments->data;
        void* context = invocation->context;

        void* form = BGSStoryEvent_QForm(event, index);
        BSScript_Internal_CreateVarFromValue_3(&temp, form, context);

        uint64_t held0 = data[3].unk00;
        struct BF2 { uint64_t v; };
        BF2 fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[3].unk00 = fresh0.v;
        uint64_t held1 = data[3].unk08;
        data[3].unk08 = fresh1;
        temp.unk08 = held1;

        BSScript_Variable_Cleanup(&temp);
    }

    if (invocation->argCount > 4)
    {
        uint32_t flags = DAT_145a69260;
        Variable_141369620* data = arguments->data;
        EnsureNoneVariable_141369620(flags);
        BSScript_Variable_Assign(&data[4], &DAT_145a69250);
    }

    if (invocation->argCount > 5)
    {
        uint32_t flags = DAT_145a69260;
        Variable_141369620* data = arguments->data;
        EnsureNoneVariable_141369620(flags);
        BSScript_Variable_Assign(&data[5], &DAT_145a69250);
    }

    scope.Leave();
    return true;
}
}   // namespace f4m_141369620

// @f4 0x141369800
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A0x72564e18::Location   bgsgamescriptutils.cpp:282
namespace f4m_141369810 {
// src: PC_PDB_2019 0x141369810

extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope_141369810
{
    int32_t previous;                 

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct StoryEvent_141369810;
struct Form_141369810;

struct Variable_141369810
{
    volatile uint64_t unk00;
    volatile uint64_t unk08;
};

struct VariableArray_141369810
{
    void* unk00;                      
    Variable_141369810* data;         
};

struct Invocation_141369810
{
    uint32_t unk00;                   
    uint32_t unk04;                   
    uint32_t eventIndex;              
    uint32_t unk0c;                   
    uint32_t unk10;                   
    uint32_t unk14;                   
    StoryEvent_141369810* event;      
    void* context;                    
    uint32_t argCount;                
};

struct NoneGlobal_141369810
{
    union {
        uint64_t unk00;               
        uint32_t unk00Low;            
    };
    uint64_t unk08;                   
};

extern NoneGlobal_141369810 DAT_145a69250;
extern uint32_t DAT_145a69260;
extern char QNoneValue_2_destroy_noneVar;

bool BSTArray_SetSize(VariableArray_141369810* array, uint32_t count);
void GameScript_RefStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent_141369810* event, void* context, Variable_141369810* variable);
void* BGSStoryEvent_QLocation(void* event, uint32_t index);
void BSScript_Internal_CreateVarFromValue_2(void* output, void* form, void* context);
void BSScript_Variable_Cleanup(Variable_141369810* variable);
void* BGSStoryEvent_QForm(void* event, uint32_t index);
void BSScript_Internal_CreateVarFromValue_3(void* output, void* form, void* context);
void GameScript_UIntStoryEventArgConverter_ConvertVariable(uint32_t* slot, void* event, void* context, void* variable);
void GameScript_BoolStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent_141369810* event, void* context, Variable_141369810* variable);
void atexit_f(char* data);
void BSScript_Variable_Assign(Variable_141369810* destination, const NoneGlobal_141369810* source);

static inline void EnsureNoneVariable_141369810(uint32_t flags)
{
    if ((flags & 1) == 0)
    {
        DAT_145a69260 |= 1;
        DAT_145a69250.unk00 = 0;
        DAT_145a69250.unk00Low = 0;
        DAT_145a69250.unk08 = 0;
        atexit_f(&QNoneValue_2_destroy_noneVar);
    }
}

bool GameScript_StoryEventArguments_op_call_6(Invocation_141369810* invocation, VariableArray_141369810* arguments)
{
    AllocationContextScope_141369810 scope;
    scope.Enter(0x12);

    BSTArray_SetSize(arguments, invocation->argCount);

    GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk00, invocation->event, invocation->context, arguments->data);

    if (invocation->argCount > 1)
        GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk04, invocation->event, invocation->context, arguments->data + 1);

    Variable_141369810 temp;

    if (invocation->argCount > 2)
    {
        uint32_t index = invocation->eventIndex;
        StoryEvent_141369810* event = invocation->event;
        Variable_141369810* data = arguments->data;
        void* context = invocation->context;

        void* form = BGSStoryEvent_QLocation(event, index);
        BSScript_Internal_CreateVarFromValue_2(&temp, form, context);

        uint64_t held0 = data[2].unk00;
        struct BF { uint64_t v; };
        BF fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[2].unk00 = fresh0.v;
        uint64_t held1 = data[2].unk08;
        data[2].unk08 = fresh1;
        temp.unk08 = held1;

        BSScript_Variable_Cleanup(&temp);
    }

    if (invocation->argCount > 3)
    {
        uint32_t index = invocation->unk0c;
        StoryEvent_141369810* event = invocation->event;
        Variable_141369810* data = arguments->data;
        void* context = invocation->context;

        void* form = BGSStoryEvent_QForm(event, index);
        BSScript_Internal_CreateVarFromValue_3(&temp, form, context);

        uint64_t held0 = data[3].unk00;
        struct BF2 { uint64_t v; };
        BF2 fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[3].unk00 = fresh0.v;
        uint64_t held1 = data[3].unk08;
        data[3].unk08 = fresh1;
        temp.unk08 = held1;

        BSScript_Variable_Cleanup(&temp);
    }

    if (invocation->argCount > 4)
        GameScript_UIntStoryEventArgConverter_ConvertVariable(&invocation->unk10, invocation->event, invocation->context, arguments->data + 4);

    if (invocation->argCount > 5)
    {
        uint32_t flags = DAT_145a69260;
        Variable_141369810* data = arguments->data;
        EnsureNoneVariable_141369810(flags);
        BSScript_Variable_Assign(&data[5], &DAT_145a69250);
    }

    scope.Leave();
    return true;
}
}   // namespace f4m_141369810

// @f4 0x1413699c0
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A0x72564e18::Location   bgsgamescriptutils.cpp:282
namespace f4m_1413699d0 {
class TESForm;
class BGSKeyword;
class BSTArrayVariableTag;

namespace GameScript {
namespace {
struct EmptyStoryEventArgConverter;
}
}

namespace BSScript {
class IVirtualMachine;

class Variable {
public:
    ~Variable() { Cleanup(); }
    friend struct GameScript::EmptyStoryEventArgConverter;

    Variable()
    {
        type.raw = 0;
        type.kind = 0;
        value = 0;
    }
    union Type {
        uint64_t raw;
        uint32_t kind;
    };
    Type type;
    uint64_t value;

private:
    void Assign(const Variable& other) throw();
    void Cleanup() throw();
};

}

// BSScript::Internal::CreateVarFromValue<TESForm>
BSScript::Variable BSScript_Internal_CreateVarFromValue_2(TESForm* form, BSScript::IVirtualMachine& vm) throw();

class BGSStoryEvent {
public:
    TESForm* QForm(uint32_t index) const throw();
};

template <class T, class Allocator> class BSTArray;

template <> class BSTArray<BSScript::Variable, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t newSize) throw();
    BSScript::Variable* QBuffer() { return static_cast<BSScript::Variable*>(data); }
};

typedef BSTArray<BSScript::Variable, BSScrapArrayAllocator> VariableScrapArray;

// The shared "none" variable (noneVar), its init guard and its exit destructor.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
void QNoneValue_2_destroy_noneVar();

extern __declspec(thread) uint32_t etMemContextS;

namespace GameScript {
namespace {

class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

private:
    uint32_t previous;
};

inline void SwapWords(uint64_t& a, uint64_t& b)
{
    uint64_t t = b;
    b = a;
    a = t;
}

struct RefStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent& event, BSScript::IVirtualMachine& vm, BSScript::Variable& out) const throw();
    uint32_t index;
};

struct UIntStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent& event, BSScript::IVirtualMachine& vm, BSScript::Variable& out) const throw();
    uint32_t index;
};

struct FormStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent& event, BSScript::IVirtualMachine& vm, BSScript::Variable& out) const {
        BSScript::Variable var = BSScript_Internal_CreateVarFromValue_2(
            event.QForm(index), vm);
        SwapWords(var.type.raw, out.type.raw);
        SwapWords(out.value, var.value);
    }
    uint32_t index;
};

struct EmptyStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& out) const {
        if (!(DAT_145a69260 & 1)) {
            DAT_145a69260 |= 1;
            new (&DAT_145a69250) BSScript::Variable();
            atexit(QNoneValue_2_destroy_noneVar);
        }
        out.Assign(DAT_145a69250);
    }
};

template <class A0, class A1, class A2, class A3, class A4, class A5>
struct StoryEventArguments {
    A0 conv0;
    A1 conv1;
    A2 conv2;
    A3 conv3;
    A4 conv4;
    A5 conv5;
    const BGSStoryEvent& event;
    BSScript::IVirtualMachine& vm;
    uint32_t count;
};

typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, FormStoryEventArgConverter,
    UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter> StoryEventArgs;

}
}

// src: PC_PDB_2019 0x1413699d0
bool GameScript_StoryEventArguments_op_call_7(const GameScript::StoryEventArgs* self, VariableScrapArray& arArgs)
{
    GameScript::MemoryContextScope scope(0x12);
    arArgs.SetSize(self->count);
    self->conv0.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[0]);
    if (self->count > 1) self->conv1.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[1]);
    if (self->count > 2) self->conv2.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[2]);
    if (self->count > 3) self->conv3.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[3]);
    if (self->count > 4) self->conv4.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[4]);
    if (self->count > 5) self->conv5.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[5]);
    return true;
}
}   // namespace f4m_1413699d0

// @f4 0x141369b50
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A0x72564e18::Location   bgsgamescriptutils.cpp:282
namespace f4m_141369b60 {
extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope_141369b60
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

class TESForm;
class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int index) const;
};

struct Variable_141369b60
{
    volatile uint64_t unk00;
    volatile uint64_t unk08;
};

struct VariableArray_141369b60
{
    void* unk00;
    Variable_141369b60* data;
};

struct Invocation_141369b60
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t eventIndex;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    BGSStoryEvent* event;
    void* context;
    uint32_t argCount;
};

struct NoneGlobal_141369b60
{
    union {
        uint64_t unk00;
        uint32_t unk00Low;
    };
    uint64_t unk08;
};

extern NoneGlobal_141369b60 DAT_145a69250;
extern uint32_t DAT_145a69260;
extern char QNoneValue_2_destroy_noneVar;

bool BSTArray_SetSize(VariableArray_141369b60* array, uint32_t count);
void GameScript_RefStoryEventArgConverter_ConvertVariable(uint32_t* slot, BGSStoryEvent* event, void* context, Variable_141369b60* variable);
void BSScript_Internal_CreateVarFromValue_2(Variable_141369b60* output, TESForm* form, void* context);
void BSScript_Variable_Cleanup(Variable_141369b60* variable);
void GameScript_UIntStoryEventArgConverter_ConvertVariable(uint32_t* slot, BGSStoryEvent* event, void* context, Variable_141369b60* variable);
void atexit_f(char* data);
void BSScript_Variable_Assign(Variable_141369b60* destination, const NoneGlobal_141369b60* source);

static inline void EnsureNoneVariable_141369b60(uint32_t flags)
{
    if ((flags & 1) == 0)
    {
        flags |= 1;
        DAT_145a69250.unk00 = 0;
        DAT_145a69250.unk00Low = 0;
        DAT_145a69250.unk08 = 0;
        DAT_145a69260 = flags;
        atexit_f(&QNoneValue_2_destroy_noneVar);
    }
}

// Serializes the story-event arguments into the script VM argument array.
bool GameScript_StoryEventArguments_op_call_8(Invocation_141369b60* invocation, VariableArray_141369b60* arguments)
{
    AllocationContextScope_141369b60 scope;
    scope.Enter(0x12);

    BSTArray_SetSize(arguments, invocation->argCount);

    GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk00, invocation->event, invocation->context, arguments->data);

    if (invocation->argCount > 1)
        GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk04, invocation->event, invocation->context, arguments->data + 1);

    if (invocation->argCount > 2)
    {
        uint32_t index = invocation->eventIndex;
        BGSStoryEvent* event = invocation->event;
        Variable_141369b60* data = arguments->data;
        void* context = invocation->context;

        TESForm* form = event->QForm(index);
        Variable_141369b60 temp;
        BSScript_Internal_CreateVarFromValue_2(&temp, form, context);

        uint64_t held0 = data[2].unk00;
        struct TypeWord { uint64_t value; };
        TypeWord fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[2].unk00 = fresh0.value;
        uint64_t held1 = data[2].unk08;
        data[2].unk08 = fresh1;
        temp.unk08 = held1;

        BSScript_Variable_Cleanup(&temp);
    }

    if (invocation->argCount > 3)
        GameScript_UIntStoryEventArgConverter_ConvertVariable(&invocation->unk0c, invocation->event, invocation->context, arguments->data + 3);

    if (invocation->argCount > 4)
    {
        uint32_t flags = DAT_145a69260;
        Variable_141369b60* data = arguments->data;
        EnsureNoneVariable_141369b60(flags);
        BSScript_Variable_Assign(&data[4], &DAT_145a69250);
    }

    if (invocation->argCount > 5)
    {
        uint32_t flags = DAT_145a69260;
        Variable_141369b60* data = arguments->data;
        EnsureNoneVariable_141369b60(flags);
        BSScript_Variable_Assign(&data[5], &DAT_145a69250);
    }

    scope.Leave();
    return true;
}
}   // namespace f4m_141369b60

// @f4 0x141369e90
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::BoolStoryEventArgConverter,GameScript::A0x72564e18::EmptySt   bgsgamescriptutils.cpp:282
namespace f4m_141369ea0 {
namespace BSScript
{
class Variable
{
public:
    void SetFrom(const Variable& other) throw() { Assign(other); }

    union
    {
        uint64_t raw;
        uint32_t id;
    } type;
    uint64_t data;

private:
    void Assign(const Variable& other) throw();
};
}

class BSScrapArrayAllocator;

template <class T, class Allocator>
class BSTArray
{
public:
    bool SetSize(unsigned int size) throw();

    void* allocator;
    T* data;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{};

extern __declspec(thread) int etMemContextS;

class StoryEventMemoryContext
{
public:
    explicit StoryEventMemoryContext(int context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    ~StoryEventMemoryContext() { etMemContextS = previous; }

private:
    int previous;
};

extern int DAT_145a69260;
extern BSScript::Variable DAT_145a69250;
void QNoneValue_2_destroy_noneVar_2();
int atexit(void (__cdecl*)(void)) throw();
void* GameScript_RefStoryEventArgConverter_ConvertVariable(const uint32_t*, void*, void*, BSScript::Variable*) throw();
void* GameScript_BoolStoryEventArgConverter_ConvertVariable(const bool*, void*, void*, BSScript::Variable*) throw();

struct RefBoolStoryEventArguments
{
    uint32_t reference;
    bool boolean;
    uint8_t unusedConverters[11];
    void* context;
    void* stringContext;
    unsigned int argumentCount;

    bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;
};

// src: PC_PDB_2019 0x141369ea0 (ref/bool specialization of StoryEventArguments::operator())
bool RefBoolStoryEventArguments::operator()(BSScrapArray<BSScript::Variable>& arArgs) const
{
    StoryEventMemoryContext memoryContext(0x12);
    arArgs.SetSize(argumentCount);
    GameScript_RefStoryEventArgConverter_ConvertVariable(&reference, context, stringContext, &arArgs.data[0]);
    if (argumentCount > 1)
    {
        GameScript_BoolStoryEventArgConverter_ConvertVariable(&boolean, context, stringContext, &arArgs.data[1]);
    }
    if (argumentCount > 2)
    {
        const int guard = DAT_145a69260;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            DAT_145a69250.type.raw = 0;
            DAT_145a69250.type.id = 0;
            DAT_145a69250.data = 0;
            DAT_145a69260 = guard | 1;
            atexit(QNoneValue_2_destroy_noneVar_2);
        }
        variables[2].SetFrom(DAT_145a69250);
    }
    if (argumentCount > 3)
    {
        const int guard = DAT_145a69260;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            DAT_145a69250.type.raw = 0;
            DAT_145a69250.type.id = 0;
            DAT_145a69250.data = 0;
            DAT_145a69260 = guard | 1;
            atexit(QNoneValue_2_destroy_noneVar_2);
        }
        variables[3].SetFrom(DAT_145a69250);
    }
    if (argumentCount > 4)
    {
        const int guard = DAT_145a69260;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            DAT_145a69250.type.raw = 0;
            DAT_145a69250.type.id = 0;
            DAT_145a69250.data = 0;
            DAT_145a69260 = guard | 1;
            atexit(QNoneValue_2_destroy_noneVar_2);
        }
        variables[4].SetFrom(DAT_145a69250);
    }
    if (argumentCount > 5)
    {
        const int guard = DAT_145a69260;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            DAT_145a69250.type.raw = 0;
            DAT_145a69250.type.id = 0;
            DAT_145a69250.data = 0;
            DAT_145a69260 = guard | 1;
            atexit(QNoneValue_2_destroy_noneVar_2);
        }
        variables[5].SetFrom(DAT_145a69250);
    }
    return true;
}
}   // namespace f4m_141369ea0

// @f4 0x14136a070
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConverter,GameScript::A0x72564e18::EmptyS   bgsgamescriptutils.cpp:282
namespace f4m_14136a080 {
// GameScript_StoryEventArguments_op_call_9: under memory context 0x12, prepares the output, fills it from
// this object's data, then resets output slots 1 to 5 (those below this object's
// count) to the shared empty value. Always returns true.

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave_FUN_14136a080
{
    explicit ContextSave_FUN_14136a080(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct SlotValue
{
    union
    {
        uint64_t raw;            // 00
        uint32_t type;           // 00
    };
    void* data;                  // 08
};

struct SlotOutput
{
    uint8_t pad00[0x08];
    SlotValue* values;           // 08
};

struct SlotSource
{
    uint8_t pad00[0x10];
    void* first;                 // 10
    void* second;                // 18
    uint32_t count;              // 20
};

extern SlotValue DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void QNoneValue_2_destroy_noneVar();
void atexit_f(void (*func)());
void BSTArray_SetSize(SlotOutput* output, uint32_t count);
void GameScript_RefStoryEventArgConverter_ConvertVariable(SlotSource* source, void* first, void* second, SlotValue* values);
void BSScript_Variable_Assign(SlotValue* slot, const SlotValue* value);

inline const SlotValue* EmptySlotValue()
{
    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        DAT_145a69250.raw = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.data = 0;
        atexit_f(QNoneValue_2_destroy_noneVar);
    }
    return &DAT_145a69250;
}

bool GameScript_StoryEventArguments_op_call_9(SlotSource* source, SlotOutput* output)
{
    ContextSave_FUN_14136a080 context(0x12);
    BSTArray_SetSize(output, source->count);
    GameScript_RefStoryEventArgConverter_ConvertVariable(source, source->first, source->second, output->values);
    if (source->count > 1)
    {
        SlotValue* values = output->values;
        BSScript_Variable_Assign(values + 1, EmptySlotValue());
    }
    if (source->count > 2)
    {
        SlotValue* values = output->values;
        BSScript_Variable_Assign(values + 2, EmptySlotValue());
    }
    if (source->count > 3)
    {
        SlotValue* values = output->values;
        BSScript_Variable_Assign(values + 3, EmptySlotValue());
    }
    if (source->count > 4)
    {
        SlotValue* values = output->values;
        BSScript_Variable_Assign(values + 4, EmptySlotValue());
    }
    if (source->count > 5)
    {
        SlotValue* values = output->values;
        BSScript_Variable_Assign(values + 5, EmptySlotValue());
    }
    context.Restore();
    return true;
}
}   // namespace f4m_14136a080

// @f4 0x14136a490
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgConverter,GameScript::A0x72564e18::Locatio   bgsgamescriptutils.cpp:282
namespace f4m_14136a4a0 {
// Thread-local allocation tag (.tls + 0x9c0).  // src: PDB 1.10.155
extern unsigned tls_index;                  // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;

class BGSStoryEvent;
class TESForm;
class BGSLocation;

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
			unsigned __int64 savedValue = uiValue;
			a_other.VarType = savedType;
			unsigned __int64 otherValue = a_other.uiValue;
			a_other.uiValue = savedValue;
			uiValue = otherValue;
		}
	};
}

// BSScrapArray<BSScript::Variable>: the array of script call arguments.  // src: PDB 1.10.155
struct BSScrapArray
{
	void* pScrapHeap;                 // 00  BSScrapArrayAllocator::pScrapHeap
	BSScript::Variable* pBuffer;      // 08  BSScrapArrayAllocator::pBuffer
	unsigned int uiAllocSize;         // 10  BSScrapArrayAllocator::uiAllocSize
	unsigned int padSize;             // 14
	unsigned int iSize;               // 18  BSTArrayBase::iSize
};

extern "C"
{
	extern BSScript::Variable DAT_145a69250;  // QNoneValue's cached none value  // src: PDB 1.10.155
	extern unsigned int DAT_145a69260;        // its one-time init guard  // src: PDB 1.10.155
}

// BSTArray<BSScript::Variable,BSScrapArrayAllocator>::SetSize  // src: PDB 1.10.155
bool BSTArray_SetSize(BSScrapArray* apArgs, unsigned int auiSize);

namespace GameScript
{
	// Converters that pull one argument out of the story event.  // src: PDB 1.10.155
	struct RefStoryEventArgConverter
	{
		unsigned int uiVarIndex;  // 00
	};

	struct FormStoryEventArgConverter
	{
		unsigned int uiVarIndex;  // 00
	};

	struct LocationStoryEventArgConverter
	{
		unsigned int uiVarIndex;  // 00
	};

	struct UIntStoryEventArgConverter
	{
		unsigned int uiVarIndex;  // 00
	};

	struct EmptyStoryEventArgConverter
	{
		unsigned int uiVarIndex;  // 00
	};
}

// BGSStoryEvent::QForm  // src: PDB 1.10.155
TESForm* BGSStoryEvent_QForm(const BGSStoryEvent* apEvent, unsigned int auiIndex);

// BGSStoryEvent::QLocation  // src: PDB 1.10.155
BGSLocation* BGSStoryEvent_QLocation(const BGSStoryEvent* apEvent, unsigned int auiIndex);

// BSScript::Internal::CreateVarFromValue<TESForm>  // src: PDB 1.10.155
void BSScript_Internal_CreateVarFromValue_3(BSScript::Variable* apVar, TESForm* apObject, BSScript::IVirtualMachine* apVM);

// BSScript::Internal::CreateVarFromValue<BGSLocation>  // src: PDB 1.10.155
void BSScript_Internal_CreateVarFromValue_2(BSScript::Variable* apVar, BGSLocation* apObject, BSScript::IVirtualMachine* apVM);

// RefStoryEventArgConverter::ConvertVariable  // src: PDB 1.10.155
void GameScript_RefStoryEventArgConverter_ConvertVariable(
	const GameScript::RefStoryEventArgConverter* apConverter,
	BGSStoryEvent* apEvent,
	BSScript::IVirtualMachine* apVM,
	BSScript::Variable* apDest);

// UIntStoryEventArgConverter::ConvertVariable  // src: PDB 1.10.155
void GameScript_UIntStoryEventArgConverter_ConvertVariable(
	const GameScript::UIntStoryEventArgConverter* apConverter,
	BGSStoryEvent* apEvent,
	BSScript::IVirtualMachine* apVM,
	BSScript::Variable* apDest);

// BSScript::Variable::Cleanup  // src: PDB 1.10.155
void BSScript_Variable_Cleanup(BSScript::Variable* a_var);

// BSScript::Variable::Assign  // src: PDB 1.10.155
void BSScript_Variable_Assign(BSScript::Variable* a_this, BSScript::Variable* a_rhs);

// atexit destructor of the cached none value  // src: PDB 1.10.155
void __cdecl QNoneValue_2_destroy_noneVar_2(void);

// atexit  // src: PDB 1.10.155
int __cdecl atexit_f(void (__cdecl*)(void));

// Saves the thread-local allocation tag on construction.  // src: PDB 1.10.155
struct AllocationTagScope
{
	int saved;
	AllocationTagScope(int tag) : saved(etMemContextS) { etMemContextS = tag; }
};

namespace GameScript
{
	// The story event plus one converter per script argument.  // src: PDB 1.10.155
	class StoryEventArguments
	{
	public:
		RefStoryEventArgConverter Arg1Converter;       // 00
		FormStoryEventArgConverter Arg2Converter;      // 04
		LocationStoryEventArgConverter Arg3Converter;  // 08
		UIntStoryEventArgConverter Arg4Converter;      // 0c
		EmptyStoryEventArgConverter Arg5Converter;     // 10
		EmptyStoryEventArgConverter Arg6Converter;     // 14
		BGSStoryEvent* TheEvent;                       // 18
		BSScript::IVirtualMachine* rVM;                // 20
		unsigned int uiArgCount;                       // 28

		bool operator()(BSScrapArray& arArgs) const;
	};
}

// GameScript::StoryEventArguments::operator()  // src: PC_PDB_2019 0x14136a4a0
bool GameScript::StoryEventArguments::operator()(BSScrapArray& arArgs) const
{
	BSScript::Variable varValue;
	AllocationTagScope scope(18);

	BSTArray_SetSize(&arArgs, uiArgCount);

	GameScript_RefStoryEventArgConverter_ConvertVariable(&Arg1Converter, TheEvent, rVM, arArgs.pBuffer);

	if (uiArgCount > 1)
	{
		BSScript::Variable* pDest = arArgs.pBuffer + 1;
		BSScript::IVirtualMachine* pVM = rVM;
		BSScript_Internal_CreateVarFromValue_3(&varValue, BGSStoryEvent_QForm(TheEvent, Arg2Converter.uiVarIndex), pVM);
		varValue.Swap(*pDest);
		BSScript_Variable_Cleanup(&varValue);
	}

	if (uiArgCount > 2)
	{
		BSScript::Variable* pDest = arArgs.pBuffer + 2;
		BSScript::IVirtualMachine* pVM = rVM;
		BSScript_Internal_CreateVarFromValue_2(&varValue, BGSStoryEvent_QLocation(TheEvent, Arg3Converter.uiVarIndex), pVM);
		varValue.Swap(*pDest);
		BSScript_Variable_Cleanup(&varValue);
	}

	if (uiArgCount > 3)
		GameScript_UIntStoryEventArgConverter_ConvertVariable(&Arg4Converter, TheEvent, rVM, arArgs.pBuffer + 3);

	if (uiArgCount > 4)
	{
		BSScript::Variable* pArgs = arArgs.pBuffer;
		if ((DAT_145a69260 & 1) == 0)
		{
			DAT_145a69260 |= 1;
			DAT_145a69250.VarType.uData.pComplexTypeInfo = nullptr;
			DAT_145a69250.VarType.uData.eRawType = BSScript::TypeInfo::kNone;
			DAT_145a69250.uiValue = 0;
			atexit_f(QNoneValue_2_destroy_noneVar_2);
		}
		BSScript_Variable_Assign(pArgs + 4, &DAT_145a69250);
	}

	if (uiArgCount > 5)
	{
		BSScript::Variable* pArgs = arArgs.pBuffer;
		if ((DAT_145a69260 & 1) == 0)
		{
			DAT_145a69260 |= 1;
			DAT_145a69250.VarType.uData.pComplexTypeInfo = nullptr;
			DAT_145a69250.VarType.uData.eRawType = BSScript::TypeInfo::kNone;
			DAT_145a69250.uiValue = 0;
			atexit_f(QNoneValue_2_destroy_noneVar_2);
		}
		BSScript_Variable_Assign(pArgs + 5, &DAT_145a69250);
	}

	etMemContextS = scope.saved;
	return true;
}
}   // namespace f4m_14136a4a0

// @f4 0x14136acd0
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::UIntStoryEventArgConverter,GameScript::A0x72564e18::EmptySt   bgsgamescriptutils.cpp:282
namespace f4m_14136ace0 {
namespace BSScript
{
class Variable
{
public:
    void SetFrom(const Variable& other) throw() { Assign(other); }

    union
    {
        uint64_t raw;
        uint32_t id;
    } type;
    uint64_t data;

private:
    void Assign(const Variable& other) throw();
};
}

class BSScrapArrayAllocator;

template <class T, class Allocator>
class BSTArray
{
public:
    bool SetSize(unsigned int size) throw();

    void* allocator;
    T* data;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{};

extern __declspec(thread) int etMemContextS;

class StoryEventMemoryContext
{
public:
    explicit StoryEventMemoryContext(int context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    ~StoryEventMemoryContext() { etMemContextS = previous; }

private:
    int previous;
};

extern int DAT_145a69260;
extern BSScript::Variable DAT_145a69250;
void QNoneValue_2_destroy_noneVar_2();
int atexit(void (__cdecl*)(void)) throw();
void* GameScript_RefStoryEventArgConverter_ConvertVariable(const uint32_t*, void*, void*, BSScript::Variable*) throw();
void* GameScript_UIntStoryEventArgConverter_ConvertVariable(const uint32_t*, void*, void*, BSScript::Variable*) throw();

struct RefUIntStoryEventArguments
{
    uint32_t reference;
    uint32_t unsignedValue;
    uint8_t unusedConverters[8];
    void* context;
    void* stringContext;
    unsigned int argumentCount;

    bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;
};

// src: PC_PDB_2019 0x14136ace0 (ref/unsigned specialization of StoryEventArguments::operator())
bool RefUIntStoryEventArguments::operator()(BSScrapArray<BSScript::Variable>& arArgs) const
{
    StoryEventMemoryContext memoryContext(0x12);
    arArgs.SetSize(argumentCount);
    GameScript_RefStoryEventArgConverter_ConvertVariable(&reference, context, stringContext, &arArgs.data[0]);
    if (argumentCount > 1)
    {
        GameScript_UIntStoryEventArgConverter_ConvertVariable(&unsignedValue, context, stringContext, &arArgs.data[1]);
    }
    if (argumentCount > 2)
    {
        const int guard = DAT_145a69260;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            DAT_145a69250.type.raw = 0;
            DAT_145a69250.type.id = 0;
            DAT_145a69250.data = 0;
            DAT_145a69260 = guard | 1;
            atexit(QNoneValue_2_destroy_noneVar_2);
        }
        variables[2].SetFrom(DAT_145a69250);
    }
    if (argumentCount > 3)
    {
        const int guard = DAT_145a69260;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            DAT_145a69250.type.raw = 0;
            DAT_145a69250.type.id = 0;
            DAT_145a69250.data = 0;
            DAT_145a69260 = guard | 1;
            atexit(QNoneValue_2_destroy_noneVar_2);
        }
        variables[3].SetFrom(DAT_145a69250);
    }
    if (argumentCount > 4)
    {
        const int guard = DAT_145a69260;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            DAT_145a69250.type.raw = 0;
            DAT_145a69250.type.id = 0;
            DAT_145a69250.data = 0;
            DAT_145a69260 = guard | 1;
            atexit(QNoneValue_2_destroy_noneVar_2);
        }
        variables[4].SetFrom(DAT_145a69250);
    }
    if (argumentCount > 5)
    {
        const int guard = DAT_145a69260;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            DAT_145a69250.type.raw = 0;
            DAT_145a69250.type.id = 0;
            DAT_145a69250.data = 0;
            DAT_145a69260 = guard | 1;
            atexit(QNoneValue_2_destroy_noneVar_2);
        }
        variables[5].SetFrom(DAT_145a69250);
    }
    return true;
}
}   // namespace f4m_14136ace0

// @f4 0x14136aeb0
// GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::UIntStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConverter,GameScript::A0x72564e18::Empty   bgsgamescriptutils.cpp:282
namespace f4m_14136aec0 {
extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave_FUN_14136aec0
{
	explicit ContextSave_FUN_14136aec0(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct SlotValue
{
	union
	{
		void* data;
		uint32_t count;
	};
	void* extra;
};

struct SlotArray
{
	SlotValue slots[6];
};

struct SlotTarget
{
	void* unk00;
	SlotArray* slots;
};

struct SlotSource
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	uint32_t slotCount;
};

extern SlotValue DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void QNoneValue_2_destroy_noneVar();

void atexit_f(void (*func)());
void BSTArray_SetSize(SlotTarget* target, uint32_t count);
void GameScript_UIntStoryEventArgConverter_ConvertVariable(SlotSource* source, void* a, void* b, SlotArray* slots);
void BSScript_Variable_Assign(SlotValue* dest, const SlotValue* src);

static const SlotValue& EmptySlot()
{
	if (!(DAT_145a69260 & 1))
	{
		DAT_145a69260 |= 1;
		DAT_145a69250.data = 0;
		DAT_145a69250.count = 0;
		DAT_145a69250.extra = 0;
		atexit_f(QNoneValue_2_destroy_noneVar);
	}
	return DAT_145a69250;
}

bool GameScript_StoryEventArguments_op_call_10(SlotSource* source, SlotTarget* target)
{
	ContextSave_FUN_14136aec0 save(0x12);
	BSTArray_SetSize(target, source->slotCount);
	GameScript_UIntStoryEventArgConverter_ConvertVariable(source, source->unk10, source->unk18, target->slots);
	if (source->slotCount > 1)
	{
		SlotArray* slots = target->slots;
		EmptySlot();
		SlotValue* dest = &slots->slots[1];
		BSScript_Variable_Assign(dest, &DAT_145a69250);
	}
	if (source->slotCount > 2)
	{
		SlotArray* slots = target->slots;
		EmptySlot();
		SlotValue* dest = &slots->slots[2];
		BSScript_Variable_Assign(dest, &DAT_145a69250);
	}
	if (source->slotCount > 3)
	{
		SlotArray* slots = target->slots;
		EmptySlot();
		SlotValue* dest = &slots->slots[3];
		BSScript_Variable_Assign(dest, &DAT_145a69250);
	}
	if (source->slotCount > 4)
	{
		SlotArray* slots = target->slots;
		EmptySlot();
		SlotValue* dest = &slots->slots[4];
		BSScript_Variable_Assign(dest, &DAT_145a69250);
	}
	if (source->slotCount > 5)
	{
		SlotArray* slots = target->slots;
		EmptySlot();
		SlotValue* dest = &slots->slots[5];
		BSScript_Variable_Assign(dest, &DAT_145a69250);
	}
	save.Restore();
	return true;
}
}   // namespace f4m_14136aec0

// @f4 0x14136b0c0
// GameScript::`anonymous namespace'::SaveSuspendedScriptArrayFunctor::operator()   bgsgamescriptutils.cpp:56
namespace f4m_14136b0d0 {
bool GameScript_SuspendedScript_Save(void* argument, void* item);

struct Condition {
    uint32_t GameScript_SaveSuspendedScriptArrayFunctor_op_call(void* argument);

    bool enabled;
    void* item;
};

// Re-evaluates the condition: it stays enabled only while it already was and the probe of its item still holds.
// Returns the new state as an integer.
uint32_t Condition::GameScript_SaveSuspendedScriptArrayFunctor_op_call(void* argument)
{
    enabled = enabled && GameScript_SuspendedScript_Save(argument, item);
    return enabled != false;
}
}   // namespace f4m_14136b0d0

// @f4 0x14136b100
// BSScript::Internal::CachedErrorMessageImpl<<lambda_336031ded9834cecd57097a98ff4cd86> >::`scalar deleting destructor'
namespace f4m_14136b110 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_336031de {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_336031de* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_336031de* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_336031de* CachedErrorMessageImpl_336031de::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14136b110

// @f4 0x14136b170
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3f05b2284942471abef61df84649a149> >::`scalar deleting destructor'
namespace f4m_14136b180 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_3f05b228 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_3f05b228* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_3f05b228* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_3f05b228* CachedErrorMessageImpl_3f05b228::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14136b180

// @f4 0x14136b1e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_47dd0e5f5fa3efb6e5469630a358728e> >::`scalar deleting destructor'
namespace f4m_14136b1f0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_4ae70dc3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_4ae70dc3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_4ae70dc3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_4ae70dc3* CachedErrorMessageImpl_4ae70dc3::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14136b1f0

// @f4 0x14136b250
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6a687ddff64d23766f697065ce3dd808> >::`scalar deleting destructor'
namespace f4m_14136b260 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_7294799d {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_7294799d* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_7294799d* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_7294799d* CachedErrorMessageImpl_7294799d::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14136b260

// @f4 0x14136b2c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7695dc88136222716e6de19e7a92eb2b> >::`scalar deleting destructor'
namespace f4m_14136b2d0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_b3124df4 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_b3124df4* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_b3124df4* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_b3124df4* CachedErrorMessageImpl_b3124df4::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14136b2d0

// @f4 0x14136b330
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b3124df4a3043de82c08effc2d80eb75> >::`scalar deleting destructor'
namespace f4m_14136b340 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_d523c09a {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_d523c09a* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_d523c09a* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_d523c09a* CachedErrorMessageImpl_d523c09a::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14136b340

// @f4 0x14136b3a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f3c87ebe0566c6df070d3885a80e5cdb> >::`scalar deleting destructor'
namespace f4m_14136b3b0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_d889a3e5 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_d889a3e5* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_d889a3e5* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_d889a3e5* CachedErrorMessageImpl_d889a3e5::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14136b3b0

// @f4 0x14136b410
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::FormStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConve
namespace f4m_14136b420 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14136b420

// @f4 0x14136b460
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::KeywordStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventAr
namespace f4m_14136b470 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

namespace BSScript
{
class Variable;
}

template <class T>
class BSScrapArray;

// The stored callable of a std::function<bool(BSScrapArray<BSScript::Variable>&)> that lives on the game heap.
class StoryEventArgumentsCallback : public std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>
{
public:
    StoryEventArgumentsCallback* std_Func_impl_scalar_deleting_destructor_2(uint32_t flags);
};

// Deleting destructor: tears down to the std::function base and frees the object when asked to.
StoryEventArgumentsCallback* StoryEventArgumentsCallback::std_Func_impl_scalar_deleting_destructor_2(uint32_t flags)
{
    this->std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>::~_Func_base();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_14136b470

// @f4 0x14136b4b0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgC
namespace f4m_14136b4c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14136b4c0

// @f4 0x14136b500
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgCo
namespace f4m_14136b510 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_4(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14136b510

// @f4 0x14136b550
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgCo
namespace f4m_14136b560 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_5(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14136b560

// @f4 0x14136b5a0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgCon
namespace f4m_14136b5b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_6(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14136b5b0

// @f4 0x14136b5f0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgCon
namespace f4m_14136b600 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_7(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14136b600

// @f4 0x14136b640
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte
namespace f4m_14136b650 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_8(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14136b650

// @f4 0x14136b690
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte
namespace f4m_14136b6a0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142ca2068[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ScriptArrayCallable
{
    const void* const* dispatch;
    ScriptArrayCallable* std_Func_impl_scalar_deleting_destructor_9(uint32_t flags);
};

ScriptArrayCallable* ScriptArrayCallable::std_Func_impl_scalar_deleting_destructor_9(uint32_t flags)
{
    dispatch = DAT_142ca2068;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14136b6a0

// @f4 0x14136b6e0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte
namespace f4m_14136b6f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_10(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14136b6f0

// @f4 0x14136b730
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte
namespace f4m_14136b740 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_11(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14136b740

// @f4 0x14136b780
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte
namespace f4m_14136b790 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_12(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14136b790

// @f4 0x14136b7d0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte
namespace f4m_14136b7e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_13(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14136b7e0

// @f4 0x14136b820
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte
namespace f4m_14136b830 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_14(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14136b830

// @f4 0x14136b870
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte
namespace f4m_14136b880 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_15(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14136b880

// @f4 0x14136b8c0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte
namespace f4m_14136b8d0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

namespace BSScript
{
    class Variable;
}

template <class T>
class BSScrapArray;

// The stored callable of a std::function<bool(BSScrapArray<BSScript::Variable>&)> that lives on the game heap.
class ScriptArgumentsCallback : public std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>
{
public:
    ScriptArgumentsCallback* std_Func_impl_scalar_deleting_destructor_16(uint32_t flags);
};

// Deleting destructor: tears down to the std::function base and frees the object when asked to.
ScriptArgumentsCallback* ScriptArgumentsCallback::std_Func_impl_scalar_deleting_destructor_16(uint32_t flags)
{
    this->std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>::~_Func_base();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_14136b8d0

// @f4 0x14136b910
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte
namespace f4m_14136b920 {
extern char DAT_142ca2068;                 // ??_7?$_Func_base@_NAEAV?$BSScrapArray@VVariable@BSScript@@@@...@@std@@6B@
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls14136b920 {
public:
    void* vtbl;             // +0x00

    Cls14136b920* std_Func_impl_scalar_deleting_destructor_17(uint32_t flags);
};

Cls14136b920* Cls14136b920::std_Func_impl_scalar_deleting_destructor_17(uint32_t flags)
{
    vtbl = &DAT_142ca2068;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_14136b920

// @f4 0x14136b960
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::BoolStoryEventArgConvert
namespace f4m_14136b970 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_18(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14136b970

// @f4 0x14136b9b0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConver
namespace f4m_14136b9c0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

namespace BSScript
{
    class Variable;
}

template <class T>
class BSScrapArray;

// The stored callable of a std::function<bool(BSScrapArray<BSScript::Variable>&)> that lives on the game heap.
class ScriptArgumentsCallback : public std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>
{
public:
    ScriptArgumentsCallback* std_Func_impl_scalar_deleting_destructor_19(uint32_t flags);
};

// Deleting destructor: tears down to the std::function base and frees the object when asked to.
ScriptArgumentsCallback* ScriptArgumentsCallback::std_Func_impl_scalar_deleting_destructor_19(uint32_t flags)
{
    this->std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>::~_Func_base();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_14136b9c0

// @f4 0x14136ba00
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgConvert
namespace f4m_14136ba10 {
namespace BSScript
{
    class Variable;
}

template <class T>
class BSScrapArray;

typedef std::_Func_base<bool, BSScrapArray<BSScript::Variable>&> StoryEventCallable;

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

StoryEventCallable* std_Func_impl_scalar_deleting_destructor_20(StoryEventCallable* callable, uint32_t destructionFlags)
{
    callable->StoryEventCallable::~StoryEventCallable();
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, callable, false);
    }
    return callable;
}
}   // namespace f4m_14136ba10

// @f4 0x14136ba50
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgConvert
namespace f4m_14136ba60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_21(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14136ba60

// @f4 0x14136baa0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgCon
namespace f4m_14136bab0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142ca2068[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink14136bab0 {
    const void* const* vftable;

    EventSink14136bab0* std_Func_impl_scalar_deleting_destructor_22(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14136bab0* EventSink14136bab0::std_Func_impl_scalar_deleting_destructor_22(uint32_t flags)
{
    vftable = DAT_142ca2068;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14136bab0

// @f4 0x14136baf0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgCon
namespace f4m_14136bb00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_23(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14136bb00

// @f4 0x14136bb40
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgCon
namespace f4m_14136bb50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_24(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14136bb50

// @f4 0x14136bb90
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::UIntStoryEventArgConvert
namespace f4m_14136bba0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142ca2068[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink14136bba0 {
    const void* const* vftable;

    EventSink14136bba0* std_Func_impl_scalar_deleting_destructor_25(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14136bba0* EventSink14136bba0::std_Func_impl_scalar_deleting_destructor_25(uint32_t flags)
{
    vftable = DAT_142ca2068;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14136bba0

// @f4 0x14136bbe0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::UIntStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConve
namespace f4m_14136bbf0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142ca2068[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ScriptCallback
{
    const void* const* dispatch;
    ScriptCallback* std_Func_impl_scalar_deleting_destructor_26(uint32_t deletionFlags);
};

ScriptCallback* ScriptCallback::std_Func_impl_scalar_deleting_destructor_26(uint32_t deletionFlags)
{
    dispatch = DAT_142ca2068;
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14136bbf0

// @f4 0x14136bc30
// BSTArray<GameScript::SuspendedScript,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14136bc40 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_8;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Type3_8* p8;
};

struct Elem2_0
{
	unsigned int u0;
	char pad04[0x4];
	Type3_8* p8;
};

struct Type3_8
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int BSTArray_Add(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = apArg1->u0;
	v1->p8 = apArg1->p8;
	Type3_8* v2 = (Type3_8*)apArg1->p8;
	if (v2)
	{
	_InterlockedIncrement(&v2->u8);
	}
	}
	}
	return r0;
}
}   // namespace f4m_14136bc40

// @f4 0x14136bd50
// GameScript::`anonymous namespace'::EmptyStoryEventArgConverter::ConvertVariable   bgsgamescriptutils.cpp:84
namespace f4m_14136bd60 {
// GameScript_EmptyStoryEventArgConverter_ConvertVariable: script native returning "none": hands a shared empty script variable (created
// on first use and destroyed at exit) to the result.

struct EmptyVariable
{
    union
    {
        unsigned long long type;
        unsigned int typeLow;
    };
    unsigned long long value;
};

extern unsigned int DAT_145a69260;
extern EmptyVariable DAT_145a69250;
void QNoneValue_2_destroy_noneVar();
int atexit_f(void (*a_function)());

struct VariableResult;

void BSScript_Variable_Assign(VariableResult* a_result, const EmptyVariable* a_value);

void GameScript_EmptyStoryEventArgConverter_ConvertVariable(void* a_vm, unsigned int a_stackID, void* a_unused, VariableResult* a_result)
{
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.type = 0;
        DAT_145a69250.typeLow = 0;
        DAT_145a69250.value = 0;
        atexit_f(QNoneValue_2_destroy_noneVar);
    }
    BSScript_Variable_Assign(a_result, &DAT_145a69250);
}
}   // namespace f4m_14136bd60

// @f4 0x14136bdb0
// GameScript::`anonymous namespace'::FormStoryEventArgConverter::ConvertVariable   bgsgamescriptutils.cpp:136
namespace f4m_14136bdc0 {
// The two type names below are the ones the binary's own symbol map uses in the call's mangled name,
// and the call is reproduced with that name so it binds to its original address.

struct _14135c860_Variable
{
    void* first;
    void* second;
};

struct _14135c860_VM;

struct _14136bdc0_Context
{
    uint32_t type;
};

void* BGSStoryEvent_QForm(void* object, uint32_t type);
_14135c860_Variable* BindScriptObject_14135c860(_14135c860_Variable* variable, void* object, _14135c860_VM* vm);
void BSScript_Variable_Cleanup(_14135c860_Variable* variable);

// Exchanges the two words of each variable.
static inline void SwapVariable(_14135c860_Variable& left, _14135c860_Variable& right)
{
    void* first = left.first;
    left.first = right.first;
    right.first = first;

    void* second = right.second;
    right.second = left.second;
    left.second = second;
}

void GameScript_FormStoryEventArgConverter_ConvertVariable(_14136bdc0_Context* context, void* object, _14135c860_VM* vm, _14135c860_Variable* result)
{
    _14135c860_Variable value;
    BindScriptObject_14135c860(&value, BGSStoryEvent_QForm(object, context->type), vm);
    SwapVariable(*result, value);
    BSScript_Variable_Cleanup(&value);
}
}   // namespace f4m_14136bdc0

// @f4 0x14136be90
// GameScript::`anonymous namespace'::LocationStoryEventArgConverter::ConvertVariable   bgsgamescriptutils.cpp:152
namespace f4m_14136bea0 {
class TESForm;
class BGSLocation;

class BGSStoryEvent
{
public:
    TESForm* QForm(uint32_t auiIndex) const;

    uint32_t uiID;                  // 0x00
    uint32_t uiIndex;               // 0x04
    uint64_t MemberArray[6];        // 0x08
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        uint64_t uiRawType;
    };

    class Variable
    {
    public:
        Variable() throw() {}
        ~Variable() throw() { Cleanup(); }

        void Swap(Variable& arOther) throw()
        {
            std::swap(VarType, arOther.VarType);
            std::swap(uiValue, arOther.uiValue);
        }

    private:
        void Cleanup();

    public:
        TypeInfo VarType;           // 0x00
        uint64_t uiValue;           // 0x08
    };
}

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable BSScript_Internal_CreateVarFromValue_2(TESForm* apValue, BSScript::IVirtualMachine& arVM) throw();

struct LocationStoryEventArgConverter_14136bea0
{
    uint32_t uiIndex;

    void GameScript_LocationStoryEventArgConverter_ConvertVariable(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVariable) const;
};

// GameScript::`anonymous namespace'::LocationStoryEventArgConverter::ConvertVariable (PC_PDB_2019 0x14136bea0)
void LocationStoryEventArgConverter_14136bea0::GameScript_LocationStoryEventArgConverter_ConvertVariable(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVariable) const
{
    BSScript::Variable var(BSScript_Internal_CreateVarFromValue_2(aEvent.QForm(uiIndex), arVM));
    var.Swap(arVariable);
}
}   // namespace f4m_14136bea0

// @f4 0x14136c090
// BSScript::TypeTraits<BGSKeyword const *>::CreateVarFromValue   bsscripttypetraitsobject.inl:433
namespace f4m_14136c0a0 {
void BSScript_Internal_CreateVarFromValue_4(void* apThis);

void* BSScript_TypeTraits_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_4(apThis);
	return apThis;
}
}   // namespace f4m_14136c0a0

// @f4 0x14136c0c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_336031ded9834cecd57097a98ff4cd86> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14136c0d0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_336031de_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_336031de_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_14136c0d0

// @f4 0x14136c140
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3f05b2284942471abef61df84649a149> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14136c150 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_3f05b228_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_2(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_3f05b228_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_14136c150

// @f4 0x14136c1c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_47dd0e5f5fa3efb6e5469630a358728e> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14136c1d0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_6a687ddf_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_3(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_6a687ddf_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_14136c1d0

// @f4 0x14136c240
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6a687ddff64d23766f697065ce3dd808> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14136c250 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_47dd0e5f_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_4(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_47dd0e5f_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_14136c250

// @f4 0x14136c2c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7695dc88136222716e6de19e7a92eb2b> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14136c3a0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_7695dc88_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_5(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_7695dc88_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_14136c3a0

// @f4 0x14136c340
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b3124df4a3043de82c08effc2d80eb75> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14136c2d0 {
void BSFixedString_dtor(void* apString) throw();  // BSFixedString destructor

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() { BSFixedString_dtor(this); }

    BSFixedString& operator=(const char* apString);
    BSFixedString& operator=(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    const char* pData;
};

class FixedLengthMemoryManagementPol
{
};

template <class T, unsigned int SIZE, class POLICY>
class BSStringT
{
public:
    BSStringT() : pString(0), uiLength(0) {}
    int SPrintF(const char* apFormat, ...);
    const char* c_str() const { return pString ? pString : ""; }

    char cBuffer[SIZE];
    char* pString;
    unsigned int uiLength;
};

typedef BSStringT<char, 1024, FixedLengthMemoryManagementPol> ErrorText;

struct QuestTrackingErrorFunctor
{
    static void Print(BSFixedString& arMessage, const char* apTypeName)
    {
        ErrorText message;
        message.SPrintF("Cannot convert \"%s\" to a form for quest tracking - no quest will be tracked", apTypeName);
        arMessage = message.c_str();
    }

    void operator()(BSFixedString& arMessage) const { Print(arMessage, *ppTypeName); }

    const char* const* ppTypeName;
};

class __declspec(novtable) ICachedErrorMessage
{
public:
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const;
};

class CachedQuestTrackingErrorMessage : public ICachedErrorMessage
{
public:
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    QuestTrackingErrorFunctor functor;
    mutable BSFixedString sCachedMessage;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
void QEmptyString_2_destroy_empty_2();
extern "C" int atexit(void (*apFunc)());

// src: PC_PDB_2019 0x14136c2d0 (GetErrorMsg specialization for the quest-tracking lambda)
void CachedQuestTrackingErrorMessage::GetErrorMsg(BSFixedString& arMessage) const
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString("");
        atexit(QEmptyString_2_destroy_empty_2);
    }
    if (sCachedMessage == DAT_1458d4170) {
        functor(sCachedMessage);
    }
    arMessage = sCachedMessage;
}
}   // namespace f4m_14136c2d0

// @f4 0x14136c410
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f3c87ebe0566c6df070d3885a80e5cdb> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14136c420 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_f3c87ebe_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_6(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_f3c87ebe_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_14136c420

// @f4 0x14136c560
// BSScript::TypeTraits<BGSKeyword const *>::QTypeInfo   bsscripttypetraitsobject.inl:371
namespace f4m_14136c570 {
extern "C" uint64_t* BSScript_TypeInfo_ctor(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_QTypeInfo(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 4, &p)) {
        src = BSScript_TypeInfo_ctor(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_14136c570

// @f4 0x14136c5e0
// BSStringT<char,520,FixedLengthMemoryManagementPol>::SPrintF   bsstring.h:813
namespace f4m_14136c5f0 {
void BSStringT_VSPrintF(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of BSStringT_VSPrintF: it packs its arguments into a va_list and forwards them).
void BSStringT_SPrintF_2(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    BSStringT_VSPrintF(target, format, args);
    va_end(args);
}
}   // namespace f4m_14136c5f0

// @f4 0x14136c610
// BSStringT<char,520,FixedLengthMemoryManagementPol>::Set   bsstring.h:717
namespace f4m_14136c620 {
struct _14136c620_StaticString {
    char buf[0x208];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set_14136c620(const char* src, size_t maxLen);
};


bool _14136c620_StaticString::Set_14136c620(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x208;
        if (maxLen > 0x208) {
            maxLen = 0x208;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace f4m_14136c620

// @f4 0x14136c770
// BSStringT<char,520,FixedLengthMemoryManagementPol>::VSPrintF   bsstring.h:779
namespace f4m_14136c780 {
struct _14136c780_BSString {
    uint8_t inlineBuf[0x208];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Formats into a stack buffer, truncating oversized format strings, and assigns into inline or heap storage.
    // src: reasoned name
    int Format_14136c780(char* fmt, va_list args);
};

int _14136c780_BSString::Format_14136c780(char* fmt, va_list args) {
    char buf[0x1000];
    if (strlen(fmt) > 0x1000) {
        fmt[0xfff] = '\0';
    }
    int r = vsprintf_s(buf, 0x1000, fmt, args);
    size_t slen = strlen(buf);
    size_t needed = slen + 1;
    if (needed > cap) {
        size_t target = 0x208;
        data = (char*)this;
        cap = (uint16_t)target;
        if (needed > target) {
            needed = target;
        }
    }
    if (needed <= slen) {
        slen = needed - 1;
    }
    if (data) {
        if (cap >= 1) {
            size_t dstSize = (cap < slen) ? cap : slen;
            if (buf + slen > data && data + dstSize > buf) {
                memmove_s(data, dstSize, buf, slen);
            } else {
                memcpy_s(data, dstSize, buf, slen);
            }
            data[slen] = '\0';
            len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
        } else {
            len = 0;
        }
    }
    return r;
}
}   // namespace f4m_14136c780

// @f4 0x14136c8a0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::FormStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConve   functional:239
namespace f4m_14136c8b0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91d28[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	Gap<12> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91d28), kCallable(a) {}
};

void* std_Func_impl_Copy(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136c8b0

// @f4 0x14136c930
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::KeywordStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventAr   functional:239
namespace f4m_14136c940 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91b68[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	int f4;
	int f8;
	int fc;
	int f10;
	int f14;
	void* f18;
	void* f20;
	int f28;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), fc(o.fc), f10(o.f10), f14(o.f14), f18(o.f18), f20(o.f20), f28(o.f28) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91b68), kCallable(a) {}
};

void* std_Func_impl_Copy_2(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136c940

// @f4 0x14136c9e0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgC   functional:239
namespace f4m_14136c9f0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91b28[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	Gap<12> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91b28), kCallable(a) {}
};

void* std_Func_impl_Copy_3(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136c9f0

// @f4 0x14136ca70
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgCo   functional:239
namespace f4m_14136ca80 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91f68[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(DAT_142d91f68), kCallable(a) {}
};

void* std_Func_impl_Copy_4(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136ca80

// @f4 0x14136cb00
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgCo   functional:239
namespace f4m_14136cb10 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91f28[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(DAT_142d91f28), kCallable(a) {}
};

void* std_Func_impl_Copy_5(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136cb10

// @f4 0x14136cba0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgCon   functional:239
namespace f4m_14136cbb0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91ba8[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	int f4;
	int f8;
	void* f10;
	void* f18;
	int f20;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), f10(o.f10), f18(o.f18), f20(o.f20) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91ba8), kCallable(a) {}
};

void* std_Func_impl_Copy_6(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136cbb0

// @f4 0x14136cc40
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgCon   functional:239
namespace f4m_14136cc50 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91be8[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	int f4;
	Gap<8> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91be8), kCallable(a) {}
};

void* std_Func_impl_Copy_7(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136cc50

// @f4 0x14136ccd0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136cce0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91ca8[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	int f4;
	Gap<8> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91ca8), kCallable(a) {}
};

void* std_Func_impl_Copy_8(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136cce0

// @f4 0x14136cd60
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136cd70 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91fa8[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	int f4;
	int f8;
	int fc;
	int f10;
	void* f18;
	void* f20;
	int f28;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), fc(o.fc), f10(o.f10), f18(o.f18), f20(o.f20), f28(o.f28) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91fa8), kCallable(a) {}
};

void* std_Func_impl_Copy_9(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136cd70

// @f4 0x14136ce00
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136ce10 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91ea8[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(DAT_142d91ea8), kCallable(a) {}
};

void* std_Func_impl_Copy_10(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136ce10

// @f4 0x14136cea0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136ceb0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d92068[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(DAT_142d92068), kCallable(a) {}
};

void* std_Func_impl_Copy_11(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136ceb0

// @f4 0x14136cf40
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136cf50 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91d68[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	int f4;
	int f8;
	void* f10;
	void* f18;
	int f20;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), f10(o.f10), f18(o.f18), f20(o.f20) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91d68), kCallable(a) {}
};

void* std_Func_impl_Copy_12(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136cf50

// @f4 0x14136cfe0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136cff0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91fe8[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(DAT_142d91fe8), kCallable(a) {}
};

void* std_Func_impl_Copy_13(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136cff0

// @f4 0x14136d720
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::UIntStoryEventArgConvert   functional:239
namespace f4m_14136d730 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct StoryEventScrapAllocator {
    StoryEventScrapAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// vtable of std::_Func_impl<_Callable_obj<GameScript::StoryEventArguments<Ref, UInt, Empty, Empty, Empty, Empty>>,
// BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d91e68;

// GameScript::StoryEventArguments<Ref, UInt, Empty...>, the callable the function object holds.
struct RefUIntStoryEventArguments {
    uint32_t eventType;
    uint32_t refHandle;
    uint64_t emptyConverters;
    void* vm;
    void* questObject;
    uint32_t value;
};

struct RefUIntStoryEventFuncImpl {
    const void* vtable;
    RefUIntStoryEventArguments callable;
    StoryEventScrapAllocator allocator;

    RefUIntStoryEventFuncImpl* _Copy(void* where) const;
};

// src: RTTI (std::_Func_impl<_Callable_obj<GameScript::StoryEventArguments<...>>, ...>::_Copy): clones the callable
// into the given storage or a new block from the thread's scrap heap
RefUIntStoryEventFuncImpl* RefUIntStoryEventFuncImpl::_Copy(void* where) const
{
    StoryEventScrapAllocator allocator;
    RefUIntStoryEventFuncImpl* copy = static_cast<RefUIntStoryEventFuncImpl*>(where);
    if (!copy) {
        copy = static_cast<RefUIntStoryEventFuncImpl*>(allocator.allocate(sizeof(RefUIntStoryEventFuncImpl)));
    }
    if (copy) {
        copy->vtable = &DAT_142d91e68;
        copy->callable.eventType = this->callable.eventType;
        copy->callable.refHandle = this->callable.refHandle;
        copy->callable.vm = this->callable.vm;
        copy->callable.questObject = this->callable.questObject;
        copy->callable.value = this->callable.value;
    }
    return copy;
}
}   // namespace f4m_14136d730

// @f4 0x14136d840
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::FormStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConve   functional:239
namespace f4m_14136d850 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct FormStoryEventArgumentsFuncImpl
{
    virtual FormStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual FormStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~FormStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void FormStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136d850

// @f4 0x14136d8a0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::KeywordStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventAr   functional:239
namespace f4m_14136d8b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct KeywordStoryEventArgumentsFuncImpl
{
    virtual KeywordStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual KeywordStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~KeywordStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void KeywordStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136d8b0

// @f4 0x14136d900
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgC   functional:239
namespace f4m_14136d910 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_GetThreadScrapHeap(void* heap);
void ScrapHeap_Deallocate(void* block, void* object);

struct FunctionImpl {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Destroy(bool freeMemory);
};

// Destroys the object through its virtual destructor slot, then, when asked, returns its memory to the heap.
void std_Func_impl_Delete_this(FunctionImpl* object, bool freeMemory)
{
    object->Destroy(false);

    if (freeMemory)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), object);
    }
}
}   // namespace f4m_14136d910

// @f4 0x14136d960
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgCo   functional:239
namespace f4m_14136d970 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct LocationFormStoryEventArgumentsFuncImpl
{
    virtual LocationFormStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual LocationFormStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~LocationFormStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void LocationFormStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136d970

// @f4 0x14136d9c0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgCo   functional:239
namespace f4m_14136d9d0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<LocationStoryEventArgConverter, FormStoryEventArgConverter, UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct LocationFormUIntUIntStoryEventArgumentsFuncImpl
{
    virtual LocationFormUIntUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual LocationFormUIntUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~LocationFormUIntUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void LocationFormUIntUIntStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136d9d0

// @f4 0x14136da20
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgCon   functional:239
namespace f4m_14136da30 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<LocationStoryEventArgConverter, RefStoryEventArgConverter, RefStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct LocationRefRefStoryEventArgumentsFuncImpl
{
    virtual LocationRefRefStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual LocationRefRefStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~LocationRefRefStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void LocationRefRefStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136da30

// @f4 0x14136da80
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgCon   functional:239
namespace f4m_14136da90 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<LocationStoryEventArgConverter, RefStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct LocationRefStoryEventArgumentsFuncImpl
{
    virtual LocationRefStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual LocationRefStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~LocationRefStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void LocationRefStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136da90

// @f4 0x14136dae0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136daf0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefRefStoryEventArgumentsFuncImpl
{
    virtual RefRefStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefRefStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136daf0

// @f4 0x14136db40
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136db50 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, FormStoryEventArgConverter, UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefRefFormUIntUIntStoryEventArgumentsFuncImpl
{
    virtual RefRefFormUIntUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefFormUIntUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefFormUIntUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefRefFormUIntUIntStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136db50

// @f4 0x14136dba0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136dbb0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, FormStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefRefFormUIntStoryEventArgumentsFuncImpl
{
    virtual RefRefFormUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefFormUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefFormUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefRefFormUIntStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136dbb0

// @f4 0x14136dc00
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136dc10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, BoolStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefRefLocationBoolStoryEventArgumentsFuncImpl
{
    virtual RefRefLocationBoolStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefLocationBoolStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefLocationBoolStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefRefLocationBoolStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136dc10

// @f4 0x14136dc60
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136dc70 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefRefLocationStoryEventArgumentsFuncImpl
{
    virtual RefRefLocationStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefLocationStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefLocationStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefRefLocationStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136dc70

// @f4 0x14136dcc0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136dcd0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefRefLocationFormStoryEventArgumentsFuncImpl
{
    virtual RefRefLocationFormStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefLocationFormStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefLocationFormStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefRefLocationFormStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136dcd0

// @f4 0x14136dd20
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136dd30 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, FormStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefRefLocationFormUIntStoryEventArgumentsFuncImpl
{
    virtual RefRefLocationFormUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefLocationFormUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefLocationFormUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefRefLocationFormUIntStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136dd30

// @f4 0x14136dd80
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136dd90 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefRefLocationUIntUIntStoryEventArgumentsFuncImpl
{
    virtual RefRefLocationUIntUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefLocationUIntUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefLocationUIntUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefRefLocationUIntUIntStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136dd90

// @f4 0x14136dde0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136ddf0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefRefLocationUIntStoryEventArgumentsFuncImpl
{
    virtual RefRefLocationUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefLocationUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefLocationUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefRefLocationUIntStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136ddf0

// @f4 0x14136de40
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136de50 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefRefUIntUIntStoryEventArgumentsFuncImpl
{
    virtual RefRefUIntUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefUIntUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefUIntUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefRefUIntUIntStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136de50

// @f4 0x14136dea0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::BoolStoryEventArgConvert   functional:239
namespace f4m_14136deb0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, BoolStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefBoolStoryEventArgumentsFuncImpl
{
    virtual RefBoolStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefBoolStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefBoolStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefBoolStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136deb0

// @f4 0x14136df00
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConver   functional:239
namespace f4m_14136df10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefStoryEventArgumentsFuncImpl
{
    virtual RefStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136df10

// @f4 0x14136df60
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgConvert   functional:239
namespace f4m_14136df70 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefFormStoryEventArgumentsFuncImpl
{
    virtual RefFormStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefFormStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefFormStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefFormStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136df70

// @f4 0x14136dfc0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgConvert   functional:239
namespace f4m_14136dfd0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, FormStoryEventArgConverter, LocationStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefFormLocationUIntStoryEventArgumentsFuncImpl
{
    virtual RefFormLocationUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefFormLocationUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefFormLocationUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefFormLocationUIntStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136dfd0

// @f4 0x14136e020
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgCon   functional:239
namespace f4m_14136e030 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefLocationLocationStoryEventArgumentsFuncImpl
{
    virtual RefLocationLocationStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefLocationLocationStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefLocationLocationStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefLocationLocationStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136e030

// @f4 0x14136e080
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgCon   functional:239
namespace f4m_14136e090 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefLocationStoryEventArgumentsFuncImpl
{
    virtual RefLocationStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefLocationStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefLocationStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefLocationStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136e090

// @f4 0x14136e0e0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgCon   functional:239
namespace f4m_14136e0f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefLocationFormStoryEventArgumentsFuncImpl
{
    virtual RefLocationFormStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefLocationFormStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefLocationFormStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefLocationFormStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136e0f0

// @f4 0x14136e140
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::UIntStoryEventArgConvert   functional:239
namespace f4m_14136e150 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct RefUIntStoryEventArgumentsFuncImpl
{
    virtual RefUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefUIntStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136e150

// @f4 0x14136e1a0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::UIntStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConve   functional:239
namespace f4m_14136e1b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct UIntStoryEventArgumentsFuncImpl
{
    virtual UIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual UIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~UIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void UIntStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136e1b0

// @f4 0x14136e200
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::FormStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConve   functional:239
namespace f4m_14136e210 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_11(void*);

void std_Func_impl_Do_call(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_11(&apArg1->m8);
}
}   // namespace f4m_14136e210

// @f4 0x14136e210
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::KeywordStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventAr   functional:239
namespace f4m_14136e220 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_12(void*);

void std_Func_impl_Do_call_2(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_12(&apArg1->m8);
}
}   // namespace f4m_14136e220

// @f4 0x14136e220
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgC   functional:239
namespace f4m_14136e230 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_13(void*);

void std_Func_impl_Do_call_3(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_13(&apArg1->m8);
}
}   // namespace f4m_14136e230

// @f4 0x14136e230
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgCo   functional:239
namespace f4m_14136e240 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_14(void*);

void std_Func_impl_Do_call_4(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_14(&apArg1->m8);
}
}   // namespace f4m_14136e240

// @f4 0x14136e240
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgCo   functional:239
namespace f4m_14136e250 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_15(void*);

void std_Func_impl_Do_call_5(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_15(&apArg1->m8);
}
}   // namespace f4m_14136e250

// @f4 0x14136e250
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgCon   functional:239
namespace f4m_14136e260 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_16(void*);

void std_Func_impl_Do_call_6(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_16(&apArg1->m8);
}
}   // namespace f4m_14136e260

// @f4 0x14136e260
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgCon   functional:239
namespace f4m_14136e270 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_17(void*);

void std_Func_impl_Do_call_7(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_17(&apArg1->m8);
}
}   // namespace f4m_14136e270

// @f4 0x14136e270
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136e280 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call(void*);

void std_Func_impl_Do_call_8(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call(&apArg1->m8);
}
}   // namespace f4m_14136e280

// @f4 0x14136e280
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136e290 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_2(void*);

void std_Func_impl_Do_call_9(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_2(&apArg1->m8);
}
}   // namespace f4m_14136e290

// @f4 0x14136e290
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136e2a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_3(void*);

void std_Func_impl_Do_call_10(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_3(&apArg1->m8);
}
}   // namespace f4m_14136e2a0

// @f4 0x14136e2a0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136e2b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_4(void*);

void std_Func_impl_Do_call_11(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_4(&apArg1->m8);
}
}   // namespace f4m_14136e2b0

// @f4 0x14136e2b0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136e2c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_18(void*);

void std_Func_impl_Do_call_12(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_18(&apArg1->m8);
}
}   // namespace f4m_14136e2c0

// @f4 0x14136e2c0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136e2d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_5(void*);

void std_Func_impl_Do_call_13(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_5(&apArg1->m8);
}
}   // namespace f4m_14136e2d0

// @f4 0x14136e2d0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136e2e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_6(void*);

void std_Func_impl_Do_call_14(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_6(&apArg1->m8);
}
}   // namespace f4m_14136e2e0

// @f4 0x14136e2e0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136e2f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_7(void*);

void std_Func_impl_Do_call_15(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_7(&apArg1->m8);
}
}   // namespace f4m_14136e2f0

// @f4 0x14136e2f0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136e300 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_8(void*);

void std_Func_impl_Do_call_16(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_8(&apArg1->m8);
}
}   // namespace f4m_14136e300

// @f4 0x14136e300
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136e310 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_19(void*);

void std_Func_impl_Do_call_17(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_19(&apArg1->m8);
}
}   // namespace f4m_14136e310

// @f4 0x14136e310
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::BoolStoryEventArgConvert   functional:239
namespace f4m_14136e320 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_20(void*);

void std_Func_impl_Do_call_18(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_20(&apArg1->m8);
}
}   // namespace f4m_14136e320

// @f4 0x14136e320
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConver   functional:239
namespace f4m_14136e330 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_9(void*);

void std_Func_impl_Do_call_19(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_9(&apArg1->m8);
}
}   // namespace f4m_14136e330

// @f4 0x14136e330
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgConvert   functional:239
namespace f4m_14136e340 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_21(void*);

void std_Func_impl_Do_call_20(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_21(&apArg1->m8);
}
}   // namespace f4m_14136e340

// @f4 0x14136e340
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgConvert   functional:239
namespace f4m_14136e350 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_22(void*);

void std_Func_impl_Do_call_21(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_22(&apArg1->m8);
}
}   // namespace f4m_14136e350

// @f4 0x14136e350
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgCon   functional:239
namespace f4m_14136e360 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_23(void*);

void std_Func_impl_Do_call_22(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_23(&apArg1->m8);
}
}   // namespace f4m_14136e360

// @f4 0x14136e360
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgCon   functional:239
namespace f4m_14136e370 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_24(void*);

void std_Func_impl_Do_call_23(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_24(&apArg1->m8);
}
}   // namespace f4m_14136e370

// @f4 0x14136e370
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgCon   functional:239
namespace f4m_14136e380 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_25(void*);

void std_Func_impl_Do_call_24(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_25(&apArg1->m8);
}
}   // namespace f4m_14136e380

// @f4 0x14136e380
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::UIntStoryEventArgConvert   functional:239
namespace f4m_14136e390 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_26(void*);

void std_Func_impl_Do_call_25(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_26(&apArg1->m8);
}
}   // namespace f4m_14136e390

// @f4 0x14136e390
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::UIntStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConve   functional:239
namespace f4m_14136e3a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_op_call_10(void*);

void std_Func_impl_Do_call_26(Object* apArg1)
{
    GameScript_StoryEventArguments_op_call_10(&apArg1->m8);
}
}   // namespace f4m_14136e3a0

// @f4 0x14136e3a0
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::FormStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConverter,GameScript   xrefwrap:326
namespace f4m_14136e3b0 {
void* std_Callable_base_Get(void* value)
{
    return value;
}
}   // namespace f4m_14136e3b0

// @f4 0x14136e3b0
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::FormStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConverter,GameScript   xrefwrap:321
namespace f4m_14136e3c0 {
// Returns the object it is given. src: reasoned name (identity accessor)
void* std_Callable_base_Get_2(void* self)
{
    return self;
}
}   // namespace f4m_14136e3c0

// @f4 0x14136e3c0
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::KeywordStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgConverter,Game   xrefwrap:326
namespace f4m_14136e3d0 {
void* std_Callable_base_Get_3(void* value)
{
    return value;
}
}   // namespace f4m_14136e3d0

// @f4 0x14136e3d0
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::KeywordStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgConverter,Game   xrefwrap:321
namespace f4m_14136e3e0 {
void* std_Callable_base_Get_4(void* value)
{
    return value;
}
}   // namespace f4m_14136e3e0

// @f4 0x14136e3e0
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConverter,GameSc   xrefwrap:326
namespace f4m_14136e3f0 {
void* std_Callable_base_Get_5(void* value)
{
    return value;
}
}   // namespace f4m_14136e3f0

// @f4 0x14136e3f0
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConverter,GameSc   xrefwrap:321
namespace f4m_14136e400 {
void* std_Callable_base_Get_6(void* value)
{
    return value;
}
}   // namespace f4m_14136e400

// @f4 0x14136e400
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgConverter,GameScr   xrefwrap:326
namespace f4m_14136e410 {
void* std_Callable_base_Get_7(void* value)
{
    return value;
}
}   // namespace f4m_14136e410

// @f4 0x14136e410
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgConverter,GameScr   xrefwrap:321
namespace f4m_14136e420 {
void* std_Callable_base_Get_8(void* value)
{
    return value;
}
}   // namespace f4m_14136e420

// @f4 0x14136e420
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgConverter,GameScr   xrefwrap:326
namespace f4m_14136e430 {
void* std_Callable_base_Get_9(void* value)
{
    return value;
}
}   // namespace f4m_14136e430

// @f4 0x14136e430
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgConverter,GameScr   xrefwrap:321
namespace f4m_14136e440 {
void* std_Callable_base_Get_10(void* value)
{
    return value;
}
}   // namespace f4m_14136e440

// @f4 0x14136e440
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScri   xrefwrap:326
namespace f4m_14136e450 {
void* std_Callable_base_Get_11(void* value)
{
    return value;
}
}   // namespace f4m_14136e450

// @f4 0x14136e450
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScri   xrefwrap:321
namespace f4m_14136e460 {
void* std_Callable_base_Get_12(void* value)
{
    return value;
}
}   // namespace f4m_14136e460

// @f4 0x14136e460
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScri   xrefwrap:326
namespace f4m_14136e470 {
void* std_Callable_base_Get_13(void* value)
{
    return value;
}
}   // namespace f4m_14136e470

// @f4 0x14136e470
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScri   xrefwrap:321
namespace f4m_14136e480 {
void* std_Callable_base_Get_14(void* value)
{
    return value;
}
}   // namespace f4m_14136e480

// @f4 0x14136e480
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A   xrefwrap:326
namespace f4m_14136e490 {
void* std_Callable_base_Get_15(void* value)
{
    return value;
}
}   // namespace f4m_14136e490

// @f4 0x14136e490
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A   xrefwrap:321
namespace f4m_14136e4a0 {
void* std_Callable_base_Get_16(void* value)
{
    return value;
}
}   // namespace f4m_14136e4a0

// @f4 0x14136e4a0
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A   xrefwrap:326
namespace f4m_14136e4b0 {
void* std_Callable_base_Get_17(void* value)
{
    return value;
}
}   // namespace f4m_14136e4b0

// @f4 0x14136e4b0
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A   xrefwrap:321
namespace f4m_14136e4c0 {
void* std_Callable_base_Get_18(void* value)
{
    return value;
}
}   // namespace f4m_14136e4c0

// @f4 0x14136e4c0
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A   xrefwrap:326
namespace f4m_14136e4d0 {
void* std_Callable_base_Get_19(void* value)
{
    return value;
}
}   // namespace f4m_14136e4d0

// @f4 0x14136e4d0
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A   xrefwrap:321
namespace f4m_14136e4e0 {
void* std_Callable_base_Get_20(void* value)
{
    return value;
}
}   // namespace f4m_14136e4e0

// @f4 0x14136e4e0
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A   xrefwrap:326
namespace f4m_14136e4f0 {
void* std_Callable_base_Get_21(void* value)
{
    return value;
}
}   // namespace f4m_14136e4f0

// @f4 0x14136e4f0
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A   xrefwrap:321
namespace f4m_14136e500 {
void* std_Callable_base_Get_22(void* value)
{
    return value;
}
}   // namespace f4m_14136e500

// @f4 0x14136e500
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A   xrefwrap:326
namespace f4m_14136e510 {
void* std_Callable_base_Get_23(void* value)
{
    return value;
}
}   // namespace f4m_14136e510

// @f4 0x14136e510
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A   xrefwrap:321
namespace f4m_14136e520 {
// Returns the given pointer unchanged.
void* std_Callable_base_Get_24(void* value)
{
    return value;
}
}   // namespace f4m_14136e520

// @f4 0x14136e520
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A   xrefwrap:326
namespace f4m_14136e530 {
// Returns the given pointer unchanged.
void* std_Callable_base_Get_25(void* value)
{
    return value;
}
}   // namespace f4m_14136e530

// @f4 0x14136e530
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A   xrefwrap:321
namespace f4m_14136e540 {
void* std_Callable_base_Get_26(void* value)
{
    return value;
}
}   // namespace f4m_14136e540

// @f4 0x14136e540
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A   xrefwrap:326
namespace f4m_14136e550 {
void* std_Callable_base_Get_27(void* value)
{
    return value;
}
}   // namespace f4m_14136e550

// @f4 0x14136e550
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A   xrefwrap:321
namespace f4m_14136e560 {
void* std_Callable_base_Get_28(void* value)
{
    return value;
}
}   // namespace f4m_14136e560

// @f4 0x14136e560
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A   xrefwrap:326
namespace f4m_14136e570 {
void* std_Callable_base_Get_29(void* value)
{
    return value;
}
}   // namespace f4m_14136e570

// @f4 0x14136e570
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A   xrefwrap:321
namespace f4m_14136e580 {
void* std_Callable_base_Get_30(void* value)
{
    return value;
}
}   // namespace f4m_14136e580

// @f4 0x14136e580
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A   xrefwrap:326
namespace f4m_14136e590 {
void* std_Callable_base_Get_31(void* value)
{
    return value;
}
}   // namespace f4m_14136e590

// @f4 0x14136e590
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A   xrefwrap:321
namespace f4m_14136e5a0 {
void* std_Callable_base_Get_32(void* value)
{
    return value;
}
}   // namespace f4m_14136e5a0

// @f4 0x14136e5a0
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A   xrefwrap:326
namespace f4m_14136e5b0 {
void* std_Callable_base_Get_33(void* value)
{
    return value;
}
}   // namespace f4m_14136e5b0

// @f4 0x14136e5b0
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverter,GameScript::A   xrefwrap:321
namespace f4m_14136e5c0 {
void* std_Callable_base_Get_34(void* value)
{
    return value;
}
}   // namespace f4m_14136e5c0

// @f4 0x14136e5c0
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::BoolStoryEventArgConverter,GameScript::   xrefwrap:326
namespace f4m_14136e5d0 {
void* std_Callable_base_Get_35(void* value)
{
    return value;
}
}   // namespace f4m_14136e5d0

// @f4 0x14136e5d0
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::BoolStoryEventArgConverter,GameScript::   xrefwrap:321
namespace f4m_14136e5e0 {
void* std_Callable_base_Get_36(void* value)
{
    return value;
}
}   // namespace f4m_14136e5e0

// @f4 0x14136e5e0
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConverter,GameScript:   xrefwrap:326
namespace f4m_14136e5f0 {
void* std_Callable_base_Get_37(void* value)
{
    return value;
}
}   // namespace f4m_14136e5f0

// @f4 0x14136e5f0
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConverter,GameScript:   xrefwrap:321
namespace f4m_14136e600 {
void* std_Callable_base_Get_38(void* value)
{
    return value;
}
}   // namespace f4m_14136e600

// @f4 0x14136e600
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgConverter,GameScript::   xrefwrap:326
namespace f4m_14136e610 {
void* std_Callable_base_Get_39(void* value)
{
    return value;
}
}   // namespace f4m_14136e610

// @f4 0x14136e610
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgConverter,GameScript::   xrefwrap:321
namespace f4m_14136e620 {
void* std_Callable_base_Get_40(void* value)
{
    return value;
}
}   // namespace f4m_14136e620

// @f4 0x14136e620
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgConverter,GameScript::   xrefwrap:326
namespace f4m_14136e630 {
void* std_Callable_base_Get_41(void* value)
{
    return value;
}
}   // namespace f4m_14136e630

// @f4 0x14136e630
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgConverter,GameScript::   xrefwrap:321
namespace f4m_14136e640 {
void* std_Callable_base_Get_42(void* value)
{
    return value;
}
}   // namespace f4m_14136e640

// @f4 0x14136e640
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgConverter,GameScri   xrefwrap:326
namespace f4m_14136e650 {
void* std_Callable_base_Get_43(void* value)
{
    return value;
}
}   // namespace f4m_14136e650

// @f4 0x14136e650
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgConverter,GameScri   xrefwrap:321
namespace f4m_14136e660 {
void* std_Callable_base_Get_44(void* value)
{
    return value;
}
}   // namespace f4m_14136e660

// @f4 0x14136e660
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgConverter,GameScri   xrefwrap:326
namespace f4m_14136e670 {
void* std_Callable_base_Get_45(void* value)
{
    return value;
}
}   // namespace f4m_14136e670

// @f4 0x14136e670
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgConverter,GameScri   xrefwrap:321
namespace f4m_14136e680 {
void* std_Callable_base_Get_46(void* value)
{
    return value;
}
}   // namespace f4m_14136e680

// @f4 0x14136e680
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgConverter,GameScri   xrefwrap:326
namespace f4m_14136e690 {
void* std_Callable_base_Get_47(void* value)
{
    return value;
}
}   // namespace f4m_14136e690

// @f4 0x14136e690
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgConverter,GameScri   xrefwrap:321
namespace f4m_14136e6a0 {
void* std_Callable_base_Get_48(void* value)
{
    return value;
}
}   // namespace f4m_14136e6a0

// @f4 0x14136e6a0
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::UIntStoryEventArgConverter,GameScript::   xrefwrap:326
namespace f4m_14136e6b0 {
void* std_Callable_base_Get_49(void* value)
{
    return value;
}
}   // namespace f4m_14136e6b0

// @f4 0x14136e6b0
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::UIntStoryEventArgConverter,GameScript::   xrefwrap:321
namespace f4m_14136e6c0 {
void* std_Callable_base_Get_50(void* value)
{
    return value;
}
}   // namespace f4m_14136e6c0

// @f4 0x14136e6c0
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::UIntStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConverter,GameScript   xrefwrap:326
namespace f4m_14136e6d0 {
void* std_Callable_base_Get_51(void* value)
{
    return value;
}
}   // namespace f4m_14136e6d0

// @f4 0x14136e6d0
// std::_Callable_base<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::UIntStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConverter,GameScript   xrefwrap:321
namespace f4m_14136e6e0 {
void* std_Callable_base_Get_52(void* value)
{
    return value;
}
}   // namespace f4m_14136e6e0

// @f4 0x14136e6e0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::FormStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConve   functional:239
namespace f4m_14136e6f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e6f0

// @f4 0x14136e6f0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::KeywordStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventAr   functional:239
namespace f4m_14136e700 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e700

// @f4 0x14136e700
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgC   functional:239
namespace f4m_14136e710 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e710

// @f4 0x14136e710
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgCo   functional:239
namespace f4m_14136e720 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e720

// @f4 0x14136e720
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgCo   functional:239
namespace f4m_14136e730 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e730

// @f4 0x14136e730
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgCon   functional:239
namespace f4m_14136e740 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e740

// @f4 0x14136e740
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgCon   functional:239
namespace f4m_14136e750 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e750

// @f4 0x14136e750
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136e760 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_8(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e760

// @f4 0x14136e760
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136e770 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_9(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e770

// @f4 0x14136e770
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136e780 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e780

// @f4 0x14136e780
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136e790 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_11(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e790

// @f4 0x14136e790
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136e7a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_12(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e7a0

// @f4 0x14136e7a0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136e7b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_13(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e7b0

// @f4 0x14136e7b0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136e7c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_14(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e7c0

// @f4 0x14136e7c0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136e7d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_15(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e7d0

// @f4 0x14136e7d0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136e7e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_16(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e7e0

// @f4 0x14136e7e0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136e7f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_17(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e7f0

// @f4 0x14136e7f0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::BoolStoryEventArgConvert   functional:239
namespace f4m_14136e800 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_18(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e800

// @f4 0x14136e800
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConver   functional:239
namespace f4m_14136e810 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_19(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e810

// @f4 0x14136e810
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgConvert   functional:239
namespace f4m_14136e820 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_20(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e820

// @f4 0x14136e820
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgConvert   functional:239
namespace f4m_14136e830 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_21(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e830

// @f4 0x14136e830
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgCon   functional:239
namespace f4m_14136e840 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_22(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e840

// @f4 0x14136e840
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgCon   functional:239
namespace f4m_14136e850 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_23(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e850

// @f4 0x14136e850
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgCon   functional:239
namespace f4m_14136e860 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_24(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e860

// @f4 0x14136e860
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::UIntStoryEventArgConvert   functional:239
namespace f4m_14136e870 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_25(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e870

// @f4 0x14136e870
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::UIntStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConve   functional:239
namespace f4m_14136e880 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_26(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e880

// @f4 0x14136e880
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::FormStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConve   functional:239
namespace f4m_14136e890 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91d28[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	Gap<12> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91d28), kCallable(a) {}
};

void* std_Func_impl_Move(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136e890

// @f4 0x14136e910
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::KeywordStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventAr   functional:239
namespace f4m_14136e920 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void* MemoryManager_GetThreadScrapHeap(HeapManager* manager);
void* ScrapHeap_Allocate(void* heap, uint32_t size, uint32_t alignment);

// std::_Func_impl<_Callable_obj<StoryEventArguments<Keyword, Location, Ref, Ref, UInt, UInt>>,
// BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&> vtable.
extern const void* DAT_142d91b68[];

// BSTThreadScrapSTLAllocator<void>: allocates from the thread's scrap heap.
struct ScrapAllocator {
    ScrapAllocator() {}
    ScrapAllocator(const ScrapAllocator&) {}
    ~ScrapAllocator() {}

    void* Allocate(uint32_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), size, 8);
    }
};

// The callable: the story event argument converters and their state.
struct StoryEventArguments {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    const void* unk18;
    const void* unk20;
    uint32_t unk28;

    StoryEventArguments(const StoryEventArguments& other)
        : unk00(other.unk00), unk04(other.unk04), unk08(other.unk08), unk0C(other.unk0C), unk10(other.unk10),
          unk14(other.unk14), unk18(other.unk18), unk20(other.unk20), unk28(other.unk28)
    {
    }
};

struct FuncBase {
    const void* const* vtable;

    FuncBase(const void* const* table) : vtable(table) {}
};

struct StoryEventFuncImpl : FuncBase {
    StoryEventArguments callee;
    ScrapAllocator allocator;

    StoryEventFuncImpl(const StoryEventArguments& value, const ScrapAllocator& alloc = ScrapAllocator())
        : FuncBase(DAT_142d91b68), callee(value), allocator(alloc)
    {
    }

    StoryEventFuncImpl* std_Func_impl_Move_2(void* where);
};

// _Copy: copies this function object into where, or into a new scrap-heap block when where is null.
StoryEventFuncImpl* StoryEventFuncImpl::std_Func_impl_Move_2(void* where)
{
    where = where ? where : ScrapAllocator().Allocate(sizeof(StoryEventFuncImpl));
    ::new (where) StoryEventFuncImpl(callee);
    return static_cast<StoryEventFuncImpl*>(where);
}
}   // namespace f4m_14136e920

// @f4 0x14136e9c0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgC   functional:239
namespace f4m_14136e9d0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91b28[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	Gap<12> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91b28), kCallable(a) {}
};

void* std_Func_impl_Move_3(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136e9d0

// @f4 0x14136ea50
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgCo   functional:239
namespace f4m_14136ea60 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91f68[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	int f4;
	Gap<8> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91f68), kCallable(a) {}
};

void* std_Func_impl_Move_4(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136ea60

// @f4 0x14136eae0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgCo   functional:239
namespace f4m_14136eaf0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91f28[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(DAT_142d91f28), kCallable(a) {}
};

void* std_Func_impl_Move_5(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136eaf0

// @f4 0x14136eb80
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgCon   functional:239
namespace f4m_14136eb90 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91ba8[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	int f4;
	int f8;
	void* f10;
	void* f18;
	int f20;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), f10(o.f10), f18(o.f18), f20(o.f20) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91ba8), kCallable(a) {}
};

void* std_Func_impl_Move_6(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136eb90

// @f4 0x14136ec20
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgCon   functional:239
namespace f4m_14136ec30 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91be8[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	int f4;
	Gap<8> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91be8), kCallable(a) {}
};

void* std_Func_impl_Move_7(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136ec30

// @f4 0x14136ecb0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136ecc0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91ca8[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	int f4;
	Gap<8> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91ca8), kCallable(a) {}
};

void* std_Func_impl_Move_8(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136ecc0

// @f4 0x14136ed40
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136ed50 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91fa8[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	int f4;
	int f8;
	int fc;
	int f10;
	void* f18;
	void* f20;
	int f28;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), fc(o.fc), f10(o.f10), f18(o.f18), f20(o.f20), f28(o.f28) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91fa8), kCallable(a) {}
};

void* std_Func_impl_Move_9(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136ed50

// @f4 0x14136ede0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136edf0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91ea8[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(DAT_142d91ea8), kCallable(a) {}
};

void* std_Func_impl_Move_10(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136edf0

// @f4 0x14136ee80
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136ee90 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d92068[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(DAT_142d92068), kCallable(a) {}
};

void* std_Func_impl_Move_11(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136ee90

// @f4 0x14136ef20
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136ef30 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91d68[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	int f4;
	int f8;
	void* f10;
	void* f18;
	int f20;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), f10(o.f10), f18(o.f18), f20(o.f20) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91d68), kCallable(a) {}
};

void* std_Func_impl_Move_12(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136ef30

// @f4 0x14136efc0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136efd0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91fe8[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(DAT_142d91fe8), kCallable(a) {}
};

void* std_Func_impl_Move_13(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136efd0

// @f4 0x14136f820
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::FormStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConve   functional:239
namespace f4m_14136f830 {
// src: reasoned name

extern unsigned char DAT_143811ad0[];

void* std_Func_impl_Target_type()
{
    return DAT_143811ad0;
}
}   // namespace f4m_14136f830

// @f4 0x14136f830
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::KeywordStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventAr   functional:239
namespace f4m_14136f840 {
// src: reasoned name

extern unsigned char DAT_1438114d0[];

void* std_Func_impl_Target_type_2()
{
    return DAT_1438114d0;
}
}   // namespace f4m_14136f840

// @f4 0x14136f840
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgC   functional:239
namespace f4m_14136f850 {
// src: reasoned name

extern unsigned char DAT_143811410[];

void* std_Func_impl_Target_type_3()
{
    return DAT_143811410;
}
}   // namespace f4m_14136f850

// @f4 0x14136f850
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgCo   functional:239
namespace f4m_14136f860 {
// src: reasoned name

extern unsigned char DAT_143812230[];

void* std_Func_impl_Target_type_4()
{
    return DAT_143812230;
}
}   // namespace f4m_14136f860

// @f4 0x14136f860
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgCo   functional:239
namespace f4m_14136f870 {
// src: reasoned name

extern unsigned char DAT_143812140[];

void* std_Func_impl_Target_type_5()
{
    return DAT_143812140;
}
}   // namespace f4m_14136f870

// @f4 0x14136f870
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgCon   functional:239
namespace f4m_14136f880 {
// src: reasoned name

extern unsigned char DAT_1438115c0[];

void* std_Func_impl_Target_type_6()
{
    return DAT_1438115c0;
}
}   // namespace f4m_14136f880

// @f4 0x14136f880
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgCon   functional:239
namespace f4m_14136f890 {
// src: reasoned name

extern unsigned char DAT_143811690[];

void* std_Func_impl_Target_type_7()
{
    return DAT_143811690;
}
}   // namespace f4m_14136f890

// @f4 0x14136f890
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136f8a0 {
// src: reasoned name

extern unsigned char DAT_143811950[];

void* std_Func_impl_Target_type_8()
{
    return DAT_143811950;
}
}   // namespace f4m_14136f8a0

// @f4 0x14136f8a0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136f8b0 {
// src: reasoned name

extern unsigned char DAT_143812300[];

void* std_Func_impl_Target_type_9()
{
    return DAT_143812300;
}
}   // namespace f4m_14136f8b0

// @f4 0x14136f8b0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136f8c0 {
extern char DAT_143811f50;

char *std_Func_impl_Target_type_10() { return &DAT_143811f50; }
}   // namespace f4m_14136f8c0

// @f4 0x14136f8c0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136f8d0 {
// src: reasoned name

extern unsigned char DAT_1438125b0[];

void* std_Func_impl_Target_type_11()
{
    return DAT_1438125b0;
}
}   // namespace f4m_14136f8d0

// @f4 0x14136f8d0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136f8e0 {
// src: reasoned name

extern unsigned char DAT_143811b80[];

void* std_Func_impl_Target_type_12()
{
    return DAT_143811b80;
}
}   // namespace f4m_14136f8e0

// @f4 0x14136f8e0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136f8f0 {
// src: reasoned name

extern unsigned char DAT_1438123f0[];

void* std_Func_impl_Target_type_13()
{
    return DAT_1438123f0;
}
}   // namespace f4m_14136f8f0

// @f4 0x14136f8f0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136f900 {
// src: reasoned name

extern unsigned char DAT_143811760[];

void* std_Func_impl_Target_type_14()
{
    return DAT_143811760;
}
}   // namespace f4m_14136f900

// @f4 0x14136f900
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136f910 {
// src: reasoned name

extern unsigned char DAT_143811160[];

void* std_Func_impl_Target_type_15()
{
    return DAT_143811160;
}
}   // namespace f4m_14136f910

// @f4 0x14136f910
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136f920 {
// src: reasoned name

extern unsigned char DAT_143811250[];

void* std_Func_impl_Target_type_16()
{
    return DAT_143811250;
}
}   // namespace f4m_14136f920

// @f4 0x14136f920
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::RefStoryEventArgConverte   functional:239
namespace f4m_14136f930 {
// src: reasoned name

extern unsigned char DAT_143811d00[];

void* std_Func_impl_Target_type_17()
{
    return DAT_143811d00;
}
}   // namespace f4m_14136f930

// @f4 0x14136f930
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::BoolStoryEventArgConvert   functional:239
namespace f4m_14136f940 {
// src: reasoned name

extern unsigned char DAT_1438126a0[];

void* std_Func_impl_Target_type_18()
{
    return DAT_1438126a0;
}
}   // namespace f4m_14136f940

// @f4 0x14136f940
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConver   functional:239
namespace f4m_14136f950 {
// src: reasoned name

extern unsigned char DAT_143811dd0[];

void* std_Func_impl_Target_type_19()
{
    return DAT_143811dd0;
}
}   // namespace f4m_14136f950

// @f4 0x14136f950
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgConvert   functional:239
namespace f4m_14136f960 {
// src: reasoned name

extern unsigned char DAT_143811a00[];

void* std_Func_impl_Target_type_20()
{
    return DAT_143811a00;
}
}   // namespace f4m_14136f960

// @f4 0x14136f960
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::FormStoryEventArgConvert   functional:239
namespace f4m_14136f970 {
// src: reasoned name

extern unsigned char DAT_143812040[];

void* std_Func_impl_Target_type_21()
{
    return DAT_143812040;
}
}   // namespace f4m_14136f970

// @f4 0x14136f970
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgCon   functional:239
namespace f4m_14136f980 {
// src: reasoned name

extern unsigned char DAT_143811340[];

void* std_Func_impl_Target_type_22()
{
    return DAT_143811340;
}
}   // namespace f4m_14136f980

// @f4 0x14136f980
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgCon   functional:239
namespace f4m_14136f990 {
// src: reasoned name

extern unsigned char DAT_1438124e0[];

void* std_Func_impl_Target_type_23()
{
    return DAT_1438124e0;
}
}   // namespace f4m_14136f990

// @f4 0x14136f990
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::LocationStoryEventArgCon   functional:239
namespace f4m_14136f9a0 {
// src: reasoned name

extern unsigned char DAT_143811860[];

void* std_Func_impl_Target_type_24()
{
    return DAT_143811860;
}
}   // namespace f4m_14136f9a0

// @f4 0x14136f9a0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e18::UIntStoryEventArgConvert   functional:239
namespace f4m_14136f9b0 {
// src: reasoned name

extern unsigned char DAT_143811e80[];

void* std_Func_impl_Target_type_25()
{
    return DAT_143811e80;
}
}   // namespace f4m_14136f9b0

// @f4 0x14136f9b0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::UIntStoryEventArgConverter,GameScript::A0x72564e18::EmptyStoryEventArgConve   functional:239
namespace f4m_14136f9c0 {
// src: reasoned name

extern unsigned char DAT_143811c50[];

void* std_Func_impl_Target_type_26()
{
    return DAT_143811c50;
}
}   // namespace f4m_14136f9c0

// @f4 0x14136f9c0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::FormStoryEventArgConverter,GameScript::A0x72564e   bstscrapstlallocator.h:105
namespace f4m_14136f9d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14136f9d0

// @f4 0x14136fa10
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::KeywordStoryEventArgConverter,GameScript::A0x725   bstscrapstlallocator.h:105
namespace f4m_14136fa20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_2(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14136fa20

// @f4 0x14136fa60
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72   bstscrapstlallocator.h:105
namespace f4m_14136fa70 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_3(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14136fa70

// @f4 0x14136fab0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72   bstscrapstlallocator.h:105
namespace f4m_14136fac0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_4(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14136fac0

// @f4 0x14136fb00
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72   bstscrapstlallocator.h:105
namespace f4m_14136fb10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_5(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14136fb10

// @f4 0x14136fb50
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72   bstscrapstlallocator.h:105
namespace f4m_14136fb60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_6(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14136fb60

// @f4 0x14136fba0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72   bstscrapstlallocator.h:105
namespace f4m_14136fbb0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_7(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14136fbb0

// @f4 0x14136fbf0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:105
namespace f4m_14136fc00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_8(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14136fc00

// @f4 0x14136fc40
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:105
namespace f4m_14136fc50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_9(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14136fc50

// @f4 0x14136fc90
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:105
namespace f4m_14136fca0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_10(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14136fca0

// @f4 0x14136fce0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:105
namespace f4m_14136fcf0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_11(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14136fcf0

// @f4 0x14136fd30
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:105
namespace f4m_14136fd40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_12(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14136fd40

// @f4 0x14136fd80
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:105
namespace f4m_14136fd90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_13(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14136fd90

// @f4 0x14136fdd0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:105
namespace f4m_14136fde0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_14(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14136fde0

// @f4 0x14136fe20
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:105
namespace f4m_14136fe30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_15(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14136fe30

// @f4 0x14136fe70
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:105
namespace f4m_14136fe80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_16(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14136fe80

// @f4 0x14136fec0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:105
namespace f4m_14136fed0 {
// Memory manager state: the per-thread buffer (first byte = bInitialized) and the init fence.
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern void MemoryManager_UpdateInitState(void *buffer, unsigned *fence);
extern void *MemoryManager_GetThreadScrapHeap(void *buffer);
extern void *ScrapHeap_Allocate(void *heap, unsigned __int64 size, unsigned alignment);

// BSTThreadScrapSTLAllocator<...>::allocate  // src: PDB 1.10.155
// Allocates aiCount objects of 64 bytes each from the calling thread's scrap heap.
void *BSTThreadScrapSTLAllocator_allocate_17(void *self, unsigned __int64 aiCount, const void *formal) {
  unsigned __int64 size = aiCount << 6;
  void *threadScrapHeap;

  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  threadScrapHeap = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
  return ScrapHeap_Allocate(threadScrapHeap, size, 8);
}
}   // namespace f4m_14136fed0

// @f4 0x14136ff10
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:105
namespace f4m_14136ff20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_18(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14136ff20

// @f4 0x14136ff60
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:105
namespace f4m_14136ff70 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_19(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14136ff70

// @f4 0x14136ffb0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:105
namespace f4m_14136ffc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_20(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14136ffc0

// @f4 0x141370000
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:105
namespace f4m_141370010 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_21(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_141370010

// @f4 0x141370050
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:105
namespace f4m_141370060 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_22(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_141370060

// @f4 0x1413700a0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:105
namespace f4m_1413700b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_23(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1413700b0

// @f4 0x1413700f0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:105
namespace f4m_141370100 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_24(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_141370100

// @f4 0x141370140
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:105
namespace f4m_141370150 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_25(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_141370150

// @f4 0x141370190
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::UIntStoryEventArgConverter,GameScript::A0x72564e   bstscrapstlallocator.h:105
namespace f4m_1413701a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_26(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1413701a0

// @f4 0x141370200
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::FormStoryEventArgConverter,GameScript::A0x72564e   bstscrapstlallocator.h:114
namespace f4m_141370210 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141370210

// @f4 0x141370250
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::KeywordStoryEventArgConverter,GameScript::A0x725   bstscrapstlallocator.h:114
namespace f4m_141370260 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_2(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141370260

// @f4 0x1413702a0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72   bstscrapstlallocator.h:114
namespace f4m_1413702b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_3(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_1413702b0

// @f4 0x1413702f0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72   bstscrapstlallocator.h:114
namespace f4m_141370300 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_4(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141370300

// @f4 0x141370340
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72   bstscrapstlallocator.h:114
namespace f4m_141370350 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_5(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141370350

// @f4 0x141370390
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72   bstscrapstlallocator.h:114
namespace f4m_1413703a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_6(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_1413703a0

// @f4 0x1413703e0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::LocationStoryEventArgConverter,GameScript::A0x72   bstscrapstlallocator.h:114
namespace f4m_1413703f0 {
struct ScriptAllocator;
struct MemoryManager;
struct ThreadHeap;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ThreadHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(ThreadHeap* heap, void* allocation);

void BSTThreadScrapSTLAllocator_deallocate_7(ScriptAllocator*, void* allocation)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), allocation);
}
}   // namespace f4m_1413703f0

// @f4 0x141370430
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:114
namespace f4m_141370440 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_8(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141370440

// @f4 0x141370480
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:114
namespace f4m_141370490 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_9(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141370490

// @f4 0x1413704d0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:114
namespace f4m_1413704e0 {
struct MemoryManager;
struct ScratchHeap;
struct ScratchAllocator;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScratchHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(ScratchHeap* heap, void* allocation);

void BSTThreadScrapSTLAllocator_deallocate_10(ScratchAllocator* allocator, void* allocation)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScratchHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Deallocate(heap, allocation);
}
}   // namespace f4m_1413704e0

// @f4 0x141370520
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:114
namespace f4m_141370530 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_11(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141370530

// @f4 0x141370570
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:114
namespace f4m_141370580 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_12(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141370580

// @f4 0x1413705c0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:114
namespace f4m_1413705d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_13(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_1413705d0

// @f4 0x141370610
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:114
namespace f4m_141370620 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_14(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141370620

// @f4 0x141370660
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:114
namespace f4m_141370670 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_15(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141370670

// @f4 0x1413706b0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:114
namespace f4m_1413706c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_16(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_1413706c0

// @f4 0x141370700
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:114
namespace f4m_141370710 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_17(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141370710

// @f4 0x141370750
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:114
namespace f4m_141370760 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_18(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141370760

// @f4 0x1413707a0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:114
namespace f4m_1413707b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_19(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_1413707b0

// @f4 0x1413707f0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:114
namespace f4m_141370800 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_20(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141370800

// @f4 0x141370840
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:114
namespace f4m_141370850 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_21(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141370850

// @f4 0x141370890
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:114
namespace f4m_1413708a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_22(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_1413708a0

// @f4 0x1413708e0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:114
namespace f4m_1413708f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_23(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_1413708f0

// @f4 0x141370930
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:114
namespace f4m_141370940 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_24(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141370940

// @f4 0x141370980
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::RefStoryEventArgConverter,GameScript::A0x72564e1   bstscrapstlallocator.h:114
namespace f4m_141370990 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_25(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141370990

// @f4 0x1413709d0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::StoryEventArguments<GameScript::`anonymous namespace'::UIntStoryEventArgConverter,GameScript::A0x72564e   bstscrapstlallocator.h:114
namespace f4m_1413709e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_26(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_1413709e0

// @f4 0x142ad4950
// GameScript::`dynamic initializer for 'ConverterLock''   bgsgamescriptutils.cpp:1082
namespace f4m_142ad4960 {
extern uint32_t DAT_145add294;

void GameScript_init_ConverterLock()
{
    DAT_145add294 = 0;
}
}   // namespace f4m_142ad4960

// @f4 0x142ad4960
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ad4970 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ad4970

// @f4 0x142ad4980
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ad4990 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ad4990

// @f4 0x142ad49a0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad49b0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad49b0

// @f4 0x142ad49b0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad49c0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad49c0

// @f4 0x142ad49d0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ad49e0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ad49e0

// @f4 0x142ad49f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ad4a00 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ad4a00

// @f4 0x142ad4a10
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ad4a20 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ad4a20

// @f4 0x142ad4a30
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad4a40 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_2(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad4a40

// @f4 0x142ad4a60
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad4a70 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_2(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad4a70

// @f4 0x142ad4a90
// GameScript::`anonymous namespace'::`dynamic initializer for 'sNoneObjNameC''   bgsgamescriptutils.cpp:40
namespace f4m_142ad4aa0 {
class BSFixedString;
extern BSFixedString sNoneObjNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sNoneObjNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sNoneObjNameC()
{
    BSFixedString_ctor_2(&sNoneObjNameC_f, "None");
    atexit_f(GameScript_destroy_sNoneObjNameC);
}
}   // namespace f4m_142ad4aa0

// @f4 0x142ad4ac0
// GameScript::`dynamic initializer for 'sOnStoryActivateActorEventNameC''   bgsgamescriptutils.cpp:595
namespace f4m_142ad4ad0 {
struct FixedString
{
    const char* text;
};

extern FixedString sOnStoryActivateActorEventNameC_f;
extern void BSFixedString_ctor_2(FixedString*, const char*);
extern void GameScript_destroy_sOnStoryActivateActorEventNameC();
extern int atexit_f(void (*)());

int GameScript_init_sOnStoryActivateActorEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryActivateActorEventNameC_f, "OnStoryActivateActor");
    return atexit_f(&GameScript_destroy_sOnStoryActivateActorEventNameC);
}
}   // namespace f4m_142ad4ad0

// @f4 0x142ad4af0
// GameScript::`dynamic initializer for 'sOnStoryActorAttachEventNameC''   bgsgamescriptutils.cpp:618
namespace f4m_142ad4b00 {
class BSFixedString;
extern BSFixedString sOnStoryActorAttachEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryActorAttachEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryActorAttachEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryActorAttachEventNameC_f, "OnStoryActorAttach");
    atexit_f(GameScript_destroy_sOnStoryActorAttachEventNameC);
}
}   // namespace f4m_142ad4b00

// @f4 0x142ad4b20
// GameScript::`dynamic initializer for 'sOnStoryAddToPlayerEventNameC''   bgsgamescriptutils.cpp:596
namespace f4m_142ad4b30 {
class BSFixedString;
extern BSFixedString sOnStoryAddToPlayerEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryAddToPlayerEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryAddToPlayerEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryAddToPlayerEventNameC_f, "OnStoryAddToPlayer");
    atexit_f(GameScript_destroy_sOnStoryAddToPlayerEventNameC);
}
}   // namespace f4m_142ad4b30

// @f4 0x142ad4b50
// GameScript::`dynamic initializer for 'sOnStoryArrestEventNameC''   bgsgamescriptutils.cpp:616
namespace f4m_142ad4b60 {
class BSFixedString;
extern BSFixedString sOnStoryArrestEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryArrestEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryArrestEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryArrestEventNameC_f, "OnStoryArrest");
    atexit_f(GameScript_destroy_sOnStoryArrestEventNameC);
}
}   // namespace f4m_142ad4b60

// @f4 0x142ad4b80
// GameScript::`dynamic initializer for 'sOnStoryAssaultActorEventNameC''   bgsgamescriptutils.cpp:589
namespace f4m_142ad4b90 {
class BSFixedString;
extern BSFixedString sOnStoryAssaultActorEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryAssaultActorEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryAssaultActorEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryAssaultActorEventNameC_f, "OnStoryAssaultActor");
    atexit_f(GameScript_destroy_sOnStoryAssaultActorEventNameC);
}
}   // namespace f4m_142ad4b90

// @f4 0x142ad4bb0
// GameScript::`dynamic initializer for 'sOnStoryAttractionObjectEventNameC''   bgsgamescriptutils.cpp:620
namespace f4m_142ad4bc0 {
class BSFixedString;
extern BSFixedString sOnStoryAttractionObjectEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryAttractionObjectEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryAttractionObjectEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryAttractionObjectEventNameC_f, "OnStoryAttractionObject");
    atexit_f(GameScript_destroy_sOnStoryAttractionObjectEventNameC);
}
}   // namespace f4m_142ad4bc0

// @f4 0x142ad4be0
// GameScript::`dynamic initializer for 'sOnStoryBribeNPCEventNameC''   bgsgamescriptutils.cpp:607
namespace f4m_142ad4bf0 {
class BSFixedString;
extern BSFixedString sOnStoryBribeNPCEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryBribeNPCEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryBribeNPCEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryBribeNPCEventNameC_f, "OnStoryBribeNPC");
    atexit_f(GameScript_destroy_sOnStoryBribeNPCEventNameC);
}
}   // namespace f4m_142ad4bf0

// @f4 0x142ad4c10
// GameScript::`dynamic initializer for 'sOnStoryCastMagicEventNameC''   bgsgamescriptutils.cpp:617
namespace f4m_142ad4c20 {
class BSFixedString;
extern BSFixedString sOnStoryCastMagicEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryCastMagicEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryCastMagicEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryCastMagicEventNameC_f, "OnStoryCastMagic");
    atexit_f(GameScript_destroy_sOnStoryCastMagicEventNameC);
}
}   // namespace f4m_142ad4c20

// @f4 0x142ad4c40
// GameScript::`dynamic initializer for 'sOnStoryChangeLocationEventNameC''   bgsgamescriptutils.cpp:590
namespace f4m_142ad4c50 {
class BSFixedString;
extern BSFixedString sOnStoryChangeLocationEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryChangeLocationEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryChangeLocationEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryChangeLocationEventNameC_f, "OnStoryChangeLocation");
    atexit_f(GameScript_destroy_sOnStoryChangeLocationEventNameC);
}
}   // namespace f4m_142ad4c50

// @f4 0x142ad4c70
// GameScript::`dynamic initializer for 'sOnStoryClearLocationEventNameC''   bgsgamescriptutils.cpp:591
namespace f4m_142ad4c80 {
class BSFixedString;
extern BSFixedString sOnStoryClearLocationEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryClearLocationEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryClearLocationEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryClearLocationEventNameC_f, "OnStoryClearLocation");
    atexit_f(GameScript_destroy_sOnStoryClearLocationEventNameC);
}
}   // namespace f4m_142ad4c80

// @f4 0x142ad4ca0
// GameScript::`dynamic initializer for 'sOnStoryCraftItemEventNameC''   bgsgamescriptutils.cpp:598
namespace f4m_142ad4cb0 {
class BSFixedString;
extern BSFixedString sOnStoryCraftItemEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryCraftItemEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryCraftItemEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryCraftItemEventNameC_f, "OnStoryCraftItem");
    atexit_f(GameScript_destroy_sOnStoryCraftItemEventNameC);
}
}   // namespace f4m_142ad4cb0

// @f4 0x142ad4cd0
// GameScript::`dynamic initializer for 'sOnStoryCrimeGoldEventNameC''   bgsgamescriptutils.cpp:615
namespace f4m_142ad4ce0 {
class BSFixedString;
extern BSFixedString sOnStoryCrimeGoldEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryCrimeGoldEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryCrimeGoldEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryCrimeGoldEventNameC_f, "OnStoryCrimeGold");
    atexit_f(GameScript_destroy_sOnStoryCrimeGoldEventNameC);
}
}   // namespace f4m_142ad4ce0

// @f4 0x142ad4d00
// GameScript::`dynamic initializer for 'sOnStoryCureEventNameC''   bgsgamescriptutils.cpp:601
namespace f4m_142ad4d10 {
class BSFixedString;
extern BSFixedString sOnStoryCureEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryCureEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryCureEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryCureEventNameC_f, "OnStoryCure");
    atexit_f(GameScript_destroy_sOnStoryCureEventNameC);
}
}   // namespace f4m_142ad4d10

// @f4 0x142ad4d30
// GameScript::`dynamic initializer for 'sOnStoryDialogueEventNameC''   bgsgamescriptutils.cpp:593
namespace f4m_142ad4d40 {
class BSFixedString;
extern BSFixedString sOnStoryDialogueEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryDialogueEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryDialogueEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryDialogueEventNameC_f, "OnStoryDialogue");
    atexit_f(GameScript_destroy_sOnStoryDialogueEventNameC);
}
}   // namespace f4m_142ad4d40

// @f4 0x142ad4d60
// GameScript::`dynamic initializer for 'sOnStoryDiscoverDeadBodyEventNameC''   bgsgamescriptutils.cpp:603
namespace f4m_142ad4d70 {
class BSFixedString;
extern BSFixedString sOnStoryDiscoverDeadBodyEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryDiscoverDeadBodyEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryDiscoverDeadBodyEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryDiscoverDeadBodyEventNameC_f, "OnStoryDiscoverDeadBody");
    atexit_f(GameScript_destroy_sOnStoryDiscoverDeadBodyEventNameC);
}
}   // namespace f4m_142ad4d70

// @f4 0x142ad4d90
// GameScript::`dynamic initializer for 'sOnStoryEscapeJailEventNameC''   bgsgamescriptutils.cpp:613
namespace f4m_142ad4da0 {
class BSFixedString;
extern BSFixedString sOnStoryEscapeJailEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryEscapeJailEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryEscapeJailEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryEscapeJailEventNameC_f, "OnStoryEscapeJail");
    atexit_f(GameScript_destroy_sOnStoryEscapeJailEventNameC);
}
}   // namespace f4m_142ad4da0

// @f4 0x142ad4dc0
// GameScript::`dynamic initializer for 'sOnStoryFlatterNPCEventNameC''   bgsgamescriptutils.cpp:608
namespace f4m_142ad4dd0 {
class BSFixedString;
extern BSFixedString sOnStoryFlatterNPCEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryFlatterNPCEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryFlatterNPCEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryFlatterNPCEventNameC_f, "OnStoryFlatterNPC");
    atexit_f(GameScript_destroy_sOnStoryFlatterNPCEventNameC);
}
}   // namespace f4m_142ad4dd0

// @f4 0x142ad4df0
// GameScript::`dynamic initializer for 'sOnStoryHackTerminalEventNameC''   bgsgamescriptutils.cpp:622
namespace f4m_142ad4e00 {
class BSFixedString;
extern BSFixedString sOnStoryHackTerminalEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryHackTerminalEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryHackTerminalEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryHackTerminalEventNameC_f, "OnStoryHackTerminal");
    atexit_f(GameScript_destroy_sOnStoryHackTerminalEventNameC);
}
}   // namespace f4m_142ad4e00

// @f4 0x142ad4e20
// GameScript::`dynamic initializer for 'sOnStoryHelloEventNameC''   bgsgamescriptutils.cpp:594
namespace f4m_142ad4e30 {
class BSFixedString;
extern BSFixedString sOnStoryHelloEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryHelloEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryHelloEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryHelloEventNameC_f, "OnStoryHello");
    atexit_f(GameScript_destroy_sOnStoryHelloEventNameC);
}
}   // namespace f4m_142ad4e30

// @f4 0x142ad4e50
// GameScript::`dynamic initializer for 'sOnStoryIncreaseLevelEventNameC''   bgsgamescriptutils.cpp:604
namespace f4m_142ad4e60 {
class BSFixedString;
extern BSFixedString sOnStoryIncreaseLevelEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryIncreaseLevelEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryIncreaseLevelEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryIncreaseLevelEventNameC_f, "OnStoryIncreaseLevel");
    atexit_f(GameScript_destroy_sOnStoryIncreaseLevelEventNameC);
}
}   // namespace f4m_142ad4e60

// @f4 0x142ad4e80
// GameScript::`dynamic initializer for 'sOnStoryIntimidateNPCEventNameC''   bgsgamescriptutils.cpp:606
namespace f4m_142ad4e90 {
class BSFixedString;
extern BSFixedString sOnStoryIntimidateNPCEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryIntimidateNPCEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryIntimidateNPCEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryIntimidateNPCEventNameC_f, "OnStoryIntimidateNPC");
    atexit_f(GameScript_destroy_sOnStoryIntimidateNPCEventNameC);
}
}   // namespace f4m_142ad4e90

// @f4 0x142ad4eb0
// GameScript::`dynamic initializer for 'sOnStoryIronSightsEventNameC''   bgsgamescriptutils.cpp:621
namespace f4m_142ad4ec0 {
class BSFixedString;
extern BSFixedString sOnStoryIronSightsEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryIronSightsEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryIronSightsEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryIronSightsEventNameC_f, "OnStoryIronSights");
    atexit_f(GameScript_destroy_sOnStoryIronSightsEventNameC);
}
}   // namespace f4m_142ad4ec0

// @f4 0x142ad4ee0
// GameScript::`dynamic initializer for 'sOnStoryJailEventNameC''   bgsgamescriptutils.cpp:611
namespace f4m_142ad4ef0 {
class BSFixedString;
extern BSFixedString sOnStoryJailEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryJailEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryJailEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryJailEventNameC_f, "OnStoryJail");
    atexit_f(GameScript_destroy_sOnStoryJailEventNameC);
}
}   // namespace f4m_142ad4ef0

// @f4 0x142ad4f10
// GameScript::`dynamic initializer for 'sOnStoryKillActorEventNameC''   bgsgamescriptutils.cpp:588
namespace f4m_142ad4f20 {
class BSFixedString;
extern BSFixedString sOnStoryKillActorEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryKillActorEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryKillActorEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryKillActorEventNameC_f, "OnStoryKillActor");
    atexit_f(GameScript_destroy_sOnStoryKillActorEventNameC);
}
}   // namespace f4m_142ad4f20

// @f4 0x142ad4f40
// GameScript::`dynamic initializer for 'sOnStoryLocationLoadedEventNameC''   bgsgamescriptutils.cpp:619
namespace f4m_142ad4f50 {
class BSFixedString;
extern BSFixedString sOnStoryLocationLoadedEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryLocationLoadedEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryLocationLoadedEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryLocationLoadedEventNameC_f, "OnStoryLocationLoaded");
    atexit_f(GameScript_destroy_sOnStoryLocationLoadedEventNameC);
}
}   // namespace f4m_142ad4f50

// @f4 0x142ad4f70
// GameScript::`dynamic initializer for 'sOnStoryMineExplosionEventNameC''   bgsgamescriptutils.cpp:623
namespace f4m_142ad4f80 {
class BSFixedString;
extern BSFixedString sOnStoryMineExplosionEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryMineExplosionEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryMineExplosionEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryMineExplosionEventNameC_f, "OnStoryMineExplosion");
    atexit_f(GameScript_destroy_sOnStoryMineExplosionEventNameC);
}
}   // namespace f4m_142ad4f80

// @f4 0x142ad4fa0
// GameScript::`dynamic initializer for 'sOnStoryNewVoicePowerEventNameC''   bgsgamescriptutils.cpp:602
namespace f4m_142ad4fb0 {
class BSFixedString;
extern BSFixedString sOnStoryNewVoicePowerEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryNewVoicePowerEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryNewVoicePowerEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryNewVoicePowerEventNameC_f, "OnStoryNewVoicePower");
    atexit_f(GameScript_destroy_sOnStoryNewVoicePowerEventNameC);
}
}   // namespace f4m_142ad4fb0

// @f4 0x142ad4fd0
// GameScript::`dynamic initializer for 'sOnStoryPayFineEventNameC''   bgsgamescriptutils.cpp:610
namespace f4m_142ad4fe0 {
class BSFixedString;
extern BSFixedString sOnStoryPayFineEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryPayFineEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryPayFineEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryPayFineEventNameC_f, "OnStoryPayFine");
    atexit_f(GameScript_destroy_sOnStoryPayFineEventNameC);
}
}   // namespace f4m_142ad4fe0

// @f4 0x142ad5000
// GameScript::`dynamic initializer for 'sOnStoryPickLockEventNameC''   bgsgamescriptutils.cpp:599
namespace f4m_142ad5010 {
class BSFixedString;
extern BSFixedString sOnStoryPickLockEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryPickLockEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryPickLockEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryPickLockEventNameC_f, "OnStoryPickLock");
    atexit_f(GameScript_destroy_sOnStoryPickLockEventNameC);
}
}   // namespace f4m_142ad5010

// @f4 0x142ad5030
// GameScript::`dynamic initializer for 'sOnStoryPickPocketEventNameC''   bgsgamescriptutils.cpp:624
namespace f4m_142ad5040 {
class BSFixedString;
extern BSFixedString sOnStoryPickPocketEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryPickPocketEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryPickPocketEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryPickPocketEventNameC_f, "OnStoryPickpocket");
    atexit_f(GameScript_destroy_sOnStoryPickPocketEventNameC);
}
}   // namespace f4m_142ad5040

// @f4 0x142ad5060
// GameScript::`dynamic initializer for 'sOnStoryPlayerGetsFavorEventNameC''   bgsgamescriptutils.cpp:609
namespace f4m_142ad5070 {
class BSFixedString;
extern BSFixedString sOnStoryPlayerGetsFavorEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryPlayerGetsFavorEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryPlayerGetsFavorEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryPlayerGetsFavorEventNameC_f, "OnStoryPlayerGetsFavor");
    atexit_f(GameScript_destroy_sOnStoryPlayerGetsFavorEventNameC);
}
}   // namespace f4m_142ad5070

// @f4 0x142ad5090
// GameScript::`dynamic initializer for 'sOnStoryRelationshipChangeEventNameC''   bgsgamescriptutils.cpp:605
namespace f4m_142ad50a0 {
class BSFixedString;
extern BSFixedString sOnStoryRelationshipChangeEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryRelationshipChangeEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryRelationshipChangeEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryRelationshipChangeEventNameC_f, "OnStoryRelationshipChange");
    atexit_f(GameScript_destroy_sOnStoryRelationshipChangeEventNameC);
}
}   // namespace f4m_142ad50a0

// @f4 0x142ad50c0
// GameScript::`dynamic initializer for 'sOnStoryRemoveFromPlayerEventNameC''   bgsgamescriptutils.cpp:597
namespace f4m_142ad50d0 {
class BSFixedString;
extern BSFixedString sOnStoryRemoveFromPlayerEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryRemoveFromPlayerEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryRemoveFromPlayerEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryRemoveFromPlayerEventNameC_f, "OnStoryRemoveFromPlayer");
    atexit_f(GameScript_destroy_sOnStoryRemoveFromPlayerEventNameC);
}
}   // namespace f4m_142ad50d0

// @f4 0x142ad50f0
// GameScript::`dynamic initializer for 'sOnStoryScriptEventNameC''   bgsgamescriptutils.cpp:592
namespace f4m_142ad5100 {
class BSFixedString;
extern BSFixedString sOnStoryScriptEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryScriptEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryScriptEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryScriptEventNameC_f, "OnStoryScript");
    atexit_f(GameScript_destroy_sOnStoryScriptEventNameC);
}
}   // namespace f4m_142ad5100

// @f4 0x142ad5120
// GameScript::`dynamic initializer for 'sOnStoryServedTimeEventNameC''   bgsgamescriptutils.cpp:612
namespace f4m_142ad5130 {
struct FixedString
{
    const char* entry;
};

extern FixedString sOnStoryServedTimeEventNameC_f;
FixedString* BSFixedString_ctor_2(FixedString* target, const char* text);
void GameScript_destroy_sOnStoryServedTimeEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryServedTimeEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryServedTimeEventNameC_f, "OnStoryServedTime");
    atexit_f(GameScript_destroy_sOnStoryServedTimeEventNameC);
}
}   // namespace f4m_142ad5130

// @f4 0x142ad5150
// GameScript::`dynamic initializer for 'sOnStoryTrespassEventNameC''   bgsgamescriptutils.cpp:614
namespace f4m_142ad5160 {
class BSFixedString;
extern BSFixedString sOnStoryTrespassEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sOnStoryTrespassEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sOnStoryTrespassEventNameC()
{
    BSFixedString_ctor_2(&sOnStoryTrespassEventNameC_f, "OnStoryTrespass");
    atexit_f(GameScript_destroy_sOnStoryTrespassEventNameC);
}
}   // namespace f4m_142ad5160

// @f4 0x142ad5180
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad5190 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_2(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad5190

// @f4 0x142ad51b0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad51c0 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_2(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad51c0

// @f4 0x142ad51e0
// GameScript::`dynamic initializer for 'sStoryInfectionEventNameC''   bgsgamescriptutils.cpp:600
namespace f4m_142ad51f0 {
class BSFixedString;
extern BSFixedString sStoryInfectionEventNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void GameScript_destroy_sStoryInfectionEventNameC();
int atexit_f(void (*cleanup)());

void GameScript_init_sStoryInfectionEventNameC()
{
    BSFixedString_ctor_2(&sStoryInfectionEventNameC_f, "OnStoryInfection");
    atexit_f(GameScript_destroy_sStoryInfectionEventNameC);
}
}   // namespace f4m_142ad51f0

// @f4 0x142ad5210
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad5220 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_2(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad5220

// @f4 0x142ad5240
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142ad5250 {
class BSFixedString;
extern BSFixedString sUserFlagConditional_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void ScriptShared_destroy_sUserFlagConditional();
int atexit_f(void (*cleanup)());

void ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor_2(&sUserFlagConditional_f, "conditional");
    atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142ad5250

// @f4 0x142ad52d0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad52e0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145add2b4;
extern float DAT_145add2b8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145add2b4 = fBS2HkScaleSC_f;
	DAT_145add2b8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ad52e0

// @f4 0x142ad5300
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad5310 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145add2a4;
extern float DAT_145add2a8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145add2a4 = fHk2BSScaleSC;
	DAT_145add2a8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ad5310

// @f4 0x142bf7b20
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf7b30 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bf7b30

// @f4 0x142bf7bb0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf7bc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf7bc0

// @f4 0x142bf7bc0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf7bd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf7bd0

// @f4 0x142bf7bd0
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'sNoneObjNameC''
namespace f4m_142bf7be0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNoneObjNameC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sNoneObjNameC() { BSFixedString_dtor(&sNoneObjNameC_f); }
}   // namespace f4m_142bf7be0

// @f4 0x142bf7be0
// GameScript::`dynamic atexit destructor for 'sOnStoryActivateActorEventNameC''
namespace f4m_142bf7bf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryActivateActorEventNameC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnStoryActivateActorEventNameC_2() { BSFixedString_dtor(&sOnStoryActivateActorEventNameC_f); }
}   // namespace f4m_142bf7bf0

// @f4 0x142bf7bf0
// GameScript::`dynamic atexit destructor for 'sOnStoryActorAttachEventNameC''
namespace f4m_142bf7c00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryActorAttachEventNameC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnStoryActorAttachEventNameC() { BSFixedString_dtor(&sOnStoryActorAttachEventNameC_f); }
}   // namespace f4m_142bf7c00

// @f4 0x142bf7c00
// GameScript::`dynamic atexit destructor for 'sOnStoryAddToPlayerEventNameC''
namespace f4m_142bf7c10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryAddToPlayerEventNameC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnStoryAddToPlayerEventNameC() { BSFixedString_dtor(&sOnStoryAddToPlayerEventNameC_f); }
}   // namespace f4m_142bf7c10

// @f4 0x142bf7c10
// GameScript::`dynamic atexit destructor for 'sOnStoryArrestEventNameC''
namespace f4m_142bf7c20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryArrestEventNameC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnStoryArrestEventNameC() { BSFixedString_dtor(&sOnStoryArrestEventNameC_f); }
}   // namespace f4m_142bf7c20

// @f4 0x142bf7c20
// GameScript::`dynamic atexit destructor for 'sOnStoryAssaultActorEventNameC''
namespace f4m_142bf7c30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryAssaultActorEventNameC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnStoryAssaultActorEventNameC() { BSFixedString_dtor(&sOnStoryAssaultActorEventNameC_f); }
}   // namespace f4m_142bf7c30

// @f4 0x142bf7c30
// GameScript::`dynamic atexit destructor for 'sOnStoryAttractionObjectEventNameC''
namespace f4m_142bf7c40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryAttractionObjectEventNameC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnStoryAttractionObjectEventNameC() { BSFixedString_dtor(&sOnStoryAttractionObjectEventNameC_f); }
}   // namespace f4m_142bf7c40

// @f4 0x142bf7c40
// GameScript::`dynamic atexit destructor for 'sOnStoryBribeNPCEventNameC''
namespace f4m_142bf7c50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryBribeNPCEventNameC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnStoryBribeNPCEventNameC() { BSFixedString_dtor(&sOnStoryBribeNPCEventNameC_f); }
}   // namespace f4m_142bf7c50

// @f4 0x142bf7c50
// GameScript::`dynamic atexit destructor for 'sOnStoryCastMagicEventNameC''
namespace f4m_142bf7c60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryCastMagicEventNameC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnStoryCastMagicEventNameC() { BSFixedString_dtor(&sOnStoryCastMagicEventNameC_f); }
}   // namespace f4m_142bf7c60

// @f4 0x142bf7c60
// GameScript::`dynamic atexit destructor for 'sOnStoryChangeLocationEventNameC''
namespace f4m_142bf7c70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryChangeLocationEventNameC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnStoryChangeLocationEventNameC() { BSFixedString_dtor(&sOnStoryChangeLocationEventNameC_f); }
}   // namespace f4m_142bf7c70

// @f4 0x142bf7c70
// GameScript::`dynamic atexit destructor for 'sOnStoryClearLocationEventNameC''
namespace f4m_142bf7c80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryClearLocationEventNameC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnStoryClearLocationEventNameC() { BSFixedString_dtor(&sOnStoryClearLocationEventNameC_f); }
}   // namespace f4m_142bf7c80

// @f4 0x142bf7c80
// GameScript::`dynamic atexit destructor for 'sOnStoryCraftItemEventNameC''
namespace f4m_142bf7c90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryCraftItemEventNameC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnStoryCraftItemEventNameC() { BSFixedString_dtor(&sOnStoryCraftItemEventNameC_f); }
}   // namespace f4m_142bf7c90

// @f4 0x142bf7c90
// GameScript::`dynamic atexit destructor for 'sOnStoryCrimeGoldEventNameC''
namespace f4m_142bf7ca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryCrimeGoldEventNameC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnStoryCrimeGoldEventNameC() { BSFixedString_dtor(&sOnStoryCrimeGoldEventNameC_f); }
}   // namespace f4m_142bf7ca0

// @f4 0x142bf7ca0
// GameScript::`dynamic atexit destructor for 'sOnStoryCureEventNameC''
namespace f4m_142bf7cb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryCureEventNameC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnStoryCureEventNameC() { BSFixedString_dtor(&sOnStoryCureEventNameC_f); }
}   // namespace f4m_142bf7cb0

// @f4 0x142bf7cb0
// GameScript::`dynamic atexit destructor for 'sOnStoryDialogueEventNameC''
namespace f4m_142bf7cc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryDialogueEventNameC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnStoryDialogueEventNameC() { BSFixedString_dtor(&sOnStoryDialogueEventNameC_f); }
}   // namespace f4m_142bf7cc0

// @f4 0x142bf7cc0
// GameScript::`dynamic atexit destructor for 'sOnStoryDiscoverDeadBodyEventNameC''
namespace f4m_142bf7cd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryDiscoverDeadBodyEventNameC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnStoryDiscoverDeadBodyEventNameC() { BSFixedString_dtor(&sOnStoryDiscoverDeadBodyEventNameC_f); }
}   // namespace f4m_142bf7cd0

// @f4 0x142bf7cd0
// GameScript::`dynamic atexit destructor for 'sOnStoryEscapeJailEventNameC''
namespace f4m_142bf7ce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryEscapeJailEventNameC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnStoryEscapeJailEventNameC() { BSFixedString_dtor(&sOnStoryEscapeJailEventNameC_f); }
}   // namespace f4m_142bf7ce0

// @f4 0x142bf7ce0
// GameScript::`dynamic atexit destructor for 'sOnStoryFlatterNPCEventNameC''
namespace f4m_142bf7cf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryFlatterNPCEventNameC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnStoryFlatterNPCEventNameC() { BSFixedString_dtor(&sOnStoryFlatterNPCEventNameC_f); }
}   // namespace f4m_142bf7cf0

// @f4 0x142bf7cf0
// GameScript::`dynamic atexit destructor for 'sOnStoryHackTerminalEventNameC''
namespace f4m_142bf7d00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryHackTerminalEventNameC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnStoryHackTerminalEventNameC() { BSFixedString_dtor(&sOnStoryHackTerminalEventNameC_f); }
}   // namespace f4m_142bf7d00

// @f4 0x142bf7d00
// GameScript::`dynamic atexit destructor for 'sOnStoryHelloEventNameC''
namespace f4m_142bf7d10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryHelloEventNameC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnStoryHelloEventNameC() { BSFixedString_dtor(&sOnStoryHelloEventNameC_f); }
}   // namespace f4m_142bf7d10

// @f4 0x142bf7d10
// GameScript::`dynamic atexit destructor for 'sOnStoryIncreaseLevelEventNameC''
namespace f4m_142bf7d20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryIncreaseLevelEventNameC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnStoryIncreaseLevelEventNameC() { BSFixedString_dtor(&sOnStoryIncreaseLevelEventNameC_f); }
}   // namespace f4m_142bf7d20

// @f4 0x142bf7d20
// GameScript::`dynamic atexit destructor for 'sOnStoryIntimidateNPCEventNameC''
namespace f4m_142bf7d30 {
class BSFixedString;
extern BSFixedString sOnStoryIntimidateNPCEventNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING GameScript_destroy_sOnStoryIntimidateNPCEventNameC destroys the static string. The paired initializer constructs the "OnStoryIntimidateNPC" fixed string.
void DestroyOnStoryIntimidateNPCString()
{
    BSFixedString_dtor(&sOnStoryIntimidateNPCEventNameC_f);
}
}   // namespace f4m_142bf7d30

// @f4 0x142bf7d30
// GameScript::`dynamic atexit destructor for 'sOnStoryIronSightsEventNameC''
namespace f4m_142bf7d40 {
class BSFixedString;
extern BSFixedString sOnStoryIronSightsEventNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING GameScript_destroy_sOnStoryIronSightsEventNameC destroys the static string. The paired initializer constructs the "OnStoryIronSights" fixed string.
void DestroyOnStoryIronSightsString()
{
    BSFixedString_dtor(&sOnStoryIronSightsEventNameC_f);
}
}   // namespace f4m_142bf7d40

// @f4 0x142bf7d40
// GameScript::`dynamic atexit destructor for 'sOnStoryJailEventNameC''
namespace f4m_142bf7d50 {
class BSFixedString;
extern BSFixedString sOnStoryJailEventNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryJail" identifies the static released by GameScript_destroy_sOnStoryJailEventNameC.
void DestroyOnStoryJailString()
{
    BSFixedString_dtor(&sOnStoryJailEventNameC_f);
}
}   // namespace f4m_142bf7d50

// @f4 0x142bf7d50
// GameScript::`dynamic atexit destructor for 'sOnStoryKillActorEventNameC''
namespace f4m_142bf7d60 {
class BSFixedString;
extern BSFixedString sOnStoryKillActorEventNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryKillActor" identifies the static released by GameScript_destroy_sOnStoryKillActorEventNameC.
void DestroyOnStoryKillActorString()
{
    BSFixedString_dtor(&sOnStoryKillActorEventNameC_f);
}
}   // namespace f4m_142bf7d60

// @f4 0x142bf7d60
// GameScript::`dynamic atexit destructor for 'sOnStoryLocationLoadedEventNameC''
namespace f4m_142bf7d70 {
class BSFixedString;
extern BSFixedString sOnStoryLocationLoadedEventNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryLocationLoaded" identifies the static released by GameScript_destroy_sOnStoryLocationLoadedEventNameC.
void DestroyOnStoryLocationLoadedString()
{
    BSFixedString_dtor(&sOnStoryLocationLoadedEventNameC_f);
}
}   // namespace f4m_142bf7d70

// @f4 0x142bf7d70
// GameScript::`dynamic atexit destructor for 'sOnStoryMineExplosionEventNameC''
namespace f4m_142bf7d80 {
class BSFixedString;
extern BSFixedString sOnStoryMineExplosionEventNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryMineExplosion" identifies the static released by GameScript_destroy_sOnStoryMineExplosionEventNameC.
void DestroyOnStoryMineExplosionString()
{
    BSFixedString_dtor(&sOnStoryMineExplosionEventNameC_f);
}
}   // namespace f4m_142bf7d80

// @f4 0x142bf7d80
// GameScript::`dynamic atexit destructor for 'sOnStoryNewVoicePowerEventNameC''
namespace f4m_142bf7d90 {
class BSFixedString;
extern BSFixedString sOnStoryNewVoicePowerEventNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryNewVoicePower" identifies the static released by GameScript_destroy_sOnStoryNewVoicePowerEventNameC.
void DestroyOnStoryNewVoicePowerString()
{
    BSFixedString_dtor(&sOnStoryNewVoicePowerEventNameC_f);
}
}   // namespace f4m_142bf7d90

// @f4 0x142bf7d90
// GameScript::`dynamic atexit destructor for 'sOnStoryPayFineEventNameC''
namespace f4m_142bf7da0 {
class BSFixedString;
extern BSFixedString sOnStoryPayFineEventNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryPayFine" identifies the static released by GameScript_destroy_sOnStoryPayFineEventNameC.
void DestroyOnStoryPayFineString()
{
    BSFixedString_dtor(&sOnStoryPayFineEventNameC_f);
}
}   // namespace f4m_142bf7da0

// @f4 0x142bf7da0
// GameScript::`dynamic atexit destructor for 'sOnStoryPickLockEventNameC''
namespace f4m_142bf7db0 {
class BSFixedString;
extern BSFixedString sOnStoryPickLockEventNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryPickLock" identifies the static released by GameScript_destroy_sOnStoryPickLockEventNameC.
void DestroyOnStoryPickLockString()
{
    BSFixedString_dtor(&sOnStoryPickLockEventNameC_f);
}
}   // namespace f4m_142bf7db0

// @f4 0x142bf7db0
// GameScript::`dynamic atexit destructor for 'sOnStoryPickPocketEventNameC''
namespace f4m_142bf7dc0 {
class BSFixedString;
extern BSFixedString sOnStoryPickPocketEventNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryPickpocket" identifies the static released by GameScript_destroy_sOnStoryPickPocketEventNameC.
void DestroyOnStoryPickpocketString()
{
    BSFixedString_dtor(&sOnStoryPickPocketEventNameC_f);
}
}   // namespace f4m_142bf7dc0

// @f4 0x142bf7dc0
// GameScript::`dynamic atexit destructor for 'sOnStoryPlayerGetsFavorEventNameC''
namespace f4m_142bf7dd0 {
class BSFixedString;
extern BSFixedString sOnStoryPlayerGetsFavorEventNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryPlayerGetsFavor" identifies the static released by GameScript_destroy_sOnStoryPlayerGetsFavorEventNameC.
void DestroyOnStoryPlayerGetsFavorString()
{
    BSFixedString_dtor(&sOnStoryPlayerGetsFavorEventNameC_f);
}
}   // namespace f4m_142bf7dd0

// @f4 0x142bf7dd0
// GameScript::`dynamic atexit destructor for 'sOnStoryRelationshipChangeEventNameC''
namespace f4m_142bf7de0 {
class BSFixedString;
extern BSFixedString sOnStoryRelationshipChangeEventNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryRelationshipChange" identifies the static released by GameScript_destroy_sOnStoryRelationshipChangeEventNameC.
void DestroyOnStoryRelationshipChangeString()
{
    BSFixedString_dtor(&sOnStoryRelationshipChangeEventNameC_f);
}
}   // namespace f4m_142bf7de0

// @f4 0x142bf7de0
// GameScript::`dynamic atexit destructor for 'sOnStoryRemoveFromPlayerEventNameC''
namespace f4m_142bf7df0 {
class BSFixedString;
extern BSFixedString sOnStoryRemoveFromPlayerEventNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryRemoveFromPlayer" identifies the static released by GameScript_destroy_sOnStoryRemoveFromPlayerEventNameC.
void DestroyOnStoryRemoveFromPlayerString()
{
    BSFixedString_dtor(&sOnStoryRemoveFromPlayerEventNameC_f);
}
}   // namespace f4m_142bf7df0

// @f4 0x142bf7df0
// GameScript::`dynamic atexit destructor for 'sOnStoryScriptEventNameC''
namespace f4m_142bf7e00 {
class BSFixedString;
extern BSFixedString sOnStoryScriptEventNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryScript" identifies the static released by GameScript_destroy_sOnStoryScriptEventNameC.
void DestroyOnStoryScriptString()
{
    BSFixedString_dtor(&sOnStoryScriptEventNameC_f);
}
}   // namespace f4m_142bf7e00

// @f4 0x142bf7e00
// GameScript::`dynamic atexit destructor for 'sOnStoryServedTimeEventNameC''
namespace f4m_142bf7e10 {
class BSFixedString;
extern BSFixedString sOnStoryServedTimeEventNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryServedTime" identifies the static released by GameScript_destroy_sOnStoryServedTimeEventNameC.
void DestroyOnStoryServedTimeString()
{
    BSFixedString_dtor(&sOnStoryServedTimeEventNameC_f);
}
}   // namespace f4m_142bf7e10

// @f4 0x142bf7e10
// GameScript::`dynamic atexit destructor for 'sOnStoryTrespassEventNameC''
namespace f4m_142bf7e20 {
class BSFixedString;
extern BSFixedString sOnStoryTrespassEventNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryTrespass" identifies the static released by GameScript_destroy_sOnStoryTrespassEventNameC.
void DestroyOnStoryTrespassString()
{
    BSFixedString_dtor(&sOnStoryTrespassEventNameC_f);
}
}   // namespace f4m_142bf7e20

// @f4 0x142bf7e20
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf7e30 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by BSScript_Constants_destroy_sSelfVarNameC.
void BSScript_Constants_destroy_sSelfVarNameC()
{
    BSFixedString_dtor(&sSelfVarNameC_f);
}
}   // namespace f4m_142bf7e30

// @f4 0x142bf7e30
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf7e40 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by BSScript_Constants_destroy_sStateVarNameC.
void BSScript_Constants_destroy_sStateVarNameC()
{
    BSFixedString_dtor(&sStateVarNameC_f);
}
}   // namespace f4m_142bf7e40

// @f4 0x142bf7e40
// GameScript::`dynamic atexit destructor for 'sStoryInfectionEventNameC''
namespace f4m_142bf7e50 {
class BSFixedString;
extern BSFixedString sStoryInfectionEventNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryInfection" identifies the static released by GameScript_destroy_sStoryInfectionEventNameC.
void DestroyOnStoryInfectionString()
{
    BSFixedString_dtor(&sStoryInfectionEventNameC_f);
}
}   // namespace f4m_142bf7e50

// @f4 0x142bf7e50
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf7e60 {
extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC()
{
    BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f);
}
}   // namespace f4m_142bf7e60

// @f4 0x142bf7e60
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bf7e70 {
class BSFixedString;
extern BSFixedString sUserFlagConditional_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "conditional" is the initial value of the static released by ScriptShared_destroy_sUserFlagConditional.
void ScriptShared_destroy_sUserFlagConditional()
{
    BSFixedString_dtor(&sUserFlagConditional_f);
}
}   // namespace f4m_142bf7e70
