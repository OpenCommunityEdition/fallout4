#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <utility>

// @f4 0x1413865b0
// GameScript::`anonymous namespace'::PlayIdleAction   bgsactorbindings.cpp:151
namespace f4m_1413865c0 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

class TESObjectREFR;
class BGSAction;
class Actor;

// src: PC_PDB_2019 (ActionInput)
class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        kPriority_Queued = 0,
        kPriority_Try = 1,
        kPriority_Force = 2
    };

    struct Data
    {
        Data(float afValue) : fValue(afValue) {}
        float fValue;
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data akData);

public:
    void* pSource;
    void* pTarget;
    BGSAction* pAction;
    unsigned int uiPriority;
    float fValue;
};

// The animation request fields of an action.  src: PC_PDB_2019 (BGSActionData)
struct BGSActionDataFields
{
    BGSActionDataFields() : uiAnimationFlags(0), uiResult(0), uiFlags(0)
    {
        pProcess[0] = 0;
        pProcess[1] = 0;
    }

    BSFixedString strAnimEvent;
    BSFixedString strTargetAnimEvent;
    unsigned int uiAnimationFlags;
    void* pProcess[2];
    unsigned int uiResult;
    unsigned int uiPad54;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 (BGSActionData)
class BGSActionData : public ActionInput, public BGSActionDataFields
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget)
        : ActionInput(aePriority, apSource, apAction, apTarget, Data(0.0f))
    {
    }
    virtual ~BGSActionData() {}
};

// src: PC_PDB_2019 (TESActionData)
class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget) : BGSActionData(aePriority, apSource, apAction, apTarget) {}
    virtual ~TESActionData() {}
};

namespace BGSAnimationSystemUtils
{
bool RunActionOnActor(Actor& arActor, TESActionData& arData, bool abQueue);
} // namespace BGSAnimationSystemUtils

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace ErrorLogger
{
enum Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};
} // namespace ErrorLogger

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

class IVirtualMachine
{
public:
    template <class T> void PostErrorToLogger(T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;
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
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript


namespace GameScript
{
// src: PC_PDB_2019 0x1413865c0
bool PlayIdleAction(Actor* apActor, BGSAction* apAction, TESObjectREFR* apTarget, BSScript::IVirtualMachine* apVM, unsigned int auiStackID)
{
    if (apActor)
    {
        if (apAction)
        {
            TESActionData actionData(ActionInput::kPriority_Force, reinterpret_cast<TESObjectREFR*>(apActor), apAction, apTarget);
            return BGSAnimationSystemUtils::RunActionOnActor(*apActor, actionData, false);
        }
        apVM->PostErrorToLogger("Cannot run a None action.", auiStackID, BSScript::ErrorLogger::Severity_Error);
        return false;
    }
    apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot run an action on a None actor"), auiStackID, BSScript::Severity_Error);
    return false;
}
} // namespace GameScript
}   // namespace f4m_1413865c0

// @f4 0x141386f90
// GameScript::`anonymous namespace'::ResurrectFunctor::operator()   bgsactorbindings.cpp:406
namespace f4m_141386fa0 {
class HandleManager;

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();                                        // src: PC_PDB_2019 0x141b41ca0
    BSFixedString(const char* apString);                    // src: PC_PDB_2019 0x141b41d40
    ~BSFixedString();                                       // src: PC_PDB_2019 0x141b41e60
    BSFixedString& operator=(const char* apString);         // src: PC_PDB_2019 0x141b41e70
    BSFixedString& operator=(const BSFixedString& arOther); // src: PC_PDB_2019 0x141b41ed0

    // src: reasoned name (pooled strings are equal when they are the same entry)
    bool operator==(const BSFixedString& arOther) const { return pString == arOther.pString; }

    const char* pString;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class NiAVObject;

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; the virtual function of the reference that is used here sits in
// slot 8C of the shared table)
class TESForm
{
public:
    virtual ~TESForm();         // 00
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk0A();
    virtual void Unk0B(); virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk1A(); virtual void Unk1B(); virtual void Unk1C(); virtual void Unk1D(); virtual void Unk1E();
    virtual void Unk1F(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23();
    virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28();
    virtual void Unk29(); virtual void Unk2A(); virtual void Unk2B(); virtual void Unk2C(); virtual void Unk2D();
    virtual void Unk2E(); virtual void Unk2F(); virtual void Unk30(); virtual void Unk31(); virtual void Unk32();
    virtual void Unk33(); virtual void Unk34(); virtual void Unk35(); virtual void Unk36(); virtual void Unk37();
    virtual void Unk38(); virtual void Unk39(); virtual void Unk3A(); virtual void Unk3B(); virtual void Unk3C();
    virtual void Unk3D(); virtual void Unk3E(); virtual void Unk3F(); virtual void Unk40(); virtual void Unk41();
    virtual void Unk42(); virtual void Unk43(); virtual void Unk44(); virtual void Unk45(); virtual void Unk46();
    virtual void Unk47(); virtual void Unk48(); virtual void Unk49(); virtual void Unk4A(); virtual void Unk4B();
    virtual void Unk4C(); virtual void Unk4D(); virtual void Unk4E(); virtual void Unk4F(); virtual void Unk50();
    virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54(); virtual void Unk55();
    virtual void Unk56(); virtual void Unk57(); virtual void Unk58(); virtual void Unk59(); virtual void Unk5A();
    virtual void Unk5B(); virtual void Unk5C(); virtual void Unk5D(); virtual void Unk5E(); virtual void Unk5F();
    virtual void Unk60(); virtual void Unk61(); virtual void Unk62(); virtual void Unk63(); virtual void Unk64();
    virtual void Unk65(); virtual void Unk66(); virtual void Unk67(); virtual void Unk68(); virtual void Unk69();
    virtual void Unk6A(); virtual void Unk6B(); virtual void Unk6C(); virtual void Unk6D(); virtual void Unk6E();
    virtual void Unk6F(); virtual void Unk70(); virtual void Unk71(); virtual void Unk72(); virtual void Unk73();
    virtual void Unk74(); virtual void Unk75(); virtual void Unk76(); virtual void Unk77(); virtual void Unk78();
    virtual void Unk79(); virtual void Unk7A(); virtual void Unk7B(); virtual void Unk7C(); virtual void Unk7D();
    virtual void Unk7E(); virtual void Unk7F(); virtual void Unk80(); virtual void Unk81(); virtual void Unk82();
    virtual void Unk83(); virtual void Unk84(); virtual void Unk85(); virtual void Unk86(); virtual void Unk87();
    virtual void Unk88(); virtual void Unk89(); virtual void Unk8A(); virtual void Unk8B();
    // src: reasoned name (the loaded 3D of the reference, or none)
    virtual NiAVObject* GetCurrent3D() const;  // 8C
    virtual void Unk8D(); virtual void Unk8E(); virtual void Unk8F(); virtual void Unk90(); virtual void Unk91();
    virtual void Unk92(); virtual void Unk93(); virtual void Unk94(); virtual void Unk95(); virtual void Unk96();
    virtual void Unk97(); virtual void Unk98(); virtual void Unk99(); virtual void Unk9A(); virtual void Unk9B();
    virtual void Unk9C(); virtual void Unk9D(); virtual void Unk9E(); virtual void Unk9F(); virtual void UnkA0();
    virtual void UnkA1(); virtual void UnkA2(); virtual void UnkA3(); virtual void UnkA4(); virtual void UnkA5();
    virtual void UnkA6(); virtual void UnkA7(); virtual void UnkA8(); virtual void UnkA9(); virtual void UnkAA();
    virtual void UnkAB(); virtual void UnkAC(); virtual void UnkAD(); virtual void UnkAE(); virtual void UnkAF();
    virtual void UnkB0(); virtual void UnkB1(); virtual void UnkB2(); virtual void UnkB3(); virtual void UnkB4();
    virtual void UnkB5(); virtual void UnkB6(); virtual void UnkB7(); virtual void UnkB8(); virtual void UnkB9();
    virtual void UnkBA(); virtual void UnkBB(); virtual void UnkBC(); virtual void UnkBD(); virtual void UnkBE();
    virtual void UnkBF(); virtual void UnkC0(); virtual void UnkC1(); virtual void UnkC2(); virtual void UnkC3();
    virtual void UnkC4(); virtual void UnkC5(); virtual void UnkC6(); virtual void UnkC7(); virtual void UnkC8();
    virtual void UnkC9(); virtual void UnkCA(); virtual void UnkCB();

    void* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; none of its own members is used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (Actor; its first own virtual function follows the shared table in slot CC)
class Actor : public TESObjectREFR
{
public:
    virtual void Resurrect(bool abResetInventory, bool abAttach3D);    // src: PC_PDB_2019 0x140d78d50
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x140023740
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::ICachedErrorMessage; its virtual table pointer only)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();              // src: PC_PDB_2019 0x14270a120
        virtual ~ICachedErrorMessage();     // src: PC_PDB_2019 0x14270a140
        virtual void GetErrorMsg(BSFixedString& aErrorString) const = 0;
    };

    namespace Internal
    {
        // src: PC_PDB_2019 (BSScript::Internal::CachedErrorMessageImpl<const char *>)
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            explicit CachedErrorMessageImpl(T aMessage) : Message(aMessage) {}
            // Builds the message text on first use and hands it out.
            virtual void GetErrorMsg(BSFixedString& aErrorString) const
            {
                static BSFixedString sEmptyString("");
                if (ErrorString == sEmptyString)
                    ErrorString = Message;
                aErrorString = ErrorString;
            }

            T Message;                          // 08
            mutable BSFixedString ErrorString;  // 10
        };
    }

    // src: modding-community layout (BSScript::TypeInfo: the raw type shares its storage with the class pointer)
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNoType = 0
        };

        TypeInfo()
        {
            Data.uiComplexType = 0;
            Data.eRawType = kNoType;
        }

        union
        {
            RawType eRawType;
            uintptr_t uiComplexType;
        } Data;     // 00
    };

    // src: PC_PDB_2019 (BSScript::Variable)
    // src: reasoned name (the members: its type at 00 and its value at 08)
    class Variable
    {
    public:
        Variable() { Value.pData = 0; }
        Variable(const Variable& aOther)
        {
            Value.pData = 0;
            Assign(aOther);
        }
        ~Variable();

    private:
        void Assign(const Variable& aOther);    // src: PC_PDB_2019 0x1426f0fb0

    public:
        TypeInfo VarType;   // 00
        union
        {
            int32_t iData;
            float fData;
            bool bData;
            void* pData;
        } Value;            // 08
    };

    // src: RTTI (BSScript::IVirtualMachine)
    // src: reasoned name (PostError, virtual slot 3c: hands an error to the log of a script stack with its severity)
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
        virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
        virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
        virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
        virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
        virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
        virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
        virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
        virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
        virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
        virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
        virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
        virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
        virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
        virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b();
        virtual void PostError(const ICachedErrorMessage& arMessage, uint32_t auiStackID, uint32_t aeSeverity);  // 3c
    };
}

// src: PC_PDB_2019 (BSTSmartPointer<BSScript::IVirtualMachine>)
template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace GameScript
{
    // src: RTTI (GameScript::DelayFunctor; reference count at 08, the waiting script stack at 0c)
    class DelayFunctor
    {
    public:
        virtual ~DelayFunctor();
        virtual BSScript::Variable operator()() = 0;

        uint32_t uiRefCount;    // 08
        uint32_t uiStackID;     // 0c
    };

    namespace
    {
        // src: RTTI (GameScript::`anonymous namespace'::ResurrectFunctor)
        class ResurrectFunctor : public DelayFunctor
        {
        public:
            virtual ~ResurrectFunctor();
            virtual BSScript::Variable operator()();

            BSPointerHandle<Actor> hActor;                          // 10
            BSTSmartPointer<BSScript::IVirtualMachine> spVM;        // 18
        };
    }
}

// The empty value handed back to the script, the guard of its one-time construction and the function that
// destroys it at exit.
extern BSScript::Variable DAT_145a69250;
extern unsigned int DAT_145a69260;
void __cdecl QNoneValue_2_destroy_noneVar();

// src: PC_PDB_2019 0x141386fa0
BSScript::Variable GameScript::ResurrectFunctor::operator()()
{
    // Look the actor up and bring it back to life, or tell the script it passed no actor.
    // Q14: the looked-up pointer is copied into a second holder that owns the release; one holder that is looked up
    // into and releases the reference itself gets another stack slot and other saved registers.
    NiPointer<Actor> spLookup;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spLookup);
    BSScopedHandleRef<Actor> ptargetActor(spLookup);
    if (!ptargetActor)
    {
        // Q14: the stack and the machine are read into locals before the message is built; passed straight to the
        // call, only the machine is read before the message and the saved registers change.
        uint32_t uiID = uiStackID;
        BSScript::IVirtualMachine* pVM = spVM.get();
        pVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot resurrect a None actor"),
            uiID, 2);
    }
    else
        ptargetActor->Resurrect(true, ptargetActor->GetCurrent3D() != 0);

    // Q14: the function-local static is written out as its guard bit, construction and exit registration; a plain
    // 'static BSScript::Variable noneVar;' gets a guard and exit function of its own instead of the game's.
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        ::new (&DAT_145a69250) BSScript::Variable;
        atexit(QNoneValue_2_destroy_noneVar);
    }
    return DAT_145a69250;
}
}   // namespace f4m_141386fa0

// @f4 0x1413870e0
// GameScript::`anonymous namespace'::ResurrectFunctor::SaveImpl   bgsactorbindings.cpp:419
namespace f4m_1413870f0 {
// src: RTTI (Actor)
class Actor : public TESObjectREFR {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle is cleared and the pointer points at nothing.
// src: PC_PDB_2019 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


class BSStorage;

// Reference counting for objects shared by pointer.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

namespace GameScript {

// src: f4decomp_symbols.json (GameScript::WriteFormIDToSave)
bool WriteFormIDToSave(BSStorage& arStorage, unsigned int auiFormID);

// A script call that waits for the game.  src: PC_PDB_2019 GameScript::DelayFunctor
class DelayFunctor : public BSIntrusiveRefCounted {
public:
    virtual ~DelayFunctor();

protected:
    virtual bool SaveImpl(BSStorage& arStorage) const = 0;

public:
    unsigned int uiStackID;
};

namespace {

// Brings an actor back to life.  src: RTTI (GameScript::`anonymous namespace'::ResurrectFunctor)
class ResurrectFunctor : public DelayFunctor {
protected:
    virtual bool SaveImpl(BSStorage& arStorage) const;

public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTargetActor;
};

// Saves the form ID of the actor to bring back.
// src: PC_PDB_2019 0x1413870f0
bool ResurrectFunctor::SaveImpl(BSStorage& arStorage) const
{
    NiPointer<Actor> sptargetActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTargetActor, sptargetActor);
    return WriteFormIDToSave(arStorage, sptargetActor ? sptargetActor->iFormID : 0);
}

}

}
}   // namespace f4m_1413870f0

// @f4 0x141387350
// GameScript::`anonymous namespace'::mem_Actor_HasPerk   bgsactorbindings.cpp:486
namespace f4m_141387360 {
class BGSPerk;
class Actor
{
public:
    uint8_t GetPerkRank(const BGSPerk* perk);
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* text;
};

namespace BSScript {

class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& message) const = 0;
};

namespace Internal {

template <class Source>
class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    explicit CachedErrorMessageImpl(Source message) : source(message) {}
    virtual void GetErrorMsg(BSFixedString& message) const;

private:
    Source source;
    BSFixedString cachedMessage;
};

}

class IVirtualMachine
{
public:
    virtual void Reserved00();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual void Reserved18();
    virtual void Reserved19();
    virtual void Reserved20();
    virtual void Reserved21();
    virtual void Reserved22();
    virtual void Reserved23();
    virtual void Reserved24();
    virtual void Reserved25();
    virtual void Reserved26();
    virtual void Reserved27();
    virtual void Reserved28();
    virtual void Reserved29();
    virtual void Reserved30();
    virtual void Reserved31();
    virtual void Reserved32();
    virtual void Reserved33();
    virtual void Reserved34();
    virtual void Reserved35();
    virtual void Reserved36();
    virtual void Reserved37();
    virtual void Reserved38();
    virtual void Reserved39();
    virtual void Reserved40();
    virtual void Reserved41();
    virtual void Reserved42();
    virtual void Reserved43();
    virtual void Reserved44();
    virtual void Reserved45();
    virtual void Reserved46();
    virtual void Reserved47();
    virtual void Reserved48();
    virtual void Reserved49();
    virtual void Reserved50();
    virtual void Reserved51();
    virtual void Reserved52();
    virtual void Reserved53();
    virtual void Reserved54();
    virtual void Reserved55();
    virtual void Reserved56();
    virtual void Reserved57();
    virtual void Reserved58();
    virtual void Reserved59();
    virtual void PostError(const ICachedErrorMessage& message, unsigned int stackId, int severity);
};

}

namespace GameScript { namespace {

// src: PC_PDB_2019 0x141387360
bool mem_Actor_HasPerk(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, BGSPerk* arg1)
{
    bool hasPerk = false;
    if (arg1) {
        hasPerk = apSelf->GetPerkRank(arg1) != 0;
    } else {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("HasPerk called with invalid Perk"), auiStackID, 2);
    }
    return hasPerk;
}

}

bool (*const FUN_141387360_ref)(BSScript::IVirtualMachine*, unsigned int, Actor*, BGSPerk*) = &mem_Actor_HasPerk;

}
}   // namespace f4m_141387360

// @f4 0x1413873f0
// GameScript::`anonymous namespace'::mem_Actor_RemovePerk   bgsactorbindings.cpp:503
namespace f4m_141387400 {
extern "C" {
extern void* DAT_142d8dce0[];
extern const char DAT_142d93d18[];
void __fastcall BSScript_ICachedErrorMessage_ctor(void* p);
void __fastcall BSFixedString_ctor(void* dst);
void __fastcall BSFixedString_dtor(void* s);
void __fastcall BSScript_ICachedErrorMessage_dtor(void* p);
void __fastcall Actor_RemovePerk(void* self, void* arg);
}

struct Str_141387400 {
    void* ptr;
    __forceinline void Init() { BSFixedString_ctor(this); }
    __forceinline ~Str_141387400() { BSFixedString_dtor(this); }
};

struct BaseMsg_141387400 {
    const void* vtbl;
    __forceinline BaseMsg_141387400() { BSScript_ICachedErrorMessage_ctor(this); }
    __forceinline ~BaseMsg_141387400() { BSScript_ICachedErrorMessage_dtor(this); }
};

struct Packet_141387400 {
    BaseMsg_141387400 base;
    const char* msg;
    Str_141387400 name;
    __forceinline Packet_141387400(const char* s) {
        base.vtbl = DAT_142d8dce0;
        msg = s;
        name.Init();
    }
};

struct VM_141387400 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void v52() = 0;
    virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void v55() = 0;
    virtual void v56() = 0;
    virtual void v57() = 0;
    virtual void v58() = 0;
    virtual void v59() = 0;
    virtual void ReportError(Packet_141387400* pkt, uint32_t stackId, uint32_t severity) = 0;
};

// Validates the Papyrus script argument, dispatching to the engine helper or logging an error on null.
// src: PC_PDB_2019 0x141387400
void PapyrusDispatch_141387400(VM_141387400* vm, uint32_t stackId, void* self, void* arg) {
    if (arg) {
        Actor_RemovePerk(self, arg); return;
    } else {
        Packet_141387400 pkt(DAT_142d93d18);
        vm->ReportError(&pkt, stackId, 2);
    }
}
}   // namespace f4m_141387400

// @f4 0x1413875f0
// GameScript::`anonymous namespace'::mem_Actor_HasMagicEffectWithKeyword   bgsactorbindings.cpp:560
namespace f4m_141387600 {
class BGSKeyword;
class MagicItem;

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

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
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript

// src: PC_PDB_2019 (MagicTarget)
class MagicTarget
{
public:
    bool HasEffectWithKeyword(const BGSKeyword* apKeyword, MagicItem** appItem);
};

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    char pad000[0x110];
    MagicTarget kMagicTarget;
};

extern const char DAT_142d93d70[];

// GameScript::`anonymous namespace'::mem_Actor_HasMagicEffectWithKeyword
// src: PC_PDB_2019 0x141387600
bool GameScript_mem_Actor_HasMagicEffectWithKeyword(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, BGSKeyword* arg1)
{
    bool bResult = false;
    if (arg1)
    {
        bResult = apSelf->kMagicTarget.HasEffectWithKeyword(arg1, 0);
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142d93d70), auiStackID, BSScript::Severity_Error);
    }
    return bResult;
}
}   // namespace f4m_141387600

// @f4 0x141387690
// GameScript::`anonymous namespace'::mem_Actor_AddSpell   bgsactorbindings.cpp:578
namespace f4m_1413876a0 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

// src: PC_PDB_2019 (TESFullName)
class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual const char* GetFullName() const;
};

// src: PC_PDB_2019 (SpellItem)
class SpellItem
{
public:
    const TESFullName& GetFullNameComponent() const { return *(const TESFullName*)((const char*)this + 0x68); }
};

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    bool AddSpell(SpellItem* apSpell);
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter
{
public:
    bool IsHUDMessageSuppressed() const { return (*((const unsigned char*)this + 0xcf2) & 4) != 0; }
};

namespace SendHUDMessage
{
void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
} // namespace SendHUDMessage

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

extern Actor* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer;
extern const char* DAT_14372e7b0;

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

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
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript



namespace GameScript
{
// src: PC_PDB_2019 0x1413876a0
bool mem_Actor_AddSpell(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, SpellItem* arg1, bool arg2)
{
    bool bResult = false;
    if (arg1)
    {
        bResult = apSelf->AddSpell(arg1);
        if (bResult && apSelf == TESObjectREFR_pPlayerRefr && arg2 && !pPlayer->IsHUDMessageSuppressed())
        {
            char buffer[1024];
            FormatTextBuffer(buffer, sizeof(buffer), "%s %s", arg1->GetFullNameComponent().GetFullName(), DAT_14372e7b0);
            SendHUDMessage::ShowHUDMessage(buffer, 0, true, true);
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot add a None spell to the actor"), auiStackID, BSScript::Severity_Error);
    }
    return bResult;
}
} // namespace GameScript
}   // namespace f4m_1413876a0

// @f4 0x1413877b0
// GameScript::`anonymous namespace'::mem_Actor_HasSpell   bgsactorbindings.cpp:604
namespace f4m_1413877c0 {
// src: RTTI
class SpellItem;

// src: PC_PDB_2019 TESForm
class TESForm
{
public:
    void* vtbl;
    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// src: PC_PDB_2019 0x140e146b0
class Actor
{
public:
    bool HasSpell(SpellItem* apSpell);
};

// src: PC_PDB_2019 BSFixedString
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* pData;
};

namespace BSScript
{
    // src: PC_PDB_2019 BSScript::ErrorLogger
    class ErrorLogger
    {
    public:
        enum Severity
        {
            SEVERITY_INFO = 0,
            SEVERITY_WARNING = 1,
            SEVERITY_ERROR = 2,
            SEVERITY_FATAL = 3
        };
    };

    // src: PC_PDB_2019 BSScript::ICachedErrorMessage
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
    };

    namespace Internal
    {
        // src: symbol map
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) : Message(aMessage) {}
            T Message;
            BSFixedString CachedText;
        };
    }

    // src: PC_PDB_2019 BSScript::IVirtualMachine
    class IVirtualMachine
    {
    public:
        virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
        virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
        virtual void Unk08(); virtual void Unk09(); virtual void Unk0A(); virtual void Unk0B();
        virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F();
        virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13();
        virtual void Unk14(); virtual void Unk15(); virtual void Unk16(); virtual void Unk17();
        virtual void Unk18(); virtual void Unk19(); virtual void Unk1A(); virtual void Unk1B();
        virtual void Unk1C(); virtual void Unk1D(); virtual void Unk1E(); virtual void Unk1F();
        virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23();
        virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27();
        virtual void Unk28(); virtual void Unk29(); virtual void Unk2A(); virtual void Unk2B();
        virtual void Unk2C(); virtual void Unk2D(); virtual void Unk2E(); virtual void Unk2F();
        virtual void Unk30(); virtual void Unk31(); virtual void Unk32(); virtual void Unk33();
        virtual void Unk34(); virtual void Unk35(); virtual void Unk36(); virtual void Unk37();
        virtual void Unk38(); virtual void Unk39(); virtual void Unk3A(); virtual void Unk3B();
        virtual void PostError(const ICachedErrorMessage& arMessage, unsigned int auiStackID,
                               ErrorLogger::Severity aeSeverity);
    };
}

namespace GameScript
{
    // src: PC_PDB_2019 0x141359110
    void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM,
                      unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

    namespace
    {
        // src: PC_PDB_2019 0x1413877c0
        bool mem_Actor_HasSpell(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, TESForm* arg1)
        {
            bool bResult = false;
            if (arg1) {
                if (arg1->cFormType != 0x19) {
                    LogFormError(arg1, "Invalid parameter passed to HasSpell", apVM, auiStackID,
                                 BSScript::ErrorLogger::SEVERITY_ERROR);
                } else {
                    bResult = apSelf->HasSpell(reinterpret_cast<SpellItem*>(arg1));
                }
            } else {
                BSScript::Internal::CachedErrorMessageImpl<const char*> message("No Spell passed to HasSpell");
                apVM->PostError(message, auiStackID, BSScript::ErrorLogger::SEVERITY_ERROR);
            }
            return bResult;
        }
    }
}
}   // namespace f4m_1413877c0

// @f4 0x141388130
// GameScript::`anonymous namespace'::mem_Actor_EquipItem   bgsactorbindings.cpp:902
namespace f4m_141388140 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSScript {
class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning = 1, kError = 2, kFatal = 3 };
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsgAsFixedString(BSFixedString& arMsg) const = 0;
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aMessage) : Message(aMessage) {}
    virtual void GetErrorMsgAsFixedString(BSFixedString& arMsg) const;
    T Message;                 // 08
    BSFixedString CachedMsg;   // 10
};
}

class IVirtualMachine {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual void VUnk020();
    virtual void VUnk021();
    virtual void VUnk022();
    virtual void VUnk023();
    virtual void VUnk024();
    virtual void VUnk025();
    virtual void VUnk026();
    virtual void VUnk027();
    virtual void VUnk028();
    virtual void VUnk029();
    virtual void VUnk030();
    virtual void VUnk031();
    virtual void VUnk032();
    virtual void VUnk033();
    virtual void VUnk034();
    virtual void VUnk035();
    virtual void VUnk036();
    virtual void VUnk037();
    virtual void VUnk038();
    virtual void VUnk039();
    virtual void VUnk040();
    virtual void VUnk041();
    virtual void VUnk042();
    virtual void VUnk043();
    virtual void VUnk044();
    virtual void VUnk045();
    virtual void VUnk046();
    virtual void VUnk047();
    virtual void VUnk048();
    virtual void VUnk049();
    virtual void VUnk050();
    virtual void VUnk051();
    virtual void VUnk052();
    virtual void VUnk053();
    virtual void VUnk054();
    virtual void VUnk055();
    virtual void VUnk056();
    virtual void VUnk057();
    virtual void VUnk058();
    virtual void VUnk059();
    virtual void PostError(const ICachedErrorMessage& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);
};
}

class TESRace;

class TESForm {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual void VUnk020();
    virtual void VUnk021();
    virtual void VUnk022();
    virtual void VUnk023();
    virtual void VUnk024();
    virtual void VUnk025();
    virtual void VUnk026();
    virtual void VUnk027();
    virtual void VUnk028();
    virtual void VUnk029();
    virtual void VUnk030();
    virtual void VUnk031();
    virtual void VUnk032();
    virtual void VUnk033();
    virtual void VUnk034();
    virtual void VUnk035();
    virtual void VUnk036();
    virtual void VUnk037();
    virtual void VUnk038();
    virtual void VUnk039();
    virtual void VUnk040();
    virtual void VUnk041();
    virtual void VUnk042();
    virtual void VUnk043();
    virtual void VUnk044();
    virtual void VUnk045();
    virtual bool IsBoundObject() const;

    uint64_t SourceFiles;          // 08
    uint32_t iFormFlags;           // 10
    uint32_t iFormID;              // 14
    uint16_t sInGameFormFlags;     // 18
    uint8_t cFormType;             // 1a
};

class TESBoundObject : public TESForm {
};

class TESObjectARMO : public TESBoundObject {
public:
    bool UseArmor(TESRace* apRace);
};

class Actor;
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    uint32_t uiHandle;
};
template <int A, int B>
class BSUntypedPointerHandle {
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class Actor {
public:
    ActorHandle GetActorHandle();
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    TESRace* pRace;   // 418
};

class TaskQueueInterface {
public:
    void QueueEquipItem(ActorHandle aActor, TESBoundObject* apItem, bool abPreventRemoval, bool abSilent);
};
extern TaskQueueInterface* TaskQueueInterface_pInstance;   // TaskQueueInterface singleton

extern const char DAT_142d940a8[];   // race-restriction error text
extern const char DAT_142d940e0[];   // DAT_142d940e0
extern const char DAT_142d94108[];   // "Cannot equip a None item"

namespace GameScript {
void LogFormError(const TESForm* apForm, const char* apError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

namespace {
// src: PC_PDB_2019 0x141388140
void mem_Actor_EquipItem(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, TESForm* arg1, bool arg2, bool arg3) {
    if (arg1) {
        if (arg1->IsBoundObject()) {
            if (arg1->cFormType == 0x1d && !static_cast<TESObjectARMO*>(arg1)->UseArmor(apSelf->pRace))
                LogFormError(arg1, DAT_142d940a8, apVM, auiStackID, BSScript::ErrorLogger::kError);
            else
            {
                TaskQueueInterface* pQueue = TaskQueueInterface_pInstance;
                pQueue->QueueEquipItem(apSelf->GetActorHandle(), static_cast<TESBoundObject*>(arg1), arg2, arg3);
            }
        } else {
            LogFormError(arg1, "has no 3d and cannot be equipped", apVM, auiStackID, BSScript::ErrorLogger::kError);
        }
    } else {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142d94108), auiStackID, BSScript::ErrorLogger::kError);
    }
}
}

void* ForceEmit = &mem_Actor_EquipItem;
}
}   // namespace f4m_141388140

// @f4 0x141388610
// GameScript::`anonymous namespace'::mem_Actor_EquipSpell   bgsactorbindings.cpp:997
namespace f4m_141388620 {
class BSFixedString {
public:
    __forceinline BSFixedString() {
        BSFixedString_ctor();
    }
    ~BSFixedString();
    void BSFixedString_ctor();

    void* data;
};

namespace BSScript {

class ICachedErrorMessage;

class IVirtualMachine {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void LogError(const ICachedErrorMessage& message, uint32_t stackID, uint32_t severity);
};

class __declspec(novtable) ICachedErrorMessage {
public:
    __forceinline ICachedErrorMessage() {
        BSScript_ICachedErrorMessage_ctor();
    }
    __forceinline ~ICachedErrorMessage() {
        BSScript_ICachedErrorMessage_dtor();
    }
    virtual void GetErrorMsg(BSFixedString& out) const = 0;

    void BSScript_ICachedErrorMessage_ctor();
    void BSScript_ICachedErrorMessage_dtor();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    __forceinline explicit CachedErrorMessageImpl(T message) : message(message) {}
    virtual void GetErrorMsg(BSFixedString& out) const;

    T message;
    BSFixedString cached;
};

}
}

extern const char DAT_142d941a0[];
class Actor;
class SpellItem;
struct MagicManager;
extern MagicManager* DAT_1459d75c8;
void ActorEquipManager_EquipSpell(MagicManager* manager, Actor* actor, SpellItem* spell, uint32_t source);
void BSScript_IVirtualMachine_PostErrorToLogger(BSScript::IVirtualMachine* vm, const char* message, uint32_t stackID, uint32_t severity);

// Papyrus Actor.EquipSpell.
void GameScript_mem_Actor_EquipSpell(BSScript::IVirtualMachine* vm, uint32_t stackID, Actor* actor, SpellItem* spell, uint32_t source) {
    if (spell) {
        if (source >= 3) {
            BSScript_IVirtualMachine_PostErrorToLogger(vm, DAT_142d941a0, stackID, 2);
        } else {
            ActorEquipManager_EquipSpell(DAT_1459d75c8, actor, spell, source);
        }
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> error("Cannot equip a None spell");
        vm->LogError(error, stackID, 2);
    }
}
}   // namespace f4m_141388620

// @f4 0x141388ae0
// GameScript::`anonymous namespace'::mem_Actor_GetEquippedSpell   bgsactorbindings.cpp:1131
namespace f4m_141388af0 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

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
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript

class SpellItem;

// src: PC_PDB_2019 (MagicItem)
class MagicItem
{
public:
    void* pVTable;
    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    enum SlotTypes
    {
        kLeftHand = 0,
        kRightHand = 1,
        kVoice = 2,
        kPowerOrShout = 3,
        kSlotTypeCount = 4
    };

    SpellItem* GetSelectedSpellPower() const;

    char pad000[0x3e8];
    MagicItem* pSelectedSpell[kSlotTypeCount];
};

// GameScript::`anonymous namespace'::mem_Actor_GetEquippedSpell
// src: PC_PDB_2019 0x141388af0
SpellItem* GameScript_mem_Actor_GetEquippedSpell(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, unsigned int arg1)
{
    SpellItem* pSpell = 0;
    if (arg1 < Actor::kSlotTypeCount)
    {
        Actor::SlotTypes eSlot = (Actor::SlotTypes)arg1;
        MagicItem* pItem = apSelf->pSelectedSpell[eSlot];
        if (pItem)
        {
            if (pItem->cFormType == 0x19)
                pSpell = reinterpret_cast<SpellItem*>(pItem);
        }
        else if (eSlot == Actor::kVoice)
        {
            pSpell = apSelf->GetSelectedSpellPower();
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Invalid casting source specified"), auiStackID, BSScript::Severity_Error);
    }
    return pSpell;
}
}   // namespace f4m_141388af0

// @f4 0x141388cf0
// GameScript::`anonymous namespace'::mem_Actor_GetFactionRank   bgsactorbindings.cpp:1194
namespace f4m_141388d00 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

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
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript

class TESFaction;

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    int GetFactionRank(const TESFaction* apFaction, bool abIsPlayer) const;
};

extern Actor* TESObjectREFR_pPlayerRefr;

// GameScript::`anonymous namespace'::mem_Actor_GetFactionRank
// src: PC_PDB_2019 0x141388d00
int GameScript_mem_Actor_GetFactionRank(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, TESFaction* arg1)
{
    int result = 0;
    if (arg1)
    {
        result = apSelf->GetFactionRank(arg1, apSelf == TESObjectREFR_pPlayerRefr);
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot get the faction rank with a None faction"), auiStackID, BSScript::Severity_Error);
    }
    return result;
}
}   // namespace f4m_141388d00

// @f4 0x141389000
// GameScript::`anonymous namespace'::mem_Actor_HasAssociation   bgsactorbindings.cpp:1319
namespace f4m_141389010 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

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
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript

class BGSAssociationType;

// src: PC_PDB_2019 (TESActorBase)
class TESActorBase
{
};

// src: PC_PDB_2019 (TESNPC)
class TESNPC : public TESActorBase
{
public:
    bool HasAssociationType(BGSAssociationType* apType) const;
};

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    TESActorBase* GetActorBase() const;
};

// src: PC_PDB_2019 (BGSRelationship)
class BGSRelationship
{
public:
    static const BGSRelationship* GetRelationship(const TESNPC* apNPC1, const TESNPC* apNPC2);

    char pad000[0x30];
    BGSAssociationType* pAssociationType;
};

extern const char DAT_142d942f0[];

// GameScript::`anonymous namespace'::mem_Actor_HasAssociation
// src: PC_PDB_2019 0x141389010
bool GameScript_mem_Actor_HasAssociation(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, BGSAssociationType* arg1, Actor* arg2)
{
    bool bResult = false;
    if (arg1)
    {
        TESNPC* pSelfBase = static_cast<TESNPC*>(apSelf->GetActorBase());
        if (arg2)
        {
            const BGSRelationship* pRelationship = BGSRelationship::GetRelationship(pSelfBase, static_cast<TESNPC*>(arg2->GetActorBase()));
            bResult = pRelationship && arg1 == pRelationship->pAssociationType;
        }
        else
        {
            bResult = pSelfBase->HasAssociationType(arg1);
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142d942f0), auiStackID, BSScript::Severity_Error);
    }
    return bResult;
}
}   // namespace f4m_141389010

// @f4 0x1413891e0
// GameScript::`anonymous namespace'::mem_Actor_HasParentRelationship   bgsactorbindings.cpp:1388
namespace f4m_1413891f0 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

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
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript

// src: PC_PDB_2019 (TESActorBase)
class TESActorBase
{
};

// src: PC_PDB_2019 (TESNPC)
class TESNPC : public TESActorBase
{
};

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    TESActorBase* GetActorBase() const;
};

// src: PC_PDB_2019 (BGSRelationship)
class BGSRelationship
{
public:
    static const BGSRelationship* GetRelationship(const TESNPC* apNPC1, const TESNPC* apNPC2);

    char pad000[0x20];
    TESNPC* pParentNPC;
    TESNPC* pChildNPC;
};

extern const char DAT_142d94328[];

// GameScript::`anonymous namespace'::mem_Actor_HasParentRelationship
// src: PC_PDB_2019 0x1413891f0
bool GameScript_mem_Actor_HasParentRelationship(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, Actor* arg1)
{
    bool bResult = false;
    if (arg1)
    {
        TESNPC* pSelfBase = static_cast<TESNPC*>(apSelf->GetActorBase());
        const BGSRelationship* pRelationship = BGSRelationship::GetRelationship(pSelfBase, static_cast<TESNPC*>(arg1->GetActorBase()));
        bResult = pRelationship && pRelationship->pParentNPC == pSelfBase;
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142d94328), auiStackID, BSScript::Severity_Error);
    }
    return bResult;
}
}   // namespace f4m_1413891f0

// @f4 0x141389990
// GameScript::`anonymous namespace'::KillHelper   bgsactorbindings.cpp:1668
namespace f4m_1413899a0 {
class TESForm;
class ActorValueInfo;
class TBO_InstanceData;
class BGSBodyPart;

namespace BSScript
{
class IVirtualMachine;
namespace ErrorLogger
{
enum Severity
{
    kInfo,
    kWarning,
    kError,
    kFatal
};
}
}

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (TBO_InstanceData)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PC_PDB_2019 (NiPointer)
template <class T> class NiPointer
{
public:
    ~NiPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
            delete pOld;
    }

    T* pObject;
};

// src: PC_PDB_2019 (BGSObjectInstance)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    NiPointer<TBO_InstanceData> spInstanceData;
};

// src: PC_PDB_2019 (HitData)
class HitData
{
public:
    HitData();
    ~HitData();

    char pad00[0xc4];
    unsigned int uiFlags;
    char padC8[0x8];
    unsigned int iDamageLimb;
    char padD4[0xc];
};

namespace BGSBodyPartDefs
{
enum LIMB_ENUM
{
    LIMB_TORSO
};
enum CAUSE_OF_DEATH
{
    COD_NONE
};
}

// src: PC_PDB_2019 (BGSBodyPartData)
class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};

// src: PC_PDB_2019 (BGSBodyPart)
class BGSBodyPart
{
public:
    char pad000[0x100];
    ActorValueInfo* pActorValue;
    char pad108[0xc];
    unsigned char ucFlags;
};

enum ACTOR_VALUE_MODIFIER
{
    ACTOR_VALUE_MODIFIER_PERMANENT,
    ACTOR_VALUE_MODIFIER_TEMPORARY,
    ACTOR_VALUE_MODIFIER_DAMAGE
};

// src: PC_PDB_2019 (ActorValueOwner)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo);
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo);
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arInfo, float afValue);
};

// src: PC_PDB_2019 (MagicTarget)
class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual bool AddTarget(void* arData);
    virtual void* GetTargetStatsObject();
    virtual bool MagicTargetIsActor() const;
    virtual bool IsInvulnerable() const;
};

// src: PC_PDB_2019 (TESForm)
enum ACTOR_LIFE_STATE
{
    ACTOR_ALIVE
};

// src: PC_PDB_2019 (TESForm, Actor vtable slots)
class TESForm
{
public:
    virtual void Unk000();  // 0x0
    virtual void Unk008();  // 0x8
    virtual void Unk010();  // 0x10
    virtual void Unk018();  // 0x18
    virtual void Unk020();  // 0x20
    virtual void Unk028();  // 0x28
    virtual void CopyComponent();  // 0x30
    virtual void InitializeData();  // 0x38
    virtual void ClearData();  // 0x40
    virtual void Load();  // 0x48
    virtual void Unk050();  // 0x50
    virtual void LoadEdit();  // 0x58
    virtual void Unk060();  // 0x60
    virtual void AddChange();  // 0x68
    virtual void Unk070();  // 0x70
    virtual void Unk078();  // 0x78
    virtual void CheckSaveGame();  // 0x80
    virtual void SaveGame();  // 0x88
    virtual void LoadGame();  // 0x90
    virtual void InitLoadGame();  // 0x98
    virtual void FinishLoadGame();  // 0xa0
    virtual void Revert();  // 0xa8
    virtual void Unk0B0();  // 0xb0
    virtual void TESForm_GetLastSourceFile();  // 0xb8
    virtual void GetFile();  // 0xc0
    virtual void Unk0C8();  // 0xc8
    virtual void GetFormDetailedString();  // 0xd0
    virtual void Unk0D8();  // 0xd8
    virtual void Unk0E0();  // 0xe0
    virtual void Unk0E8();  // 0xe8
    virtual void Unk0F0();  // 0xf0
    virtual void Unk0F8();  // 0xf8
    virtual void Unk100();  // 0x100
    virtual void IsFlagged();  // 0x108
    virtual void GetObstacle();  // 0x110
    virtual void Unk118();  // 0x118
    virtual void Unk120();  // 0x120
    virtual void Unk128();  // 0x128
    virtual void SetOnLocalMap();  // 0x130
    virtual void Unk138();  // 0x138
    virtual void Unk140();  // 0x140
    virtual void SetAltered();  // 0x148
    virtual void Unk150();  // 0x150
    virtual void Unk158();  // 0x158
    virtual void Unk160();  // 0x160
    virtual void Unk168();  // 0x168
    virtual void Unk170();  // 0x170
    virtual void Unk178();  // 0x178
    virtual void Unk180();  // 0x180
    virtual void IsWater();  // 0x188
    virtual void Unk190();  // 0x190
    virtual void Unk198();  // 0x198
    virtual void Unk1A0();  // 0x1a0
    virtual void GetTextForParsedSubTag();  // 0x1a8
    virtual void Copy();  // 0x1b0
    virtual void BelongsInGroup();  // 0x1b8
    virtual void Unk1C0();  // 0x1c0
    virtual void Unk1C8();  // 0x1c8
    virtual void Unk1D0();  // 0x1d0
    virtual void Unk1D8();  // 0x1d8
    virtual void Unk1E0();  // 0x1e0
    virtual void Unk1E8();  // 0x1e8
    virtual void Unk1F0();  // 0x1f0
    virtual void Unk1F8();  // 0x1f8
    virtual void Unk200();  // 0x200
    virtual void SetFormID();  // 0x208
    virtual void Unk210();  // 0x210
    virtual void Unk218();  // 0x218
    virtual void Unk220();  // 0x220
    virtual void Unk228();  // 0x228
    virtual void Unk230();  // 0x230
    virtual void Unk238();  // 0x238
    virtual void Unk240();  // 0x240
    virtual void Unk248();  // 0x248
    virtual void Predestroy();  // 0x250
    virtual void Unk258();  // 0x258
    virtual void Unk260();  // 0x260
    virtual void GetEditorLocation();  // 0x268
    virtual void Unk270();  // 0x270
    virtual void Unk278();  // 0x278
    virtual void Update3DPosition();  // 0x280
    virtual void UpdateSoundCallBack();  // 0x288
    virtual void SetDialoguewithPlayer();  // 0x290
    virtual void Unk298();  // 0x298
    virtual void Unk2A0();  // 0x2a0
    virtual void Unk2A8();  // 0x2a8
    virtual void Unk2B0();  // 0x2b0
    virtual void Unk2B8();  // 0x2b8
    virtual void Unk2C0();  // 0x2c0
    virtual void Unk2C8();  // 0x2c8
    virtual void DoesFloat();  // 0x2d0
    virtual void Unk2D8();  // 0x2d8
    virtual void Unk2E0();  // 0x2e0
    virtual void SetCurrentScene();  // 0x2e8
    virtual void UpdateInDialogue();  // 0x2f0
    virtual void Unk2F8();  // 0x2f8
    virtual void Unk300();  // 0x300
    virtual void StopCurrentDialogue();  // 0x308
    virtual void FadeCurrentDialogue();  // 0x310
    virtual void Unk318();  // 0x318
    virtual void Unk320();  // 0x320
    virtual void SetActorCause();  // 0x328
    virtual void Unk330();  // 0x330
    virtual void Unk338();  // 0x338
    virtual void GetActorHeightOrRefBound();  // 0x340
    virtual void Unk348();  // 0x348
    virtual void CopyDword2D8To0And2DCTo4And2E0To8();  // 0x350
    virtual void SetStartingPosition();  // 0x358
    virtual void UpdateRefLight();  // 0x360
    virtual void RemoveItem();  // 0x368
    virtual void AddWornOutfitImpl();  // 0x370
    virtual void AddWornItem();  // 0x378
    virtual void ApplyBuildData();  // 0x380
    virtual void DoTrap();  // 0x388
    virtual void SetEquipStateLocked();  // 0x390
    virtual void Unk398();  // 0x398
    virtual void UnequipArmorFromSlot();  // 0x3a0
    virtual void RemoveAllObjectsWorn();  // 0x3a8
    virtual void PostRemoveWornObject();  // 0x3b0
    virtual void Unk3B8();  // 0x3b8
    virtual void Unk3C0();  // 0x3c0
    virtual void AdjustItemWeight();  // 0x3c8
    virtual void AddObjecttoContainer();  // 0x3d0
    virtual void GetLookingAtLocation();  // 0x3d8
    virtual void GetMagicCaster();  // 0x3e0
    virtual void Unk3E8();  // 0x3e8
    virtual void Unk3F0();  // 0x3f0
    virtual void Unk3F8();  // 0x3f8
    virtual void Unk400();  // 0x400
    virtual void GetFaceNodeSkinned();  // 0x408
    virtual void Unk410();  // 0x410
    virtual void Unk418();  // 0x418
    virtual void DetachHavok();  // 0x420
    virtual void InitHavok();  // 0x428
    virtual void Load3D();  // 0x430
    virtual void Release3DRelatedData();  // 0x438
    virtual void Set3D();  // 0x440
    virtual void ShouldBackgroundClone();  // 0x448
    virtual void Unk450();  // 0x450
    virtual void Get3D();  // 0x458
    virtual void Unk460();  // 0x460
    virtual void Unk468();  // 0x468
    virtual void Unk470();  // 0x470
    virtual void PopulateGraphProjectsToLoad();  // 0x478
    virtual void GetTESModel();  // 0x480
    virtual void Unk488();  // 0x488
    virtual void GetPhysicsTransform();  // 0x490
    virtual void GetBoundMin();  // 0x498
    virtual void GetBoundMax();  // 0x4a0
    virtual void Unk4A8();  // 0x4a8
    virtual void Unk4B0();  // 0x4b0
    virtual void GetBehaviorRootData();  // 0x4b8
    virtual void Unk4C0();  // 0x4c0
    virtual void InitNonNPCAnimation();  // 0x4c8
    virtual void CheckAndFixSkinAndBoneOrder();  // 0x4d0
    virtual void ModifyAnimationUpdateData();  // 0x4d8
    virtual void Unk4E0();  // 0x4e0
    virtual void ShouldSaveAnimationOnSaving();  // 0x4e8
    virtual void Unk4F0();  // 0x4f0
    virtual void UpdateAnimation();  // 0x4f8
    virtual void Unk500();  // 0x500
    virtual void Unk508();  // 0x508
    virtual void Unk510();  // 0x510
    virtual void GetCurrentBiped();  // 0x518
    virtual void Unk520();  // 0x520
    virtual void AttachWeapon();  // 0x528
    virtual void RemoveWeapon();  // 0x530
    virtual void CreateInventoryList();  // 0x538
    virtual void Unk540();  // 0x540
    virtual void Unk548();  // 0x548
    virtual void Unk550();  // 0x550
    virtual void MoveHavok();  // 0x558
    virtual void GetLinearVelocity();  // 0x560
    virtual void Unk568();  // 0x568
    virtual void Unk570();  // 0x570
    virtual void Unk578();  // 0x578
    virtual void Unk580();  // 0x580
    virtual void ResetInventory();  // 0x588
    virtual void GetCurrent3D();  // 0x590
    virtual void Unk598();  // 0x598
    virtual void Unk5A0();  // 0x5a0
    virtual void Unk5A8();  // 0x5a8
    virtual void Unk5B0();  // 0x5b0
    virtual void Unk5B8();  // 0x5b8
    virtual void Unk5C0();  // 0x5c0
    virtual void TryMoveToMiddleLow();  // 0x5c8
    virtual void TryChangeSkyCellActorsProcessLevel();  // 0x5d0
    virtual void Unk5D8();  // 0x5d8
    virtual void Unk5E0();  // 0x5e0
    virtual void SaveGameTest();  // 0x5e8
    virtual void Unk5F0();  // 0x5f0
    virtual void SetParentCell();  // 0x5f8
    virtual void IsDead();  // 0x600
    virtual void ProcessInWater();  // 0x608
    virtual void ApplyCurrent();  // 0x610
    virtual void Unk618();  // 0x618
    virtual void InitDefaultWornImpl();  // 0x620
    virtual void Unk628();  // 0x628
    virtual void Unk630();  // 0x630
    virtual void Unk638();  // 0x638
    virtual void Unk640();  // 0x640
    virtual void DrawWeaponMagicHands();  // 0x648
    virtual void SetPosition();  // 0x650
    virtual void KillDying();  // 0x658
    virtual void Resurrect();  // 0x660
    virtual void PutActorInChairBedQuick();  // 0x668
    virtual void PutActorOnMountQuick();  // 0x670
    virtual void Update();  // 0x678
    virtual void UpdateNoAI();  // 0x680
    virtual void UpdateMotionDrivenState();  // 0x688
    virtual void Unk690();  // 0x690
    virtual void PotentiallyFixRagdollState();  // 0x698
    virtual void UpdateNonRenderSafe();  // 0x6a0
    virtual void ShouldHandleEquipNow();  // 0x6a8
    virtual void Unk6B0();  // 0x6b0
    virtual void Unk6B8();  // 0x6b8
    virtual void Unk6C0();  // 0x6c0
    virtual void Unk6C8();  // 0x6c8
    virtual void Unk6D0();  // 0x6d0
    virtual void Unk6D8();  // 0x6d8
    virtual void Unk6E0();  // 0x6e0
    virtual void GetCurrentEyeLevel();  // 0x6e8
    virtual void SetDwordBitAt440Mask8();  // 0x6f0
    virtual void Unk6F8();  // 0x6f8
    virtual void Unk700();  // 0x700
    virtual void Unk708();  // 0x708
    virtual void Unk710();  // 0x710
    virtual void InitiateVampireFeedPackage();  // 0x718
    virtual void InitiateCannibalPackage();  // 0x720
    virtual void GetEyeHeading();  // 0x728
    virtual void GetEyeAngles();  // 0x730
    virtual void GetEyeVector();  // 0x738
    virtual void SetRefraction();  // 0x740
    virtual void Unk748();  // 0x748
    virtual void Unk750();  // 0x750
    virtual void DropObject();  // 0x758
    virtual void PickUpObject();  // 0x760
    virtual void AttachArrow();  // 0x768
    virtual void DetachArrow();  // 0x770
    virtual void ReloadWeapon();  // 0x778
    virtual void UseAmmo();  // 0x780
    virtual void CalculateCachedOwnerIsInCombatantFaction();  // 0x788
    virtual void Unk790();  // 0x790
    virtual void Unk798();  // 0x798
    virtual void Unk7A0();  // 0x7a0
    virtual void InitiateDialogue();  // 0x7a8
    virtual void EndDialogue();  // 0x7b0
    virtual void Unk7B8();  // 0x7b8
    virtual void InitiateFlee();  // 0x7c0
    virtual void InitiateGetUpPackage();  // 0x7c8
    virtual void PutCreatedPackage();  // 0x7d0
    virtual void UpdateAlpha();  // 0x7d8
    virtual void Unk7E0();  // 0x7e0
    virtual void Unk7E8();  // 0x7e8
    virtual void Unk7F0();  // 0x7f0
    virtual void UpdateCombat();  // 0x7f8
    virtual void StopCombat();  // 0x800
    virtual void Unk808();  // 0x808
    virtual void Unk810();  // 0x810
    virtual void WeaponSwingCallBack();  // 0x818
    virtual void SetActorStartingPosition();  // 0x820
    virtual void SetLifeState(ACTOR_LIFE_STATE aeState);  // 0x828
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESForm
{
public:
    bool GetGhost() const;
    void Kill(Actor* apKiller, float afDamage, bool abSendEvent, bool abRagdollInstant);
    BGSBodyPartData* GetBodyPartData() const;
    bool IsDeferredKill();
    void DismemberLimbs(const HitData& arHitData, const BGSObjectInstance& arSource, BGSBodyPartDefs::CAUSE_OF_DEATH aeCause, bool abForce, bool abAllowDecap, bool abExplode);

    char pad008[0x50];
    ActorValueOwner avOwner;
    char pad060[0xb0];
    MagicTarget magicTarget;
    char pad118[0x18];
    unsigned int uiActorStateFlags;
};

namespace GameScript
{
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

// src: PC_PDB_2019 0x1413899a0
void KillHelper(Actor* apSelf, Actor* apKiller, bool abSendEvent, BSScript::IVirtualMachine* apVM, unsigned int auiStackID)
{
    if (apSelf->magicTarget.IsInvulnerable() && !apSelf->GetGhost())
    {
        LogFormError(apSelf, "is invulnerable and cannot be killed.", apVM, auiStackID, BSScript::ErrorLogger::kError);
        return;
    }

    if ((apSelf->uiActorStateFlags & 0x1e0000) == 0xe0000)
        apSelf->SetLifeState(ACTOR_ALIVE);

    apSelf->Kill(apKiller, 0.0f, abSendEvent, false);

    BGSBodyPartData* pBodyPartData = apSelf->GetBodyPartData();
    if (pBodyPartData)
    {
        BGSBodyPart* pPart = pBodyPartData->GetBodyPart(BGSBodyPartDefs::LIMB_TORSO);
        if (pPart && (pPart->ucFlags & 8) && (pPart->ucFlags & 0x40) && !apSelf->IsDeferredKill())
        {
            ActorValueInfo* pActorValue = pPart->pActorValue;
            BGSObjectInstance source(0, 0);
            HitData hitData;
            apSelf->avOwner.ModActorValue(ACTOR_VALUE_MODIFIER_DAMAGE, *pActorValue, apSelf->avOwner.GetActorValue(*pActorValue));
            hitData.uiFlags |= 0x80;
            hitData.iDamageLimb = 0;
            apSelf->DismemberLimbs(hitData, source, BGSBodyPartDefs::COD_NONE, false, false, false);
        }
    }
}
}
}   // namespace f4m_1413899a0

// @f4 0x141389ba0
// GameScript::`anonymous namespace'::mem_Actor_ModFactionRank   bgsactorbindings.cpp:1732
namespace f4m_141389bb0 {
// src: reasoned name unknown; kept as the placeholder.

class TESFaction;

class Actor {
public:
    void ModFactionRank(TESFaction* apFaction, char acModifier, bool abIsPlayer);
};

extern Actor* TESObjectREFR_pPlayerRefr;

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

namespace Internal {

// An error message given as a plain string, cached as a fixed string when needed.
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    explicit CachedErrorMessageImpl(T apMessage) : pMessage(apMessage) {}

    T pMessage;
    BSFixedString kCachedMessage;
};

}

class IVirtualMachine {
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
    virtual void V58();
    virtual void V59();
    virtual void PostError(const ICachedErrorMessage& arMessage, unsigned int auiStackID, int aeSeverity);
};

}

// Papyrus Actor.ModFactionRank: changes the actor's rank in the faction, reporting an error for a None faction.
void GameScript_mem_Actor_ModFactionRank(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, TESFaction* arg1, int arg2)
{
    if (arg1) {
        apSelf->ModFactionRank(arg1, (char)arg2, apSelf == TESObjectREFR_pPlayerRefr);
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> kError("Cannot modify the faction rank with a None faction");
        apVM->PostError(kError, auiStackID, 2);
    }
}
}   // namespace f4m_141389bb0

// @f4 0x141389c50
// GameScript::`anonymous namespace'::MoveToPackLocFunctor::operator()   bgsactorbindings.cpp:1780
namespace f4m_141389c60 {
class HandleManager;

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();                                        // src: PC_PDB_2019 0x141b41ca0
    BSFixedString(const char* apString);                    // src: PC_PDB_2019 0x141b41d40
    ~BSFixedString();                                       // src: PC_PDB_2019 0x141b41e60
    BSFixedString& operator=(const char* apString);         // src: PC_PDB_2019 0x141b41e70
    BSFixedString& operator=(const BSFixedString& arOther); // src: PC_PDB_2019 0x141b41ed0

    // src: reasoned name (pooled strings are equal when they are the same entry)
    bool operator==(const BSFixedString& arOther) const { return pString == arOther.pString; }

    const char* pString;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; none of its own members is used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor;

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    bool IsInstantInteractionInProgress() const;    // src: PC_PDB_2019 0x140e38a80
    void InitActorAnimPose(Actor* apActor);         // src: PC_PDB_2019 0x140e28d10
};

// src: RTTI (Actor)
// src: modding-community layout (the current process at 300)
class Actor : public TESObjectREFR
{
public:
    void InitPackageLocations(bool abFromLoad);     // src: PC_PDB_2019 0x140d88a40

    uint64_t unk30[(0x300 - 0x30) / 8];
    AIProcess* pCurrentProcess; // 300
};
// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x140023740
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::ICachedErrorMessage; its virtual table pointer only)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();              // src: PC_PDB_2019 0x14270a120
        virtual ~ICachedErrorMessage();     // src: PC_PDB_2019 0x14270a140
        virtual void GetErrorMsg(BSFixedString& aErrorString) const = 0;
    };

    namespace Internal
    {
        // src: PC_PDB_2019 (BSScript::Internal::CachedErrorMessageImpl<const char *>)
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            explicit CachedErrorMessageImpl(T aMessage) : Message(aMessage) {}
            // Builds the message text on first use and hands it out.
            virtual void GetErrorMsg(BSFixedString& aErrorString) const
            {
                static BSFixedString sEmptyString("");
                if (ErrorString == sEmptyString)
                    ErrorString = Message;
                aErrorString = ErrorString;
            }

            T Message;                          // 08
            mutable BSFixedString ErrorString;  // 10
        };
    }

    // src: modding-community layout (BSScript::TypeInfo: the raw type shares its storage with the class pointer)
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNoType = 0
        };

        TypeInfo()
        {
            Data.uiComplexType = 0;
            Data.eRawType = kNoType;
        }

        union
        {
            RawType eRawType;
            uintptr_t uiComplexType;
        } Data;     // 00
    };

    // src: PC_PDB_2019 (BSScript::Variable)
    // src: reasoned name (the members: its type at 00 and its value at 08)
    class Variable
    {
    public:
        Variable() { Value.pData = 0; }
        Variable(const Variable& aOther)
        {
            Value.pData = 0;
            Assign(aOther);
        }
        ~Variable();

    private:
        void Assign(const Variable& aOther);    // src: PC_PDB_2019 0x1426f0fb0

    public:
        TypeInfo VarType;   // 00
        union
        {
            int32_t iData;
            float fData;
            bool bData;
            void* pData;
        } Value;            // 08
    };

    // src: PC_PDB_2019 (BSScript::ErrorLogger)
    class ErrorLogger
    {
    public:
        // src: reasoned name (the severities of a logged script error)
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    };

    // src: RTTI (BSScript::IVirtualMachine)
    // src: reasoned name (PostError, virtual slot 3c: hands an error to the log of a script stack with its severity)
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
        virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
        virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
        virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
        virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
        virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
        virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
        virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
        virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
        virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
        virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
        virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
        virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
        virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
        virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b();
        virtual void PostError(const ICachedErrorMessage& arMessage, uint32_t auiStackID,
            ErrorLogger::Severity aeSeverity);  // 3c

        // src: PC_PDB_2019 0x141394e60 (BSScript::IVirtualMachine::PostErrorToLogger<char const [74]>)
        template <class T>
        void PostErrorToLogger(const T& aMessage, uint32_t auiStackID, ErrorLogger::Severity aeSeverity) const;
    };
}

// src: PC_PDB_2019 (BSTSmartPointer<BSScript::IVirtualMachine>)
template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace GameScript
{
    // src: RTTI (GameScript::DelayFunctor; reference count at 08, the waiting script stack at 0c)
    class DelayFunctor
    {
    public:
        virtual ~DelayFunctor();
        virtual BSScript::Variable operator()() = 0;

        uint32_t uiRefCount;    // 08
        uint32_t uiStackID;     // 0c
    };

    namespace
    {
        // src: RTTI (GameScript::`anonymous namespace'::MoveToPackLocFunctor)
        class MoveToPackLocFunctor : public DelayFunctor
        {
        public:
            virtual ~MoveToPackLocFunctor();
            virtual BSScript::Variable operator()();

            BSPointerHandle<Actor> hActor;                          // 10
            BSTSmartPointer<BSScript::IVirtualMachine> spVM;        // 18
        };
    }
}

// The empty value handed back to the script, the guard of its one-time construction and the function that
// destroys it at exit.
extern BSScript::Variable DAT_145a69250;
extern unsigned int DAT_145a69260;
void __cdecl QNoneValue_2_destroy_noneVar();

// src: PC_PDB_2019 0x141389c60
BSScript::Variable GameScript::MoveToPackLocFunctor::operator()()
{
    // Look the actor up and send it back to its package location, or tell the script why it cannot be moved.
    // Q14: the looked-up pointer is copied into a second holder that owns the release; one holder that is looked up
    // into and releases the reference itself gets another stack slot and other saved registers.
    NiPointer<Actor> spLookup;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spLookup);
    BSScopedHandleRef<Actor> spactorToMove(spLookup);
    if (!spactorToMove)
    {
        // Q14: the stack and the machine are read into locals before the message is built; passed straight to the
        // call, the saved registers change and the function is two bytes shorter.
        uint32_t uiID = uiStackID;
        BSScript::IVirtualMachine* pVM = spVM.get();
        pVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(
            "Cannot move a None actor to its package location"), uiID, BSScript::ErrorLogger::kError);
    }
    else
    {
        AIProcess* pProcess = spactorToMove->pCurrentProcess;
        if (!pProcess)
        {
            // An actor without a process has no package to move it by.
            spVM->PostErrorToLogger(
                "Cannot move an actor that does not have a process to its package location", uiStackID,
                BSScript::ErrorLogger::kError);
        }
        else
        {
            // Reset its package locations and, unless an instant interaction is running, its animation pose.
            spactorToMove->InitPackageLocations(false);
            if (!pProcess->IsInstantInteractionInProgress())
                pProcess->InitActorAnimPose(spactorToMove);
        }
    }

    // Q14: the function-local static is written out as its guard bit, construction and exit registration; a plain
    // 'static BSScript::Variable noneVar;' gets a guard and exit function of its own instead of the game's.
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        ::new (&DAT_145a69250) BSScript::Variable;
        atexit(QNoneValue_2_destroy_noneVar);
    }
    return DAT_145a69250;
}
}   // namespace f4m_141389c60

// @f4 0x141389dc0
// GameScript::`anonymous namespace'::MoveToPackLocFunctor::SaveImpl   bgsactorbindings.cpp:1809
namespace f4m_141389dd0 {
// src: PC_PDB_2019 0x141389dd0

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

struct ActorForm {
    virtual ~ActorForm();
    uint8_t formFields[0xc];
    uint32_t formID;
    uint8_t remainingFormFields[8];
};
struct Actor : ActorForm, BSHandleRefObject {};

class BSStorage;
namespace GameScript { namespace {
struct MoveToPackLocFunctor {
    bool SaveImpl(BSStorage& storage) const;
    uint8_t functorState[0x10];
    uint32_t handle;
};

} }
void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, Actor** object);   // handle -> object (takes a reference)
namespace GameScript { bool WriteFormIDToSave(BSStorage&, uint32_t); }

struct ActorPtr {
    Actor* actor;
    ActorPtr(Actor* value) : actor(value) {}
    ~ActorPtr() {
        if (actor) {
            BSHandleRefObject* ref = actor;
            if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0) ref->DeleteThis();
        }
    }
};
bool GameScript::MoveToPackLocFunctor::SaveImpl(BSStorage& storage) const {
    Actor* object = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&handle, &object);
    ActorPtr ptr(object);
    uint32_t id = ptr.actor ? ptr.actor->formID : 0;
    return WriteFormIDToSave(storage, id);
}
}   // namespace f4m_141389dd0

// @f4 0x141389f20
// GameScript::`anonymous namespace'::latentMem_Actor_MoveToPackageLocation   bgsactorbindings.cpp:1854
namespace f4m_141389f30 {
// MoveToPackageLocation latent: built on the latentMem_Actor_Resurrect recipe (0x14138a4e0) with the
// hand-written noneVar static (DAT_145a69250 / guard DAT_145a69260 / atexit stub QNoneValue_2_destroy_noneVar).


template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* pPtr;
};


class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unknown001();
    virtual void Unknown002();
    virtual void Unknown003();
    virtual void Unknown004();
    virtual void Unknown005();
    virtual void Unknown006();
    virtual void Unknown007();
    virtual void Unknown008();
    virtual void Unknown009();
    virtual void Unknown010();
    virtual void Unknown011();
    virtual void Unknown012();
    virtual void Unknown013();
    virtual void Unknown014();
    virtual void Unknown015();
    virtual void Unknown016();
    virtual void Unknown017();
    virtual void Unknown018();
    virtual void Unknown019();
    virtual void Unknown020();
    virtual void Unknown021();
    virtual void Unknown022();
    virtual void Unknown023();
    virtual void Unknown024();
    virtual void Unknown025();
    virtual void Unknown026();
    virtual void Unknown027();
    virtual void Unknown028();
    virtual void Unknown029();
    virtual void Unknown030();
    virtual void Unknown031();
    virtual void Unknown032();
    virtual void Unknown033();
    virtual void Unknown034();
    virtual void Unknown035();
    virtual void Unknown036();
    virtual void Unknown037();
    virtual void Unknown038();
    virtual void Unknown039();
    virtual void Unknown040();
    virtual void Unknown041();
    virtual void Unknown042();
    virtual void Unknown043();
    virtual void Unknown044();
    virtual void Unknown045();
    virtual void Unknown046();
    virtual void Unknown047();
    virtual void Unknown048();
    virtual void Unknown049();
    virtual void Unknown050();
    virtual void Unknown051();
    virtual void Unknown052();
    virtual void Unknown053();
    virtual void Unknown054();
    virtual void Unknown055();
    virtual void Unknown056();
    virtual void Unknown057();
    virtual void Unknown058();
    virtual void Unknown059();
    virtual void Unknown060();
    virtual void Unknown061();
    virtual void Unknown062();
    virtual void Unknown063();
    virtual void Unknown064();
    virtual void Unknown065();
    virtual void Unknown066();
    virtual void Unknown067();
    virtual void Unknown068();
    virtual void Unknown069();
    virtual void Unknown070();
    virtual void Unknown071();
    virtual void Unknown072();
    virtual void Unknown073();
    virtual void Unknown074();
    virtual void Unknown075();
    virtual void Unknown076();
    virtual void Unknown077();
    virtual void Unknown078();
    virtual void Unknown079();
    virtual void Unknown080();
    virtual void Unknown081();
    virtual void Unknown082();
    virtual void Unknown083();
    virtual void Unknown084();
    virtual void Unknown085();
    virtual void Unknown086();
    virtual void Unknown087();
    virtual void Unknown088();
    virtual void Unknown089();
    virtual void Unknown090();
    virtual void Unknown091();
    virtual void Unknown092();
    virtual void Unknown093();
    virtual void Unknown094();
    virtual void Unknown095();
    virtual void Unknown096();
    virtual void Unknown097();
    virtual void Unknown098();
    virtual void Unknown099();
    virtual void Unknown100();
    virtual void Unknown101();
    virtual void Unknown102();
    virtual void Unknown103();
    virtual void Unknown104();
    virtual void Unknown105();
    virtual void Unknown106();
    virtual void Unknown107();
    virtual void Unknown108();
    virtual void Unknown109();
    virtual void Unknown110();
    virtual void Unknown111();
    virtual void Unknown112();
    virtual void Unknown113();
    virtual void Unknown114();
    virtual void Unknown115();
    virtual void Unknown116();
    virtual void Unknown117();
    virtual void Unknown118();
    virtual void Unknown119();
    virtual void Unknown120();
    virtual void Unknown121();
    virtual void Unknown122();
    virtual void Unknown123();
    virtual void Unknown124();
    virtual void Unknown125();
    virtual void Unknown126();
    virtual void Unknown127();
    virtual void Unknown128();
    virtual void Unknown129();
    virtual void Unknown130();
    virtual void Unknown131();
    virtual void Unknown132();
    virtual void Unknown133();
    virtual void Unknown134();
    virtual void Unknown135();
    virtual void Unknown136();
    virtual void Unknown137();
    virtual void Unknown138();
    virtual void Unknown139();
    virtual void Unknown140();
    virtual void Unknown141();
    virtual void Unknown142();
    virtual void Unknown143();
    virtual void Unknown144();
    virtual void Unknown145();
    virtual void Unknown146();
    virtual void Unknown147();
    virtual void Unknown148();
    virtual void Unknown149();
    virtual void Unknown150();
    virtual void Unknown151();
    virtual void Unknown152();
    virtual void Unknown153();
    virtual void Unknown154();
    virtual void Unknown155();
    virtual void Unknown156();
    virtual void Unknown157();
    virtual void Unknown158();
    virtual void Unknown159();
    virtual void Unknown160();
    virtual void Unknown161();
    virtual void Unknown162();
    virtual void Unknown163();
    virtual void Unknown164();
    virtual void Unknown165();
    virtual void Unknown166();
    virtual void Unknown167();
    virtual void Unknown168();
    virtual void Unknown169();
    virtual void Unknown170();
    virtual void Unknown171();
    virtual void Unknown172();
    virtual void Unknown173();
    virtual void Unknown174();
    virtual void Unknown175();
    virtual void Unknown176();
    virtual void Unknown177();
    virtual void Unknown178();
    virtual void Unknown179();
    virtual void Unknown180();
    virtual void Unknown181();
    virtual void Unknown182();
    virtual void Unknown183();
    virtual void Unknown184();
    virtual void Unknown185();
    virtual void Unknown186();
    virtual void Unknown187();
    virtual void Unknown188();
    virtual void Unknown189();
    virtual void Unknown190();
    virtual void Unknown191();
    // slot 0xC0 (+0x600); name from the modding community
    virtual bool IsDead(bool abNotEssential) const;
};

class TESObjectREFR : public TESForm
{
public:
    bool CanBeMoved();
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor> GetActorHandle();
};

namespace BSScript
{
    namespace ErrorLogger
    {
        // Only the value this function uses is named; the name is a guess.
        enum Severity
        {
            kError = 2
        };
    }

    // The type of a script value; the low dword holds the raw type for the simple types.
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone
        };

        TypeInfo(RawType eType) { uiData = 0; eRawType = eType; }

        union
        {
            RawType eRawType;
            uint64_t uiData;   // the whole word; the complex types keep a pointer here
        };
    };

    // A script value.
    class Variable
    {
    public:
        Variable() : kType(TypeInfo::kNone) { kValue.i = 0; }
        ~Variable() { Cleanup(); }

        TypeInfo kType;
        union
        {
            int64_t i;
        } kValue;   // the value union; only the integer view is used here

    private:
        void Cleanup();
    };

    // The script virtual machine. Only the slot this function uses is named.
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        // Slots 1 to 48 are not used here.
        virtual void Unknown01(); virtual void Unknown02(); virtual void Unknown03(); virtual void Unknown04();
        virtual void Unknown05(); virtual void Unknown06(); virtual void Unknown07(); virtual void Unknown08();
        virtual void Unknown09(); virtual void Unknown10(); virtual void Unknown11(); virtual void Unknown12();
        virtual void Unknown13(); virtual void Unknown14(); virtual void Unknown15(); virtual void Unknown16();
        virtual void Unknown17(); virtual void Unknown18(); virtual void Unknown19(); virtual void Unknown20();
        virtual void Unknown21(); virtual void Unknown22(); virtual void Unknown23(); virtual void Unknown24();
        virtual void Unknown25(); virtual void Unknown26(); virtual void Unknown27(); virtual void Unknown28();
        virtual void Unknown29(); virtual void Unknown30(); virtual void Unknown31(); virtual void Unknown32();
        virtual void Unknown33(); virtual void Unknown34(); virtual void Unknown35(); virtual void Unknown36();
        virtual void Unknown37(); virtual void Unknown38(); virtual void Unknown39(); virtual void Unknown40();
        virtual void Unknown41(); virtual void Unknown42(); virtual void Unknown43(); virtual void Unknown44();
        virtual void Unknown45(); virtual void Unknown46(); virtual void Unknown47(); virtual void Unknown48();
        // src: modding community (slot 0x31)
        virtual void ReturnFromLatent(uint32_t uiStackID, const Variable& kValue);

        template <class T>
        void PostErrorToLogger(T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;
    };
}

namespace GameScript
{
    void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM,
                      unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

    // A script call run later on the main thread. Field names are guesses.
    class DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        DelayFunctor(unsigned int auiStackID) : uiStackID(auiStackID) {}
        virtual ~DelayFunctor();

        unsigned int uiStackID;
    };
}

class GameVM
{
public:
    bool QueuePostRenderCall(const BSTSmartPointer<GameScript::DelayFunctor>& arFunctor);
};

extern GameVM* DAT_1458d3308;   // the GameVM singleton
extern Actor* TESObjectREFR_pPlayerRefr;    // the player
extern const char DAT_142d945b0[];     // "cannot be moved"
extern const char DAT_142d945c0[45];   // "Cannot move the player because they are dead"

extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void QNoneValue_2_destroy_noneVar();

namespace GameScript
{
    namespace
    {
        // Moves an actor to its package location on the main thread. Field names are guesses.
        class MoveToPackLocFunctor : public DelayFunctor
        {
        public:
            MoveToPackLocFunctor(const BSPointerHandle<Actor>& ahActor, BSScript::IVirtualMachine* apVM,
                                 unsigned int auiStackID)
                : DelayFunctor(auiStackID), hActor(ahActor), spVM(apVM)
            {
            }

            static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }

            BSPointerHandle<Actor> hActor;
            BSTSmartPointer<BSScript::IVirtualMachine> spVM;
        };

        // src: PC_PDB_2019 0x141389f30
        bool latentMem_Actor_MoveToPackageLocation(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf)
        {
            bool bResult = true;
            bool bIsPlayer = apSelf == TESObjectREFR_pPlayerRefr;
            bool bReturnNone = true;
            if (!apSelf->CanBeMoved())
            {
                LogFormError(apSelf, DAT_142d945b0, apVM, auiStackID, BSScript::ErrorLogger::kError);
            }
            else if (bIsPlayer && apSelf->IsDead(false))
            {
                apVM->PostErrorToLogger(DAT_142d945c0, auiStackID, BSScript::ErrorLogger::kError);
            }
            else
            {
                BSTSmartPointer<DelayFunctor> spFunctor(new MoveToPackLocFunctor(apSelf->GetActorHandle(), apVM, auiStackID));
                bResult = DAT_1458d3308->QueuePostRenderCall(spFunctor);
                bReturnNone = false;
            }
            if (bReturnNone)
            {
                if (!(DAT_145a69260 & 1))
                {
                    DAT_145a69260 |= 1;
                    ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
                    atexit(QNoneValue_2_destroy_noneVar);
                }
                apVM->ReturnFromLatent(auiStackID, DAT_145a69250);
            }
            return bResult;
        }
    }
}
}   // namespace f4m_141389f30

// @f4 0x14138a0f0
// GameScript::`anonymous namespace'::latentMem_Actor_PathToReference   bgsactorbindings.cpp:1903
namespace f4m_14138a100 {
class Actor : public TESObjectREFR {
public:
    unsigned int SetPathfindingGoalWithEvent(TESObjectREFR& arTarget, float afSpeed);
};

namespace BSScript {

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    TypeInfo() {}
    TypeInfo(RawType aType) {
        raw = 0;
        type = aType;
    }

    RawType GetRawType() const;

    union {
        uint64_t raw;
        RawType type;
    };
};

class Variable {
public:
    Variable(TypeInfo aType) : varType(aType), uValue(0) {}
    ~Variable() {
        Cleanup();
    }

    void SetBool(bool abValue) {
        if (varType.GetRawType() == TypeInfo::kBool) {
            uValue = abValue ? 1 : 0;
        }
    }

private:
    void Cleanup();

    TypeInfo varType;
    uint64_t uValue;
};

class IVirtualMachine {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void ReturnFromLatent(unsigned int auiStackID, const Variable& arReturnValue);
};

} // namespace BSScript

namespace GameScript {

class PathingCallbackMgr {
public:
    bool AddLatent(unsigned int auiReqID, BSScript::IVirtualMachine* apVM, unsigned int auiStackID);
};

void LogFormError(const TESForm* apForm, const char* apMessage,
                  BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                  BSScript::ErrorLogger::Severity aeSeverity);

} // namespace GameScript

extern GameScript::PathingCallbackMgr* DAT_145adcf30;

bool GameScript_latentMem_Actor_PathToReference(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                   Actor* apSelf, TESObjectREFR* arg1, float arg2) {
    if (arg1) {
        unsigned int uiReqID = apSelf->SetPathfindingGoalWithEvent(*arg1, arg2);
        if (uiReqID != 0xFFFFFFFF && DAT_145adcf30->AddLatent(uiReqID, apVM, auiStackID)) {
            return true;
        }
        GameScript::LogFormError(apSelf, "Could not build path",
                                 apVM, auiStackID, BSScript::ErrorLogger::kError);
    } else {
        GameScript::LogFormError(apSelf, "Destination is none, cannot path to none",
                                 apVM, auiStackID, BSScript::ErrorLogger::kError);
    }

    BSScript::Variable ret(BSScript::TypeInfo::kBool);
    ret.SetBool(false);
    apVM->ReturnFromLatent(auiStackID, ret);
    return true;
}
}   // namespace f4m_14138a100

// @f4 0x14138a320
// GameScript::`anonymous namespace'::mem_Actor_RemoveFromAllFactions   bgsactorbindings.cpp:1976
namespace f4m_14138a330 {
class BSExtraData;
class ExtraDataList;
class TESFaction;

BSExtraData* GetFactionChangesExtraData(const ExtraDataList* list);

// src: symbol (?GetUsesLeveledTemplate@TESActorBaseData@@QEBA_NI@Z)
class TESActorBaseData
{
public:
    bool GetUsesLeveledTemplate(unsigned int depth) const;

    bool IsFlag5() const { return (flags >> 5) & 1; }

    void* vtable;
    uint32_t flags;
};

struct TESNPC_FUN_14138a330
{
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
    uint64_t unk60;
    TESActorBaseData actorData;
};

struct FactionSource_FUN_14138a330
{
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
};

class Actor_FUN_14138a330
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D(uint32_t flags);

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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    ExtraDataList* extraList;
};

BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);

// The block of a small array: a flag in the capacity says the items sit in the local buffer.
struct FactionSmallAllocator
{
    // The top bit of the capacity says the items sit in the local buffer.
    TESFaction** Items() { return ((capacity & 0x80000000) != 0) ? local : data; }
    bool IsLocal() const { return (int32_t)capacity < 0; }

    uint32_t capacity;
    union {
        TESFaction** data;
        TESFaction* local[128];
    };
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(FactionSmallAllocator* allocator);

struct FactionSmallArray
{
    FactionSmallArray()
    {
        // Capacity 0, items in the local buffer.
        allocator.capacity &= 0x80000000;
        allocator.capacity |= 0x80000000;
        BSTArrayBase_ctor(&base);
    }
    ~FactionSmallArray()
    {
        TESFaction** items = allocator.IsLocal() ? allocator.local : allocator.data;
        if (items) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    TESFaction** begin()
    {
        return base.size <= 0 ? 0 : allocator.Items();
    }
    TESFaction** end()
    {
        return base.size <= 0 ? 0 : allocator.Items() + base.size;
    }

    FactionSmallAllocator allocator;
    BSTArrayBase base;
};

TESNPC_FUN_14138a330* Actor_GetNPC(Actor_FUN_14138a330* actor);
FactionSource_FUN_14138a330* Actor_GetActorBase(Actor_FUN_14138a330* actor);
void FactionUtil_CopyFactionArray(FactionSmallArray* array, uint64_t* source);
void TESActorBaseData_SetFactionRank(TESActorBaseData* data, TESFaction* faction, int8_t rank);
void ExtraDataList_AddFactionChangesExtra(ExtraDataList* list);
void ExtraFactionChanges_ExpelFromAllFactions(BSExtraData* extra, FactionSource_FUN_14138a330* source);
void Actor_UpdateCachedFactionData(Actor_FUN_14138a330* actor);

void GameScript_mem_Actor_RemoveFromAllFactions(void* unused1, void* unused2, Actor_FUN_14138a330* actor)
{
    actor->Unk0D(0x80000000);
    TESNPC_FUN_14138a330* npc = Actor_GetNPC(actor);
    if (npc && npc->actorData.IsFlag5() && !npc->actorData.GetUsesLeveledTemplate(0xffffffff)) {
        FactionSource_FUN_14138a330* source = Actor_GetActorBase(actor);
        FactionSmallArray factions;
        FactionUtil_CopyFactionArray(&factions, &source->unkB8);
        TESFaction** it = factions.begin();
        TESFaction** end = factions.end();
        for (; it != end; ++it)
            TESActorBaseData_SetFactionRank(&npc->actorData, *it, -1);
    } else {
        BSExtraData* extra = GetFactionChangesExtraData(actor->extraList);
        if (!extra) {
            ExtraDataList_AddFactionChangesExtra(actor->extraList);
            extra = GetFactionChangesExtraData(actor->extraList);
        }
        ExtraFactionChanges_ExpelFromAllFactions(extra, Actor_GetActorBase(actor));
    }
    return Actor_UpdateCachedFactionData(actor);
}
}   // namespace f4m_14138a330

// @f4 0x14138a4d0
// GameScript::`anonymous namespace'::latentMem_Actor_Resurrect   bgsactorbindings.cpp:2014
namespace f4m_14138a4e0 {
// Built on the 2026-11-30 best attempt (another contributor; its code bytes were already identical) with the hand-written
// noneVar static (DAT_145a69250 / guard DAT_145a69260 / atexit stub QNoneValue_2_destroy_noneVar), the error literal as DAT_142d946a0
// and the shared MemoryManager.h in place of a private copy.


template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* pPtr;
};


class TESForm
{
};

class TESObjectREFR : public TESForm
{
public:
    bool GetEditorDead() const;
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor> GetActorHandle();
};

namespace BSScript
{
    namespace ErrorLogger
    {
        // Only the value this function uses is named; the name is a guess.
        enum Severity
        {
            kError = 2
        };
    }

    // The type of a script value; the low dword holds the raw type for the simple types.
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone
        };

        TypeInfo(RawType eType) { uiData = 0; eRawType = eType; }

        union
        {
            RawType eRawType;
            uint64_t uiData;   // the whole word; the complex types keep a pointer here
        };
    };

    // A script value.
    class Variable
    {
    public:
        Variable() : kType(TypeInfo::kNone) { kValue.i = 0; }
        ~Variable() { Cleanup(); }

        TypeInfo kType;
        union
        {
            int64_t i;
        } kValue;   // the value union; only the integer view is used here

    private:
        void Cleanup();
    };

    // The script virtual machine. Only the slot this function uses is named.
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        // Slots 1 to 48 are not used here.
        virtual void Unknown01(); virtual void Unknown02(); virtual void Unknown03(); virtual void Unknown04();
        virtual void Unknown05(); virtual void Unknown06(); virtual void Unknown07(); virtual void Unknown08();
        virtual void Unknown09(); virtual void Unknown10(); virtual void Unknown11(); virtual void Unknown12();
        virtual void Unknown13(); virtual void Unknown14(); virtual void Unknown15(); virtual void Unknown16();
        virtual void Unknown17(); virtual void Unknown18(); virtual void Unknown19(); virtual void Unknown20();
        virtual void Unknown21(); virtual void Unknown22(); virtual void Unknown23(); virtual void Unknown24();
        virtual void Unknown25(); virtual void Unknown26(); virtual void Unknown27(); virtual void Unknown28();
        virtual void Unknown29(); virtual void Unknown30(); virtual void Unknown31(); virtual void Unknown32();
        virtual void Unknown33(); virtual void Unknown34(); virtual void Unknown35(); virtual void Unknown36();
        virtual void Unknown37(); virtual void Unknown38(); virtual void Unknown39(); virtual void Unknown40();
        virtual void Unknown41(); virtual void Unknown42(); virtual void Unknown43(); virtual void Unknown44();
        virtual void Unknown45(); virtual void Unknown46(); virtual void Unknown47(); virtual void Unknown48();
        // src: modding community (slot 0x31)
        virtual void ReturnFromLatent(uint32_t uiStackID, const Variable& kValue);
    };
}

namespace GameScript
{
    void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM,
                      unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

    // A script call run later on the main thread. Field names are guesses.
    class DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        DelayFunctor(unsigned int auiStackID) : uiStackID(auiStackID) {}
        virtual ~DelayFunctor();

        unsigned int uiStackID;
    };
}

class GameVM
{
public:
    bool QueuePostRenderCall(const BSTSmartPointer<GameScript::DelayFunctor>& arFunctor);
};

extern GameVM* DAT_1458d3308;   // the GameVM singleton

extern const char DAT_142d946a0[];
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void QNoneValue_2_destroy_noneVar();

namespace GameScript
{
    namespace
    {
        // Brings an actor back to life on the main thread. Field names are guesses.
        class ResurrectFunctor : public DelayFunctor
        {
        public:
            ResurrectFunctor(const BSPointerHandle<Actor>& ahActor, BSScript::IVirtualMachine* apVM,
                             unsigned int auiStackID)
                : DelayFunctor(auiStackID), hActor(ahActor), spVM(apVM)
            {
            }

            static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }

            BSPointerHandle<Actor> hActor;
            BSTSmartPointer<BSScript::IVirtualMachine> spVM;
        };

        // src: PC_PDB_2019 0x14138a4e0
        bool latentMem_Actor_Resurrect(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf)
        {
            bool bResult = true;
            if (apSelf->GetEditorDead())
            {
                LogFormError(apSelf,
                             DAT_142d946a0, apVM, auiStackID,
                             BSScript::ErrorLogger::kError);
                if (!(DAT_145a69260 & 1))
                {
                    DAT_145a69260 |= 1;
                    ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
                    atexit(QNoneValue_2_destroy_noneVar);
                }
                apVM->ReturnFromLatent(auiStackID, DAT_145a69250);
            }
            else
            {
                BSTSmartPointer<DelayFunctor> spFunctor(new ResurrectFunctor(apSelf->GetActorHandle(), apVM, auiStackID));
                bResult = DAT_1458d3308->QueuePostRenderCall(spFunctor);
            }
            return bResult;
        }
    }
}
}   // namespace f4m_14138a4e0

// @f4 0x14138a6d0
// GameScript::`anonymous namespace'::mem_Actor_SendTrespassAlarm   bgsactorbindings.cpp:2060
namespace f4m_14138a6e0 {
extern "C" {
extern void* DAT_142d8dce0[];
extern const char DAT_142d946d8[];
void __fastcall BSScript_ICachedErrorMessage_ctor(void* p);
void __fastcall BSFixedString_ctor(void* dst);
void __fastcall BSFixedString_dtor(void* s);
void __fastcall BSScript_ICachedErrorMessage_dtor(void* p);
void __fastcall Actor_TrespassAlarm(void* arg, void* self, void* sub, uint32_t neg1);
}

struct Str_14138a6e0 {
    void* ptr;
    __forceinline void Init() { BSFixedString_ctor(this); }
    __forceinline ~Str_14138a6e0() { BSFixedString_dtor(this); }
};

struct BaseMsg_14138a6e0 {
    const void* vtbl;
    __forceinline BaseMsg_14138a6e0() { BSScript_ICachedErrorMessage_ctor(this); }
    __forceinline ~BaseMsg_14138a6e0() { BSScript_ICachedErrorMessage_dtor(this); }
};

struct Packet_14138a6e0 {
    BaseMsg_14138a6e0 base;
    const char* msg;
    Str_14138a6e0 name;
    __forceinline Packet_14138a6e0(const char* s) {
        base.vtbl = DAT_142d8dce0;
        msg = s;
        name.Init();
    }
};

struct VM_14138a6e0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void v52() = 0;
    virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void v55() = 0;
    virtual void v56() = 0;
    virtual void v57() = 0;
    virtual void v58() = 0;
    virtual void v59() = 0;
    virtual void ReportError(Packet_14138a6e0* pkt, uint32_t stackId, uint32_t severity) = 0;
};

// Validates the Papyrus script argument, dispatching to the engine helper or logging an error on null.
// src: PC_PDB_2019 0x14138a6e0
void PapyrusDispatch_14138a6e0(VM_14138a6e0* vm, uint32_t stackId, void* self, void* arg) {
    if (arg) {
        Actor_TrespassAlarm(arg, self, *reinterpret_cast<void**>(static_cast<uint8_t*>(self) + 0xe0), 0xffffffffu); return;
    } else {
        Packet_14138a6e0 pkt(DAT_142d946d8);
        vm->ReportError(&pkt, stackId, 2);
    }
}
}   // namespace f4m_14138a6e0

// @f4 0x14138aa30
// GameScript::`anonymous namespace'::mem_Actor_SetEyeTexture   bgsactorbindings.cpp:2166
namespace f4m_14138aa40 {
// Papyrus: swaps the texture set used by an actor's eye geometry.

class BSFixedString
{
public:
    BSFixedString();                       // src: PC_PDB_2019 0x141b41ca0
    BSFixedString(const char* a_string);   // src: PC_PDB_2019 0x141b41d40
    ~BSFixedString();                      // src: PC_PDB_2019 0x141b41e60

    const char* data;
};

class BSGeometry;

class NiAVObject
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
    virtual BSGeometry* IsGeometry();   // src: reasoned name
};

class BSUtilities
{
public:
    // src: PC_PDB_2019 0x141c93980
    static NiAVObject* GetObjectByName(NiAVObject* a_root, const BSFixedString& a_name, bool a_arg3, bool a_arg4);
};

class TESForm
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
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
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual const char* GetFormEditorID() const;   // src: reasoned name
};

class BGSHeadPart : public TESForm
{
public:
    enum HeadPartType
    {
        kMisc,   // src: modding community
        kFace,   // src: modding community
        kEyes    // src: modding community
    };
};

class BGSTextureSet;

class TESNPC
{
public:
    BGSHeadPart* GetHeadPart(BGSHeadPart::HeadPartType a_type);   // src: PC_PDB_2019 0x1405b5730
};

class Actor : public TESForm
{
public:
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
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
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual NiAVObject* Get3D() const;   // src: reasoned name

    TESNPC* GetNPC() const;   // src: PC_PDB_2019 0x140da4320
};

class TaskQueueInterface
{
public:
    void QueueSwapTextures(BSGeometry* a_geometry, BGSTextureSet* a_textureSet);   // src: PC_PDB_2019 0x140d5df60
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern const char DAT_142d94790[];
extern const char DAT_142d947f0[];
extern const char DAT_142d94838[];

namespace BSScript
{
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo,
            kWarning,
            kError,
            kFatal
        };
    };

    // src: RTTI
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();            // src: PC_PDB_2019 0x14270a120
        virtual ~ICachedErrorMessage();   // src: PC_PDB_2019 0x14270a140
        virtual void GetErrorMsg(BSFixedString& a_message) const = 0;   // src: reasoned name
    };

    namespace Internal
    {
        // src: RTTI
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            explicit CachedErrorMessageImpl(T a_source) : source(a_source) {}

            virtual void GetErrorMsg(BSFixedString& a_message) const;

            T source;
            BSFixedString cachedMessage;
        };
    }

    class IVirtualMachine
    {
    public:
        virtual void Unk00() = 0;
        virtual void Unk01() = 0;
        virtual void Unk02() = 0;
        virtual void Unk03() = 0;
        virtual void Unk04() = 0;
        virtual void Unk05() = 0;
        virtual void Unk06() = 0;
        virtual void Unk07() = 0;
        virtual void Unk08() = 0;
        virtual void Unk09() = 0;
        virtual void Unk0A() = 0;
        virtual void Unk0B() = 0;
        virtual void Unk0C() = 0;
        virtual void Unk0D() = 0;
        virtual void Unk0E() = 0;
        virtual void Unk0F() = 0;
        virtual void Unk10() = 0;
        virtual void Unk11() = 0;
        virtual void Unk12() = 0;
        virtual void Unk13() = 0;
        virtual void Unk14() = 0;
        virtual void Unk15() = 0;
        virtual void Unk16() = 0;
        virtual void Unk17() = 0;
        virtual void Unk18() = 0;
        virtual void Unk19() = 0;
        virtual void Unk1A() = 0;
        virtual void Unk1B() = 0;
        virtual void Unk1C() = 0;
        virtual void Unk1D() = 0;
        virtual void Unk1E() = 0;
        virtual void Unk1F() = 0;
        virtual void Unk20() = 0;
        virtual void Unk21() = 0;
        virtual void Unk22() = 0;
        virtual void Unk23() = 0;
        virtual void Unk24() = 0;
        virtual void Unk25() = 0;
        virtual void Unk26() = 0;
        virtual void Unk27() = 0;
        virtual void Unk28() = 0;
        virtual void Unk29() = 0;
        virtual void Unk2A() = 0;
        virtual void Unk2B() = 0;
        virtual void Unk2C() = 0;
        virtual void Unk2D() = 0;
        virtual void Unk2E() = 0;
        virtual void Unk2F() = 0;
        virtual void Unk30() = 0;
        virtual void Unk31() = 0;
        virtual void Unk32() = 0;
        virtual void Unk33() = 0;
        virtual void Unk34() = 0;
        virtual void Unk35() = 0;
        virtual void Unk36() = 0;
        virtual void Unk37() = 0;
        virtual void Unk38() = 0;
        virtual void Unk39() = 0;
        virtual void Unk3A() = 0;
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage& a_message, uint32_t a_stackID, ErrorLogger::Severity a_severity) const = 0;
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage& a_message, ErrorLogger::Severity a_severity) const = 0;
    };
}

namespace GameScript
{
    // src: PC_PDB_2019 0x141359110
    void LogFormError(const TESForm* a_form, const char* a_error, BSScript::IVirtualMachine* a_vm, uint32_t a_stackID, BSScript::ErrorLogger::Severity a_severity);
}

void GameScript_mem_Actor_SetEyeTexture(BSScript::IVirtualMachine* a_vm, uint32_t a_stackID, Actor* a_actor, BGSTextureSet* a_textureSet)
{
    if (a_textureSet) {
        if (a_actor->Get3D()) {
            BGSHeadPart* eyes = a_actor->GetNPC()->GetHeadPart(BGSHeadPart::kEyes);
            if (eyes) {
                NiAVObject* eyesObject = BSUtilities::GetObjectByName(a_actor->Get3D(), BSFixedString(eyes->GetFormEditorID()), true, true);
                BSGeometry* eyesGeometry = eyesObject ? eyesObject->IsGeometry() : 0;
                if (eyesGeometry) {
                    TaskQueueInterface_pInstance->QueueSwapTextures(eyesGeometry, a_textureSet);
                } else {
                    GameScript::LogFormError(a_actor, DAT_142d94790, a_vm, a_stackID, BSScript::ErrorLogger::kError);
                }
            } else {
                GameScript::LogFormError(a_actor, DAT_142d947f0, a_vm, a_stackID, BSScript::ErrorLogger::kError);
            }
        } else {
            GameScript::LogFormError(a_actor, DAT_142d94838, a_vm, a_stackID, BSScript::ErrorLogger::kError);
        }
    } else {
        a_vm->PostCachedErrorToLogger(BSScript::Internal::CachedErrorMessageImpl<const char*>("nullptr TextureSet passed to SetEyeTexture"), a_stackID, BSScript::ErrorLogger::kError);
    }
}
}   // namespace f4m_14138aa40

// @f4 0x14138b140
// GameScript::`anonymous namespace'::mem_Actor_SetRelationshipRank   bgsactorbindings.cpp:2422
namespace f4m_14138b150 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

class TESActorBase : public TESForm
{
};

class TESNPC : public TESActorBase
{
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    TESActorBase* GetActorBase() const;
    TESNPC* GetNPC() const;
    void AddRemoveRelationsonOwnershipFactionsToPlayer(bool abAdd, unsigned int auiRank);
    void ClearCachedFactionFightReaction(Actor* apOther);
};

class PlayerCharacter : public Actor
{
};

// src: PC_PDB_2019 (BGSRelationship)
class BGSRelationship
{
public:
    enum RELATIONSHIP_LEVEL
    {
        LOVER,
        ALLY,
        CONFIDANT,
        FRIEND,
        ACQUAINTANCE,
        RIVAL,
        FOE,
        ENEMY,
        ARCHNEMESIS
    };

    static RELATIONSHIP_LEVEL GetRelationshipLevel(const TESNPC* apNPC1, const TESNPC* apNPC2);
    static RELATIONSHIP_LEVEL NumericValueToRelationship(int aiValue);
    static BGSRelationship* SetRelationshipLevel(TESNPC* apNPC1, TESNPC* apNPC2, RELATIONSHIP_LEVEL aeLevel);
};

// src: PC_PDB_2019 (BGSRelationshipChangeRankEvent)
class BGSRelationshipChangeRankEvent
{
public:
    BGSRelationshipChangeRankEvent(TESObjectREFR* apRef1, TESObjectREFR* apRef2, unsigned int auiOldRank, unsigned int auiNewRank);

    unsigned int hRef1;
    unsigned int hRef2;
    unsigned int uiOldRank;
    unsigned int uiNewRank;
};

extern unsigned int BGSRelationshipChangeRankEvent_uiIndex;

template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (BGSStoryEventManager)
class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager>
{
public:
    unsigned int AddRelationshipChangeRankEvent(const BGSRelationshipChangeRankEvent& arEvent) { return AddEvent(BGSRelationshipChangeRankEvent_uiIndex, &arEvent); }

protected:
    unsigned int AddEvent(unsigned int auiEventIndex, const void* apEvent);
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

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
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript

extern PlayerCharacter* pPlayer;
extern const unsigned int BGSRelationship_iNumericValueForRelationShip[];

namespace GameScript
{
// src: PC_PDB_2019 0x14138b150
void mem_Actor_SetRelationshipRank(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, Actor* arg1, int arg2)
{
    if (arg1)
    {
        TESActorBase* pSelfBase = apSelf->GetActorBase();
        TESActorBase* pOtherBase = arg1->GetActorBase();
        TESNPC* pPlayerBase = pPlayer->GetNPC();
        Actor* pNonPlayer = 0;
        if (pSelfBase == pPlayerBase)
            pNonPlayer = arg1->cFormType == 0x41 ? arg1 : 0;
        else if (pOtherBase == pPlayerBase)
            pNonPlayer = apSelf->cFormType == 0x41 ? apSelf : 0;

        if (pSelfBase && pOtherBase)
        {
            TESNPC* pSelfNPC = static_cast<TESNPC*>(pSelfBase);
            TESNPC* pOtherNPC = static_cast<TESNPC*>(pOtherBase);
            BGSRelationship::RELATIONSHIP_LEVEL eOldLevel = BGSRelationship::GetRelationshipLevel(pSelfNPC, pOtherNPC);
            BGSRelationship::RELATIONSHIP_LEVEL eNewLevel = BGSRelationship::NumericValueToRelationship(arg2);
            if (pNonPlayer)
            {
                if (eOldLevel < BGSRelationship::ACQUAINTANCE)
                    pNonPlayer->AddRemoveRelationsonOwnershipFactionsToPlayer(false, eOldLevel);
                if (eNewLevel < BGSRelationship::ACQUAINTANCE)
                    pNonPlayer->AddRemoveRelationsonOwnershipFactionsToPlayer(true, eNewLevel);
            }
            BGSRelationship::SetRelationshipLevel(pSelfNPC, pOtherNPC, eNewLevel);
            apSelf->ClearCachedFactionFightReaction(arg1);
            if (eNewLevel != eOldLevel)
            {
                BGSRelationshipChangeRankEvent changerelationshipEvent(apSelf, arg1, BGSRelationship_iNumericValueForRelationShip[eOldLevel], BGSRelationship_iNumericValueForRelationShip[eNewLevel]);
                BGSStoryEventManager::QInstance().AddRelationshipChangeRankEvent(changerelationshipEvent);
            }
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot set relationship rank with a None actor"), auiStackID, BSScript::Severity_Error);
    }
}
} // namespace GameScript
}   // namespace f4m_14138b150

// @f4 0x14138b890
// GameScript::`anonymous namespace'::mem_Actor_StartCombat   bgsactorbindings.cpp:2696
namespace f4m_14138b8a0 {
// Papyrus native: start combat between two actors. Reports why it cannot start (target is
// None, actor is the player, dead, has no AI process, or is in a dialogue) and otherwise hands
// the pair to the combat manager.

class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

class ErrorMessageCore_FUN_14270a120 {
public:
    ErrorMessageCore_FUN_14270a120();
    virtual void Unk00();
};

class ErrorMessage_FUN_14270a140 : public ErrorMessageCore_FUN_14270a120 {
public:
    ~ErrorMessage_FUN_14270a140();
};

struct CachedString_FUN_141b41ca0 {
    CachedString_FUN_141b41ca0();
    BSFixedString str;
};

namespace BSScript {
namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ErrorMessage_FUN_14270a140 {
public:
    CachedErrorMessageImpl(T m) : message(m) {}
    virtual void Unk00();
    T message;                              // +0x08
    CachedString_FUN_141b41ca0 cached;      // +0x10
};
}
}

class Actor {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00a();
    virtual void Unk00b();
    virtual void Unk00c();
    virtual void Unk00d();
    virtual void Unk00e();
    virtual void Unk00f();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01a();
    virtual void Unk01b();
    virtual void Unk01c();
    virtual void Unk01d();
    virtual void Unk01e();
    virtual void Unk01f();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02a();
    virtual void Unk02b();
    virtual void Unk02c();
    virtual void Unk02d();
    virtual void Unk02e();
    virtual void Unk02f();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03a();
    virtual void Unk03b();
    virtual void Unk03c();
    virtual void Unk03d();
    virtual void Unk03e();
    virtual void Unk03f();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04a();
    virtual void Unk04b();
    virtual void Unk04c();
    virtual void Unk04d();
    virtual void Unk04e();
    virtual void Unk04f();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05a();
    virtual void Unk05b();
    virtual void Unk05c();
    virtual void Unk05d();
    virtual void Unk05e();
    virtual void Unk05f();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06a();
    virtual void Unk06b();
    virtual void Unk06c();
    virtual void Unk06d();
    virtual void Unk06e();
    virtual void Unk06f();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07a();
    virtual void Unk07b();
    virtual void Unk07c();
    virtual void Unk07d();
    virtual void Unk07e();
    virtual void Unk07f();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08a();
    virtual void Unk08b();
    virtual void Unk08c();
    virtual void Unk08d();
    virtual void Unk08e();
    virtual void Unk08f();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09a();
    virtual void Unk09b();
    virtual void Unk09c();
    virtual void Unk09d();
    virtual void Unk09e();
    virtual void Unk09f();
    virtual void Unk0a0();
    virtual void Unk0a1();
    virtual void Unk0a2();
    virtual void Unk0a3();
    virtual void Unk0a4();
    virtual void Unk0a5();
    virtual void Unk0a6();
    virtual void Unk0a7();
    virtual void Unk0a8();
    virtual void Unk0a9();
    virtual void Unk0aa();
    virtual void Unk0ab();
    virtual void Unk0ac();
    virtual void Unk0ad();
    virtual void Unk0ae();
    virtual void Unk0af();
    virtual void Unk0b0();
    virtual void Unk0b1();
    virtual void Unk0b2();
    virtual void Unk0b3();
    virtual void Unk0b4();
    virtual void Unk0b5();
    virtual void Unk0b6();
    virtual void Unk0b7();
    virtual void Unk0b8();
    virtual void Unk0b9();
    virtual void Unk0ba();
    virtual void Unk0bb();
    virtual void Unk0bc();
    virtual void Unk0bd();
    virtual void Unk0be();
    virtual void Unk0bf();
    virtual bool IsDead(bool notEssential);
};

struct ActorFields {
    uint8_t unk000[0x300];
    void* currentProcess;   // +0x300
};



class IVirtualMachine {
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
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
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
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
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
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual void Unk2e();
    virtual void Unk2f();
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
    virtual void Unk3a();
    virtual void Unk3b();
    virtual void PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>& err, uint32_t stackID, int severity);
};

extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, void* initState);
struct BSString {
    char* data;
    uint16_t length;
    uint16_t capacity;
    BSString() : data(0), length(0), capacity(0) {}
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern "C" const char DAT_142d94b98[];
extern void* TaskQueueInterface_pInstance;
void BSStringT_Set(BSString* s, const char* text, uint32_t maxLength);
void GameScript_LogFormError(Actor* who, const char* message, IVirtualMachine* vm, uint32_t stackID, int severity);
bool Actor_IsinDialogue(Actor* actor);
void TaskQueueInterface_QueueActorStartCombat(void* combatManager, Actor* actor, Actor* target, bool flag);

static inline void FreeString(BSString& s)
{
    char* data = s.data;
    if (data) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(data, false);
    }
}

void GameScript_mem_Actor_StartCombat(IVirtualMachine* vm, uint32_t stackID, Actor* actor, Actor* target, bool flag)
{
    if (target) {
        if (actor == TESObjectREFR_pPlayerRefr || actor->IsDead(false) || target->IsDead(false)
            || !((ActorFields*)actor)->currentProcess || !((ActorFields*)target)->currentProcess) {
            BSString msg;
            BSStringT_Set(&msg, "Cannot start combat: ", 0);
            if (actor == TESObjectREFR_pPlayerRefr)
                GameScript_LogFormError(actor, DAT_142d94b98, vm, stackID, 2);
            else if (actor->IsDead(false))
                GameScript_LogFormError(actor, "Actor is dead, cannot start combat", vm, stackID, 2);
            else if (target->IsDead(false))
                GameScript_LogFormError(target, "Actor is dead, cannot start combat", vm, stackID, 2);
            else if (!((ActorFields*)actor)->currentProcess)
                GameScript_LogFormError(actor, "Actor has no AI process, cannot start combat", vm, stackID, 2);
            else
                GameScript_LogFormError(target, "Actor has no AI process, cannot start combat", vm, stackID, 2);
            FreeString(msg);
        } else if (Actor_IsinDialogue(actor) && target != TESObjectREFR_pPlayerRefr) {
            GameScript_LogFormError(actor, "Actor is in a dialogue, cannot start combat", vm, stackID, 2);
        } else {
            TaskQueueInterface_QueueActorStartCombat(TaskQueueInterface_pInstance, actor, target, flag);
        }
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> err("Cannot start combat with a None actor");
        vm->PostError(err, stackID, 2);
    }
}
}   // namespace f4m_14138b8a0

// @f4 0x14138bb50
// GameScript::`anonymous namespace'::mem_Actor_StartVampireFeed   bgsactorbindings.cpp:2754
namespace f4m_14138bb60 {
// src: PC_PDB_2019 (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

class Actor;
class TESObjectREFR;

// src: PC_PDB_2019 (TESForm, Actor vtable slots)
class TESForm
{
public:
    virtual void Unk000();  // 0x0
    virtual void Unk008();  // 0x8
    virtual void Unk010();  // 0x10
    virtual void Unk018();  // 0x18
    virtual void Unk020();  // 0x20
    virtual void Unk028();  // 0x28
    virtual void CopyComponent();  // 0x30
    virtual void InitializeData();  // 0x38
    virtual void ClearData();  // 0x40
    virtual void Load();  // 0x48
    virtual void Unk050();  // 0x50
    virtual void LoadEdit();  // 0x58
    virtual void Unk060();  // 0x60
    virtual void AddChange();  // 0x68
    virtual void Unk070();  // 0x70
    virtual void Unk078();  // 0x78
    virtual void CheckSaveGame();  // 0x80
    virtual void SaveGame();  // 0x88
    virtual void LoadGame();  // 0x90
    virtual void InitLoadGame();  // 0x98
    virtual void FinishLoadGame();  // 0xa0
    virtual void Revert();  // 0xa8
    virtual void Unk0B0();  // 0xb0
    virtual void TESForm_GetLastSourceFile();  // 0xb8
    virtual void GetFile();  // 0xc0
    virtual void Unk0C8();  // 0xc8
    virtual void GetFormDetailedString();  // 0xd0
    virtual void Unk0D8();  // 0xd8
    virtual void Unk0E0();  // 0xe0
    virtual void Unk0E8();  // 0xe8
    virtual void Unk0F0();  // 0xf0
    virtual void Unk0F8();  // 0xf8
    virtual void Unk100();  // 0x100
    virtual void IsFlagged();  // 0x108
    virtual void GetObstacle();  // 0x110
    virtual void Unk118();  // 0x118
    virtual void Unk120();  // 0x120
    virtual void Unk128();  // 0x128
    virtual void SetOnLocalMap();  // 0x130
    virtual void Unk138();  // 0x138
    virtual void Unk140();  // 0x140
    virtual void SetAltered();  // 0x148
    virtual void Unk150();  // 0x150
    virtual void Unk158();  // 0x158
    virtual void Unk160();  // 0x160
    virtual void Unk168();  // 0x168
    virtual void Unk170();  // 0x170
    virtual void Unk178();  // 0x178
    virtual void Unk180();  // 0x180
    virtual void IsWater();  // 0x188
    virtual void Unk190();  // 0x190
    virtual void Unk198();  // 0x198
    virtual void Unk1A0();  // 0x1a0
    virtual void GetTextForParsedSubTag();  // 0x1a8
    virtual void Copy();  // 0x1b0
    virtual void BelongsInGroup();  // 0x1b8
    virtual void Unk1C0();  // 0x1c0
    virtual void Unk1C8();  // 0x1c8
    virtual void Unk1D0();  // 0x1d0
    virtual void Unk1D8();  // 0x1d8
    virtual void Unk1E0();  // 0x1e0
    virtual void Unk1E8();  // 0x1e8
    virtual void Unk1F0();  // 0x1f0
    virtual void Unk1F8();  // 0x1f8
    virtual void Unk200();  // 0x200
    virtual void SetFormID();  // 0x208
    virtual void Unk210();  // 0x210
    virtual void Unk218();  // 0x218
    virtual void Unk220();  // 0x220
    virtual void Unk228();  // 0x228
    virtual void Unk230();  // 0x230
    virtual void Unk238();  // 0x238
    virtual void Unk240();  // 0x240
    virtual void Unk248();  // 0x248
    virtual void Predestroy();  // 0x250
    virtual void Unk258();  // 0x258
    virtual void Unk260();  // 0x260
    virtual void GetEditorLocation();  // 0x268
    virtual void Unk270();  // 0x270
    virtual void Unk278();  // 0x278
    virtual void Update3DPosition();  // 0x280
    virtual void UpdateSoundCallBack();  // 0x288
    virtual void SetDialoguewithPlayer();  // 0x290
    virtual void Unk298();  // 0x298
    virtual void Unk2A0();  // 0x2a0
    virtual void Unk2A8();  // 0x2a8
    virtual void Unk2B0();  // 0x2b0
    virtual void Unk2B8();  // 0x2b8
    virtual void Unk2C0();  // 0x2c0
    virtual void Unk2C8();  // 0x2c8
    virtual void DoesFloat();  // 0x2d0
    virtual void Unk2D8();  // 0x2d8
    virtual void Unk2E0();  // 0x2e0
    virtual void SetCurrentScene();  // 0x2e8
    virtual void UpdateInDialogue();  // 0x2f0
    virtual void Unk2F8();  // 0x2f8
    virtual void Unk300();  // 0x300
    virtual void StopCurrentDialogue();  // 0x308
    virtual void FadeCurrentDialogue();  // 0x310
    virtual void Unk318();  // 0x318
    virtual void Unk320();  // 0x320
    virtual void SetActorCause();  // 0x328
    virtual void Unk330();  // 0x330
    virtual void Unk338();  // 0x338
    virtual void GetActorHeightOrRefBound();  // 0x340
    virtual void Unk348();  // 0x348
    virtual void CopyDword2D8To0And2DCTo4And2E0To8();  // 0x350
    virtual void SetStartingPosition();  // 0x358
    virtual void UpdateRefLight();  // 0x360
    virtual void RemoveItem();  // 0x368
    virtual void AddWornOutfitImpl();  // 0x370
    virtual void AddWornItem();  // 0x378
    virtual void ApplyBuildData();  // 0x380
    virtual void DoTrap();  // 0x388
    virtual void SetEquipStateLocked();  // 0x390
    virtual void Unk398();  // 0x398
    virtual void UnequipArmorFromSlot();  // 0x3a0
    virtual void RemoveAllObjectsWorn();  // 0x3a8
    virtual void PostRemoveWornObject();  // 0x3b0
    virtual void Unk3B8();  // 0x3b8
    virtual void Unk3C0();  // 0x3c0
    virtual void AdjustItemWeight();  // 0x3c8
    virtual void AddObjecttoContainer();  // 0x3d0
    virtual void GetLookingAtLocation();  // 0x3d8
    virtual void GetMagicCaster();  // 0x3e0
    virtual void Unk3E8();  // 0x3e8
    virtual void Unk3F0();  // 0x3f0
    virtual void Unk3F8();  // 0x3f8
    virtual void Unk400();  // 0x400
    virtual void GetFaceNodeSkinned();  // 0x408
    virtual void Unk410();  // 0x410
    virtual void Unk418();  // 0x418
    virtual void DetachHavok();  // 0x420
    virtual void InitHavok();  // 0x428
    virtual void Load3D();  // 0x430
    virtual void Release3DRelatedData();  // 0x438
    virtual void Set3D();  // 0x440
    virtual void ShouldBackgroundClone();  // 0x448
    virtual void Unk450();  // 0x450
    virtual void Get3D();  // 0x458
    virtual void Unk460();  // 0x460
    virtual void Unk468();  // 0x468
    virtual void Unk470();  // 0x470
    virtual void PopulateGraphProjectsToLoad();  // 0x478
    virtual void GetTESModel();  // 0x480
    virtual void Unk488();  // 0x488
    virtual void GetPhysicsTransform();  // 0x490
    virtual void GetBoundMin();  // 0x498
    virtual void GetBoundMax();  // 0x4a0
    virtual void Unk4A8();  // 0x4a8
    virtual void Unk4B0();  // 0x4b0
    virtual void GetBehaviorRootData();  // 0x4b8
    virtual void Unk4C0();  // 0x4c0
    virtual void InitNonNPCAnimation();  // 0x4c8
    virtual void CheckAndFixSkinAndBoneOrder();  // 0x4d0
    virtual void ModifyAnimationUpdateData();  // 0x4d8
    virtual void Unk4E0();  // 0x4e0
    virtual void ShouldSaveAnimationOnSaving();  // 0x4e8
    virtual void Unk4F0();  // 0x4f0
    virtual void UpdateAnimation();  // 0x4f8
    virtual void Unk500();  // 0x500
    virtual void Unk508();  // 0x508
    virtual void Unk510();  // 0x510
    virtual void GetCurrentBiped();  // 0x518
    virtual void Unk520();  // 0x520
    virtual void AttachWeapon();  // 0x528
    virtual void RemoveWeapon();  // 0x530
    virtual void CreateInventoryList();  // 0x538
    virtual void Unk540();  // 0x540
    virtual void Unk548();  // 0x548
    virtual void Unk550();  // 0x550
    virtual void MoveHavok();  // 0x558
    virtual void GetLinearVelocity();  // 0x560
    virtual void Unk568();  // 0x568
    virtual void Unk570();  // 0x570
    virtual void Unk578();  // 0x578
    virtual void Unk580();  // 0x580
    virtual void ResetInventory();  // 0x588
    virtual void GetCurrent3D();  // 0x590
    virtual void Unk598();  // 0x598
    virtual void Unk5A0();  // 0x5a0
    virtual void Unk5A8();  // 0x5a8
    virtual void Unk5B0();  // 0x5b0
    virtual void Unk5B8();  // 0x5b8
    virtual void Unk5C0();  // 0x5c0
    virtual void TryMoveToMiddleLow();  // 0x5c8
    virtual void TryChangeSkyCellActorsProcessLevel();  // 0x5d0
    virtual void Unk5D8();  // 0x5d8
    virtual void Unk5E0();  // 0x5e0
    virtual void SaveGameTest();  // 0x5e8
    virtual void Unk5F0();  // 0x5f0
    virtual void SetParentCell();  // 0x5f8
    virtual bool IsDead(bool abNotEssential) const;  // 0x600
    virtual void ProcessInWater();  // 0x608
    virtual void ApplyCurrent();  // 0x610
    virtual void Unk618();  // 0x618
    virtual void InitDefaultWornImpl();  // 0x620
    virtual void Unk628();  // 0x628
    virtual void Unk630();  // 0x630
    virtual void Unk638();  // 0x638
    virtual void Unk640();  // 0x640
    virtual void DrawWeaponMagicHands();  // 0x648
    virtual void SetPosition();  // 0x650
    virtual void KillDying();  // 0x658
    virtual void Resurrect();  // 0x660
    virtual void PutActorInChairBedQuick();  // 0x668
    virtual void PutActorOnMountQuick();  // 0x670
    virtual void Update();  // 0x678
    virtual void UpdateNoAI();  // 0x680
    virtual void UpdateMotionDrivenState();  // 0x688
    virtual void Unk690();  // 0x690
    virtual void PotentiallyFixRagdollState();  // 0x698
    virtual void UpdateNonRenderSafe();  // 0x6a0
    virtual void ShouldHandleEquipNow();  // 0x6a8
    virtual void Unk6B0();  // 0x6b0
    virtual void Unk6B8();  // 0x6b8
    virtual void Unk6C0();  // 0x6c0
    virtual void Unk6C8();  // 0x6c8
    virtual void Unk6D0();  // 0x6d0
    virtual void Unk6D8();  // 0x6d8
    virtual void Unk6E0();  // 0x6e0
    virtual void GetCurrentEyeLevel();  // 0x6e8
    virtual void SetDwordBitAt440Mask8();  // 0x6f0
    virtual void Unk6F8();  // 0x6f8
    virtual void Unk700();  // 0x700
    virtual void Unk708();  // 0x708
    virtual void Unk710();  // 0x710
    virtual void InitiateVampireFeedPackage(Actor* apTarget, TESObjectREFR* apFurniture);  // 0x718

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > AIProcess_GetOccupiedFurniture() const;
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    char pad030[0x2d0];
    AIProcess* pCurrentProcess;
};

namespace BSScript
{
namespace ErrorLogger
{
enum Severity
{
    kInfo,
    kWarning,
    kError,
    kFatal
};
} // namespace ErrorLogger
} // namespace BSScript

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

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
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript

extern const char DAT_142d94c48[];
extern const char DAT_142d94c80[];

namespace GameScript
{
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

// Resolves a reference handle into a smart pointer.
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aHandle, spRef);
    return spRef;
}

// src: PC_PDB_2019 0x14138bb60
void mem_Actor_StartVampireFeed(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, Actor* arg1)
{
    if (arg1 && (arg1->cFormType == 0x41 ? arg1 : 0))
    {
        if (!arg1->IsDead(false) && arg1->pCurrentProcess)
        {
            NiPointer<TESObjectREFR> spFurniture = LookupRefByHandle(arg1->pCurrentProcess->AIProcess_GetOccupiedFurniture());
            apSelf->InitiateVampireFeedPackage(arg1, spFurniture);
        }
        else if (arg1->IsDead(false))
        {
            LogFormError(arg1, DAT_142d94c48, apVM, auiStackID, BSScript::ErrorLogger::kError);
        }
        else if (!arg1->pCurrentProcess)
        {
            LogFormError(apSelf, DAT_142d94c80, apVM, auiStackID, BSScript::ErrorLogger::kError);
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot start vampire feed with a None actor"), auiStackID, BSScript::Severity_Error);
    }
}
} // namespace GameScript
}   // namespace f4m_14138bb60

// @f4 0x14138bde0
// GameScript::`anonymous namespace'::mem_Actor_SwitchToPowerArmor   bgsactorbindings.cpp:2838
namespace f4m_14138bdf0 {
// src: PC_PDB_2019 (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
};

// src: PC_PDB_2019 (NiPointer)
template <class T> class NiPointer
{
public:
    NiPointer(T* apObject = 0) { (void)apObject; }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    unsigned int GetFormID() const { return iFormID; }

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char cPad1B;
    unsigned int uiPad1C;
};

// src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const TESForm* apKeyword, const void* apData) const;
};

class ExtraDataList
{
public:
    char GetPowerArmorState() const;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool IsFurniture() const;
    const IKeywordFormBase& GetKeywordBase() const { return *(const IKeywordFormBase*)((const char*)this + 0x50); }
    ExtraDataList* GetExtraList() const { return *(ExtraDataList* const*)((const char*)this + 0x100); }
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    void InitiateClearPowerArmorExit();
};

template <int I, int J> class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& aRhs) { this->iBits = aRhs.iBits; }
};

class HandleManager;

// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
struct HandleEntry
{
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(static_cast<TESObjectREFR*>(rEntry.spPointer.m_pObject));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (static_cast<BSHandleRefObject*>(spSmartPointerOut.m_pObject)->uiRefCount >> 11) != iIndex)
        {
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

namespace PowerArmor
{
BSPointerHandle<TESObjectREFR> GetArmorFurnitureHandle(const Actor& arActor);
bool IsExitLocationClear(const Actor& arActor, TESObjectREFR** appBlocker);
void SwitchFromPowerArmorStart(Actor& arActor);
void SwitchToPowerArmor(Actor& arActor, TESObjectREFR* apFurniture, bool abInstant);
} // namespace PowerArmor

TESForm* PowerArmor_GetFurnitureKeyword();
void GameScript_A0x930aebc0_SwitchFromHelper(Actor* apActor);

extern Actor* TESObjectREFR_pPlayerRefr;
extern const char DAT_142d94cf0[];

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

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
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript


namespace BSScript
{
namespace ErrorLogger
{
enum Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};
} // namespace ErrorLogger
} // namespace BSScript


// src: PC_PDB_2019 0x14138bdf0 (inlined resolver wrapper)
template <class T>
static inline bool ResolveAfter_14138bdf0(BSPointerHandle<T> aHandle, NiPointer<T>& spOut)
{
    spOut.m_pObject = 0;
    return BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle, spOut);
}

namespace GameScript
{
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

// src: PC_PDB_2019 0x14138bdf0
void mem_Actor_SwitchToPowerArmor(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, TESObjectREFR* arg1)
{
    NiPointer<TESObjectREFR> sppreviousArmorFurniture;
    ResolveAfter_14138bdf0(PowerArmor::GetArmorFurnitureHandle(*apSelf), sppreviousArmorFurniture);
    if (sppreviousArmorFurniture)
    {
        if (arg1)
        {
            if (sppreviousArmorFurniture != arg1)
            {
                char ptemp[1024];
                FormatTextBuffer(ptemp, sizeof(ptemp), DAT_142d94cf0, arg1->GetFormID(), sppreviousArmorFurniture->GetFormID());
                LogFormError(apSelf, ptemp, apVM, auiStackID, BSScript::ErrorLogger::Severity_Error);
            }
        }
        else if (PowerArmor::IsExitLocationClear(*apSelf, 0))
        {
            PowerArmor::SwitchFromPowerArmorStart(*apSelf);
        }
        else if (apSelf != TESObjectREFR_pPlayerRefr)
        {
            apSelf->InitiateClearPowerArmorExit();
        }
        return;
    }
    if (arg1)
    {
        if (arg1->IsFurniture() && arg1->GetKeywordBase().HasKeyword(PowerArmor_GetFurnitureKeyword(), 0))
        {
            PowerArmor::SwitchToPowerArmor(*apSelf, arg1, false);
            return;
        }
    }
    else if (apSelf->GetExtraList()->GetPowerArmorState() == 2)
    {
        GameScript_A0x930aebc0_SwitchFromHelper(apSelf);
        return;
    }
    LogFormError(arg1, "is not valid power armor furniture", apVM, auiStackID, BSScript::ErrorLogger::Severity_Error);
}
} // namespace GameScript
}   // namespace f4m_14138bdf0

// @f4 0x14138c430
// GameScript::`anonymous namespace'::mem_Actor_WornHasKeyword   bgsactorbindings.cpp:2995
namespace f4m_14138c440 {
class BGSKeyword;

// src: PC_PDB_2019 0x140400050
class TESObjectREFR
{
public:
    bool WornHasKeyword(BGSKeyword* keyword) const;
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const void* entry;
};

namespace BSScript
{
class ErrorLogger
{
public:
    enum Severity
    {
        kError = 2
    };
};

// src: PC_PDB_2019 0x14270a120
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& text) const = 0;
};

namespace Internal
{
// src: RTTI
template <class Message>
class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    explicit CachedErrorMessageImpl(Message text) : message(text), cachedMessage() {}

    void GetErrorMsg(BSFixedString& text) const override;

private:
    Message message;
    mutable BSFixedString cachedMessage;
};
}

// src: RTTI
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();

private:
    virtual void UnidentifiedSlot01();
    virtual void UnidentifiedSlot02();
    virtual void UnidentifiedSlot03();
    virtual void UnidentifiedSlot04();
    virtual void UnidentifiedSlot05();
    virtual void UnidentifiedSlot06();
    virtual void UnidentifiedSlot07();
    virtual void UnidentifiedSlot08();
    virtual void UnidentifiedSlot09();
    virtual void UnidentifiedSlot10();
    virtual void UnidentifiedSlot11();
    virtual void UnidentifiedSlot12();
    virtual void UnidentifiedSlot13();
    virtual void UnidentifiedSlot14();
    virtual void UnidentifiedSlot15();
    virtual void UnidentifiedSlot16();
    virtual void UnidentifiedSlot17();
    virtual void UnidentifiedSlot18();
    virtual void UnidentifiedSlot19();
    virtual void UnidentifiedSlot20();
    virtual void UnidentifiedSlot21();
    virtual void UnidentifiedSlot22();
    virtual void UnidentifiedSlot23();
    virtual void UnidentifiedSlot24();
    virtual void UnidentifiedSlot25();
    virtual void UnidentifiedSlot26();
    virtual void UnidentifiedSlot27();
    virtual void UnidentifiedSlot28();
    virtual void UnidentifiedSlot29();
    virtual void UnidentifiedSlot30();
    virtual void UnidentifiedSlot31();
    virtual void UnidentifiedSlot32();
    virtual void UnidentifiedSlot33();
    virtual void UnidentifiedSlot34();
    virtual void UnidentifiedSlot35();
    virtual void UnidentifiedSlot36();
    virtual void UnidentifiedSlot37();
    virtual void UnidentifiedSlot38();
    virtual void UnidentifiedSlot39();
    virtual void UnidentifiedSlot40();
    virtual void UnidentifiedSlot41();
    virtual void UnidentifiedSlot42();
    virtual void UnidentifiedSlot43();
    virtual void UnidentifiedSlot44();
    virtual void UnidentifiedSlot45();
    virtual void UnidentifiedSlot46();
    virtual void UnidentifiedSlot47();
    virtual void UnidentifiedSlot48();
    virtual void UnidentifiedSlot49();
    virtual void UnidentifiedSlot50();
    virtual void UnidentifiedSlot51();
    virtual void UnidentifiedSlot52();
    virtual void UnidentifiedSlot53();
    virtual void UnidentifiedSlot54();
    virtual void UnidentifiedSlot55();
    virtual void UnidentifiedSlot56();
    virtual void UnidentifiedSlot57();
    virtual void UnidentifiedSlot58();
    virtual void UnidentifiedSlot59();

    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message,
        ErrorLogger::Severity severity) const;

public:
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message,
        unsigned int stackID, ErrorLogger::Severity severity) const;
};
}

// src: reasoned name from the null keyword check
extern const char DAT_142d94e60[];

namespace GameScript
{
namespace
{
// src: PC_PDB_2019 0x14138c440
bool mem_Actor_WornHasKeyword(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
    TESObjectREFR* apSelf, BGSKeyword* arg1)
{
    bool hasKeyword = false;
    if (arg1)
        hasKeyword = apSelf->WornHasKeyword(arg1);
    else
    {
        BSScript::Internal::CachedErrorMessageImpl<const char*> error(DAT_142d94e60);
        apVM->PostCachedErrorToLogger(error, auiStackID, BSScript::ErrorLogger::kError);
    }
    return hasKeyword;
}
}
}
}   // namespace f4m_14138c440

// @f4 0x14138c4d0
// GameScript::`anonymous namespace'::mem_Actor_WouldBeStealing   bgsactorbindings.cpp:3011
namespace f4m_14138c4e0 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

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
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript

class Actor;

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    bool IsAnOwner(const Actor* apActor, bool abUseFaction, bool abRequiresOwner) const;
};

// GameScript::`anonymous namespace'::mem_Actor_WouldBeStealing
// src: PC_PDB_2019 0x14138c4e0
bool GameScript_mem_Actor_WouldBeStealing(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, TESObjectREFR* arg1)
{
    bool bResult = false;
    if (arg1)
    {
        bResult = !arg1->IsAnOwner(apSelf, true, false);
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot check stealing on a none ref"), auiStackID, BSScript::Severity_Error);
    }
    return bResult;
}
}   // namespace f4m_14138c4e0

// @f4 0x14138c710
// GameScript::`anonymous namespace'::mem_Actor_DogPlaceInMouth   bgsactorbindings.cpp:3066
namespace f4m_14138c720 {
enum ENUM_FORM_ID {
    kFormType_None = 0
};

// src: PC_PDB_2019 (class name)
class NiAVObject {};

// src: PC_PDB_2019 (class name)
class NiNode : public NiAVObject {};

// src: PC_PDB_2019 (template name)
template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class TBO_InstanceData;
class BGSKeyword;

// src: PC_PDB_2019 (class and member name)
class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

// src: PC_PDB_2019 (class name; reasoned vtable slot)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESForm;
class TESObjectREFR;

// src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019 (class and member name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};

// src: PC_PDB_2019 (class name; reasoned layout for the slots and member used here)
class TESForm {
public:
    virtual ~TESForm();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction0A();
    virtual void VirtualFunction0B();
    virtual void VirtualFunction0C();
    virtual void VirtualFunction0D();
    virtual void VirtualFunction0E();
    virtual void VirtualFunction0F();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction1A();
    virtual void VirtualFunction1B();
    virtual void VirtualFunction1C();
    virtual void VirtualFunction1D();
    virtual void VirtualFunction1E();
    virtual void VirtualFunction1F();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction2A();
    virtual void VirtualFunction2B();
    virtual void VirtualFunction2C();
    virtual void VirtualFunction2D();
    virtual bool IsBoundObject() const; // slot 46
    virtual void VirtualFunction2F();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual TESObjectREFR* AsReference(); // slot 51

    char pad08[0x1a - 0x08];
    uint8_t eFormType;
};

// src: PC_PDB_2019 (class and member name)
class TESObject : public TESForm {
public:
    const char* GetModelFileName(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 (class name)
class TESBoundObject : public TESObject {
};

// src: PC_PDB_2019 (class name; reasoned layout for the slot and members used here)
class TESObjectREFR : public TESForm {
public:
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction3A();
    virtual void VirtualFunction3B();
    virtual void VirtualFunction3C();
    virtual void VirtualFunction3D();
    virtual void VirtualFunction3E();
    virtual void VirtualFunction3F();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void VirtualFunction47();
    virtual void VirtualFunction48();
    virtual void VirtualFunction49();
    virtual void VirtualFunction4A();
    virtual void VirtualFunction4B();
    virtual void VirtualFunction4C();
    virtual void VirtualFunction4D();
    virtual void VirtualFunction4E();
    virtual void VirtualFunction4F();
    virtual void VirtualFunction50();
    virtual void VirtualFunction51();
    virtual void VirtualFunction52();
    virtual void VirtualFunction53();
    virtual void VirtualFunction54();
    virtual void VirtualFunction55();
    virtual void VirtualFunction56();
    virtual void VirtualFunction57();
    virtual void VirtualFunction58();
    virtual void VirtualFunction59();
    virtual void VirtualFunction5A();
    virtual void VirtualFunction5B();
    virtual void VirtualFunction5C();
    virtual void VirtualFunction5D();
    virtual void VirtualFunction5E();
    virtual void VirtualFunction5F();
    virtual void VirtualFunction60();
    virtual void VirtualFunction61();
    virtual void VirtualFunction62();
    virtual void VirtualFunction63();
    virtual void VirtualFunction64();
    virtual void VirtualFunction65();
    virtual void VirtualFunction66();
    virtual void VirtualFunction67();
    virtual void VirtualFunction68();
    virtual void VirtualFunction69();
    virtual void VirtualFunction6A();
    virtual void VirtualFunction6B();
    virtual void VirtualFunction6C();
    virtual void VirtualFunction6D();
    virtual void VirtualFunction6E();
    virtual void VirtualFunction6F();
    virtual void VirtualFunction70();
    virtual void VirtualFunction71();
    virtual void VirtualFunction72();
    virtual void VirtualFunction73();
    virtual void VirtualFunction74();
    virtual void VirtualFunction75();
    virtual void VirtualFunction76();
    virtual void VirtualFunction77();
    virtual void VirtualFunction78();
    virtual void VirtualFunction79();
    virtual void VirtualFunction7A();
    virtual void VirtualFunction7B();
    virtual void VirtualFunction7C();
    virtual void VirtualFunction7D();
    virtual void VirtualFunction7E();
    virtual void VirtualFunction7F();
    virtual void VirtualFunction80();
    virtual void VirtualFunction81();
    virtual void VirtualFunction82();
    virtual void VirtualFunction83();
    virtual void VirtualFunction84();
    virtual void VirtualFunction85();
    virtual void VirtualFunction86();
    virtual void VirtualFunction87();
    virtual void VirtualFunction88();
    virtual void VirtualFunction89();
    virtual void VirtualFunction8A();
    virtual void VirtualFunction8B();
    virtual NiAVObject* Get3D(); // slot 140

    char pad1b[0x50 - 0x20];
    IKeywordFormBase kKeywordForm;
    char pad58[0xe0 - 0x58];
    TESBoundObject* pBaseObject;
    char pade8[0x100 - 0xe8];
    ExtraDataList* pExtraList;
};

// src: PC_PDB_2019 (class and member name)
class Actor : public TESObjectREFR {
public:
    void QueueAttachDogObject(ENUM_FORM_ID aeFormType, NiAVObject* apObject, TESBoundObject* apBaseObject);
};

namespace BSModelDB {
    // src: PC_PDB_2019 (struct name; reasoned layout for demand arguments)
    struct DBTraits {
        // src: PC_PDB_2019 (struct name; reasoned fields)
        struct ArgsType {
            ArgsType()
                : uiLODFadeMult(7)
                , uiUnk04(0)
                , bBit0(true)
                , bBit1(false)
                , bBit2(true)
                , bBit3(true)
                , bBit4(false)
                , bBit5(true)
            {}
            ~ArgsType() {}

            uint32_t uiLODFadeMult;
            uint32_t uiUnk04;
            bool bBit0 : 1;
            bool bBit1 : 1;
            bool bBit2 : 1;
            bool bBit3 : 1;
            bool bBit4 : 1;
            bool bBit5 : 1;
        };
    };
}

namespace BSResource {
    enum ErrorCode {
        kErrorCode_None = 0
    };

    // src: PC_PDB_2019 (struct name; reasoned layout)
    struct EntryBase {
        char opaque[0x20];
    };

    // src: PC_PDB_2019 (class and member name)
    class EntryDBBaseUtil {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class Traits>
    class EntryDB;

    // src: PC_PDB_2019 (template name)
    template <class Traits, class Database>
    struct EntryDBTraits {
        struct CArgs;
    };

    // src: PC_PDB_2019 (template name; reasoned layout)
    template <class T, class Args>
    class Entry : public EntryBase {
    public:
        T data;
    };

    // src: PC_PDB_2019 (template and member name; reasoned layout)
    template <class T>
    class EntryQueue {
    public:
        void Push(T* apEntry);

        uint32_t lock;
        T* head;
        T** tail;
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB> ModelDBTraits;
typedef BSResource::Entry<NiPointer<NiNode>, ModelDBTraits::CArgs> ModelEntry;

namespace BSResource {
    // src: PC_PDB_2019 (template specialization; reasoned layout)
    template <>
    class EntryDB<BSModelDB::DBTraits> {
    public:
        EntryQueue<ModelEntry>& GetQueue(unsigned int auiIndex)
        {
            return releaseQueues[auiIndex & 511];
        }

        void Release(ModelEntry* apEntry)
        {
            if (EntryDBBaseUtil::ReleaseEntryAction(apEntry)) {
                GetQueue(releaseIndex + 511).Push(apEntry);
            }
        }

        char prefix[0x88700];
        EntryQueue<ModelEntry> releaseQueues[512];
        volatile unsigned int releaseIndex;
    };
}

extern ModelDB* DAT_1458cd0a0;

namespace BSResource {
    // src: PC_PDB_2019 (template name; reasoned layout)
    template <class T, class Database>
    class RHandleType {
    public:
        RHandleType() : entry(nullptr) {}
        ~RHandleType()
        {
            if (entry) {
                DAT_1458cd0a0->Release(entry);
            }
        }

        T* entry;
    };
}

typedef BSResource::RHandleType<ModelEntry, ModelDB> ModelHandle;

namespace BSModelDB {
    bool GetCached(const char* apName, ModelHandle& arHandle);
    BSResource::ErrorCode Demand(const char* apName, ModelHandle& arHandle, const DBTraits::ArgsType& arArgs);
}

extern BGSKeyword* DAT_1459d7190;
extern BGSKeyword* DAT_1459d71c8;

namespace BSScript {
    class IVirtualMachine;
}

namespace GameScript {
namespace {
    // src: PC_PDB_2019 0x14138c720
    void mem_Actor_DogPlaceInMouth(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apActor, TESForm* apForm)
    {
        if (!apForm) {
            return;
        }

        TESObjectREFR* pRef = apForm->AsReference();
        TESBoundObject* pObj = nullptr;
        if (pRef) {
            pObj = pRef->pBaseObject;
        } else if (apForm->IsBoundObject()) {
            pObj = static_cast<TESBoundObject*>(apForm);
        }

        if (!pObj) {
            return;
        }

        BGSKeyword* pDogKw = DAT_1459d7190;
        if (!pDogKw) {
            return;
        }
        TBO_InstanceData* pActorInst = apActor->pExtraList->GetInstanceData();
        if (!apActor->kKeywordForm.HasKeyword(pDogKw, pActorInst)) {
            return;
        }

        BGSKeyword* pNoDogKw = DAT_1459d71c8;
        BGSKeywordForm* pKwForm = BGSKeywordForm::GetFormAsKeywordForm(pObj);
        if (pNoDogKw && pKwForm) {
            TBO_InstanceData* pInst = pRef ? pRef->pExtraList->GetInstanceData() : nullptr;
            if (pKwForm->HasKeyword(pNoDogKw, pInst)) {
                return;
            }
        }

        ModelHandle kHandle;
        NiAVObject* p3D = pRef ? pRef->Get3D() : nullptr;
        if (!p3D) {
            if ((!BSModelDB::GetCached(pObj->GetModelFileName(nullptr), kHandle) || !(p3D = kHandle.entry->data.m_pObject))
                && BSModelDB::Demand(pObj->GetModelFileName(nullptr), kHandle, BSModelDB::DBTraits::ArgsType()) == BSResource::kErrorCode_None
                && kHandle.entry) {
                p3D = kHandle.entry->data.m_pObject;
            }
        }

        if (p3D) {
            apActor->QueueAttachDogObject(static_cast<ENUM_FORM_ID>(pObj->eFormType), p3D, pObj);
        }
    }
}

} // namespace GameScript
}   // namespace f4m_14138c720

// @f4 0x141391d80
// BSScript::Internal::CreateVarFromValue<TESObjectREFR>   bsscripttypetraitsobject.inl:44
namespace f4m_141391d90 {
struct _141391d90_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141391d90_TypePtr {
    _141391d90_TypeInfo* ptr;
    _141391d90_TypePtr() : ptr(0) {}
    ~_141391d90_TypePtr() {
        _141391d90_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141391d90_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141391d90_Variable {
    _141391d90_VarType type;
    uint64_t value;
};

struct _141391d90_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141391d90_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141391d90_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _141391d90_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141391d90_VarType* BSScript_TypeInfo_ctor(_141391d90_VarType* out, _141391d90_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_141391d90_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject(void** objPtr, void* obj, _141391d90_Policy* pol, _141391d90_VM* vm);
_141391d90_VarType* BSScript_TypeInfo_ctor_2(_141391d90_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_141391d90_Variable* v);
void BSScript_Variable_FromObject(_141391d90_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141391d90() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141391d90_ObjPtr {
    void* ptr;
    _141391d90_ObjPtr() : ptr(0) {}
    ~_141391d90_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr_141391d90(), p, false);
        }
    }
};

static inline void InitType_141391d90(_141391d90_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141391d90(_141391d90_Variable* v, const _141391d90_VarType& t) {
    _141391d90_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x40 and stores it in the output variable.
// src: reasoned name
_141391d90_Variable* BindScriptObject_141391d90(_141391d90_Variable* out, void* obj, _141391d90_VM* vm) {
    InitType_141391d90(&out->type);
    out->value = 0;
    if (obj) {
        _141391d90_VarType vt;
        {
            _141391d90_TypePtr tp;
            _141391d90_VarType tmp;
            _141391d90_VarType def;
            _141391d90_VarType* p;
            if (vm->ResolveType(0x40, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _141391d90_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x40, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141391d90_VarType tmp2;
            ResetVar_141391d90(out, *BSScript_TypeInfo_ctor_2(&tmp2, info, false));
            BSScript_Variable_FromObject(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141391d90

// @f4 0x141391fb0
// BSScript::Internal::CreateVarFromValue<TESFaction>   bsscripttypetraitsobject.inl:44
namespace f4m_141391fc0 {
struct _141391fc0_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141391fc0_TypePtr {
    _141391fc0_TypeInfo* ptr;
    _141391fc0_TypePtr() : ptr(0) {}
    ~_141391fc0_TypePtr() {
        _141391fc0_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141391fc0_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141391fc0_Variable {
    _141391fc0_VarType type;
    uint64_t value;
};

struct _141391fc0_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141391fc0_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141391fc0_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _141391fc0_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141391fc0_VarType* BSScript_TypeInfo_ctor(_141391fc0_VarType* out, _141391fc0_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_141391fc0_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_2(void** objPtr, void* obj, _141391fc0_Policy* pol, _141391fc0_VM* vm);
_141391fc0_VarType* BSScript_TypeInfo_ctor_2(_141391fc0_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_141391fc0_Variable* v);
void BSScript_Variable_FromObject(_141391fc0_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141391fc0() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141391fc0_ObjPtr {
    void* ptr;
    _141391fc0_ObjPtr() : ptr(0) {}
    ~_141391fc0_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr_141391fc0(), p, false);
        }
    }
};

static inline void InitType_141391fc0(_141391fc0_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141391fc0(_141391fc0_Variable* v, const _141391fc0_VarType& t) {
    _141391fc0_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0xe and stores it in the output variable.
// src: reasoned name
_141391fc0_Variable* BindScriptObject_141391fc0(_141391fc0_Variable* out, void* obj, _141391fc0_VM* vm) {
    InitType_141391fc0(&out->type);
    out->value = 0;
    if (obj) {
        _141391fc0_VarType vt;
        {
            _141391fc0_TypePtr tp;
            _141391fc0_VarType tmp;
            _141391fc0_VarType def;
            _141391fc0_VarType* p;
            if (vm->ResolveType(0xe, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _141391fc0_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0xe, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_2(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141391fc0_VarType tmp2;
            ResetVar_141391fc0(out, *BSScript_TypeInfo_ctor_2(&tmp2, info, false));
            BSScript_Variable_FromObject(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141391fc0

// @f4 0x1413921e0
// BSScript::Internal::CreateVarFromValue<Actor>   bsscripttypetraitsobject.inl:44
namespace f4m_1413921f0 {
struct _1413921f0_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1413921f0_TypePtr {
    _1413921f0_TypeInfo* ptr;
    _1413921f0_TypePtr() : ptr(0) {}
    ~_1413921f0_TypePtr() {
        _1413921f0_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1413921f0_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _1413921f0_Variable {
    _1413921f0_VarType type;
    uint64_t value;
};

struct _1413921f0_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _1413921f0_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1413921f0_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _1413921f0_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_1413921f0_VarType* BSScript_TypeInfo_ctor(_1413921f0_VarType* out, _1413921f0_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_1413921f0_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_3(void** objPtr, void* obj, _1413921f0_Policy* pol, _1413921f0_VM* vm);
_1413921f0_VarType* BSScript_TypeInfo_ctor_2(_1413921f0_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_1413921f0_Variable* v);
void BSScript_Variable_FromObject(_1413921f0_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_1413921f0() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _1413921f0_ObjPtr {
    void* ptr;
    _1413921f0_ObjPtr() : ptr(0) {}
    ~_1413921f0_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr_1413921f0(), p, false);
        }
    }
};

static inline void InitType_1413921f0(_1413921f0_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_1413921f0(_1413921f0_Variable* v, const _1413921f0_VarType& t) {
    _1413921f0_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x41 and stores it in the output variable.
// src: reasoned name
_1413921f0_Variable* BindScriptObject_1413921f0(_1413921f0_Variable* out, void* obj, _1413921f0_VM* vm) {
    InitType_1413921f0(&out->type);
    out->value = 0;
    if (obj) {
        _1413921f0_VarType vt;
        {
            _1413921f0_TypePtr tp;
            _1413921f0_VarType tmp;
            _1413921f0_VarType def;
            _1413921f0_VarType* p;
            if (vm->ResolveType(0x41, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _1413921f0_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x41, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_3(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _1413921f0_VarType tmp2;
            ResetVar_1413921f0(out, *BSScript_TypeInfo_ctor_2(&tmp2, info, false));
            BSScript_Variable_FromObject(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_1413921f0

// @f4 0x141392410
// BSScript::Internal::CreateVarFromValue<TESPackage>   bsscripttypetraitsobject.inl:44
namespace f4m_141392420 {
struct _141392420_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141392420_TypePtr {
    _141392420_TypeInfo* ptr;
    _141392420_TypePtr() : ptr(0) {}
    ~_141392420_TypePtr() {
        _141392420_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141392420_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141392420_Variable {
    _141392420_VarType type;
    uint64_t value;
};

struct _141392420_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141392420_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141392420_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _141392420_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141392420_VarType* BSScript_TypeInfo_ctor(_141392420_VarType* out, _141392420_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_141392420_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_4(void** objPtr, void* obj, _141392420_Policy* pol, _141392420_VM* vm);
_141392420_VarType* BSScript_TypeInfo_ctor_2(_141392420_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_141392420_Variable* v);
void BSScript_Variable_FromObject(_141392420_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141392420() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141392420_ObjPtr {
    void* ptr;
    _141392420_ObjPtr() : ptr(0) {}
    ~_141392420_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr_141392420(), p, false);
        }
    }
};

static inline void InitType_141392420(_141392420_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141392420(_141392420_Variable* v, const _141392420_VarType& t) {
    _141392420_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x52 and stores it in the output variable.
// src: reasoned name
_141392420_Variable* BindScriptObject_141392420(_141392420_Variable* out, void* obj, _141392420_VM* vm) {
    InitType_141392420(&out->type);
    out->value = 0;
    if (obj) {
        _141392420_VarType vt;
        {
            _141392420_TypePtr tp;
            _141392420_VarType tmp;
            _141392420_VarType def;
            _141392420_VarType* p;
            if (vm->ResolveType(0x52, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _141392420_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x52, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_4(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141392420_VarType tmp2;
            ResetVar_141392420(out, *BSScript_TypeInfo_ctor_2(&tmp2, info, false));
            BSScript_Variable_FromObject(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141392420

// @f4 0x141392640
// BSScript::Internal::CreateVarFromValue<TESObjectWEAP>   bsscripttypetraitsobject.inl:44
namespace f4m_141392650 {
struct _141392650_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141392650_TypePtr {
    _141392650_TypeInfo* ptr;
    _141392650_TypePtr() : ptr(0) {}
    ~_141392650_TypePtr() {
        _141392650_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141392650_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141392650_Variable {
    _141392650_VarType type;
    uint64_t value;
};

struct _141392650_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141392650_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141392650_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _141392650_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141392650_VarType* BSScript_TypeInfo_ctor(_141392650_VarType* out, _141392650_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_141392650_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_5(void** objPtr, void* obj, _141392650_Policy* pol, _141392650_VM* vm);
_141392650_VarType* BSScript_TypeInfo_ctor_2(_141392650_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_141392650_Variable* v);
void BSScript_Variable_FromObject(_141392650_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141392650() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141392650_ObjPtr {
    void* ptr;
    _141392650_ObjPtr() : ptr(0) {}
    ~_141392650_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr_141392650(), p, false);
        }
    }
};

static inline void InitType_141392650(_141392650_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141392650(_141392650_Variable* v, const _141392650_VarType& t) {
    _141392650_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x2b and stores it in the output variable.
// src: reasoned name
_141392650_Variable* BindScriptObject_141392650(_141392650_Variable* out, void* obj, _141392650_VM* vm) {
    InitType_141392650(&out->type);
    out->value = 0;
    if (obj) {
        _141392650_VarType vt;
        {
            _141392650_TypePtr tp;
            _141392650_VarType tmp;
            _141392650_VarType def;
            _141392650_VarType* p;
            if (vm->ResolveType(0x2b, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _141392650_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x2b, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_5(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141392650_VarType tmp2;
            ResetVar_141392650(out, *BSScript_TypeInfo_ctor_2(&tmp2, info, false));
            BSScript_Variable_FromObject(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141392650

// @f4 0x141392870
// BSScript::Internal::CreateVarFromValue<TESObjectARMO>   bsscripttypetraitsobject.inl:44
namespace f4m_141392880 {
struct _141392880_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141392880_TypePtr {
    _141392880_TypeInfo* ptr;
    _141392880_TypePtr() : ptr(0) {}
    ~_141392880_TypePtr() {
        _141392880_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141392880_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141392880_Variable {
    _141392880_VarType type;
    uint64_t value;
};

struct _141392880_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141392880_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141392880_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _141392880_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141392880_VarType* BSScript_TypeInfo_ctor(_141392880_VarType* out, _141392880_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_141392880_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_6(void** objPtr, void* obj, _141392880_Policy* pol, _141392880_VM* vm);
_141392880_VarType* BSScript_TypeInfo_ctor_2(_141392880_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_141392880_Variable* v);
void BSScript_Variable_FromObject(_141392880_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141392880() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141392880_ObjPtr {
    void* ptr;
    _141392880_ObjPtr() : ptr(0) {}
    ~_141392880_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr_141392880(), p, false);
        }
    }
};

static inline void InitType_141392880(_141392880_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141392880(_141392880_Variable* v, const _141392880_VarType& t) {
    _141392880_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x1d and stores it in the output variable.
// src: reasoned name
_141392880_Variable* BindScriptObject_141392880(_141392880_Variable* out, void* obj, _141392880_VM* vm) {
    InitType_141392880(&out->type);
    out->value = 0;
    if (obj) {
        _141392880_VarType vt;
        {
            _141392880_TypePtr tp;
            _141392880_VarType tmp;
            _141392880_VarType def;
            _141392880_VarType* p;
            if (vm->ResolveType(0x1d, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _141392880_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x1d, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_6(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141392880_VarType tmp2;
            ResetVar_141392880(out, *BSScript_TypeInfo_ctor_2(&tmp2, info, false));
            BSScript_Variable_FromObject(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141392880

// @f4 0x141392aa0
// BSScript::Internal::CreateVarFromValue<TESNPC>   bsscripttypetraitsobject.inl:44
namespace f4m_141392ab0 {
struct _141392ab0_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141392ab0_TypePtr {
    _141392ab0_TypeInfo* ptr;
    _141392ab0_TypePtr() : ptr(0) {}
    ~_141392ab0_TypePtr() {
        _141392ab0_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141392ab0_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141392ab0_Variable {
    _141392ab0_VarType type;
    uint64_t value;
};

struct _141392ab0_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141392ab0_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141392ab0_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _141392ab0_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141392ab0_VarType* BSScript_TypeInfo_ctor(_141392ab0_VarType* out, _141392ab0_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_141392ab0_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_7(void** objPtr, void* obj, _141392ab0_Policy* pol, _141392ab0_VM* vm);
_141392ab0_VarType* BSScript_TypeInfo_ctor_2(_141392ab0_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_141392ab0_Variable* v);
void BSScript_Variable_FromObject(_141392ab0_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141392ab0() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141392ab0_ObjPtr {
    void* ptr;
    _141392ab0_ObjPtr() : ptr(0) {}
    ~_141392ab0_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr_141392ab0(), p, false);
        }
    }
};

static inline void InitType_141392ab0(_141392ab0_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141392ab0(_141392ab0_Variable* v, const _141392ab0_VarType& t) {
    _141392ab0_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x2d and stores it in the output variable.
// src: reasoned name
_141392ab0_Variable* BindScriptObject_141392ab0(_141392ab0_Variable* out, void* obj, _141392ab0_VM* vm) {
    InitType_141392ab0(&out->type);
    out->value = 0;
    if (obj) {
        _141392ab0_VarType vt;
        {
            _141392ab0_TypePtr tp;
            _141392ab0_VarType tmp;
            _141392ab0_VarType def;
            _141392ab0_VarType* p;
            if (vm->ResolveType(0x2d, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _141392ab0_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x2d, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_7(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141392ab0_VarType tmp2;
            ResetVar_141392ab0(out, *BSScript_TypeInfo_ctor_2(&tmp2, info, false));
            BSScript_Variable_FromObject(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141392ab0

// @f4 0x141392cd0
// BSScript::Internal::CreateVarFromValue<TESRace>   bsscripttypetraitsobject.inl:44
namespace f4m_141392ce0 {
struct _141392ce0_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141392ce0_TypePtr {
    _141392ce0_TypeInfo* ptr;
    _141392ce0_TypePtr() : ptr(0) {}
    ~_141392ce0_TypePtr() {
        _141392ce0_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141392ce0_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141392ce0_Variable {
    _141392ce0_VarType type;
    uint64_t value;
};

struct _141392ce0_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141392ce0_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141392ce0_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _141392ce0_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141392ce0_VarType* BSScript_TypeInfo_ctor(_141392ce0_VarType* out, _141392ce0_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_141392ce0_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_8(void** objPtr, void* obj, _141392ce0_Policy* pol, _141392ce0_VM* vm);
_141392ce0_VarType* BSScript_TypeInfo_ctor_2(_141392ce0_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_141392ce0_Variable* v);
void BSScript_Variable_FromObject(_141392ce0_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141392ce0() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141392ce0_ObjPtr {
    void* ptr;
    _141392ce0_ObjPtr() : ptr(0) {}
    ~_141392ce0_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr_141392ce0(), p, false);
        }
    }
};

static inline void InitType_141392ce0(_141392ce0_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141392ce0(_141392ce0_Variable* v, const _141392ce0_VarType& t) {
    _141392ce0_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x11 and stores it in the output variable.
// src: reasoned name
_141392ce0_Variable* BindScriptObject_141392ce0(_141392ce0_Variable* out, void* obj, _141392ce0_VM* vm) {
    InitType_141392ce0(&out->type);
    out->value = 0;
    if (obj) {
        _141392ce0_VarType vt;
        {
            _141392ce0_TypePtr tp;
            _141392ce0_VarType tmp;
            _141392ce0_VarType def;
            _141392ce0_VarType* p;
            if (vm->ResolveType(0x11, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _141392ce0_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x11, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_8(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141392ce0_VarType tmp2;
            ResetVar_141392ce0(out, *BSScript_TypeInfo_ctor_2(&tmp2, info, false));
            BSScript_Variable_FromObject(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141392ce0

// @f4 0x141393d90
// BSAnimationGraphManager::ForEachSubGraphManager<GameScript::A0x930aebc0::`anonymous namespace'::SetSubGraphFloatVariableFunctor>   bsanimationgraphmanager.h:193
namespace f4m_141393da0 {
template <class T0, class T1> class BSTArray;

extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

namespace AnimationSystemUtils
{
template <class T>
struct SetGraphVariableFunctor
{
    const void* pName;
    T tValue;
};
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

class BSAnimationGraphManager;

// A reference to an object that counts its own references.
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Release(pPtr);
    }
    static void Release(T* apPtr)
    {
        if (!_InterlockedDecrement(&apPtr->iRefCount))
            apPtr->DeleteThis(1);
    }

    T* pPtr;
};

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

class BSAnimationGraphManager
{
public:
    // A sub manager reference whose low bit is a flag.
    class DependentManagerSmartPtr : public BSTSmartPointer<BSAnimationGraphManager>
    {
    public:
        DependentManagerSmartPtr(const DependentManagerSmartPtr& arOther)
            : BSTSmartPointer<BSAnimationGraphManager>(arOther.QManager())
        {
            uiBits() = arOther.uiBits();
        }
        ~DependentManagerSmartPtr() { pPtr = QManager(); }

        BSAnimationGraphManager* QManager() const
        {
            return reinterpret_cast<BSAnimationGraphManager*>(reinterpret_cast<const uintptr_t&>(pPtr) & ~(uintptr_t)1);
        }
        uintptr_t& uiBits() { return reinterpret_cast<uintptr_t&>(pPtr); }
        const uintptr_t& uiBits() const { return reinterpret_cast<const uintptr_t&>(pPtr); }
    };

    class SubManagerArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    public:
        typedef BSTArrayIterator<DependentManagerSmartPtr> iterator;
        iterator begin() { return iterator(size == 0 ? 0 : (DependentManagerSmartPtr*)data); }
        iterator end() { return iterator(size == 0 ? 0 : (DependentManagerSmartPtr*)data + size); }
    };

    virtual void DeleteThis(unsigned int auiFlags);   // slot 0
    void IncRef() { _InterlockedIncrement(&iRefCount); }

    template <class T>
    void ForEachAnimationGraph(T& arFunctor);

    void BSAnimationGraphManager_ForEachSubGraphManager(struct ScriptSubGraphFloatVariableFunctor& arFunctor);

    volatile long iRefCount;                    // 0x08
    char cPad0C[0x58 - 0x0C];
    SubManagerArray spSubManagersA;             // 0x58
    char cPad70[0xC8 - 0x70];
    BSSpinLock slUpdateLock;                    // 0xC8
    BSSpinLock slDependentManagerLock;          // 0xD0
    unsigned int uiActiveGraph;                 // 0xD8
    unsigned int uiGenerateDepth;               // 0xDC
};

struct ScriptSubGraphFloatVariableFunctor : public AnimationSystemUtils::SetGraphVariableFunctor<float>
{
    void operator()(BSAnimationGraphManager& arManager)
    {
        arManager.ForEachAnimationGraph<AnimationSystemUtils::SetGraphVariableFunctor<float> >(*this);
    }
};

struct Holder : BSTIteratorBase
{
    explicit Holder(BSAnimationGraphManager::DependentManagerSmartPtr* a) : p(a) {}
    BSAnimationGraphManager::DependentManagerSmartPtr* p;
};

// src: PC_PDB_2019 0x141393da0
void BSAnimationGraphManager::BSAnimationGraphManager_ForEachSubGraphManager(ScriptSubGraphFloatVariableFunctor& arFunctor)
{
    MemoryContextScope kContext(0x73);
    BSAutoLock<BSSpinLock> kLock(slDependentManagerLock);
    for (SubManagerArray::iterator it = spSubManagersA.begin(), itEnd = spSubManagersA.end(); it != itEnd; ++it)
    {
        DependentManagerSmartPtr curr(*it);
        Holder h(&curr);
        if (curr.QManager())
            arFunctor(*curr.QManager());
    }
}
}   // namespace f4m_141393da0

// @f4 0x141393fb0
// BSScript::IVirtualMachine::PostErrorToLogger<char [256]>   bsscriptivirtualmachine.h:548
namespace f4m_141393fc0 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dfc8;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dfc8;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_2(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_141393fc0

// @f4 0x141394040
// BSScript::IVirtualMachine::PostErrorToLogger<char const [24]>   bsscriptivirtualmachine.h:548
namespace f4m_141394050 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_3(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_141394050

// @f4 0x1413940d0
// BSScript::IVirtualMachine::PostErrorToLogger<char const [25]>   bsscriptivirtualmachine.h:548
namespace f4m_1413940e0 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_4(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_1413940e0

// @f4 0x141394160
// BSScript::IVirtualMachine::PostErrorToLogger<char const [26]>   bsscriptivirtualmachine.h:548
namespace f4m_141394170 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_141394170

// @f4 0x1413941f0
// BSScript::IVirtualMachine::PostErrorToLogger<char const [27]>   bsscriptivirtualmachine.h:548
namespace f4m_141394200 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_5(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_141394200

// @f4 0x141394280
// BSScript::IVirtualMachine::PostErrorToLogger<char const [28]>   bsscriptivirtualmachine.h:548
namespace f4m_141394290 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_6(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_141394290

// @f4 0x141394310
// BSScript::IVirtualMachine::PostErrorToLogger<char const [29]>   bsscriptivirtualmachine.h:548
namespace f4m_141394320 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_7(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_141394320

// @f4 0x1413943a0
// BSScript::IVirtualMachine::PostErrorToLogger<char const [30]>   bsscriptivirtualmachine.h:548
namespace f4m_1413943b0 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_8(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_1413943b0

// @f4 0x141394430
// BSScript::IVirtualMachine::PostErrorToLogger<char const [33]>   bsscriptivirtualmachine.h:548
namespace f4m_141394440 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_9(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_141394440

// @f4 0x1413944c0
// BSScript::IVirtualMachine::PostErrorToLogger<char const [35]>   bsscriptivirtualmachine.h:548
namespace f4m_1413944d0 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_10(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_1413944d0

// @f4 0x141394550
// BSScript::IVirtualMachine::PostErrorToLogger<char const [36]>   bsscriptivirtualmachine.h:548
namespace f4m_141394560 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_11(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_141394560

// @f4 0x1413945e0
// BSScript::IVirtualMachine::PostErrorToLogger<char const [37]>   bsscriptivirtualmachine.h:548
namespace f4m_1413945f0 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_12(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_1413945f0

// @f4 0x141394670
// BSScript::IVirtualMachine::PostErrorToLogger<char const [38]>   bsscriptivirtualmachine.h:548
namespace f4m_141394680 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_13(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_141394680

// @f4 0x141394790
// BSScript::IVirtualMachine::PostErrorToLogger<char const [41]>   bsscriptivirtualmachine.h:548
namespace f4m_1413947a0 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_14(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_1413947a0

// @f4 0x141394820
// BSScript::IVirtualMachine::PostErrorToLogger<char const [42]>   bsscriptivirtualmachine.h:548
namespace f4m_141394830 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_15(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_141394830

// @f4 0x1413948b0
// BSScript::IVirtualMachine::PostErrorToLogger<char const [43]>   bsscriptivirtualmachine.h:548
namespace f4m_1413948c0 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_16(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_1413948c0

// @f4 0x141394940
// BSScript::IVirtualMachine::PostErrorToLogger<char const [44]>   bsscriptivirtualmachine.h:548
namespace f4m_141394950 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_17(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_141394950

// @f4 0x141394a60
// BSScript::IVirtualMachine::PostErrorToLogger<char const [47]>   bsscriptivirtualmachine.h:548
namespace f4m_141394a70 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_18(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_141394a70

// @f4 0x141394af0
// BSScript::IVirtualMachine::PostErrorToLogger<char const [48]>   bsscriptivirtualmachine.h:548
namespace f4m_141394b00 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_19(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_141394b00

// @f4 0x141394c10
// BSScript::IVirtualMachine::PostErrorToLogger<char const [53]>   bsscriptivirtualmachine.h:548
namespace f4m_141394c20 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_20(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_141394c20

// @f4 0x141394d30
// BSScript::IVirtualMachine::PostErrorToLogger<char const [61]>   bsscriptivirtualmachine.h:548
namespace f4m_141394d40 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_21(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_141394d40

// @f4 0x141394dc0
// BSScript::IVirtualMachine::PostErrorToLogger<char [1024]>   bsscriptivirtualmachine.h:548
namespace f4m_141394dd0 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dfc8;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dfc8;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_22(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_141394dd0

// @f4 0x141394e50
// BSScript::IVirtualMachine::PostErrorToLogger<char const [74]>   bsscriptivirtualmachine.h:548
namespace f4m_141394e60 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_23(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_141394e60

// @f4 0x141394f70
// BSScript::ArrayWrapper<Actor *>::ReplaceArray<BSScrapArrayAllocator>   bsscriptarraywrapper.h:94
namespace f4m_141394f80 {
// src: PC_PDB_2019 0x1413abd90

class ScrapHeap;
class Actor;
class ActorRefType;
class TESObjectREFR;

class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t uiAllocSize;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(this->data)[auiIndex];
    }
    const T& operator[](uint32_t auiIndex) const
    {
        return static_cast<const T*>(this->data)[auiIndex];
    }
};

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuf, unsigned int* apState);
public:
    char mgrStorage[0x480];

    void Deallocate(void* apMem, bool abAligned);
    static MemoryManager& GetSingleton();
};

extern "C" {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
}

__forceinline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p)
            _InterlockedIncrement(&p->uiRefCount);
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

namespace BSScript {

class ObjectTypeInfo;
class IVirtualMachine;

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kFloatArray = 14,
        kVarArray = 16
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }
    TypeInfo(RawType aType, bool abIsArray)
    {
        TypeInfo base(aType);
        uData = base.uData;
        if (abIsArray)
            uData.eRawType = static_cast<RawType>(aType + 10);
    }
};

class Array;

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetFloat_Fast(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        value.raw = conv.u;
    }

    void FromArray(const BSTSmartPointer<Array>& aspArray);

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class Array : public BSIntrusiveRefCounted {
public:
    ~Array();

    static void operator delete(void* apPtr)
    {
        MemoryManager::GetSingleton().Deallocate(apPtr, false);
    }

    TypeInfo ElementType;
    BSSpinLock ElementsLock;
    BSTArray<Variable, BSTArrayHeapAllocator> ElementsA;
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual bool CreateArray(const TypeInfo& arType, uint32_t auiSize, BSTSmartPointer<Array>& aspOutArray) = 0;
};

} // namespace BSScript

BSScript::Variable BSScript_Internal_CreateVarFromValue(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_2(ActorRefType*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_3(TESObjectREFR*, BSScript::IVirtualMachine&);

namespace BSScript {

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<Variable> {
    static Variable CreateVarFromValue(Variable aVal, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable CreateVarFromValue(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat_Fast(aVal);
        return v;
    }
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable CreateVarFromValue(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue(apVal, arVM); }
};

template <>
struct TypeTraits<ActorRefType*> {
    static __forceinline Variable CreateVarFromValue(ActorRefType* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_2(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static __forceinline Variable CreateVarFromValue(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_3(apVal, arVM); }
};

template <class T>
struct ArrayTypeHelper;

template <>
struct ArrayTypeHelper<Variable> {
    static __forceinline TypeInfo GetArrayType(IVirtualMachine&)
    {
        return TypeInfo(TypeInfo::kVar, true);
    }
};

template <>
struct ArrayTypeHelper<float> {
    static __forceinline TypeInfo GetArrayType(IVirtualMachine&)
    {
        return TypeInfo(TypeInfo::kFloat, true);
    }
};

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    static TypeInfo QTypeInfo(IVirtualMachine& arVM);

    template <class Allocator>
    void ReplaceArray(const BSTArray<T, Allocator>& arArray, IVirtualMachine& arVM)
    {
        kArrayVar = Variable(QTypeInfo(arVM));
        uint32_t uiCount = arArray.size;
        if (uiCount != 0) {
            BSTSmartPointer<Array> spArray;
            if (arVM.CreateArray(QTypeInfo(arVM), uiCount, spArray) && spArray.get()) {
                for (uint32_t i = 0; i < arArray.size; ++i) {
                    spArray->ElementsA[i] = TypeTraits<T>::CreateVarFromValue(arArray[i], arVM);
                }
                kArrayVar.FromArray(spArray);
            }
        }
    }
};

template void ArrayWrapper<Actor*>::ReplaceArray<BSScrapArrayAllocator>(const BSTArray<Actor*, BSScrapArrayAllocator>&, IVirtualMachine&);

} // namespace BSScript
}   // namespace f4m_141394f80

// @f4 0x141395a10
// BSScript::NativeFunction0<Actor,BSScript::ArrayWrapper<Actor *> >::NativeFunction0<Actor,BSScript::ArrayWrapper<Actor *> >   bsscriptnativefunctionimpl.inl:56
namespace f4m_141395a20 {
typedef uint64_t vfunc_t(...);

extern uint8_t DAT_142d95a98;
extern __declspec(thread) uint32_t etMemContextS;
uint8_t * BSScript_ArrayWrapper_QTypeInfo(uint8_t *, uint8_t *);
uint8_t NF_util_NativeFunctionBase_ctor(uint8_t *, char *, char *, bool, uint32_t);


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
uint8_t * BSScript_NativeFunction0_ctor(uint8_t *self,char *a1, char *a2, vfunc_t *a3, uint8_t *a4)
{

    NF_util_NativeFunctionBase_ctor((uint8_t *)self,a1,a2,false,0);
    *(vfunc_t **)(self + 0x50) = a3;
    *(uint8_t ***)self = (uint8_t **)(&DAT_142d95a98);
    MemoryContextScope ctx0(0x12);
    BSScript_ArrayWrapper_QTypeInfo((uint8_t *)&a4,*(uint8_t **)a4);
    *(uint8_t **)(self + 0x28) = a4;
    return self;
}
}   // namespace f4m_141395a20

// @f4 0x141395c40
// BSScript::NativeFunction1<Actor,int,Actor *>::NativeFunction1<Actor,int,Actor *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141395c50 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_141395c50
{
	int m_savedState;

	ScriptStateScope_141395c50()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_141395c50
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_141395c50() {}
	explicit ScriptTypeInfo_141395c50(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_141395c50 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_141395c50
{
	virtual ~ScriptObjectTypeInfo_141395c50();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_141395c50
{
	ScriptObjectTypeInfo_141395c50* m_object;

	ScriptObjectTypePtr_141395c50() : m_object(0) {}
	~ScriptObjectTypePtr_141395c50()
	{
		ScriptObjectTypeInfo_141395c50* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_141395c50
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_141395c50& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_141395c50
{
	void* m_name;
	ScriptTypeInfo_141395c50 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_141395c50
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_141395c50 m_returnType;
	ScriptParameter_141395c50* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_141395c50* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d967e8;

static ScriptTypeInfo_141395c50 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_141395c50(a_rawType + 10) : ScriptTypeInfo_141395c50(a_rawType);
}

static ScriptTypeInfo_141395c50 ObjectParameterType(ScriptVirtualMachine_141395c50* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_141395c50 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_141395c50(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VActor@@HPEAV1@);
// returns raw type 3 (Int), the parameter is an object of form type 0x41.
struct ScriptNativeFunction1_141395c50 : ScriptNativeFunctionBase_141395c50
{
	void* m_callback;

	ScriptNativeFunction1_141395c50* BSScript_NativeFunction1_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141395c50** a_vm);
};

ScriptNativeFunction1_141395c50* ScriptNativeFunction1_141395c50::BSScript_NativeFunction1_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141395c50** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d967e8;
	ScriptStateScope_141395c50 stateScope;
	m_returnType = RawParameterType(3, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x41);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_141395c50

// @f4 0x141395d40
// BSScript::NativeFunction1<Actor,int,TESFaction *>::NativeFunction1<Actor,int,TESFaction *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141395d50 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_141395d50
{
	int m_savedState;

	ScriptStateScope_141395d50()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_141395d50
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_141395d50() {}
	explicit ScriptTypeInfo_141395d50(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_141395d50 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_141395d50
{
	virtual ~ScriptObjectTypeInfo_141395d50();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_141395d50
{
	ScriptObjectTypeInfo_141395d50* m_object;

	ScriptObjectTypePtr_141395d50() : m_object(0) {}
	~ScriptObjectTypePtr_141395d50()
	{
		ScriptObjectTypeInfo_141395d50* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_141395d50
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_141395d50& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_141395d50
{
	void* m_name;
	ScriptTypeInfo_141395d50 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_141395d50
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_141395d50 m_returnType;
	ScriptParameter_141395d50* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_141395d50* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d96218;

static ScriptTypeInfo_141395d50 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_141395d50(a_rawType + 10) : ScriptTypeInfo_141395d50(a_rawType);
}

static ScriptTypeInfo_141395d50 ObjectParameterType(ScriptVirtualMachine_141395d50* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_141395d50 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_141395d50(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VActor@@HPEAVTESFaction@@);
// returns raw type 3 (Int), the parameter is an object of form type 0xe.
struct ScriptNativeFunction1_141395d50 : ScriptNativeFunctionBase_141395d50
{
	void* m_callback;

	ScriptNativeFunction1_141395d50* BSScript_NativeFunction1_ctor_2(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141395d50** a_vm);
};

ScriptNativeFunction1_141395d50* ScriptNativeFunction1_141395d50::BSScript_NativeFunction1_ctor_2(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141395d50** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d96218;
	ScriptStateScope_141395d50 stateScope;
	m_returnType = RawParameterType(3, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0xe);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_141395d50

// @f4 0x141395e40
// BSScript::NativeFunction1<Actor,unsigned int,Actor *>::NativeFunction1<Actor,unsigned int,Actor *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141395e50 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_141395e50
{
	int m_savedState;

	ScriptStateScope_141395e50()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_141395e50
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_141395e50() {}
	explicit ScriptTypeInfo_141395e50(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_141395e50 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_141395e50
{
	virtual ~ScriptObjectTypeInfo_141395e50();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_141395e50
{
	ScriptObjectTypeInfo_141395e50* m_object;

	ScriptObjectTypePtr_141395e50() : m_object(0) {}
	~ScriptObjectTypePtr_141395e50()
	{
		ScriptObjectTypeInfo_141395e50* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_141395e50
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_141395e50& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_141395e50
{
	void* m_name;
	ScriptTypeInfo_141395e50 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_141395e50
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_141395e50 m_returnType;
	ScriptParameter_141395e50* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_141395e50* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d962d8;

static ScriptTypeInfo_141395e50 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_141395e50(a_rawType + 10) : ScriptTypeInfo_141395e50(a_rawType);
}

static ScriptTypeInfo_141395e50 ObjectParameterType(ScriptVirtualMachine_141395e50* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_141395e50 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_141395e50(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VActor@@IPEAV1@);
// returns raw type 3 (Int), the parameter is an object of form type 0x41.
struct ScriptNativeFunction1_141395e50 : ScriptNativeFunctionBase_141395e50
{
	void* m_callback;

	ScriptNativeFunction1_141395e50* BSScript_NativeFunction1_ctor_3(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141395e50** a_vm);
};

ScriptNativeFunction1_141395e50* ScriptNativeFunction1_141395e50::BSScript_NativeFunction1_ctor_3(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141395e50** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d962d8;
	ScriptStateScope_141395e50 stateScope;
	m_returnType = RawParameterType(3, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x41);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_141395e50

// @f4 0x141395f40
// BSScript::NativeFunction1<Actor,unsigned int,TESObjectREFR *>::NativeFunction1<Actor,unsigned int,TESObjectREFR *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141395f50 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_141395f50
{
	int m_savedState;

	ScriptStateScope_141395f50()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_141395f50
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_141395f50() {}
	explicit ScriptTypeInfo_141395f50(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_141395f50 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_141395f50
{
	virtual ~ScriptObjectTypeInfo_141395f50();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_141395f50
{
	ScriptObjectTypeInfo_141395f50* m_object;

	ScriptObjectTypePtr_141395f50() : m_object(0) {}
	~ScriptObjectTypePtr_141395f50()
	{
		ScriptObjectTypeInfo_141395f50* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_141395f50
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_141395f50& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_141395f50
{
	void* m_name;
	ScriptTypeInfo_141395f50 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_141395f50
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_141395f50 m_returnType;
	ScriptParameter_141395f50* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_141395f50* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d98928;

static ScriptTypeInfo_141395f50 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_141395f50(a_rawType + 10) : ScriptTypeInfo_141395f50(a_rawType);
}

static ScriptTypeInfo_141395f50 ObjectParameterType(ScriptVirtualMachine_141395f50* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_141395f50 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_141395f50(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VActor@@IPEAVTESObjectREFR@@);
// returns raw type 3 (Int), the parameter is an object of form type 0x40.
struct ScriptNativeFunction1_141395f50 : ScriptNativeFunctionBase_141395f50
{
	void* m_callback;

	ScriptNativeFunction1_141395f50* BSScript_NativeFunction1_ctor_4(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141395f50** a_vm);
};

ScriptNativeFunction1_141395f50* ScriptNativeFunction1_141395f50::BSScript_NativeFunction1_ctor_4(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141395f50** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d98928;
	ScriptStateScope_141395f50 stateScope;
	m_returnType = RawParameterType(3, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x40);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_141395f50

// @f4 0x141396040
// BSScript::NativeFunction1<Actor,SpellItem *,unsigned int>::NativeFunction1<Actor,SpellItem *,unsigned int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141396050 {
// src: PC_PDB_2019 0x141396050

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0>
class NativeFunction1 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0);

    NativeFunction1(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 1)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
    }

    virtual ~NativeFunction1();

protected:
    StubType pStub;
};

template NativeFunction1<Actor, SpellItem*, unsigned int>::NativeFunction1(
    const char*,
    const char*,
    SpellItem* (*)(IVirtualMachine*, uint32_t, Actor*, unsigned int),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_141396050

// @f4 0x141396150
// BSScript::NativeFunction1<Actor,TESObjectWEAP *,unsigned int>::NativeFunction1<Actor,TESObjectWEAP *,unsigned int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141396160 {
// src: PC_PDB_2019 0x141396160

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0>
class NativeFunction1 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0);

    NativeFunction1(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 1)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
    }

    virtual ~NativeFunction1();

protected:
    StubType pStub;
};

template NativeFunction1<Actor, TESObjectWEAP*, unsigned int>::NativeFunction1(
    const char*,
    const char*,
    TESObjectWEAP* (*)(IVirtualMachine*, uint32_t, Actor*, unsigned int),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_141396160

// @f4 0x1413963a0
// BSScript::NativeFunction1<Actor,void,Actor *>::NativeFunction1<Actor,void,Actor *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413963b0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_1413963b0
{
	int m_savedState;

	ScriptStateScope_1413963b0()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413963b0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413963b0() {}
	explicit ScriptTypeInfo_1413963b0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}
};

ScriptTypeInfo_1413963b0 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413963b0
{
	virtual ~ScriptObjectTypeInfo_1413963b0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413963b0
{
	ScriptObjectTypeInfo_1413963b0* m_object;

	ScriptObjectTypePtr_1413963b0() : m_object(0) {}
	~ScriptObjectTypePtr_1413963b0()
	{
		ScriptObjectTypeInfo_1413963b0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413963b0
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413963b0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413963b0
{
	void* m_name;
	ScriptTypeInfo_1413963b0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413963b0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413963b0 m_returnType;
	ScriptParameter_1413963b0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413963b0* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d97098;

static ScriptTypeInfo_1413963b0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413963b0(a_rawType + 10) : ScriptTypeInfo_1413963b0(a_rawType);
}

static ScriptTypeInfo_1413963b0 ObjectParameterType(ScriptVirtualMachine_1413963b0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413963b0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_1413963b0(1);
}

// A native function taking one Actor parameter and returning nothing.
struct ScriptNativeFunction1_1413963b0 : ScriptNativeFunctionBase_1413963b0
{
	void* m_callback;

	ScriptNativeFunction1_1413963b0* BSScript_NativeFunction1_ctor_5(const char* asName, const char* asObjName, void* apStub, ScriptVirtualMachine_1413963b0** apVM);
};

ScriptNativeFunction1_1413963b0* ScriptNativeFunction1_1413963b0::BSScript_NativeFunction1_ctor_5(const char* asName, const char* asObjName, void* apStub, ScriptVirtualMachine_1413963b0** apVM)
{
	NF_util_NativeFunctionBase_ctor(asName, asObjName, false, 1);
	m_callback = apStub;
	m_vtable = &DAT_142d97098;
	ScriptStateScope_1413963b0 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*apVM, 0x41);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413963b0

// @f4 0x1413964a0
// BSScript::NativeFunction1<Actor,void,BGSKeyword *>::NativeFunction1<Actor,void,BGSKeyword *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413964b0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_1413964b0
{
	int m_savedState;

	ScriptStateScope_1413964b0()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413964b0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413964b0() {}
	explicit ScriptTypeInfo_1413964b0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}
};

ScriptTypeInfo_1413964b0 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413964b0
{
	virtual ~ScriptObjectTypeInfo_1413964b0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413964b0
{
	ScriptObjectTypeInfo_1413964b0* m_object;

	ScriptObjectTypePtr_1413964b0() : m_object(0) {}
	~ScriptObjectTypePtr_1413964b0()
	{
		ScriptObjectTypeInfo_1413964b0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413964b0
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413964b0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413964b0
{
	void* m_name;
	ScriptTypeInfo_1413964b0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413964b0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413964b0 m_returnType;
	ScriptParameter_1413964b0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413964b0* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d97e08;

static ScriptTypeInfo_1413964b0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413964b0(a_rawType + 10) : ScriptTypeInfo_1413964b0(a_rawType);
}

static ScriptTypeInfo_1413964b0 ObjectParameterType(ScriptVirtualMachine_1413964b0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413964b0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_1413964b0(1);
}

// src: PC_PDB_2019 0x1413964b0
struct ScriptNativeFunction1_1413964b0 : ScriptNativeFunctionBase_1413964b0
{
	void* m_callback;

	ScriptNativeFunction1_1413964b0* BSScript_NativeFunction1_ctor_6(const char* asName, const char* asObjName, void* apStub, ScriptVirtualMachine_1413964b0** apVM);
};

ScriptNativeFunction1_1413964b0* ScriptNativeFunction1_1413964b0::BSScript_NativeFunction1_ctor_6(const char* asName, const char* asObjName, void* apStub, ScriptVirtualMachine_1413964b0** apVM)
{
	NF_util_NativeFunctionBase_ctor(asName, asObjName, false, 1);
	m_callback = apStub;
	m_vtable = &DAT_142d97e08;
	ScriptStateScope_1413964b0 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*apVM, 4);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413964b0

// @f4 0x1413965a0
// BSScript::NativeFunction1<Actor,void,BGSPerk *>::NativeFunction1<Actor,void,BGSPerk *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413965b0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_1413965b0
{
	int m_savedState;

	ScriptStateScope_1413965b0()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413965b0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413965b0() {}
	explicit ScriptTypeInfo_1413965b0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413965b0 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413965b0
{
	virtual ~ScriptObjectTypeInfo_1413965b0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413965b0
{
	ScriptObjectTypeInfo_1413965b0* m_object;

	ScriptObjectTypePtr_1413965b0() : m_object(0) {}
	~ScriptObjectTypePtr_1413965b0()
	{
		ScriptObjectTypeInfo_1413965b0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413965b0
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413965b0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413965b0
{
	void* m_name;
	ScriptTypeInfo_1413965b0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413965b0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413965b0 m_returnType;
	ScriptParameter_1413965b0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413965b0* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d979a8;

static ScriptTypeInfo_1413965b0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413965b0(a_rawType + 10) : ScriptTypeInfo_1413965b0(a_rawType);
}

static ScriptTypeInfo_1413965b0 ObjectParameterType(ScriptVirtualMachine_1413965b0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413965b0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_1413965b0(1);
}

// A native function of one parameter of Actor returning nothing (BGSPerk*).
struct ScriptNativeFunction1_1413965b0 : ScriptNativeFunctionBase_1413965b0
{
	void* m_callback;

	ScriptNativeFunction1_1413965b0* BSScript_NativeFunction1_ctor_7(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413965b0** a_vm);
};

ScriptNativeFunction1_1413965b0* ScriptNativeFunction1_1413965b0::BSScript_NativeFunction1_ctor_7(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413965b0** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d979a8;
	ScriptStateScope_1413965b0 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x5f);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413965b0

// @f4 0x1413966a0
// BSScript::NativeFunction1<Actor,void,BGSTextureSet *>::NativeFunction1<Actor,void,BGSTextureSet *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413966b0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_1413966b0
{
	int m_savedState;

	ScriptStateScope_1413966b0()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413966b0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413966b0() {}
	explicit ScriptTypeInfo_1413966b0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413966b0 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413966b0
{
	virtual ~ScriptObjectTypeInfo_1413966b0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413966b0
{
	ScriptObjectTypeInfo_1413966b0* m_object;

	ScriptObjectTypePtr_1413966b0() : m_object(0) {}
	~ScriptObjectTypePtr_1413966b0()
	{
		ScriptObjectTypeInfo_1413966b0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413966b0
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413966b0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413966b0
{
	void* m_name;
	ScriptTypeInfo_1413966b0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413966b0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413966b0 m_returnType;
	ScriptParameter_1413966b0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413966b0* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d97ee8;

static ScriptTypeInfo_1413966b0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413966b0(a_rawType + 10) : ScriptTypeInfo_1413966b0(a_rawType);
}

static ScriptTypeInfo_1413966b0 ObjectParameterType(ScriptVirtualMachine_1413966b0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413966b0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_1413966b0(1);
}

// A native function of one parameter of Actor returning nothing (BGSTextureSet*).
struct ScriptNativeFunction1_1413966b0 : ScriptNativeFunctionBase_1413966b0
{
	void* m_callback;

	ScriptNativeFunction1_1413966b0* BSScript_NativeFunction1_ctor_8(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413966b0** a_vm);
};

ScriptNativeFunction1_1413966b0* ScriptNativeFunction1_1413966b0::BSScript_NativeFunction1_ctor_8(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413966b0** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d97ee8;
	ScriptStateScope_1413966b0 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 9);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413966b0

// @f4 0x1413967a0
// BSScript::NativeFunction1<Actor,void,BGSVoiceType *>::NativeFunction1<Actor,void,BGSVoiceType *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413967b0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_1413967b0
{
	int m_savedState;

	ScriptStateScope_1413967b0()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413967b0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413967b0() {}
	explicit ScriptTypeInfo_1413967b0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413967b0 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413967b0
{
	virtual ~ScriptObjectTypeInfo_1413967b0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413967b0
{
	ScriptObjectTypeInfo_1413967b0* m_object;

	ScriptObjectTypePtr_1413967b0() : m_object(0) {}
	~ScriptObjectTypePtr_1413967b0()
	{
		ScriptObjectTypeInfo_1413967b0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413967b0
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413967b0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413967b0
{
	void* m_name;
	ScriptTypeInfo_1413967b0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413967b0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413967b0 m_returnType;
	ScriptParameter_1413967b0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413967b0* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d98288;

static ScriptTypeInfo_1413967b0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413967b0(a_rawType + 10) : ScriptTypeInfo_1413967b0(a_rawType);
}

static ScriptTypeInfo_1413967b0 ObjectParameterType(ScriptVirtualMachine_1413967b0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413967b0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_1413967b0(1);
}

// A native function of one parameter of Actor returning nothing (BGSVoiceType*).
struct ScriptNativeFunction1_1413967b0 : ScriptNativeFunctionBase_1413967b0
{
	void* m_callback;

	ScriptNativeFunction1_1413967b0* BSScript_NativeFunction1_ctor_9(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413967b0** a_vm);
};

ScriptNativeFunction1_1413967b0* ScriptNativeFunction1_1413967b0::BSScript_NativeFunction1_ctor_9(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413967b0** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d98288;
	ScriptStateScope_1413967b0 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x65);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413967b0

// @f4 0x1413968a0
// BSScript::NativeFunction1<Actor,void,TESCombatStyle *>::NativeFunction1<Actor,void,TESCombatStyle *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413968b0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_1413968b0
{
	int m_savedState;

	ScriptStateScope_1413968b0()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413968b0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413968b0() {}
	explicit ScriptTypeInfo_1413968b0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413968b0 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413968b0
{
	virtual ~ScriptObjectTypeInfo_1413968b0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413968b0
{
	ScriptObjectTypeInfo_1413968b0* m_object;

	ScriptObjectTypePtr_1413968b0() : m_object(0) {}
	~ScriptObjectTypePtr_1413968b0()
	{
		ScriptObjectTypeInfo_1413968b0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413968b0
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413968b0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413968b0
{
	void* m_name;
	ScriptTypeInfo_1413968b0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413968b0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413968b0 m_returnType;
	ScriptParameter_1413968b0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413968b0* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d97c78;

static ScriptTypeInfo_1413968b0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413968b0(a_rawType + 10) : ScriptTypeInfo_1413968b0(a_rawType);
}

static ScriptTypeInfo_1413968b0 ObjectParameterType(ScriptVirtualMachine_1413968b0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413968b0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_1413968b0(1);
}

// A native function of one parameter of Actor returning nothing (TESCombatStyle*).
struct ScriptNativeFunction1_1413968b0 : ScriptNativeFunctionBase_1413968b0
{
	void* m_callback;

	ScriptNativeFunction1_1413968b0* BSScript_NativeFunction1_ctor_10(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413968b0** a_vm);
};

ScriptNativeFunction1_1413968b0* ScriptNativeFunction1_1413968b0::BSScript_NativeFunction1_ctor_10(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413968b0** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d97c78;
	ScriptStateScope_1413968b0 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x53);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413968b0

// @f4 0x1413969a0
// BSScript::NativeFunction1<Actor,void,TESFaction *>::NativeFunction1<Actor,void,TESFaction *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413969b0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_1413969b0
{
	int m_savedState;

	ScriptStateScope_1413969b0()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413969b0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413969b0() {}
	explicit ScriptTypeInfo_1413969b0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413969b0 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413969b0
{
	virtual ~ScriptObjectTypeInfo_1413969b0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413969b0
{
	ScriptObjectTypeInfo_1413969b0* m_object;

	ScriptObjectTypePtr_1413969b0() : m_object(0) {}
	~ScriptObjectTypePtr_1413969b0()
	{
		ScriptObjectTypeInfo_1413969b0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413969b0
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413969b0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413969b0
{
	void* m_name;
	ScriptTypeInfo_1413969b0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413969b0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413969b0 m_returnType;
	ScriptParameter_1413969b0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413969b0* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d978e8;

static ScriptTypeInfo_1413969b0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413969b0(a_rawType + 10) : ScriptTypeInfo_1413969b0(a_rawType);
}

static ScriptTypeInfo_1413969b0 ObjectParameterType(ScriptVirtualMachine_1413969b0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413969b0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_1413969b0(1);
}

// A native function of one parameter of Actor returning nothing (BGSPerk*).
struct ScriptNativeFunction1_1413969b0 : ScriptNativeFunctionBase_1413969b0
{
	void* m_callback;

	ScriptNativeFunction1_1413969b0* BSScript_NativeFunction1_ctor_11(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413969b0** a_vm);
};

ScriptNativeFunction1_1413969b0* ScriptNativeFunction1_1413969b0::BSScript_NativeFunction1_ctor_11(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413969b0** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d978e8;
	ScriptStateScope_1413969b0 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0xe);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413969b0

// @f4 0x141396aa0
// BSScript::NativeFunction1<Actor,void,TESForm *>::NativeFunction1<Actor,void,TESForm *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141396ab0 {
// src: PC_PDB_2019 0x141396ab0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0>
class NativeFunction1 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0);

    NativeFunction1(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 1)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
    }

    virtual ~NativeFunction1();

protected:
    StubType pStub;
};

template NativeFunction1<Actor, void, TESForm*>::NativeFunction1(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, Actor*, TESForm*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_141396ab0

// @f4 0x141396ba0
// BSScript::NativeFunction1<Actor,void,TESObjectREFR *>::NativeFunction1<Actor,void,TESObjectREFR *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141396bb0 {
// src: PC_PDB_2019 0x141396bb0
// A native script function constructor, ported from the byte-matched 0x1413965b0.
// It builds the base NativeFunctionBase, records the callback and vtable, then
// fills the return type and the single parameter type under a thread-local
// state word, restoring that word afterwards.
//
// The __declspec(thread) global is the game's real thread-local state word and
// the refcount field is genuinely volatile, as in the matched family source
// 0x1413965b0. The two helpers are the real functions used by the source: the
// thread-local scope and the object-type lookup, not codegen steering.
// This matches under /O2 /GS- /MD /GR (the gate's accepted alternative flag
// set). With the listed /EHsc added, the inlined helper is emitted as a real
// call and the function is 162 bytes instead of 247.


// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_141396bb0
{
	int m_savedState;

	ScriptStateScope_141396bb0()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_141396bb0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_141396bb0() {}
	explicit ScriptTypeInfo_141396bb0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}
};

ScriptTypeInfo_141396bb0 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_141396bb0
{
	virtual ~ScriptObjectTypeInfo_141396bb0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand: decrement the count and
// delete the object when it reaches zero.
struct ScriptObjectTypePtr_141396bb0
{
	ScriptObjectTypeInfo_141396bb0* m_object;

	ScriptObjectTypePtr_141396bb0() : m_object(0) {}
	~ScriptObjectTypePtr_141396bb0()
	{
		ScriptObjectTypeInfo_141396bb0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_141396bb0
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_141396bb0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_141396bb0
{
	void* m_name;
	ScriptTypeInfo_141396bb0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_141396bb0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_141396bb0 m_returnType;
	ScriptParameter_141396bb0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_141396bb0* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d97fe8;

static ScriptTypeInfo_141396bb0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_141396bb0(a_rawType + 10) : ScriptTypeInfo_141396bb0(a_rawType);
}

static ScriptTypeInfo_141396bb0 ObjectParameterType(ScriptVirtualMachine_141396bb0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_141396bb0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_141396bb0(1);
}

// Native function of one object parameter of form type 0x40, returning no value.
struct ScriptNativeFunction1_141396bb0 : ScriptNativeFunctionBase_141396bb0
{
	void* m_callback;

	ScriptNativeFunction1_141396bb0* BSScript_NativeFunction1_ctor_12(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141396bb0** a_vm);
};

ScriptNativeFunction1_141396bb0* ScriptNativeFunction1_141396bb0::BSScript_NativeFunction1_ctor_12(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141396bb0** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d97fe8;
	ScriptStateScope_141396bb0 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x40);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_141396bb0

// @f4 0x141396ca0
// BSScript::NativeFunction1<Actor,void,TESRace *>::NativeFunction1<Actor,void,TESRace *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141396cb0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_141396cb0
{
	int m_savedState;

	ScriptStateScope_141396cb0()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_141396cb0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_141396cb0() {}
	explicit ScriptTypeInfo_141396cb0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_141396cb0 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_141396cb0
{
	virtual ~ScriptObjectTypeInfo_141396cb0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_141396cb0
{
	ScriptObjectTypeInfo_141396cb0* m_object;

	ScriptObjectTypePtr_141396cb0() : m_object(0) {}
	~ScriptObjectTypePtr_141396cb0()
	{
		ScriptObjectTypeInfo_141396cb0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_141396cb0
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_141396cb0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_141396cb0
{
	void* m_name;
	ScriptTypeInfo_141396cb0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_141396cb0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_141396cb0 m_returnType;
	ScriptParameter_141396cb0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_141396cb0* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d98388;

static ScriptTypeInfo_141396cb0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_141396cb0(a_rawType + 10) : ScriptTypeInfo_141396cb0(a_rawType);
}

static ScriptTypeInfo_141396cb0 ObjectParameterType(ScriptVirtualMachine_141396cb0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_141396cb0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_141396cb0(1);
}

// A native function of one parameter of Actor returning nothing (TESRace*).
struct ScriptNativeFunction1_141396cb0 : ScriptNativeFunctionBase_141396cb0
{
	void* m_callback;

	ScriptNativeFunction1_141396cb0* BSScript_NativeFunction1_ctor_13(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141396cb0** a_vm);
};

ScriptNativeFunction1_141396cb0* ScriptNativeFunction1_141396cb0::BSScript_NativeFunction1_ctor_13(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141396cb0** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d98388;
	ScriptStateScope_141396cb0 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x11);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_141396cb0

// @f4 0x141396ee0
// BSScript::NativeFunction1<Actor,bool,Actor *>::NativeFunction1<Actor,bool,Actor *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141396ef0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_141396ef0
{
	int m_savedState;

	ScriptStateScope_141396ef0()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_141396ef0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_141396ef0() {}
	explicit ScriptTypeInfo_141396ef0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_141396ef0 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_141396ef0
{
	virtual ~ScriptObjectTypeInfo_141396ef0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_141396ef0
{
	ScriptObjectTypeInfo_141396ef0* m_object;

	ScriptObjectTypePtr_141396ef0() : m_object(0) {}
	~ScriptObjectTypePtr_141396ef0()
	{
		ScriptObjectTypeInfo_141396ef0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_141396ef0
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_141396ef0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_141396ef0
{
	void* m_name;
	ScriptTypeInfo_141396ef0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_141396ef0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_141396ef0 m_returnType;
	ScriptParameter_141396ef0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_141396ef0* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d96a68;

static ScriptTypeInfo_141396ef0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_141396ef0(a_rawType + 10) : ScriptTypeInfo_141396ef0(a_rawType);
}

static ScriptTypeInfo_141396ef0 ObjectParameterType(ScriptVirtualMachine_141396ef0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_141396ef0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_141396ef0(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VTESObjectREFR@@_NPEAVActor@@);
// returns raw type 5 (Float), the parameter is an object of form type 0x41.
struct ScriptNativeFunction1_141396ef0 : ScriptNativeFunctionBase_141396ef0
{
	void* m_callback;

	ScriptNativeFunction1_141396ef0* BSScript_NativeFunction1_ctor_14(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141396ef0** a_vm);
};

ScriptNativeFunction1_141396ef0* ScriptNativeFunction1_141396ef0::BSScript_NativeFunction1_ctor_14(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141396ef0** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d96a68;
	ScriptStateScope_141396ef0 stateScope;
	m_returnType = RawParameterType(5, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x41);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_141396ef0

// @f4 0x141396fe0
// BSScript::NativeFunction1<Actor,bool,BGSKeyword *>::NativeFunction1<Actor,bool,BGSKeyword *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141396ff0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_141396ff0
{
	int m_savedState;

	ScriptStateScope_141396ff0()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_141396ff0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_141396ff0() {}
	explicit ScriptTypeInfo_141396ff0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_141396ff0 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_141396ff0
{
	virtual ~ScriptObjectTypeInfo_141396ff0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_141396ff0
{
	ScriptObjectTypeInfo_141396ff0* m_object;

	ScriptObjectTypePtr_141396ff0() : m_object(0) {}
	~ScriptObjectTypePtr_141396ff0()
	{
		ScriptObjectTypeInfo_141396ff0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_141396ff0
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_141396ff0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_141396ff0
{
	void* m_name;
	ScriptTypeInfo_141396ff0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_141396ff0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_141396ff0 m_returnType;
	ScriptParameter_141396ff0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_141396ff0* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d953c8;

static ScriptTypeInfo_141396ff0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_141396ff0(a_rawType + 10) : ScriptTypeInfo_141396ff0(a_rawType);
}

static ScriptTypeInfo_141396ff0 ObjectParameterType(ScriptVirtualMachine_141396ff0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_141396ff0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_141396ff0(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VActor@@_NPEAVBGSKeyword@@@);
// returns raw type 5 (Bool), the parameter is an object of form type 4.
struct ScriptNativeFunction1_141396ff0 : ScriptNativeFunctionBase_141396ff0
{
	void* m_callback;

	ScriptNativeFunction1_141396ff0* BSScript_NativeFunction1_ctor_15(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141396ff0** a_vm);
};

ScriptNativeFunction1_141396ff0* ScriptNativeFunction1_141396ff0::BSScript_NativeFunction1_ctor_15(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141396ff0** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d953c8;
	ScriptStateScope_141396ff0 stateScope;
	m_returnType = RawParameterType(5, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 4);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_141396ff0

// @f4 0x1413970e0
// BSScript::NativeFunction1<Actor,bool,BGSPerk *>::NativeFunction1<Actor,bool,BGSPerk *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413970f0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_1413970f0
{
	int m_savedState;

	ScriptStateScope_1413970f0()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413970f0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413970f0() {}
	explicit ScriptTypeInfo_1413970f0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413970f0 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413970f0
{
	virtual ~ScriptObjectTypeInfo_1413970f0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413970f0
{
	ScriptObjectTypeInfo_1413970f0* m_object;

	ScriptObjectTypePtr_1413970f0() : m_object(0) {}
	~ScriptObjectTypePtr_1413970f0()
	{
		ScriptObjectTypeInfo_1413970f0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413970f0
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413970f0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413970f0
{
	void* m_name;
	ScriptTypeInfo_1413970f0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413970f0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413970f0 m_returnType;
	ScriptParameter_1413970f0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413970f0* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d96c08;

static ScriptTypeInfo_1413970f0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413970f0(a_rawType + 10) : ScriptTypeInfo_1413970f0(a_rawType);
}

static ScriptTypeInfo_1413970f0 ObjectParameterType(ScriptVirtualMachine_1413970f0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413970f0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_1413970f0(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VActor@@_NPEAVBGSPerk@@);
// returns raw type 5 (Bool), the parameter is an object of form type 0x5f.
struct ScriptNativeFunction1_1413970f0 : ScriptNativeFunctionBase_1413970f0
{
	void* m_callback;

	ScriptNativeFunction1_1413970f0* BSScript_NativeFunction1_ctor_16(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413970f0** a_vm);
};

ScriptNativeFunction1_1413970f0* ScriptNativeFunction1_1413970f0::BSScript_NativeFunction1_ctor_16(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413970f0** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d96c08;
	ScriptStateScope_1413970f0 stateScope;
	m_returnType = RawParameterType(5, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x5f);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413970f0

// @f4 0x1413971e0
// BSScript::NativeFunction1<Actor,bool,EffectSetting *>::NativeFunction1<Actor,bool,EffectSetting *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413971f0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_1413971f0
{
	int m_savedState;

	ScriptStateScope_1413971f0()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413971f0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413971f0() {}
	explicit ScriptTypeInfo_1413971f0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413971f0 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413971f0
{
	virtual ~ScriptObjectTypeInfo_1413971f0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413971f0
{
	ScriptObjectTypeInfo_1413971f0* m_object;

	ScriptObjectTypePtr_1413971f0() : m_object(0) {}
	~ScriptObjectTypePtr_1413971f0()
	{
		ScriptObjectTypeInfo_1413971f0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413971f0
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413971f0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413971f0
{
	void* m_name;
	ScriptTypeInfo_1413971f0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413971f0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413971f0 m_returnType;
	ScriptParameter_1413971f0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413971f0* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d96b28;

static ScriptTypeInfo_1413971f0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413971f0(a_rawType + 10) : ScriptTypeInfo_1413971f0(a_rawType);
}

static ScriptTypeInfo_1413971f0 ObjectParameterType(ScriptVirtualMachine_1413971f0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413971f0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_1413971f0(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VActor@@_NPEAVEffectSetting@@);
// returns raw type 5 (Bool), the parameter is an object of form type 0x15.
struct ScriptNativeFunction1_1413971f0 : ScriptNativeFunctionBase_1413971f0
{
	void* m_callback;

	ScriptNativeFunction1_1413971f0* BSScript_NativeFunction1_ctor_17(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413971f0** a_vm);
};

ScriptNativeFunction1_1413971f0* ScriptNativeFunction1_1413971f0::BSScript_NativeFunction1_ctor_17(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413971f0** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d96b28;
	ScriptStateScope_1413971f0 stateScope;
	m_returnType = RawParameterType(5, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x15);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413971f0

// @f4 0x1413972e0
// BSScript::NativeFunction1<Actor,bool,SpellItem *>::NativeFunction1<Actor,bool,SpellItem *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413972f0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_1413972f0
{
	int m_savedState;

	ScriptStateScope_1413972f0()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413972f0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413972f0() {}
	explicit ScriptTypeInfo_1413972f0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413972f0 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413972f0
{
	virtual ~ScriptObjectTypeInfo_1413972f0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413972f0
{
	ScriptObjectTypeInfo_1413972f0* m_object;

	ScriptObjectTypePtr_1413972f0() : m_object(0) {}
	~ScriptObjectTypePtr_1413972f0()
	{
		ScriptObjectTypeInfo_1413972f0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413972f0
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413972f0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413972f0
{
	void* m_name;
	ScriptTypeInfo_1413972f0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413972f0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413972f0 m_returnType;
	ScriptParameter_1413972f0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413972f0* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d95688;

static ScriptTypeInfo_1413972f0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413972f0(a_rawType + 10) : ScriptTypeInfo_1413972f0(a_rawType);
}

static ScriptTypeInfo_1413972f0 ObjectParameterType(ScriptVirtualMachine_1413972f0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413972f0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_1413972f0(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VActor@@_NPEAVSpellItem@@);
// returns raw type 5 (Bool), the parameter is an object of form type 0x19.
struct ScriptNativeFunction1_1413972f0 : ScriptNativeFunctionBase_1413972f0
{
	void* m_callback;

	ScriptNativeFunction1_1413972f0* BSScript_NativeFunction1_ctor_18(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413972f0** a_vm);
};

ScriptNativeFunction1_1413972f0* ScriptNativeFunction1_1413972f0::BSScript_NativeFunction1_ctor_18(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413972f0** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d95688;
	ScriptStateScope_1413972f0 stateScope;
	m_returnType = RawParameterType(5, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x19);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413972f0

// @f4 0x1413973e0
// BSScript::NativeFunction1<Actor,bool,TESFaction *>::NativeFunction1<Actor,bool,TESFaction *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413973f0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_1413973f0
{
	int m_savedState;

	ScriptStateScope_1413973f0()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413973f0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413973f0() {}
	explicit ScriptTypeInfo_1413973f0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413973f0 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413973f0
{
	virtual ~ScriptObjectTypeInfo_1413973f0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413973f0
{
	ScriptObjectTypeInfo_1413973f0* m_object;

	ScriptObjectTypePtr_1413973f0() : m_object(0) {}
	~ScriptObjectTypePtr_1413973f0()
	{
		ScriptObjectTypeInfo_1413973f0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413973f0
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413973f0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413973f0
{
	void* m_name;
	ScriptTypeInfo_1413973f0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413973f0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413973f0 m_returnType;
	ScriptParameter_1413973f0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413973f0* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d96f28;

static ScriptTypeInfo_1413973f0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413973f0(a_rawType + 10) : ScriptTypeInfo_1413973f0(a_rawType);
}

static ScriptTypeInfo_1413973f0 ObjectParameterType(ScriptVirtualMachine_1413973f0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413973f0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_1413973f0(1);
}

// A native function of one parameter on an actor returning bool (TESFaction*).
struct ScriptNativeFunction1_1413973f0 : ScriptNativeFunctionBase_1413973f0
{
	void* m_callback;

	ScriptNativeFunction1_1413973f0* BSScript_NativeFunction1_ctor_19(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413973f0** a_vm);
};

ScriptNativeFunction1_1413973f0* ScriptNativeFunction1_1413973f0::BSScript_NativeFunction1_ctor_19(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413973f0** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d96f28;
	ScriptStateScope_1413973f0 stateScope;
	m_returnType = RawParameterType(5, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0xe);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413973f0

// @f4 0x1413974e0
// BSScript::NativeFunction1<Actor,bool,TESForm *>::NativeFunction1<Actor,bool,TESForm *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413974f0 {
// src: PC_PDB_2019 0x1413974f0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0>
class NativeFunction1 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0);

    NativeFunction1(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 1)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
    }

    virtual ~NativeFunction1();

protected:
    StubType pStub;
};

template NativeFunction1<Actor, bool, TESForm*>::NativeFunction1(
    const char*,
    const char*,
    bool (*)(IVirtualMachine*, uint32_t, Actor*, TESForm*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1413974f0

// @f4 0x1413975e0
// BSScript::NativeFunction1<Actor,bool,TESIdleForm *>::NativeFunction1<Actor,bool,TESIdleForm *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413975f0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_1413975f0
{
	int m_savedState;

	ScriptStateScope_1413975f0()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413975f0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413975f0() {}
	explicit ScriptTypeInfo_1413975f0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413975f0 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413975f0
{
	virtual ~ScriptObjectTypeInfo_1413975f0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413975f0
{
	ScriptObjectTypeInfo_1413975f0* m_object;

	ScriptObjectTypePtr_1413975f0() : m_object(0) {}
	~ScriptObjectTypePtr_1413975f0()
	{
		ScriptObjectTypeInfo_1413975f0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413975f0
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413975f0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413975f0
{
	void* m_name;
	ScriptTypeInfo_1413975f0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413975f0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413975f0 m_returnType;
	ScriptParameter_1413975f0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413975f0* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d97598;

static ScriptTypeInfo_1413975f0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413975f0(a_rawType + 10) : ScriptTypeInfo_1413975f0(a_rawType);
}

static ScriptTypeInfo_1413975f0 ObjectParameterType(ScriptVirtualMachine_1413975f0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413975f0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_1413975f0(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VActor@@_NPEAVTESIdleForm@@);
// returns raw type 5 (Bool), the parameter is an object of form type 0x51.
struct ScriptNativeFunction1_1413975f0 : ScriptNativeFunctionBase_1413975f0
{
	void* m_callback;

	ScriptNativeFunction1_1413975f0* BSScript_NativeFunction1_ctor_20(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413975f0** a_vm);
};

ScriptNativeFunction1_1413975f0* ScriptNativeFunction1_1413975f0::BSScript_NativeFunction1_ctor_20(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413975f0** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d97598;
	ScriptStateScope_1413975f0 stateScope;
	m_returnType = RawParameterType(5, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x51);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413975f0

// @f4 0x1413976e0
// BSScript::NativeFunction1<Actor,bool,TESObjectREFR *>::NativeFunction1<Actor,bool,TESObjectREFR *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413976f0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_1413976f0
{
	int m_savedState;

	ScriptStateScope_1413976f0()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413976f0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413976f0() {}
	explicit ScriptTypeInfo_1413976f0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}
};

ScriptTypeInfo_1413976f0 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413976f0
{
	virtual ~ScriptObjectTypeInfo_1413976f0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413976f0
{
	ScriptObjectTypeInfo_1413976f0* m_object;

	ScriptObjectTypePtr_1413976f0() : m_object(0) {}
	~ScriptObjectTypePtr_1413976f0()
	{
		ScriptObjectTypeInfo_1413976f0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413976f0
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413976f0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413976f0
{
	void* m_name;
	ScriptTypeInfo_1413976f0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413976f0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413976f0 m_returnType;
	ScriptParameter_1413976f0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413976f0* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d96998;

static ScriptTypeInfo_1413976f0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413976f0(a_rawType + 10) : ScriptTypeInfo_1413976f0(a_rawType);
}

static ScriptTypeInfo_1413976f0 ObjectParameterType(ScriptVirtualMachine_1413976f0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413976f0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_1413976f0(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VActor@@HPEAVTESObjectREFR@@);
// returns raw type 5, the parameter is an object of form type 0x40.
// src: PC_PDB_2019 0x1413976f0
struct ScriptNativeFunction1_1413976f0 : ScriptNativeFunctionBase_1413976f0
{
	void* m_callback;

	ScriptNativeFunction1_1413976f0* BSScript_NativeFunction1_ctor_21(const char* asName, const char* asObjName, void* apStub, ScriptVirtualMachine_1413976f0** apVM);
};

ScriptNativeFunction1_1413976f0* ScriptNativeFunction1_1413976f0::BSScript_NativeFunction1_ctor_21(const char* asName, const char* asObjName, void* apStub, ScriptVirtualMachine_1413976f0** apVM)
{
	NF_util_NativeFunctionBase_ctor(asName, asObjName, false, 1);
	m_callback = apStub;
	m_vtable = &DAT_142d96998;
	ScriptStateScope_1413976f0 stateScope;
	m_returnType = RawParameterType(5, false);
	m_parameters[0].m_type = ObjectParameterType(*apVM, 0x40);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413976f0

// @f4 0x141397880
// BSScript::NativeFunction2<Actor,void,SpellItem &,TESObjectREFR *>::NativeFunction2<Actor,void,SpellItem &,TESObjectREFR *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141397890 {
extern __declspec(thread) int32_t etMemContextS;

struct AllocContextScope
{
    int32_t previous;

    explicit AllocContextScope(int32_t context)
        : previous(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AllocContextScope()
    {
        etMemContextS = previous;
    }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* ptr)
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
        {
            delete ptr;
        }
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy::Release(pPtr); }

    T* pPtr;
};

class Actor;
class SpellItem;
class TESObjectREFR;

namespace BSScript
{
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();
        volatile long refCount;
    };

    class TypeInfo
    {
    public:
        union
        {
            uint64_t data;
            uint32_t rawType;
        };

        explicit TypeInfo(uint32_t type) : data(0) { rawType = type; }
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& typeInfo, bool isArray);
    };

    class IVirtualMachine
    {
    public:
        virtual void Slot0() = 0;
        virtual void Slot1() = 0;
        virtual void Slot2() = 0;
        virtual void Slot3() = 0;
        virtual void Slot4() = 0;
        virtual void Slot5() = 0;
        virtual void Slot6() = 0;
        virtual void Slot7() = 0;
        virtual void Slot8() = 0;
        virtual bool GetObjectTypeForFormType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& outType) = 0;
    };

    namespace NF_util
    {
        struct ParamEntry
        {
            uint64_t name;
            TypeInfo type;
        };

        class NativeFunctionBase
        {
        protected:
            NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, unsigned int auiNumParams);

        public:
            virtual ~NativeFunctionBase();

            uint64_t refCountWord;
            uint64_t funcName;
            uint64_t objName;
            uint64_t stateName;
            TypeInfo retType;    // +0x28
            ParamEntry* params;  // +0x30
            uint64_t paramCount;
            uint64_t docString;
            uint64_t flagsWord;
        };
    }

    template <uint32_t FormTypeID>
    inline TypeInfo GetFormTypeInfo(IVirtualMachine& aVM)
    {
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> objType;
        return aVM.GetObjectTypeForFormType(FormTypeID, objType)
            ? TypeInfo(objType, false)
            : TypeInfo(1);
    }

    template <class Base, class Ret, class Arg1, class Arg2>
    class NativeFunction2 : public NF_util::NativeFunctionBase
    {
    public:
        typedef void (*StubFunc)(IVirtualMachine*, unsigned int, Base*, Arg1, Arg2);

        NativeFunction2(
            const char* asName,
            const char* asObjName,
            StubFunc apStub,
            const BSTSmartPointer<IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& apVM);

        StubFunc pStub; // +0x50
    };

    // src: PC_PDB_2019 0x141397890
    template <>
    NativeFunction2<Actor, void, SpellItem&, TESObjectREFR*>::NativeFunction2(
        const char* asName,
        const char* asObjName,
        void (*apStub)(IVirtualMachine*, unsigned int, Actor*, SpellItem&, TESObjectREFR*),
        const BSTSmartPointer<IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, false, 2)
        , pStub(apStub)
    {
        AllocContextScope contextScope(0x12);
        const TypeInfo& voidType = TypeInfo(0);
        retType = voidType;
        params[0].type = GetFormTypeInfo<0x19>(*apVM.pPtr);
        params[1].type = GetFormTypeInfo<0x40>(*apVM.pPtr);
    }
}
}   // namespace f4m_141397890

// @f4 0x141397c20
// BSScript::NativeFunction2<Actor,void,Actor *,int>::NativeFunction2<Actor,void,Actor *,int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141397c30 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_141397c30
{
	int m_savedState;

	ScriptStateScope_141397c30()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_141397c30
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_141397c30() {}
	explicit ScriptTypeInfo_141397c30(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_141397c30 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_141397c30
{
	virtual ~ScriptObjectTypeInfo_141397c30();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_141397c30
{
	ScriptObjectTypeInfo_141397c30* m_object;

	ScriptObjectTypePtr_141397c30() : m_object(0) {}
	~ScriptObjectTypePtr_141397c30()
	{
		ScriptObjectTypeInfo_141397c30* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_141397c30
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_141397c30& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_141397c30
{
	void* m_name;
	ScriptTypeInfo_141397c30 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_141397c30
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_141397c30 m_returnType;
	ScriptParameter_141397c30* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_141397c30* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d98448;

static ScriptTypeInfo_141397c30 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_141397c30(a_rawType + 10) : ScriptTypeInfo_141397c30(a_rawType);
}

static ScriptTypeInfo_141397c30 ObjectParameterType(ScriptVirtualMachine_141397c30* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_141397c30 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_141397c30(1);
}

// A native function of two parameters on an actor returning nothing (Actor*, int).
struct ScriptNativeFunction2_141397c30 : ScriptNativeFunctionBase_141397c30
{
	void* m_callback;

	ScriptNativeFunction2_141397c30* BSScript_NativeFunction2_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141397c30** a_vm);
};

ScriptNativeFunction2_141397c30* ScriptNativeFunction2_141397c30::BSScript_NativeFunction2_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141397c30** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 2);
	m_callback = a_callback;
	m_vtable = &DAT_142d98448;
	ScriptStateScope_141397c30 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x41);
	m_parameters[1].m_type = RawParameterType(3, false);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_141397c30

// @f4 0x141397d40
// BSScript::NativeFunction2<Actor,void,Actor *,bool>::NativeFunction2<Actor,void,Actor *,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141397d50 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_141397d50
{
	int m_savedState;

	ScriptStateScope_141397d50()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_141397d50
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_141397d50() {}
	explicit ScriptTypeInfo_141397d50(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_141397d50 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_141397d50
{
	virtual ~ScriptObjectTypeInfo_141397d50();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_141397d50
{
	ScriptObjectTypeInfo_141397d50* m_object;

	ScriptObjectTypePtr_141397d50() : m_object(0) {}
	~ScriptObjectTypePtr_141397d50()
	{
		ScriptObjectTypeInfo_141397d50* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_141397d50
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_141397d50& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_141397d50
{
	void* m_name;
	ScriptTypeInfo_141397d50 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_141397d50
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_141397d50 m_returnType;
	ScriptParameter_141397d50* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_141397d50* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d986d8;

static ScriptTypeInfo_141397d50 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_141397d50(a_rawType + 10) : ScriptTypeInfo_141397d50(a_rawType);
}

static ScriptTypeInfo_141397d50 ObjectParameterType(ScriptVirtualMachine_141397d50* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_141397d50 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_141397d50(1);
}

// A native function of two parameters on an actor returning nothing (Actor*, int).
struct ScriptNativeFunction2_141397d50 : ScriptNativeFunctionBase_141397d50
{
	void* m_callback;

	ScriptNativeFunction2_141397d50* BSScript_NativeFunction2_ctor_2(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141397d50** a_vm);
};

ScriptNativeFunction2_141397d50* ScriptNativeFunction2_141397d50::BSScript_NativeFunction2_ctor_2(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141397d50** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 2);
	m_callback = a_callback;
	m_vtable = &DAT_142d986d8;
	ScriptStateScope_141397d50 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x41);
	m_parameters[1].m_type = RawParameterType(5, false);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_141397d50

// @f4 0x141397e60
// BSScript::NativeFunction2<Actor,void,BGSOutfit *,bool>::NativeFunction2<Actor,void,BGSOutfit *,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141397e70 {
// src: PC_PDB_2019 0x1413f6280

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<Actor, void, BGSOutfit*, bool>::NativeFunction2(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, Actor*, BGSOutfit*, bool),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_141397e70

// @f4 0x141397f80
// BSScript::NativeFunction2<Actor,void,BGSPerk *,bool>::NativeFunction2<Actor,void,BGSPerk *,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141397f90 {
extern "C" long _InterlockedDecrement(volatile long* a_value);

// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
struct ThreadState_141397f90
{
	int m_scriptState;
};

// The thread-local script state word; a named member of the thread's state block.
extern __declspec(thread) ThreadState_141397f90 etMemContextS;

struct ScriptStateScope_141397f90
{
	int m_savedState;

	ScriptStateScope_141397f90()
	{
		m_savedState = etMemContextS.m_scriptState;
		etMemContextS.m_scriptState = 0x12;
	}
	void Restore() { etMemContextS.m_scriptState = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_141397f90
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_141397f90() {}
	explicit ScriptTypeInfo_141397f90(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}
};

ScriptTypeInfo_141397f90 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_141397f90
{
	virtual ~ScriptObjectTypeInfo_141397f90();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_141397f90
{
	ScriptObjectTypeInfo_141397f90* m_object;

	ScriptObjectTypePtr_141397f90() : m_object(0) {}
	~ScriptObjectTypePtr_141397f90()
	{
		ScriptObjectTypeInfo_141397f90* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_141397f90
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_141397f90& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_141397f90
{
	void* m_name;
	ScriptTypeInfo_141397f90 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_141397f90
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_141397f90 m_returnType;
	ScriptParameter_141397f90* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_141397f90* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d94ef8;

static ScriptTypeInfo_141397f90 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_141397f90(a_rawType + 10) : ScriptTypeInfo_141397f90(a_rawType);
}

static ScriptTypeInfo_141397f90 ObjectParameterType(ScriptVirtualMachine_141397f90* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_141397f90 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_141397f90(1);
}

// A native function of two parameters on an actor returning nothing (BGSPerk*, bool).
struct ScriptNativeFunction2_141397f90 : ScriptNativeFunctionBase_141397f90
{
	void* m_callback;

	ScriptNativeFunction2_141397f90* BSScript_NativeFunction2_ctor_3(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141397f90** a_vm);
};

ScriptNativeFunction2_141397f90* ScriptNativeFunction2_141397f90::BSScript_NativeFunction2_ctor_3(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141397f90** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 2);
	m_callback = a_callback;
	m_vtable = &DAT_142d94ef8;
	ScriptStateScope_141397f90 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x5f);
	m_parameters[1].m_type = RawParameterType(5, false);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_141397f90

// @f4 0x1413980a0
// BSScript::NativeFunction2<Actor,void,SpellItem *,unsigned int>::NativeFunction2<Actor,void,SpellItem *,unsigned int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413980b0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_1413980b0
{
	int m_savedState;

	ScriptStateScope_1413980b0()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413980b0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413980b0() {}
	explicit ScriptTypeInfo_1413980b0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413980b0 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413980b0
{
	virtual ~ScriptObjectTypeInfo_1413980b0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413980b0
{
	ScriptObjectTypeInfo_1413980b0* m_object;

	ScriptObjectTypePtr_1413980b0() : m_object(0) {}
	~ScriptObjectTypePtr_1413980b0()
	{
		ScriptObjectTypeInfo_1413980b0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413980b0
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413980b0& a_type);
};

// One parameter of a native script function: its name and its type.
struct ScriptParameter_1413980b0
{
	void* m_name;
	ScriptTypeInfo_1413980b0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413980b0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413980b0 m_returnType;
	ScriptParameter_1413980b0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413980b0* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d959d8;

static ScriptTypeInfo_1413980b0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413980b0(a_rawType + 10) : ScriptTypeInfo_1413980b0(a_rawType);
}

static ScriptTypeInfo_1413980b0 ObjectParameterType(ScriptVirtualMachine_1413980b0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413980b0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_1413980b0(1);
}

// A native function of two parameters on an actor returning nothing (SpellItem*, unsigned int).
struct ScriptNativeFunction2_1413980b0 : ScriptNativeFunctionBase_1413980b0
{
	void* m_callback;

	ScriptNativeFunction2_1413980b0* BSScript_NativeFunction2_ctor_4(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413980b0** a_vm);
};

ScriptNativeFunction2_1413980b0* ScriptNativeFunction2_1413980b0::BSScript_NativeFunction2_ctor_4(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413980b0** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 2);
	m_callback = a_callback;
	m_vtable = &DAT_142d959d8;
	ScriptStateScope_1413980b0 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x19);
	m_parameters[1].m_type = RawParameterType(3, false);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413980b0

// @f4 0x1413981c0
// BSScript::NativeFunction2<Actor,void,TESFaction *,int>::NativeFunction2<Actor,void,TESFaction *,int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413981d0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_1413981d0
{
	int m_savedState;

	ScriptStateScope_1413981d0()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413981d0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413981d0() {}
	explicit ScriptTypeInfo_1413981d0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413981d0 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413981d0
{
	virtual ~ScriptObjectTypeInfo_1413981d0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413981d0
{
	ScriptObjectTypeInfo_1413981d0* m_object;

	ScriptObjectTypePtr_1413981d0() : m_object(0) {}
	~ScriptObjectTypePtr_1413981d0()
	{
		ScriptObjectTypeInfo_1413981d0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413981d0
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413981d0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413981d0
{
	void* m_name;
	ScriptTypeInfo_1413981d0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413981d0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413981d0 m_returnType;
	ScriptParameter_1413981d0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413981d0* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d97258;

static ScriptTypeInfo_1413981d0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413981d0(a_rawType + 10) : ScriptTypeInfo_1413981d0(a_rawType);
}

static ScriptTypeInfo_1413981d0 ObjectParameterType(ScriptVirtualMachine_1413981d0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413981d0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_1413981d0(1);
}

// A native function of two parameters on an actor returning nothing (Actor*, int).
struct ScriptNativeFunction2_1413981d0 : ScriptNativeFunctionBase_1413981d0
{
	void* m_callback;

	ScriptNativeFunction2_1413981d0* BSScript_NativeFunction2_ctor_5(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413981d0** a_vm);
};

ScriptNativeFunction2_1413981d0* ScriptNativeFunction2_1413981d0::BSScript_NativeFunction2_ctor_5(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413981d0** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 2);
	m_callback = a_callback;
	m_vtable = &DAT_142d97258;
	ScriptStateScope_1413981d0 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0xe);
	m_parameters[1].m_type = RawParameterType(3, false);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413981d0

// @f4 0x1413982e0
// BSScript::NativeFunction2<Actor,void,TESForm *,int>::NativeFunction2<Actor,void,TESForm *,int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413982f0 {
// src: PC_PDB_2019 0x1413f2550

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<Actor, void, TESForm*, int>::NativeFunction2(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, Actor*, TESForm*, int),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1413982f0

// @f4 0x141398400
// BSScript::NativeFunction2<Actor,void,TESObjectREFR *,bool>::NativeFunction2<Actor,void,TESObjectREFR *,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141398410 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_141398410
{
	int m_savedState;

	ScriptStateScope_141398410()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_141398410
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_141398410() {}
	explicit ScriptTypeInfo_141398410(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_141398410 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_141398410
{
	virtual ~ScriptObjectTypeInfo_141398410();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_141398410
{
	ScriptObjectTypeInfo_141398410* m_object;

	ScriptObjectTypePtr_141398410() : m_object(0) {}
	~ScriptObjectTypePtr_141398410()
	{
		ScriptObjectTypeInfo_141398410* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_141398410
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_141398410& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_141398410
{
	void* m_name;
	ScriptTypeInfo_141398410 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_141398410
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_141398410 m_returnType;
	ScriptParameter_141398410* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_141398410* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d980d8;

static ScriptTypeInfo_141398410 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_141398410(a_rawType + 10) : ScriptTypeInfo_141398410(a_rawType);
}

static ScriptTypeInfo_141398410 ObjectParameterType(ScriptVirtualMachine_141398410* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_141398410 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_141398410(1);
}

// A native function of two parameters on an actor returning nothing (Actor*, int).
struct ScriptNativeFunction2_141398410 : ScriptNativeFunctionBase_141398410
{
	void* m_callback;

	ScriptNativeFunction2_141398410* BSScript_NativeFunction2_ctor_6(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141398410** a_vm);
};

ScriptNativeFunction2_141398410* ScriptNativeFunction2_141398410::BSScript_NativeFunction2_ctor_6(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141398410** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 2);
	m_callback = a_callback;
	m_vtable = &DAT_142d980d8;
	ScriptStateScope_141398410 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x40);
	m_parameters[1].m_type = RawParameterType(5, false);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_141398410

// @f4 0x1413985d0
// BSScript::NativeFunction2<Actor,bool,BGSAction *,TESObjectREFR *>::NativeFunction2<Actor,bool,BGSAction *,TESObjectREFR *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413985e0 {
// src: PC_PDB_2019 0x1413f6280

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSAction { public: enum { kTypeID = 0x06 }; };
class BGSAssociationType { public: enum { kTypeID = 0x7F }; };
class TESIdleForm { public: enum { kTypeID = 0x51 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<Actor, bool, BGSAction*, TESObjectREFR*>::NativeFunction2(
    const char*,
    const char*,
    bool (*)(IVirtualMachine*, uint32_t, Actor*, BGSAction*, TESObjectREFR*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1413985e0

// @f4 0x141398760
// BSScript::NativeFunction2<Actor,bool,BGSAssociationType *,Actor *>::NativeFunction2<Actor,bool,BGSAssociationType *,Actor *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141398770 {
// src: PC_PDB_2019 0x1413f6280

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSAssociationType { public: enum { kTypeID = 0x7F }; };
class TESIdleForm { public: enum { kTypeID = 0x51 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<Actor,bool,BGSAssociationType*,Actor*>::NativeFunction2(
    const char*,
    const char*,
    bool (*)(IVirtualMachine*, uint32_t, Actor*, BGSAssociationType*, Actor*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_141398770

// @f4 0x1413988f0
// BSScript::NativeFunction2<Actor,bool,SpellItem *,bool>::NativeFunction2<Actor,bool,SpellItem *,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141398900 {
// src: PC_PDB_2019 0x1413f6280

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSAssociationType { public: enum { kTypeID = 0x7F }; };
class TESIdleForm { public: enum { kTypeID = 0x51 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<Actor,bool,SpellItem*,bool>::NativeFunction2(
    const char*,
    const char*,
    bool (*)(IVirtualMachine*, uint32_t, Actor*, SpellItem*, bool),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_141398900

// @f4 0x141398a10
// BSScript::NativeFunction2<Actor,bool,TESIdleForm *,TESObjectREFR *>::NativeFunction2<Actor,bool,TESIdleForm *,TESObjectREFR *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141398a20 {
// src: PC_PDB_2019 0x1413f6280

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSAssociationType { public: enum { kTypeID = 0x7F }; };
class TESIdleForm { public: enum { kTypeID = 0x51 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<Actor,bool,TESIdleForm*,TESObjectREFR*>::NativeFunction2(
    const char*,
    const char*,
    bool (*)(IVirtualMachine*, uint32_t, Actor*, TESIdleForm*, TESObjectREFR*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_141398a20

// @f4 0x141398ba0
// BSScript::NativeFunction2<Actor,bool,TESObjectREFR *,float>::NativeFunction2<Actor,bool,TESObjectREFR *,float>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141398bb0 {
// src: PC_PDB_2019 0x1413f6280

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSAssociationType { public: enum { kTypeID = 0x7F }; };
class TESIdleForm { public: enum { kTypeID = 0x51 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<Actor,bool,TESObjectREFR*,float>::NativeFunction2(
    const char*,
    const char*,
    bool (*)(IVirtualMachine*, uint32_t, Actor*, TESObjectREFR*, float),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_141398bb0

// @f4 0x141398cc0
// BSScript::NativeFunction3<Actor,void,BGSHeadPart *,bool,bool>::NativeFunction3<Actor,void,BGSHeadPart *,bool,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141398cd0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_141398cd0
{
	int m_savedState;

	ScriptStateScope_141398cd0()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_141398cd0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_141398cd0() {}
	explicit ScriptTypeInfo_141398cd0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_141398cd0 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_141398cd0
{
	virtual ~ScriptObjectTypeInfo_141398cd0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_141398cd0
{
	ScriptObjectTypeInfo_141398cd0* m_object;

	ScriptObjectTypePtr_141398cd0() : m_object(0) {}
	~ScriptObjectTypePtr_141398cd0()
	{
		ScriptObjectTypeInfo_141398cd0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_141398cd0
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_141398cd0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_141398cd0
{
	void* m_name;
	ScriptTypeInfo_141398cd0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_141398cd0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_141398cd0 m_returnType;
	ScriptParameter_141398cd0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_141398cd0* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d95488;

static ScriptTypeInfo_141398cd0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_141398cd0(a_rawType + 10) : ScriptTypeInfo_141398cd0(a_rawType);
}

static ScriptTypeInfo_141398cd0 ObjectParameterType(ScriptVirtualMachine_141398cd0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_141398cd0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_141398cd0(1);
}

// A native function of three parameters on an actor returning nothing (BGSHeadPart*, bool, bool).
struct ScriptNativeFunction3_141398cd0 : ScriptNativeFunctionBase_141398cd0
{
	void* m_callback;

	ScriptNativeFunction3_141398cd0* BSScript_NativeFunction3_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141398cd0** a_vm);
};

ScriptNativeFunction3_141398cd0* ScriptNativeFunction3_141398cd0::BSScript_NativeFunction3_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141398cd0** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 3);
	m_callback = a_callback;
	m_vtable = &DAT_142d95488;
	ScriptStateScope_141398cd0 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0xf);
	m_parameters[1].m_type = RawParameterType(5, false);
	m_parameters[2].m_type = RawParameterType(5, false);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_141398cd0

// @f4 0x141398e10
// BSScript::NativeFunction3<Actor,void,TESForm *,bool,bool>::NativeFunction3<Actor,void,TESForm *,bool,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141398e20 {
// src: PC_PDB_2019 0x141398e20

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class Actor { public: enum { kTypeID = 0x41 }; };

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1, class Arg2>
class NativeFunction3 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1, Arg2);

    NativeFunction3(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 3)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        pTable->pEntries[1].second = GetRawType<Arg1>::Get(apVM);
        pTable->pEntries[2].second = GetRawType<Arg2>::Get(apVM);
    }

    virtual ~NativeFunction3();

protected:
    StubType pStub;
};

template NativeFunction3<Actor, void, TESForm*, bool, bool>::NativeFunction3(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, Actor*, TESForm*, bool, bool),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_141398e20

// @f4 0x14139b600
// BSScript::NativeFunction0<Actor,int>::StubHandler<int,0,BSScript::NativeFunction0<Actor,int>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_14139b610 {
// src: PC_PDB_2019 0x14139b610

class Actor;

namespace BSScript {

class ObjectTypeInfo;

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

private:
    void Cleanup();
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<Actor*> {
    static Actor* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class BaseT, class RetT>
class NativeFunction0 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType);

    template <class R, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class D>
    struct StubHandler<R, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self)), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };
};

template bool NativeFunction0<Actor, int>::StubHandler<int, false, NativeFunction0<Actor, int>::DummyStruct>::CallStub(Variable&, int (*)(IVirtualMachine*, unsigned int, Actor*), Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace f4m_14139b610

// @f4 0x14139b6c0
// BSScript::NativeFunction1<Actor,int,unsigned int>::StubHandler<int,unsigned int,0,BSScript::NativeFunction1<Actor,int,unsigned int>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_14139b6d0 {
// src: PC_PDB_2019 0x14139b6d0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class Actor;
class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_3(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_4(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_5(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_6(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_7(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_8(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_9(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_11(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue_3(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_4(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_5(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_6(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_7(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_5(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_3(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static Actor* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_4(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_ExtractFromVariable_9(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_6(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_ExtractFromVariable_3(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_7(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_ExtractFromVariable_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_ExtractFromVariable_4(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_ExtractFromVariable_5(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_ExtractFromVariable_6(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_ExtractFromVariable_7(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_ExtractFromVariable_8(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_ExtractFromVariable_10(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_ExtractFromVariable_11(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};


template <class BaseT, class RetT, class P1>
class NativeFunction1 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1);

    template <class R, class A1, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class D>
    struct StubHandler<R, A1, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class D>
    struct StubHandler<R, A1, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1), *apVM);
            return true;
        }
    };
};

template bool NativeFunction1<Actor, int, unsigned int>::StubHandler<int, unsigned int, false, NativeFunction1<Actor, int, unsigned int>::DummyStruct>::CallStub(Variable&, int (*)(IVirtualMachine*, unsigned int, Actor*, unsigned int), unsigned int, Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_14139b6d0

// @f4 0x14139b780
// BSScript::NativeFunction1<Actor,int,Actor *>::StubHandler<int,Actor *,0,BSScript::NativeFunction1<Actor,int,Actor *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_14139b790 {
// src: PC_PDB_2019 0x14139b790

class Actor;

namespace BSScript {

class ObjectTypeInfo;

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

private:
    void Cleanup();
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<Actor*> {
    static Actor* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class BaseT, class RetT, class P1>
class NativeFunction1 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1);

    template <class R, class A1, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class D>
    struct StubHandler<R, A1, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };
};

template bool NativeFunction1<Actor, int, Actor*>::StubHandler<int, Actor*, false, NativeFunction1<Actor, int, Actor*>::DummyStruct>::CallStub(Variable&, int (*)(IVirtualMachine*, unsigned int, Actor*, Actor*), Actor*, Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace f4m_14139b790

// @f4 0x14139b840
// BSScript::NativeFunction1<Actor,int,TESFaction *>::StubHandler<int,TESFaction *,0,BSScript::NativeFunction1<Actor,int,TESFaction *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_14139b850 {
// src: PC_PDB_2019 0x14139b850

class Actor;
class TESFaction;

namespace BSScript {

class ObjectTypeInfo;

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

private:
    void Cleanup();
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<Actor*> {
    static Actor* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class BaseT, class RetT, class P1>
class NativeFunction1 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1);

    template <class R, class A1, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class D>
    struct StubHandler<R, A1, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };
};

template bool NativeFunction1<Actor, int, TESFaction*>::StubHandler<int, TESFaction*, false, NativeFunction1<Actor, int, TESFaction*>::DummyStruct>::CallStub(Variable&, int (*)(IVirtualMachine*, unsigned int, Actor*, TESFaction*), TESFaction*, Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace f4m_14139b850

// @f4 0x14139b900
// BSScript::NativeFunction0<Actor,unsigned int>::StubHandler<unsigned int,0,BSScript::NativeFunction0<Actor,unsigned int>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_14139b910 {
// src: PC_PDB_2019 0x14139b910

class Actor;

namespace BSScript {

class ObjectTypeInfo;

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

private:
    void Cleanup();
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<Actor*> {
    static Actor* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class BaseT, class RetT>
class NativeFunction0 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType);

    template <class R, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class D>
    struct StubHandler<R, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self)), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };
};

template bool NativeFunction0<Actor, unsigned int>::StubHandler<unsigned int, false, NativeFunction0<Actor, unsigned int>::DummyStruct>::CallStub(Variable&, unsigned int (*)(IVirtualMachine*, unsigned int, Actor*), Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace f4m_14139b910

// @f4 0x14139b9c0
// BSScript::NativeFunction1<Actor,unsigned int,Actor *>::StubHandler<unsigned int,Actor *,0,BSScript::NativeFunction1<Actor,unsigned int,Actor *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_14139b9d0 {
// src: PC_PDB_2019 0x14139b9d0

class Actor;

namespace BSScript {

class ObjectTypeInfo;

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

private:
    void Cleanup();
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<Actor*> {
    static Actor* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class BaseT, class RetT, class P1>
class NativeFunction1 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1);

    template <class R, class A1, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class D>
    struct StubHandler<R, A1, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };
};

template bool NativeFunction1<Actor, unsigned int, Actor*>::StubHandler<unsigned int, Actor*, false, NativeFunction1<Actor, unsigned int, Actor*>::DummyStruct>::CallStub(Variable&, unsigned int (*)(IVirtualMachine*, unsigned int, Actor*, Actor*), Actor*, Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace f4m_14139b9d0

// @f4 0x14139ba80
// BSScript::NativeFunction1<Actor,unsigned int,TESObjectREFR *>::StubHandler<unsigned int,TESObjectREFR *,0,BSScript::NativeFunction1<Actor,unsigned int,TESObjectREFR *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_14139ba90 {
// src: PC_PDB_2019 0x14139ba90

class Actor;
class TESObjectREFR;

namespace BSScript {

class ObjectTypeInfo;

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

private:
    void Cleanup();
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<Actor*> {
    static Actor* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class BaseT, class RetT, class P1>
class NativeFunction1 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1);

    template <class R, class A1, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class D>
    struct StubHandler<R, A1, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };
};

template bool NativeFunction1<Actor, unsigned int, TESObjectREFR*>::StubHandler<unsigned int, TESObjectREFR*, false, NativeFunction1<Actor, unsigned int, TESObjectREFR*>::DummyStruct>::CallStub(Variable&, unsigned int (*)(IVirtualMachine*, unsigned int, Actor*, TESObjectREFR*), TESObjectREFR*, Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace f4m_14139ba90

// @f4 0x14139bb40
// BSScript::NativeFunction0<Actor,float>::StubHandler<float,0,BSScript::NativeFunction0<Actor,float>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_14139bb50 {
// src: PC_PDB_2019 0x14139bb50

class Actor;

namespace BSScript {

class ObjectTypeInfo;

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

private:
    void Cleanup();
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<Actor*> {
    static Actor* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class BaseT, class RetT>
class NativeFunction0 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType);

    template <class R, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class D>
    struct StubHandler<R, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self)), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };
};

template bool NativeFunction0<Actor, float>::StubHandler<float, false, NativeFunction0<Actor, float>::DummyStruct>::CallStub(Variable&, float (*)(IVirtualMachine*, unsigned int, Actor*), Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace f4m_14139bb50

// @f4 0x14139bc00
// BSScript::NativeFunction0<Actor,Actor *>::StubHandler<Actor *,0,BSScript::NativeFunction0<Actor,Actor *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_14139bc10 {
// The object the native function is bound to.
struct Self_14139bc10;
// The object the native function returns.
struct Return_14139bc10;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139bc10;
struct VirtualMachine_14139bc10;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo_14139bc10
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139bc10
{
	~Variable_14139bc10() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139bc10& operator=(Variable_14139bc10&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139bc10 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable_12(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* BSScript_Internal_CreateVarFromValue(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool NativeFunction0_StubHandler_CallStub(Variable_14139bc10& arSelf,
	Return_14139bc10* (*apStub)(IVirtualMachine_14139bc10*, unsigned int, Self_14139bc10*), VirtualMachine_14139bc10* apVM,
	unsigned int auiStackID, Variable_14139bc10& arRetValue)
{
	Self_14139bc10* pSelf = reinterpret_cast<Self_14139bc10*>(BSScript_TypeTraits_ExtractFromVariable_12(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139bc10 kResult;
		BSScript_Internal_CreateVarFromValue(&kResult, apStub(reinterpret_cast<IVirtualMachine_14139bc10*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14139bc10

// @f4 0x14139bca0
// BSScript::NativeFunction1<Actor,SpellItem *,unsigned int>::StubHandler<SpellItem *,unsigned int,0,BSScript::NativeFunction1<Actor,SpellItem *,unsigned int>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_14139bcb0 {
// The object the native function is bound to.
struct Self_14139bcb0;
// The object the native function returns.
struct Return_14139bcb0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139bcb0;
struct VirtualMachine_14139bcb0;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable and virtual machine interface types; only named here.
struct Variable;
struct IVirtualMachine;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo_14139bcb0
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139bcb0
{
	~Variable_14139bcb0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139bcb0& operator=(Variable_14139bcb0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139bcb0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable_12(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Builds the script variable for a native object, bound through the virtual machine.
Variable BSScript_Internal_CreateVarFromValue_8(const void* form, IVirtualMachine* vm);

// The same builder as this function sees it: the script variable is written to apResult.
typedef void* (*CreateVariable_14139bcb0)(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the
// result in arRetValue. Returns false when the object cannot be resolved.
bool NativeFunction1_StubHandler_CallStub(Variable_14139bcb0& arSelf,
	Return_14139bcb0* (*apStub)(IVirtualMachine_14139bcb0*, unsigned int, Self_14139bcb0*, unsigned int), unsigned int p1,
	VirtualMachine_14139bcb0* apVM, unsigned int auiStackID, Variable_14139bcb0& arRetValue)
{
	Self_14139bcb0* pSelf = reinterpret_cast<Self_14139bcb0*>(BSScript_TypeTraits_ExtractFromVariable_12(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139bcb0 kResult;
		reinterpret_cast<CreateVariable_14139bcb0>(&BSScript_Internal_CreateVarFromValue_8)(&kResult, apStub(reinterpret_cast<IVirtualMachine_14139bcb0*>(apVM), auiStackID, pSelf, p1), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14139bcb0

// @f4 0x14139bd40
// BSScript::NativeFunction0<Actor,TESFaction *>::StubHandler<TESFaction *,0,BSScript::NativeFunction0<Actor,TESFaction *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_14139bd50 {
// The object the native function is bound to.
struct Self_14139bd50;
// The object the native function returns.
struct Return_14139bd50;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139bd50;
struct VirtualMachine_14139bd50;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo_14139bd50
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139bd50
{
	~Variable_14139bd50() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139bd50& operator=(Variable_14139bd50&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139bd50 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable_12(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* BSScript_Internal_CreateVarFromValue_9(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool NativeFunction0_StubHandler_CallStub_2(Variable_14139bd50& arSelf,
	Return_14139bd50* (*apStub)(IVirtualMachine_14139bd50*, unsigned int, Self_14139bd50*), VirtualMachine_14139bd50* apVM,
	unsigned int auiStackID, Variable_14139bd50& arRetValue)
{
	Self_14139bd50* pSelf = reinterpret_cast<Self_14139bd50*>(BSScript_TypeTraits_ExtractFromVariable_12(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139bd50 kResult;
		BSScript_Internal_CreateVarFromValue_9(&kResult, apStub(reinterpret_cast<IVirtualMachine_14139bd50*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14139bd50

// @f4 0x14139bde0
// BSScript::NativeFunction0<Actor,TESNPC *>::StubHandler<TESNPC *,0,BSScript::NativeFunction0<Actor,TESNPC *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_14139bdf0 {
// The object the native function is bound to.
struct Self_14139bdf0;
// The object the native function returns.
struct Return_14139bdf0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139bdf0;
struct VirtualMachine_14139bdf0;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo_14139bdf0
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139bdf0
{
	~Variable_14139bdf0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139bdf0& operator=(Variable_14139bdf0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139bdf0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable_12(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* BSScript_Internal_CreateVarFromValue_10(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool NativeFunction0_StubHandler_CallStub_3(Variable_14139bdf0& arSelf,
	Return_14139bdf0* (*apStub)(IVirtualMachine_14139bdf0*, unsigned int, Self_14139bdf0*), VirtualMachine_14139bdf0* apVM,
	unsigned int auiStackID, Variable_14139bdf0& arRetValue)
{
	Self_14139bdf0* pSelf = reinterpret_cast<Self_14139bdf0*>(BSScript_TypeTraits_ExtractFromVariable_12(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139bdf0 kResult;
		BSScript_Internal_CreateVarFromValue_10(&kResult, apStub(reinterpret_cast<IVirtualMachine_14139bdf0*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14139bdf0

// @f4 0x14139be80
// BSScript::NativeFunction0<Actor,TESObjectARMO *>::StubHandler<TESObjectARMO *,0,BSScript::NativeFunction0<Actor,TESObjectARMO *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_14139be90 {
// The object the native function is bound to.
struct Self_14139be90;
// The object the native function returns.
struct Return_14139be90;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139be90;
struct VirtualMachine_14139be90;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo_14139be90
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139be90
{
	~Variable_14139be90() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139be90& operator=(Variable_14139be90&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139be90 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable_12(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* BSScript_Internal_CreateVarFromValue_11(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool NativeFunction0_StubHandler_CallStub_4(Variable_14139be90& arSelf,
	Return_14139be90* (*apStub)(IVirtualMachine_14139be90*, unsigned int, Self_14139be90*), VirtualMachine_14139be90* apVM,
	unsigned int auiStackID, Variable_14139be90& arRetValue)
{
	Self_14139be90* pSelf = reinterpret_cast<Self_14139be90*>(BSScript_TypeTraits_ExtractFromVariable_12(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139be90 kResult;
		BSScript_Internal_CreateVarFromValue_11(&kResult, apStub(reinterpret_cast<IVirtualMachine_14139be90*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14139be90

// @f4 0x14139bf20
// BSScript::NativeFunction0<Actor,TESObjectREFR *>::StubHandler<TESObjectREFR *,0,BSScript::NativeFunction0<Actor,TESObjectREFR *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_14139bf30 {
// The object the native function is bound to.
struct Self_14139bf30;
// The object the native function returns.
struct Return_14139bf30;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139bf30;
struct VirtualMachine_14139bf30;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo_14139bf30
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139bf30
{
	~Variable_14139bf30() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139bf30& operator=(Variable_14139bf30&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139bf30 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable_12(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* BSScript_Internal_CreateVarFromValue_12(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool NativeFunction0_StubHandler_CallStub_5(Variable_14139bf30& arSelf,
	Return_14139bf30* (*apStub)(IVirtualMachine_14139bf30*, unsigned int, Self_14139bf30*), VirtualMachine_14139bf30* apVM,
	unsigned int auiStackID, Variable_14139bf30& arRetValue)
{
	Self_14139bf30* pSelf = reinterpret_cast<Self_14139bf30*>(BSScript_TypeTraits_ExtractFromVariable_12(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139bf30 kResult;
		BSScript_Internal_CreateVarFromValue_12(&kResult, apStub(reinterpret_cast<IVirtualMachine_14139bf30*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14139bf30

// @f4 0x14139bfc0
// BSScript::NativeFunction1<Actor,TESObjectWEAP *,unsigned int>::StubHandler<TESObjectWEAP *,unsigned int,0,BSScript::NativeFunction1<Actor,TESObjectWEAP *,unsigned int>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_14139bfd0 {
// The object the native function is bound to.
struct Self_14139bfd0;
// The object the native function returns.
struct Return_14139bfd0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139bfd0;
struct VirtualMachine_14139bfd0;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable and virtual machine interface types; only named here.
struct Variable;
struct IVirtualMachine;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo_14139bfd0
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139bfd0
{
	~Variable_14139bfd0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139bfd0& operator=(Variable_14139bfd0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139bfd0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable_12(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Builds the script variable for a native object, bound through the virtual machine.
Variable BSScript_Internal_CreateVarFromValue_13(const void* form, IVirtualMachine* vm);

// The same builder as this function sees it: the script variable is written to apResult.
typedef void* (*CreateVariable_14139bfd0)(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the
// result in arRetValue. Returns false when the object cannot be resolved.
bool NativeFunction1_StubHandler_CallStub_2(Variable_14139bfd0& arSelf,
	Return_14139bfd0* (*apStub)(IVirtualMachine_14139bfd0*, unsigned int, Self_14139bfd0*, unsigned int), unsigned int p1,
	VirtualMachine_14139bfd0* apVM, unsigned int auiStackID, Variable_14139bfd0& arRetValue)
{
	Self_14139bfd0* pSelf = reinterpret_cast<Self_14139bfd0*>(BSScript_TypeTraits_ExtractFromVariable_12(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139bfd0 kResult;
		reinterpret_cast<CreateVariable_14139bfd0>(&BSScript_Internal_CreateVarFromValue_13)(&kResult, apStub(reinterpret_cast<IVirtualMachine_14139bfd0*>(apVM), auiStackID, pSelf, p1), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14139bfd0

// @f4 0x14139c060
// BSScript::NativeFunction0<Actor,TESPackage *>::StubHandler<TESPackage *,0,BSScript::NativeFunction0<Actor,TESPackage *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_14139c070 {
// The object the native function is bound to.
struct Self_14139c070;
// The object the native function returns.
struct Return_14139c070;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139c070;
struct VirtualMachine_14139c070;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo_14139c070
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139c070
{
	~Variable_14139c070() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139c070& operator=(Variable_14139c070&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139c070 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable_12(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* BSScript_Internal_CreateVarFromValue_14(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool NativeFunction0_StubHandler_CallStub_6(Variable_14139c070& arSelf,
	Return_14139c070* (*apStub)(IVirtualMachine_14139c070*, unsigned int, Self_14139c070*), VirtualMachine_14139c070* apVM,
	unsigned int auiStackID, Variable_14139c070& arRetValue)
{
	Self_14139c070* pSelf = reinterpret_cast<Self_14139c070*>(BSScript_TypeTraits_ExtractFromVariable_12(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139c070 kResult;
		BSScript_Internal_CreateVarFromValue_14(&kResult, apStub(reinterpret_cast<IVirtualMachine_14139c070*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14139c070

// @f4 0x14139c100
// BSScript::NativeFunction0<Actor,TESRace *>::StubHandler<TESRace *,0,BSScript::NativeFunction0<Actor,TESRace *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_14139c110 {
// The object the native function is bound to.
struct Self_14139c110;
// The object the native function returns.
struct Return_14139c110;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139c110;
struct VirtualMachine_14139c110;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo_14139c110
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139c110
{
	~Variable_14139c110() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139c110& operator=(Variable_14139c110&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139c110 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable_12(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* BSScript_Internal_CreateVarFromValue_15(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool NativeFunction0_StubHandler_CallStub_7(Variable_14139c110& arSelf,
	Return_14139c110* (*apStub)(IVirtualMachine_14139c110*, unsigned int, Self_14139c110*), VirtualMachine_14139c110* apVM,
	unsigned int auiStackID, Variable_14139c110& arRetValue)
{
	Self_14139c110* pSelf = reinterpret_cast<Self_14139c110*>(BSScript_TypeTraits_ExtractFromVariable_12(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139c110 kResult;
		BSScript_Internal_CreateVarFromValue_15(&kResult, apStub(reinterpret_cast<IVirtualMachine_14139c110*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14139c110

// @f4 0x14139c1a0
// BSScript::NativeFunction0<Actor,BSScript::ArrayWrapper<Actor *> >::StubHandler<BSScript::ArrayWrapper<Actor *>,0,BSScript::NativeFunction0<Actor,BSScript::ArrayWrapper<Actor *> >::DummyStruct>::CallSt   bsscriptnativefunctionimpl.inl:83
namespace f4m_14139c1b0 {
// src: PC_PDB_2019 0x141434450

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class Actor;
class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_3(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_4(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_5(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_6(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_7(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_8(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_9(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_11(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue_3(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_4(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_5(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_6(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_7(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_5(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_3(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static Actor* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_4(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_ExtractFromVariable_9(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_6(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_ExtractFromVariable_3(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_7(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_ExtractFromVariable_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_ExtractFromVariable_4(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_ExtractFromVariable_5(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_ExtractFromVariable_6(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_ExtractFromVariable_7(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_ExtractFromVariable_8(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_ExtractFromVariable_10(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_ExtractFromVariable_11(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};


template <class BaseT, class RetT>
class NativeFunction0 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType);

    template <class R, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class D>
    struct StubHandler<R, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self)), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class D>
    struct StubHandler<R, true, D> {
        static bool CallStub(Variable&, StubType apStub, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0), *apVM);
            return true;
        }
    };
};

template bool NativeFunction0<Actor, BSScript::ArrayWrapper<BGSLocationRefType * > >::StubHandler<BSScript::ArrayWrapper<BGSLocationRefType * >, false, NativeFunction0<Actor, BSScript::ArrayWrapper<BGSLocationRefType * > >::DummyStruct>::CallStub(Variable&, BSScript::ArrayWrapper<BGSLocationRefType * > (*)(IVirtualMachine*, unsigned int, Actor*), Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_14139c1b0

// @f4 0x14139e750
// BSScript::NativeFunction2<Actor,bool,SpellItem *,bool>::StubHandler<bool,SpellItem *,bool,0,BSScript::NativeFunction2<Actor,bool,SpellItem *,bool>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_14139e760 {
// src: PC_PDB_2019 0x1414398b0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class Actor;
class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_3(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_4(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_5(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_6(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_7(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_8(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_9(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_11(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue_3(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_4(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_5(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_6(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_7(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_5(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_3(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static Actor* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_4(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_ExtractFromVariable_9(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_6(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_ExtractFromVariable_3(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_7(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_ExtractFromVariable_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_ExtractFromVariable_4(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_ExtractFromVariable_5(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_ExtractFromVariable_6(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_ExtractFromVariable_7(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_ExtractFromVariable_8(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_ExtractFromVariable_10(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_ExtractFromVariable_11(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};


template <class BaseT, class RetT, class P1, class P2>
class NativeFunction2 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1, P2);

    template <class R, class A1, class A2, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1, p2), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1, p2), *apVM);
            return true;
        }
    };
};

template bool NativeFunction2<Actor, bool, Actor *, bool>::StubHandler<bool, Actor *, bool, false, NativeFunction2<Actor, bool, Actor *, bool>::DummyStruct>::CallStub(Variable&, bool (*)(IVirtualMachine*, unsigned int, Actor*, Actor *, bool), Actor *, bool, Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_14139e760

// @f4 0x14139ec40
// BSScript::NativeFunction2<Actor,bool,TESObjectREFR *,float>::StubHandler<bool,TESObjectREFR *,float,0,BSScript::NativeFunction2<Actor,bool,TESObjectREFR *,float>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_14139ec50 {
// src: PC_PDB_2019 0x1414398b0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class Actor;
class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_3(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_4(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_5(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_6(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_7(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_8(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_9(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_11(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue_3(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_4(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_5(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_6(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_7(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_5(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_3(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static Actor* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_4(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_ExtractFromVariable_9(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_6(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_ExtractFromVariable_3(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_7(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_ExtractFromVariable_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_ExtractFromVariable_4(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_ExtractFromVariable_5(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_ExtractFromVariable_6(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_ExtractFromVariable_7(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_ExtractFromVariable_8(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_ExtractFromVariable_10(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_ExtractFromVariable_11(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};


template <class BaseT, class RetT, class P1, class P2>
class NativeFunction2 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1, P2);

    template <class R, class A1, class A2, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1, p2), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1, p2), *apVM);
            return true;
        }
    };
};

template bool NativeFunction2<Actor, bool, TESObjectREFR *, float>::StubHandler<bool, TESObjectREFR *, float, false, NativeFunction2<Actor, bool, TESObjectREFR *, float>::DummyStruct>::CallStub(Variable&, bool (*)(IVirtualMachine*, unsigned int, Actor*, TESObjectREFR*, float), TESObjectREFR *, float, Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_14139ec50

// @f4 0x14139ed20
// BSScript::NativeFunction1<Actor,bool,bool>::StubHandler<bool,bool,0,BSScript::NativeFunction1<Actor,bool,bool>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_14139ed30 {
// src: PC_PDB_2019 0x14139ed30

class Actor;

namespace BSScript {

class ObjectTypeInfo;

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

private:
    void Cleanup();
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<Actor*> {
    static Actor* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class BaseT, class RetT, class P1>
class NativeFunction1 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1);

    template <class R, class A1, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class D>
    struct StubHandler<R, A1, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };
};

template bool NativeFunction1<Actor, bool, bool>::StubHandler<bool, bool, false, NativeFunction1<Actor, bool, bool>::DummyStruct>::CallStub(Variable&, bool (*)(IVirtualMachine*, unsigned int, Actor*, bool), bool, Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace f4m_14139ed30
