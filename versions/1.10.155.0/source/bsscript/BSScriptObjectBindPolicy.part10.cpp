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
