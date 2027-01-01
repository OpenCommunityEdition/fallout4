#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>

// @f4 0x140729210
// PackageTarget::PackageTarget   packagetarget.cpp:139
namespace f4m_140729220 {
class TESForm;

// src: PC_PDB_2019 (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PACK_TARG_FILE)
struct PACK_TARG_FILE
{
    uint8_t eTargType;  // 00
    uint32_t iFormID;   // 04
    int32_t iValue;     // 08
    float fPadding;     // 0c
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    PackageTarget(PACK_TARG_FILE* apPTFile);

    void SetTargType(PACK_TARG_TYPE aeType)
    {
        if (eTargType == aeType)
            return;
        eTargType = (uint8_t)aeType;
        switch (aeType) {
        case 0:
            iRefHandle = 0;
            break;
        case 1:
            pObject = 0;
            break;
        case 2:
            eObjType = (PACKAGE_OBJECT_TYPE)0;
            break;
        case 4:
            uiAliasID = (uint32_t)-1;
            break;
        case 5:
            eInterruptTarg = (PACK_INTERRUPT_TARGET)-1;
            break;
        case 6:
            iRefHandle = 0;
            break;
        case 8:
            uiAliasID = 0;
            break;
        }
    }
    void SetTargValue(int32_t aiValue) { iValue = aiValue; }

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x140729220
PackageTarget::PackageTarget(PACK_TARG_FILE* apPTFile)
{
    SetTargType((PACK_TARG_TYPE)apPTFile->eTargType);
    SetTargValue(apPTFile->iValue);
    switch (eTargType) {
    case 0:
    case 1:
    case 3:
    case 7:
        pObject = (TESForm*)(uintptr_t)apPTFile->iFormID;
        break;
    case 2:
    case 4:
    case 5:
    case 8:
        uiAliasID = apPTFile->iFormID;
        break;
    case 6:
        pObject = 0;
        break;
    }
}
}   // namespace f4m_140729220

// @f4 0x1407292f0
// PackageTarget::PackageTarget   packagetarget.cpp:181
namespace f4m_140729300 {
class TESForm;

// src: PC_PDB_2019 (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PACK_TARG_FILE_ALT)
struct PACK_TARG_FILE_ALT
{
    uint8_t eTargType;  // 00
    uint32_t iFormID;   // 04
    int32_t iValue;     // 08
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    PackageTarget(PACK_TARG_FILE_ALT* apPTFile);

    void SetTargType(PACK_TARG_TYPE aeType)
    {
        if (eTargType == aeType)
            return;
        eTargType = (uint8_t)aeType;
        switch (aeType) {
        case 0:
            iRefHandle = 0;
            break;
        case 1:
            pObject = 0;
            break;
        case 2:
            eObjType = (PACKAGE_OBJECT_TYPE)0;
            break;
        case 4:
            uiAliasID = (uint32_t)-1;
            break;
        case 5:
            eInterruptTarg = (PACK_INTERRUPT_TARGET)-1;
            break;
        case 6:
            iRefHandle = 0;
            break;
        case 8:
            uiAliasID = 0;
            break;
        }
    }
    void SetTargValue(int32_t aiValue) { iValue = aiValue; }

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x140729300
PackageTarget::PackageTarget(PACK_TARG_FILE_ALT* apPTFile)
{
    SetTargType((PACK_TARG_TYPE)apPTFile->eTargType);
    SetTargValue(apPTFile->iValue);
    switch (eTargType) {
    case 0:
    case 1:
    case 3:
    case 7:
        pObject = (TESForm*)(uintptr_t)apPTFile->iFormID;
        break;
    case 2:
    case 4:
    case 5:
    case 8:
        uiAliasID = apPTFile->iFormID;
        break;
    case 6:
        pObject = 0;
        break;
    }
}
}   // namespace f4m_140729300

// @f4 0x1407293e0
// PackageTarget::GetRef   packagetarget.cpp:228
namespace f4m_1407293f0 {
// A reference handle.
struct T93F0Handle {
    uint32_t value;   // 00
};

// A form as this code reads it: flags at +0x28.
struct T93F0Form {
    char unk00[0x28];   // 00
    uint32_t flags;     // 28
};

// What a target is resolved against: the subject reference and the package data.
struct T93F0Context {
    void* subject;      // 00
    void* package;      // 08
};

extern uint32_t BSUntypedPointerHandle_hNull;  // the invalid handle

T93F0Form* TESObjectREFR_GetLinkedRef(void* subject, void* form);                              // the subject's matching form
T93F0Handle* BSPointerHandleManagerInterface_CreateHandle(T93F0Handle* handle, T93F0Form* form);                  // the handle of a form
T93F0Handle* TESQuest_GetAliasedRef(void* package, T93F0Handle* handle, uint32_t index);    // a package target's handle
T93F0Handle* TESQuest_GetAliasCollectionRef(void* package, T93F0Handle* handle, uint32_t index, uint32_t unk);  // a package target's handle
T93F0Handle* TESObjectREFR_GetHandle(void* reference, T93F0Handle* handle);                 // a reference's handle

// src: reasoned name (a procedure target; the real name is not known yet).
// A target: its kind (0-8) and what it names.
class T93F0Target {
public:
    uint8_t kind;        // 00
    char unk01[0x07];    // 01
    void* data;          // 08
    uint32_t extra;      // 10

    T93F0Handle PackageTarget_GetRef(T93F0Context* context);
};

inline void* T93F0FormOf(const T93F0Target* target)
{
    return target->kind == 3 ? target->data : NULL;
}

// The reference handle the target names in the context: a stored handle (kind 0), the subject's matching form
// (kind 3, invalid when that form has none of the low ten flag bits set), a package target (kinds 4 and 8) or the
// subject (kinds 5 and 6); any other kind gives the invalid handle.
T93F0Handle T93F0Target::PackageTarget_GetRef(T93F0Context* context)
{
    T93F0Handle made;
    T93F0Handle found4;
    T93F0Handle found8;
    T93F0Handle subject5;
    T93F0Handle subject6;
    T93F0Handle handle;
    handle.value = BSUntypedPointerHandle_hNull;
    switch (kind) {
    case 0:
        handle.value = *reinterpret_cast<uint32_t*>(&data);
        return handle;
    case 3: {
        T93F0Form* form = TESObjectREFR_GetLinkedRef(context->subject, T93F0FormOf(this));
        if (form && !(form->flags & 0x3FF)) {
            handle.value = BSUntypedPointerHandle_hNull;
            return handle;
        }
        BSPointerHandleManagerInterface_CreateHandle(&made, form);
        handle = made;
        return handle;
    }
    case 4:
        if (context->package) {
            handle = *TESQuest_GetAliasedRef(context->package, &found4, *reinterpret_cast<uint32_t*>(&data));
            return handle;
        }
        break;
    case 8:
        if (context->package) {
            handle = *TESQuest_GetAliasCollectionRef(context->package, &found8, *reinterpret_cast<uint32_t*>(&data), extra);
            return handle;
        }
        break;
    case 5:
        handle = *TESObjectREFR_GetHandle(context->subject, &subject5);
        break;
    case 6:
        handle = *TESObjectREFR_GetHandle(context->subject, &subject6);
        break;
    }
    return handle;
}
}   // namespace f4m_1407293f0

// @f4 0x140729610
// PackageTarget::SetTargType   packagetarget.cpp:432
namespace f4m_140729620 {
class TESForm;

// src: PC_PDB_2019 (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargValue(int32_t aiValue) { iValue = aiValue; }

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x140729620
void PackageTarget::SetTargType(PACK_TARG_TYPE aeType)
{
    if (eTargType == aeType)
        return;
    eTargType = (uint8_t)aeType;
    switch (eTargType) {
    case 0:
        iRefHandle = 0;
        break;
    case 1:
        pObject = 0;
        break;
    case 2:
        eObjType = (PACKAGE_OBJECT_TYPE)0;
        break;
    case 4:
        uiAliasID = (uint32_t)-1;
        break;
    case 5:
        eInterruptTarg = (PACK_INTERRUPT_TARGET)-1;
        break;
    case 6:
        iRefHandle = 0;
        break;
    case 8:
        uiAliasID = 0;
        break;
    }
}
}   // namespace f4m_140729620

// @f4 0x140729690
// PackageTarget::SetTargReference   packagetarget.cpp:474
namespace f4m_1407296a0 {
extern "C" uint32_t BSUntypedPointerHandle_hNull;
extern "C" void BSPointerHandleManagerInterface_CreateHandle(uint32_t* out);

struct Param_1407296a0 {
    uint8_t unk00[0x28];
    uint32_t flags;
};

extern "C" void PackageTarget_SetTargReference(uint8_t* self, Param_1407296a0* param)
{
    uint32_t value;
    if (param != nullptr && (param->flags & 0x3FF) == 0) {
        value = BSUntypedPointerHandle_hNull;
    } else {
        BSPointerHandleManagerInterface_CreateHandle(&value);
    }
    if (*self == 0) {
        *(uint32_t*)(self + 8) = value;
    }
}
}   // namespace f4m_1407296a0

// @f4 0x1407296e0
// PackageTarget::SetTargReference   packagetarget.cpp:479
namespace f4m_1407296f0 {
// Reasoned: a typed value; stores the 32-bit payload only for type 0.
struct FUN_1407296f0_Value
{
    void PackageTarget_SetTargReference_2(const uint32_t& v);

    uint8_t  type;  // 0x00
    uint8_t  unk01[7];
    uint32_t value; // 0x08
};

void FUN_1407296f0_Value::PackageTarget_SetTargReference_2(const uint32_t& v)
{
    if (type == 0)
        value = v;
}
}   // namespace f4m_1407296f0

// @f4 0x1407297c0
// PackageTarget::Copy   packagetarget.cpp:579
namespace f4m_1407297d0 {
class TESForm;
class TESObjectREFR;

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t BSUntypedPointerHandle_hNull;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = BSUntypedPointerHandle_hNull; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    bool operator==(const BSPointerHandle& other) const { return m_handle.m_handle == other.m_handle.m_handle; }
    bool operator!=(const BSPointerHandle& other) const { return m_handle.m_handle != other.m_handle.m_handle; }

    Handle m_handle;
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void Copy(PackageTarget* apCopy);

    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(BSPointerHandle<TESObjectREFR> ahRef)
    {
        if (eTargType == 0)
            iRefHandle = ahRef.m_handle.m_handle;
    }
    void SetTargObject(TESForm* apObject)
    {
        if (eTargType == 1)
            pObject = apObject;
    }
    void SetTargObjectType(PACKAGE_OBJECT_TYPE aeType)
    {
        if (eTargType == 2)
            eObjType = aeType;
    }
    void SetTargValue(int32_t aiValue) { iValue = aiValue; }
    int32_t GetTargValue() const { return iValue; }

    // src: reasoned name (alias target accessors, types 4 and 8)
    uint32_t GetTargAlias() const { return eTargType == 4 ? uiAliasID : (uint32_t)-1; }
    void SetTargAlias(uint32_t auiAliasID)
    {
        if (eTargType == 4)
            uiAliasID = auiAliasID;
    }
    // src: reasoned name (alias collection target with a count, type 8)
    uint32_t GetTargAliasCollection() const { return eTargType == 8 ? uiAliasID : (uint32_t)-1; }
    void SetTargAliasCollection(uint32_t auiAliasID, int32_t aiCount)
    {
        if (eTargType == 8) {
            uiAliasID = auiAliasID;
            iValue = aiCount;
        }
    }
    // src: reasoned name (interrupt target accessors, type 5)
    PACK_INTERRUPT_TARGET GetTargInterrupt() const { return eTargType == 5 ? eInterruptTarg : (PACK_INTERRUPT_TARGET)-1; }
    void SetTargInterrupt(PACK_INTERRUPT_TARGET aeTarget)
    {
        if (eTargType == 5)
            eInterruptTarg = aeTarget;
    }
    // src: reasoned name (reference-or-object target accessors, type 3)
    TESForm* GetTargRefOrObj() const { return eTargType == 3 ? pRefOrObj : 0; }
    void SetTargRefOrObj(TESForm* apForm)
    {
        if (eTargType == 3)
            pRefOrObj = apForm;
    }
    // src: reasoned name (keyword-style object target accessors, type 7)
    TESForm* GetTargKeywordObject() const { return eTargType == 7 ? pObject : 0; }
    void SetTargKeywordObject(TESForm* apForm)
    {
        if (eTargType == 7)
            pObject = apForm;
    }
    // src: reasoned name (object target accessor, type 1)
    TESForm* GetTargObject() const { return eTargType == 1 ? pObject : 0; }
    PACKAGE_OBJECT_TYPE GetTargObjectType() const { return eTargType == 2 ? eObjType : (PACKAGE_OBJECT_TYPE)0; }

private:
    BSPointerHandle<TESObjectREFR> GetTargReference() const
    {
        if (eTargType == 0) {
            BSPointerHandle<TESObjectREFR> handle;
            handle.m_handle.m_handle = iRefHandle;
            return handle;
        }
        return BSPointerHandle<TESObjectREFR>();
    }

public:
    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x1407297d0
void PackageTarget::Copy(PackageTarget* apCopy)
{
    if (!apCopy)
        return;
    SetTargType((PACK_TARG_TYPE)apCopy->eTargType);
    SetTargReference(apCopy->GetTargReference());
    SetTargObject(apCopy->GetTargObject());
    SetTargObjectType(apCopy->GetTargObjectType());
    SetTargAlias(apCopy->GetTargAlias());
    SetTargAliasCollection(apCopy->GetTargAliasCollection(), apCopy->GetTargValue());
    SetTargValue(apCopy->GetTargValue());
    SetTargInterrupt(apCopy->GetTargInterrupt());
    SetTargRefOrObj(apCopy->GetTargRefOrObj());
    SetTargKeywordObject(apCopy->GetTargKeywordObject());
}
}   // namespace f4m_1407297d0

// @f4 0x1407298b0
// PackageTarget::Compare   packagetarget.cpp:602
namespace f4m_1407298c0 {
class TESForm;
class TESObjectREFR;

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t BSUntypedPointerHandle_hNull;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = BSUntypedPointerHandle_hNull; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    bool operator==(const BSPointerHandle& other) const { return m_handle.m_handle == other.m_handle.m_handle; }
    bool operator!=(const BSPointerHandle& other) const { return m_handle.m_handle != other.m_handle.m_handle; }

    Handle m_handle;
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    bool Compare(PackageTarget* apCompare);

    PACKAGE_OBJECT_TYPE GetTargObjectType() const { return eTargType == 2 ? eObjType : (PACKAGE_OBJECT_TYPE)0; }

private:
    BSPointerHandle<TESObjectREFR> GetTargReference() const
    {
        if (eTargType == 0) {
            BSPointerHandle<TESObjectREFR> handle;
            handle.m_handle.m_handle = iRefHandle;
            return handle;
        }
        return BSPointerHandle<TESObjectREFR>();
    }

public:

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x1407298c0
bool PackageTarget::Compare(PackageTarget* apCompare)
{
    if (!apCompare)
        return true;
    if (eTargType != apCompare->eTargType)
        return true;
    if (GetTargReference() != apCompare->GetTargReference())
        return true;
    if ((eTargType == 1 ? pObject : 0) != (apCompare->eTargType == 1 ? apCompare->pObject : 0))
        return true;
    if (GetTargObjectType() != apCompare->GetTargObjectType())
        return true;
    if ((eTargType == 4 ? uiAliasID : (uint32_t)-1) != (apCompare->eTargType == 4 ? apCompare->uiAliasID : (uint32_t)-1))
        return true;
    if ((eTargType == 8 ? uiAliasID : (uint32_t)-1) != (apCompare->eTargType == 8 ? apCompare->uiAliasID : (uint32_t)-1))
        return true;
    if (iValue != apCompare->iValue)
        return true;
    if ((eTargType == 3 ? pRefOrObj : 0) != (apCompare->eTargType == 3 ? apCompare->pRefOrObj : 0))
        return true;
    if ((eTargType == 7 ? pObject : 0) != (apCompare->eTargType == 7 ? apCompare->pObject : 0))
        return true;
    return false;
}
}   // namespace f4m_1407298c0

// @f4 0x1407299f0
// PackageTarget::InitItem   packagetarget.cpp:696
namespace f4m_140729a00 {
class TESFile;
class TESObjectREFR;

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t BSUntypedPointerHandle_hNull;

// src: symbol map (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    // src: reasoned name (slot 57, called on the owner when a target form is missing)
    virtual void MarkMissingForm();

    static TESForm* GetFormByNumericID(uint32_t formID);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
    TESFile* GetFile(int32_t index);

    uint8_t pad08[0x1a - 0x08];
    uint8_t formType;       // 1a
    uint8_t pad1b[0x20 - 0x1b];
};



// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();

    bool IsHandleValid() const { return (m_uiRefCount & 0x3ff) != 0; }

    uint32_t m_uiRefCount;      // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = BSUntypedPointerHandle_hNull; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}
    explicit BSPointerHandle(T* apPointer);

    Handle m_handle;
};

class HandleManager;

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apPointer);
};

template <class T, class Handle>
inline BSPointerHandle<T, Handle>::BSPointerHandle(T* apPointer)
{
    if (!apPointer || apPointer->IsHandleValid()) {
        BSPointerHandle<T, Handle> handle = BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(apPointer);
        m_handle = handle.m_handle;
    } else {
        m_handle.m_handle = BSUntypedPointerHandle_hNull;
    }
}

// src: symbol map (TESPackage)
class TESPackage : public TESForm
{
public:
    // src: callee placeholder (TESPackage member at 0x140718fa0)
    void TESPackage_QInterruptOverrideType();
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void InitItem(TESForm* apOwner);

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x140729a00
void PackageTarget::InitItem(TESForm* apOwner)
{
    switch (eTargType) {
    case 0:
        {
            uint32_t uitempint = iRefHandle;
            TESForm::AddCompileIndex(uitempint, apOwner->GetFile(-1));
            TESObjectREFR* ref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(uitempint));
            if (!ref) {
                if (apOwner)
                    apOwner->MarkMissingForm();
            } else {
                // the game creates the reference's handle once here as well; the result is not used
                BSPointerHandle<TESObjectREFR> check(ref);
            }
            BSPointerHandle<TESObjectREFR> handle(ref);
            iRefHandle = handle.m_handle.m_handle;
        }
        break;
    case 1:
        {
            uint32_t uitempint = iRefHandle;
            TESForm::AddCompileIndex(uitempint, apOwner->GetFile(-1));
            pObject = TESForm::GetFormByNumericID(uitempint);
            if (!pObject && apOwner)
                apOwner->MarkMissingForm();
        }
        break;
    case 3:
    case 7:
        if (iRefHandle) {
            uint32_t uitempint = iRefHandle;
            if (apOwner) {
                TESForm::AddCompileIndex(uitempint, apOwner->GetFile(-1));
                pObject = TESForm::GetFormByNumericID(uitempint);
            }
        }
        break;
    case 5:
        if (apOwner->formType == 0x52)
            static_cast<TESPackage*>(apOwner)->TESPackage_QInterruptOverrideType();
        break;
    }
}
}   // namespace f4m_140729a00

// @f4 0x140729fd0
// PackageTarget::SaveGame   packagetarget.cpp:2075
namespace f4m_140729fe0 {
class TESForm;
class TESObjectREFR;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    Handle m_handle;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    template <class T, class Handle>
    void SaveFormID(BSPointerHandle<T, Handle> handle, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x140729fe0
void PackageTarget::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(eTargType);
    apSaveGameBuffer->Write(iValue);
    switch (eTargType) {
    case 0:
        {
            BSPointerHandle<TESObjectREFR> handle;
            handle.m_handle.m_handle = iRefHandle;
            apSaveGameBuffer->SaveFormID(handle, 0);
        }
        break;
    case 1:
    case 3:
    case 7:
        apSaveGameBuffer->SaveFormID(pObject, 0);
        break;
    case 4:
    case 8:
        apSaveGameBuffer->Write(uiAliasID);
        break;
    case 2:
    case 5:
        apSaveGameBuffer->SaveDataEndian(&eObjType, 4, 4, 0);
        break;
    }
}
}   // namespace f4m_140729fe0

// @f4 0x14072a100
// PackageTarget::LoadGame   packagetarget.cpp:2106
namespace f4m_14072a110 {
class TESObjectREFR;

// src: symbol map (TESForm)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t formID);
};

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = 0; }
    Handle m_handle;
};

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    bool LoadFormID(uint32_t& formID);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
public:
    uint8_t pad28[0x50 - 0x28];
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x14072a110
void PackageTarget::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    apLoadGameBuffer->LoadDataEndian(&eTargType, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&iValue, 4, 4);
    switch (eTargType) {
    case 0:
        {
            BSPointerHandle<TESObjectREFR> href;
            apLoadGameBuffer->LoadFormID(href);
            iRefHandle = href.m_handle.m_handle;
        }
        break;
    case 1:
    case 3:
    case 7:
        {
            uint32_t formID = 0;
            apLoadGameBuffer->LoadFormID(formID);
            pObject = TESForm::GetFormByNumericID(formID);
        }
        break;
    case 2:
    case 4:
    case 5:
    case 8:
        apLoadGameBuffer->LoadDataEndian(&uiAliasID, 4, 4);
        break;
    }
}
}   // namespace f4m_14072a110

// @f4 0x14072a200
// PackageTarget::GetTargReference   packagetarget.cpp:340
namespace f4m_14072a210 {
// Value supplied when a flagged entry does not carry its own value.
extern int32_t BSUntypedPointerHandle_hNull;

struct FlagValue {
    bool useDefault;
    uint8_t reserved[7];
    int32_t value;
};

// Copies the entry's value (or the shared default) into out and returns out.
int32_t* PackageTarget_GetTargReference(FlagValue* entry, int32_t* out) {
    if (!entry->useDefault) {
        *out = entry->value;
    } else {
        *out = BSUntypedPointerHandle_hNull;
    }
    return out;
}
}   // namespace f4m_14072a210

// @f4 0x142a63470
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a63480 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a63480

// @f4 0x142a634c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a634d0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a634d0

// @f4 0x142a634d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a634e0 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a634e0

// @f4 0x142bbcf00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbcf10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbcf10

// @f4 0x142bbcf10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbcf20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bbcf20
