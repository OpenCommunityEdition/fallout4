#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <string.h>
#include "BSScrapArray.h"
#include <stdlib.h>
#include "Setting.h"
#include "BSTArray.h"
#include <utility>

// @f4 0x14135c0f0
// <lambda_a1c4875e7c5ac1e9e82ff680a4d329ba>::operator()   bgsgamescriptutils.cpp:426
namespace f4m_14135c100 {
// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t etMemContextS;

// The memory contexts allocations are filed under. Only the one this function uses is listed; its enumerator name
// is reasoned.
enum MEM_CONTEXT
{
    MEM_CONTEXT_SCRIPT_UTILS = 0x12
};

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
// src: shared symbol map ??0AutoMemContext@@QEAA@W4MEM_CONTEXT@@_NPEBDH@Z (the constructor, which the game inlines
// here). Its last three parameters leave no code in this build, so their defaults are reasoned.
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool = false, const char* = 0, int = 0) : uiPreviousContext(etMemContextS)
    {
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// The engine's interned string handle (BSFixedString.h does not declare its members yet).
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arOther);

    void* pData;
};

// sNoneObjNameC (src: PC_PDB_2019): the name a script gives an object that is not there.
extern BSFixedString sNoneObjNameC_f;

namespace BSScript
{
// How the script VM turns game objects into handles and back. Only the two slots used here are named, after the
// overrides in the shared symbol map:
//   ?GetHandleForObject@HandlePolicy@GameScript@@UEBA_KIPEBX@Z
//   ?ConvertHandleToString@HandlePolicy@GameScript@@UEBAX_KAEAVBSFixedString@@@Z
struct IObjectHandlePolicy
{
    virtual ~IObjectHandlePolicy();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void* apObject) const;   // 0x38
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void ConvertHandleToString(unsigned __int64 aHandle, BSFixedString& arString) const;   // 0x78
};

// The script VM; only the slot used here is named (by use: it returns the policy the two calls above go to).
class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual const IObjectHandlePolicy& GetObjectHandlePolicy() const;   // 0x198
};
}

// The captures of the callback that names a form for a script message: the form and the VM.
struct FormObjectNameCallback
{
    void operator()(BSFixedString& arName) const;

    const TESForm* pForm;                   // 0x0
    const BSScript::IVirtualMachine* pVM;   // 0x8
};

// A lambda's operator() in the game (BGSGameScriptUtils.cpp); the closure's name and its two captures are reasoned.
// Gives the handle string of the captured form, or the "none" name when there is no form.
// src: PC_PDB_2019 0x14135c100
void FormObjectNameCallback::operator()(BSFixedString& arName) const
{
    AutoMemContext memContext(MEM_CONTEXT_SCRIPT_UTILS);
    const BSScript::IObjectHandlePolicy& rPolicy = pVM->GetObjectHandlePolicy();
    if (pForm)
    {
        const unsigned __int64 uiHandle = rPolicy.GetHandleForObject(pForm->cFormType, pForm);
        rPolicy.ConvertHandleToString(uiHandle, arName);
    }
    else
    {
        arName = sNoneObjNameC_f;
    }
}
}   // namespace f4m_14135c100

// @f4 0x14135d040
// <lambda_6a687ddff64d23766f697065ce3dd808>::operator()   bgsgamescriptutils.cpp:324
namespace f4m_14135d050 {
namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);
    BSFixedString& operator=(const char* text);
    const char* QString() const;

private:
    BSStringPool::Entry* pData;
};

class FixedLengthMemoryManagementPol {};

template <class T, unsigned int N, class Policy>
class BSStringT
{
public:
    int SPrintF(const char* format, ...);

    T storage[N];
    const T* data;
    uint16_t length;
    uint16_t capacity;
};

namespace BSScript
{
struct IObjectHandlePolicy
{
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int type, uint64_t handle) const;
    virtual bool GetHandleType(uint64_t handle, unsigned int& type) const;
    virtual bool IsHandleLoaded(uint64_t handle) const;
    virtual bool IsHandleObjectAvailable(uint64_t handle) const;
    virtual void Unk28();
    virtual uint64_t EmptyHandle() const;
    virtual uint64_t GetHandleForObject(unsigned int type, const void* object) const;
    virtual bool HasParent(uint64_t handle) const;
    virtual uint64_t GetParentHandle(uint64_t handle) const;
    virtual uint64_t GetSaveRemappedHandle(uint64_t handle) const;
    virtual void Unk58();
    virtual void* GetObjectForHandle(unsigned int type, uint64_t handle) const;
    virtual void PersistHandle(uint64_t handle);
    virtual void ReleaseHandle(uint64_t handle);
    virtual void ConvertHandleToString(uint64_t handle, BSFixedString& text) const;
};

class IVirtualMachine
{
public:
    virtual void unk000() = 0;
    virtual void unk008() = 0;
    virtual void unk010() = 0;
    virtual void unk018() = 0;
    virtual void unk020() = 0;
    virtual void unk028() = 0;
    virtual void unk030() = 0;
    virtual void unk038() = 0;
    virtual void unk040() = 0;
    virtual void unk048() = 0;
    virtual void unk050() = 0;
    virtual void unk058() = 0;
    virtual void unk060() = 0;
    virtual void unk068() = 0;
    virtual void unk070() = 0;
    virtual void unk078() = 0;
    virtual void unk080() = 0;
    virtual void unk088() = 0;
    virtual void unk090() = 0;
    virtual void unk098() = 0;
    virtual void unk0a0() = 0;
    virtual void unk0a8() = 0;
    virtual void unk0b0() = 0;
    virtual void unk0b8() = 0;
    virtual void unk0c0() = 0;
    virtual void unk0c8() = 0;
    virtual void unk0d0() = 0;
    virtual void unk0d8() = 0;
    virtual void unk0e0() = 0;
    virtual void unk0e8() = 0;
    virtual void unk0f0() = 0;
    virtual void unk0f8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual const IObjectHandlePolicy* GetObjectHandlePolicy() = 0;
};
}

struct ScriptMessageContext
{
    TESForm* object;
    BSScript::IVirtualMachine* vm;
};

struct lambda_6a687ddff64d23766f697065ce3dd808
{
    const ScriptMessageContext* context;
    const char* message;
    void operator()(BSFixedString& arMessage) const;
};

extern "C" __declspec(thread) unsigned int etMemContextS;

class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned int context)
        : previous(etMemContextS)
    {
        etMemContextS = context;
    }

    ~MemoryContextScope() { etMemContextS = previous; }

private:
    unsigned int previous;
};

extern const BSFixedString sNoneObjNameC_f;
extern const char DAT_142c4bb83[];
extern const char DAT_142d919f8[];

// src: PC_PDB_2019 0x14135d050
void lambda_6a687ddff64d23766f697065ce3dd808::operator()(BSFixedString& arMessage) const
{
    BSFixedString objectName;
    const ScriptMessageContext* script = context;
    {
        MemoryContextScope scope(0x12);
        const BSScript::IObjectHandlePolicy* policy = script->vm->GetObjectHandlePolicy();
        const TESForm* object = script->object;

        if (object)
        {
            const uint64_t handle = policy->GetHandleForObject(object->cFormType, object);
            policy->ConvertHandleToString(handle, objectName);
        }
        else
        {
            objectName = sNoneObjNameC_f;
        }
    }

    char messageBuffer[260];
    strncpy_s(messageBuffer, sizeof(messageBuffer), message, sizeof(messageBuffer) - 1);
    messageBuffer[sizeof(messageBuffer) - 1] = '\0';

    BSStringT<char, 520, FixedLengthMemoryManagementPol> errorBuffer;
    errorBuffer.data = 0;
    errorBuffer.length = 0;
    errorBuffer.capacity = 0;
    errorBuffer.SPrintF(DAT_142d919f8, objectName.QString(), messageBuffer);
    arMessage = errorBuffer.data ? errorBuffer.data : DAT_142c4bb83;
    errorBuffer.data = 0;
}
}   // namespace f4m_14135d050
