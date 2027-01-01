#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x1426e2130
// BSScript::IFindBoundObjectFunctor::~IFindBoundObjectFunctor   bsscriptobjectbindpolicy.cpp:467
namespace f4m_1426e2140 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430797d0[];
}

void BSScript_IFindBoundObjectFunctor_dtor(void* self)
{
    *(void**)self = DAT_1430797d0;
}
}   // namespace f4m_1426e2140

// @f4 0x1426e2150
// BSScript::IVMObjectBindInterface::~IVMObjectBindInterface   bsscriptobjectbindpolicy.cpp:468
namespace f4m_1426e2160 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430797e8[];
}

void BSScript_IVMObjectBindInterface_dtor(void* self)
{
    *(void**)self = DAT_1430797e8;
}
}   // namespace f4m_1426e2160

// @f4 0x1426e2170
// BSScript::ObjectBindPolicy::~ObjectBindPolicy   bsscriptobjectbindpolicy.cpp:470
namespace f4m_1426e2180 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Obj_26e2180 {
    void* vtbl;
    uint8_t unk08[0x10];
    BSSpinLock lock;
    uint8_t unk20[8];
    uint8_t sub[8];
};

extern uint8_t DAT_142d923c8;
extern uint8_t BSTScatterTableKernel_NoOpFunctor;
extern "C" void __fastcall BSTScatterTableBase_KillTable(void* sub, uint64_t* tmp, uint8_t flag);
extern "C" void __fastcall BSTScatterTableBase_KillTable_2(void* sub, void* fn, uint8_t flag);

void __fastcall target_1426e2180(Obj_26e2180* self) {
    self->vtbl = &DAT_142d923c8;
    {
        LockGuard guard(&self->lock);
        uint64_t tmp;
        BSTScatterTableBase_KillTable(self->sub, &tmp, 1);
    }
    BSTScatterTableBase_KillTable_2(self->sub, &BSTScatterTableKernel_NoOpFunctor, 1);
}
}   // namespace f4m_1426e2180

// @f4 0x1426e29c0
// BSScript::ObjectBindPolicy::HasBoundInfo   bsscriptobjectbindpolicy.cpp:579
namespace f4m_1426e29d0 {
// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arResult, unsigned __int64 auiData, unsigned int auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount
{
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::BoundScript: BSIntrusiveRefCounted first, reduced)
    class BoundScript
    {
    public:
        long iRefCount;   // 00
    };

    // src: PC_PDB_2019 (BSScript::IObjectHandlePolicy, reduced)
    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();                                                         // 00
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 ahHandle) const;        // 01
        virtual bool GetHandleType(unsigned __int64 ahHandle, unsigned int& arType) const;       // 02
        virtual bool IsHandleLoaded(unsigned __int64 ahHandle) const;                           // 03
        virtual bool IsHandleObjectAvailable(unsigned __int64 ahHandle) const;                  // 04
        virtual bool Unk_05(unsigned __int64 ahHandle);                                          // 05
        virtual unsigned __int64 EmptyHandle() const;                                            // 06
    };

    // src: PC_PDB_2019 (BSScript::IVirtualMachine, reduced)
    class IVirtualMachine
    {
    public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
        virtual IObjectHandlePolicy& GetObjectHandlePolicy();   // 33
    };
}

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(arPtr.pPtr)
    {
        if (arPtr.pPtr)
            _InterlockedIncrement(&arPtr.pPtr->iRefCount);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arPtr) throw();

    T* pPtr;
};

typedef BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> BoundScriptPtr;

// BSTSmartPointer<BoundScript>::`scalar deleting destructor'
void* BSTSmartPointer_scalar_deleting_destructor(BoundScriptPtr* apPtr, unsigned int auiFlags) throw();

// src: PC_PDB_2019 (BSTSmallSharedArray<T>): one inline element or a shared buffer.
template <class T>
class BSTSmallSharedArray
{
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1)
            BSTSmartPointer_scalar_deleting_destructor(&Local(), 0);
    }
    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& arArray)
    {
        if (arArray.uiSize == 1)
        {
            if (uiSize == 1)
                Local() = arArray.Local();
            else
                new (&Local()) T(arArray.Local());
        }
        else
        {
            if (uiSize == 1)
                BSTSmartPointer_scalar_deleting_destructor(&Local(), 0);
            pBuffer = arArray.pBuffer;
        }
        uiSize = arArray.uiSize;
        return *this;
    }
    unsigned int GetSize() const { return uiSize; }

    unsigned int uiSize;    // 00
    void* pBuffer;          // 08 (or the single element, in place)

    T& Local() { return *reinterpret_cast<T*>(&pBuffer); }
    const T& Local() const { return *reinterpret_cast<const T*>(&pBuffer); }
};

typedef BSTSmallSharedArray<BoundScriptPtr> BoundScriptArray;

// src: PC_PDB_2019 (BSTScatterTableEntry<unsigned __int64, BoundScriptArray>)
struct AttachedScriptsEntry
{
    unsigned __int64 key;            // 00
    BoundScriptArray value;          // 08
    AttachedScriptsEntry* pNext;     // 18
};

// src: PC_PDB_2019 (BSTHashMap<unsigned __int64, BSTSmallSharedArray<...>>, reduced)
struct AttachedScriptsMap
{
    __forceinline bool GetAt(unsigned __int64 auiKey, BoundScriptArray& arValue) const
    {
        AttachedScriptsEntry* pEntry = find(auiKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    __forceinline AttachedScriptsEntry* find(unsigned __int64 auiKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        AttachedScriptsEntry* pResult = 0;
        if (pEntries)
        {
            AttachedScriptsEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == auiKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    unsigned __int64 unk00;            // 00
    unsigned int unk08;                // 08
    unsigned int uiCapacity;           // 0c
    unsigned int uiFree;               // 10
    unsigned int uiLastFree;           // 14
    AttachedScriptsEntry* pSentinel;   // 18
    void* pAllocatorData;              // 20
    AttachedScriptsEntry* pEntries;    // 28
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::ObjectBindPolicy, reduced)
    class ObjectBindPolicy
    {
    public:
        virtual ~ObjectBindPolicy();
        bool HasBoundInfo(unsigned __int64 auiCObjHandle) const throw();

        IVirtualMachine* pVM;                     // 08
        void* pBindInterface;                     // 10
        mutable BSSpinLock kAttachedScriptsLock;  // 18
        AttachedScriptsMap kAttachedScripts;      // 20
    };

    // src: PC_PDB_2019 0x1426e29d0
    bool ObjectBindPolicy::HasBoundInfo(unsigned __int64 auiCObjHandle) const throw()
    {
        bool bResult = false;
        if (auiCObjHandle != pVM->GetObjectHandlePolicy().EmptyHandle())
        {
            BSAutoLock<BSSpinLock> lock(kAttachedScriptsLock);
            BoundScriptArray attachedScripts;
            bResult = kAttachedScripts.GetAt(auiCObjHandle, attachedScripts) && attachedScripts.GetSize() != 0;
        }
        return bResult;
    }
}
}   // namespace f4m_1426e29d0

// @f4 0x1426e3bb0
// BSScript::ObjectBindPolicy::BindObject   bsscriptobjectbindpolicy.cpp:806
namespace f4m_1426e3bc0 {
// BSScript::ObjectBindPolicy::BindObject  // src: PDB 1.10.155
// Binds a script object through the VM bind interface while the thread's
// binding context marker is set, then lets the policy post the new handle.

extern __declspec(thread) int etMemContextS;  // per-thread context marker at .tls + 0x9c0

// Saves the thread's context marker and sets a new one for the scope.
struct MarkerScope {  // src: reasoned
    int saved;
    MarkerScope(int aiTag) : saved(etMemContextS) { etMemContextS = aiTag; }
};

struct IVMObjectBindInterface {  // BSScript::IVMObjectBindInterface  // src: PDB 1.10.155
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void BindObject(const void* apObj, unsigned __int64 auiCObjHandle, bool abUnused);
};

struct ObjectBindPolicy {  // BSScript::ObjectBindPolicy  // src: PDB 1.10.155
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void PostBindObject(unsigned __int64 auiCObjHandle);
    unsigned __int64 uiUnused08;              // +0x08
    IVMObjectBindInterface* pBindInterface;   // +0x10
};

void BSScript_ObjectBindPolicy_BindObject(ObjectBindPolicy* pPolicy, const void* apObj, unsigned __int64 auiCObjHandle)
{
    MarkerScope scope(22);

    if (pPolicy->pBindInterface != nullptr) {
        pPolicy->pBindInterface->BindObject(apObj, auiCObjHandle, false);
        pPolicy->PostBindObject(auiCObjHandle);
    }

    etMemContextS = scope.saved;
}
}   // namespace f4m_1426e3bc0

// @f4 0x1426e3c90
// BSScript::ObjectBindPolicy::UnbindObject   bsscriptobjectbindpolicy.cpp:826
namespace f4m_1426e3ca0 {
// Thread-local state value; saved, set to 0x16 for the duration of the call, then restored.
extern __declspec(thread) int etMemContextS;

struct Handler_1426e3ca0
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08(void** item);
};

struct Owner_1426e3ca0
{
    void* unk00;
    void* unk08;
    Handler_1426e3ca0* handler;   // 0x10
};

// Forwards a non-null item to the owner's handler with the thread-local state temporarily set to 0x16.
void BSScript_ObjectBindPolicy_UnbindObject(Owner_1426e3ca0* owner, void** item)
{
    if (*item && owner->handler)
    {
        int saved = etMemContextS;
        etMemContextS = 0x16;
        owner->handler->Unk08(item);
        etMemContextS = saved;
    }
}
}   // namespace f4m_1426e3ca0

// @f4 0x1426e46d0
// BSScript::ObjectBindPolicy::GetStringSaveSize   bsscriptobjectbindpolicy.cpp:1009
namespace f4m_1426e46e0 {
struct FUN_1426e46e0_Object;
const char* BSFixedString_QString(FUN_1426e46e0_Object* object);

// Reasoned: the buffer size needed for the object's name (length plus two).
int32_t BSScript_ObjectBindPolicy_GetStringSaveSize(FUN_1426e46e0_Object* object)
{
    return (int32_t)strlen(BSFixedString_QString(object)) + 2;
}
}   // namespace f4m_1426e46e0

// @f4 0x1426e4890
// BSScript::ObjectBindPolicy::WriteString   bsscriptobjectbindpolicy.cpp:1044
namespace f4m_1426e48a0 {
struct String_1426e48a0
{
    const char* data;                         
};

struct BindInterface_1426e48a0
{
    uint64_t unk00;                           
    uint64_t unk08;                           
    uint16_t* buffer;                         
};

struct Object_1426e48a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual uint32_t unk28(uint32_t size, void* data);

    void* pVM;                                
    BindInterface_1426e48a0* pBindInterface;  
    uint8_t lockOwner;                        
};

extern "C" const char* BSFixedString_QString(String_1426e48a0* str);
extern "C" uint32_t BSStorage_PrepareStreamBuffer(Object_1426e48a0* object, uint64_t size);


// src: PC_PDB_2019 0x1426e48a0
bool BSScript_ObjectBindPolicy_WriteString(Object_1426e48a0* object, String_1426e48a0* arkStorage)
{
    const char* text = BSFixedString_QString(arkStorage);
    size_t rawLength = strlen(text);
    uint16_t shortLength = (uint16_t)rawLength;
    uint16_t outParam = shortLength;

    uint32_t result;
    if (object->lockOwner != 0 && object->pBindInterface != 0)
    {
        result = BSStorage_PrepareStreamBuffer(object, 2);
        if (result == 0)
        {
            uint16_t value = outParam;
            BindInterface_1426e48a0* iface = object->pBindInterface;
            uint16_t* destination = iface->buffer;
            destination[0] = value;
            (&iface->buffer)[0] += 1;
        }
    }
    else
    {
        result = object->unk28(2, &outParam);
    }

    bool succeeded = (result == 0);
    if (succeeded && shortLength != 0)
    {
        const char* textAgain = BSFixedString_QString(arkStorage);
        return object->unk28(shortLength, (void *)(textAgain)) == 0;
    }
    return succeeded;
}
}   // namespace f4m_1426e48a0

// @f4 0x1426e4a20
// BSScript::ObjectBindPolicy::GetBoundInfoSaveSize   bsscriptobjectbindpolicy.cpp:1091
namespace f4m_1426e4a30 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

// One keyed entry of a record: key at 0x00, value at 0x08.
struct RecordEntry
{
    uint64_t key;
    uint8_t value[0x18];  // 0x08
};

// Named record with a packed entry count (count in bits 3 and up).
struct Record
{
    void* unk00;
    FixedString name;     // 0x08
    uint32_t countBits;   // 0x10
    uint32_t pad14;
    RecordEntry entries[1];  // 0x18
};

extern uint32_t DAT_1458d4178;
extern FixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

void BSFixedString_ctor(FixedString* string, const char* text);
const char* BSFixedString_QString(const FixedString* string);
int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty();
struct SizeCounter
{
    uint32_t size;
};

uint32_t ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize(SizeCounter* counter, const uint64_t* key, const uint8_t* value);

// Number of bytes the record takes when written out; a missing record writes an empty name.
uint32_t BSScript_ObjectBindPolicy_GetBoundInfoSaveSize(const Record* record)
{
    if (record)
    {
        uint32_t nameSize = static_cast<uint32_t>(strlen(BSFixedString_QString(&record->name))) + 5;
        SizeCounter counter;
        counter.size = 0;
        uint32_t count = record->countBits >> 3;
        for (uint32_t i = 0; i < count; ++i)
        {
            const RecordEntry& entry = record->entries[i];
            counter.size += ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize(&counter, &entry.key, entry.value);
        }
        return counter.size + nameSize;
    }
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    return static_cast<uint32_t>(strlen(BSFixedString_QString(&DAT_1458d4170))) + 2;
}
}   // namespace f4m_1426e4a30

// @f4 0x1426e4e00
// BSScript::ObjectBindPolicy::WriteBoundInfo   bsscriptobjectbindpolicy.cpp:1155
namespace f4m_1426e4e10 {
class BSFixedString {
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    const char* pData;
};

namespace BSStorageDefs {
enum ErrorCode {
    kNone = 0,
    kFailed = 1
};
}

class BSStorage {
public:
    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);
};

extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern "C" int __cdecl atexit(void(__cdecl*)(void));
void __cdecl QEmptyString_2_destroy_empty();

namespace BSScript {

struct IHandleReaderWriter {
    virtual ~IHandleReaderWriter();
};

class BoundScript {
public:
    enum DiffType {
        kNone = 0,
        kAdded = 1,
        kChanged = 2
    };

    class SimpleValue {
    public:
        char m_data[24];
    };

    struct Property {
        BSFixedString name;
        SimpleValue value;
    };

    long iRefCount;
    BSFixedString sType;
    DiffType eDiffType : 3;
    unsigned int uiPropertyCount : 29;
    Property kProperties[1];
};

class ObjectBindPolicy {
protected:
    static bool WriteString(BSStorage& arkStorage, const BSFixedString& asString);
    static bool WriteBoundInfo(BSStorage& arkStorage, const IHandleReaderWriter& akHandleReaderWriter,
                               const BoundScript* akBoundInfo);

private:
    static bool WritePropertyValue(BSStorage& arkStorage, const IHandleReaderWriter& akHandleReaderWriter,
                                   const BSFixedString& asName, const BoundScript::SimpleValue& akValue);
};

// src: PC_PDB_2019 0x1426e4e10
bool ObjectBindPolicy::WriteBoundInfo(BSStorage& arkStorage, const IHandleReaderWriter& akHandleReaderWriter,
                                      const BoundScript* akBoundInfo)
{
    if (akBoundInfo) {
        if (WriteString(arkStorage, akBoundInfo->sType) &&
            arkStorage.Write<unsigned char>((unsigned char)akBoundInfo->eDiffType) == BSStorageDefs::kNone &&
            arkStorage.Write<unsigned short>((unsigned short)akBoundInfo->uiPropertyCount) == BSStorageDefs::kNone) {
            unsigned int uiCount = akBoundInfo->uiPropertyCount;
            bool bSuccess = true;
            int iContinue = 1;
            for (unsigned int i = 0; i < uiCount && iContinue == 1; i++) {
                const BoundScript::Property& kProperty = akBoundInfo->kProperties[i];
                bSuccess = bSuccess && WritePropertyValue(arkStorage, akHandleReaderWriter, kProperty.name, kProperty.value);
                iContinue = bSuccess != 0;
            }
            return bSuccess;
        }
        return false;
    }
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty);
    }
    return WriteString(arkStorage, DAT_1458d4170);
}

}  // namespace BSScript
}   // namespace f4m_1426e4e10

// @f4 0x1426e6290
// BSScript::ObjBindPolicyInternal::CalculatePropertySizeFunctor::operator()   bsscriptobjectbindpolicy.cpp:170
namespace f4m_1426e62a0 {
int32_t ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize(int32_t* total);

// Adds what ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize returns to the total and answers 1.
uint32_t ObjBindPolicyInternal_CalculatePropertySizeFunctor_op_call(int32_t* total)
{
    *total += ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize(total);
    return 1;
}
}   // namespace f4m_1426e62a0

// @f4 0x1426e65e0
// <lambda_478989bab2b954b9c5ffc12034a88c04>::operator()   bsscriptobjectbindpolicy.cpp:249
namespace f4m_1426e65f0 {
struct Context_1426e65f0 {
    int32_t* total;  // 00
    int32_t* item;   // 08
};
int32_t ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize(int32_t* item);

// Adds what ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize returns for the item to the total and answers 1.
uint32_t lambda_478989ba_op_call(Context_1426e65f0* context)
{
    int32_t* total = context->total;
    *total += ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize(context->item);
    return 1;
}
}   // namespace f4m_1426e65f0

// @f4 0x1426e6610
// BSScript::ObjBindPolicyInternal::CalculateAttachmentSizeFunctor::operator()   bsscriptobjectbindpolicy.cpp:283
namespace f4m_1426e6620 {
// A counted reference the accumulator reads through.  src: reasoned name
struct RefHolder
{
    void* m_pValue;  // +0x00
};

// Adds the referenced value's contribution to the accumulator.  src: reasoned name
extern "C" int BSScript_ObjectBindPolicy_GetBoundInfoSaveSize(void* aValue);

// Accumulates one term and keeps going.  src: reasoned name
int ObjBindPolicyInternal_CalculateAttachmentSizeFunctor_op_call(int* aAccumulator, RefHolder* aHolder)
{
    *aAccumulator += BSScript_ObjectBindPolicy_GetBoundInfoSaveSize(aHolder->m_pValue);
    return 1;
}
}   // namespace f4m_1426e6620

// @f4 0x1426e6640
// BSScript::ObjBindPolicyInternal::WritePropertyFunctor::operator()   bsscriptobjectbindpolicy.cpp:315
namespace f4m_1426e6650 {
bool BSScript_ObjectBindPolicy_WritePropertyValue(void* first, void* second, void* third, void* fourth);

struct CheckState
{
    void* first;   // 00
    void* second;  // 08
    uint8_t active;   // 10

    int ObjBindPolicyInternal_WritePropertyFunctor_op_call(void* third, void* fourth);
};

// Stays active only while every check passes.
int CheckState::ObjBindPolicyInternal_WritePropertyFunctor_op_call(void* third, void* fourth)
{
    active = static_cast<uint8_t>((active && BSScript_ObjectBindPolicy_WritePropertyValue(first, second, third, fourth)) ? 1 : 0);
    return active != 0;
}
}   // namespace f4m_1426e6650

// @f4 0x1426e6690
// BSScript::ObjBindPolicyInternal::WriteAttachmentFunctor::operator()   bsscriptobjectbindpolicy.cpp:342
namespace f4m_1426e66a0 {
struct Pair_1426e66a0 {
    void* first;
    void* second;
};
void BSScript_ObjectBindPolicy_WriteBoundInfo(void* first, void* second, void* value);

// Calls BSScript_ObjectBindPolicy_WriteBoundInfo with the pair and the value the second argument points to; answers 1.
uint32_t ObjBindPolicyInternal_WriteAttachmentFunctor_op_call(Pair_1426e66a0* pair, void** value)
{
    BSScript_ObjectBindPolicy_WriteBoundInfo(pair->first, pair->second, *value);
    return 1;
}
}   // namespace f4m_1426e66a0

// @f4 0x1426e66e0
// <lambda_e352e1dbce757d21dde233875143b6f8>::operator()   bsscriptobjectbindpolicy.cpp:1463
namespace f4m_1426e66f0 {
namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

class BSStorage;
class BSFixedString;

namespace BSScript
{
	struct IHandleReaderWriter;

	namespace BoundScript
	{
		class SimpleValue;
	}

	struct WritePropertyClosure;

	class ObjectBindPolicy
	{
	private:
		static bool WritePropertyValue(BSStorage& arStorage, const IHandleReaderWriter& arHandleReaderWriter, const BSFixedString& arName, const BoundScript::SimpleValue& arValue);

		friend struct WritePropertyClosure;
	};

	// The functor ObjectBindPolicy hands to the property visitor when it saves an object's properties.
	struct WritePropertyClosure
	{
		BSContainer::ForEachResult lambda_e352e1db_op_call(const BSFixedString& arName, const BoundScript::SimpleValue& arValue);

		unsigned char* pSuccess;
		BSStorage* pStorage;
		const IHandleReaderWriter* pHandleReaderWriter;
	};

	BSContainer::ForEachResult WritePropertyClosure::lambda_e352e1db_op_call(const BSFixedString& arName, const BoundScript::SimpleValue& arValue)
	{
		const int written = (*pSuccess && ObjectBindPolicy::WritePropertyValue(*pStorage, *pHandleReaderWriter, arName, arValue)) ? 1 : 0;
		*pSuccess = static_cast<unsigned char>(written);
		// Keep visiting only while every property has been written.
		return *pSuccess != 0 ? BSContainer::kContinue : BSContainer::kStop;
	}
}
}   // namespace f4m_1426e66f0

// @f4 0x1426e6750
// BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >::Add<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >   bstsmallsharedarray.h:352
namespace f4m_1426e6760 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct RefCounted_1426e6760
{
    volatile long refCount;
};

// Intrusive smart pointer (refcount at +0).
struct RefPtr_1426e6760
{
    RefPtr_1426e6760(const RefPtr_1426e6760& other) throw()
    {
        ptr = other.ptr;
        if (other.ptr)
            _InterlockedIncrement(&other.ptr->refCount);
    }

    RefCounted_1426e6760* ptr;
};
struct SmallRefArray_1426e6760
{
    uint32_t count;
    union
    {
        RefCounted_1426e6760* single;
        RefPtr_1426e6760* data;
    };
};

void BSTSmallSharedArray_Add(SmallRefArray_1426e6760* array, const RefPtr_1426e6760& value)
{
    if (array->count == 0)
    {
        new (&array->single) RefPtr_1426e6760(value);
        array->count = 1;
        return;
    }
    uint32_t count = array->count;
    uint32_t newCount = count + 1;
    array->count = newCount;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    size_t size = newCount * sizeof(RefPtr_1426e6760);
    RefPtr_1426e6760* newData = (RefPtr_1426e6760*)((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    if (count == 1)
    {
        memcpy_s(newData, size, &array->single, count * sizeof(RefPtr_1426e6760));
    }
    else
    {
        memcpy_s(newData, size, array->data, count * sizeof(RefPtr_1426e6760));
        void* old = array->data;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(old, false);
    }
    new (&newData[count]) RefPtr_1426e6760(value);
    array->data = newData;
}
}   // namespace f4m_1426e6760

// @f4 0x1426e68c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTab   bstscattertable.h:606
namespace f4m_1426e68d0 {
extern void* BSTSmallSharedArray_op_assign(void* dst, const void* src);
extern void BSTSmartPointer_scalar_deleting_destructor(void* elem, unsigned int flags);

struct SmallSharedArray_1426e68d0 {
    uint32_t size;
    uint32_t unk04;
    uint64_t data;

    __forceinline SmallSharedArray_1426e68d0& operator=(const SmallSharedArray_1426e68d0& o) {
        BSTSmallSharedArray_op_assign(this, &o);
        return *this;
    }
    __forceinline ~SmallSharedArray_1426e68d0() {
        if (size == 1) {
            BSTSmartPointer_scalar_deleting_destructor(&data, 0);
        }
    }
};

struct ScatterEntry_1426e68d0 {
    uint64_t key;
    SmallSharedArray_1426e68d0 value;
    ScatterEntry_1426e68d0* next;

    __forceinline ~ScatterEntry_1426e68d0() {
        next = 0;
    }
};

struct ExtractFunctor_1426e68d0 {
    SmallSharedArray_1426e68d0* outValue;
};

struct ScatterTable_1426e68d0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1426e68d0* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_1426e68d0* entries, uint32_t hash, const uint64_t* key, ExtractFunctor_1426e68d0* pred);
};

// src: PC_PDB_2019 0x1426e68d0
bool ScatterTable_1426e68d0::ConditionalRemoveAt(ScatterEntry_1426e68d0* entries, uint32_t hash, const uint64_t* key, ExtractFunctor_1426e68d0* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_1426e68d0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_1426e68d0* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry_1426e68d0* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_1426e68d0();
                    } else {
                        cur->~ScatterEntry_1426e68d0();
                        memcpy_s(cur, sizeof(ScatterEntry_1426e68d0), next, sizeof(ScatterEntry_1426e68d0));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1426e68d0

// @f4 0x1426e69e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTab   bstscattertable.h:606
namespace f4m_1426e69f0 {
extern void BSTSmartPointer_scalar_deleting_destructor(void* elem, unsigned int flags);

struct SmallSharedArray_1426e69f0 {
    uint32_t size;
    uint32_t unk04;
    uint64_t data;

    __forceinline ~SmallSharedArray_1426e69f0() {
        if (size == 1) {
            BSTSmartPointer_scalar_deleting_destructor(&data, 0);
        }
    }
};

struct ScatterEntry_1426e69f0 {
    uint64_t key;
    SmallSharedArray_1426e69f0 value;
    ScatterEntry_1426e69f0* next;

    __forceinline ~ScatterEntry_1426e69f0() {
        next = 0;
    }
};

struct AlwaysMatch_1426e69f0 {};

struct ScatterTable_1426e69f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1426e69f0* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_1426e69f0* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_1426e69f0* pred);
};

// src: PC_PDB_2019 0x1426e69f0
bool ScatterTable_1426e69f0::ConditionalRemoveAt(ScatterEntry_1426e69f0* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_1426e69f0* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_1426e69f0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_1426e69f0* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry_1426e69f0* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_1426e69f0();
                    } else {
                        cur->~ScatterEntry_1426e69f0();
                        memcpy_s(cur, sizeof(ScatterEntry_1426e69f0), next, sizeof(ScatterEntry_1426e69f0));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1426e69f0

// @f4 0x1426e6b70
// BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >::CopyFrom<BSScrapArrayAllocator>   bstsmallsharedarray.h:247
namespace f4m_1426e6b80 {
struct BSTSmartPointerIntrusiveRefCount {};
class BSFixedString { public: ~BSFixedString() throw(); void* data; };
class BSScrapArrayAllocator { public: void* allocator; void* data; uint64_t capacity; };
namespace BSScript { class BoundScript; }

class MemoryManager {
public:
    void Deallocate(void* apMem, bool abAligned) throw();
protected:
    static void UpdateInitState(char* apName, unsigned int* apState) throw();
    friend class BSScript::BoundScript;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void* ourMalloc(unsigned __int64 aSize) throw();

namespace BSScript {
class BoundScript {
public:
    ~BoundScript() throw() { ClearProperties(); }
    void ClearProperties() throw();
    static void operator delete(void* apMem) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState((char*)&DAT_1438cc980, (unsigned int*)&DAT_1438cce00);
        DAT_1438cc980.Deallocate(apMem, false);
    }
    volatile long refCount;
    BSFixedString name;
};
}

template <class T, class Policy> class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) throw() : pPtr(other.pPtr)
    {
        if (other.pPtr)
            _InterlockedIncrement(&other.pPtr->refCount);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other) throw()
    {
        T* incoming = other.pPtr;
        T* old = pPtr;
        if (incoming != old) {
            if (incoming)
                _InterlockedIncrement(&incoming->refCount);
            pPtr = incoming;
            if (old && !_InterlockedDecrement(&old->refCount))
                delete old;
        }
        return *this;
    }
    T* pPtr;
};

template <class T, class A> class BSTArray;
template <class T> class BSTSmallSharedArray {
public:
    template <class A> void CopyFrom(const BSTArray<T, A>& arInArray);
    void Clear() throw();

    uint32_t uiSize;
    uint32_t pad;
    T* pExternalStorage;
};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    T* Data() const { return (T*)this->data; }
};

typedef BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> BoundScriptPtr;

// src: PC_PDB_2019 0x1426e6b80
template <>
template <>
void BSTSmallSharedArray<BoundScriptPtr>::CopyFrom<BSScrapArrayAllocator>(const BSTArray<BoundScriptPtr, BSScrapArrayAllocator>& arInArray)
{
    uint32_t newSize = arInArray.size;
    if (newSize != uiSize) {
        Clear();
        uiSize = newSize;
        if (newSize == 1) {
            new (&pExternalStorage) BoundScriptPtr(arInArray.Data()[0]);
        } else if (newSize > 1) {
            pExternalStorage = (BoundScriptPtr*)ourMalloc((unsigned __int64)newSize << 3);
            for (uint32_t i = 0; i < uiSize; ++i)
                new (&pExternalStorage[i]) BoundScriptPtr(arInArray.Data()[i]);
        }
    } else {
        BoundScriptPtr* dest = uiSize > 1 ? pExternalStorage : (BoundScriptPtr*)&pExternalStorage;
        for (uint32_t i = 0; i < uiSize; ++i)
            dest[i] = arInArray.Data()[i];
    }
}
}   // namespace f4m_1426e6b80

// @f4 0x1426e6ce0
// BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >::CopyTo<BSScrapArrayAllocator>   bstsmallsharedarray.h:281
namespace f4m_1426e6cf0 {
extern "C" void BSTArray_SetSize(void* self, uint32_t count);
extern "C" void BSScript_BoundScript_ClearProperties(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* a);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_1426e6cf0 {
    volatile long refCount;
};

struct Cls_1426e6cf0 {
    uint32_t size;
    uint32_t unk04;
    void* data;
};

struct Dst_1426e6cf0 {
    uint8_t unk00[8];
    void** data;
};

extern "C" void BSTSmallSharedArray_CopyTo(Cls_1426e6cf0* self, Dst_1426e6cf0* dst)
{
    BSTArray_SetSize(dst, self->size);
    uint32_t count = self->size;
    void** src;
    if (count > 1) {
        src = static_cast<void**>(self->data);
    } else {
        src = &self->data;
    }
    uint32_t i = 0;
    if (count != 0) {
        do {
            void** slot = &dst->data[i];
            void* old = *slot;
            void* nw = src[i];
            if (nw != old) {
                if (nw != nullptr) {
                    _InterlockedIncrement(&static_cast<RefCounted_1426e6cf0*>(nw)->refCount);
                }
                *slot = nw;
                if (old != nullptr) {
                    if (_InterlockedDecrement(&static_cast<RefCounted_1426e6cf0*>(old)->refCount) == 0) {
                        BSScript_BoundScript_ClearProperties(old);
                        BSFixedString_dtor(reinterpret_cast<uint8_t*>(old) + 8);
                        if (DAT_1438cce00 != 2) {
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        MemoryManager_Deallocate(&DAT_1438cc980, old, false);
                    }
                }
            }
            ++i;
        } while (i < self->size);
    }
}
}   // namespace f4m_1426e6cf0

// @f4 0x1426e6de0
// BSTArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::ForEach<BSScript::ObjBindPolicyInternal::CalculateAttachmentSizeFunctor>   bstarray.h:676
namespace f4m_1426e6df0 {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* pPtr;
};

namespace BSScript
{
    class BoundScript;
    namespace ObjBindPolicyInternal { class CalculateAttachmentSizeFunctor; }

    class ObjectBindPolicy
    {
    protected:
        static unsigned int GetBoundInfoSaveSize(const BoundScript* apScript);
        friend class ObjBindPolicyInternal::CalculateAttachmentSizeFunctor;
    };

    namespace ObjBindPolicyInternal
    {
        class CalculateAttachmentSizeFunctor
        {
        public:
            BSContainer::ForEachResult operator()(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arScript)
            {
                uiSize += ObjectBindPolicy::GetBoundInfoSaveSize(arScript.get());
                return BSContainer::kContinue;
            }

            unsigned int uiSize;
        };
    }
}

class BSScrapArrayAllocator
{
public:
    void* pScrapHeap;       // 0x00
    void* pBuffer;          // 0x08
    uint32_t uiCapacity;    // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : (T*)this->pBuffer; }
    T* end() { return size == 0 ? 0 : (T*)this->pBuffer + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 0x1426e6df0
template <>
template <>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::ForEach<BSScript::ObjBindPolicyInternal::CalculateAttachmentSizeFunctor>(BSScript::ObjBindPolicyInternal::CalculateAttachmentSizeFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>& item : *this)
    {
        result = functor(item);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_1426e6df0

// @f4 0x1426e6e40
// BSTObjectArena<unsigned __int64,BSTObjectArenaScrapAlloc,32>::ForEach<BSScript::`anonymous namespace'::ClearDiskLoadedBoundInfoFunctor>   bstobjectarena.h:433
namespace f4m_1426e6e50 {
// The callee looks up and visits one item. Declared by its address in the shared symbol map.
void BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo(void* owner, void* item);

struct ListNode {
    void* value;
};

struct Chunk {
    ListNode items[32];
    Chunk* next;
};

// The iterator holds the current chunk, the current item pointer and the remaining count.
struct Iter {
    char reserved0[8];
    Chunk* chunk;
    char reserved1[0x20];
    ListNode* current;
    uint32_t remaining;
};

// Visits every remaining item, walking chunk by chunk when a chunk is exhausted.
extern "C" int BSTObjectArena_ForEach(Iter* self, void** visitor)
{
    Chunk* chunk = self->chunk;
    uint32_t count = self->remaining;
    ListNode* item = self->current;
    ListNode* end = (ListNode*)&chunk->next;

    while (count) {
        void* value = item->value;
        void* owner = *visitor;
        --count;
        BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo(owner, value);
        ++item;
        if (item >= end) {
            chunk = chunk->next;
            if (chunk) {
                item = chunk->items;
                end = (ListNode*)&chunk->next;
            }
        }
    }
    return true;
}
}   // namespace f4m_1426e6e50

// @f4 0x1426e6ef0
// BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >::ForEach<BSScript::ObjBindPolicyInternal::FindBoundObjectOnChildFunctor>   bstsmallsharedarray.h:201
namespace f4m_1426e6f00 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* ptr;
};

namespace BSScript
{
class BoundScript
{
public:
    uint64_t unk00;
    uint64_t unk08;
    unsigned int eScriptType : 3;
};

class IFindBoundObjectFunctor
{
public:
    virtual ~IFindBoundObjectFunctor() {}
    virtual bool operator()(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arScript) const = 0;
};

namespace ObjBindPolicyInternal
{
class FindBoundObjectOnChildFunctor
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arScript)
    {
        bFound = bFound || (arScript.ptr && arScript.ptr->eScriptType != 3 && kFunctor(arScript));
        return bFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    const IFindBoundObjectFunctor& kFunctor;
    bool bFound;
};
}
}

template <class T>
class BSTSmallSharedArray
{
public:
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& arFunctor) const;

    unsigned int uiSize;
    union
    {
        T* pExternalStorage;
        unsigned char InternalStorage[sizeof(T)];
    };
};

// src: PC_PDB_2019 0x1426e6f00
template <class T>
template <class Functor>
BSContainer::ForEachResult BSTSmallSharedArray<T>::ForEach(Functor& arFunctor) const
{
    const T* pArray = (uiSize > 1) ? pExternalStorage : reinterpret_cast<const T*>(InternalStorage);
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; i < uiSize && eResult == BSContainer::kContinue; ++i)
    {
        eResult = arFunctor(pArray[i]);
    }
    return eResult;
}

template BSContainer::ForEachResult
BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> >::ForEach<
    BSScript::ObjBindPolicyInternal::FindBoundObjectOnChildFunctor>(
    BSScript::ObjBindPolicyInternal::FindBoundObjectOnChildFunctor& arFunctor) const;
}   // namespace f4m_1426e6f00

// @f4 0x1426e6f90
// BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >::ForEach<BSScript::ObjBindPolicyInternal::FindBoundObjectOnParentFunctor>   bstsmallsharedarray.h:201
namespace f4m_1426e6fa0 {
struct Stream;
struct Record;
struct Entry
{
    Record* record;
};

struct EntryArray
{
    uint32_t count;
    union
    {
        Entry* allocated;
        Entry embedded;
    };
};

uint32_t ObjBindPolicyInternal_FindBoundObjectOnParentFunctor_op_call(Stream* stream, const Entry* entry);

void BSTSmallSharedArray_ForEach(const EntryArray* entries, Stream* stream)
{
    const Entry* data;
    if (entries->count > 1)
        data = entries->allocated;
    else
        data = &entries->embedded;

    uint32_t status = 1;
    for (uint32_t index = 0; index < entries->count && status == 1; ++index)
        status = ObjBindPolicyInternal_FindBoundObjectOnParentFunctor_op_call(stream, data + index);
}
}   // namespace f4m_1426e6fa0

// @f4 0x1426e7060
// BSTArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::ForEach<BSScript::ObjBindPolicyInternal::WriteAttachmentFunctor>   bstarray.h:676
namespace f4m_1426e7070 {
class BSStorage;
class BSScrapArrayAllocator;
struct BSTSmartPointerIntrusiveRefCount;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace BSScript {
class BoundScript;
struct IHandleReaderWriter;

class ObjectBindPolicy {
    friend class ObjBindPolicyInternal;
protected:
    static bool WriteBoundInfo(BSStorage&, const IHandleReaderWriter&, const BoundScript*);
};

class ObjBindPolicyInternal : public ObjectBindPolicy {
public:
    class WriteAttachmentFunctor {
    public:
        BSContainer::ForEachResult operator()(const BoundScript* script) const {
            WriteBoundInfo(rStorage, HandleReaderWriter, script);
            return BSContainer::kContinue;
        }

        BSStorage& rStorage;
        const IHandleReaderWriter& HandleReaderWriter;
    };
};
}

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

class BSScrapArrayAllocator {
protected:
    void* heap;
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        explicit iterator(T* current = nullptr) : current(current) {}
        T& operator*() const { return *current; }
        iterator& operator++() { ++current; return *this; }
        bool operator!=(const iterator& other) const { return current != other.current; }

    private:
        T* current;
    };

    iterator begin() {
        if (!size) {
            return iterator();
        }
        return iterator(static_cast<T*>(this->data));
    }

    iterator end() {
        if (!size) {
            return iterator();
        }
        return iterator(static_cast<T*>(this->data) + size);
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor);
};

typedef BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> BoundScriptPtr;
typedef BSScript::ObjBindPolicyInternal::WriteAttachmentFunctor WriteAttachmentFunctor;

// src: PC_PDB_2019 0x1426e7070
template <>
template <>
BSContainer::ForEachResult BSTArray<BoundScriptPtr, BSScrapArrayAllocator>::ForEach<WriteAttachmentFunctor>(
    WriteAttachmentFunctor& functor) {
    for (const BoundScriptPtr& script : *this) {
        if (functor(script.get()) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1426e7070

// @f4 0x1426e70c0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator   bstscattertable.h:1505
namespace f4m_1426e70d0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace BSScript {
// A script bound to an object.  src: modding community (Buffout 4 PDB, name)
class BoundScript {
public:
    // A property value.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (0x18 bytes)
    struct SimpleValue {
        uint64_t data[3];
    };
};

namespace ObjBindPolicyInternal {
// Works out the saved size of properties.  src: modding community (Buffout 4 PDB, name)
class CalculatePropertySizeFunctor {
public:
    // BSScript::ObjBindPolicyInternal::CalculatePropertySizeFunctor::CalculatePropertySize  // src: modding community (Buffout 4 PDB)
    uint32_t ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize(BSFixedString& name, BoundScript::SimpleValue& value);
};
}
}

// A hash table: property names to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class PropertyTable {
public:
    struct Entry {
        BSFixedString key;
        BSScript::BoundScript::SimpleValue value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_478989bab2b954b9c5ffc12034a88c04_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_478989bab2b954b9c5ffc12034a88c04_: adds up the size of each property (its type has no name in C++).
struct AddPropertySizes {
    BSContainer::ForEachResult operator()(BSFixedString& name, BSScript::BoundScript::SimpleValue& value)
    {
        total += calculator.ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize(name, value);
        return BSContainer::kContinue;
    }

    uint32_t& total;
    BSScript::ObjBindPolicyInternal::CalculatePropertySizeFunctor& calculator;
};

// Calls the functor on each used entry until it says to stop.
template <>
void PropertyTable::BSTScatterTableBase_ForEachImpl<AddPropertySizes>(AddPropertySizes& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1426e70d0

// @f4 0x1426e7170
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator   bstscattertable.h:1505
namespace f4m_1426e7180 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A store that script data is written to.  src: modding community (Buffout 4 PDB, name)
class BSStorage;

namespace BSScript {
// Reads and writes object handles.  src: RTTI
class IHandleReaderWriter;

// A script bound to an object.  src: modding community (Buffout 4 PDB, name)
class BoundScript {
public:
    // A property value.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (0x18 bytes)
    struct SimpleValue {
        uint64_t data[3];
    };
};

// How script objects are bound to game objects.  src: RTTI
class ObjectBindPolicy {
public:
    // BSScript::ObjectBindPolicy::WritePropertyValue  // src: modding community (Buffout 4 PDB)
    static bool BSScript_ObjectBindPolicy_WritePropertyValue(BSStorage& storage, IHandleReaderWriter& handles, BSFixedString& name, BoundScript::SimpleValue& value);
};
}

// A hash table: property names to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class PropertyTable {
public:
    struct Entry {
        BSFixedString key;
        BSScript::BoundScript::SimpleValue value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_e352e1dbce757d21dde233875143b6f8_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_2(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_e352e1dbce757d21dde233875143b6f8_: writes each property until one fails (its type has no name in C++).
struct WriteProperties {
    BSContainer::ForEachResult operator()(BSFixedString& name, BSScript::BoundScript::SimpleValue& value)
    {
        ok = ok && BSScript::ObjectBindPolicy::BSScript_ObjectBindPolicy_WritePropertyValue(storage, handles, name, value);
        return ok ? BSContainer::kContinue : BSContainer::kStop;
    }

    bool& ok;
    BSStorage& storage;
    BSScript::IHandleReaderWriter& handles;
};

// Calls the functor on each used entry until it says to stop.
template <>
void PropertyTable::BSTScatterTableBase_ForEachImpl_2<WriteProperties>(WriteProperties& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1426e7180

// @f4 0x1426e7500
// BSScript::BoundScript::ForEachProperty<BSScript::ObjBindPolicyInternal::CalculatePropertySizeFunctor>   bsscriptboundscript.h:302
namespace f4m_1426e7510 {
struct Entry_1426e7510
{
    char data[0x20];
    char& first() { return data[0]; }
};

struct Table_1426e7510
{
    char pad00[0x10];
    uint32_t sizeBits;          // 0x10: entry count in the upper bits
    uint32_t pad14;
    Entry_1426e7510 entries[1]; // 0x18
};

uint32_t ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize(uint32_t* accumulator, void* first, void* second);

int BSScript_BoundScript_ForEachProperty(Table_1426e7510* table, uint32_t* total)
{
    uint32_t count = table->sizeBits >> 3;
    for (uint32_t i = 0; i < count; ++i)
        *total += ObjBindPolicyInternal_CalculatePropertySizeFunctor_CalculatePropertySize(total, &table->entries[i].data[0], &table->entries[i].data[8]);
    return 1;
}
}   // namespace f4m_1426e7510

// @f4 0x1426e7560
// BSScript::BoundScript::ForEachProperty<BSScript::ObjBindPolicyInternal::WritePropertyFunctor>   bsscriptboundscript.h:302
namespace f4m_1426e7570 {
// src: PC_PDB_2019 0x1426e7570

namespace BSContainer
{
    enum ForEachResult : int
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSScript
{
    class BSStorage
    {
    };

    class IHandleReaderWriter
    {
    };

    class BoundScript
    {
    public:
        struct SimpleValue
        {
            uint64_t unk00;  // 0x00
            uint64_t unk08;  // 0x08
            uint64_t unk10;  // 0x10
        };

        struct Property
        {
            BSFixedString Name;    // 0x00
            SimpleValue Value;     // 0x08
        };

        uint64_t unk00;       // 0x00
        BSFixedString sType;  // 0x08
        uint32_t eDiffType : 3;        // 0x10
        uint32_t uiPropertyCount : 29; // 0x10

        template <class Functor>
        BSContainer::ForEachResult ForEachProperty(Functor& arFunc) const;
    };

    namespace ObjBindPolicyInternal
    {
        class WritePropertyFunctor;
    }
}

bool BSScript_ObjectBindPolicy_WritePropertyValue(BSScript::BSStorage& arStorage, const BSScript::IHandleReaderWriter& arReaderWriter,
                   const BSFixedString& arName, const BSScript::BoundScript::SimpleValue& arValue);

namespace BSScript
{
    namespace ObjBindPolicyInternal
    {
        class WritePropertyFunctor
        {
        public:
            BSContainer::ForEachResult operator()(const BoundScript::Property& arProperty)
            {
                bSuccess = bSuccess && BSScript_ObjectBindPolicy_WritePropertyValue(rStorage, HandleReaderWriter, arProperty.Name, arProperty.Value);
                return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
            }

            BSStorage& rStorage;                           // 0x00
            const IHandleReaderWriter& HandleReaderWriter;  // 0x08
            bool bSuccess;                                 // 0x10
        };
    }
}

template <class Functor>
BSContainer::ForEachResult BSScript::BoundScript::ForEachProperty(Functor& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const uint32_t uiCount = uiPropertyCount;
    for (uint32_t i = 0; i < uiCount; ++i)
    {
        if (eResult != BSContainer::kContinue)
            break;
        eResult = arFunc(((const Property*)((const char*)this + 0x18))[i]);
    }
    return eResult;
}

template BSContainer::ForEachResult BSScript::BoundScript::ForEachProperty<BSScript::ObjBindPolicyInternal::WritePropertyFunctor>(
    BSScript::ObjBindPolicyInternal::WritePropertyFunctor& arFunc) const;
}   // namespace f4m_1426e7570

// @f4 0x1426e75f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTab   bstscattertable.h:342
namespace f4m_1426e7600 {
struct ScatterValue1426e7600 {
    void* first;
    void* second;
};

void BSTSmallSharedArray_op_assign(ScatterValue1426e7600& out, const ScatterValue1426e7600* value);

struct ScatterEntry1426e7600 {
    uint64_t key;
    ScatterValue1426e7600 value;
    ScatterEntry1426e7600* next;
};

struct ScatterTable1426e7600 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    ScatterEntry1426e7600* sentinel;

    bool GetImpl(ScatterEntry1426e7600* entries, uint32_t hash, const uint64_t& key, ScatterValue1426e7600& out);
};

// src: reasoned name (scatter-table lookup that copies the value out when the key is found)
bool ScatterTable1426e7600::GetImpl(ScatterEntry1426e7600* entries, uint32_t hash, const uint64_t& key,
                                    ScatterValue1426e7600& out)
{
    ScatterEntry1426e7600* result = 0;
    if (entries) {
        ScatterEntry1426e7600* e = &entries[hash & (capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == key) {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        BSTSmallSharedArray_op_assign(out, &result->value);
    return found;
}
}   // namespace f4m_1426e7600

// @f4 0x1426e7660
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFix   bstscattertable.h:342
namespace f4m_1426e7670 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void BSTSmartPointer_op_assign(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSTSmartPointer_op_assign(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_1426e7670

// @f4 0x1426e76d0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixed   bstscattertable.h:962
namespace f4m_1426e76e0 {
struct MemoryManager;
struct TableAllocator;
struct EntryValue;

struct FixedString
{
    const char* text;
};

struct EntryValue
{
    long referenceCount;
    FixedString name;
};

struct TableEntry
{
    FixedString key;
    EntryValue* value;
    TableEntry* chainLink;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void ScrapHeap_Deallocate(TableAllocator* allocator, TableEntry* entries);
void BSFixedString_dtor(FixedString* text);
void BSScript_BoundScript_ClearProperties(EntryValue* value);

struct EntryTable
{
    typedef void (*EntryCallback)(const FixedString* key, EntryValue** value);

    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearch;
    TableEntry* chainEnd;
    TableAllocator* allocator;
    TableEntry* entries;

    void BSTScatterTableBase_KillTable_3(EntryCallback callback, bool releaseStorage);
};

void EntryTable::BSTScatterTableBase_KillTable_3(EntryCallback callback, bool releaseStorage)
{
    TableEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        if (remaining)
        {
            do
            {
                --remaining;
                if (entry->chainLink)
                {
                    callback(&entry->key, &entry->value);
                    EntryValue* value = entry->value;
                    entry->chainLink = 0;
                    if (value && _InterlockedDecrement(&value->referenceCount) == 0)
                    {
                        BSScript_BoundScript_ClearProperties(value);
                        BSFixedString_dtor(&value->name);
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        MemoryManager_Deallocate(&DAT_1438cc980, value, false);
                    }
                    BSFixedString_dtor(&entry->key);
                }
                ++entry;
            } while (remaining);
        }
        if (releaseStorage)
        {
            ScrapHeap_Deallocate(allocator, entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeSearch = capacity;
}
}   // namespace f4m_1426e76e0

// @f4 0x1426e77d0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTSca   bstscattertable.h:962
namespace f4m_1426e77e0 {
// src: symbol map (destructor symbol)
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   // 0x00
};

// One chained hash-map slot with two string handles.  src: reasoned name
struct ValueHandle_1426e77e0
{
    void* unk00;
};

void BSScript_MergedBoundScript_dtor(ValueHandle_1426e77e0* value);

struct MapEntry_1426e77e0
{
    BSFixedString key;              // 0x00
    ValueHandle_1426e77e0 value;    // 0x08
    uint64_t unk10;
    MapEntry_1426e77e0* next;       // 0x18
};

// src: reasoned name
struct HashMap_1426e77e0
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_1426e77e0* buckets;    // 0x20
};

typedef void (*EntryCallback_1426e77e0)(MapEntry_1426e77e0* entry, ValueHandle_1426e77e0* value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_4(HashMap_1426e77e0* map, EntryCallback_1426e77e0 callback, bool freeBuckets)
{
    MapEntry_1426e77e0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    BSScript_MergedBoundScript_dtor(&entry->value);
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            ScrapHeap_Deallocate(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_1426e77e0

// @f4 0x1426e7890
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:962
namespace f4m_1426e78a0 {
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, bool);
void BSFixedString_dtor(void*) throw();
void BSTSmallSharedArray_Clear(void*);
void BSScript_BoundScript_ClearProperties(void*);

struct BoundScript { volatile long refCount; };

struct SharedArray
{
    int type;
    uint8_t pad4[0x4];
    BoundScript* script;
};

struct EntryView
{
    uint8_t pad0[0x8];
    uint8_t* occupied;
};

struct ClearAttachedScriptsFunctor {};

static inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, memory, false);
}

static inline void ReleaseScript(BoundScript* script)
{
    if (script != 0 && _InterlockedDecrement(&script->refCount) == 0)
    {
        BSScript_BoundScript_ClearProperties(script);
        BSFixedString_dtor((uint8_t*)script + 8);
        FreeMemory(script);
    }
}

struct BSTScatterTableBase
{
    uint8_t pad0[0x4];
    unsigned int m4;
    unsigned int m8;
    unsigned int mc;
    uint8_t pad10[0x10];
    uint8_t* pTable;

    void BSTScatterTableBase_KillTable(ClearAttachedScriptsFunctor& aFunctor, bool abFreeMemory);
};

void BSTScatterTableBase::BSTScatterTableBase_KillTable(ClearAttachedScriptsFunctor& aFunctor, bool abFreeMemory)
{
    uint8_t* nullPtr = 0;
    uint8_t* entry = pTable;
    if (entry != nullPtr)
    {
        unsigned int remaining = m4;
        if (remaining != 0)
        {
            entry += 0x10;
            do
            {
                --remaining;
                if ((&((EntryView*)entry)->occupied)[0] != nullPtr)
                {
                    SharedArray array;
                    int type = *(int*)((uint8_t*)entry - 8);
                    (&array.type)[0] = type;
                    if (type == 1)
                    {
                        (&array.script)[0] = *(BoundScript**)entry;
                        if ((&array.script)[0] != 0)
                            _InterlockedIncrement(&(&array.script)[0]->refCount);
                    }
                    else
                    {
                        (&array.script)[0] = *(BoundScript**)entry;
                    }
                    BSTSmallSharedArray_Clear(&array);
                    if ((&array.type)[0] == 1)
                        ReleaseScript((&array.script)[0]);
                    auto t1 = (EntryView*)entry;
                    (&(t1)->occupied)[0] = nullPtr;
                    if (*(int*)((uint8_t*)entry - 8) == 1)
                        ReleaseScript(*(BoundScript**)entry);
                }
                entry += 0x20;
            } while (remaining != 0);
        }
        if (abFreeMemory)
        {
            FreeMemory(pTable);
            m4 = 0;
            pTable = nullPtr;
        }
    }
    else
    {
        m4 = 0;
    }
    m8 = m4;
    mc = m4;
}
}   // namespace f4m_1426e78a0

// @f4 0x1426e7ba0
// BSScript::IVirtualMachine::PostErrorToLogger<char const [56]>   bsscriptivirtualmachine.h:537
namespace f4m_1426e7bb0 {
struct StringReference
{
    const void* entry;
};

struct CachedMessage
{
    const void* dispatch;
    const char* text;
    StringReference cachedText;
};

struct ErrorReporter;
struct ErrorReporterDispatch
{
    void (*precedingMethods[61])();
    void (*Log)(ErrorReporter* reporter, CachedMessage* message, uint32_t severity);
};

struct ErrorReporter
{
    const ErrorReporterDispatch* dispatch;
};

extern const void* DAT_142d8dce0[];

void BSScript_ICachedErrorMessage_ctor(CachedMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedMessage* message);
void BSFixedString_ctor_2(StringReference* string);
void BSFixedString_dtor(StringReference* string);

void BSScript_IVirtualMachine_PostErrorToLogger(ErrorReporter* reporter, const char* text, uint32_t severity)
{
    CachedMessage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.text = text;
    message.dispatch = DAT_142d8dce0;
    BSFixedString_ctor_2(&message.cachedText);
    reporter->dispatch->Log(reporter, &message, severity);
    BSFixedString_dtor(&message.cachedText);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1426e7bb0

// @f4 0x1426e7c20
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFix   bstscattertable.h:438
namespace f4m_1426e7c30 {
struct FixedStr_1426e7c30 {
    void* pData;
};

struct RefObj_1426e7c30 {
    volatile long refCount;
};

struct SmartPtr_1426e7c30 {
    RefObj_1426e7c30* ptr;
    __forceinline SmartPtr_1426e7c30(const SmartPtr_1426e7c30& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

extern "C" {
void BSFixedString_ctor_3(FixedStr_1426e7c30* dst, const FixedStr_1426e7c30* src);
void BSTSmartPointer_op_assign(SmartPtr_1426e7c30* dst, const SmartPtr_1426e7c30* src);
}

struct ScatterEntry_1426e7c30;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1426e7c30* dst, ScatterEntry_1426e7c30* next, const FixedStr_1426e7c30* key, const SmartPtr_1426e7c30* value);

struct ScatterEntry_1426e7c30 {
    FixedStr_1426e7c30 key;
    SmartPtr_1426e7c30 value;
    ScatterEntry_1426e7c30* next;

    __forceinline ScatterEntry_1426e7c30(ScatterEntry_1426e7c30* nextEntry, const FixedStr_1426e7c30& newKey, const SmartPtr_1426e7c30& newValue)
        : value(newValue) {
        BSFixedString_ctor_3(&key, &newKey);
        next = nextEntry;
    }
};

struct FixedStrWrap_1426e7c30 {
    void* pData;
    __forceinline FixedStrWrap_1426e7c30(const FixedStrWrap_1426e7c30& o) {
        BSFixedString_ctor_3((FixedStr_1426e7c30*)this, (const FixedStr_1426e7c30*)&o);
    }
};

struct ScatterEntryB_1426e7c30 {
    FixedStrWrap_1426e7c30 key;
    SmartPtr_1426e7c30 value;
    ScatterEntryB_1426e7c30* next;

    __forceinline ScatterEntryB_1426e7c30(ScatterEntryB_1426e7c30* nextEntry, const FixedStrWrap_1426e7c30& newKey, const SmartPtr_1426e7c30& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1426e7c30;
extern ScatterEntryB_1426e7c30* BSTScatterTableKernel_GetNewEntry(ScatterTable_1426e7c30* table, ScatterEntryB_1426e7c30* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_1426e7c30 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntryB_1426e7c30* sentinel;
    bool SetAt(ScatterEntryB_1426e7c30* entries, uint32_t hash, const FixedStrWrap_1426e7c30* key, const SmartPtr_1426e7c30* value);
};

// src: PC_PDB_2019 0x1426e7c30
bool ScatterTable_1426e7c30::SetAt(ScatterEntryB_1426e7c30* entries, uint32_t hash, const FixedStrWrap_1426e7c30* key, const SmartPtr_1426e7c30* value) {
    bool result = false;
    if (entries) {
        ScatterEntryB_1426e7c30* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntryB_1426e7c30(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntryB_1426e7c30* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    BSTSmartPointer_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntryB_1426e7c30* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntryB_1426e7c30* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry((ScatterEntry_1426e7c30*)freeEntry, (ScatterEntry_1426e7c30*)entry->next, (const FixedStr_1426e7c30*)key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntryB_1426e7c30), entry, sizeof(ScatterEntryB_1426e7c30));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry((ScatterEntry_1426e7c30*)entry, (ScatterEntry_1426e7c30*)sentinel, (const FixedStr_1426e7c30*)key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1426e7c30

// @f4 0x1426e7f20
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:438
namespace f4m_1426e7f30 {
struct FixedStr_1426e7f30 { void* pData; };
struct ValObj_1426e7f30 {
    uint64_t unk00[3];
};

extern "C" {
void BSFixedString_ctor_3(FixedStr_1426e7f30* dst, const FixedStr_1426e7f30* src);
void BoundScript_SimpleValue_ctor(ValObj_1426e7f30* dst, const ValObj_1426e7f30* src);
void BoundScript_SimpleValue_op_assign(ValObj_1426e7f30* dst, const ValObj_1426e7f30* src);
}

struct ScatterEntry_1426e7f30;
extern "C" void BSTScatterTableKernel_ConstructEntry_2(ScatterEntry_1426e7f30* dst, ScatterEntry_1426e7f30* next, const FixedStr_1426e7f30* key, const ValObj_1426e7f30* value);

struct ScatterEntry_1426e7f30 {
    FixedStr_1426e7f30 key;
    ValObj_1426e7f30 value;
    ScatterEntry_1426e7f30* next;
    __forceinline ScatterEntry_1426e7f30(ScatterEntry_1426e7f30* nextEntry, const FixedStr_1426e7f30& newKey, const ValObj_1426e7f30& newValue) {
        BSFixedString_ctor_3(&key, &newKey);
        BoundScript_SimpleValue_ctor(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable_1426e7f30;
extern ScatterEntry_1426e7f30* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_1426e7f30* table, ScatterEntry_1426e7f30* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_1426e7f30 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1426e7f30* sentinel;
    bool SetAt(ScatterEntry_1426e7f30* entries, uint32_t hash, const FixedStr_1426e7f30* key, const ValObj_1426e7f30* value);
};

// src: PC_PDB_2019 0x1426e7f30
bool ScatterTable_1426e7f30::SetAt(ScatterEntry_1426e7f30* entries, uint32_t hash, const FixedStr_1426e7f30* key, const ValObj_1426e7f30* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1426e7f30* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1426e7f30(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1426e7f30* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    BoundScript_SimpleValue_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1426e7f30* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1426e7f30* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_2(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1426e7f30), entry, sizeof(ScatterEntry_1426e7f30));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_2(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1426e7f30

// @f4 0x1426e8090
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTab   bstscattertable.h:438
namespace f4m_1426e80a0 {
struct RefObj_1426e80a0 {
    volatile long refCount;
};

struct SmallSharedArr_1426e80a0 {
    uint32_t size;
    RefObj_1426e80a0* data;

    __forceinline SmallSharedArr_1426e80a0(const SmallSharedArr_1426e80a0& o) {
        size = o.size;
        if (size == 1) {
            RefObj_1426e80a0** slot = &data;
            if (slot) {
                *slot = o.data;
                RefObj_1426e80a0* p = o.data;
                if (p) {
                    _InterlockedIncrement(&p->refCount);
                }
            }
        } else {
            data = o.data;
        }
    }
};

struct ScatterEntry_1426e80a0;
struct ScatterTable_1426e80a0;

extern "C" {
void BSTScatterTableKernel_ConstructEntry_3(ScatterEntry_1426e80a0* dst, ScatterEntry_1426e80a0* next, const uint64_t* key, const SmallSharedArr_1426e80a0* value);
void BSTSmallSharedArray_op_assign(SmallSharedArr_1426e80a0* dst, const SmallSharedArr_1426e80a0* src);
}
extern ScatterEntry_1426e80a0* BSTScatterTableKernel_GetNewEntry_3(ScatterTable_1426e80a0* table, ScatterEntry_1426e80a0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterEntry_1426e80a0 {
    uint64_t key;
    SmallSharedArr_1426e80a0 value;
    ScatterEntry_1426e80a0* next;

    __forceinline ScatterEntry_1426e80a0(ScatterEntry_1426e80a0* nextEntry, const uint64_t& newKey, const SmallSharedArr_1426e80a0& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1426e80a0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1426e80a0* sentinel;

    bool SetAt(ScatterEntry_1426e80a0* entries, uint32_t hash, const uint64_t* key, const SmallSharedArr_1426e80a0* value);
};

// src: PC_PDB_2019 0x1426e80a0
bool ScatterTable_1426e80a0::SetAt(ScatterEntry_1426e80a0* entries, uint32_t hash, const uint64_t* key, const SmallSharedArr_1426e80a0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1426e80a0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1426e80a0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1426e80a0* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmallSharedArray_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1426e80a0* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1426e80a0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_3(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1426e80a0), entry, sizeof(ScatterEntry_1426e80a0));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_3(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1426e80a0

// @f4 0x1426e8250
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixed   bstscattertable.h:1058
namespace f4m_1426e8260 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1426e8260

// @f4 0x1426e82e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTSca   bstscattertable.h:1058
namespace f4m_1426e82f0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_1426e82f0

// @f4 0x1426e8370
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator   bstscattertable.h:1058
namespace f4m_1426e8380 {
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct Key_1426e8380
{
    uint64_t value;
};

struct Table_1426e8380
{
    bool BSTScatterTableKernel_SetAt_3(void* entries, uint32_t hash, const Key_1426e8380* key, void* value, void* slot);
    void BSTScatterTableBase_Rehash_3(); // grows the table
    void BSTScatterTableBase_SetAtImpl_3(const Key_1426e8380* key, void* value, void* slot);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void*    entries; // 0x20
};

// Inserts the pair, growing the table until there is room for it.
void Table_1426e8380::BSTScatterTableBase_SetAtImpl_3(const Key_1426e8380* key, void* value, void* slot)
{
    uint32_t crc;
    BSCRC32_GenerateCRC(&crc, key->value, 0);
    uint32_t hash = crc;
    while (!BSTScatterTableKernel_SetAt_3(entries, hash, key, value, slot))
    {
        BSTScatterTableBase_Rehash_3();
    }
}
}   // namespace f4m_1426e8380

// @f4 0x1426e8400
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:1058
namespace f4m_1426e8410 {
// BSTScatterTableBase_SetAtImpl_4: inserts a_value under the pointer key *a_key, growing the table until the
// insert succeeds; a_inserted reports whether a new entry was made.

struct HashCode
{
    uint32_t value;
};

void BSCRC32_GenerateCRC(HashCode* a_out, void* a_key, int a_unk);

struct PointerKeyMap
{
    void BSTScatterTableBase_SetAtImpl_4(void** a_key, void* a_value, bool* a_inserted);
    bool BSTScatterTableKernel_SetAt_4(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, bool* a_inserted);
    void BSTScatterTableBase_Rehash_4();

    unsigned char pad00[0x20];
    void* entries;
};

void PointerKeyMap::BSTScatterTableBase_SetAtImpl_4(void** a_key, void* a_value, bool* a_inserted)
{
    HashCode hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    uint32_t hashValue = hash.value;
    while (!BSTScatterTableKernel_SetAt_4(entries, hashValue, a_key, a_value, a_inserted)) {
        BSTScatterTableBase_Rehash_4();
    }
}
}   // namespace f4m_1426e8410

// @f4 0x1426e8490
// BSScrapArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >::BSScrapArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >   bsscraparray.inl:35
namespace f4m_1426e84a0 {
class BSScrapArrayAllocator {
public:
    const void* vtable;
    void* owner;
    uint32_t scratch;
};

struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    uint32_t size;
    uint32_t capacity;
};

void BSTArrayBase_ctor(void* arrayBase);

void BSTArrayBase_InitialReserve(void* arrayBase, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

void* BSScrapArray_ctor(BSScrapArray* array, uint32_t capacity)
{
    array->allocator.vtable = 0;
    array->allocator.owner = 0;
    array->allocator.scratch = 0;

    BSTArrayBase_ctor(&array->size);

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase::IAllocatorFunctor* baseFunctor = &functor;
    BSTArrayBase_InitialReserve(&array->size, baseFunctor, capacity, 8);
    return array;
}
}   // namespace f4m_1426e84a0

// @f4 0x1426e8500
// BSScrapArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >::BSScrapArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >   bsscraparray.inl:48
namespace f4m_1426e8510 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_InitialSetup(Object* object, uint32_t count, uint32_t flags);

Object* BSScrapArray_ctor_2(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_InitialSetup(object, count, flags);
    return object;
}
}   // namespace f4m_1426e8510

// @f4 0x1426e8550
// BSTArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::BSTArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAl   bstarray.inl:56
namespace f4m_1426e8560 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
class BSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountScrapBSTArray* BSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 8  /* sizeof(BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>) */);
    return this;
}
}   // namespace f4m_1426e8560

// @f4 0x1426e85c0
// BSTArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::BSTArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAl   bstarray.inl:72
namespace f4m_1426e85d0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_InitialSetup(Object* object, uint32_t count, uint32_t flags);

Object* BSTArray_ctor(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_InitialSetup(object, count, flags);
    return object;
}
}   // namespace f4m_1426e85d0

// @f4 0x1426e8630
// BSTDefaultScrapScatterTable<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >::BSTDefaultScrapScatterTable<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BST   bstscraphashmap.h:63
namespace f4m_1426e8640 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScrapScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1426e8640

// @f4 0x1426e8650
// BSTDefaultScrapScatterTable<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >::BSTDefaultScrapScatterTable<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BST   bstscraphashmap.h:61
namespace f4m_1426e8660 {
extern const char DAT_1438bced0[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_2(Entry* entry)
{
    entry->field_10 = DAT_1438bced0;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1426e8660

// @f4 0x1426e86b0
// BSTDefaultScrapScatterTable<BSFixedString,BSScript::MergedBoundScript>::BSTDefaultScrapScatterTable<BSFixedString,BSScript::MergedBoundScript>   bstscraphashmap.h:63
namespace f4m_1426e86c0 {
void BSTScatterTableBase_ctor_2(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_3(void* apThis)
{
	BSTScatterTableBase_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_1426e86c0

// @f4 0x1426e86d0
// BSTDefaultScrapScatterTable<BSFixedString,BSScript::BoundScript::SimpleValue>::BSTDefaultScrapScatterTable<BSFixedString,BSScript::BoundScript::SimpleValue>   bstscraphashmap.h:63
namespace f4m_1426e86e0 {
void BSTScatterTableBase_ctor_3(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_4(void* apThis)
{
	BSTScatterTableBase_ctor_3(apThis);
	return apThis;
}
}   // namespace f4m_1426e86e0

// @f4 0x1426e86f0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScrapScatterTable<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BS   bsthashmap.h:153
namespace f4m_1426e8700 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_1426e8700

// @f4 0x1426e8710
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScrapScatterTable<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BS   bsthashmap.h:151
namespace f4m_1426e8720 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438bced0;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_2(InitObject* self)
{
    self->vtable = &DAT_1438bced0;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1426e8720

// @f4 0x1426e8770
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::MergedBoundScript,BSTDefaultScrapScatterTable<BSFixedString,BSScript::MergedBoundScript> > >::BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSSc   bsthashmap.h:153
namespace f4m_1426e8780 {
void BSTScatterTableBase_ctor_2(void*);

void* BSTHashMapBase_ctor_3(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_2(ptr);
    return apArg1;
}
}   // namespace f4m_1426e8780

// @f4 0x1426e8790
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTDefaultScrapScatterTable<BSFixedString,BSScript::BoundScript::SimpleValue> > >::BSTHashMapBase<BSTHashMapTraits<BSFi   bsthashmap.h:153
namespace f4m_1426e87a0 {
void BSTScatterTableBase_ctor_3(void*);

void* BSTHashMapBase_ctor_4(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_3(ptr);
    return apArg1;
}
}   // namespace f4m_1426e87a0

// @f4 0x1426e87b0
// BSTObjectArena<unsigned __int64,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<unsigned __int64,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_1426e87c0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1426e87c0

// @f4 0x1426e87f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixed   bstscattertable.h:1012
namespace f4m_1426e8800 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1438bced0;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_1426e8800 {
    uint64_t payload[2];
    ScrapEntry_1426e8800* next;
};

struct ScrapStorage_1426e8800 {
    ScrapHeap* heap;
    ScrapEntry_1426e8800* entries;

    ScrapStorage_1426e8800() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_1426e8800 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_1426e8800 storage;

    void ClearEntries() {
        ScrapEntry_1426e8800* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable_1426e8800(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_1426e8800(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_1426e8800::ScrapTable_1426e8800(uint32_t initialSize)
    : capacity(CalcPow2Cap_1426e8800(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1438bced0),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_1426e8800*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_1426e8800), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_1426e8800

// @f4 0x1426e88e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixed   bstscattertable.h:1004
namespace f4m_1426e88f0 {
extern const char DAT_1438bced0[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_4(Entry* entry)
{
    entry->field_10 = DAT_1438bced0;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1426e88f0

// @f4 0x1426e8940
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTSca   bstscattertable.h:1012
namespace f4m_1426e8950 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1438bced4;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_1426e8950 {
    uint64_t payload[3];
    ScrapEntry_1426e8950* next;
};

struct ScrapStorage_1426e8950 {
    ScrapHeap* heap;
    ScrapEntry_1426e8950* entries;

    ScrapStorage_1426e8950() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_1426e8950 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_1426e8950 storage;

    void ClearEntries() {
        ScrapEntry_1426e8950* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x20)
    ScrapTable_1426e8950(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_1426e8950(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_1426e8950::ScrapTable_1426e8950(uint32_t initialSize)
    : capacity(CalcPow2Cap_1426e8950(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1438bced4),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_1426e8950*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_1426e8950), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_1426e8950

// @f4 0x1426e8a30
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator   bstscattertable.h:1012
namespace f4m_1426e8a40 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_14380e1f8;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_1426e8a40 {
    uint64_t payload[4];
    ScrapEntry_1426e8a40* next;
};

struct ScrapStorage_1426e8a40 {
    ScrapHeap* heap;
    ScrapEntry_1426e8a40* entries;

    ScrapStorage_1426e8a40() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_1426e8a40 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_1426e8a40 storage;

    void ClearEntries() {
        ScrapEntry_1426e8a40* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x28)
    ScrapTable_1426e8a40(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_1426e8a40(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_1426e8a40::ScrapTable_1426e8a40(uint32_t initialSize)
    : capacity(CalcPow2Cap_1426e8a40(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_14380e1f8),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_1426e8a40*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_1426e8a40), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_1426e8a40

// @f4 0x1426e8b20
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >::BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::BoundSc   bstscattertable.h:1611
namespace f4m_1426e8b30 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void BSFixedString_ctor_3(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* BSTScatterTableDefaultKVStorage_ctor(TargetObject* object, void* context, void** source)
{
    BSFixedString_ctor_3(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace f4m_1426e8b30

// @f4 0x1426e8b60
// BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::MergedBoundScript>::BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::MergedBoundScript>   bstscattertable.h:1611
namespace f4m_1426e8b70 {
// A pooled string: the entry starts with its reference count.
struct StringEntry_1426e8b70
{
    volatile long refCount; // 0x00
};

// src: modding community (BSFixedString)
struct BSFixedString_1426e8b70
{
    // Copy construction in place: shares the entry and takes a reference.
    void Construct(const BSFixedString_1426e8b70& other)
    {
        entry = other.entry;
        if (other.entry)
        {
            _InterlockedIncrement(&other.entry->refCount);
        }
    }

    void BSFixedString_ctor_3(const char* text); // constructor from text

    StringEntry_1426e8b70* entry;
};

struct Pair_1426e8b70
{
    BSFixedString_1426e8b70 first;  // 0x00
    BSFixedString_1426e8b70 second; // 0x08
};

struct Entry_1426e8b70
{
    Entry_1426e8b70* BSTScatterTableDefaultKVStorage_ctor_2(const char* name, const Pair_1426e8b70& pair);

    BSFixedString_1426e8b70 name;   // 0x00
    BSFixedString_1426e8b70 first;  // 0x08
    BSFixedString_1426e8b70 second; // 0x10
};

// Constructor: the name from text, and copies of the two strings.
Entry_1426e8b70* Entry_1426e8b70::BSTScatterTableDefaultKVStorage_ctor_2(const char* name, const Pair_1426e8b70& pair)
{
    this->name.BSFixedString_ctor_3(name);
    first.Construct(pair.first);
    second.Construct(pair.second);
    return this;
}
}   // namespace f4m_1426e8b70

// @f4 0x1426e8bb0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::BoundScript::SimpleValue>::BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::BoundScript::SimpleValue>   bstscattertable.h:1611
namespace f4m_1426e8bc0 {
uint64_t BSFixedString_ctor_3();
uint64_t BoundScript_SimpleValue_ctor(uint64_t, uint64_t);

uint64_t BSTScatterTableDefaultKVStorage_ctor_3(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    BSFixedString_ctor_3();
    BoundScript_SimpleValue_ctor(arg1 + 0x8, arg3);
    return arg1;
}
}   // namespace f4m_1426e8bc0

// @f4 0x1426e8c20
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript   bstscattertable.h:70
namespace f4m_1426e8c30 {
extern "C" void BSFixedString_ctor_3(void* self, const void* other);

struct BSFixedString_14016f0e0 {
    void* data;
};

struct RefCounted_14016f0e0 {
    volatile long refCount;
};

struct Result_14016f0e0 {
    BSFixedString_14016f0e0 str;
    RefCounted_14016f0e0* ref;
    void* unk10;
};

extern "C" Result_14016f0e0* BSTScatterTableEntry_ctor(Result_14016f0e0* self, void* param_rdx, const void* param_r8, RefCounted_14016f0e0** param_r9)
{
    BSFixedString_ctor_3(&self->str, param_r8);
    self->ref = *param_r9;
    RefCounted_14016f0e0* ref = *param_r9;
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->refCount);
    }
    self->unk10 = param_rdx;
    return self;
}
}   // namespace f4m_1426e8c30

// @f4 0x1426e8c70
// BSTScatterTableEntry<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_1426e8c80 {
uint64_t BSFixedString_ctor_3(uint64_t, uint64_t);
struct InterlockedWord4At0 {
    volatile long value;
};

uint64_t BSTScatterTableEntry_ctor_2(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    BSFixedString_ctor_3(arg1, arg3);
    const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value321;
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg4);
    if (!(value391 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value391)->value);
    }
    const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg4 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value501;
    const uint64_t value581 = *reinterpret_cast<const uint64_t*>(arg4 + 0x8);
    if (!(value581 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value581)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg2;
    return arg1;
}
}   // namespace f4m_1426e8c80

// @f4 0x1426e8cd0
// BSTScatterTableEntry<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVSt   bstscattertable.h:70
namespace f4m_1426e8ce0 {
extern "C" void BSFixedString_ctor_3(void* self, const void* other);
extern "C" void BoundScript_SimpleValue_ctor(void* self, void* value);

struct Cls_1426e8ce0 {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" Cls_1426e8ce0* BSTScatterTableEntry_ctor_3(Cls_1426e8ce0* self, void* a2, const void* a3, void* a4)
{
    BSFixedString_ctor_3(self, a3);
    BoundScript_SimpleValue_ctor(reinterpret_cast<uint8_t*>(self) + 8, a4);
    self->unk20 = a2;
    return self;
}
}   // namespace f4m_1426e8ce0

// @f4 0x1426e8e80
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocat   bstscraphashmap.h:32
namespace f4m_1426e8e90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1426e8e90

// @f4 0x1426e8ec0
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BSScri   bstscraphashmap.h:32
namespace f4m_1426e8ed0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_2(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1426e8ed0

// @f4 0x1426e8f00
// BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >::BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRef   bstscraphashmap.h:83
namespace f4m_1426e8f10 {
void BSTScatterTableBase_ctor(void*);

void* BSTScrapHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_1426e8f10

// @f4 0x1426e8f20
// BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >::BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRef   bstscraphashmap.h:81
namespace f4m_1426e8f30 {
// The two handles the object takes from the database.
struct DatabaseHandles_1426e8f30
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1426e8f30
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1426e8f30 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438bced0;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_1426e8f30* BSTScrapHashMap_ctor_2(InitObject_1426e8f30* self)
{
    self->vtable = &DAT_1438bced0;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1426e8f30 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1426e8f30

// @f4 0x1426e8f80
// BSTScrapHashMap<BSFixedString,BSScript::MergedBoundScript>::BSTScrapHashMap<BSFixedString,BSScript::MergedBoundScript>   bstscraphashmap.h:83
namespace f4m_1426e8f90 {
void BSTScatterTableBase_ctor_2(void*);

void* BSTScrapHashMap_ctor_3(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_2(ptr);
    return apArg1;
}
}   // namespace f4m_1426e8f90

// @f4 0x1426e8fa0
// BSTScrapHashMap<BSFixedString,BSScript::BoundScript::SimpleValue>::BSTScrapHashMap<BSFixedString,BSScript::BoundScript::SimpleValue>   bstscraphashmap.h:83
namespace f4m_1426e8fb0 {
void BSTScatterTableBase_ctor_3(void*);

void* BSTScrapHashMap_ctor_4(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_3(ptr);
    return apArg1;
}
}   // namespace f4m_1426e8fb0

// @f4 0x1426e90e0
// BSScript::`anonymous namespace'::ScriptIsDeletedFunctor::ScriptIsDeletedFunctor   bsscriptobjectbindpolicy.cpp:93
namespace f4m_1426e90f0 {
struct Object_1426e90f0 {
    char pad00[8];
    bool flag;  // 08
};
void BSFixedString_ctor_3(Object_1426e90f0* object);

// Initializes through BSFixedString_ctor_3 and clears the flag at +8.
Object_1426e90f0* BSScript_ScriptIsDeletedFunctor_ctor(Object_1426e90f0* object)
{
    BSFixedString_ctor_3(object);
    object->flag = false;
    return object;
}
}   // namespace f4m_1426e90f0

// @f4 0x1426e91b0
// BSTObjectArena<unsigned __int64,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<unsigned __int64,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_1426e91c0 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_1426e91c0

// @f4 0x1426e92e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTSca   bstscattertable.h:1024
namespace f4m_1426e92f0 {
struct ValueHandle_1426e77e0;

// One chained hash-map slot.  src: reasoned name
struct MapEntry_1426e92f0
{
    uint64_t key;                   // 0x00
    uint64_t value;                 // 0x08
    uint64_t unk10;                 // 0x10
    MapEntry_1426e92f0* next;       // 0x18
};

// src: reasoned name
struct HashMap_1426e92f0
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_1426e92f0* buckets;    // 0x20
};

void BSScript_MergedBoundScript_dtor(ValueHandle_1426e77e0* value);
void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSFixedString_dtor(MapEntry_1426e92f0* entry);
void BSTScatterTableKernel_NoOpFunctor_2(MapEntry_1426e92f0* entry, uint64_t* value);

void BSTScatterTableBase_dtor(HashMap_1426e92f0* map)
{
    MapEntry_1426e92f0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->value);
                    entry->next = 0;
                    BSScript_MergedBoundScript_dtor((ValueHandle_1426e77e0*)&entry->value);
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_1426e92f0

// @f4 0x1426e93a0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::BoundS
namespace f4m_1426e93b0 {
extern "C" void BSScript_BoundScript_ClearProperties(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1426e93b0 {
    uint8_t unk00[8];
    void* unk08;
};

struct RefCounted_1426e93b0 {
    volatile long refCount;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor(Cls_1426e93b0* self)
{
    void* rbx = self->unk08;
    if (rbx != nullptr) {
        RefCounted_1426e93b0* rc = static_cast<RefCounted_1426e93b0*>(rbx);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            BSScript_BoundScript_ClearProperties(rbx);
            BSFixedString_dtor(static_cast<uint8_t*>(rbx) + 8);
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
        }
    }
    BSFixedString_dtor(self);
}
}   // namespace f4m_1426e93b0

// @f4 0x1426e9410
// BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::MergedBoundScript>::~BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::MergedBoundScript>
namespace f4m_1426e9420 {
struct FixedString1426e9420 {
    const char* data;
};
// BSFixedString destructor.
void BSFixedString_dtor(FixedString1426e9420* string);
// Destructor of the member at +8.
void BSScript_MergedBoundScript_dtor(void* member);

// A named entry: the name, then its data.
struct NamedEntry1426e9420 {
    FixedString1426e9420 name;  // 00
    char data[8];               // 08

    void BSTScatterTableDefaultKVStorage_dtor_2();
};

// Destructor: destroy the data, then the name.
void NamedEntry1426e9420::BSTScatterTableDefaultKVStorage_dtor_2()
{
    BSScript_MergedBoundScript_dtor(data);
    BSFixedString_dtor(&name);
}
}   // namespace f4m_1426e9420

// @f4 0x1426e9440
// BSTScatterTableEntry<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage>   bstscattertable.h:73
namespace f4m_1426e9450 {
extern "C" {
    void BSScript_MergedBoundScript_dtor(void* param);
    void BSFixedString_dtor(void* self);
}

struct BSFixedStringTarget {
    uint64_t unk_field_0;
    uint64_t unk_field_8;
    uint64_t unk_field_10;
    uint64_t unk_field_18;
};

void BSTScatterTableEntry_dtor(BSFixedStringTarget* self) {
    self->unk_field_18 = 0;

    void* arg_rcx = static_cast<void*>(reinterpret_cast<uint8_t*>(self) + 0x8);
    BSScript_MergedBoundScript_dtor(arg_rcx);

    BSFixedString_dtor(self);
}
}   // namespace f4m_1426e9450

// @f4 0x1426e9510
// BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >::operator=   bstsmallsharedarray.h:126
namespace f4m_1426e9520 {
void BSTSmartPointer_op_assign(uint64_t, uint64_t);
void BSTSmartPointer_scalar_deleting_destructor(uint64_t, uint64_t);

int * BSTSmallSharedArray_op_assign(int *arg1,int *arg2)
{
  int *value1;
  
  if (*arg2 == 1) {
    if (*arg1 == 1) {
      BSTSmartPointer_op_assign((uint64_t)(arg1 + 2), (uint64_t)(arg2 + 2));
      *arg1 = *arg2;
      return arg1;
    }
    if (arg1 + 2 != (int *)0x0) {
      *(uint64_t *)(arg1 + 2) = *(uint64_t *)(arg2 + 2);
      value1 = *(int **)(arg2 + 2);
      if (value1 != (int *)0x0) {
        _InterlockedIncrement((long *)(value1));
      }
    }
  }
  else {
    if (*arg1 == 1) {
      BSTSmartPointer_scalar_deleting_destructor((uint64_t)(arg1 + 2), (uint64_t)(0));
    }
    *(uint64_t *)(arg1 + 2) = *(uint64_t *)(arg2 + 2);
  }
  *arg1 = *arg2;
  return arg1;
}
}   // namespace f4m_1426e9520

// @f4 0x1426e95a0
// BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1426e95b0 {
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

struct SharedData;
struct SharedMember;

void BSScript_BoundScript_ClearProperties(SharedData* data) throw();
void BSFixedString_dtor(SharedMember* member) throw();

// Member at 0x08 of the shared data, torn down by its destructor.
struct SharedMember
{
    uint8_t memberData[0x10];

    ~SharedMember() { BSFixedString_dtor(this); }
};

// Shared data with its reference count first.
struct SharedData
{
    long refCount;
    uint32_t pad04;
    SharedMember member;  // 0x08

    ~SharedData() { BSScript_BoundScript_ClearProperties(this); }

    static void operator delete(void* memory) { GameHeapFree(memory); }
};

// Counted pointer to shared data; the last release destroys and frees it.
struct SharedDataPointer
{
    SharedData* data;

    SharedDataPointer& BSTSmartPointer_op_assign_2(SharedData* newData);
};

// Assignment: takes a reference on the new data, then releases the old data.
SharedDataPointer& SharedDataPointer::BSTSmartPointer_op_assign_2(SharedData* newData)
{
    SharedData* oldData = data;
    if (newData != oldData)
    {
        if (newData)
            _InterlockedIncrement(&newData->refCount);
        data = newData;
        if (oldData && _InterlockedDecrement(&oldData->refCount) == 0)
            delete oldData;
    }
    return *this;
}
}   // namespace f4m_1426e95b0

// @f4 0x1426e9750
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTab   bstscattertable.h:137
namespace f4m_1426e9760 {
void BSTSmallSharedArray_op_assign(void*, void*);

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_op_call(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallSharedArray_op_assign(*(void**)apArg1, apArg3);
    return true;
}
}   // namespace f4m_1426e9760

// @f4 0x1426e9780
// BSScript::ObjBindPolicyInternal::ClearAttachedScriptsFunctor::operator()   bsscriptobjectbindpolicy.cpp:457
namespace f4m_1426e9790 {
struct V { int type; long* ptr; };
void BSTSmallSharedArray_Clear(V* v);
void BSTSmartPointer_scalar_deleting_destructor(long** p, void* x);
int ObjBindPolicyInternal_ClearAttachedScriptsFunctor_op_call(void* a, void* b, V* src) { V v; v.type = src->type; if (v.type == 1) { v.ptr = src->ptr; if (v.ptr) _InterlockedIncrement(v.ptr); } else v.ptr = src->ptr; BSTSmallSharedArray_Clear(&v); if (v.type == 1) BSTSmartPointer_scalar_deleting_destructor(&v.ptr, 0); return 1; }
}   // namespace f4m_1426e9790

// @f4 0x1426e97d0
// BSScript::ObjBindPolicyInternal::ClearBoundInfoFunctor::operator()   bsscriptobjectbindpolicy.cpp:358
namespace f4m_1426e97e0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*);
};

extern __declspec(thread) int etMemContextS;

int ObjBindPolicyInternal_ClearBoundInfoFunctor_op_call(Object* apArg1, void* apArg2)
{
    if (apArg2 != apArg1->m8)
    {
        int value = etMemContextS;
        etMemContextS = 0x16;
        apArg1->m0->vf5(apArg2);
        etMemContextS = value;
    }
    return 1;
}
}   // namespace f4m_1426e97e0

// @f4 0x1426e9830
// BSScript::`anonymous namespace'::ClearDiskLoadedBoundInfoFunctor::operator()   bsscriptobjectbindpolicy.cpp:49
namespace f4m_1426e9840 {
// Callback: runs BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo on the captured object; returns 1 (continue).

struct CallbackTarget
{
	void BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo();
};

struct CallbackContext
{
	uint32_t BSScript_ClearDiskLoadedBoundInfoFunctor_op_call();

	CallbackTarget* target;  // 00
};

uint32_t CallbackContext::BSScript_ClearDiskLoadedBoundInfoFunctor_op_call()
{
	target->BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo();
	return 1;
}
}   // namespace f4m_1426e9840

// @f4 0x1426e98d0
// BSScript::ObjBindPolicyInternal::CopyHandlesFunctor::operator()   bsscriptobjectbindpolicy.cpp:129
namespace f4m_1426e98e0 {
// Inside the thread's memory context 0x16: finds the slot for the owner's object (BSTObjectArena_Reserve) and, if there is
// one, stores the value in it; returns 1. The previous context is restored afterwards. Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope1426e98e0
{
    MemoryContextScope1426e98e0(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope1426e98e0() { etMemContextS = saved; }

    uint32_t saved;
};

struct Object1426e98e0;
void** BSTObjectArena_Reserve(Object1426e98e0* object) throw();

struct Owner1426e98e0
{
    int SetValue(void* value);

    Object1426e98e0* object;   // 00
};

int Owner1426e98e0::SetValue(void* value)
{
    MemoryContextScope1426e98e0 scope(0x16);
    if (void** slot = BSTObjectArena_Reserve(object))
        *slot = value;
    return 1;
}
}   // namespace f4m_1426e98e0

// @f4 0x1426e9930
// BSScript::ObjBindPolicyInternal::FindBoundObjectOnChildFunctor::operator()   bsscriptobjectbindpolicy.cpp:432
namespace f4m_1426e9940 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BSTSmartPointerIntrusiveRefCount {};

namespace BSScript {

class BoundScript
{
public:
    char pad00[0x10];
    uint32_t uiFlags;               // 0x10
};

template <class T, class Policy>
class BSTSmartPointerT
{
public:
    T* pPtr;
};

}

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace BSScript {

class IFindBoundObjectFunctor
{
public:
    virtual ~IFindBoundObjectFunctor();
    virtual bool Visit(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& akObj) const;
};

namespace ObjBindPolicyInternal {

class FindBoundObjectOnChildFunctor
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& akObj);

    const IFindBoundObjectFunctor& kFunctor;    // 0x00
    bool bFound;                                // 0x08
};

// src: PC_PDB_2019 0x1426e9940
BSContainer::ForEachResult FindBoundObjectOnChildFunctor::operator()(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& akObj)
{
    bFound = bFound || (akObj.pPtr && (akObj.pPtr->uiFlags & 7) != 3 && kFunctor.Visit(akObj));
    return bFound ? BSContainer::kStop : BSContainer::kContinue;
}

}
}
}   // namespace f4m_1426e9940

// @f4 0x1426e9990
// BSScript::ObjBindPolicyInternal::FindBoundObjectOnParentFunctor::operator()   bsscriptobjectbindpolicy.cpp:394
namespace f4m_1426e99a0 {
namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (BSFixedString: one pooled string entry)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    const void* pData;
};

// src: PC_PDB_2019 (BSTSmartPointer: one intrusive pointer)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTSmallSharedArray<T>: one element in place, else a shared buffer)
template <class T>
class BSTSmallSharedArray
{
public:
    unsigned int GetSize() const { return uiSize; }
    const T* GetData() const { return uiSize > 1 ? (const T*)pBuffer : (const T*)&pBuffer; }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        const T* pData = GetData();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (unsigned int i = 0; i < uiSize && eResult == BSContainer::kContinue; ++i)
            eResult = arFunctor(pData[i]);
        return eResult;
    }

    unsigned int uiSize;    // 00
    void* pBuffer;          // 08 (or the single element, in place)
};

namespace BSScript {

// src: PC_PDB_2019 (BSScript::BoundScript: the script name at +8, the state in the low bits at +0x10)
class BoundScript
{
public:
    enum State { kDeleted = 3 };

    bool IsDeleted() const { return (uiFlags & 7) == kDeleted; }

    void* pVTable;              // 00
    BSFixedString sName;        // 08
    unsigned int uiFlags;       // 10
};

// src: PC_PDB_2019 (BSScript::IFindBoundObjectFunctor)
class IFindBoundObjectFunctor
{
public:
    virtual ~IFindBoundObjectFunctor();
    virtual bool operator()(const BSTSmartPointer<BoundScript>& akObj) const = 0;
};

namespace ObjBindPolicyInternal {

// src: reasoned (local search functor: any deleted child script stops the search)
struct FindDeletedChildFunctor
{
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BoundScript>& akChild)
    {
        bFound = bFound || (akChild && akChild->IsDeleted());
        return bFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    BSFixedString sName;
    bool bFound;
};

// src: PC_PDB_2019
class FindBoundObjectOnParentFunctor
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BoundScript>& akObj);

    const BSTSmallSharedArray<BSTSmartPointer<BoundScript> >& rChildScripts;  // 00
    const IFindBoundObjectFunctor& kFunctor;                                // 08
    bool bFound;                                                            // 10
};

// src: PC_PDB_2019 0x1426e99a0
BSContainer::ForEachResult FindBoundObjectOnParentFunctor::operator()(const BSTSmartPointer<BoundScript>& akObj)
{
    if (!bFound && akObj && !akObj->IsDeleted() && kFunctor(akObj))
    {
        FindDeletedChildFunctor kChildFunctor = { akObj->sName, false };
        rChildScripts.ForEach(kChildFunctor);
        bFound = !kChildFunctor.bFound;
    }
    return bFound ? BSContainer::kStop : BSContainer::kContinue;
}

}
}
}   // namespace f4m_1426e99a0

// @f4 0x1426e9ac0
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1426e9ad0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableDefaultKVStorage_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSTScatterTableDefaultKVStorage_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1426e9ad0

// @f4 0x1426e9b20
// BSTScatterTableEntry<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1426e9b30 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BSScript_MergedBoundScript_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BSTScatterTableEntry_scalar_deleting_destructor_2(Object* apArg1, int apArg2)
{
    apArg1->m18 = 0;
    BSScript_MergedBoundScript_dtor(&apArg1->m8, apArg2);
    BSFixedString_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1426e9b30

// @f4 0x1426e9b90
// BSScript::IFindBoundObjectFunctor::`scalar deleting destructor'
namespace f4m_1426e9ba0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

namespace BSScript
{
    class IFindBoundObjectFunctor
    {
    public:
        virtual ~IFindBoundObjectFunctor() {}

        IFindBoundObjectFunctor* BSScript_IFindBoundObjectFunctor_scalar_deleting_destructor(uint8_t deleteFlags);
    };

    IFindBoundObjectFunctor* IFindBoundObjectFunctor::BSScript_IFindBoundObjectFunctor_scalar_deleting_destructor(uint8_t deleteFlags)
    {
        this->IFindBoundObjectFunctor::~IFindBoundObjectFunctor();
        if (deleteFlags & 1)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
        }
        return this;
    }
}
}   // namespace f4m_1426e9ba0

// @f4 0x1426e9be0
// BSScript::IVMObjectBindInterface::`scalar deleting destructor'
namespace f4m_1426e9bf0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1430797e8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSScript_IVMObjectBindInterface_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_1430797e8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1426e9bf0

// @f4 0x1426e9c30
// BSTArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1426e9c40 {
// The same machine code as BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::Add(BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>&) (0x1427a82e0); the declarations below are named after that copy's types.

// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace BSScript {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class PropertyGroupInfo : public BSIntrusiveRefCounted {
};
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount> BSScript_PropertyGroupInfoPtr;
class ScrapHeap;

// BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
struct BSScript_PropertyGroupInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(const BSScript_PropertyGroupInfoPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSScript_PropertyGroupInfoPtrArrayScrap::BSTArray_Add(const BSScript_PropertyGroupInfoPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScript_PropertyGroupInfoPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSScript_PropertyGroupInfoPtr*>(data)[index]) BSScript_PropertyGroupInfoPtr(item);
    }
    return index;
}
}   // namespace f4m_1426e9c40

// @f4 0x1426e9ca0
// BSTArray<BSScript::MergedBoundScript,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1426e9cb0 {
struct Object;
struct Arg1;
struct Elem2_8;
struct Type3_0;
struct Type4_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	Type3_0* p0;
	Type4_8* p8;
};

struct Elem2_8
{
	Type3_0* p0;
	Type4_8* p8;
};

struct Type3_0
{
	volatile long u0;
};

struct Type4_8
{
	volatile long u0;
};



unsigned int BSTArray_Add_2(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 0x10);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_8* v2 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->p0 = apArg1->p0;
	Type3_0* v3 = (Type3_0*)apArg1->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u0);
	}
	v2->p8 = apArg1->p8;
	Type4_8* v4 = (Type4_8*)apArg1->p8;
	if (v4)
	{
	_InterlockedIncrement(&v4->u0);
	}
	}
	}
	return v1;
}
}   // namespace f4m_1426e9cb0

// @f4 0x1426e9d30
// BSTObjectArena<unsigned __int64,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_1426e9d40 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1426e9d40

// @f4 0x1426e9d60
// BSTArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1426e9d70 {
// The allocator a scratch array takes its blocks from: block, count and capacity, then two more words.
// src: RTTI (the symbol map names the vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator
{
public:
    void* data;         // 0x00
    uint32_t count;     // 0x08
    uint32_t unk0C;     // 0x0C
    uint32_t capacity;  // 0x10
    uint32_t unk14;     // 0x14
};

// An array of 8-byte items grown on demand; the element count lives in its base.
class ItemArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;  // 0x18
};

// Adds one uninitialised element and returns its index.
uint32_t BSTArray_AddUninitialized(ItemArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->base.AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1426e9d70

// @f4 0x1426e9da0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage> >::All   bstscattertable.h:1665
namespace f4m_1426e9db0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1426e9db0

// @f4 0x1426e9ed0
// BSTObjectArena<unsigned __int64,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1426e9ee0 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_1426e9ee0

// @f4 0x1426ea020
// BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >::Clear   bstsmallsharedarray.h:297
namespace f4m_1426ea030 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
void BSTSmartPointer_scalar_deleting_destructor(void* p, void* x) throw();
void BSScript_BoundScript_ClearProperties(void* p) throw();

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* data;
};

struct Elem {
    long refCount;
    BSFixedString name;
};

struct Variant {
    int state;
    Elem** items;
};

void BSTSmallSharedArray_Clear(Variant* v)
{
    if (v->state == 1) {
        BSTSmartPointer_scalar_deleting_destructor(&v->items, 0);
        v->state = 0;
    } else if ((uint32_t)v->state > 1) {
        for (uint32_t i = 0; i < (uint32_t)v->state; ++i) {
            Elem* e = v->items[i];
            if (e && _InterlockedDecrement(&e->refCount) == 0) {
                BSScript_BoundScript_ClearProperties(e);
                e->name.~BSFixedString();
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(e, false);
            }
        }
        Elem** items = v->items;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(items, false);
        v->state = 0;
    } else {
        v->state = 0;
    }
}
}   // namespace f4m_1426ea030

// @f4 0x1426ea110
// BSTObjectArena<unsigned __int64,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1426ea120 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_1426ea120

// @f4 0x1426ea1d0
// BSTArray<BSScript::BoundScript::SimpleValue,BSScrapArrayAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1426ea1e0 {
struct Entry_1426ea1e0 {
    uint32_t kind;  // 00
    char pad04[4];
    void* a;        // 08
    void* b;        // 10
};
struct Vector_1426ea1e0 {
    char pad00[8];
    Entry_1426ea1e0* data;  // 08
};

// Constructs count entries (kind 0x10000, both pointers null) from position index.
void BSTArray_ConstructDefaultItems(Vector_1426ea1e0* vector, uint32_t index, uint32_t count)
{
    Entry_1426ea1e0* entry = vector->data + index;
    if (count) {
        size_t n = count;
        do {
            if (entry) {
                entry->kind = 0x10000;
                entry->b = 0;
                entry->a = 0;
            }
            ++entry;
        } while (--n);
    }
}
}   // namespace f4m_1426ea1e0

// @f4 0x1426ea210
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFix   bstscattertable.h:209
namespace f4m_1426ea220 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_3(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry(TargetObject* object, void* value, void* context, void** source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_3(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    object->unknown010 = value;
}
}   // namespace f4m_1426ea220

// @f4 0x1426ea260
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTS   bstscattertable.h:209
namespace f4m_1426ea270 {
uint64_t BSFixedString_ctor_3(uint64_t, uint64_t);
struct InterlockedWord4At0 {
    volatile long value;
};

void BSTScatterTableKernel_ConstructEntry_4(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        BSFixedString_ctor_3(arg1, arg3);
        const uint64_t value371 = *reinterpret_cast<const uint64_t*>(arg4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value371;
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg4);
        if (!(value441 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value441)->value);
        }
        const uint64_t value551 = *reinterpret_cast<const uint64_t*>(arg4 + 0x8);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value551;
        const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg4 + 0x8);
        if (!(value631 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value631)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg2;
    }
}
}   // namespace f4m_1426ea270

// @f4 0x1426ea2c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:209
namespace f4m_1426ea2d0 {
extern "C" void BSFixedString_ctor_3(void* self, const void* other);
extern "C" void BoundScript_SimpleValue_ctor(void* self, void* arg);

extern "C" void BSTScatterTableKernel_ConstructEntry_2(void* self, void* a2, void* a3, void* a4)
{
    if (self == nullptr)
        return;
    BSFixedString_ctor_3(self, a3);
    BoundScript_SimpleValue_ctor(reinterpret_cast<uint8_t*>(self) + 8, a4);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20) = a2;
}
}   // namespace f4m_1426ea2d0

// @f4 0x1426ea310
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTab   bstscattertable.h:209
namespace f4m_1426ea320 {
struct RefCounted_1426ea320
{
    long refCount;   
};

struct Source_1426ea320
{
    uint32_t kind;                   
    uint32_t unk04;                  
    RefCounted_1426ea320* ptr;       
};

struct Dest_1426ea320
{
    uint64_t unk00;                  
    uint32_t kind;                   
    uint32_t unk0c;                  
    RefCounted_1426ea320* ptr;       
    void* extra;                     
};

void BSTScatterTableKernel_ConstructEntry_3(Dest_1426ea320* dest, void* arg, uint64_t* srcA, Source_1426ea320* srcB)
{
    if (!dest)
        return;

    dest->unk00 = *srcA;
    dest->kind = srcB->kind;

    if (dest->kind == 1)
    {
        RefCounted_1426ea320** slot = &dest->ptr;
        if (slot != 0)
        {
            *slot = srcB->ptr;
            if (srcB->ptr != 0)
                _InterlockedIncrement(&srcB->ptr->refCount);
        }
    }
    else
    {
        dest->ptr = srcB->ptr;
    }

    dest->extra = arg;
}
}   // namespace f4m_1426ea320

// @f4 0x1426ea360
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscraphashmap.h:43
namespace f4m_1426ea370 {
void ScrapHeap_Deallocate(void*);

void BSTScatterTableScrapAllocator_Deallocate(void* apArg1)
{
    ScrapHeap_Deallocate(*(void**)apArg1);
}
}   // namespace f4m_1426ea370

// @f4 0x1426ea370
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscraphashmap.h:43
namespace f4m_1426ea380 {
void ScrapHeap_Deallocate(void*);

void BSTScatterTableScrapAllocator_Deallocate_2(void* apArg1)
{
    ScrapHeap_Deallocate(*(void**)apArg1);
}
}   // namespace f4m_1426ea380

// @f4 0x1426ea380
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFix   bstscattertable.h:211
namespace f4m_1426ea390 {
void BSTScatterTableDefaultKVStorage_dtor(void*);

class TESObjectREFR {
public:
    void ClearExtraDataList();
};

void TESObjectREFR::ClearExtraDataList()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    BSTScatterTableDefaultKVStorage_dtor(this);
}
}   // namespace f4m_1426ea390

// @f4 0x1426ea390
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTS   bstscattertable.h:211
namespace f4m_1426ea3a0 {
extern "C" {
    void BSScript_MergedBoundScript_dtor(void* param);
    void BSFixedString_dtor(void* self);
}

struct BSFixedStringTarget {
    uint64_t unk_field_0;
    uint64_t unk_field_8;
    uint64_t unk_field_10;
    uint64_t unk_field_18;
};

void BSTScatterTableKernel_DestructEntry(BSFixedStringTarget* self) {
    self->unk_field_18 = 0;

    void* arg_rcx = static_cast<void*>(reinterpret_cast<uint8_t*>(self) + 0x8);
    BSScript_MergedBoundScript_dtor(arg_rcx);

    BSFixedString_dtor(self);
}
}   // namespace f4m_1426ea3a0

// @f4 0x1426ea440
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFix   bstscattertable.h:301
namespace f4m_1426ea450 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1426ea450

// @f4 0x1426ea4f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixed   bstscattertable.h:1133
namespace f4m_1426ea500 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_op_assign(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_op_assign(destination, &found->value);
    return result;
}
}   // namespace f4m_1426ea500

// @f4 0x1426ea590
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:1133
namespace f4m_1426ea5a0 {
extern "C" void BSCRC32_GenerateCRC(void* out, void* data, uint32_t len);
extern "C" void BSTSmallSharedArray_op_assign(void* self, void* value);

struct Cls_1426ea5a0 {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08[0x8];
    void* unk10;
    uint8_t unk18[0x8];
    void* unk20;
};

struct Node_1426ea5a0 {
    void* key;
    uint8_t unk08[0x10];
    Node_1426ea5a0* next;
};

extern "C" bool BSTScatterTableBase_GetAtImpl_2(Cls_1426ea5a0* self, void** keyPtr, void* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyPtr, 0);
    Node_1426ea5a0* found = nullptr;
    void* table = self->unk20;
    if (table != nullptr) {
        uint32_t mask = self->unk04 - 1;
        Node_1426ea5a0* node = reinterpret_cast<Node_1426ea5a0*>(
            reinterpret_cast<uint8_t*>(table) + (static_cast<uint64_t>(mask & hash) << 5));
        if (node != nullptr && node->next != nullptr) {
            void* key = *keyPtr;
            do {
                if (node->key == key) {
                    found = node;
                    break;
                }
                node = node->next;
                if (node == nullptr) {
                    break;
                }
            } while (node != self->unk10);
        }
    }
    bool result = found != nullptr;
    if (result) {
        BSTSmallSharedArray_op_assign(out, reinterpret_cast<uint8_t*>(found) + 8);
    }
    return result;
}
}   // namespace f4m_1426ea5a0

// @f4 0x1426ea630
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFix   bstscattertable.h:236
namespace f4m_1426ea640 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1426ea640

// @f4 0x1426ea690
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTS   bstscattertable.h:236
namespace f4m_1426ea6a0 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_4(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_1426ea6a0

// @f4 0x1426ea6e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:236
namespace f4m_1426ea6f0 {
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x20];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_2(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_2(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1426ea6f0

// @f4 0x1426ea740
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTab   bstscattertable.h:236
namespace f4m_1426ea750 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_3(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_1426ea750

// @f4 0x1426ea790
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTS   bstscattertable.h:171
namespace f4m_1426ea7a0 {
// BSTScatterTableKernel_GetOccupied: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1426ea7a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1426ea7a0(const Entry_1426ea7a0* a_it, const Entry_1426ea7a0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1426ea7a0* BSTScatterTableKernel_GetOccupied(Entry_1426ea7a0* a_begin, Entry_1426ea7a0* a_end)
{
    while (IsEmpty_1426ea7a0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1426ea7a0

// @f4 0x1426ea7b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTab   bstscattertable.h:171
namespace f4m_1426ea7c0 {
// BSTScatterTableKernel_GetOccupied_2: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1426ea7c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1426ea7c0(const Entry_1426ea7c0* a_it, const Entry_1426ea7c0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1426ea7c0* BSTScatterTableKernel_GetOccupied_2(Entry_1426ea7c0* a_begin, Entry_1426ea7c0* a_end)
{
    while (IsEmpty_1426ea7c0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1426ea7c0

// @f4 0x1426ea7d0
// BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>::GetPtr   bstsmartpointer.h:76
namespace f4m_1426ea7e0 {
struct Holder
{
    void* value;
};

void* BSTSmartPointer_GetPtr(const Holder* holder)
{
    return holder->value;
}
}   // namespace f4m_1426ea7e0

// @f4 0x1426ea7e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFix   bstscattertable.h:217
namespace f4m_1426ea7f0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1426ea7f0

// @f4 0x1426ea800
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFix   bstscattertable.h:215
namespace f4m_1426ea810 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1426ea810

// @f4 0x1426ea820
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTS   bstscattertable.h:217
namespace f4m_1426ea830 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_3(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_1426ea830

// @f4 0x1426ea840
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:217
namespace f4m_1426ea850 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_4(void* a1, uint64_t a2, uint32_t a3)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(a1) + 4);
    uint64_t masked = static_cast<uint64_t>(val - 1) & a3;
    uint64_t offset = masked + (masked * 4);
    return a2 + (offset * 8);
}
}   // namespace f4m_1426ea850

// @f4 0x1426ea860
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTab   bstscattertable.h:217
namespace f4m_1426ea870 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_5(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_1426ea870

// @f4 0x1426ea880
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTab   bstscattertable.h:215
namespace f4m_1426ea890 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_6(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_1426ea890

// @f4 0x1426ea8a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFix   bstscattertable.h:213
namespace f4m_1426ea8b0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1426ea8b0

// @f4 0x1426ea8b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTS   bstscattertable.h:213
namespace f4m_1426ea8c0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_2(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1426ea8c0

// @f4 0x1426ea8c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:213
namespace f4m_1426ea8d0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_3(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1426ea8d0

// @f4 0x1426ea8d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTab   bstscattertable.h:213
namespace f4m_1426ea8e0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_4(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1426ea8e0

// @f4 0x1426ea8e0
// BSTArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1426ea8f0 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1426ea8f0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1426ea8f0::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1426ea8f0

// @f4 0x1426ea920
// BSTArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_1426ea930 {
struct AttenIndexArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct AttenIndexPair
{
    uint32_t uiIndex;
    float fVolume;
};

struct ScrapFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* allocator;
};

extern "C" {
extern const unsigned char DAT_142c49db8[];
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, ScrapFunctor* functor, uint32_t count, uint32_t elemSize);
}

// BSTArray<AttenIndexPair,BSScrapArrayAllocator>::InitialSetup  // src: PDB 1.10.155
bool AttenIndexArrayInitialSetup_1426ea930(AttenIndexArray* this_, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    this_->base.size = 0;
    uint32_t initial = aiInitialSize;
    if (aiReserveSize > aiInitialSize)
        aiInitialSize = aiReserveSize;

    ScrapFunctor functor;
    functor.allocator = &this_->allocator;
    functor.vftable = DAT_142c49db8;

    bool result = BSTArrayBase_InitialReserve(&this_->base, &functor, aiInitialSize, sizeof(AttenIndexPair));
    if (result && initial != 0)
    {
        uint64_t* pBuffer = (uint64_t*)this_->allocator.data;
        for (uint64_t i = initial; i != 0; --i)
        {
            if (pBuffer != nullptr)
                *pBuffer = 0;
            ++pBuffer;
        }
        this_->base.size = initial;
    }
    return result;
}
}   // namespace f4m_1426ea930

// @f4 0x1426eaa20
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFix   bstscattertable.h:148
namespace f4m_1426eaa30 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_1426eaa30

// @f4 0x1426eaa30
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTS   bstscattertable.h:148
namespace f4m_1426eaa40 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1426eaa40

// @f4 0x1426eaa40
// BSTObjectArena<unsigned __int64,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_1426eaa50 {
void* BSTObjectArena_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1426eaa50

// @f4 0x1426eaa50
// BSTObjectArena<unsigned __int64,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_1426eaa60 {
void* BSTObjectArena_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1426eaa60

// @f4 0x1426eaa60
// BSScript::`anonymous namespace'::ScriptIsDeletedFunctor::QDeleted   bsscriptobjectbindpolicy.cpp:97
namespace f4m_1426eaa70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int BSScript_ScriptIsDeletedFunctor_QDeleted(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1426eaa70

// @f4 0x1426eaa70
// BSScript::BoundScript::QDiffType   bsscriptboundscript.h:155
namespace f4m_1426eaa80 {
struct Object_1426eaa80 {
    char pad00[0x10];
    int32_t mode : 3;  // 10
};

// Returns the signed 3-bit field at +0x10.
int32_t BSScript_BoundScript_QDiffType(Object_1426eaa80* object)
{
    return object->mode;
}
}   // namespace f4m_1426eaa80

// @f4 0x1426eaa80
// BSTObjectArena<unsigned __int64,BSTObjectArenaScrapAlloc,32>::QEmpty   bstobjectarena.h:157
namespace f4m_1426eaa90 {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty()
{
    return flags == 0;
}
}   // namespace f4m_1426eaa90

// @f4 0x1426eaa90
// BSScript::ObjBindPolicyInternal::FindBoundObjectOnChildFunctor::QFound   bsscriptobjectbindpolicy.cpp:426
namespace f4m_1426eaaa0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int ObjBindPolicyInternal_FindBoundObjectOnChildFunctor_QFound(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1426eaaa0

// @f4 0x1426eaaa0
// BSScript::ObjBindPolicyInternal::FindBoundObjectOnParentFunctor::QFound   bsscriptobjectbindpolicy.cpp:388
namespace f4m_1426eaab0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int ObjBindPolicyInternal_FindBoundObjectOnParentFunctor_QFound(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1426eaab0

// @f4 0x1426eaab0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >::QKey   bstscattertable.h:1615
namespace f4m_1426eaac0 {
// Returns the object it is handed unchanged.
void* BSTScatterTableDefaultKVStorage_QKey(void* object)
{
    return object;
}
}   // namespace f4m_1426eaac0

// @f4 0x1426eaac0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::MergedBoundScript>::QKey   bstscattertable.h:1615
namespace f4m_1426eaad0 {
// Returns the object it is handed unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_2(void* object)
{
    return object;
}
}   // namespace f4m_1426eaad0

// @f4 0x1426eaad0
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1426eaae0 {
// Returns the object it is handed unchanged.
void* BSTScatterTableEntry_QKey(void* object)
{
    return object;
}
}   // namespace f4m_1426eaae0

// @f4 0x1426eaae0
// BSTScatterTableEntry<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1426eaaf0 {
// Returns the object it is handed unchanged.
void* BSTScatterTableEntry_QKey_2(void* object)
{
    return object;
}
}   // namespace f4m_1426eaaf0

// @f4 0x1426eaaf0
// BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >::QPtr   bstsmallsharedarray.h:228
namespace f4m_1426eab00 {
void* BSTSmallSharedArray_QPtr(void* rcx)
{
    if (*(uint32_t*)rcx > 1) {
        return *(void**)((uintptr_t)rcx + 8);
    } else {
        return (void*)((uintptr_t)rcx + 8);
    }
}
}   // namespace f4m_1426eab00

// @f4 0x1426eab00
// BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >::QPtr   bstsmallsharedarray.h:235
namespace f4m_1426eab10 {
void* BSTSmallSharedArray_QPtr_2(void* rcx)
{
    if (*(uint32_t*)rcx > 1) {
        return *(void**)((uintptr_t)rcx + 8);
    } else {
        return (void*)((uintptr_t)rcx + 8);
    }
}
}   // namespace f4m_1426eab10

// @f4 0x1426eab10
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScrapScatterTable<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BS   bsthashmap.h:309
namespace f4m_1426eab20 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1426eab20

// @f4 0x1426eab20
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::MergedBoundScript,BSTDefaultScrapScatterTable<BSFixedString,BSScript::MergedBoundScript> > >::QSize   bsthashmap.h:309
namespace f4m_1426eab30 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_2(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1426eab30

// @f4 0x1426eab30
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTDefaultScrapScatterTable<BSFixedString,BSScript::BoundScript::SimpleValue> > >::QSize   bsthashmap.h:309
namespace f4m_1426eab40 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_3(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1426eab40

// @f4 0x1426eab40
// BSTObjectArena<unsigned __int64,BSTObjectArenaScrapAlloc,32>::QSize   bstobjectarena.h:154
namespace f4m_1426eab50 {
// An object with a dword field at 0x38.
struct DwordOwner
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    uint32_t unk38;   // 0x38
};

// Reads the dword at 0x38.
uint32_t BSTObjectArena_QSize(DwordOwner* owner)
{
    return owner->unk38;
}
}   // namespace f4m_1426eab50

// @f4 0x1426eab50
// BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >::QSize   bstsmallsharedarray.h:152
namespace f4m_1426eab60 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1426eab60 {
    int value;
};

// Returns the object's value field.
int BSTSmallSharedArray_QSize(Owner_1426eab60* self) { return self->value; }
}   // namespace f4m_1426eab60

// @f4 0x1426eab60
// BSScript::ObjBindPolicyInternal::CalculateAttachmentSizeFunctor::QSize   bsscriptobjectbindpolicy.cpp:270
namespace f4m_1426eab70 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1426eab70 {
    int value;
};

// Returns the object's value field.
int ObjBindPolicyInternal_CalculateAttachmentSizeFunctor_QSize(Owner_1426eab70* self) { return self->value; }
}   // namespace f4m_1426eab70

// @f4 0x1426eab70
// BSScript::ObjBindPolicyInternal::CalculatePropertySizeFunctor::QSize   bsscriptobjectbindpolicy.cpp:152
namespace f4m_1426eab80 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1426eab80 {
    int value;
};

// Returns the object's value field.
int ObjBindPolicyInternal_CalculatePropertySizeFunctor_QSize(Owner_1426eab80* self) { return self->value; }
}   // namespace f4m_1426eab80

// @f4 0x1426eab80
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixed   bstscattertable.h:1243
namespace f4m_1426eab90 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8_1426eab90(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace f4m_1426eab90

// @f4 0x1426eab90
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTSca   bstscattertable.h:1243
namespace f4m_1426eaba0 {
struct Object_1426eaba0
{
    uint32_t BSTScatterTableBase_QSizeImpl() const;

    uint8_t unk00[0x4];
    uint32_t total; // 0x04
    uint32_t used; // 0x08
};

// The difference of the two counts.
uint32_t Object_1426eaba0::BSTScatterTableBase_QSizeImpl() const
{
    return total - used;
}
}   // namespace f4m_1426eaba0

// @f4 0x1426eaba0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator   bstscattertable.h:1243
namespace f4m_1426eabb0 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8_1426eabb0(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace f4m_1426eabb0

// @f4 0x1426eabb0
// BSScript::ObjBindPolicyInternal::WritePropertyFunctor::QSuccess   bsscriptobjectbindpolicy.cpp:298
namespace f4m_1426eabc0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int ObjBindPolicyInternal_WritePropertyFunctor_QSuccess(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1426eabc0

// @f4 0x1426eabc0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFix   bstscattertable.h:163
namespace f4m_1426eabd0 {
extern char DAT_1438bced0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_1438bced0;
}
}   // namespace f4m_1426eabd0

// @f4 0x1426eabd0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTS   bstscattertable.h:163
namespace f4m_1426eabe0 {
extern char DAT_1438bced4;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_2() const
{
    return &DAT_1438bced4;
}
}   // namespace f4m_1426eabe0

// @f4 0x1426eabe0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >::QValue   bstscattertable.h:1616
namespace f4m_1426eabf0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1426eabf0

// @f4 0x1426eabf0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::MergedBoundScript>::QValue   bstscattertable.h:1616
namespace f4m_1426eac00 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1426eac00

// @f4 0x1426eac00
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1426eac10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1426eac10

// @f4 0x1426eac10
// BSTScatterTableEntry<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1426eac20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1426eac20

// @f4 0x1426eac20
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixed   bstscattertable.h:916
namespace f4m_1426eac30 {
// Doubles the entry array of a scatter table (8 entries the first time) and inserts the used entries of the old
// array again; its arrays come from a scrap heap.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

class ScrapHeap  // src: CommonLibF4 (RE/Bethesda/MemoryManager.h); a private stand-in
{
public:
    void* ScrapHeap_Allocate(uint64_t size, uint32_t alignment);  // ScrapHeap::Allocate (src: CommonLibF4 id 1085394)
    void ScrapHeap_Deallocate(void* block);                          // ScrapHeap::Deallocate (src: CommonLibF4 id 923307)
};

// A BSTScatterTable on a scrap heap (field names after CommonLibF4); a private stand-in until include/ has it.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    void BSTScatterTableKernel_SetAt_5(Entry* table, uint32_t hash, const Entry& item);  // inserts a key and value
    void BSTScatterTableBase_Rehash();

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;
    ScrapHeap* allocator;
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_Rehash()
{
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    Entry* newEntries = static_cast<Entry*>(allocator->ScrapHeap_Allocate(newCapacity * sizeof(Entry), 16));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries)
    {
        Entry* entry = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count)
        {
            entry->next = 0;
            ++entry;
        }
    }

    if (oldEntries)
    {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        while (count--)
        {
            if (entry->next)
                BSTScatterTableKernel_SetAt_5(entries, HashKey(entry->key), *entry);
            ++entry;
        }
        allocator->ScrapHeap_Deallocate(oldEntries);
    }
}
}   // namespace f4m_1426eac30

// @f4 0x1426eacf0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTSca   bstscattertable.h:916
namespace f4m_1426ead00 {
struct HashEntry
{
    unsigned long long key;
    unsigned long long value[2];
    HashEntry* next;
};

void* ScrapHeap_Allocate(void* allocator, unsigned long long size, unsigned int alignment);
void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned long long key, unsigned int seed);

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    unsigned long long pad10;
    void* allocator;
    HashEntry* entries;

    void BSTScatterTableKernel_SetAt_6(HashEntry* table, unsigned int hash, HashEntry* entry);
    void BSTScatterTableBase_Rehash_2();
};

void HashTable::BSTScatterTableBase_Rehash_2()
{
    unsigned int oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    HashEntry* newEntries = (HashEntry*)ScrapHeap_Allocate(allocator, (unsigned long long)newCapacity * sizeof(HashEntry), 16);
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries) {
        for (unsigned int i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }

    if (oldEntries) {
        HashEntry* entry = oldEntries;
        while (oldCapacity) {
            --oldCapacity;
            if (entry->next) {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_6(entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(allocator, oldEntries);
    }
}
}   // namespace f4m_1426ead00

// @f4 0x1426eadc0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator   bstscattertable.h:916
namespace f4m_1426eadd0 {
struct Entry_1426eadd0 {
    uint64_t key;
    uint8_t pad_key[24];
    Entry_1426eadd0* next;
};

extern "C" Entry_1426eadd0* ScrapHeap_Allocate(void* alloc, size_t size, size_t align);
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
extern "C" void BSTScatterTableKernel_SetAt_7(void* table, Entry_1426eadd0* entries, uint32_t hash, Entry_1426eadd0* src);
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);

struct ScatterTable_1426eadd0 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry_1426eadd0* entries;
    void Rehash();
};

static inline Entry_1426eadd0* AllocEntries_1426eadd0(void* alloc, uint32_t n) {
    return ScrapHeap_Allocate(alloc, sizeof(Entry_1426eadd0) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable_1426eadd0::Rehash()
{
    uint32_t oldCap = capacity;
    Entry_1426eadd0* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry_1426eadd0* newEntries = AllocEntries_1426eadd0(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry_1426eadd0* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry_1426eadd0* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                BSCRC32_GenerateCRC(&h, cur->key, 0);
                BSTScatterTableKernel_SetAt_7(this, entries, h, cur);
            }
            ++cur;
        }
        ScrapHeap_Deallocate(alloc, oldEntries);
    }
}
}   // namespace f4m_1426eadd0

// @f4 0x1426eae90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:916
namespace f4m_1426eaea0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_1426eaea0
{
    unsigned __int64 key;
    void* value;
    void* value2;
    Entry_FUN_1426eaea0* next;
};

struct Table_FUN_1426eaea0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1426eaea0* entries;
};

void BSTScatterTableKernel_SetAt_8(Table_FUN_1426eaea0* table, Entry_FUN_1426eaea0* entries, unsigned int hash, Entry_FUN_1426eaea0* source);

void BSTScatterTableBase_Rehash_4(Table_FUN_1426eaea0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1426eaea0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1426eaea0* entries = (Entry_FUN_1426eaea0*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1426eaea0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_1426eaea0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_8(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1426eaea0

// @f4 0x1426eafa0
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTDefaultScatterTable<unsigned __int64,BSTSmallSharedArr   bsthashmap.h:238
namespace f4m_1426eafb0 {
struct UnkTable_1426eafb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1426eafb0
{
    uint64_t unk00;
    UnkTable_1426eafb0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_1426eafb0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_1426eafb0* owner, uint64_t* key)
{
    UnkTable_1426eafb0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1426eafb0

// @f4 0x1426eaff0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTab   bstscattertable.h:691
namespace f4m_1426eb000 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_1426eb000

// @f4 0x1426eb010
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTDefaultScatterTable<unsigned __int64,BSTSmallSharedArr   bsthashmap.h:228
namespace f4m_1426eb020 {
// CRC-32 of a 64-bit key, written through the first argument.
void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);

struct ScatterEntry1426eb020;

// Hash table keyed by a 64-bit value: capacity at +0x04, sentinel at +0x10, entries at +0x20.
struct ScatterTable1426eb020 {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    void* sentinel;
    void* unk18;
    ScatterEntry1426eb020* entries;

    // Removes the entry for the key, handing its value to the receiver first.
    bool BSTScatterTableKernel_ConditionalRemoveAt_2(ScatterEntry1426eb020* table, uint32_t hash, const uint64_t& key, void* const* receiver);
};

// Stand-in: the table sits at +0x08.
struct Stand1426eb020 {
    void* unk00;
    ScatterTable1426eb020 table;

    bool BSTHashMapBase_RemoveAt(const uint64_t& key, void* receiver);
};

bool Stand1426eb020::BSTHashMapBase_RemoveAt(const uint64_t& key, void* receiver)
{
    ScatterTable1426eb020& map = table;
    uint32_t crc;
    BSCRC32_GenerateCRC(crc, key, 0);
    void* target = receiver;
    return map.BSTScatterTableKernel_ConditionalRemoveAt_2(map.entries, crc, key, &target);
}
}   // namespace f4m_1426eb020

// @f4 0x1426eb070
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTab   bstscattertable.h:681
namespace f4m_1426eb080 {
void BSTScatterTableKernel_ConditionalRemoveAt_2(void* object, void* source, void* count, void* context, void*& value);

void BSTScatterTableKernel_RemoveAt(void* object, void* source, void* count, void* context, void* value)
{
    void* copy = value;
    BSTScatterTableKernel_ConditionalRemoveAt_2(object, source, count, context, copy);
}
}   // namespace f4m_1426eb080

// @f4 0x1426eb0a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:1150
namespace f4m_1426eb0b0 {
// BSTScatterTableBase_RemoveAtImpl: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1426eb0b0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_2(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value);
};

void Table_1426eb0b0::BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value)
{
	Table_1426eb0b0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_2(t->entries, hash, a_key, value);
}
}   // namespace f4m_1426eb0b0

// @f4 0x1426eb100
// BSTObjectArena<unsigned __int64,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1426eb110 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_1426eb110

// @f4 0x1426eb180
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:1159
namespace f4m_1426eb190 {
struct HashMap_1426eb190
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_1426eb190* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_1426eb190* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1426eb190

// @f4 0x1426eb1d0
// BSTObjectArena<unsigned __int64,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1426eb1e0 {
struct PoolBlock_1426eb1e0
{
    void* items[32];
    PoolBlock_1426eb1e0* next;
};

struct BlockPool_1426eb1e0
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_1426eb1e0** tailLink;
    PoolBlock_1426eb1e0* current;
    PoolBlock_1426eb1e0* freeList;
    void** cursor;
    PoolBlock_1426eb1e0* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_1426eb1e0* pool, size_t size);

void** BSTObjectArena_Reserve(BlockPool_1426eb1e0* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_1426eb1e0* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_1426eb1e0*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_1426eb1e0));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1426eb1e0

// @f4 0x1426eb2f0
// BSTArray<BSScript::MergedBoundScript,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1426eb300 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_1426eb300

// @f4 0x1426eb370
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFix   bstscattertable.h:370
namespace f4m_1426eb380 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1426eb380

// @f4 0x1426eb4c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTS   bstscattertable.h:370
namespace f4m_1426eb4d0 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_6(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_1426eb4d0

// @f4 0x1426eb660
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:370
namespace f4m_1426eb670 {
struct HashEntry
{
    uint64_t key;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts an entry into a chained scatter table, moving the resident entry when it is not in its home bucket.
bool BSTScatterTableKernel_SetAt_7(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1426eb670

// @f4 0x1426eb7b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTab   bstscattertable.h:370
namespace f4m_1426eb7c0 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_8(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_1426eb7c0

// @f4 0x1426eb950
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixed   bstscattertable.h:1077
namespace f4m_1426eb960 {
struct ScriptObject;
struct ScriptReference
{
    ScriptObject* object;
};
struct FixedString
{
    const char* text;
};
struct Entry
{
    FixedString name;
    ScriptReference value;
    Entry* next;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint32_t seed);

struct ScriptTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool BSTScatterTableKernel_SetAt(Entry* storage, uint32_t hash, const char* const& name,
                       const ScriptReference& value, bool* inserted);
    void BSTScatterTableBase_Rehash();
    void BSTScatterTableBase_SetAtImpl_5(const char* const& name, const ScriptReference& value);
};

void ScriptTable::BSTScatterTableBase_SetAtImpl_5(const char* const& name, const ScriptReference& value)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC(&hashValue, name, 0);
    const uint32_t hash = hashValue;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt(entries, hash, name, value, &inserted))
        BSTScatterTableBase_Rehash();
}
}   // namespace f4m_1426eb960

// @f4 0x1426eb9e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTSca   bstscattertable.h:1077
namespace f4m_1426eb9f0 {
struct HashMap_1426eb9f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_1426eb9f0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_1426eb9f0* map);

void BSTScatterTableBase_SetAtImpl_6(HashMap_1426eb9f0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_1426eb9f0

// @f4 0x1426eba70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::BoundScript::SimpleValue,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator   bstscattertable.h:1077
namespace f4m_1426eba80 {
struct HashMap_1426eba80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_1426eba80* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_3(HashMap_1426eba80* map);

void BSTScatterTableBase_SetAtImpl_7(HashMap_1426eba80* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_3(map);
}
}   // namespace f4m_1426eba80

// @f4 0x1426ebb00
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:1077
namespace f4m_1426ebb10 {
struct HashMap_1426ebb10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(HashMap_1426ebb10* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_4(HashMap_1426ebb10* map);

void BSTScatterTableBase_SetAtImpl_8(HashMap_1426ebb10* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_4(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_4(map);
}
}   // namespace f4m_1426ebb10

// @f4 0x1426ebbb0
// BSTArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_1426ebbc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
void __fastcall MemoryManager_UpdateInitState(char*, uint32_t*);
void __fastcall MemoryManager_Deallocate(void*, void*, bool);
void __fastcall BSScript_BoundScript_ClearProperties(void*);
void __fastcall BSFixedString_dtor(void*);
bool __fastcall BSScrapArrayAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSScrapArrayAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_DestructItems(void*, uint32_t, uint32_t);
}

struct RefObj {
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;
    __forceinline SmartPtr() : ptr(0) {}
    __forceinline ~SmartPtr() {
        RefObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                BSScript_BoundScript_ClearProperties(p);
                BSFixedString_dtor(reinterpret_cast<char*>(p) + 0x8);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(DAT_1438cc980, p, false);
            }
        }
    }
};

struct BSScrapArrayAllocator {
    void* scrapHeap;
    SmartPtr* data;
    uint32_t capacity;
    uint32_t pad;
};

struct SmartPtrArray : public BSScrapArrayAllocator {
    uint32_t size;

    __forceinline void ConstructItems(uint32_t start, uint32_t count) {
        SmartPtr* p = &data[start];
        if (count != 0) {
            size_t i = count;
            do {
                new (p) SmartPtr();
                ++p;
            } while (--i);
        }
    }

    __forceinline void Clear() {
        if (data) {
            SmartPtr* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~SmartPtr();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // src: // src: PC_PDB_2019 0x1426ebbc0
    bool SetSize(uint32_t newSize);
};

bool SmartPtrArray::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSScrapArrayAllocator_Allocate(this, newSize, sizeof(SmartPtr));
        } else {
            ok = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(SmartPtr));
        }
        if (ok) {
            ConstructItems(size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems(this, newSize, size - newSize);
    } else {
        ConstructItems(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_1426ebbc0

// @f4 0x1426ebd30
// BSTArray<BSScript::BoundScript::SimpleValue,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_1426ebd40 {
// 0x18-byte element with an out-of-line destructor body.
struct ScriptArrayEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;

    void BoundScript_SimpleValue_dtor();
};

struct ScriptEntryArray : BSScrapArrayAllocator {
    uint32_t size;

    void BSTArray_ConstructDefaultItems(uint32_t index, uint32_t count);
    void BSTArray_DestructItems_2(uint32_t index, uint32_t count);
    bool BSTArray_SetSize_2(uint32_t newSize);
};

// Resizes the array, constructing or destroying entries as needed.
bool ScriptEntryArray::BSTArray_SetSize_2(uint32_t newSize) {
    bool result = true;
    if (newSize == 0) {
        ScriptArrayEntry* items = static_cast<ScriptArrayEntry*>(data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items->BoundScript_SimpleValue_dtor();
                ++items;
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0)
            result = Allocate(newSize, sizeof(ScriptArrayEntry));
        else
            result = Reallocate(newSize, size, 0, 0, sizeof(ScriptArrayEntry));
        if (result)
            BSTArray_ConstructDefaultItems(size, newSize - size);
    } else if (newSize < size) {
        BSTArray_DestructItems_2(newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems(size, newSize - size);
    }
    if (result)
        size = newSize;
    return result;
}
}   // namespace f4m_1426ebd40

// @f4 0x1426ebe70
// BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::MergedBoundScript>::SetValue   bstscattertable.h:1617
namespace f4m_1426ebe80 {
extern "C" {
    void BSTSmartPointer_op_assign(void* param_rcx, void* param_rdx);
}

void BSTScatterTableDefaultKVStorage_SetValue(void* param_rcx, void* param_rdx) {
    void* rbx = (uint8_t*)param_rcx + 8;
    void* rdi = param_rdx;

    BSTSmartPointer_op_assign(rbx, rdi);

    BSTSmartPointer_op_assign((uint8_t*)rbx + 8, (uint8_t*)rdi + 8);
}
}   // namespace f4m_1426ebe80

// @f4 0x1426ebed0
// BSTScatterTableEntry<BSFixedString,BSScript::MergedBoundScript,BSTScatterTableDefaultKVStorage>::SetValue   bstscattertable.h:79
namespace f4m_1426ebee0 {
extern "C" {
    void BSTSmartPointer_op_assign(void* param_rcx, void* param_rdx);
}

void BSTScatterTableEntry_SetValue(void* param_rcx, void* param_rdx) {
    void* rbx = (uint8_t*)param_rcx + 8;
    void* rdi = param_rdx;

    BSTSmartPointer_op_assign(rbx, rdi);

    BSTSmartPointer_op_assign((uint8_t*)rbx + 8, (uint8_t*)rdi + 8);
}
}   // namespace f4m_1426ebee0
