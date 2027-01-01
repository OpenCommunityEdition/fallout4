#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include <intrin.h>
#include <utility>
#include <new>
#include <cstdint>

// @f4 0x1413aa5e0
// GameScript::`anonymous namespace'::mem_Location_AddLinkedLocation   bgsbgslocationbindings.cpp:28
namespace f4m_1413aa5f0 {
struct ScriptVirtualMachine {
    void** vtable;
};

struct ErrorMessage {
    char* vtable;
    const char* text;
};

struct FixedString {
    const char* data;
    uint64_t field_8;
};

struct BGSLocation;
struct BGSKeyword;

extern char DAT_142d8dce0;

void BGSLocation_AddLocationLink(BGSLocation* location, BGSLocation* linkedLocation, BGSKeyword* keyword);
void BSScript_IVirtualMachine_PostErrorToLogger(ScriptVirtualMachine* machine, const char* message, uint32_t stackId, uint32_t severity);
void BSScript_ICachedErrorMessage_ctor(ErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(ErrorMessage* message);
void BSFixedString_ctor(FixedString* name);
void BSFixedString_dtor(FixedString* name);

void GameScript_mem_Location_AddLinkedLocation(ScriptVirtualMachine* machine, uint32_t stackId, BGSLocation* location, BGSLocation* linkedLocation, BGSKeyword* keyword)
{
    if (!linkedLocation || !location) {
    FixedString name;
    ErrorMessage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.text = "Cannot link to None Location";
    BSFixedString_ctor(&name);
    void** machineTable = machine->vtable;
    reinterpret_cast<void (*)(ScriptVirtualMachine*, ErrorMessage*, uint32_t, uint32_t)>(machineTable[60])(machine, &message, stackId, 2);
    BSFixedString_dtor(&name);
    BSScript_ICachedErrorMessage_dtor(&message);    } else if (!keyword) {
        BSScript_IVirtualMachine_PostErrorToLogger(machine, "Cannot link locations with None Keyword", stackId, 2);
    } else {
        BGSLocation_AddLocationLink(location, linkedLocation, keyword);
    }
}
}   // namespace f4m_1413aa5f0

// @f4 0x1413aa830
// GameScript::`anonymous namespace'::mem_Location_GetRefTypeAliveCount   bgsbgslocationbindings.cpp:68
namespace f4m_1413aa840 {
class BGSLocationRefType;

namespace SpecialRefMetaData {
enum FLAG {
    kDead = 0  // src: alive-count binding tests for an unset flag.
};
}

class BGSLocation {
public:
    // src: PC_PDB_2019 0x14037ff60
    unsigned int GetRefTypeFlagValueCount(BGSLocationRefType* refType, SpecialRefMetaData::FLAG flag,
                                          bool value, unsigned int* total, bool includeUnloaded);
};

extern const char DAT_142d99690[];

namespace BSScript {
struct ErrorMessageVTable;

// src: RTTI
struct ICachedErrorMessage {
    const ErrorMessageVTable* vtable;
};
}

extern const BSScript::ErrorMessageVTable DAT_142d8dce0;

void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage* message);
void BSFixedString_ctor(const char** cache);
void BSFixedString_dtor(const char** cache);

namespace BSScript {
namespace Internal {
// src: RTTI
template <class T>
struct CachedErrorMessageImpl : ICachedErrorMessage {
    T text;
    const char* cachedMessage;

    void Initialize(const ErrorMessageVTable& dispatch, T message)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        vtable = &dispatch;
        text = message;
        BSFixedString_ctor(&cachedMessage);
    }

    void Destroy()
    {
        BSFixedString_dtor(&cachedMessage);
        BSScript_ICachedErrorMessage_dtor(this);
    }
};
}

class ErrorLogger {
public:
    enum Severity {
        kError = 2  // src: severity used for an invalid script argument.
    };
};

// src: PC_PDB_2019 0x1413aa840
class IVirtualMachine {
public:
    // src: PC_PDB_2019 0x14273fc70
    void PostCachedErrorToLogger(const ICachedErrorMessage& message, unsigned int stackID,
                                 ErrorLogger::Severity severity) const
    {
        typedef void (*PostError)(const IVirtualMachine*, const ICachedErrorMessage&, unsigned int,
                                  ErrorLogger::Severity);
        const size_t postErrorForStack = 60;
        reinterpret_cast<PostError>(vtable[postErrorForStack])(this, message, stackID, severity);
    }

private:
    typedef void (*VirtualFunction)();
    const VirtualFunction* vtable;
};

}

namespace GameScript {
namespace {
// src: PC_PDB_2019 0x1413aa840
unsigned int mem_Location_GetRefTypeAliveCount(BSScript::IVirtualMachine* vm, unsigned int stackID,
                                               BGSLocation* location, BGSLocationRefType* refType)
{
    unsigned int count = 0;
    if (refType) {
        count = location->GetRefTypeFlagValueCount(refType, SpecialRefMetaData::kDead, false, nullptr, true);
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> message;
        message.Initialize(DAT_142d8dce0, DAT_142d99690);
        vm->PostCachedErrorToLogger(message, stackID, BSScript::ErrorLogger::kError);
        message.Destroy();
    }
    return count;
}
}
}
}   // namespace f4m_1413aa840

// @f4 0x1413aacb0
// GameScript::`anonymous namespace'::mem_Location_IsLinkedLocation   bgsbgslocationbindings.cpp:172
namespace f4m_1413aacc0 {
// GameScript::`anonymous namespace'::mem_Location_IsLinkedLocation  // src: PC_PDB_2019 0x1413aacc0
// Reports whether two locations are linked for a Papyrus script call.

// CachedErrorMessageImpl<const char *>  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;
    const char* Message;
    BSFixedString sCachedValue;
};

// BSScript::IVirtualMachine has its vftable at offset zero.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;
};

struct BGSLocation;
struct BGSKeyword;

extern "C" {
extern const unsigned char DAT_142d8dce0[];
extern const char DAT_142d996f8[];  // "Cannot evaluate links for None Location"
extern const char DAT_142d99720[];  // "Cannot evaluate links for None Keyword"
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* self);  // ICachedErrorMessage ctor  // src: PDB 1.10.155
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* self);  // ICachedErrorMessage dtor  // src: PDB 1.10.155
void BSFixedString_ctor(BSFixedString* self);       // BSFixedString ctor  // src: PDB 1.10.155
void BSFixedString_dtor(BSFixedString* self);       // BSFixedString dtor  // src: PDB 1.10.155
void BSScript_IVirtualMachine_PostErrorToLogger_2(IVirtualMachine* self, const char* text, unsigned int stackId, int severity);
bool BGSLocation_AreLocationsLinked(BGSLocation* self, BGSLocation* other, BGSKeyword* keyword);
}

namespace {

bool mem_Location_IsLinkedLocation(IVirtualMachine* apVM, unsigned int auiStackID, BGSLocation* apSelf,
                                   BGSLocation* arg1, BGSKeyword* arg2)  // src: PC_PDB_2019 0x1413aacc0
{
    bool result = false;
    if (arg1 == nullptr || apSelf == nullptr)
    {
        CachedErrorMessage msg;
        BSScript_ICachedErrorMessage_ctor(&msg);
        msg.vftable = DAT_142d8dce0;
        msg.Message = DAT_142d996f8;
        BSFixedString_ctor(&msg.sCachedValue);

        // PostCachedErrorToLogger is virtual, at slot 0x1e0 / 8 = 60.  // src: PDB 1.10.155
        ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, int))apVM->__vftable[60])(
            apVM, &msg, auiStackID, 2);

        BSFixedString_dtor(&msg.sCachedValue);
        BSScript_ICachedErrorMessage_dtor(&msg);
    }
    else if (arg2 == nullptr)
    {
        BSScript_IVirtualMachine_PostErrorToLogger_2(apVM, DAT_142d99720, auiStackID, 2);
    }
    else
    {
        result = BGSLocation_AreLocationsLinked(apSelf, arg1, arg2);
    }
    return result;
}

}  // namespace
}   // namespace f4m_1413aacc0

// @f4 0x1413aae50
// GameScript::`anonymous namespace'::mem_Location_SetKeywordData   bgsbgslocationbindings.cpp:208
namespace f4m_1413aae60 {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};


struct Location;
struct BGSKeyword;

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

extern char DAT_142d8dce0;

void BGSLocation_SetKeywordData(Location* object, BGSKeyword* keyword, float data);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);

// Papyrus native: sets the data of a keyword on the location, or reports a None keyword to the script VM.
void GameScript_mem_Location_SetKeywordData(VirtualMachine* virtualMachine, uint32_t stackId, Location* object, BGSKeyword* keyword, float data)
{
    if (keyword != 0) {
        BGSLocation_SetKeywordData(object, keyword, data);
    }
    else {
        CachedErrorMessageImpl errorMessage;
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vtable = &DAT_142d8dce0;
        errorMessage.message = "Cannot set keyword data with a None keyword";
        BSFixedString_ctor(&errorMessage.name);
        virtualMachine->LogError(&errorMessage, stackId, 2);
        BSFixedString_dtor(&errorMessage.name);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
    }
}
}   // namespace f4m_1413aae60
