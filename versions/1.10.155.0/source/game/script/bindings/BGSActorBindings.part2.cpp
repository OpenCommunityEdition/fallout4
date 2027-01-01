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
