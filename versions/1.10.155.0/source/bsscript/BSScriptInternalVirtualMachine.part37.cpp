#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <cstdint>
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <stdint.h>
#include "BSTArray.h"
#include <type_traits>
#include <stdlib.h>
#include <windows.h>
#include <emmintrin.h>
#include <memory>
#include <functional>
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include "BSTArray_inst.h"
#include <stddef.h>

// @f4 0x142730640
// BSScript::Internal::FunctionMessage::PreSave   bsscriptinternalvirtualmachine.cpp:1416
namespace f4m_142730650 {
void Internal_IFuncCallQuery_PreSave(void* apObject);

void Internal_FunctionMessage_PreSave(char* apThis)
{
	void* pObject = *reinterpret_cast<void**>(apThis + 0x10);
	if (pObject)
		Internal_IFuncCallQuery_PreSave(pObject);
}
}   // namespace f4m_142730650

// @f4 0x1427307d0
// BSScript::Internal::FunctionMessage::ReadMessage   bsscriptinternalvirtualmachine.cpp:1444
namespace f4m_1427307e0 {
// The save storage: slot 4 reads size bytes, returning 0 on success.
class Storage_1427307e0
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual int Read(uint32_t size, void* buffer);                     // 0x20
};

// Resolves saved ids (slot 18).
class Resolver_1427307e0
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17();
    virtual bool Resolve(uint32_t id, void* out);                     // 0x90
};

class Value_1427307e0
{
public:
    virtual ~Value_1427307e0();
    volatile long refCount;                                            // 0x08
};

struct Context_1427307e0;

bool Internal_IFuncCallQuery_ReadQuery(Storage_1427307e0* storage, Resolver_1427307e0* resolver, Context_1427307e0* context, bool* ok, Value_1427307e0** value);

struct SavedEntry_1427307e0
{
    uint32_t kind;                     // 0x00
    char pad04[4];
    char target[8];                    // 0x08
    Value_1427307e0* value;            // 0x10

    bool Internal_FunctionMessage_ReadMessage(Storage_1427307e0* storage, Resolver_1427307e0* resolver, Context_1427307e0* context, bool* ok);
};

// Loads the entry: a kind byte (0-2), the target id, and an optional value.
bool SavedEntry_1427307e0::Internal_FunctionMessage_ReadMessage(Storage_1427307e0* storage, Resolver_1427307e0* resolver, Context_1427307e0* context, bool* ok)
{
    uint8_t kind = 0;
    bool valid;
    uint8_t rawKind;
    if (storage->Read(1, &rawKind) == 0 && (kind = rawKind) < 3)
        valid = true;
    else
        valid = false;
    this->kind = kind;

    uint32_t id = 0;
    bool success;
    if (valid)
    {
        uint32_t rawID;
        if (storage->Read(4, &rawID) == 0)
        {
            id = rawID;
            success = true;
        }
        else
            success = false;
    }
    else
        success = false;
    *ok = resolver->Resolve(id, target) && *ok;

    if (success)
    {
        bool hasValue;
        if (storage->Read(1, &hasValue) == 0)
        {
            success = true;
            if (hasValue)
            {
                if (Internal_IFuncCallQuery_ReadQuery(storage, resolver, context, ok, &value) && value)
                    return success;
                return false;
            }
        }
        else
            success = false;
    }
    else
        success = false;
    Value_1427307e0* old = value;
    if (old)
    {
        value = 0;
        if (_InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return success;
}
}   // namespace f4m_1427307e0

// @f4 0x142730930
// BSScript::Internal::SuspendedStack::WriteStack   bsscriptinternalvirtualmachine.cpp:1476
namespace f4m_142730940 {
// The memory a stream writes into directly.
struct StreamBuffer {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;
};

// An output stream: writes go straight into its buffer when it has one, else through the stream's own routine.
// Results are error codes, 0 for success.
class Stream {
public:
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4();
    virtual int32_t WriteBytes(uint32_t size, const void* bytes);

    int32_t BSStorage_PrepareStreamBuffer(uint32_t size);

    // Writes one value.
    template <class Type>
    int32_t Write(Type value)
    {
        int32_t error;
        if (buffered && buffer) {
            error = BSStorage_PrepareStreamBuffer(sizeof(Type));
            if (error == 0) {
                StreamBuffer* target = buffer;
                *reinterpret_cast<Type*>(target->cursor) = value;
                target->cursor += sizeof(Type);
            }
        } else {
            error = WriteBytes(sizeof(Type), &value);
        }
        return error;
    }

    void* unk08;
    StreamBuffer* buffer;
    bool buffered;
};

struct Header {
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
    uint32_t id;
};

struct Child {
    bool Internal_IFuncCallQuery_WriteQuery(Stream* stream, void* context);
};

struct Node {
    bool Internal_SuspendedStack_WriteStack(Stream* stream, void* context);

    Header* header;
    Child* child;
};

// Saves the node: its header's id, a byte saying whether it has a child, and then the child itself. Returns false
// as soon as a write fails.
bool Node::Internal_SuspendedStack_WriteStack(Stream* stream, void* context)
{
    int32_t error = stream->Write<uint32_t>(header->id);
    uint8_t hasChild = child != 0;
    if (error == 0) {
        error = stream->Write<bool>(hasChild != 0);
        if (error == 0) {
            if (hasChild) {
                return child->Internal_IFuncCallQuery_WriteQuery(stream, context);
            }
            return true;
        }
    }
    return false;
}
}   // namespace f4m_142730940

// @f4 0x142730a40
// BSScript::Internal::SuspendedStack::ReadStack   bsscriptinternalvirtualmachine.cpp:1492
namespace f4m_142730a50 {
struct BSTSmartPointerIntrusiveRefCount;

// An intrusive smart pointer: the pointee keeps its count at +0x08 and deletes itself at zero.
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    void Reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            if (!_InterlockedDecrement(&pOld->iRefCount))
                delete pOld;
        }
    }

    T* pPtr;
};

// A save-game stream.
class BSStorage
{
public:
    enum ErrorCode
    {
        kSuccess = 0
    };

    virtual ~BSStorage();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual ErrorCode Read(unsigned __int64 auiSize, void* apBuffer) const;  // slot 4
};

namespace BSScript
{
class Stack
{
public:
    virtual ~Stack();

    long iRefCount;  // 0x08
};

class IVirtualMachine;

// Resolves saved ids back to live objects while a save loads.
class IVMSaveLoadInterface
{
public:
    virtual ~IVMSaveLoadInterface();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual bool GetStackByID(unsigned int auiStackID, BSTSmartPointer<Stack>& arspStack) const;  // slot 18
};

namespace Internal
{
class IFuncCallQuery
{
public:
    virtual ~IFuncCallQuery();

    static bool ReadQuery(const BSStorage& akStorage, const IVMSaveLoadInterface& akSaveLoadInterface, IVirtualMachine& arkVM,
                          bool& arbDataValid, BSTSmartPointer<IFuncCallQuery>& arspQuery);

    long iRefCount;  // 0x08
};

// A stack waiting on a function call, with the query that will resume it.
class SuspendedStack
{
public:
    bool ReadStack(const BSStorage& akStorage, const IVMSaveLoadInterface& akSaveLoadInterface, IVirtualMachine& arkVM, bool& arbDataValid);

    BSTSmartPointer<Stack> pStack;                    // 0x00
    BSTSmartPointer<IFuncCallQuery> pFuncCallQuery;   // 0x08
};

// src: PC_PDB_2019 0x142730a50
bool SuspendedStack::ReadStack(const BSStorage& akStorage, const IVMSaveLoadInterface& akSaveLoadInterface, IVirtualMachine& arkVM, bool& arbDataValid)
{
    unsigned int uiStackID;
    const BSStorage::ErrorCode eError = akStorage.Read(sizeof(uiStackID), &uiStackID);
    const unsigned int uiID = eError == BSStorage::kSuccess ? uiStackID : 0;
    bool bResult = eError == BSStorage::kSuccess;
    arbDataValid = akSaveLoadInterface.GetStackByID(uiID, pStack) && pStack.pPtr && arbDataValid;
    if (bResult)
    {
        bool bHasQuery;
        if (akStorage.Read(sizeof(bHasQuery), &bHasQuery) == BSStorage::kSuccess)
        {
            bResult = true;
            if (bHasQuery)
                return IFuncCallQuery::ReadQuery(akStorage, akSaveLoadInterface, arkVM, arbDataValid, pFuncCallQuery);
        }
        else
        {
            bResult = false;
        }
    }
    else
    {
        bResult = false;
    }
    pFuncCallQuery.Reset();
    return bResult;
}
}
}
}   // namespace f4m_142730a50

// @f4 0x142731660
// BSScript::Internal::VirtualMachine::Initialize   bsscriptinternalvirtualmachine.cpp:1573
namespace f4m_142731670 {
struct Object_142731670 {
    char pad00[0x82bd];
    bool dirty;  // 82BD
};

// Sets the flag at +0x82bd and answers true.
bool Internal_VirtualMachine_Initialize(Object_142731670* object)
{
    object->dirty = true;
    return true;
}
}   // namespace f4m_142731670

// @f4 0x142731670
// BSScript::Internal::VirtualMachine::Release   bsscriptinternalvirtualmachine.cpp:1583
namespace f4m_142731680 {
extern "C" void Internal_VirtualMachine_Release(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (p[0x82BD] != 0) {
        void** vtbl = *reinterpret_cast<void***>(p + 0x18);
        typedef void (*Fn)(void*);
        Fn fn = reinterpret_cast<Fn>(vtbl[7]);
        fn(p + 0x18);
        uint8_t* a = *reinterpret_cast<uint8_t**>(p + 0x98);
        *reinterpret_cast<uint64_t*>(a + 8) = 0;
        uint8_t* b = *reinterpret_cast<uint8_t**>(p + 0x98);
        *reinterpret_cast<uint64_t*>(b + 0x10) = 0;
        *reinterpret_cast<uint64_t*>(p + 0xD0) = 0;
        p[0x82BD] = 0;
    }
}
}   // namespace f4m_142731680

// @f4 0x142731740
// BSScript::Internal::VirtualMachine::SetLinkedCallback   bsscriptinternalvirtualmachine.cpp:1607
namespace f4m_142731750 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_142731750 {
    uint8_t unk00[0xc0];
    BSSpinLock lock;
    uint8_t unkc8[0x20];
    void* ptr_e8;
};

void Internal_VirtualMachine_SetLinkedCallback(Obj_142731750* self, void* val) {
    LockGuard guard(&self->lock);
    self->ptr_e8 = val;
}
}   // namespace f4m_142731750

// @f4 0x142732070
// BSScript::Internal::VirtualMachine::SetOverstressed   bsscriptinternalvirtualmachine.cpp:1810
namespace f4m_142732080 {
struct Obj {
    char m_pad_0x0[0x82bc];
    unsigned char m_value;
};

void Internal_VirtualMachine_SetOverstressed(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_142732080

// @f4 0x142732080
// BSScript::Internal::VirtualMachine::IsCompletelyFrozen   bsscriptinternalvirtualmachine.cpp:1817
namespace f4m_142732090 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_142732090 {
    uint8_t unk00[0xbdc4];
    BSSpinLock lock;
    uint8_t unk_bdcc[0x28];
    int32_t state;
};

bool Internal_VirtualMachine_IsCompletelyFrozen(Obj_142732090* self) {
    LockGuard guard(&self->lock);
    return self->state == 2;
}
}   // namespace f4m_142732090

// @f4 0x142732390
// BSScript::Internal::VirtualMachine::GetScriptObjectType   bsscriptinternalvirtualmachine.cpp:1855
namespace f4m_1427323a0 {
// src: PC_PDB_2019 0x1427323a0

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    uint32_t refCount;
};

struct ObjectTypePtr {
    ObjectTypeInfo* ptr;
    void Reset() {
        if (ptr) {
            ObjectTypeInfo* old = ptr;
            ptr = nullptr;
            if (_InterlockedExchangeAdd(reinterpret_cast<long*>(&old->refCount), -1) - 1 == 0) {
                typedef void (*DtorFn)(ObjectTypeInfo*, int);
                void** vtbl = *reinterpret_cast<void***>(old);
                reinterpret_cast<DtorFn>(vtbl[0])(old, 1);
            }
        }
    }
};

struct BSFixedString;

extern "C" {
    void BSFixedString_ctor(BSFixedString* a_str);
    void BSFixedString_op_assign(BSFixedString* a_dst, const BSFixedString* a_src);
    void BSFixedString_dtor(BSFixedString* a_str);
    void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
    void Internal_VirtualMachine_GetObjectTypeImpl(void* a_vm, BSFixedString* a_name, ObjectTypePtr* a_out);
}

struct BSFixedString {
    const char* data;
    BSFixedString() { BSFixedString_ctor(this); }
    ~BSFixedString() { BSFixedString_dtor(this); }
    BSFixedString& operator=(const BSFixedString& a_rhs) {
        BSFixedString_op_assign(this, &a_rhs);
        return *this;
    }
};

struct TypeMapEntry {
    uint32_t key;
    uint32_t unk04;
    BSFixedString val;
    TypeMapEntry* next;
};

struct TypeMap {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TypeMapEntry* sentinel;
    uint64_t unk18;
    TypeMapEntry* entries;

    bool Find(uint32_t a_key, BSFixedString& a_out) const {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, a_key, 0);
        TypeMapEntry* entries = this->entries;
        TypeMapEntry* found = nullptr;
        if (entries) {
            TypeMapEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == a_key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool ok = (found != nullptr);
        if (ok) {
            a_out = found->val;
        }
        return ok;
    }
};

struct VirtualMachine {
    uint64_t unk00[0xC0 / 8];
    BSSpinLock m_lock;
    uint64_t unkC8[(0x1D0 - 0xC8) / 8];
    TypeMap typeMap;

    bool GetScriptObjectType(uint32_t a_id, ObjectTypePtr& a_out);
};

bool VirtualMachine::GetScriptObjectType(uint32_t a_id, ObjectTypePtr& a_out) {
    a_out.Reset();
    LockGuard guard(&m_lock);
    BSFixedString name;
    if (typeMap.Find(a_id, name)) {
        Internal_VirtualMachine_GetObjectTypeImpl(this, &name, &a_out);
    }
    return a_out.ptr != nullptr;
}
}   // namespace f4m_1427323a0

// @f4 0x1427328a0
// BSScript::Internal::VirtualMachine::GetTypeIDForScriptObject   bsscriptinternalvirtualmachine.cpp:1909
namespace f4m_1427328b0 {
extern "C" unsigned tls_index;                // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;  // thread-local marker at .tls + 0x9c0

// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

// BSTScatterTableBase::GetAtImpl  // src: reasoned
extern bool BSTScatterTableBase_GetAtImpl(void* apTable, void* apKey, unsigned int* outValue);

// src: PDB 1.10.155
struct BSScript_Internal_VirtualMachine
{
    char pad0[0xc0];
    BSSpinLock kTypeInfoLock;         // 0xc0
    char padC8[0x138];
    void* kObjectTypeToTypeID;        // 0x200 (BSTDefaultScatterTable<BSFixedString,unsigned int>)
};

// Saves the thread-local marker on entry; the caller restores it when done.
struct GuardHolder
{
    int saved;
    GuardHolder() : saved(etMemContextS) { etMemContextS = 18; }
};

// Holds the type info spin lock.
struct LockHolder
{
    BSSpinLock* lock;
    LockHolder(BSScript_Internal_VirtualMachine* apVM) : lock(&apVM->kTypeInfoLock) {}
};

// BSScript::Internal::VirtualMachine::GetTypeIDForScriptObject  // src: PDB 1.10.155
bool Internal_VirtualMachine_GetTypeIDForScriptObject(
    BSScript_Internal_VirtualMachine* apVM,
    void* asObjectTypeName,
    unsigned int* auiTypeID)
{
    GuardHolder guard;
    LockHolder holder(apVM);

    BSSpinLock_Lock(holder.lock, nullptr);

    bool result = BSTScatterTableBase_GetAtImpl(&apVM->kObjectTypeToTypeID, asObjectTypeName, auiTypeID);

    if (holder.lock != nullptr)
    {
        holder.lock->Unlock();
    }

    etMemContextS = guard.saved;
    return result;
}
}   // namespace f4m_1427328b0

// @f4 0x142732960
// BSScript::Internal::VirtualMachine::GetScriptObjectsWithATypeID   bsscriptinternalvirtualmachine.cpp:1918
namespace f4m_142732970 {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

// One slot of the type map: the object type's name, its id, and the chain pointer (null when the slot is empty).
struct TypeMapEntry
{
    BSFixedString key;        // 0x00
    uint32_t uiTypeID;        // 0x08
    uint32_t uiUnused;        // 0x0c
    TypeMapEntry* pNext;      // 0x10
};

// The id-to-name scatter table of the virtual machine.  src: PDB 1.10.155 (uiSize, uiFree, pTable)
struct TypeMap
{
    char pad00[0x0c];
    uint32_t uiSize;          // 0x0c
    uint32_t uiFree;          // 0x10
    char pad14[0x14];
    TypeMapEntry* pTable;     // 0x28
};

// The engine's scrap-heap array of interned strings.  src: PC_PDB_2019 (layout: the allocator, then the element count)
template <class T>
class BSScrapArray
{
public:
    BSScrapArrayAllocator kAllocator;   // 0x00 (heap, data, capacity)
    uint32_t uiSize;                    // 0x18
};

// BSTArray<BSFixedString,BSScrapArrayAllocator>::SetSize  // src: PDB 1.10.155
extern bool BSTArray_SetSize(BSScrapArray<BSFixedString>* apArray, uint32_t auiSize);

// BSFixedString::operator=  // src: PDB 1.10.155
extern void BSFixedString_op_assign(BSFixedString* apDest, const BSFixedString* apSource);

// Holds the type-info lock across the enumeration.
struct TypeInfoAccess
{
    BSSpinLock* lock;

    void Enter(BSSpinLock& target)
    {
        lock = &target;
        BSSpinLock_Lock(lock, nullptr);
    }

    void Leave()
    {
        if (lock != nullptr)
            lock->Unlock();
    }
};

// A slot is empty while its chain pointer is null.
static inline bool IsEmpty(const TypeMapEntry* cur, const TypeMapEntry* end)
{
    return cur < end && cur->pNext == 0;
}

namespace BSScript
{
namespace Internal
{
class VirtualMachine
{
public:
    // src: PC_PDB_2019 0x142732970
    virtual void GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString>& arkObjectTypeList) const;

private:
    char pad00[0xb8];
    mutable BSSpinLock kTypeInfoLock;   // 0x0c0
    char padC8[0x130];
    TypeMap kObjectTypeToTypeID;        // 0x1f8
};
}
}

void BSScript::Internal::VirtualMachine::GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString>& arkObjectTypeList) const
{
    TypeInfoAccess access;
    access.Enter(kTypeInfoLock);

    const TypeMap& rkMap = kObjectTypeToTypeID;
    BSTArray_SetSize(&arkObjectTypeList, rkMap.uiSize - rkMap.uiFree);

    uint32_t uiIndex = 0;
    const TypeMapEntry* pEntry = 0;
    const TypeMapEntry* pEnd = 0;
    const TypeMapEntry* pStop;
    if (rkMap.pTable != 0)
    {
        pEntry = rkMap.pTable;
        pEnd = rkMap.pTable + rkMap.uiSize;
        while (IsEmpty(pEntry, pEnd))
            ++pEntry;
    }
    if (rkMap.pTable != 0)
        pStop = rkMap.pTable + rkMap.uiSize;
    else
        pStop = 0;

    while (pEntry != pStop)
    {
        BSFixedString_op_assign(static_cast<BSFixedString*>(arkObjectTypeList.kAllocator.data) + uiIndex, &pEntry->key);
        ++uiIndex;
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
    }

    access.Leave();
}
}   // namespace f4m_142732970

// @f4 0x142732a80
// BSScript::Internal::VirtualMachine::GetParentNativeType   bsscriptinternalvirtualmachine.cpp:1932
namespace f4m_142732a90 {
struct AllocationContextScope_142732a90 {
    int32_t previous;                          

    void Enter(int32_t value) {
        previous = etMemContextS;
        etMemContextS = value;
    }
    ~AllocationContextScope_142732a90() { etMemContextS = previous; }
};

struct RefCounted_142732a90 {
    virtual void Dispose(uint32_t flags) = 0;  

    void AddRef() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void ReleaseRef() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0)
            Dispose(1);
    }
    uint32_t DecRefValue() { return _InterlockedDecrement(reinterpret_cast<long*>(&refCount)); }

    uint32_t refCount;                         
};

struct TypeInfo_142732a90 : RefCounted_142732a90 {
    uint64_t name;                             
    TypeInfo_142732a90* parent;                
};

template <class T>
struct SmartPtr_142732a90 {
    T* ptr;                                    

    SmartPtr_142732a90() : ptr(0) {}
    SmartPtr_142732a90(T* value) : ptr(value) { if (ptr) ptr->AddRef(); }
    ~SmartPtr_142732a90() {
        if (ptr && ptr->DecRefValue() == 0)
            ptr->Dispose(1);
    }
    void Reset() {
        T* old = ptr;
        if (old) {
            ptr = 0;
            old->ReleaseRef();
        }
    }
    const SmartPtr_142732a90& operator=(T* apRhs) {
        if (apRhs != ptr) {
            T* pOldPtr = ptr;
            if (apRhs)
                apRhs->AddRef();
            ptr = apRhs;
            if (pOldPtr)
                pOldPtr->ReleaseRef();
        }
        return *this;
    }
};

struct HashNode_142732a90 {
    uint64_t key;                              
    uint64_t unk08;                            
    HashNode_142732a90* next;                  
};

struct VirtualMachine_142732a90 {
    uint8_t unk00[0xc0];                       
    BSSpinLock lock;                           
    uint8_t unkc8[0x13c];                      
    uint32_t bucketCount;                      
    uint8_t unk208[8];                         
    HashNode_142732a90* sentinel;              
    uint8_t unk218[8];                         
    HashNode_142732a90* table;                 
};

bool Internal_VirtualMachine_GetObjectTypeImpl(VirtualMachine_142732a90* machine, const BSFixedString& name,
                   SmartPtr_142732a90<TypeInfo_142732a90>& result);
extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t& crc, uint64_t value, uint32_t initial);

bool Internal_VirtualMachine_GetParentNativeType(VirtualMachine_142732a90* machine, const BSFixedString& name,
                   SmartPtr_142732a90<TypeInfo_142732a90>& out)
{
    AllocationContextScope_142732a90 scope;
    scope.Enter(0x12);
    out = static_cast<TypeInfo_142732a90*>(0);

    SmartPtr_142732a90<TypeInfo_142732a90> foundType;
    bool found = false;
    BSAutoLock<BSSpinLock> guard(machine->lock);

    if (Internal_VirtualMachine_GetObjectTypeImpl(machine, name, foundType))
    {
        SmartPtr_142732a90<TypeInfo_142732a90> parent(foundType.ptr->parent);
        if (parent.ptr)
        {
            while (parent.ptr)
            {
                if (found)
                    break;

                uint32_t crc;
                BSCRC32_GenerateCRC_2(crc, parent.ptr->name, 0);

                HashNode_142732a90* node = 0;
                HashNode_142732a90* table = machine->table;
                if (table)
                {
                    uint64_t index = (uint64_t)(machine->bucketCount - 1) & (uint64_t)crc;
                    HashNode_142732a90* bucket = &table[index];
                    if (bucket && bucket->next)
                    {
                        uint64_t wanted = parent.ptr->name;
                        while (true)
                        {
                            if (bucket->key == wanted)
                            {
                                node = bucket;
                                break;
                            }
                            bucket = bucket->next;
                            if (!bucket)
                                break;
                            if (bucket != machine->sentinel)
                                continue;
                            break;
                        }
                    }
                }
                found = (node != 0);

                if (found)
                {
                    TypeInfo_142732a90* oldResult = out.ptr;
                    if (parent.ptr != oldResult)
                    {
                        parent.ptr->AddRef();
                        out.ptr = parent.ptr;
                        if (oldResult)
                            oldResult->ReleaseRef();
                    }
                }
                else
                {
                    TypeInfo_142732a90* next = parent.ptr->parent;
                    if (next != parent.ptr)
                    {
                        TypeInfo_142732a90* old = parent.ptr;
                        parent.ptr = next;
                        if (next)
                            next->AddRef();
                        if (old)
                            old->ReleaseRef();
                    }
                }
            }
        }
    }
    return found;
}

}
}   // namespace f4m_142732a90

// @f4 0x142732c80
// BSScript::Internal::VirtualMachine::TypeIsValid   bsscriptinternalvirtualmachine.cpp:1961
namespace f4m_142732c90 {
struct BSFixedString;

struct BSScriptObjectTypeInfo
{
    virtual ~BSScriptObjectTypeInfo();
    volatile long refCount;
    uint8_t pad0C[0x40 - 0x0C];
    uint32_t flags;
};

namespace BSScript
{
namespace Internal
{
class VirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual bool FindObjectType(BSFixedString const& name, BSScriptObjectTypeInfo** out);
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual bool TypeIsValid(BSFixedString const& asObjectTypeName);
};
}
}

// src: PC_PDB_2019 0x142732c90
bool BSScript::Internal::VirtualMachine::TypeIsValid(BSFixedString const& asObjectTypeName)
{
    BSScriptObjectTypeInfo* pobjType = nullptr;
    bool result;
    if (FindObjectType(asObjectTypeName, &pobjType) && pobjType != nullptr &&
        (pobjType->flags & 3u) == 3u) {
        result = true;
    } else {
        result = false;
    }
    BSScriptObjectTypeInfo* released = pobjType;
    if (released != nullptr && _InterlockedDecrement(&released->refCount) == 0) {
        void** vtable = *(void***)released;
        void (*destroy)(BSScriptObjectTypeInfo*, int) = (void (*)(BSScriptObjectTypeInfo*, int))vtable[0];
        destroy(released, 1);
    }
    return result;
}
}   // namespace f4m_142732c90

// @f4 0x142733040
// BSScript::Internal::VirtualMachine::GetScriptStructType   bsscriptinternalvirtualmachine.cpp:2009
namespace f4m_142733050 {
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Switches the thread's memory context for the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw(); // lock

// Holds a spin lock until the scope ends.
struct Locker_142733050
{
    Locker_142733050(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, NULL); }
    ~Locker_142733050()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

namespace BSScript
{
namespace Internal
{
// src: RTTI
class VirtualMachine
{
public:
    bool Internal_VirtualMachine_GetScriptStructType(void* a, void* b);
    bool Internal_VirtualMachine_GetStructTypeImpl(void* a, void* b) throw();

    uint8_t    unk00[0xC0];
    BSSpinLock lock; // 0xC0
};
}
}

// Virtual slot 19: runs the request in memory context 0x12 under the machine's lock.
bool BSScript::Internal::VirtualMachine::Internal_VirtualMachine_GetScriptStructType(void* a, void* b)
{
    MemoryContextScope context(0x12);
    Locker_142733050 locker(&lock);
    return Internal_VirtualMachine_GetStructTypeImpl(a, b);
}
}   // namespace f4m_142733050

// @f4 0x1427333a0
// BSScript::Internal::VirtualMachine::CreateObject   bsscriptinternalvirtualmachine.cpp:2057
namespace f4m_1427333b0 {
class Handler_1427333b0 {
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
    virtual bool Accept(void* item, void* reserved, void* value);  // slot 9
};
struct Object_1427333b0 {
    char pad00[0x10];
    Handler_1427333b0 handler;  // 10
};
void Internal_VirtualMachine_CallOnInit(Object_1427333b0* object, void* value);

// Offers the item to the handler at +0x10 (slot 9); when accepted, records the value (Internal_VirtualMachine_CallOnInit).
bool Internal_VirtualMachine_CreateObject(Object_1427333b0* object, void* item, void* value)
{
    bool accepted = object->handler.Accept(item, 0, value);
    if (accepted) {
        Internal_VirtualMachine_CallOnInit(object, value);
    }
    return accepted;
}
}   // namespace f4m_1427333b0

// @f4 0x142733400
// BSScript::Internal::VirtualMachine::CreateObject   bsscriptinternalvirtualmachine.cpp:2071
namespace f4m_142733410 {
struct Inner {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual bool Check(void* ctx, uint32_t n);
    virtual bool Run(void* a, void* b, int c, bool d);
};

struct Info {
    uint8_t pad0[0xc];
    uint32_t hi;
    uint32_t lo;
};

struct RefObj {
    virtual void Destroy(int flag);
    uint32_t refCount;
    uint32_t padding;
    Inner inner;
};

bool Internal_VirtualMachine_CreateObject_2(RefObj* obj, void* unused, Info* info, void* arg)
{
    if (obj) {
        _InterlockedIncrement((long*)&obj->refCount);
    }
    bool result;
    Inner* in = &obj->inner;
    if (in->Check(unused, info->hi - info->lo) && in->Run(arg, info, 0, true)) {
        result = true;
    } else {
        result = false;
    }
    if (_InterlockedDecrement((long*)&obj->refCount) == 0) {
        obj->Destroy(1);
    }
    return result;
}
}   // namespace f4m_142733410

// @f4 0x1427337d0
// BSScript::Internal::VirtualMachine::CreateArray   bsscriptinternalvirtualmachine.cpp:2184
namespace f4m_1427337e0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_1427337e0
{
    explicit BSAutoLock_1427337e0(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_1427337e0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Variant_1427337e0
{
    union
    {
        uint64_t raw;
        uint32_t type;
    };
};

namespace BSScript
{
namespace Internal
{

// src: RTTI (class name)
class VirtualMachine
{
public:
    bool Internal_VirtualMachine_CreateArrayImpl(Variant_1427337e0* value, uint32_t arg, void* extra) throw();
    bool Internal_VirtualMachine_CreateArray(Variant_1427337e0* value, uint32_t arg, void* extra);

    char pad00[0xbe80];
    BSSpinLock lock;            // 0xbe80
};

// Virtual slot 25: normalizes the variant's type tag under the lock, then forwards it.
bool VirtualMachine::Internal_VirtualMachine_CreateArray(Variant_1427337e0* value, uint32_t arg, void* extra)
{
    BSAutoLock_1427337e0 guard(&lock);
    Variant_1427337e0 local;
    local.raw = value->raw;
    uint32_t type = local.type;
    if (type - 0xb <= 6 || (type >= 0x12 && (type & 1)))
    {
        if (type >= 0x12)
            local.raw &= ~1ULL;
        else
        {
            if (type - 0xb <= 6)
                type -= 10;
            local.type = type;
        }
    }
    return Internal_VirtualMachine_CreateArrayImpl(&local, arg, extra);
}

}
}
}   // namespace f4m_1427337e0

// @f4 0x142733af0
// BSScript::Internal::VirtualMachine::SetCallableFromTasklets   bsscriptinternalvirtualmachine.cpp:3249
namespace f4m_142733b00 {
class Object_142733b00 {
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
    virtual void* Call(void* a, void* none, void* b, bool flag);  // slot 28
};

// Forwards to slot 28 with a null second argument.
void* Internal_VirtualMachine_SetCallableFromTasklets(Object_142733b00* object, void* a, void* b, bool flag)
{
    return object->Call(a, 0, b, flag);
}
}   // namespace f4m_142733b00

// @f4 0x142734050
// BSScript::Internal::VirtualMachine::FindBoundObject   bsscriptinternalvirtualmachine.cpp:3335
namespace f4m_142734060 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_142734060 {
    uint8_t unk00[0xbdf8];
    BSSpinLock lock;
};

extern "C" bool Internal_VirtualMachine_FindBoundObjectImpl(Obj_142734060* self, void* a, void* b, uint8_t c, uint8_t e, void* d);

bool Internal_VirtualMachine_FindBoundObject(Obj_142734060* self, void* a, void* b, uint8_t c, void* d, uint8_t e) {
    LockGuard guard(&self->lock);
    return Internal_VirtualMachine_FindBoundObjectImpl(self, a, b, c, e, d);
}
}   // namespace f4m_142734060

// @f4 0x142734520
// BSScript::Internal::VirtualMachine::ResetAllBoundObjects   bsscriptinternalvirtualmachine.cpp:3397
namespace f4m_142734530 {
typedef unsigned __int64 u64;

extern void BSCRC32_GenerateCRC_2(unsigned &, u64, unsigned) throw();
namespace BSScript {
namespace Internal {
class VirtualMachine;
}
class ObjectTypeInfo {
public:
  virtual ~ObjectTypeInfo() throw();
  volatile long refCount;
  char typeData[0x34];
  unsigned eLinkedValid : 2;
  unsigned bConst : 1;
  void Release() throw() {
    if (!_InterlockedDecrement(&refCount))
      delete this;
  }
  bool IsConst() const { return bConst != 0; }
};
class Object {
public:
  void IncRef() throw();

private:
  unsigned header;
  ObjectTypeInfo *pType;
  void *sCurrentState;
  u64 pLockStructure;
  void BSScript_Object_LockForReset() throw();
  friend class Internal::VirtualMachine;
};
namespace Internal {
struct AttachedScript {
  u64 bits;
};
extern void *BSTSmartPointer_op_assign(void *, Object *) throw();
extern void *Internal_AttachedScript_scalar_deleting_destructor(void *, unsigned) throw();
struct Scripts {
  unsigned count;
  u64 slot;
  AttachedScript *single() { return reinterpret_cast<AttachedScript *>(&slot); }
  AttachedScript *multiple() const {
    return reinterpret_cast<AttachedScript *>(slot);
  }
  Scripts() : count(0) {}
  ~Scripts() throw() {
    if (count == 1)
      Internal_AttachedScript_scalar_deleting_destructor(&slot, 0);
  }
  AttachedScript &operator[](unsigned i) {
    return (count > 1 ? multiple() : single())[i];
  }
  __forceinline void AssignOut(const Scripts &o) throw() {
    if (o.count == 1) {
      if (count == 1) {
        u64 raw = o.slot;
        slot &= ~1ull;
        BSTSmartPointer_op_assign(&slot, reinterpret_cast<Object *>(raw & ~1ull));
        slot = raw;
        count = o.count;
        return;
      }
      Object *p = reinterpret_cast<Object *>(o.slot & ~1ull);
      slot = reinterpret_cast<u64>(p);
      if (p)
        p->IncRef();
    } else if (count == 1) {
      Internal_AttachedScript_scalar_deleting_destructor(&slot, 0);
    }
    slot = o.slot;
    count = o.count;
  }
};
struct Entry {
  u64 key;
  Scripts value;
  Entry *next;
};
struct ScriptMap {

  unsigned tableFlags, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  __forceinline Entry *Find(u64 key) {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline bool Get(u64 key, Scripts &out) throw() {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      out.AssignOut(e->value);
    return hit;
  }
};
extern void BSSpinLock_Lock(BSSpinLock *, const char *) throw();
template <class T> struct ScriptLockPolicy {
  static __forceinline void Lock(T &lock) throw() { BSSpinLock_Lock(&lock, 0); }
  static void Unlock(T &lock) throw() { lock.Unlock(); }
};
struct HandlePolicy {
  struct Methods {
    void *preceding[6];
    u64 (*EmptyHandle)(HandlePolicy *);
  } *methods;
};
struct ResetQueue {
  unsigned BSTArray_Add(Object *) throw();
};
class VirtualMachine {
public:
  char runtime[0x90 - sizeof(void *)];
  HandlePolicy &rkHandlePolicy;
  char stacks[0xbdf8 - 0x98];
  BSSpinLock kAttachedScriptsLock;
  void *mapPolicy;
  ScriptMap kAttachedScripts;
  char otherCollections[0xbea8 - 0xbe30];
  BSSpinLock kObjectResetLock;
  ResetQueue kObjectsAwaitingReset;
  virtual void ResetAllBoundObjects(u64 auiCObjHandle);
};
// src: PC_PDB_2019 0x142734530
void VirtualMachine::ResetAllBoundObjects(u64 auiCObjHandle) {
  if (auiCObjHandle == rkHandlePolicy.methods->EmptyHandle(&rkHandlePolicy))
    return;
  BSAutoLock<BSSpinLock, ScriptLockPolicy> resetLock(kObjectResetLock);
  BSAutoLock<BSSpinLock, ScriptLockPolicy> scriptsLock(kAttachedScriptsLock);
  Scripts kattached;
  if (kAttachedScripts.Get(auiCObjHandle, kattached)) {
    for (unsigned i = 0; i < kattached.count; ++i) {
      Object *object = reinterpret_cast<Object *>(kattached[i].bits & ~1ull);
      if (object && !(object->pLockStructure & 1)) {
        ObjectTypeInfo *type = object->pType;
        if (type) {
          _InterlockedIncrement(&type->refCount);
          if (!type->IsConst()) {
            object->BSScript_Object_LockForReset();
            kObjectsAwaitingReset.BSTArray_Add(object);
          }
          type->Release();
        }
      }
    }
  }
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_142734530

// @f4 0x142735420
// BSScript::Internal::VirtualMachine::GetVariableValue   bsscriptinternalvirtualmachine.cpp:3624
namespace f4m_142735430 {
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint64_t DAT_145a69258;
extern uint32_t DAT_145a69260;
extern uint8_t QNoneValue_2_destroy_noneVar;

union ZeroView_142735430 {
    uint64_t all;
    uint32_t low;
};
extern ZeroView_142735430 DAT_145a69250;

void atexit_f(void*);
void BSScript_Variable_Assign(void*, void*);
void* BSFixedString_QString(void*);
int BSScript_Object_DecRef(void*);
void BSScript_Object_dtor(void*);
void MemoryManager_UpdateInitState(void*, int*);
void MemoryManager_Deallocate(uint64_t*, void*, int);

struct Object_142735430 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unkA0() = 0;
    virtual void unkA8() = 0;
    virtual void unkB0() = 0;
    virtual void unkB8() = 0;
    virtual void unkC0() = 0;
    virtual void unkC8() = 0;
    virtual void unkD0() = 0;
    virtual void unkD8() = 0;
    virtual void unkE0() = 0;
    virtual void unkE8() = 0;
    virtual void unkF0() = 0;
    virtual bool findOrCreate_142735430(void*, void*, bool, void**, bool) = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual bool register_142735430(void**, uint32_t, void*) = 0;
};

bool Internal_VirtualMachine_GetVariableValue(Object_142735430* self, void* arg2, void* arg3, uint32_t arg4, void* arg5)
{
    uint32_t flags = DAT_145a69260;
    if ((flags & 1) == 0) {
        flags |= 1;
        DAT_145a69250.all = 0;
        DAT_145a69250.low = 0;
        DAT_145a69258 = 0;
        DAT_145a69260 = flags;
        atexit_f(&QNoneValue_2_destroy_noneVar);
    }

    BSScript_Variable_Assign(arg5, &DAT_145a69250);

    void* slotRaw = 0;
    void* intermediate = BSFixedString_QString(arg3);

    bool found = self->findOrCreate_142735430(arg2, intermediate, true, &slotRaw, false);
    void* slot = slotRaw;
    bool result = (found && slot != 0) ? self->register_142735430(&slotRaw, arg4, arg5) : false;
    slot = slotRaw;

    if (slot != 0 && BSScript_Object_DecRef(slot) == 0) {
        BSScript_Object_dtor(slot);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, slot, 0);
    }

    return result;
}
}   // namespace f4m_142735430

// @f4 0x142735560
// BSScript::Internal::VirtualMachine::GetVariableValue   bsscriptinternalvirtualmachine.cpp:3640
namespace f4m_142735570 {
// Interlocked reference counting, as used by the VM's objects.
extern "C" long _InterlockedIncrement(long volatile* value);
extern "C" long _InterlockedDecrement(long volatile* value);

// The C runtime's atexit; a one-time default value registers its destructor with it.
extern "C" int atexit_f(void (__cdecl* function)(void));

// Data and the exit callback that belong to that shared default value.
extern "C" char QNoneValue_2_destroy_noneVar;
extern "C" uint32_t DAT_145a69260;

// Number of value slots the object's script type declares.
extern "C" uint32_t BSScript_ObjectTypeInfo_GetVariableCount(void* object);

// A 16-byte script value: an 8-byte type tag and an 8-byte payload holding an
// object, an array, a number or a string.  src: reasoned name (BSScript value)
struct BSScriptVariable {
    union {
        uint64_t typeAndFlags;   // +0x00  the whole tag, padding included
        struct {
            uint32_t type;   // +0x00  value type plus flag bits
            uint32_t pad;    // +0x04
        };
    };
    void* value;   // +0x08  the payload

    // An unset value.
    BSScriptVariable() : typeAndFlags(0), value(0) { type = 0; }
};

// The process-wide empty value the VM hands out when a lookup fails.
extern "C" BSScriptVariable DAT_145a69250;

// Copies one script value, with the reference counting its type needs.
extern "C" void BSScript_Variable_Assign(BSScriptVariable* target, const BSScriptVariable* source);

// Header of a reference-counted VM object.  src: reasoned name (BSScript object)
struct BSScriptObject {
    void (__cdecl** vtable)(BSScriptObject*, int);   // +0x00  first slot deletes the object
    long refCount;                                   // +0x08
};

namespace BSScript {
namespace Internal {

// The script VM.  src: RTTI (BSScript::Internal::VirtualMachine)
class VirtualMachine {
public:
    bool Internal_VirtualMachine_GetVariableValue_2(BSScriptVariable** frame, uint32_t index, BSScriptVariable* result);
};

// Virtual function slot 37.  Copies the frame slot at `index` into `result`,
// or leaves `result` holding the shared empty value when the frame has no such
// slot.  The first frame slot holds the object the function runs on.  src: RTTI
bool VirtualMachine::Internal_VirtualMachine_GetVariableValue_2(BSScriptVariable** frame, uint32_t index, BSScriptVariable* result)
{
    // The shared empty value has a destructor, so it is built and registered
    // with the exit handler the first time any frame lookup needs it.
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.typeAndFlags = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        atexit_f(reinterpret_cast<void (__cdecl*)(void)>(&QNoneValue_2_destroy_noneVar));
    }

    BSScript_Variable_Assign(result, &DAT_145a69250);

    bool found = false;
    BSScriptVariable* self = *frame;
    if (self != 0) {
        bool isObject = ((self->type >> 2) & 1) != 0;
        if (isObject) {
            BSScriptObject* object = static_cast<BSScriptObject*>(self->value);
            if (object != 0) {
                _InterlockedIncrement(&object->refCount);
                if (index < BSScript_ObjectTypeInfo_GetVariableCount(object)) {
                    // The first three frame slots are the frame's own bookkeeping.
                    uint64_t slot = static_cast<uint64_t>(index) + 3;
                    BSScript_Variable_Assign(result, &(*frame)[slot]);
                    found = true;
                }
                if (_InterlockedDecrement(&object->refCount) == 0)
                    object->vtable[0](object, 1);
            }
        }
    }
    return found;
}

}  // namespace Internal
}  // namespace BSScript
}   // namespace f4m_142735570

// @f4 0x142736990
// BSScript::Internal::VirtualMachine::DispatchMethodCall   bsscriptinternalvirtualmachine.cpp:3891
namespace f4m_1427369a0 {
void* Internal_VirtualMachine_DispatchMethodCallImpl(void* a, void* b, void* c, void* d, void* e, bool flag);

// Calls Internal_VirtualMachine_DispatchMethodCallImpl with the flag clear.
void* Internal_VirtualMachine_DispatchMethodCall(void* a, void* b, void* c, void* d, void* e)
{
    return Internal_VirtualMachine_DispatchMethodCallImpl(a, b, c, d, e, false);
}
}   // namespace f4m_1427369a0

// @f4 0x142736dd0
// BSScript::Internal::VirtualMachine::IsWaitingOnLatent   bsscriptinternalvirtualmachine.cpp:3962
namespace f4m_142736de0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct RefObj_2736de0 {
    uint32_t refCount;
};

struct HashEntry_2736de0 {
    uint32_t key;
    uint32_t unk04;
    RefObj_2736de0* val;
    HashEntry_2736de0* next;
};

struct Obj_2736de0 {
    uint8_t unk00[0xbd58];
    BSSpinLock lock;
    uint8_t unkBD60[0xbd9c - 0xbd60];
    uint32_t cap;
    uint8_t unkBDA0[0xbda8 - 0xbda0];
    HashEntry_2736de0* sentinel;
    uint8_t unkBDB0[0xbdb8 - 0xbdb0];
    HashEntry_2736de0* entries;
};

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern "C" void __fastcall BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" void __fastcall BSScript_Stack_dtor(RefObj_2736de0* ref);
extern "C" void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* pState);
extern "C" void __fastcall MemoryManager_Deallocate(void* mgr, RefObj_2736de0* ref, uint32_t a3);

uint8_t __fastcall target_142736de0(Obj_2736de0* self, uint32_t key) {
    LockGuard guard(&self->lock);
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    HashEntry_2736de0* entries = self->entries;
    HashEntry_2736de0* match = 0;
    if (entries) {
        HashEntry_2736de0* e = &entries[hash & (self->cap - 1)];
        if (e && e->next) {
            do {
                if (e->key == key) {
                    match = e;
                    break;
                }
                e = e->next;
            } while (e && e != self->sentinel);
        }
    }
    bool found = (match != 0);
    if (found) {
        RefObj_2736de0* ref = match->val;
        if (ref) {
            _InterlockedIncrement(reinterpret_cast<long*>(&ref->refCount));
            if ((_InterlockedExchangeAdd(reinterpret_cast<long*>(&ref->refCount), -1) - 1) == 0) {
                BSScript_Stack_dtor(ref);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, ref, 0);
            }
        }
    }
    return found;
}
}   // namespace f4m_142736de0

// @f4 0x142737520
// BSScript::Internal::VirtualMachine::GetErrorLogger   bsscriptinternalvirtualmachine.cpp:4044
namespace f4m_142737530 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* Internal_VirtualMachine_GetErrorLogger(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142737530

// @f4 0x142737530
// BSScript::Internal::VirtualMachine::GetObjectHandlePolicy   bsscriptinternalvirtualmachine.cpp:4051
namespace f4m_142737540 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void* Internal_VirtualMachine_GetObjectHandlePolicy(Obj* self) { return self->m_value; }
}   // namespace f4m_142737540

// @f4 0x142737540
// BSScript::Internal::VirtualMachine::GetObjectHandlePolicy   bsscriptinternalvirtualmachine.cpp:4055
namespace f4m_142737550 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void* Internal_VirtualMachine_GetObjectHandlePolicy_2(Obj* self) { return self->m_value; }
}   // namespace f4m_142737550

// @f4 0x142737550
// BSScript::Internal::VirtualMachine::GetObjectBindPolicy   bsscriptinternalvirtualmachine.cpp:4062
namespace f4m_142737560 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* Internal_VirtualMachine_GetObjectBindPolicy(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142737560

// @f4 0x142737560
// BSScript::Internal::VirtualMachine::GetObjectBindPolicy   bsscriptinternalvirtualmachine.cpp:4066
namespace f4m_142737570 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* Internal_VirtualMachine_GetObjectBindPolicy_2(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142737570

// @f4 0x142737570
// BSScript::Internal::VirtualMachine::GetSavePatcherInterface   bsscriptinternalvirtualmachine.cpp:4073
namespace f4m_142737580 {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* Internal_VirtualMachine_GetSavePatcherInterface(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142737580

// @f4 0x142737580
// BSScript::Internal::VirtualMachine::RegisterForLogEvent   bsscriptinternalvirtualmachine.cpp:4080
namespace f4m_142737590 {
extern __declspec(thread) uint32_t etMemContextS;
struct Inner_142737590 {
    char pad00[8];
    char member[8];  // 08
};
struct Object_142737590 {
    char pad00[0x80];
    Inner_142737590* inner;  // 80
};
void BSTEventSource_RegisterSink(void* member, void* argument);

// Runs BSTEventSource_RegisterSink on the inner object's member at +8 in allocation context 0x12.
void Internal_VirtualMachine_RegisterForLogEvent(Object_142737590* object, void* argument)
{
    const uint32_t savedContext = etMemContextS;
    etMemContextS = 0x12;
    BSTEventSource_RegisterSink(object->inner->member, argument);
    etMemContextS = savedContext;
}
}   // namespace f4m_142737590

// @f4 0x1427375e0
// BSScript::Internal::VirtualMachine::UnregisterForLogEvent   bsscriptinternalvirtualmachine.cpp:4088
namespace f4m_1427375f0 {
extern __declspec(thread) uint32_t etMemContextS;
struct Inner_1427375f0 {
    char pad00[8];
    char member[8];  // 08
};
struct Object_1427375f0 {
    char pad00[0x80];
    Inner_1427375f0* inner;  // 80
};
void BSTEventSource_UnregisterSink(void* member, void* argument);

// Runs BSTEventSource_UnregisterSink on the inner object's member at +8 in allocation context 0x12.
void Internal_VirtualMachine_UnregisterForLogEvent(Object_1427375f0* object, void* argument)
{
    const uint32_t savedContext = etMemContextS;
    etMemContextS = 0x12;
    BSTEventSource_UnregisterSink(object->inner->member, argument);
    etMemContextS = savedContext;
}
}   // namespace f4m_1427375f0

// @f4 0x142737640
// BSScript::Internal::VirtualMachine::RegisterForStatsEvent   bsscriptinternalvirtualmachine.cpp:4096
namespace f4m_142737650 {
extern __declspec(thread) uint32_t etMemContextS;
struct Object_142737650 {
    char pad00[0x28];
    char member[8];  // 28
};
void BSTEventSource_RegisterSink_2(void* member, void* argument);

// Runs BSTEventSource_RegisterSink_2 on the member at +0x28 in allocation context 0x12.
void Internal_VirtualMachine_RegisterForStatsEvent(Object_142737650* object, void* argument)
{
    const uint32_t savedContext = etMemContextS;
    etMemContextS = 0x12;
    BSTEventSource_RegisterSink_2(object->member, argument);
    etMemContextS = savedContext;
}
}   // namespace f4m_142737650

// @f4 0x142737690
// BSScript::Internal::VirtualMachine::UnregisterForStatsEvent   bsscriptinternalvirtualmachine.cpp:4104
namespace f4m_1427376a0 {
struct ScriptTaskQueue;
struct ScriptTask;

extern __declspec(thread) int32_t etMemContextS;
void BSTEventSource_UnregisterSink_2(ScriptTaskQueue* queue, ScriptTask* task);

struct ScriptVirtualMachine
{
    ScriptTaskQueue* GetTaskQueue()
    {
        return reinterpret_cast<ScriptTaskQueue*>(reinterpret_cast<uint8_t*>(this) + 0x28);
    }
};

void Internal_VirtualMachine_UnregisterForStatsEvent(ScriptVirtualMachine* machine, ScriptTask* task)
{
    const int32_t previousContext = etMemContextS;
    etMemContextS = 0x12;
    BSTEventSource_UnregisterSink_2(machine->GetTaskQueue(), task);
    etMemContextS = previousContext;
}
}   // namespace f4m_1427376a0

// @f4 0x1427376e0
// BSScript::Internal::VirtualMachine::GetBoundHandle   bsscriptinternalvirtualmachine.cpp:4113
namespace f4m_1427376f0 {
// Object::GetHandle returns the bound handle for a script object. // src: PDB 1.10.155
extern "C" unsigned __int64 BSScript_Object_GetHandle(void* apObject);

// Smart pointer to a script object; pPtr is the owned object. // src: PDB 1.10.155
struct ObjectSmartPointer {
    void* pPtr;
};

// Error logger. The handle-lookup failure is the virtual at vtable slot 6.
struct ErrorLogger {
    virtual unsigned __int64 unused0() { return 0; }
    virtual unsigned __int64 unused1() { return 0; }
    virtual unsigned __int64 unused2() { return 0; }
    virtual unsigned __int64 unused3() { return 0; }
    virtual unsigned __int64 unused4() { return 0; }
    virtual unsigned __int64 unused5() { return 0; }
    virtual unsigned __int64 getErrorHandle() { return 0; }
};

// Virtual machine. rkErrorLogger is the error handler at offset 0x80. // src: PDB 1.10.155
struct VirtualMachine {
    char pad[0x80];
    ErrorLogger* rkErrorLogger;
};

unsigned __int64 Internal_VirtualMachine_GetBoundHandle(VirtualMachine* self, const ObjectSmartPointer* apObj)
{
    void* object = apObj->pPtr;
    if (object != nullptr)
        return BSScript_Object_GetHandle(object);
    return self->rkErrorLogger->getErrorHandle();
}
}   // namespace f4m_1427376f0

// @f4 0x142739d60
// BSScript::Internal::VirtualMachine::SaveGame   bsscriptinternalvirtualmachine.cpp:2333
namespace f4m_142739d70 {
// Papyrus virtual machine save: writes the save version, refreshes the object
// tables when needed, then saves each part of the machine state under its own
// spin lock. Returns false as soon as one part fails.

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

extern "C" const char DAT_14307df98[];
extern "C" const char DAT_14307dfd0[];

class BSFixedString {
public:
    ~BSFixedString() throw();
    void* data;
};

struct CachedString_FUN_141b41ca0 {
    CachedString_FUN_141b41ca0() throw();
    BSFixedString str;
};

class ErrorMessageCore_FUN_14270a120 {
public:
    ErrorMessageCore_FUN_14270a120() throw();
    virtual void Unk00();
};

class ErrorMessage_FUN_14270a140 : public ErrorMessageCore_FUN_14270a120 {
public:
    ~ErrorMessage_FUN_14270a140() throw();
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

struct SaveBuffer {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cur;                           // +0x10
};

class SaveStream;
int BSStorage_PrepareStreamBuffer(SaveStream* stream, uint32_t size) throw();
int BSStorage_Write(SaveStream* stream, uint32_t value) throw();

class SaveStream {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual int WriteBytes(uint32_t size, const void* data) throw();

    template <class T>
    int Write(const T* value)
    {
        int result;
        if (buffered && buffer) {
            result = BSStorage_PrepareStreamBuffer(this, sizeof(T));
            if (result == 0) {
                SaveBuffer* out = buffer;
                *(T*)out->cur = *value;
                out->cur += sizeof(T);
            }
        } else {
            result = WriteBytes(sizeof(T), value);
        }
        return result;
    }

    uint64_t unk08;
    SaveBuffer* buffer;                     // +0x10
    bool buffered;                          // +0x18
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();

static inline void UnlockSpin(BSSpinLock& lock)
{
    lock.Unlock();
}

static inline void LockSpin(BSSpinLock& lock)
{
    uint32_t thread = GetCurrentThreadId();
    if (lock.owningThread == thread) {
        _InterlockedIncrement((long*)&lock.lockCount);
    } else {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange((long*)&lock.lockCount, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        lock.owningThread = thread;
        _mm_mfence();
    }
}

struct SpinLockGuard {
    SpinLockGuard(BSSpinLock* a_lock) : lock(a_lock) { BSSpinLock_Lock(lock, 0); }
    ~SpinLockGuard()
    {
        if (lock)
            UnlockSpin(*lock);
    }
    BSSpinLock* lock;
};

struct SpinLockHolder {
    SpinLockHolder(BSSpinLock* a_lock) : lock(a_lock) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
            UnlockSpin(*lock);
    }
    BSSpinLock* lock;
};

class ErrorLogger {
public:
    void BSScript_ErrorLogger_PostCachedError(const ErrorMessage_FUN_14270a140& error, int severity) throw();
    void BSScript_ErrorLogger_PostError(const char* error, int severity) throw();
};

struct ObjectTableData {
    uint64_t unk00[7];
    uint32_t count;                         // +0x38
};

class IVMSaveLoadInterface;

struct ObjectTable {
    bool Internal_WritableStringTable_Write(SaveStream* stream) throw();
    ObjectTableData* data;
};

struct TypeReloader {
    bool Internal_WritableTypeTable_QEmpty() throw();
    bool Internal_WritableTypeTable_Write(SaveStream* stream, IVMSaveLoadInterface* saver) throw();
    uint64_t unk00;
};

struct SavedFrame {
    uint64_t unk00[16];
    uint32_t id;                            // +0x80
};

class VMBase {
public:
    virtual void V00();
    uint64_t unk08;
    uint64_t unk10;
};

class IVMSaveLoadInterface {
public:
    virtual void V00();
    virtual bool Internal_VirtualMachine_SaveGame(SaveStream* stream, void* context, bool force);
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual uint64_t GetHandle(void* object) throw();
};

class VirtualMachine : public VMBase, public IVMSaveLoadInterface {
public:
    bool Internal_VirtualMachine_SaveGame(SaveStream* stream, void* context, bool force);

    void Internal_VirtualMachine_PreSave() throw();
    bool Internal_VirtualMachine_SaveObjectTable(SaveStream* stream, void* context) throw();
    bool Internal_VirtualMachine_SaveStructTable(SaveStream* stream) throw();
    bool Internal_VirtualMachine_SaveArrayTable(SaveStream* stream) throw();
    bool Internal_VirtualMachine_SaveStackTable(SaveStream* stream) throw();
    bool Internal_VirtualMachine_SaveObjects(SaveStream* stream) throw();
    bool Internal_VirtualMachine_SaveStructs(SaveStream* stream) throw();
    bool Internal_VirtualMachine_SaveArrays(SaveStream* stream) throw();
    bool Internal_VirtualMachine_SaveStacks(SaveStream* stream) throw();
    bool Internal_VirtualMachine_SaveFuncMsgQueue(SaveStream* stream) throw();
    bool Internal_VirtualMachine_SaveSuspendQueues(SaveStream* stream) throw();
    bool Internal_VirtualMachine_SavePendingLatentReturns(SaveStream* stream) throw();
    bool Internal_VirtualMachine_SaveQueuedUnbindArray(SaveStream* stream) throw();
    bool Internal_VirtualMachine_SaveEventRelays(SaveStream* stream, void* context) throw();

    uint64_t unk020[12];
    ErrorLogger* logger;                    // +0x80
    uint64_t unk088[55];
    BSSpinLock lock240;                     // +0x240
    uint64_t unk248[5981];
    BSSpinLock lockBD30;                    // +0xbd30
    uint64_t unkBD38[4];
    BSSpinLock lockBD58;                    // +0xbd58
    uint32_t unkBD60[25];
    BSSpinLock lockBDC4;                    // +0xbdc4
    uint32_t unkBDCC[7];
    SavedFrame* frame;                      // +0xbde8
    uint32_t frameCount;                    // +0xbdf0
    uint32_t unkBDF4;
    BSSpinLock lockBDF8;                    // +0xbdf8
    uint64_t unkBE00[11];
    BSSpinLock lockBE58;                    // +0xbe58
    uint64_t unkBE60[4];
    BSSpinLock lockBE80;                    // +0xbe80
    uint64_t unkBE88[4];
    BSSpinLock lockBEA8;                    // +0xbea8
    void** handles;                         // +0xbeb0
    uint64_t handleCapacity;                // +0xbeb8
    uint32_t handleCount;                   // +0xbec0
    uint32_t unkBEC4;
    uint64_t unkBEC8[25];
    BSSpinLock lockBF90;                    // +0xbf90
    uint64_t unkBF98[3];
    BSSpinLock lockBFB0;                    // +0xbfb0
    uint32_t unkBFB8[13];
    uint32_t unkBFEC;                       // +0xbfec
    uint32_t unkBFF0;                       // +0xbff0
    uint32_t unkBFF4;                       // +0xbff4
    ObjectTable objects;                    // +0xbff8
    uint64_t unkC000[5];
    TypeReloader reloader;                  // +0xc028
};

bool VirtualMachine::Internal_VirtualMachine_SaveGame(SaveStream* stream, void* context, bool force)
{
    uint16_t version = 3;
    bool ok = stream->Write(&version) == 0;
    if (ok) {
    if (force || !unkBFEC || !unkBFF0 || !unkBFF4 || !objects.data || !objects.data->count || reloader.Internal_WritableTypeTable_QEmpty())
        Internal_VirtualMachine_PreSave();

    ok = objects.Internal_WritableStringTable_Write(stream);
    if (!ok) {
        ErrorLogger* log = logger;
        log->BSScript_ErrorLogger_PostCachedError(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_14307df98), 2);
    } else if (!reloader.Internal_WritableTypeTable_Write(stream, this)) {
        ok = false;
        logger->BSScript_ErrorLogger_PostError(DAT_14307dfd0, 2);
    }

    {
        SpinLockGuard a(&lockBDF8);
        SpinLockGuard b(&lockBD58);
        SpinLockGuard c(&lockBE80);
        SpinLockGuard d(&lockBE58);
        ok = ok && Internal_VirtualMachine_SaveObjectTable(stream, context) && Internal_VirtualMachine_SaveStructTable(stream) && Internal_VirtualMachine_SaveArrayTable(stream)
            && Internal_VirtualMachine_SaveStackTable(stream) && Internal_VirtualMachine_SaveObjects(stream) && Internal_VirtualMachine_SaveStructs(stream)
            && Internal_VirtualMachine_SaveArrays(stream) && Internal_VirtualMachine_SaveStacks(stream);
    }
    {
        SpinLockGuard a(&lock240);
        ok = ok && Internal_VirtualMachine_SaveFuncMsgQueue(stream);
    }
    {
        SpinLockGuard a(&lockBD30);
        ok = ok && Internal_VirtualMachine_SaveSuspendQueues(stream);
    }
    {
        SpinLockGuard a(&lockBDC4);
        ok = ok && BSStorage_Write(stream, frameCount) == 0
            && (frameCount <= 0 || BSStorage_Write(stream, frame->id) == 0)
            && Internal_VirtualMachine_SavePendingLatentReturns(stream);
    }
    {
        uint32_t i;
        SpinLockHolder a(&lockBEA8);
        ok = ok && BSStorage_Write(stream, handleCount) == 0;
        for (i = 0; i < handleCount && ok; ++i) {
            void* object = handles[i];
            uint64_t handle = GetHandle(object);
            ok = ok && stream->Write(&handle) == 0;
        }
        a.Release();
    }

    LockSpin(lockBF90);
    ok = ok && Internal_VirtualMachine_SaveQueuedUnbindArray(stream);
    UnlockSpin(lockBF90);

    LockSpin(lockBFB0);
    ok = ok && Internal_VirtualMachine_SaveEventRelays(stream, context);
    UnlockSpin(lockBFB0);
    }
    return ok;
}
}   // namespace f4m_142739d70

// @f4 0x14273b1c0
// BSScript::Internal::VirtualMachine::MarkSaveInvalid   bsscriptinternalvirtualmachine.cpp:2625
namespace f4m_14273b1d0 {
class DispatchInterface14273b1d0_5c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint32_t, uint64_t) = 0;
};
uint64_t BSStorage_PrepareStreamBuffer(uint64_t, uint32_t);

void Internal_VirtualMachine_MarkSaveInvalid(uint64_t arg1, uint64_t arg2)
{
    uint16_t outputValue1;
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg2 + 0x18);
    outputValue1 = static_cast<uint16_t>(0xffff);
    if ((value61 == 0) || ((*reinterpret_cast<const uint64_t*>(arg2 + 0x10)) == 0)) {
        const uint64_t value761 = *reinterpret_cast<const uint64_t*>(arg2);
        reinterpret_cast<DispatchInterface14273b1d0_5c*>(arg2)->Invoke(2, reinterpret_cast<uintptr_t>(&outputValue1));
    } else {
        const uint64_t callResult401 = BSStorage_PrepareStreamBuffer(arg2, 2);
        if (!(static_cast<uint32_t>(callResult401) != 0)) {
            const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
            const uint16_t value531 = outputValue1;
            const uint64_t value581 = *reinterpret_cast<const uint64_t*>(value491 + 0x10);
            *reinterpret_cast<uint16_t*>(value581) = static_cast<uint16_t>(static_cast<uint32_t>(value531));
            *reinterpret_cast<uint64_t*>(value491 + 0x10) = (*reinterpret_cast<const uint64_t*>(value491 + 0x10) + 2);
        }
    }
}
}   // namespace f4m_14273b1d0

// @f4 0x14273b230
// BSScript::Internal::VirtualMachine::GetSaveGameVersion   bsscriptinternalvirtualmachine.cpp:2632
namespace f4m_14273b240 {
uint32_t Internal_VirtualMachine_GetSaveGameVersion(const void* self)
{
    return *reinterpret_cast<const uint16_t*>(static_cast<const unsigned char*>(self) + 0xbfd0);
}
}   // namespace f4m_14273b240

// @f4 0x14273b240
// BSScript::Internal::VirtualMachine::CleanupSave   bsscriptinternalvirtualmachine.cpp:2638
namespace f4m_14273b250 {
// src: PC_PDB_2019 0x14273b250 BSScript::Internal::VirtualMachine::CleanupSave

extern "C" uint32_t _tls_index;
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t etMemContextS;
struct MemoryContextScope {  // src: reasoned
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }
    int32_t saved;
};

namespace BSScript {
namespace Internal {
class WritableStringTable { public: void Clear(); char pad[0x30]; };
class WritableTypeTable { public: void Clear(); };
class VirtualMachine {
public:
    virtual void CleanupSave();
    char pad[0xbfd4 - 8];
    unsigned int uiSaveObjectCount;   // 0xbfd4
    unsigned int uiSaveStructCount;   // 0xbfd8
    unsigned int uiSaveArrayCount;    // 0xbfdc
    WritableStringTable kWritableStringTable;  // 0xbfe0
    WritableTypeTable kWritableTypeTable;      // 0xc010
};

void VirtualMachine::CleanupSave()
{
    MemoryContextScope scope(0x12);
    uiSaveStructCount = 0;
    uiSaveArrayCount = 0;
    uiSaveObjectCount = 0;
    kWritableStringTable.Clear();
    kWritableTypeTable.Clear();
    scope.Restore();
}
}
}
}   // namespace f4m_14273b250

// @f4 0x14273c380
// BSScript::Internal::VirtualMachine::GetSaveHandleForObject   bsscriptinternalvirtualmachine.cpp:2818
namespace f4m_14273c390 {
void* Internal_VirtualMachine_GetSaveHandleForObject(void* object, void* value)
{
    return value;
}
}   // namespace f4m_14273c390

// @f4 0x14273c390
// BSScript::Internal::VirtualMachine::SetSaveHandleForObject   bsscriptinternalvirtualmachine.cpp:2835
namespace f4m_14273c3a0 {
// Does nothing (an empty override or callback).
void Internal_VirtualMachine_SetSaveHandleForObject()
{
}
}   // namespace f4m_14273c3a0

// @f4 0x14273c710
// BSScript::Internal::VirtualMachine::GetSaveHandleForStruct   bsscriptinternalvirtualmachine.cpp:2912
namespace f4m_14273c720 {
struct Item;

Item* Internal_VirtualMachine_GetSaveHandleForStruct(const void* owner, Item* item)
{
    return item;
}
}   // namespace f4m_14273c720

// @f4 0x14273c720
// BSScript::Internal::VirtualMachine::SetSaveHandleForStruct   bsscriptinternalvirtualmachine.cpp:2929
namespace f4m_14273c730 {
// Does nothing (an empty override or callback).
void Internal_VirtualMachine_SetSaveHandleForStruct()
{
}
}   // namespace f4m_14273c730

// @f4 0x14273c800
// BSScript::Internal::VirtualMachine::GetSaveHandleForArray   bsscriptinternalvirtualmachine.cpp:2954
namespace f4m_14273c810 {
struct Item;

Item* Internal_VirtualMachine_GetSaveHandleForArray(const void* owner, Item* item)
{
    return item;
}
}   // namespace f4m_14273c810

// @f4 0x14273c810
// BSScript::Internal::VirtualMachine::SetSaveHandleForArray   bsscriptinternalvirtualmachine.cpp:2971
namespace f4m_14273c820 {
// Does nothing (an empty override or callback).
void Internal_VirtualMachine_SetSaveHandleForArray()
{
}
}   // namespace f4m_14273c820

// @f4 0x14273caa0
// BSScript::Internal::VirtualMachine::GetWritableStringTable   bsscriptinternalvirtualmachine.cpp:3008
namespace f4m_14273cab0 {
struct Obj { char m_pad[1]; };
Obj* Internal_VirtualMachine_GetWritableStringTable(Obj* self) { return (Obj*)((char*)self + 0xbfe0); }
}   // namespace f4m_14273cab0

// @f4 0x14273cab0
// BSScript::Internal::VirtualMachine::GetWritableStringTable   bsscriptinternalvirtualmachine.cpp:3015
namespace f4m_14273cac0 {
// src: reasoned â€” getter returning the address of the sub-object at offset 0xbfe0
// (the script virtual machine's writable string table; see resolved/0x1425d8d40.cpp
// for the lambda that populates it from BSPlatform).
// shortcut: the owner's layout is not in include/, so the member is reached by byte
// offset; replace with a named field when the class lands.
void* Internal_VirtualMachine_GetWritableStringTable_2(void* self)
{
    return (char*)self + 0xbfe0;
}
}   // namespace f4m_14273cac0

// @f4 0x14273cac0
// BSScript::Internal::VirtualMachine::GetReadableStringTable   bsscriptinternalvirtualmachine.cpp:3022
namespace f4m_14273cad0 {
struct Obj { char m_pad[1]; };
Obj* Internal_VirtualMachine_GetReadableStringTable(Obj* self) { return (Obj*)((char*)self + 0xbff8); }
}   // namespace f4m_14273cad0

// @f4 0x14273cad0
// BSScript::Internal::VirtualMachine::GetWritableTypeTable   bsscriptinternalvirtualmachine.cpp:3029
namespace f4m_14273cae0 {
struct Obj { char m_pad[1]; };
Obj* Internal_VirtualMachine_GetWritableTypeTable(Obj* self) { return (Obj*)((char*)self + 0xc010); }
}   // namespace f4m_14273cae0

// @f4 0x14273cae0
// BSScript::Internal::VirtualMachine::GetWritableTypeTable   bsscriptinternalvirtualmachine.cpp:3036
namespace f4m_14273caf0 {
struct Obj { char m_pad[1]; };
Obj* Internal_VirtualMachine_GetWritableTypeTable_2(Obj* self) { return (Obj*)((char*)self + 0xc010); }
}   // namespace f4m_14273caf0

// @f4 0x14273caf0
// BSScript::Internal::VirtualMachine::GetReadableTypeTable   bsscriptinternalvirtualmachine.cpp:3043
namespace f4m_14273cb00 {
struct Obj { char m_pad[1]; };
Obj* Internal_VirtualMachine_GetReadableTypeTable(Obj* self) { return (Obj*)((char*)self + 0xc020); }
}   // namespace f4m_14273cb00

// @f4 0x14273cbf0
// BSScript::Internal::VirtualMachine::DumpRunningStacksToLog   bsscriptinternalvirtualmachine.cpp:3061
namespace f4m_14273cc00 {
// src: reasoned from the lock's scoped lifetime
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { lock->Lock(); }

    bool Unlock() {
        if (!lock)
            return false;
        lock->Unlock();
        return true;
    }

private:
    BSSpinLock* lock;
};

// src: PC_PDB_2019 0x141b13830
struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase();

    class ScrapHeap* heap;
};

// src: PC_PDB_2019 0x141b138a0
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void* Allocate(unsigned int size) const;
};

// src: PC_PDB_2019 0x14024c670
template <class Key, class Value, class Entry, class Allocator, unsigned int NodeSize, unsigned int Options>
class BSTBTreePolicy : private Allocator {
    struct Node {
        Entry entries[8];
        Node* children[9];
        unsigned int count;
    };

public:
    BSTBTreePolicy() : size(0), nodeCapacity(8), root(0), spare(0) {
        Node* node = static_cast<Node*>(this->Allocate(NodeSize));
        node->count = 0;
        node->children[0] = 0;
        root = node;
    }

    bool SetAtImpl(const Key& key, const Value& value);

private:
    unsigned int size;
    unsigned int nodeCapacity;
    Node* root;
    Node* spare;
};

extern void BSTBTreePolicy_dtor(void* tree);

// src: PC_PDB_2019 0x14024c670
template <class Key>
class BSTScrapSet {
public:
    struct Entry {
        Key key;
    };

    void Destroy() { BSTBTreePolicy_dtor(&tree); }
    void Insert(const Key& key) { tree.SetAtImpl(key, key); }

private:
    BSTBTreePolicy<Key, Key, Entry, BSTObjectArenaScrapAlloc, 128, 0> tree;
};

// src: PC_PDB_2019 0x1427053e0
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019 0x14274a990
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    class Iterator {
    public:
        explicit Iterator(T* item) : item(item) {}
        Iterator& operator++() {
            ++item;
            return *this;
        }
        T* Get() const { return item; }
        T& operator*() const { return *item; }
        bool operator!=(const Iterator& other) const { return item != other.item; }

    private:
        T* item;
    };


    T* Begin() const {
        T* data = 0;
        if (this->size)
            data = static_cast<T*>(this->data);
        return data;
    }
    T* End() const {
        if (!this->size)
            return 0;
        return static_cast<T*>(this->data) + this->size;
    }
    Iterator begin() const {
        T* first = 0;
        if (this->size)
            first = static_cast<T*>(this->data);
        return Iterator(first);
    }
    Iterator end() const {
        if (this->size == 0)
            return Iterator(0);
        return Iterator(static_cast<T*>(this->data) + this->size);
    }
};

// src: PC_PDB_2019 0x14273cc00
template <class Event>
class BSTEventSource {
    BSSpinLock lock;
    BSTArray<void*> sinks;
    BSTArray<void*> pendingRegistrations;
    BSTArray<void*> pendingUnregistrations;
    bool notifying;
};

// src: PC_PDB_2019 0x14273cc00
template <class Key, class Value>
class BSTHashMap {
public:
    struct ScatterTable {
        unsigned int capacity;
        unsigned int freeEntries;
        unsigned int lastFreeEntry;
        const void* sentinel;
        void* entries;
        void* allocatorState;
    };

    const void* allocator;
    ScatterTable table;
};

// src: PC_PDB_2019 0x14273cc00
template <class T, unsigned int Capacity>
class BSTStaticFreeList {
    struct Node {
        T item;
        Node* next;
    };

public:
    virtual ~BSTStaticFreeList();

private:

    Node* freeHead;
    unsigned __int64 freeCount;
    Node nodes[Capacity];
};

// src: reasoned from the queue traversal and lock
template <class T>
class BSTCommonLLMessageQueue {
public:
    struct Node : T {
        Node* next;
    };

    virtual ~BSTCommonLLMessageQueue();

    void Lock() {
        bool locked;
        do {
            locked = _InterlockedCompareExchange(&queueLock, 1, 0) == 0;
        } while (!locked);
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedCompareExchange(&queueLock, 0, 1);
    }

    volatile long queueLock;
    unsigned int size;
    void* allocator;
    Node* head;
    Node* tail;
};

// src: PC_PDB_2019 0x14273cc00
template <class T, unsigned int Capacity>
class BSTCommonStaticMessageQueue;

// src: PC_PDB_2019 0x14273cc00
namespace BSScript {
class ErrorLogger;
class IMemoryPagePolicy;
class IObjectHandlePolicy;
class ObjectBindPolicy;
class IClientVM;
class IStackCallbackSaveInterface;
class IProfilePolicy;
class ISavePatcherInterface;
class ObjectTypeInfo;
class StructTypeInfo;
class StackFrame;
class StatsEvent;

// src: PC_PDB_2019 0x14273cc00
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();

    unsigned int refCount;
};

// src: PC_PDB_2019 0x14273cc00
class IVMObjectBindInterface {
public:
    virtual ~IVMObjectBindInterface();
};

// src: PC_PDB_2019 0x14273cc00
class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
};

// src: PC_PDB_2019 0x14273cc00
class IVMDebugInterface {
public:
    virtual ~IVMDebugInterface();
    virtual void DumpRunningStacksToLog() = 0;
};

namespace Internal {
class IFuncCallQuery;
class CodeTasklet;
}

// src: PC_PDB_2019 0x1427053e0; field names reasoned from their use
class Stack {
public:
    void DumpDebugInfo(const BSTSmartPointer<Internal::IFuncCallQuery>& call, ErrorLogger& logger) const;

    unsigned int refCount;
    IMemoryPagePolicy* memoryPagePolicy;
    IProfilePolicy* profilePolicy;
    std::aligned_storage<64, 8>::type pages;
    unsigned int frames;
    StackFrame* top;
    unsigned int state;
    unsigned int freezeState;
    std::aligned_storage<16, 8>::type returnValue;
    unsigned int stackID;
};

namespace Internal {
// src: PC_PDB_2019 0x14273cc00; field names reasoned from their use
struct SuspendedStack {
    BSTSmartPointer<Stack> stack;
    BSTSmartPointer<IFuncCallQuery> call;
};

struct FunctionMessage {
    enum Type { kCall = 1 };

    Type type;
    SuspendedStack waitingCall;
};

// src: PC_PDB_2019 0x14273cc00
class VirtualMachine : public IVirtualMachine,
                       public IVMObjectBindInterface,
                       public IVMSaveLoadInterface,
                       public IVMDebugInterface,
                       public BSTEventSource<StatsEvent> {
public:
    virtual void DumpRunningStacksToLog();

private:
    typedef BSTCommonStaticMessageQueue<SuspendedStack, 128> SuspendQueue;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<Stack> > RunningStackMap;

    ErrorLogger& rkErrorLogger;
    IMemoryPagePolicy& rkMemoryPagePolicy;
    IObjectHandlePolicy& rkHandlePolicy;
    ObjectBindPolicy& rkObjectBindPolicy;
    IClientVM& rkClientVM;
    IStackCallbackSaveInterface& rkStackCallbackSaveInterface;
    IProfilePolicy* pProfilePolicy;
    ISavePatcherInterface& rkSavePatcherInterface;
    BSSpinLock kTypeInfoLock;
    // The linker is opaque here. Its extent is given by the surrounding members.
    std::aligned_storage<160, 8>::type kLinker;
    BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo> > kObjectTypeMap;
    BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo> > kStructTypeMap;
    BSTHashMap<unsigned int, BSFixedString> kTypeIDToObjectType;
    BSTHashMap<BSFixedString, unsigned int> kObjectTypeToTypeID;
    BSTArray<BSTSmartPointer<ObjectTypeInfo> > kTypesToUnload;
    BSSpinLock kFuncQueueLock;
    BSTStaticFreeList<FunctionMessage, 1024> kFuncMsgPool;
    BSTCommonLLMessageQueue<FunctionMessage> kFuncMsgQueue;
    BSTArray<FunctionMessage> kOverflowFuncMsgArray;
    BSTArray<CodeTasklet*> VMTaskA;
    unsigned int uiWaitingFunctionMessages;
    bool bOverstressed;
    bool bInitialized;
    // The two queue instances are opaque. This method traverses them through the active queue pointers.
    __declspec(align(128)) std::aligned_storage<7424, 8>::type kSuspendQueue1;
    __declspec(align(128)) std::aligned_storage<7424, 8>::type kSuspendQueue2;
    BSTArray<SuspendedStack> kOverflowSuspendArray1;
    BSTArray<SuspendedStack> kOverflowSuspendArray2;
    BSSpinLock kSuspendQueueLock;
    SuspendQueue* pStacksToResume;
    BSTArray<SuspendedStack>* pStacksToResumeOverflow;
    SuspendQueue* pStacksToSuspend;
    BSTArray<SuspendedStack>* pStacksToSuspendOverflow;
    BSSpinLock kRunningStacksLock;
    RunningStackMap kAllRunningStacks;
};

namespace {
// src: PC_PDB_2019 0x14273cc00
struct DumpEmptyWaitingCallsFunctor {
    BSTScrapSet<unsigned int>& stacksAlreadyDumped;
    ErrorLogger& logger;

    void operator()(const SuspendedStack& waitingCall) const {
        if (waitingCall.stack->frames == 0) {
            unsigned int stackID = waitingCall.stack->stackID;
            stacksAlreadyDumped.Insert(stackID);
            waitingCall.stack->DumpDebugInfo(waitingCall.call, logger);
        }
    }

    void DumpOverflow(const BSTArray<SuspendedStack>* overflow) const {
        BSTArray<SuspendedStack>::Iterator begin = overflow->begin();
        BSTArray<SuspendedStack>::Iterator& entry = begin;
        const SuspendedStack* const last = overflow->End();
        while (entry.Get() != last) {
            (*this)(*entry);
            ++entry;
        }
    }
};

// src: PC_PDB_2019 0x14273cc00
struct DumpRunningStacksFunctor {
    BSTScrapSet<unsigned int>& stacksAlreadyDumped;
    ErrorLogger& logger;
};
}

extern void BSTCommonStaticMessageQueue_ForEach(BSTCommonStaticMessageQueue<SuspendedStack, 128>* queue,
                          const DumpEmptyWaitingCallsFunctor& functor);
extern void BSTScatterTableBase_ForEachImpl(void* table, const DumpRunningStacksFunctor& functor);

// src: PC_PDB_2019 0x14273cc00
void VirtualMachine::DumpRunningStacksToLog() {
    BSTScrapSet<unsigned int> kstacksAlreadyDumped;
    DumpEmptyWaitingCallsFunctor kcallDumpFunctor = {kstacksAlreadyDumped, rkErrorLogger};

    BSAutoSpinLock functionQueueLock(&kFuncQueueLock);
    kFuncMsgQueue.Lock();
    auto* head = kFuncMsgQueue.head;
    if (head) {
        DumpEmptyWaitingCallsFunctor pendingCalls = {kstacksAlreadyDumped, kcallDumpFunctor.logger};
        for (auto* message = head; message; message = message->next) {
            if (message->type == FunctionMessage::kCall)
                pendingCalls(message->waitingCall);
        }
    }
    kFuncMsgQueue.Unlock();

    auto message = kOverflowFuncMsgArray.Begin();
    auto end = kOverflowFuncMsgArray.End();
    DumpEmptyWaitingCallsFunctor overflowCalls = {kstacksAlreadyDumped, kcallDumpFunctor.logger};
    for (; message != end; ++message) {
        if (message->type == FunctionMessage::kCall)
            overflowCalls(message->waitingCall);
    }
    ErrorLogger* suspendLogger = &overflowCalls.logger;
    if (functionQueueLock.Unlock())
        suspendLogger = &kcallDumpFunctor.logger;
    BSAutoSpinLock suspendQueueLock(&kSuspendQueueLock);
    BSTCommonStaticMessageQueue_ForEach(pStacksToResume, kcallDumpFunctor);
    DumpEmptyWaitingCallsFunctor resumeOverflow = {kstacksAlreadyDumped, *suspendLogger};
    resumeOverflow.DumpOverflow(pStacksToResumeOverflow);
    BSTCommonStaticMessageQueue_ForEach(pStacksToSuspend, kcallDumpFunctor);
    DumpEmptyWaitingCallsFunctor suspendOverflow = {kstacksAlreadyDumped, *suspendLogger};
    suspendOverflow.DumpOverflow(pStacksToSuspendOverflow);
    suspendQueueLock.Unlock();

    BSAutoSpinLock runningStacksLock(&kRunningStacksLock);
    DumpRunningStacksFunctor kfunctor = {kstacksAlreadyDumped, rkErrorLogger};
    BSTScatterTableBase_ForEachImpl(&kAllRunningStacks.table, kfunctor);
    runningStacksLock.Unlock();
    kstacksAlreadyDumped.Destroy();
}
}
}
}   // namespace f4m_14273cc00

// @f4 0x14273d1d0
// BSScript::Internal::VirtualMachine::DumpPersistenceInformationToLog   bsscriptinternalvirtualmachine.cpp:3114
namespace f4m_14273d1e0 {
extern void BSFixedString_ctor(BSFixedString *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
extern void BSFixedString_ctor_2(BSFixedString *, const char *) throw();
extern unsigned DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern void QEmptyString_2_destroy_empty();
extern const char DAT_142d8e0e0[], DAT_142c4bb83[];
extern const char DAT_14307f878[], DAT_14307f890[];
struct LinePrefix {
  char buffer[64];
  char *pString;
  unsigned short sLen, sMaxLen;
  LinePrefix() : pString(0), sLen(0), sMaxLen(0) {}
  int BSStringT_SPrintF(const char *, ...);
  const char *c_str() const { return pString ? pString : DAT_142c4bb83; }
};
namespace BSScript {
class ICachedErrorMessage;
class ErrorLogger;
extern void BSScript_ICachedErrorMessage_ctor(ICachedErrorMessage *) throw();
extern void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage *) throw();
extern void BSScript_ErrorLogger_PostCachedError(ErrorLogger *, const ICachedErrorMessage &,
                          int) throw();
class ICachedErrorMessage {
public:
  const void *methods;
  explicit ICachedErrorMessage(const void *table) {
    BSScript_ICachedErrorMessage_ctor(this);
    methods = table;
  }
  ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }
};
struct LogMessage : ICachedErrorMessage {
  const char *const &prefix;
  BSFixedString cache;
  LogMessage(const void *table, const char *const &caption)
      : ICachedErrorMessage(table), prefix(caption) {
    BSFixedString_ctor(&cache);
  }
  ~LogMessage() { BSFixedString_dtor(&cache); }
};
namespace Internal { struct ObjectVisitor; }
class Object {
  friend struct Internal::ObjectVisitor;
  void DumpVarsPointingAtObjToLog(const char *, unsigned __int64,
                                  ErrorLogger &) const throw();
};
class IVirtualMachine {
public:
  virtual ~IVirtualMachine();
  unsigned vmRefCount;
};
class IVMObjectBindInterface {
public:
  virtual ~IVMObjectBindInterface();
};
class IVMSaveLoadInterface {
public:
  virtual ~IVMSaveLoadInterface();
};
class IVMDebugInterface {
public:
  virtual ~IVMDebugInterface();
  virtual void DumpRunningStacksToLog();
  virtual void DumpStackFrameToLog(unsigned, unsigned, bool);
  virtual void GetStackFrame(unsigned, unsigned, bool, BSFixedString &);
  virtual void DumpPersistenceInformationToLog(const char *,
                                               unsigned __int64) const;
  virtual void DumpEventRelayInformationToLog(const char *, unsigned __int64,
                                              const BSFixedString &) const;
};
namespace Internal {
class VirtualMachine;
struct ObjectVisitor {
  unsigned __int64 object;
  const VirtualMachine *vm;
  LinePrefix &prefix;
  void operator()(Object *) const;
};
struct ScriptTable {
  void *allocator;
  char kernel[40];
};
extern void BSTScatterTableBase_ForEachImpl_2(const void *, const ObjectVisitor &) throw();
extern void BSTScatterTableBase_ForEachImpl_3(const void *, const ObjectVisitor &) throw();
struct DetachedArray : BSTArrayHeapAllocator, BSTArrayBase {
  struct Iterator {
    Object *const *cursor;
    Iterator(Object *const *p) : cursor(p) {}
    Object *operator*() const { return *cursor; }
    void operator++() { ++cursor; }
    bool operator!=(const Iterator &that) const {
      return cursor != that.cursor;
    }
  };
  Iterator begin() const {
    return Iterator(!size ? 0 : static_cast<Object *const *>(data));
  }
  Iterator end() const {
    return Iterator(!size ? 0 : static_cast<Object *const *>(data) + size);
  }
};
class VirtualMachine : public IVirtualMachine,
                       public IVMObjectBindInterface,
                       public IVMSaveLoadInterface,
                       public IVMDebugInterface {
  friend struct ObjectVisitor;
  char vmInterfaces[0x80 - 0x28];
  ErrorLogger &rkErrorLogger;
  char executionState[0xbd58 - 0x88];
  mutable BSSpinLock kRunningStacksLock;
  ScriptTable kAllRunningStacks;
  char suspendedState[0xbdf8 - 0xbd90];
  mutable BSSpinLock kAttachedScriptsLock;
  ScriptTable kAttachedScripts;
  unsigned uiNextObjectToClean;
  unsigned __int64 NextAttachedObjToClean;
  DetachedArray kDetachedScripts;

public:
  virtual void DumpPersistenceInformationToLog(const char *,
                                               unsigned __int64) const throw();
};
inline void ObjectVisitor::operator()(Object *obj) const {
  if (obj)
    obj->DumpVarsPointingAtObjToLog(prefix.c_str(), object, vm->rkErrorLogger);
}
// src: SYMBOL
// BSScript::Internal::VirtualMachine::DumpPersistenceInformationToLog
void VirtualMachine::DumpPersistenceInformationToLog(
    const char *apLinePrefix, unsigned __int64 aObject) const throw() {
  LinePrefix prefix;
  prefix.BSStringT_SPrintF(DAT_142d8e0e0, apLinePrefix);
  {
    const char *caption = apLinePrefix;
    ErrorLogger &logger = rkErrorLogger;
    BSScript_ErrorLogger_PostCachedError(&logger, LogMessage(DAT_14307f878, caption), 0);
  }
  {
    BSAutoLock<BSSpinLock> lock(kAttachedScriptsLock);
    ObjectVisitor visitor = {aObject, this, prefix};
    BSTScatterTableBase_ForEachImpl_2(kAttachedScripts.kernel, visitor);
    for (Object *object : kDetachedScripts) {
      ObjectVisitor direct = {aObject, this, prefix};
      direct(object);
    }
  }
  {
    const char *caption = apLinePrefix;
    ErrorLogger &logger = rkErrorLogger;
    BSScript_ErrorLogger_PostCachedError(&logger, LogMessage(DAT_14307f890, caption), 0);
  }
  {
    BSAutoLock<BSSpinLock> lock(kRunningStacksLock);
    ObjectVisitor visitor = {aObject, this, prefix};
    BSTScatterTableBase_ForEachImpl_3(kAllRunningStacks.kernel, visitor);
  }
  if (!(DAT_1458d4178 & 1)) {
    DAT_1458d4178 |= 1;
    BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
    atexit(QEmptyString_2_destroy_empty);
  }
  DumpEventRelayInformationToLog(apLinePrefix, aObject, DAT_1458d4170);
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_14273d1e0

// @f4 0x14273d420
// BSScript::Internal::VirtualMachine::DumpEventRelayInformationToLog   bsscriptinternalvirtualmachine.cpp:3188
namespace f4m_14273d430 {
struct Target_14273d430 {
    uint8_t unk00;               
};

struct Handler_14273d430;

struct String_14273d430 {
    void* ptr;                   
};

struct ErrorMessage_14273d430 {
    void* vtbl;                  
    void* captured;              
    String_14273d430 text;       
};

struct ErrorData_14273d430 {
    uint8_t unk00[0x40];         
    uint64_t unk40;              
    uint32_t unk48;              
};

struct Self_14273d430 {
    uint8_t unk00[0x60];         
    Handler_14273d430* handler;  
    uint8_t unk68[0xbf28];       
    BSSpinLock lock;             
    uint64_t unk98;              
    Target_14273d430 target;     
};

struct Prefix_14273d430 {
    uint8_t unk00[0x20];         
};

struct Outer_14273d430 : Prefix_14273d430, Self_14273d430 {
};

struct CallArgs_14273d430 {
    void* arg3;                  
    void* arg4;                  
    Outer_14273d430* outer;      
    ErrorData_14273d430* data;   
};

extern uint8_t DAT_142d8e0e0[];
extern uint8_t DAT_14307f8a8[];

void BSStringT_SPrintF(ErrorData_14273d430* data, void* source, void* arg);
struct Object_14273fbe0;
struct Message_14273fbe0;
extern "C" void BSScript_ICachedErrorMessage_ctor(void* destination, void* text, uint32_t code);
extern "C" void BSFixedString_ctor(Object_14273fbe0* result);
extern "C" void BSScript_ErrorLogger_PostCachedError(void* handler, Message_14273fbe0* message, uint32_t code);
extern "C" void BSFixedString_dtor(Object_14273fbe0* str);
extern "C" void BSScript_ICachedErrorMessage_dtor(Message_14273fbe0* message);
void BSTScatterTableBase_ForEachImpl_4(Target_14273d430* target, CallArgs_14273d430* args);

void Internal_VirtualMachine_DumpEventRelayInformationToLog(Self_14273d430* self, void* arg2, void* arg3, void* arg4)
{
    ErrorData_14273d430 buffer;
    buffer.unk40 = 0;
    buffer.unk48 = 0;
    BSStringT_SPrintF(&buffer, DAT_142d8e0e0, arg2);

    void* captured = arg2;
    Handler_14273d430* handler = self->handler;

    ErrorMessage_14273d430 msg;
    reinterpret_cast<void (*)(ErrorMessage_14273d430*)>(&BSScript_ICachedErrorMessage_ctor)(&msg);
    msg.vtbl = DAT_14307f8a8;
    String_14273d430* text = &msg.text;
    msg.captured = &captured;
    BSFixedString_ctor(reinterpret_cast<Object_14273fbe0*>(text));
    reinterpret_cast<void (*)(Handler_14273d430*, ErrorMessage_14273d430*, bool)>(&BSScript_ErrorLogger_PostCachedError)(handler, &msg, false);
    BSFixedString_dtor(reinterpret_cast<Object_14273fbe0*>(&msg.text));
    BSScript_ICachedErrorMessage_dtor(reinterpret_cast<Message_14273fbe0*>(&msg));

    BSSpinLock* lock = &self->lock;
    lock->Lock();

    CallArgs_14273d430 args;
    args.outer = static_cast<Outer_14273d430*>(self);
    args.arg3 = arg3;
    args.arg4 = arg4;
    args.data = &buffer;
    BSTScatterTableBase_ForEachImpl_4(&self->target, &args);

    if (lock)
        lock->Unlock();
}
}   // namespace f4m_14273d430

// @f4 0x14273d540
// BSScript::Internal::VirtualMachine::GetProperty   bsscriptinternalvirtualmachine.cpp:4389
namespace f4m_14273d550 {
// src: PC_PDB_2019 constructor and destructor symbols
class BSFixedString
{
public:
    BSFixedString(const char* text) throw();  // Q14: Reflects the absence of exception cleanup.
    ~BSFixedString() throw();  // Q14: Reflects the absence of exception cleanup.

private:
    const char* data;
};

// src: PC_PDB_2019 type name and intrusive reference operations
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* ptr)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }

    template <class T>
    static void Release(T* ptr)
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
            delete ptr;
    }
};

// src: PC_PDB_2019 layout
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(0)
    {
        T* ptr = rhs.pPtr;
        if (ptr) {
            RefCount::Acquire(ptr);
            pPtr = ptr;
        }
    }

    ~BSTSmartPointer()
    {
        RefCount::Release(pPtr);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* ptr = rhs.pPtr;
        T* oldPtr = pPtr;
        if (ptr != oldPtr) {
            RefCount::Acquire(ptr);
            pPtr = ptr;
            RefCount::Release(oldPtr);
        }
        return *this;
    }

    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

namespace BSScript
{
// src: RTTI and the virtual raw type query
class IComplexType;

// src: PC_PDB_2019 type name and raw type query
class TypeInfo
{
public:
    enum RawType : unsigned int
    {
        kNone = 0,
        kArrayStart = 10,
        kObjectArray = 11,
        kStructArray = 17,
        kArrayEnd = 18,
    };

    RawType GetRawType() const;

private:
    bool IsArray() const
    {
        const unsigned int arrayIndex = words.rawType - kObjectArray;
        return arrayIndex <= kStructArray - kObjectArray || (type & 1) != 0;
    }

    IComplexType* QComplexTypePtr() const
    {
        if (IsArray())
            return reinterpret_cast<IComplexType*>(type & ~uintptr_t(1));
        return reinterpret_cast<IComplexType*>(type);
    }

public:
    // Q14: The two-word view preserves the value copy before decoding.
    struct TypeWords
    {
        RawType rawType;
        unsigned int highBits;
    };

    union
    {
        uintptr_t type;
        TypeWords words;
    };
};

class IComplexType
{
public:
    virtual ~IComplexType() throw();  // Q14: Reflects the absence of exception cleanup.
    virtual TypeInfo::RawType GetRawType() const throw();  // Q14: Reflects the absence of exception cleanup.

    long refCount;  // src: intrusive reference operations
};

inline TypeInfo::RawType TypeInfo::GetRawType() const
{
    if (words.rawType < kArrayEnd)
        return words.rawType;

    IComplexType* complexType = QComplexTypePtr();
    const uint8_t offset = IsArray() ? kArrayStart : kNone;
    return static_cast<RawType>(offset + complexType->GetRawType());
}

// src: RTTI and intrusive reference operations
class IFunction
{
public:
    virtual ~IFunction() throw();  // Q14: Reflects the absence of exception cleanup.
    long refCount;
};

// src: PC_PDB_2019 layout and assignment operator
class PropertyTypeInfo
{
public:
    PropertyTypeInfo& operator=(const PropertyTypeInfo& rhs) throw();  // Q14: Reflects the absence of exception cleanup.

    TypeInfo GetType() const { return kType; }

private:
    enum Permissions { kNoPermissions = 0 };

    BSFixedString sParentObjName;
    BSFixedString sPropertyName;
    TypeInfo kType;
    Permissions ePermissions;
    BSTSmartPointer<IFunction> kGetFunction;
    BSTSmartPointer<IFunction> kSetFunction;
    unsigned int uiAutoVarIndex;
    unsigned int uiUserFlags;
    BSFixedString sDocString;
};

// src: RTTI and PC_PDB_2019 property query symbol
class ObjectTypeInfo : public IComplexType
{
public:
    virtual ~ObjectTypeInfo() throw();
    virtual TypeInfo::RawType GetRawType() const throw();

    PropertyTypeInfo GetProperty(const BSFixedString& name, bool) const throw();  // Q14: Reflects the absence of exception cleanup.
    void GetParent(BSTSmartPointer<ObjectTypeInfo>& outParent) const { outParent = parent; }

private:
    BSFixedString name;
    BSTSmartPointer<ObjectTypeInfo> parent;
};

namespace Internal
{
class VirtualMachine
{
public:
    bool GetProperty(const BSTSmartPointer<ObjectTypeInfo>& apObjType, const char* asPropName,
        BSTSmartPointer<ObjectTypeInfo>& apFoundObjType, PropertyTypeInfo& akProperty) const throw();  // Q14: Reflects the absence of exception cleanup.
};

// src: PC_PDB_2019 0x14273d550
bool VirtualMachine::GetProperty(const BSTSmartPointer<ObjectTypeInfo>& apObjType, const char* asPropName,
    BSTSmartPointer<ObjectTypeInfo>& apFoundObjType, PropertyTypeInfo& akProperty) const throw()
{
    bool found = false;
    ObjectTypeInfo* objType = apObjType.get();
    if (objType) {
        akProperty = objType->GetProperty(BSFixedString(asPropName), true);
        if (akProperty.GetType().GetRawType() == TypeInfo::kNone) {
            BSTSmartPointer<ObjectTypeInfo> pparent;
            apObjType->GetParent(pparent);
            found = GetProperty(pparent, asPropName, apFoundObjType, akProperty);
        } else {
            apFoundObjType = apObjType;
            found = true;
        }
    }
    return found;
}
}
}
}   // namespace f4m_14273d550

// @f4 0x14273d850
// BSScript::Internal::VirtualMachine::GetMethod   bsscriptinternalvirtualmachine.cpp:4450
namespace f4m_14273d860 {
struct ResolveNode_14273d860
{
    virtual void unk00(int flags) = 0;         
    long refCount;                               
    uint64_t unk10;                              
    ResolveNode_14273d860* unk18;                
};

static inline void AddRef_14273d860(ResolveNode_14273d860* node)
{
    if (node)
        _InterlockedIncrement(&node->refCount);
}

static inline void ReleaseRef_14273d860(ResolveNode_14273d860* node)
{
    if (node && _InterlockedDecrement(&node->refCount) == 0)
        node->unk00(1);
}

extern ResolveNode_14273d860* sEmptyStateNameC_f;

void BSScript_ObjectTypeInfo_GetStateFunction(ResolveNode_14273d860* node, ResolveNode_14273d860** context,
                   void* userData, void** result, bool flag);

bool Internal_VirtualMachine_GetMethod(void* owner, ResolveNode_14273d860** source, void* userData,
                   ResolveNode_14273d860** context, ResolveNode_14273d860** output, void** result)
{
    ResolveNode_14273d860* node = *source;
    AddRef_14273d860(node);

    bool found = false;
    while (node != 0 && !found)
    {
        BSScript_ObjectTypeInfo_GetStateFunction(node, context, userData, result, true);
        if (*result != 0)
        {
            ResolveNode_14273d860* previous = *output;
            if (node != previous)
            {
                AddRef_14273d860(node);
                *output = node;
                ReleaseRef_14273d860(previous);
            }
            found = true;
        }
        else
        {
            ResolveNode_14273d860* next = node->unk18;
            if (next != node)
            {
                ResolveNode_14273d860* previous = node;
                node = next;
                AddRef_14273d860(next);
                ReleaseRef_14273d860(previous);
            }
        }
    }

    if (!found && sEmptyStateNameC_f != *context)
        found = Internal_VirtualMachine_GetMethod(owner, source, userData, &sEmptyStateNameC_f, output, result);

    ReleaseRef_14273d860(node);
    return found;
}
}   // namespace f4m_14273d860

// @f4 0x14273d9a0
// BSScript::Internal::VirtualMachine::CanCastObject   bsscriptinternalvirtualmachine.cpp:4478
namespace f4m_14273d9b0 {
// src: PC_PDB_2019 0x14273d9b0

class BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* next = other.pPtr;
        T* old = pPtr;
        if (next != old)
        {
            pPtr = next;
            if (next != nullptr)
                _InterlockedIncrement(&next->refCount);
            if (old != nullptr && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* pPtr;
};

class BSFixedString
{
public:
    void* pData;
};

namespace BSScript {

class Object;
class ObjectTypeInfo;
class ErrorLogger;
class IMemoryPagePolicy;
class IObjectHandlePolicy;

class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy() throw();
    virtual bool HandleIsType(unsigned int a_type, unsigned __int64 a_handle) const throw();
    virtual bool GetHandleType(unsigned __int64 a_handle, unsigned int& a_type) const throw();
    virtual bool IsHandleLoaded(unsigned __int64 a_handle) const throw();
    virtual bool IsHandleObjectAvailable(unsigned __int64 a_handle) const throw();
    virtual bool ShouldAttemptToCleanHandle(unsigned __int64 a_handle) const throw();
    virtual unsigned __int64 EmptyHandle() const throw();
};

class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo() throw();

    long refCount;
    BSFixedString sName;
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;
};

class Object
{
public:
    unsigned int bConstructed : 1;
    unsigned int bInitialized : 1;
    unsigned int bValid : 1;
    unsigned int uiRemainingPropsToInit : 29;
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pType;
    BSFixedString sCurrentState;
    void* pLockStructure;
    unsigned __int64 hHandle;
    unsigned int uiRefCountAndHandleLock;
};

} // namespace BSScript

extern "C" {
    unsigned __int64 BSScript_Object_GetHandle(BSScript::Object* object) throw();              // BSScript::Object::GetHandle
    unsigned int BSScript_Object_DecRef(BSScript::Object* object) throw();                  // BSScript::Object::DecRef
    void BSScript_Object_dtor(BSScript::Object* object) throw();                          // BSScript::Object::~Object
    const char* BSFixedString_QString(BSFixedString* string) throw();                      // BSFixedString::QString
    void MemoryManager_UpdateInitState(void* cbuffer, unsigned* uiinitFence) throw();              // MemoryManager::UpdateInitState
    void MemoryManager_Deallocate(void* cbuffer, void* block, bool aligned) throw();          // MemoryManager::Deallocate
}

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

template <>
class BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}

    BSScript::Object* pPtr;
};

namespace BSScript {
namespace Internal {

class VirtualMachine
{
public:
    virtual ~VirtualMachine() throw();
    virtual void V01() throw();
    virtual void V02() throw();
    virtual void V03() throw();
    virtual void V04() throw();
    virtual void V05() throw();
    virtual void V06() throw();
    virtual void V07() throw();
    virtual void V08() throw();
    virtual void V09() throw();
    virtual void V10() throw();
    virtual void V11() throw();
    virtual bool GetTypeIDForScriptObject(const BSFixedString& objectTypeName, unsigned int& typeID) const throw();
    virtual void V12() throw();
    virtual void V13() throw();
    virtual void V14() throw();
    virtual void V15() throw();
    virtual void V16() throw();
    virtual void V17() throw();
    virtual void V18() throw();
    virtual void V19() throw();
    virtual void V20() throw();
    virtual void V21() throw();
    virtual void V22() throw();
    virtual void V23() throw();
    virtual void V24() throw();
    virtual void V25() throw();
    virtual void V26() throw();
    virtual void V27() throw();
    virtual void V28() throw();
    virtual void V29() throw();
    virtual bool FindBoundObject(unsigned __int64 objectHandle, const char* objectTypeName,
        bool allowConst, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& attachedObj,
        bool exactMatch) const throw();

    bool CanCastObject(const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& akObjType,
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& akSourceObj) const;

private:
    char pad00[0x78];
    BSScript::ErrorLogger& rkErrorLogger;
    BSScript::IMemoryPagePolicy& rkMemoryPagePolicy;
    BSScript::IObjectHandlePolicy& rkHandlePolicy;
};

} // namespace Internal
} // namespace BSScript

bool BSScript::Internal::VirtualMachine::CanCastObject(
    const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& akObjType,
    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& akSourceObj) const
{
    bool bCanCast = false;
    BSScript::ObjectTypeInfo* v6 = nullptr;

    if (akSourceObj.pPtr->pType.pPtr != nullptr)
    {
        v6 = akSourceObj.pPtr->pType.pPtr;
        _InterlockedIncrement(&v6->refCount);
        do
        {
            if (bCanCast)
                break;

            BSScript::ObjectTypeInfo* v9 = v6->pParentTypeInfo.pPtr;
            bCanCast = v6 == akObjType.pPtr;
            if (v9 != v6)
            {
                BSScript::ObjectTypeInfo* v10 = v6;
                v6 = v6->pParentTypeInfo.pPtr;
                if (v9 != nullptr)
                    _InterlockedIncrement(&v9->refCount);
                if (v10 != nullptr && _InterlockedDecrement(&v10->refCount) == 0)
                    delete v10;
            }
        } while (v6 != nullptr);
    }

    unsigned __int64 handle = BSScript_Object_GetHandle(akSourceObj.pPtr);
    if (!bCanCast && handle != this->rkHandlePolicy.EmptyHandle())
    {
        BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> kalreadyCreatedObj;
        const char* objectTypeName = BSFixedString_QString(&akObjType.pPtr->sName);

        if (this->FindBoundObject(handle, objectTypeName, true, kalreadyCreatedObj, false)
            && kalreadyCreatedObj.pPtr != nullptr)
        {
            bCanCast = true;
        }
        else
        {
            bCanCast = false;
            unsigned int uitypeID = 0;
            if (this->GetTypeIDForScriptObject(akObjType.pPtr->sName, uitypeID))
                bCanCast = this->rkHandlePolicy.HandleIsType(uitypeID, handle);
        }

        BSScript::Object* alreadyCreated = kalreadyCreatedObj.pPtr;
        if (alreadyCreated != nullptr && BSScript_Object_DecRef(alreadyCreated) == 0)
        {
            BSScript_Object_dtor(alreadyCreated);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, alreadyCreated, false);
        }
    }

    if (v6 != nullptr && _InterlockedDecrement(&v6->refCount) == 0)
        delete v6;

    return bCanCast;
}
}   // namespace f4m_14273d9b0

// @f4 0x14273e090
// BSScript::Internal::VirtualMachine::StackIsFrozen   bsscriptinternalvirtualmachine.cpp:4576
namespace f4m_14273e0a0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Param_14273e0a0 {
    uint8_t unk00[0x6c];
    uint32_t state6c;
    uint8_t unk70[0x30];
    uint8_t sub_a0[8];
};

struct Obj_14273e0a0 {
    uint8_t unk00[0xbdc4];
    BSSpinLock lock;
    uint8_t unkbdcc[0x1c];
    uint8_t sub_bde8[8];
    uint32_t count_bdf0;
};

extern "C" {
void BSTSmartPointer_op_assign_2(void* a, void* b);
void BSTSmartPointer_op_assign_3(void* b, Param_14273e0a0* p);
}

void Internal_VirtualMachine_StackIsFrozen(Obj_14273e0a0* self, Param_14273e0a0* p) {
    p->state6c = 2;
    LockGuard guard(&self->lock);
    BSTSmartPointer_op_assign_2(p->sub_a0, self->sub_bde8);
    BSTSmartPointer_op_assign_3(self->sub_bde8, p);
    ++self->count_bdf0;
}
}   // namespace f4m_14273e0a0

// @f4 0x14273e6f0
// BSScript::Internal::VirtualMachine::StartScriptExecution   bsscriptinternalvirtualmachine.cpp:4643
namespace f4m_14273e700 {
// src: PC_PDB_2019 0x14273e700

extern "C" {
    extern __declspec(thread) unsigned etMemContextS;
    extern unsigned char DAT_1438cc980[];
    extern unsigned DAT_1438cce00;
}

namespace BSScript {
    class IVirtualMachine {};
    class ErrorLogger {};
    class Stack;

    namespace Internal {
        class VirtualMachine;
        class CodeTasklet {
        public:
            virtual ~CodeTasklet() throw();
            volatile long uiRefCount;
            unsigned char pad0C[0x1C];
            unsigned eResumeReason;
            unsigned char pad2C[0x24];
        };
    }

    class Stack {
    public:
        unsigned char pad00[0x88];
        Internal::CodeTasklet* pOwningTasklet;
    };
}

extern "C" BSScript::Internal::CodeTasklet* Internal_CodeTasklet_ctor(
    void* apMem, BSScript::Stack* apStack, BSScript::IVirtualMachine* apVM, BSScript::ErrorLogger* apLogger) throw();

class MemoryManager {
    friend class BSScript::Internal::VirtualMachine;
protected:
    static void UpdateInitState(char* apBuffer, unsigned* apuiInitFence) throw();
public:
    void* Allocate(size_t auiSize, unsigned auiAlignment, bool abAlignmentRequired) throw();
};

namespace BSScript {
    namespace Internal {
        class VirtualMachine : public IVirtualMachine {
        public:
            unsigned char pad00[0x80];
            ErrorLogger* pErrorLogger;

            void PushTask(CodeTasklet* apTasklet) throw();
            bool StartScriptExecution(Stack* apStack);
        };
    }
}

struct SavedContext { unsigned value; };
struct TaskRef { BSScript::Internal::CodeTasklet* ptr; };

bool BSScript::Internal::VirtualMachine::StartScriptExecution(BSScript::Stack* apStack) {
    SavedContext saved;
    saved.value = etMemContextS;
    etMemContextS = 0x13;

    TaskRef task;
    task.ptr = apStack->pOwningTasklet;
    if (task.ptr) {
        _InterlockedIncrement(&task.ptr->uiRefCount);
        task.ptr->eResumeReason = 5;
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(DAT_1438cc980), &DAT_1438cce00);
        }
        void* pMem = reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(sizeof(CodeTasklet), 0, false);
        if (pMem) {
            CodeTasklet* pNew = Internal_CodeTasklet_ctor(pMem, apStack, this, pErrorLogger);
            if (pNew) {
                _InterlockedIncrement(&pNew->uiRefCount);
                task.ptr = pNew;
            }
        }
        task.ptr->eResumeReason = 2;
    }

    PushTask(task.ptr);
    if (_InterlockedExchangeAdd(&task.ptr->uiRefCount, -1) - 1 == 0) {
        delete task.ptr;
    }

    etMemContextS = saved.value;
    return true;
}
}   // namespace f4m_14273e700

// @f4 0x14273fbd0
// BSScript::Internal::VirtualMachine::PostCachedErrorToLogger   bsscriptinternalvirtualmachine.cpp:4667
namespace f4m_14273fbe0 {
struct Context_14273fbe0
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
    void* handler;  
};

struct Capture_14273fbe0
{
    void* text;      
    uint32_t* code;  
};

struct Message_14273fbe0
{
    void* vtable;                
    Capture_14273fbe0* capture;  
};

struct Object_14273fbe0
{
    void* data; 
};

struct Locals_14273fbe0
{
    Capture_14273fbe0 capture;   
    Message_14273fbe0 message;   
    Object_14273fbe0 str;   
};

extern uint8_t DAT_14307f8f0;

extern "C" void BSScript_ICachedErrorMessage_ctor(void* destination, void* text, uint32_t code);
extern "C" void BSFixedString_ctor(Object_14273fbe0* result);
extern "C" void BSScript_ErrorLogger_PostCachedError(void* handler, Message_14273fbe0* message, uint32_t code);
extern "C" void BSFixedString_dtor(Object_14273fbe0* str);
extern "C" void BSScript_ICachedErrorMessage_dtor(Message_14273fbe0* message);

void Internal_VirtualMachine_PostCachedErrorToLogger(Context_14273fbe0* context, void* text, uint32_t code)
{
    void* handler = context->handler;
    Locals_14273fbe0 locals;

    locals.capture.code = &code;
    uint32_t savedCode = code;
    locals.capture.text = text;

    BSScript_ICachedErrorMessage_ctor(&locals.message, text, code);
    locals.message.vtable = &DAT_14307f8f0;
    locals.message.capture = &locals.capture;

    BSFixedString_ctor(&locals.str);
    BSScript_ErrorLogger_PostCachedError(handler, &locals.message, savedCode);
    BSFixedString_dtor(&locals.str);
    BSScript_ICachedErrorMessage_dtor(&locals.message);
}
}   // namespace f4m_14273fbe0

// @f4 0x14273fc60
// BSScript::Internal::VirtualMachine::PostCachedErrorToLogger   bsscriptinternalvirtualmachine.cpp:4685
namespace f4m_14273fc70 {
extern unsigned char DAT_14307f908[];
void BSFixedString_ctor(__int64);
void BSFixedString_dtor(__int64);
void BSScript_ICachedErrorMessage_ctor(__int64);
void BSScript_ICachedErrorMessage_dtor(__int64);
void BSScript_ErrorLogger_PostCachedError(__int64, __int64, int);

void Internal_VirtualMachine_PostCachedErrorToLogger_2(__int64 a0, __int64 a1, unsigned int a2, unsigned int a3)
{
    struct { __int64 q[7]; } lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v1038;
    unsigned int v1039;
    __int64 v1040;
    __int64 v1054;
    __int64 v1068;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 128));
    v1005 = (__int64)((__int64)&a2);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)((__int64)(a0));
    *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)((__int64)(v1005));
    v1006 = (__int64)((__int64)&a3);
    v1007 = (__int64)((__int64)&lframe);
    v1008 = (unsigned int)((unsigned int)(a3));
    *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)((__int64)(a1));
    *(__int64*)((char*)((__int64)&lframe) + 48) = (__int64)((__int64)(v1006));
    BSScript_ICachedErrorMessage_ctor((__int64)(v1007));
    v1022 = (__int64)((__int64)DAT_14307f908);
    v1023 = (__int64)((__int64)&lframe + (__int64)16);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1022);
    v1024 = (__int64)((__int64)&lframe + (__int64)24);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1024);
    BSFixedString_ctor((__int64)(v1023));
    v1038 = (__int64)((__int64)&lframe);
    v1039 = (unsigned int)(v1008);
    v1040 = (__int64)(v1004);
    BSScript_ErrorLogger_PostCachedError((__int64)(v1040), (__int64)(v1038), (int)((int)(v1039)));
    v1054 = (__int64)((__int64)&lframe + (__int64)16);
    BSFixedString_dtor((__int64)(v1054));
    v1068 = (__int64)((__int64)&lframe);
    BSScript_ICachedErrorMessage_dtor((__int64)(v1068));
    return;
}
}   // namespace f4m_14273fc70

// @f4 0x1427415f0
// BSScript::Internal::VirtualMachine::ForceFullGarbageCollection   bsscriptinternalvirtualmachine.cpp:5148
namespace f4m_142741600 {
struct MemoryContextMarker
{
    uint32_t savedContext;
    explicit MemoryContextMarker(uint32_t context) : savedContext(etMemContextS) { etMemContextS = context; }
};

struct SpinCounter
{
    uint32_t spins;
};

struct ObjectCleanupFunctor
{
};

struct DetachedScriptArray
{
    BSTArrayBase base;
    void *data;
};

bool BSScript_Internal_ProcessCleanup(float budget, DetachedScriptArray *scripts, unsigned int *nextToClean, ObjectCleanupFunctor *functor, const char *name, void *vm);

namespace BSScript {
namespace Internal {

class VirtualMachine
{
public:
    void ForceFullGarbageCollection();

private:
    bool ProcessArrayCleanup(float budget);
    bool ProcessStructCleanup(float budget);
    bool ProcessUnneededObjectCleanup(float budget);

    char reserved0[0xbdf8];
    BSSpinLock kAttachedScriptsLock;
    char reserved1[0x30];
    unsigned int uiNextObjectToClean;
    char reserved2[8];
    DetachedScriptArray kDetachedScripts;
};

// src: PC_PDB_2019 0x142741600
void VirtualMachine::ForceFullGarbageCollection()
{
    bool more = true;
    while (more) {
        bool objectsLeft = ProcessUnneededObjectCleanup(0.0f);
        MemoryContextMarker context(20);
        DWORD threadId = GetCurrentThreadId();
        if (kAttachedScriptsLock.owningThread == threadId) {
            _InterlockedIncrement((long *)&kAttachedScriptsLock.lockCount);
        } else {
            SpinCounter counter;
            counter.spins = 0;
            while (_InterlockedCompareExchange((long *)&kAttachedScriptsLock.lockCount, 1, 0) != 0) {
                if (counter.spins < 10000) {
                    ++counter.spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
            }
            kAttachedScriptsLock.owningThread = threadId;
            _mm_mfence();
        }
        ObjectCleanupFunctor functor;
        bool cleaned = BSScript_Internal_ProcessCleanup(0.0f, &kDetachedScripts, &uiNextObjectToClean, &functor, "Object", this);
        kAttachedScriptsLock.Unlock();
        etMemContextS = context.savedContext;
        more = cleaned || objectsLeft;
        more = ProcessArrayCleanup(0.0f) || more;
        more = ProcessStructCleanup(0.0f) || more;
    }
}

}
}
}   // namespace f4m_142741600

// @f4 0x142741780
// BSScript::Internal::VirtualMachine::AdjustLocks   bsscriptinternalvirtualmachine.cpp:5170
namespace f4m_142741790 {
namespace BSScript {
class Stack;
namespace Internal { class VirtualMachine; }
class Object {
    friend class Internal::VirtualMachine;
private:
    bool TryLockForRunning(Stack* apStack);
    void UnlockForRunning(Stack* apStack);
};
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class P = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
    T* get() const { return ptr; }
};

namespace BSScript { namespace Internal {
class VirtualMachine {
public:
    bool AdjustLocks(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apSelfToLock, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apSelfToUnlock, BSScript::Stack* apStack, bool& abSelfWasLocked) const;
};

// src: PC_PDB_2019 0x142741790
bool VirtualMachine::AdjustLocks(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apSelfToLock, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apSelfToUnlock, BSScript::Stack* apStack, bool& abSelfWasLocked) const
{
    bool result = true;
    abSelfWasLocked = false;
    if (apSelfToLock.get() != apSelfToUnlock.get()) {
        if (apSelfToUnlock.get())
            apSelfToUnlock.get()->UnlockForRunning(apStack);
        if (apSelfToLock.get()) {
            if (apSelfToLock.get()->TryLockForRunning(apStack))
                abSelfWasLocked = true;
            else
                result = false;
        }
    }
    return result;
}
}}
}   // namespace f4m_142741790

// @f4 0x142741800
// BSScript::Internal::VirtualMachine::GetObjectTypeImpl   bsscriptinternalvirtualmachine.cpp:5198
namespace f4m_142741810 {
namespace BSCRC32 { void GenerateCRC(unsigned int &, unsigned __int64, unsigned int); }
bool Internal_VirtualMachine_GetObjectTypeImpl(uint8_t *self,uint8_t *a1, uint8_t *a2);

bool BSTScatterTableKernel_GetAt(uint8_t *, uint8_t *, uint32_t, uint8_t *, uint8_t *);

struct StateHolder40 {
    uint8_t pad[0x40];
    volatile uint32_t flags;
};
inline uint32_t GetState40(int64_t p) { return ((StateHolder40 *)p)->flags & 3; }
inline bool IsState2Or3(int64_t p) { return GetState40(p) - 2 <= 1; }
inline bool IsState3(int64_t p) { return GetState40(p) == 3; }

bool Internal_VirtualMachine_GetObjectTypeImpl(uint8_t *self,uint8_t *a1, uint8_t *a2)
{
    int *v1;
    uint64_t *v2;
    bool v3;
    char v4;
    uint32_t home_8;
    uint32_t home_18;

    v2 = *(uint64_t **)a2;
    if (v2 != (uint64_t *)0x0) {
        *(uint64_t *)a2 = 0;
        v1 = (int *)(v2 + 1);
        if (_InterlockedDecrement((long *)&*v1) == 0) {
            (*(void (**)(uint64_t *, uint64_t))*v2)(v2,1);
        }
    }
    BSCRC32::GenerateCRC(*(unsigned int *)(&home_8), *(uint64_t *)a1, 0);
    v3 = BSTScatterTableKernel_GetAt ((uint8_t *)(self + 0x170), *(uint8_t **)(self + 400),home_8,a1,a2);
    bool result = false;
    if (((!v3) || (*(int64_t *)a2 == 0)) || (!IsState2Or3(*(int64_t *)a2))) {
        *(bool *)(self + 0xf0) = false;
        v4 = (*(char (**)(uint8_t *, uint8_t *))(*(int64_t *)(self + 200) + 0x18))(self + 200,a1);
        if (v4 == '\0') goto LAB_1427418fe;
        BSCRC32::GenerateCRC(*(unsigned int *)(&home_18), *(uint64_t *)a1, 0);
        BSTScatterTableKernel_GetAt ((uint8_t *)(self + 0x170), *(uint8_t **)(self + 400),home_18,a1,a2);
    }
    {
        int64_t task = *(int64_t *)a2;
        if (IsState2Or3(task) && IsState3(task)) {
            result = true;
        }
    }
LAB_1427418fe:
    if (!result) {
        v2 = *(uint64_t **)a2;
        if (v2 != (uint64_t *)0x0) {
            *(uint64_t *)a2 = 0;
            v1 = (int *)(v2 + 1);
            if (_InterlockedDecrement((long *)&*v1) == 0) {
                (*(void (**)(uint64_t *, uint64_t))*v2)(v2,1);
            }
        }
}
    return result;
}
}   // namespace f4m_142741810

// @f4 0x142741a80
// BSScript::Internal::VirtualMachine::GetStructTypeImpl   bsscriptinternalvirtualmachine.cpp:5234
namespace f4m_142741a90 {
// BSScript::Internal::VirtualMachine::GetStructTypeImpl (0x142741a90): looks the struct type of a name up and links
// the name first when the map does not hold a linked type for it yet.

// BSCRC32::GenerateCRC  // src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount
{
};

namespace BSScript
{
    class StructTypeInfo;

    // BSTSmartPointer<T, RefCountPolicy>: the intrusive pointer to a script type.  // src: PC_PDB_2019
    template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
    class BSTSmartPointer
    {
    public:
        // Drops the reference and deletes the object with the last one.
        void Clear()
        {
            T* pOld = pPtr;
            if (pOld)
            {
                pPtr = 0;
                if (!_InterlockedDecrement(&pOld->uiRefCount))
                    delete pOld;
            }
        }

        T* pPtr;    // 0x00
    };

    // How far the linking of a script type has come.  // src: PDB 1.10.155
    enum LinkValidState
    {
        kNotLinked = 0,
        kCurrentlyLinking = 1,
        kLinkedInvalid = 2,
        kLinkedValid = 3
    };

    // The type information of a script struct.  // src: PDB 1.10.155
    class StructTypeInfo
    {
    public:
        virtual ~StructTypeInfo();

        // Linked, and so usable by a script.
        bool IsLinked() const { return eLinkedValid == kLinkedInvalid || eLinkedValid == kLinkedValid; }

        volatile long uiRefCount;         // 0x08
        char cPad0C[0x5C];                // 0x0c
        LinkValidState eLinkedValid;      // 0x68
    };

    class ILoader;

    // Loads and links the script types a name needs.  // src: PDB 1.10.155
    class LinkerProcessor
    {
    public:
        virtual ~LinkerProcessor();
        virtual LinkerProcessor* Clone();                      // 0x08
        virtual void SetLoader(ILoader* apLoader);             // 0x10
        virtual bool Process(const BSFixedString& asName);     // 0x18

        char cPad08[0x20];      // 0x08
        bool bForceReload;      // 0x28
        char cPad29[0x07];      // 0x29
    };

    namespace Internal
    {
        typedef BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> StructTypePtr;

        struct ScatterTableKernel;

        // BSTScatterTableKernel<...>::GetAt<StructTypePtr>, which the kernel hands its own table to.
        // src: PC_PDB_2019 0x142752880
        extern bool BSTScatterTableKernel_GetAt_2(ScatterTableKernel* apKernel, void* apEntries, unsigned int auiHash,
                                  const BSFixedString& arKey, StructTypePtr& arValue);

        // The entry table a BSTHashMap searches.  // src: PDB 1.10.155
        struct ScatterTableKernel
        {
            // Hands back the value stored under a hash and a name; false when the table holds no such name.
            bool GetAt(unsigned int auiHash, const BSFixedString& arKey, StructTypePtr& arValue)
            {
                return BSTScatterTableKernel_GetAt_2(this, pEntries, auiHash, arKey, arValue);
            }

            char cPad00[0x20];    // 0x00
            void* pEntries;       // 0x20
        };

        // BSTHashMap<BSFixedString, StructTypePtr, BSTDefaultScatterTable>: the struct types by name.
        // src: PDB 1.10.155
        struct StructTypeMap
        {
            char cPad00[0x08];          // 0x00
            ScatterTableKernel kKernel; // 0x08
        };

        // The script virtual machine.  // src: PDB 1.10.155
        class VirtualMachine
        {
        private:
            bool GetStructTypeImpl(const BSFixedString& asName, StructTypePtr& arStructType);

            char cPad000[0xC8];             // 0x000
            LinkerProcessor kLinker;        // 0x0c8
            char cPad0F8[0xA0];             // 0x0f8
            StructTypeMap kStructTypeMap;   // 0x198
        };
    }
}

// src: PC_PDB_2019 0x142741a90
bool BSScript::Internal::VirtualMachine::GetStructTypeImpl(const BSFixedString& asName,
                                                          BSScript::Internal::StructTypePtr& arStructType)
{
    bool bResult = true;
    arStructType.Clear();

    unsigned int uiNameHash;
    BSCRC32::GenerateCRC(uiNameHash, reinterpret_cast<unsigned __int64>(asName.pData), 0);

    if (!kStructTypeMap.kKernel.GetAt(uiNameHash, asName, arStructType) || arStructType.pPtr == nullptr
        || !arStructType.pPtr->IsLinked())
    {
        kLinker.bForceReload = false;
        bResult = false;
        if (kLinker.Process(asName))
        {
            // Q14: the 16-byte alignment puts this hash in the argument home slot the original uses for it.
            __declspec(align(16)) unsigned int uiLinkedHash;
            BSCRC32::GenerateCRC(uiLinkedHash, reinterpret_cast<unsigned __int64>(asName.pData), 0);
            kStructTypeMap.kKernel.GetAt(uiLinkedHash, asName, arStructType);

            if (arStructType.pPtr != nullptr && arStructType.pPtr->IsLinked()
                && arStructType.pPtr->eLinkedValid == kLinkedValid)
                bResult = true;
        }

        if (!bResult)
            arStructType.Clear();
    }

    return bResult;
}
}   // namespace f4m_142741a90

// @f4 0x142741bb0
// BSScript::Internal::VirtualMachine::AttemptStackThaw   bsscriptinternalvirtualmachine.cpp:5874
namespace f4m_142741bc0 {
// src: PC_PDB_2019 0x142741bc0 BSScript::Internal::VirtualMachine::AttemptStackThaw

extern "C" uint32_t _tls_index;
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t etMemContextS;
struct MemoryContextScope {  // src: reasoned
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }
    int32_t saved;
};

class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    const char* data;
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RC = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer { public: T* pPtr; };

extern const char DAT_14307eb30[];

namespace BSScript {
class Stack;
class Object {
private:
    bool TryLockForRunning(Stack* apStack) throw();
    friend class Internal_VMFriend;
public:
    bool TryLock(Stack* s) { return TryLockForRunning(s); }
};
class Variable {
public:
    const BSTSmartPointer<Object>& AsObjectReference() const throw();
    void* type; void* value;
};
struct StackFrame { char pad[0x28]; Variable kSelf; };  // src: reasoned
namespace Internal { class CodeTasklet { public: char pad[0x28]; int eResumeReason; }; }  // src: reasoned
class Stack {
public:
    char pad[0x60];
    StackFrame* pTop;           // 0x60
    int eState;                 // 0x68
    int eFreezeState;           // 0x6c
    char pad2[0x18];
    Internal::CodeTasklet* spOwningTasklet; // 0x88
};
class ICachedErrorMessage;
namespace Internal { class VirtualMachine; }
class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError, kFatal };
private:
    void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity) throw();
    friend class Internal::VirtualMachine;
};
void FormatError(Stack* apStack, const char* apFormat, ErrorLogger::Severity aeSeverity, char* apBuffer, unsigned int auiBufferSize) throw();
class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
    virtual void GetErrorMsg(BSFixedString& out) const = 0;
};
namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T m) throw() : msg(m) {}
    virtual void GetErrorMsg(BSFixedString& out) const;
    T msg;
    BSFixedString str;
};
}
namespace Internal {
class VirtualMachine {
public:
    bool AttemptStackThaw(Stack* apStack);
    void PushTask(CodeTasklet* apTask) throw();
    char pad[0x80];
    ErrorLogger* rkErrorLogger;  // 0x80
};

bool VirtualMachine::AttemptStackThaw(Stack* apStack)
{
    if (apStack->pTop) {
        const BSTSmartPointer<Object>& spObj = apStack->pTop->kSelf.AsObjectReference();
        MemoryContextScope scope(0x13);
        if (!spObj.pPtr || spObj.pPtr->TryLock(apStack)) {
            CodeTasklet* pTask = apStack->spOwningTasklet;
            if (pTask) {
                pTask->eResumeReason = 4;
                PushTask(pTask);
                apStack->eFreezeState = 0;
            } else {
                char buffer[1024];
                FormatError(apStack, DAT_14307eb30, ErrorLogger::kError, buffer, 1024);
                ErrorLogger* pLogger = rkErrorLogger;
                pLogger->PostCachedError(CachedErrorMessageImpl<char*>(buffer), ErrorLogger::kError);
            }
        }
        scope.Restore();
    }
    return true;
}
}
}
}   // namespace f4m_142741bc0

// @f4 0x1427425a0
// BSScript::Internal::VirtualMachine::EmptyStack   bsscriptinternalvirtualmachine.cpp:6024
namespace f4m_1427425b0 {
struct Node_1427425b0 {
    char pad00[8];
    Node_1427425b0* next;  // 08
    char pad10[0x18];
    char key[8];           // 28
};
struct Object_1427425b0 {
    char pad00[0x60];
    Node_1427425b0* nodes;  // 60
};
void** BSScript_Variable_AsObjectReference(void* key);
void BSScript_Object_UnlockForRunning(void* handle, Object_1427425b0* object);
void BSScript_Stack_PopFrame(Object_1427425b0* object);

// For each node: releases the handle its key resolves to (BSScript_Object_UnlockForRunning), then runs BSScript_Stack_PopFrame.
void Internal_VirtualMachine_EmptyStack(void* self, Object_1427425b0* object)
{
    Node_1427425b0* node = object->nodes;
    while (node) {
        void** handle = BSScript_Variable_AsObjectReference(node->key);
        if (*handle) {
            BSScript_Object_UnlockForRunning(*handle, object);
        }
        node = node->next;
        BSScript_Stack_PopFrame(object);
    }
}
}   // namespace f4m_1427425b0

// @f4 0x142742600
// BSScript::Internal::VirtualMachine::CleanUpStack   bsscriptinternalvirtualmachine.cpp:6043
namespace f4m_142742610 {
class HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, bool alignedBlock);

extern __declspec(thread) uint32_t etMemContextS;
extern const void* DAT_142d8dfc8[];

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

void BSCRC32_GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);

struct Stack
{
    long refCount;
    uint8_t unk04[0x7c];
    uint32_t stackID;
};

void BSScript_Stack_dtor(Stack* stack);

// Counted pointer to a stack, released by hand.
struct StackPointer
{
    Stack* object;

    void Release()
    {
        Stack* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
        {
            BSScript_Stack_dtor(current);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, current, false);
        }
    }
};

// Receives the value of a removed table entry.
struct StackPointerOut
{
    StackPointer* target;
};

struct StackTableEntry;

struct StackTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t unk0c;
    StackTableEntry* sentinel;
    uint64_t unk18;
    StackTableEntry* entries;

    bool BSTScatterTableKernel_ConditionalRemoveAt(StackTableEntry* table, uint32_t hash, const uint32_t& key, StackPointerOut& out);

    bool Remove(const uint32_t& key, StackPointer& value)
    {
        uint32_t crc;
        BSCRC32_GenerateCRC(crc, key, 0);
        StackPointerOut out = { &value };
        return BSTScatterTableKernel_ConditionalRemoveAt(entries, crc, key, out);
    }
};

struct CachedString
{
    const char* data;
};

void BSFixedString_ctor(CachedString* text);
void BSFixedString_dtor(CachedString* text);

// Error message whose text is a captured buffer.
struct ErrorMessage
{
    const void* const* vtable;
    const char* text;
    CachedString message;
};

void BSScript_ICachedErrorMessage_ctor(ErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(ErrorMessage* message);

struct ErrorLogger
{
    void BSScript_ErrorLogger_PostCachedError(ErrorMessage* message, uint32_t severity);
};

struct SavedContext
{
    uint32_t value;
};

struct SpinLockScope
{
    BSSpinLock* lock;

    void Unlock()
    {
        lock->Unlock();
    }
};

struct VirtualMachine
{
    uint8_t unk00[0x80];
    ErrorLogger* errorLogger;
    uint8_t unk88[0xbd58 - 0x88];
    BSSpinLock stackLock;
    uint8_t unkbd60[8];
    StackTable stacks;

    void Internal_VirtualMachine_CleanUpStack(Stack* stack);
};

// Drops a finished stack from the table of live stacks, warning when it is not there.
void VirtualMachine::Internal_VirtualMachine_CleanUpStack(Stack* stack)
{
    if (stack)
    {
        SpinLockScope scope = { &stackLock };
        BSSpinLock_Lock(scope.lock, 0);
        uint32_t stackID = stack->stackID;
        uint32_t key = stackID;
        StackPointer removed = { 0 };
        if (!stacks.Remove(key, removed) || !removed.object)
        {
            SavedContext saved = { etMemContextS };
            etMemContextS = 0x12;
            char buffer[1024];
            FormatTextBuffer(buffer, sizeof(buffer), "warning: stack id %u has already been cleaned up - ignoring cleanup request", stackID);
            ErrorLogger* logger = errorLogger;
            ErrorMessage message;
            BSScript_ICachedErrorMessage_ctor(&message);
            message.vtable = DAT_142d8dfc8;
            message.text = buffer;
            BSFixedString_ctor(&message.message);
            logger->BSScript_ErrorLogger_PostCachedError(&message, 1);
            BSFixedString_dtor(&message.message);
            BSScript_ICachedErrorMessage_dtor(&message);
            etMemContextS = saved.value;
        }
        removed.Release();
        if (scope.lock)
            scope.Unlock();
    }
}
}   // namespace f4m_142742610

// @f4 0x1427427f0
// BSScript::Internal::VirtualMachine::CleanUpScriptList   bsscriptinternalvirtualmachine.cpp:6066
namespace f4m_142742800 {
// A small array that keeps its single element in the data field until it grows.
struct TaggedArray
{
    unsigned int m_size;      // 0x00
    unsigned int m_capacity;  // 0x04
    union
    {
        void* m_data;         // 0x08, heap block while m_size > 1
        void* m_inline;       // 0x08, the one inline element otherwise
    };

    void* At(unsigned int index)
    {
        void** items = m_size > 1 ? (void**)m_data : &m_inline;
        return items[index];
    }
};

extern "C" void BSScript_Object_ClearRefVariables(void* item);
extern "C" void BSTSmallSharedArray_Clear(TaggedArray* items);

// Releases every tagged object the array holds, then frees the array itself.
void Internal_VirtualMachine_CleanUpScriptList(void* unused, TaggedArray* items)
{
    for (unsigned int i = 0; i < items->m_size; ++i)
    {
        unsigned long long item = (unsigned long long)items->At(i) & ~1ULL;
        if (item)
            BSScript_Object_ClearRefVariables((void*)item);
    }
    BSTSmallSharedArray_Clear(items);
}
}   // namespace f4m_142742800

// @f4 0x142746370
// BSScript::Internal::VirtualMachine::SaveStructTable   bsscriptinternalvirtualmachine.cpp:6936
namespace f4m_142746380 {
struct FixedString_142746380
{
    const char* data;
};

void BSFixedString_ctor(FixedString_142746380* self) throw();
void BSFixedString_dtor(FixedString_142746380* self) throw();
void BSScript_ICachedErrorMessage_dtor(void* self) throw();

namespace BSScript {

class __declspec(novtable) ErrorMessageBase_FUN_14270a120
{
public:
    ErrorMessageBase_FUN_14270a120() throw();
    virtual void Dummy0() = 0;
    virtual void Dummy1() = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ErrorMessageBase_FUN_14270a120
{
public:
    CachedErrorMessageImpl(T v) throw() : value(v) { BSFixedString_ctor(&text); }
    virtual void Dummy0() {}
    virtual void Dummy1() {}
    T value;
    FixedString_142746380 text;
};

template class CachedErrorMessageImpl<const char*>;

}

// Save-game buffer written through a cursor.
struct SaveBuffer_142746380
{
    char pad00[0x10];
    char* cursor;               // 0x10
};

class SaveStorage_142746380
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual int Write(uint32_t size, const void* data);

    char pad08[8];
    SaveBuffer_142746380* buffer;   // 0x10
    bool buffered;                  // 0x18
};

int BSStorage_PrepareStreamBuffer(SaveStorage_142746380* storage, uint32_t size);   // reserve buffer space

inline int WriteValue(SaveStorage_142746380* storage, const uint32_t& value)
{
    int result;
    if (storage->buffered && storage->buffer) {
        result = BSStorage_PrepareStreamBuffer(storage, sizeof(value));
        if (result == 0) {
            SaveBuffer_142746380* buffer = storage->buffer;
            *reinterpret_cast<uint32_t*>(buffer->cursor) = value;
            buffer->cursor += sizeof(value);
        }
    } else {
        result = storage->Write(sizeof(value), &value);
    }
    return result;
}

class VirtualMachine_142746380;
struct StructType_142746380;

struct StructSaver_142746380
{
    int lambda_7f79f4e6_op_call(StructType_142746380* const* type);

    VirtualMachine_142746380* vm;
    bool* success;
    SaveStorage_142746380* storage;
};

class VirtualMachine_142746380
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
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk60();
    virtual void LogError(const void* message, int severity);

    bool Internal_VirtualMachine_SaveStructTable(SaveStorage_142746380* storage);

    StructType_142746380* const* beginTypes() const { return typeCount == 0 ? 0 : types; }
    StructType_142746380* const* endTypes() const { return typeCount == 0 ? 0 : types + typeCount; }

    char pad0008[0xbe68 - 0x08];
    StructType_142746380** types;       // 0xbe68
    uint32_t typeCapacity;              // 0xbe70
    uint32_t pad0be74;
    uint32_t typeCount;                 // 0xbe78
    char pad0be7c[0xbff0 - 0xbe7c];
    uint32_t structCount;               // 0xbff0
};

bool VirtualMachine_142746380::Internal_VirtualMachine_SaveStructTable(SaveStorage_142746380* storage)
{
    uint32_t count = structCount;
    bool success = WriteValue(storage, count) == 0;
    if (success) {
        StructSaver_142746380 saver = { this, &success, storage };
        StructType_142746380* const* it = beginTypes();
        StructType_142746380* const* last = endTypes();
        for (; it != last; ++it) {
            if (saver.lambda_7f79f4e6_op_call(it) != 1)
                break;
        }
    }
    if (!success) {
        Internal::CachedErrorMessageImpl<const char*> msg("Unable to write struct table to save game");
        LogError(&msg, 2);
        BSFixedString_dtor(&msg.text);
        BSScript_ICachedErrorMessage_dtor(&msg);
    }
    return success;
}

}
}   // namespace f4m_142746380

// @f4 0x142748850
// BSScript::Internal::VirtualMachine::SaveArrays   bsscriptinternalvirtualmachine.cpp:7481
namespace f4m_142748860 {
extern "C" {
extern char DAT_142d8dce0;
}

struct BSFixedString {
    void* data;
    ~BSFixedString();
};

extern "C" BSFixedString* BSFixedString_ctor(BSFixedString* str);
extern "C" void BSScript_ICachedErrorMessage_ctor(void* message);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* message);
extern "C" int Internal_WriteArraysFunctor_op_call(void* context, void* element);

struct ScriptVm {
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual void slot18() = 0;
    virtual void slot19() = 0;
    virtual void slot20() = 0;
    virtual void slot21() = 0;
    virtual void slot22() = 0;
    virtual void slot23() = 0;
    virtual void slot24() = 0;
    virtual void slot25() = 0;
    virtual void slot26() = 0;
    virtual void slot27() = 0;
    virtual void slot28() = 0;
    virtual void slot29() = 0;
    virtual void slot30() = 0;
    virtual void slot31() = 0;
    virtual void slot32() = 0;
    virtual void slot33() = 0;
    virtual void slot34() = 0;
    virtual void slot35() = 0;
    virtual void slot36() = 0;
    virtual void slot37() = 0;
    virtual void slot38() = 0;
    virtual void slot39() = 0;
    virtual void slot40() = 0;
    virtual void slot41() = 0;
    virtual void slot42() = 0;
    virtual void slot43() = 0;
    virtual void slot44() = 0;
    virtual void slot45() = 0;
    virtual void slot46() = 0;
    virtual void slot47() = 0;
    virtual void slot48() = 0;
    virtual void slot49() = 0;
    virtual void slot50() = 0;
    virtual void slot51() = 0;
    virtual void slot52() = 0;
    virtual void slot53() = 0;
    virtual void slot54() = 0;
    virtual void slot55() = 0;
    virtual void slot56() = 0;
    virtual void slot57() = 0;
    virtual void slot58() = 0;
    virtual void slot59() = 0;
    virtual void slot60() = 0;
    virtual void postError(void* message, int severity) = 0;
};

struct PendingArrays {
    void** data;
    char pad[0xbea0 - 0xbe98];
    uint32_t count;

    void** begin() const { void** p = nullptr; if (count) p = data; return p; }
    void** end() const { void** p = nullptr; if (count) p = data + count; return p; }
};

struct SaveData {
    char pad0[0x18];
    void* context;
    char pad1[0xbe90 - 0x20];
    PendingArrays pending;
};

struct WriteContext {
    void* first;
    void* second;
    void* vm;
    bool success;
};

bool Internal_VirtualMachine_SaveArrays(SaveData* self, void* arg2) {
    WriteContext ctx;
    uintptr_t p = self ? reinterpret_cast<uintptr_t>(&self->context) : 0;
    ctx.second = reinterpret_cast<void*>(p);
    uint32_t count = self->pending.count;
    ctx.first = arg2;
    ctx.vm = self;
    ctx.success = true;

    void** it = self->pending.begin();
    void** end = self->pending.end();
    if (it != end) {
        do {
            if (Internal_WriteArraysFunctor_op_call(&ctx, it) != 1)
                break;
            ++it;
        } while (it != end);

        bool result = ctx.success;
        if (!result) {
            BSScript_ICachedErrorMessage_ctor(&ctx);
            ctx.first = &DAT_142d8dce0;
            BSFixedString* text = reinterpret_cast<BSFixedString*>(&ctx.vm);
            ctx.second = const_cast<char*>("Unable to write arrays to save game");
            BSFixedString_ctor(text);
            reinterpret_cast<ScriptVm*>(self)->postError(&ctx, 2);
            text->~BSFixedString();
            BSScript_ICachedErrorMessage_dtor(&ctx);
        }
        return result;
    }
    return true;
}
}   // namespace f4m_142748860

// @f4 0x1427496f0
// BSScript::Internal::VirtualMachine::SaveFuncMsgQueue   bsscriptinternalvirtualmachine.cpp:7645
namespace f4m_142749700 {
struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual int vf5(int, void*);
};

struct StreamBuffer
{
    uint8_t pad0[0x10];
    uint32_t* pWrite;
};

struct StorageFields
{
    uint8_t pad0[0x10];
    StreamBuffer* pStreamBuffer;
    uint8_t bUseStreamBuffer;
};

struct VirtualMachineFields
{
    uint8_t pad0[0x18];
    uint8_t saveLoadInterface;
    uint8_t pad19[0x8247];
    uint8_t kFuncMsgQueue;
    uint8_t pad8261[0x27];
    uint8_t kOverflowFuncMsgArray;
    uint8_t pad8289[0x2f];
    uint32_t uiWaitingFunctionMessages;
};

struct VirtualMachine
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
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
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61(void*, int);

    bool Internal_VirtualMachine_SaveFuncMsgQueue(Object& akStorage);
};

struct WriteFunctor
{
    void* pStorage;
    void* pInterface;
    union
    {
        bool bSuccess;
        BSFixedString kText;
    };
};

extern unsigned char DAT_142d8dce0[];
extern unsigned char DAT_14307f628[];

int BSStorage_PrepareStreamBuffer(Object*, uint64_t) throw();
void* BSFixedString_ctor(void*);
void BSFixedString_dtor(void*) throw();
void BSScript_ICachedErrorMessage_ctor(void*) throw();
void BSScript_ICachedErrorMessage_dtor(void*) throw();
void BSTArray_ForEach(void*, void*) throw();
void BSTCommonLLMessageQueue_ForEach(void*, void*) throw();

bool VirtualMachine::Internal_VirtualMachine_SaveFuncMsgQueue(Object& akStorage)
{
    VirtualMachineFields* fields = reinterpret_cast<VirtualMachineFields*>(this);
    StorageFields* storage = reinterpret_cast<StorageFields*>(&akStorage);
    uint32_t count = fields->uiWaitingFunctionMessages;
    WriteFunctor kwriteFunctor;
    int result;

    if (storage->bUseStreamBuffer != 0 && storage->pStreamBuffer != 0)
    {
        result = BSStorage_PrepareStreamBuffer(&akStorage, 4);
        if (result == 0)
        {
            StreamBuffer* buffer = (&storage->pStreamBuffer)[0];
            *buffer->pWrite = count;
            ++buffer->pWrite;
        }
    }
    else
    {
        result = akStorage.vf5(4, &count);
    }

    bool bSuccess = result == 0;
    if (bSuccess)
    {
        kwriteFunctor.pStorage = &akStorage;
        kwriteFunctor.bSuccess = true;
        kwriteFunctor.pInterface = &fields->saveLoadInterface;
        BSTCommonLLMessageQueue_ForEach(&fields->kFuncMsgQueue, &kwriteFunctor);
        BSTArray_ForEach(&fields->kOverflowFuncMsgArray, &kwriteFunctor);
        bSuccess = kwriteFunctor.bSuccess;
        if (!bSuccess)
        {
            BSScript_ICachedErrorMessage_ctor(&kwriteFunctor);
            kwriteFunctor.pStorage = DAT_142d8dce0;
            kwriteFunctor.pInterface = DAT_14307f628;
            BSFixedString_ctor(&kwriteFunctor.kText);
            vf61(&kwriteFunctor, 2);
            BSFixedString_dtor(&kwriteFunctor.kText);
            BSScript_ICachedErrorMessage_dtor(&kwriteFunctor);
        }
    }
    return bSuccess;
}
}   // namespace f4m_142749700

// @f4 0x142749ab0
// BSScript::Internal::VirtualMachine::SaveQueuedUnbindArray   bsscriptinternalvirtualmachine.cpp:7698
namespace f4m_142749ac0 {
struct StreamBuf
{
    uint8_t pad0[0x10];
    int* cur; // +0x10
};

struct Entry
{
    void* obj; // +0x0
    uint32_t value; // +0x8
};

struct Storage
{
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual int s5(int size, void* dst);
    uint8_t pad8[0x8];
    StreamBuf* m10; // +0x10
    unsigned char m18; // +0x18
};

struct SaveLoad
{
    virtual void l0();
    virtual void l1();
    virtual void l2();
    virtual void l3();
    virtual void l4();
    virtual void l5();
    virtual void l6();
    virtual void l7();
    virtual void* l8(void* entry);
};

struct VMBase
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v45();
    virtual void v44();
    
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61(void* message, int severity);
    uint8_t pad18[0x10];
};

struct VM : VMBase, SaveLoad
{
    uint8_t pad20[0xbf78];
    Entry* entries; // +0xbf98
    uint8_t padbfa0[0x8];
    uint32_t count; // +0xbfa8
};

struct StackObj20
{
    void* vptr; // +0x0
    const char* text; // +0x8
};

struct StackObj30
{
    void* data[2];
};

extern unsigned char DAT_142d8dce0[];
extern "C" int BSStorage_PrepareStreamBuffer(void*, unsigned __int64);
void BSScript_ICachedErrorMessage_ctor(void*) throw();
void BSFixedString_ctor(void*);
void BSFixedString_dtor(void*);
void BSScript_ICachedErrorMessage_dtor(void*);

static inline bool WriteInt(Storage* storage, int& value)
{
    int err;
    if (storage->m18 == 0 || storage->m10 == 0)
    {
        err = storage->s5(4, &value);
    }
    else
    {
        err = BSStorage_PrepareStreamBuffer(storage, 4);
        if (err == 0)
        {
            StreamBuf* buf = storage->m10;
            buf->cur[0] = value;
            (&buf->cur)[0] = (int*)((uint8_t*)buf->cur + 4);
        }
    }
    return err == 0;
}

static inline bool WritePtr(Storage* storage, void*& p)
{
    int err;
    if (storage->m18 == 0 || storage->m10 == 0)
    {
        err = storage->s5(8, &p);
    }
    else
    {
        err = BSStorage_PrepareStreamBuffer(storage, 8);
        if (err == 0)
        {
            StreamBuf* buf = storage->m10;
            *(void**)buf->cur = p;
            buf->cur = (int*)((uint8_t*)buf->cur + 8);
        }
    }
    return err == 0;
}

static inline bool WriteField(VM* vm, Storage* storage, unsigned int i, int& value)
{
    value = *(int*)((uint8_t*)vm->entries + (((unsigned __int64)i) << 4) + 8);
    return WriteInt(storage, value);
}

static __forceinline bool DoSave(VM* vm, Storage* storage)
{
    int value = (int)vm->count;
    bool ok = WriteInt(storage, value);
    for (unsigned int i = 0; i < vm->count; i++)
    {
        if (!ok)
            break;
        void* entryObj = *(void**)((uint8_t*)vm->entries + (((unsigned __int64)i) << 4));
        void* p = vm->l8(entryObj);
        ok = WritePtr(storage, p) && WriteField(vm, storage, i, value);
    }
    if (!ok)
    {
        StackObj20 message;
        StackObj30 fixedString;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vptr = DAT_142d8dce0;
        message.text = "Failed to write queued unbind array to save game";
        BSFixedString_ctor(&fixedString);
        vm->v61(&message, 2);
        BSFixedString_dtor(&fixedString);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
    return ok;
}

bool Internal_VirtualMachine_SaveQueuedUnbindArray(VM* vm, Storage* storage)
{
    return DoSave(vm, storage);
}
}   // namespace f4m_142749ac0

// @f4 0x142749f80
// BSScript::Internal::VirtualMachine::SavePendingLatentReturns   bsscriptinternalvirtualmachine.cpp:7739
namespace f4m_142749f90 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSStorageDefs
{
// src: PC_PDB_2019 (BSStorageDefs::ErrorCode; 0 is success)
enum ErrorCode
{
    kSuccess = 0
};

// src: reasoned layout (the stream buffer's write position at +0x10)
struct StreamBuffer
{
    void* pBuffer;              // 0x00
    unsigned __int64 uiSize;    // 0x08
    unsigned char* pCurrent;    // 0x10
};
}

// src: PC_PDB_2019 (BSStorage, 32 bytes: vftable, BSIntrusiveRefCounted at +8, upStreamBuffer at +0x10,
// UseStreamBuffer at +0x18; the virtual order follows the engine's storage interface)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, int aeSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char* apBytes) const;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const unsigned char* apBytes);

    // Writes one value, straight into the stream buffer when there is one (by value: the map names Write<unsigned int>(unsigned int) 0x1404447e0).
    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue)
    {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer) {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pStream = upStreamBuffer;
                *reinterpret_cast<T*>(pStream->pCurrent) = aValue;
                pStream->pCurrent += sizeof(T);
            }
        } else {
            eResult = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
        }
        return eResult;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiNumBytes);   // 0x140466520

public:
    unsigned int uiRefCount;                        // 0x08 (BSIntrusiveRefCounted)
    BSStorageDefs::StreamBuffer* upStreamBuffer;    // 0x10 (std::unique_ptr<BSStorageDefs::StreamBuffer>)
    bool UseStreamBuffer;                           // 0x18
};

// A position in an array.
template <class T>
class BSTArrayIterator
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

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Calls the functor on every element until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

namespace BSScript
{
namespace Internal
{
// src: PC_PDB_2019 (BSScript::Internal::VirtualMachine; only the pending latent returns are used here)
class VirtualMachine
{
public:
    struct PendingLatentReturn;

    bool SavePendingLatentReturns(BSStorage& arStorage) const;

    unsigned char unk0000[0xbdd0];   // 0x0000-0xbdcf, not used here
    BSTArray<std::unique_ptr<PendingLatentReturn> > PendingLatentReturns;   // 0xbdd0
};
}
}

// src: PC_PDB_2019 (<lambda_7749ac3992c77a9bda53d67a638dc77c>, BSScriptInternalVirtualMachine.cpp: saves one pending latent
// return; its operator() is 0x14274e100)
struct lambda_7749ac3992c77a9bda53d67a638dc77c
{
    bool& bSuccess;                                       // 0x00
    BSStorage& arStorage;                                 // 0x08
    const BSScript::Internal::VirtualMachine* pThis;      // 0x10

    BSContainer::ForEachResult operator()(const std::unique_ptr<BSScript::Internal::VirtualMachine::PendingLatentReturn>& arpReturn) const;
};

// src: PC_PDB_2019 0x142749f90
bool BSScript::Internal::VirtualMachine::SavePendingLatentReturns(BSStorage& arStorage) const
{
    unsigned int retVal = 0;
    for (BSTArray<std::unique_ptr<PendingLatentReturn> >::const_iterator it = PendingLatentReturns.begin(), itEnd = PendingLatentReturns.end(); it != itEnd; ++it)
    {
        if (*it)
            ++retVal;
    }

    bool bSuccess = arStorage.Write(retVal) == BSStorageDefs::kSuccess;
    if (bSuccess && retVal)
    {
        const lambda_7749ac3992c77a9bda53d67a638dc77c kSave = { bSuccess, arStorage, this };
        PendingLatentReturns.ForEach(kSave);
    }
    return bSuccess;
}
}   // namespace f4m_142749f90

// @f4 0x14274b410
// <lambda_6f50e4aec7eea5303f28c19f17448291>::operator()   bsscriptinternalvirtualmachine.cpp:660
namespace f4m_14274b420 {
extern char DAT_14307db80[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_op_shift_left(void*, const char*);

void lambda_6f50e4ae_op_call(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307db80, v2);
    BSFixedString_op_shift_left(apArg2, buffer);
}
}   // namespace f4m_14274b420

// @f4 0x14274bcb0
// BSScript::Internal::VMProcess   bsscriptinternalvirtualmachine.cpp:1509
namespace f4m_14274bcc0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void Internal_CodeTasklet_Process();

void BSScript_Internal_VMProcess(void)
{
    Internal_CodeTasklet_Process();
    return;
}
}   // namespace f4m_14274bcc0

// @f4 0x14274bd20
// <lambda_c6b68e8abad9eb049e697998f6014f7c>::operator()   bsscriptinternalvirtualmachine.cpp:2038
namespace f4m_14274bd30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object4
{
    Object5* m0; // +0x0
    void* m8; // +0x8
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    virtual void* vf0(int);
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};


void* BSTObjectArena_Reserve(void*, void*, Object*);
void* BSFixedString_ctor_3(void*, void*);

int lambda_c6b68e8a_op_call(Object4* apArg1, void* apArg2, Object* apArg3)
{
    if (apArg3->m0 != 0)
    {
        Object6* value2 = 0;
        if (apArg3->m0->m18 != 0)
        {
            void* value = apArg3->m0->m18;
            _InterlockedIncrement((long*)&apArg3->m0->m18->m8);
            value2 = (Object6*)value;
        }
        if ((void*)value2->m10 == (void*)apArg1->m0->m0)
        {
            void* result = BSTObjectArena_Reserve(apArg1->m8, apArg2, apArg3);
            if (result != 0)
            {
                BSFixedString_ctor_3(result, apArg2);
            }
        }
        if (_InterlockedDecrement((long*)&value2->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    return 1;
}
}   // namespace f4m_14274bd30

// @f4 0x14274bdc0
// <lambda_51394d9e3e32395b04d882f0fd98b26c>::operator()   bsscriptinternalvirtualmachine.cpp:2499
namespace f4m_14274bdd0 {
class Target_14274bdd0 {
public:
    virtual void Unk00();
    virtual void Run();  // slot 1
};
struct Owner_14274bdd0 {
    char pad00[0x98];
    Target_14274bdd0* target;  // 98
};

// Calls slot 1 of the owner's target (+0x98) and answers 1.
uint32_t lambda_51394d9e_op_call(Owner_14274bdd0** holder)
{
    (*holder)->target->Run();
    return 1;
}
}   // namespace f4m_14274bdd0

// @f4 0x14274be10
// <lambda_9605dbb6caac1408269ee3684da356a9>::operator()   bsscriptinternalvirtualmachine.cpp:2891
namespace f4m_14274be20 {
struct FixedString
{
    const void* entry;
};

struct HandlePolicy;
struct HandlePolicyOperations
{
    std::aligned_storage<0x78, 8>::type baseOperations;
    void (*describeHandle)(HandlePolicy* policy, uint64_t handle, FixedString* description);
};

struct HandlePolicy
{
    const HandlePolicyOperations* operations;
};

struct ScriptRuntime
{
    std::aligned_storage<0x90, 8>::type runtimeState;
    HandlePolicy* handlePolicy;
};

struct Substitution
{
    ScriptRuntime* runtime;
    const uint64_t* replacementHandle;
    const uint64_t* originalHandle;
    const FixedString* scriptName;
};

struct FormatBuffer
{
    char inlineText[1024];
    char* text;
    uint16_t size;
    uint16_t flags;

    FormatBuffer() : text(0), size(0), flags(0) {}
    void Unlink() { text = 0; }
};

extern const char DAT_14307e170[];
extern const char DAT_142c4bb83[];

void BSFixedString_ctor(FixedString* string);
void BSFixedString_dtor(FixedString* string);
void BSFixedString_op_shift_left(FixedString* string, const char* text);
const char* BSFixedString_QString(const FixedString* string);
void BSStringT_SPrintF_2(FormatBuffer* output, const char* format, ...);

void lambda_9605dbb6_op_call(const Substitution* substitution, FixedString* message)
{
    FixedString replacementDescription;
    BSFixedString_ctor(&replacementDescription);

    HandlePolicy* policy = substitution->runtime->handlePolicy;
    policy->operations->describeHandle(policy, *substitution->replacementHandle, &replacementDescription);

    FormatBuffer buffer;
    const char* description = BSFixedString_QString(&replacementDescription);
    const char* scriptName = BSFixedString_QString(substitution->scriptName);
    BSStringT_SPrintF_2(&buffer, DAT_14307e170,
                  *substitution->originalHandle, scriptName, description);

    const char* text = buffer.text;
    BSFixedString_op_shift_left(message, text ? text : DAT_142c4bb83);
    buffer.Unlink();
    BSFixedString_dtor(&replacementDescription);
}
}   // namespace f4m_14274be20

// @f4 0x14274bf10
// <lambda_199e09d3489a851ba35b83a2b5a4c78a>::operator()   bsscriptinternalvirtualmachine.cpp:3124
namespace f4m_14274bf20 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void BSStringT_SPrintF_2(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void lambda_199e09d3_op_call(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    BSStringT_SPrintF_2(&buffer, "%sObject Variables:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_14274bf20

// @f4 0x14274bf90
// <lambda_53908e77ade6ef565adbd6e0270b053f>::operator()   bsscriptinternalvirtualmachine.cpp:3132
namespace f4m_14274bfa0 {
// src: PC_PDB_2019 0x14274bfa0
// Body of the attached-script visitor lambda: logs every script variable that points at the object.

class ErrorLogger;

class Object
{
public:
    void BSScript_Object_DumpVarsPointingAtObjToLog(const char* apObjectName, uint64_t aHandle, ErrorLogger& arLog) const;
};

// Holds either one inline entry or a pointer to the entries; the low bit of an entry is a flag.
struct AttachedScriptList
{
    uint32_t uiSize;
    union
    {
        uintptr_t* pEntries;
        uintptr_t inlineEntry;
    };

    const uintptr_t* GetEntries() const { return uiSize > 1 ? pEntries : &inlineEntry; }
};

struct VirtualMachine
{
    char pad00[0x80];
    ErrorLogger* pErrorLogger;
};

struct ObjectName
{
    char pad00[0x40];
    const char* pName;

    const char* CStr() const { return pName ? pName : ""; }
};

struct DumpVarsVisitor
{
    uint64_t handle;
    VirtualMachine* pVM;
    ObjectName* pObjectName;

    uint32_t lambda_53908e77_op_call(uint64_t, AttachedScriptList& aScriptList) const;
};

uint32_t DumpVarsVisitor::lambda_53908e77_op_call(uint64_t, AttachedScriptList& aScriptList) const
{
    uint64_t objectHandle = handle;
    VirtualMachine* vm = pVM;
    ObjectName* objectName = pObjectName;
    const uintptr_t* entries = aScriptList.GetEntries();
    for (uint32_t i = 0; i < aScriptList.uiSize; ++i)
    {
        Object* script = (Object*)(entries[i] & ~(uintptr_t)1);
        if (script)
        {
            script->BSScript_Object_DumpVarsPointingAtObjToLog(objectName->CStr(), objectHandle, *vm->pErrorLogger);
        }
    }
    return 1;
}
}   // namespace f4m_14274bfa0

// @f4 0x14274c050
// <lambda_a26ac5fae211da8bca0b1953652cbd94>::operator()   bsscriptinternalvirtualmachine.cpp:3147
namespace f4m_14274c060 {
extern const char DAT_142c4bb83[];

struct Info_14274c060 {
	char pad[0x40];
	const char* name;
};

struct Owner_14274c060 {
	char pad[0x80];
	void* value;
};

struct Visitor_14274c060 {
	void* first;
	Owner_14274c060* owner;
	Info_14274c060* info;
};

void BSScript_Object_DumpVarsPointingAtObjToLog(void* obj, const char* name, void* a, void* b);

struct Target_14274c060 {
	int lambda_a26ac5fa_op_call(void** obj);
};

int Target_14274c060::lambda_a26ac5fa_op_call(void** obj)
{
	Visitor_14274c060* self = (Visitor_14274c060*)this;
	void* p = *obj;
	if (p) {
		const char* name = self->info->name;
		if (!name)
			name = DAT_142c4bb83;
		BSScript_Object_DumpVarsPointingAtObjToLog(p, name, self->first, self->owner->value);
	}
	return 1;
}
}   // namespace f4m_14274c060

// @f4 0x14274c0b0
// <lambda_60beb8b81486c23f3295230a7cd21fc8>::operator()   bsscriptinternalvirtualmachine.cpp:3158
namespace f4m_14274c0c0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void BSStringT_SPrintF_2(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void lambda_60beb8b8_op_call(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    BSStringT_SPrintF_2(&buffer, "%sStack Variables:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_14274c0c0

// @f4 0x14274c130
// <lambda_2fa2c78935a4a1daf96d801501f53a33>::operator()   bsscriptinternalvirtualmachine.cpp:3166
namespace f4m_14274c140 {
namespace BSScript
{
    class Object;
}

struct ScriptOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    const char* name;
};

struct ScriptContext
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
    void* handler;
};

void BSScript_Stack_DumpVarsPointingAtObjToLog(BSScript::Object* object, const char* name, void* source, void* handler);

// Visits one bound script object and hands it to the script-side callback.
struct ScriptObjectVisitor
{
    void* source;
    ScriptContext* context;
    ScriptOwner* owner;

    uint32_t lambda_2fa2c789_op_call(const void* key, BSScript::Object* const& object);
};

uint32_t ScriptObjectVisitor::lambda_2fa2c789_op_call(const void* key, BSScript::Object* const& object)
{
    if (object)
        BSScript_Stack_DumpVarsPointingAtObjToLog(object, owner->name ? owner->name : "", source, context->handler);
    return 1;
}
}   // namespace f4m_14274c140

// @f4 0x14274c1a0
// <lambda_b22c91e95356f0fcd2a8e441819ee42e>::operator()   bsscriptinternalvirtualmachine.cpp:3134
namespace f4m_14274c1b0 {
struct Inner_14274c1b0 { char pad[0x80]; void* v80; };
struct Mid_14274c1b0 { char pad[0x40]; const char* name; };
extern const char DAT_142c4bb83[];
void BSScript_Object_DumpVarsPointingAtObjToLog(void* a, const char* name, void* b, void* c);

struct Ctx_14274c1b0 {
    void* first;
    Inner_14274c1b0* inner;
    Mid_14274c1b0* mid;
};

int lambda_b22c91e9_op_call(Ctx_14274c1b0* self, uint64_t* handle)
{
    void* obj = (void*)(*handle & ~1ULL);
    if (obj) {
        const char* name = self->mid->name;
        BSScript_Object_DumpVarsPointingAtObjToLog(obj, name ? name : DAT_142c4bb83, self->first, self->inner->v80);
    }
    return 1;
}
}   // namespace f4m_14274c1b0

// @f4 0x14274c200
// <lambda_727d175a0b87166e976c6a169bb24f55>::operator()   bsscriptinternalvirtualmachine.cpp:3194
namespace f4m_14274c210 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void BSStringT_SPrintF_2(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void lambda_727d175a_op_call(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    BSStringT_SPrintF_2(&buffer, "%sRemote Events:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_14274c210

// @f4 0x14274c290
// <lambda_ec1c822c6903cd8cf125c4e6ecf9fc1d>::operator()   bsscriptinternalvirtualmachine.cpp:3202
namespace f4m_14274c2a0 {
extern char DAT_142c4bb83[];
struct Info_14274c2a0 {
    char pad00[0x40];
    const char* name;  // 40
};
struct Context_14274c2a0 {
    void* a;                // 00
    void* b;                // 08
    void* c;                // 10
    Info_14274c2a0* info;   // 18
};
void Internal_EventRelay_DumpEventsSentToObj(void* target, const char* name, void* value, void* a, void* b, void* c);

// Passes the context's parts to Internal_EventRelay_DumpEventsSentToObj for the target (when there is one); always continues (1).
uint32_t lambda_ec1c822c_op_call(Context_14274c2a0* context, void* value, void** target)
{
    if (*target) {
        const char* name = context->info->name;
        Internal_EventRelay_DumpEventsSentToObj(*target, name ? name : DAT_142c4bb83, value, context->a, context->b, context->c);
    }
    return 1;
}
}   // namespace f4m_14274c2a0

// @f4 0x14274c300
// <lambda_2f92f184fc9824f2a16d35a05f0b239b>::operator()   bsscriptinternalvirtualmachine.cpp:3321
namespace f4m_14274c310 {
struct Target_14274c310;

// A handle whose low bit is a tag.
struct TaggedHandle_14274c310
{
    uintptr_t raw;
};

struct Visitor_14274c310
{
    void lambda_2f92f184_op_call(const TaggedHandle_14274c310& handle);

    std::function<void(Target_14274c310*)>* callback; // 0x00
};

// Calls the callback with the handle's pointer, tag bit cleared.
void Visitor_14274c310::lambda_2f92f184_op_call(const TaggedHandle_14274c310& handle)
{
    (*callback)(reinterpret_cast<Target_14274c310*>(handle.raw & ~static_cast<uintptr_t>(1)));
}
}   // namespace f4m_14274c310

// @f4 0x14274c360
// <lambda_5b5da570a496ebbb819cf0ff8b472897>::operator()   bsscriptinternalvirtualmachine.cpp:3511
namespace f4m_14274c370 {
// lambda_5b5da570_op_call: formats a name from two parts into a 1 KB stack string and
// assigns the result (or an empty string) to a BSFixedString.

class BSFixedString
{
public:
	BSFixedString& operator=(const char* a_string);

	void* data;
};

struct FormatBuffer
{
	FormatBuffer() : text(0), length(0) {}

	char buffer[0x400];
	char* text;
	uint32_t length;
};

extern "C" const char DAT_14307e4c0[];
extern "C" const char DAT_142c4bb83[];

const char* BSFixedString_QString(void* name);
void BSStringT_SPrintF_2(FormatBuffer* out, const char* format, ...);

struct NameOwner
{
	uint8_t pad00[0x10];
	uint8_t name[8];
};

struct NamePair
{
	const char* prefix;
	NameOwner** owner;
};

void lambda_5b5da570_op_call(NamePair* pair, BSFixedString* out)
{
	FormatBuffer buf;
	BSStringT_SPrintF_2(&buf, DAT_14307e4c0, pair->prefix, BSFixedString_QString((*pair->owner)->name));
	*out = buf.text ? buf.text : DAT_142c4bb83;
}
}   // namespace f4m_14274c370

// @f4 0x14274c3f0
// <lambda_b16391e4ab5327cbdd6c720c787ed6c8>::operator()   bsscriptinternalvirtualmachine.cpp:3539
namespace f4m_14274c400 {
extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope
{
    int32_t* current;
    int32_t previous;

    void Enter(int32_t context)
    {
        current = &etMemContextS;
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { *current = previous; }
};

struct ScriptValue;

struct ValueArray
{
    const void* allocator;
    ScriptValue* values;
};

struct ValueVisitor
{
    const ScriptValue* value;

    bool lambda_b16391e4_op_call(ValueArray& output);
};

bool BSTArray_SetSize_2(ValueArray* array, uint32_t count);
void BSScript_Variable_Assign(ScriptValue* destination, const ScriptValue* source);

bool ValueVisitor::lambda_b16391e4_op_call(ValueArray& output)
{
    AllocationContextScope allocation;
    allocation.Enter(0x12);
    BSTArray_SetSize_2(&output, 1);
    BSScript_Variable_Assign(output.values, value);
    allocation.Leave();
    return true;
}
}   // namespace f4m_14274c400

// @f4 0x14274c490
// <lambda_3a56500349bdb6ec53fce93c8a277463>::operator()   bsscriptinternalvirtualmachine.cpp:3839
namespace f4m_14274c4a0 {
// Stand-in for an interned string handle: one pointer, assigned from a text pointer.
struct BSFixedString
{
    const char* handle;
};

// Stand-in for the owner: two object pointers, each resolved through the same lookup.
struct Owner
{
    void* first;
    void* second;
};

// Text buffer the formatting helper writes into; its result pointer follows the text.
struct FormatBuffer
{
    char text[0x400];
    const char* result;
    uint32_t length;
    FormatBuffer() : result(0), length(0) {}
};

extern char DAT_14307e590;
extern char DAT_142c4bb83;

void* BSFixedString_QString(void* object);

void BSFixedString_op_shift_left(BSFixedString* target, const char* text);
void BSStringT_SPrintF_2(FormatBuffer* buffer, const char* format, void* second, void* first);

// Generic: format a name from two looked-up objects, falling back to a fixed text when the result is empty.
void lambda_3a565003_op_call(Owner* owner, BSFixedString* target, void* unusedContext)
{
    FormatBuffer buffer;
    void* first = BSFixedString_QString(owner->second);
    void* second = BSFixedString_QString(owner->first);
    BSStringT_SPrintF_2(&buffer, &DAT_14307e590, second, first);
    const char* text = buffer.result ? buffer.result : &DAT_142c4bb83;
    BSFixedString_op_shift_left(target, text);
}
}   // namespace f4m_14274c4a0

// @f4 0x14274c830
// <lambda_5e7f647e89e4ee8e9833a9bf18892111>::operator()   bsscriptinternalvirtualmachine.cpp:5004
namespace f4m_14274c840 {
struct Handle_14274c840 {
    char pad00[0x18];
    uint64_t state;  // 18
};
void BSScript_Object_ClearCircularRefsToSelf(Handle_14274c840* handle);
bool BSScript_Object_GetInUse(Handle_14274c840* handle, uint32_t flags);

// True when there is no handle, or when BSScript_Object_GetInUse fails for it (after BSScript_Object_ClearCircularRefsToSelf when its state is clear).
bool lambda_5e7f647e_op_call(void* self, Handle_14274c840** handle)
{
    Handle_14274c840* object = *handle;
    bool empty = object == 0;
    if (!empty) {
        if (!(object->state & ~static_cast<uint64_t>(1))) {
            BSScript_Object_ClearCircularRefsToSelf(object);
        }
        empty = !BSScript_Object_GetInUse(*handle, 0);
    }
    return empty;
}
}   // namespace f4m_14274c840

// @f4 0x14274c870
// <lambda_5e7f647e89e4ee8e9833a9bf18892111>::<helper_func_cdecl>   bsscriptinternalvirtualmachine.cpp:5015
namespace f4m_14274c880 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Handle;

bool lambda_5e7f647e(Handle* handle);

namespace BSScript
{
    class Object
    {
        uint8_t unknown000[0x18];
    public:
        uint64_t unknown018;
        bool GetInUse(unsigned int index) const;
        friend bool f4m_14274c880::lambda_5e7f647e(Handle* handle);
    private:
        void ClearCircularRefsToSelf();
    };
}

struct Handle
{
    BSScript::Object* object;
};

bool lambda_5e7f647e(Handle* handle)
{
    bool result = (handle->object == nullptr);
    if (!result)
    {
        if ((handle->object->unknown018 & -2) == 0)
            handle->object->ClearCircularRefsToSelf();
        result = !handle->object->GetInUse(0);
    }
    return result;
}
}   // namespace f4m_14274c880

// @f4 0x14274c8d0
// <lambda_0333d0192dcba271222b8a769ecf64ba>::operator()   bsscriptinternalvirtualmachine.cpp:5292
namespace f4m_14274c8e0 {
extern "C" void BSScript_FormatError(void* self, const char* fmt, int arg, void* out, uint32_t size);
extern "C" void* BSFixedString_op_shift_left(void* self, const char* str);
extern "C" char DAT_14307e820;

extern "C" void* lambda_0333d019_op_call(void** self, void* out)
{
    char buffer[0x400];
    void* inner = *self;
    void* obj = *reinterpret_cast<void**>(inner);
    BSScript_FormatError(obj, &DAT_14307e820, 2, buffer, 0x400);
    return BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14274c8e0

// @f4 0x14274c940
// <lambda_1bea699fc0d60f626a403b1b5966905d>::operator()   bsscriptinternalvirtualmachine.cpp:5312
namespace f4m_14274c950 {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf_f(char* buffer, size_t size, const char* format, ...);
extern "C" void BSScript_FormatError(void* self, char* src, int mode, void* out, int size);
extern "C" void BSFixedString_op_shift_left(void* self, void* src);
extern "C" char DAT_14307e870;

struct Cls_14274c950 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void lambda_1bea699f_op_call(Cls_14274c950* self, void* out)
{
    void* a = BSFixedString_QString(self->unk08);
    void* b = BSFixedString_QString(static_cast<uint8_t*>(*static_cast<void**>(self->unk00)) + 0x10);
    char buffer[0x400];
    BSsprintf_f(buffer, 0x400, &DAT_14307e870, b, a);
    char out2[0x400];
    BSScript_FormatError(*static_cast<void**>(self->unk10), buffer, 2, out2, 0x400);
    BSFixedString_op_shift_left(out, out2);
}
}   // namespace f4m_14274c950

// @f4 0x14274ca10
// <lambda_8e322d145299d90c86338d331f1312cf>::operator()   bsscriptinternalvirtualmachine.cpp:5356
namespace f4m_14274ca20 {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf_f(char* buffer, uint64_t size, const char* format, ...);
extern "C" void BSScript_FormatError(void* self, const char* text, int a, char* out, int size);
extern "C" void* BSFixedString_op_shift_left(void* self, const char* text);
extern "C" const char DAT_14307e8b8[];

struct Cls_14274ca20 {
    void* unk00;
    void* unk08;
};

extern "C" void lambda_8e322d14_op_call(Cls_14274ca20* self, void* out)
{
    void* name = BSFixedString_QString(self->unk00);
    char buffer[0x400];
    BSsprintf_f(buffer, 0x400, DAT_14307e8b8, name);
    char result[0x400];
    BSScript_FormatError(*static_cast<void**>(self->unk08), buffer, 2, result, 0x400);
    BSFixedString_op_shift_left(out, result);
}
}   // namespace f4m_14274ca20

// @f4 0x14274cac0
// <lambda_42ad8da096f4da23888a88ab6daca7dd>::operator()   bsscriptinternalvirtualmachine.cpp:5414
namespace f4m_14274cad0 {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf_f(char* buffer, size_t size, const char* format, ...);
extern "C" void BSScript_FormatError(void* self, void* a, int b, void* c, int d);
extern "C" void BSFixedString_op_shift_left(void* self, void* a);
extern "C" char DAT_14307e8f8;

struct Cls_14274cad0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void lambda_42ad8da0_op_call(Cls_14274cad0* self, void* arg)
{
    void* rax = self->unk08;
    void* rbx = BSFixedString_QString(static_cast<uint8_t*>(*static_cast<void**>(rax)) + 0x10);
    void* rax2 = BSFixedString_QString(self->unk00);
    char buffer[0x400];
    BSsprintf_f(buffer, 0x400, &DAT_14307e8f8, rax2, rbx);
    void* rcx = self->unk10;
    char buffer2[0x400];
    BSScript_FormatError(*static_cast<void**>(rcx), buffer, 2, buffer2, 0x400);
    BSFixedString_op_shift_left(arg, buffer2);
}
}   // namespace f4m_14274cad0

// @f4 0x14274cb90
// <lambda_be3baeb0cd288915edf499e42c95298d>::operator()   bsscriptinternalvirtualmachine.cpp:5434
namespace f4m_14274cba0 {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf_f(char* buffer, size_t size, const char* format, ...);
extern "C" void BSScript_FormatError(void* self, void* a, int b, void* c, int d);
extern "C" void BSFixedString_op_shift_left(void* self, void* a);
extern "C" char DAT_14307e940;

struct Cls_14274cad0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void lambda_be3baeb0_op_call(Cls_14274cad0* self, void* arg)
{
    void* rax = self->unk08;
    void* rbx = BSFixedString_QString(static_cast<uint8_t*>(*static_cast<void**>(rax)) + 0x10);
    void* rax2 = BSFixedString_QString(self->unk00);
    char buffer[0x400];
    BSsprintf_f(buffer, 0x400, &DAT_14307e940, rax2, rbx);
    void* rcx = self->unk10;
    char buffer2[0x400];
    BSScript_FormatError(*static_cast<void**>(rcx), buffer, 2, buffer2, 0x400);
    BSFixedString_op_shift_left(arg, buffer2);
}
}   // namespace f4m_14274cba0

// @f4 0x14274cc60
// <lambda_3176f3e95b60e72406f3519039d44854>::operator()   bsscriptinternalvirtualmachine.cpp:5463
namespace f4m_14274cc70 {
class BSFixedString;
int BSsprintf(char *, unsigned __int64, char const *, ...);
void lambda_3176f3e9_op_call(uint64_t *a1,uint8_t *a2);
class BSFixedString {
public:
    char const * QString() const;
};

uint8_t * BSFixedString_op_shift_left(uint8_t *, char *);

void BSScript_FormatError(uint8_t *, char *, uint32_t, char *, uint32_t);

void lambda_3176f3e9_op_call(uint64_t *a1,uint8_t *a2)
{
    char *v1;
    char *v2;
    char *v3;
    char s808 [1024];
    char s408 [1024];

    v1 = ((char *)(((BSFixedString *)((uint8_t *)(*(int64_t *)a1[2] + 0x10)))->QString()));
    v2 = ((char *)(((BSFixedString *)((uint8_t *)a1[1]))->QString()));
    v3 = "setter";
    BSsprintf(s808, 0x400, (char const *)("Property %s for property %s not found on %s. Aborting call and returning None"), (*(int *)*a1 == 2 ? "getter" : v3), v2, v1);
    BSScript_FormatError(*(uint8_t **)a1[3],s808,2,s408,0x400);
    BSFixedString_op_shift_left(a2,s408);
    return;
}
}   // namespace f4m_14274cc70

// @f4 0x14274cd40
// <lambda_37f8c67697c25dce77618cdd8cacf708>::operator()   bsscriptinternalvirtualmachine.cpp:5480
namespace f4m_14274cd50 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern const char DAT_14307e9f0[]; // the "%s %s"-style format

const char* BSFixedString_QString(const void* str);                 // the text of a fixed string
void        BSFixedString_op_shift_left(void* str, const char* text);     // sets a fixed string
void        BSScript_FormatError(void* log, const char* text, uint32_t severity, char* out, uint32_t outSize);

// src: reasoned
struct Owner_14274cd50
{
    uint8_t unk00[0x10];
    uint8_t name[8]; // 0x10
};

// src: reasoned
struct Message_14274cd50
{
    void lambda_37f8c676_op_call(void* out);

    uint8_t*          name;  // 0x00, a fixed string
    Owner_14274cd50** owner; // 0x08
    void**            log;   // 0x10
};

// Formats the owner's and the message's names, runs the text through the log and stores the result.
void Message_14274cd50::lambda_37f8c676_op_call(void* out)
{
    const char* ownerName = BSFixedString_QString((*owner)->name);
    const char* text = BSFixedString_QString(name);
    char buffer[0x400];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307e9f0, text, ownerName);
    char result[0x400];
    BSScript_FormatError(*log, buffer, 2, result, sizeof(result));
    BSFixedString_op_shift_left(out, result);
}
}   // namespace f4m_14274cd50

// @f4 0x14274ce10
// <lambda_616ebea3a9b57e86466dea270db48a56>::operator()   bsscriptinternalvirtualmachine.cpp:5518
namespace f4m_14274ce20 {
struct Value;
struct FormatContext;
struct String;

struct FormatSource
{
    FormatContext* context;
};

struct FormatRequest
{
    FormatSource* source;
    const Value* value;
};

void BSScript_FormatError(FormatContext* context, const Value* value, uint32_t format, char* text, uint32_t capacity);
String* BSFixedString_op_shift_left(String* output, const char* text);

void lambda_616ebea3_op_call(const FormatRequest* request, String* output)
{
    char text[1024];
    BSScript_FormatError(request->source->context, request->value, 1, text, sizeof(text));
    BSFixedString_op_shift_left(output, text);
}
}   // namespace f4m_14274ce20

// @f4 0x14274ce80
// <lambda_f8b52b4df4e95fdb8a0b9e38874d6165>::operator()   bsscriptinternalvirtualmachine.cpp:5557
namespace f4m_14274ce90 {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf_f(char* buffer, size_t size, const char* format, ...);
extern "C" void BSScript_FormatError(void* self, const char* format, int a, char* out, int size);
extern "C" void* BSFixedString_op_shift_left(void* self, const char* str);
extern "C" const char DAT_14307ea30[];

struct Cls_14274ce90 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void* lambda_f8b52b4d_op_call(Cls_14274ce90* self, void* out)
{
    void* rbx = BSFixedString_QString(self->unk08);
    void* r8 = self->unk00;
    void* rcx = *reinterpret_cast<void**>(r8);
    void* rax = BSFixedString_QString(reinterpret_cast<uint8_t*>(rcx) + 0x10);
    char buffer[0x400];
    BSsprintf_f(buffer, 0x400, DAT_14307ea30, rax, rbx);
    void* rcx2 = self->unk10;
    void* rcx3 = *reinterpret_cast<void**>(rcx2);
    char out2[0x400];
    BSScript_FormatError(rcx3, buffer, 2, out2, 0x400);
    return BSFixedString_op_shift_left(out, out2);
}
}   // namespace f4m_14274ce90

// @f4 0x14274cf50
// <lambda_c87d990ee709e3868efa4bc47e3f910c>::operator()   bsscriptinternalvirtualmachine.cpp:5574
namespace f4m_14274cf60 {
extern "C" void BSScript_FormatError(void* self, void* a2, uint32_t a3, void* a4, uint32_t a5);
extern "C" void* BSFixedString_op_shift_left(void* self, const char* str);

struct FUN_14274cf60_Inner {
    void* unk00;
};

struct FUN_14274cf60_Outer {
    FUN_14274cf60_Inner* unk00;
    void* unk08;
};

extern "C" void* lambda_c87d990e_op_call(FUN_14274cf60_Outer* self, void* out)
{
    char buffer[0x400];
    BSScript_FormatError(self->unk00->unk00, self->unk08, 2, buffer, 0x400);
    return BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14274cf60

// @f4 0x14274cfc0
// <lambda_48fecc7c9fa931e834800d15848059e6>::operator()   bsscriptinternalvirtualmachine.cpp:5613
namespace f4m_14274cfd0 {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf_f(char* buffer, size_t size, const char* format, ...);
extern "C" void BSScript_FormatError(void* self, char* src, int mode, void* out, int size);
extern "C" void BSFixedString_op_shift_left(void* self, void* src);
extern "C" char DAT_14307ea60;

struct Cls_14274c950 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void lambda_48fecc7c_op_call(Cls_14274c950* self, void* out)
{
    void* a = BSFixedString_QString(self->unk08);
    void* b = BSFixedString_QString(static_cast<uint8_t*>(*static_cast<void**>(self->unk00)) + 0x10);
    char buffer[0x400];
    BSsprintf_f(buffer, 0x400, &DAT_14307ea60, b, a);
    char out2[0x400];
    BSScript_FormatError(*static_cast<void**>(self->unk10), buffer, 2, out2, 0x400);
    BSFixedString_op_shift_left(out, out2);
}
}   // namespace f4m_14274cfd0

// @f4 0x14274d080
// <lambda_6c614d2155dc079018c9aef55ce7213b>::operator()   bsscriptinternalvirtualmachine.cpp:5659
namespace f4m_14274d090 {
struct FixedString14274d090 {
    const char* data;
};
// BSFixedString assignment from a C string.
void BSFixedString_op_shift_left(FixedString14274d090* string, const char* text);
// Format a script message into `buffer`.
void BSScript_FormatError(void* script, const char* message, uint32_t severity, char* buffer, uint32_t bufferSize);

struct ScriptHolder14274d090 {
    void** script;

    void lambda_6c614d21_op_call(FixedString14274d090* result);
};

// src: string "Unable to obtain function call information - returning None".
void ScriptHolder14274d090::lambda_6c614d21_op_call(FixedString14274d090* result)
{
    char buffer[0x400];
    BSScript_FormatError(*script, "Unable to obtain function call information - returning None", 2, buffer, sizeof(buffer));
    BSFixedString_op_shift_left(result, buffer);
}
}   // namespace f4m_14274d090

// @f4 0x14274d360
// <lambda_196222729b99521a093bbc916f34a3bb>::operator()   bsscriptinternalvirtualmachine.cpp:6349
namespace f4m_14274d370 {
// The engine's fixed string.  src: PC_PDB_2019
class BSFixedString
{
public:
    const char* QString() const;                     // 0x141b41fe0
    BSFixedString& operator=(const char* pcString);  // 0x141b41e70
    void* m_pData;
};

// A fixed-length string buffer policy.  src: PC_PDB_2019
class FixedLengthMemoryManagementPol
{
};

// A sized string.  src: reasoned
template <class T, int N, class MP>
class BSStringT
{
public:
    BSStringT() : m_pData(NULL), m_uiLength(0) {}
    int SPrintF(const char* pcFormat, ...);   // 0x140550b00

    char m_acBuffer[N];   // 0x000
    char* m_pData;        // 0x400
    uint32_t m_uiLength;  // 0x408
};

extern "C" char DAT_14307ec70[];   // the format string
extern "C" char DAT_142c4bb83[];   // the empty string

struct Model
{
    char m_pad000[0x10];
    BSFixedString m_kName;   // 0x10
};

struct Inner
{
    Model* m_pModel;   // 0x00
};

// The lambda's captures.  src: reasoned
struct Capture
{
    BSFixedString* m_pName;   // 0x00
    Inner* m_pInner;          // 0x08
};

// src: reasoned 0x14274d370
extern "C" void lambda_19622272_op_call(Capture const* self, BSFixedString& arError)
{
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> errorText;
    errorText.SPrintF(DAT_14307ec70, self->m_pName->QString(),
                      self->m_pInner->m_pModel->m_kName.QString());

    const char* pcText = errorText.m_pData;
    arError = pcText ? pcText : DAT_142c4bb83;
}
}   // namespace f4m_14274d370

// @f4 0x14274d410
// <lambda_7aa398cdaccc55373dffd32cf1008a9e>::operator()   bsscriptinternalvirtualmachine.cpp:6412
namespace f4m_14274d420 {
struct Inner_14274d420 {
    uint8_t* data;              
};

struct Source_14274d420 {
    uint8_t* flag;              
    void* field08;              
    Inner_14274d420* field10;   
};

struct BuildBuffer_14274d420 {
    uint8_t data[0x400];        
    const char* result;         
    uint32_t unk404;            
};

class BSFixedString {
public:
    const char* data;           
    BSFixedString& operator=(const char* text);
};

extern char DAT_14307e98c[];
extern char DAT_14307e994[];
extern char DAT_14307ecf0[];
extern char DAT_142c4bb83[];

extern const char* BSFixedString_QString(void* obj);
extern void BSStringT_SPrintF_2(BuildBuffer_14274d420* buffer, const char* format,
                          const char* accessor, const char* name2, const char* name1);

void lambda_7aa398cd_op_call(Source_14274d420* source, BSFixedString* output)
{
    BuildBuffer_14274d420 buffer;
    buffer.result = 0;
    buffer.unk404 = 0;

    const char* first = BSFixedString_QString(source->field10->data + 0x10);
    const char* second = BSFixedString_QString(source->field08);
    const char* accessor = *source->flag ? DAT_14307e98c : DAT_14307e994;

    BSStringT_SPrintF_2(&buffer, DAT_14307ecf0, accessor, second, first);

    const char* chosen = buffer.result;
    *output = chosen ? chosen : DAT_142c4bb83;
}
}   // namespace f4m_14274d420

// @f4 0x14274d4d0
// <lambda_bc0ddda20c74d6e3e24fafe4cb0749cc>::operator()   bsscriptinternalvirtualmachine.cpp:6554
namespace f4m_14274d4e0 {
struct Target
{
    uint8_t pad[0x18];
    uint8_t part[1];    // 0x18
};

struct Source
{
    uint8_t pad[8];
    uint8_t slot[1];    // 0x8
};

struct Holder
{
    Target* target;
};

void BSScript_Variable_PreSave(void* a, void* b);

int lambda_bc0ddda2_op_call(Holder* self, Source** source)
{
    Source* s = *source;
    if (s)
    {
        Target* t = self->target;
        BSScript_Variable_PreSave(s->slot, t ? t->part : 0);
    }
    return 1;
}
}   // namespace f4m_14274d4e0

// @f4 0x14274d530
// <lambda_7d3df9f885eea772d0b9a7fa8e04bd8a>::operator()   bsscriptinternalvirtualmachine.cpp:6717
namespace f4m_14274d540 {
extern char DAT_142c4bb83[];
extern char DAT_14307ee30[];
struct Buffer_14274e200 {
    char data[0x400];
    char* text;       // 400
    uint32_t length;  // 408
};
void BSStringT_SPrintF_2(Buffer_14274e200* buffer, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Formats the heading (format at 0x14307ee30) for the value into a buffer and copies its text (empty when none) into the message.
void lambda_7d3df9f8_op_call(void*** value, void* message)
{
    Buffer_14274e200 buffer;
    buffer.text = 0;
    buffer.length = 0;
    BSStringT_SPrintF_2(&buffer, DAT_14307ee30, **value);
    BSFixedString_op_shift_left(message, buffer.text ? buffer.text : DAT_142c4bb83);
}
}   // namespace f4m_14274d540

// @f4 0x14274d5a0
// <lambda_897dc3f8fa35add8003d4ec74ce26701>::operator()   bsscriptinternalvirtualmachine.cpp:6759
namespace f4m_14274d5b0 {
// src: Bethesda's BSFixedString, assigned from a C string (the import's mangled name).
class BSFixedString
{
public:
    BSFixedString& operator=(const char* text);
    void* data;
};

// A stack string with a 1 KB buffer: the text pointer and length start empty and are set by the formatter.
struct FUN_14274d5b0_Buffer
{
    char        buffer[0x400];
    const char* text;   // 0x400
    uint32_t    length; // 0x408
    FUN_14274d5b0_Buffer() : text(0), length(0) {}
};

void BSStringT_SPrintF_2(FUN_14274d5b0_Buffer* out, const char* format, ...); // printf into the buffer

extern const char DAT_14307ee30[]; // "Duplicate object handle 0x%016I64X loaded from object handle"
extern const char DAT_142c4bb83[]; // ""

// Reasoned: writes the duplicate-handle message for the handle this points at into a BSFixedString.
struct FUN_14274d5b0_Handle
{
    uint64_t* handle;
    void lambda_897dc3f8_op_call(BSFixedString& message) const;
};

void FUN_14274d5b0_Handle::lambda_897dc3f8_op_call(BSFixedString& message) const
{
    FUN_14274d5b0_Buffer text;
    BSStringT_SPrintF_2(&text, DAT_14307ee30, *handle);
    message = text.text ? text.text : DAT_142c4bb83;
}
}   // namespace f4m_14274d5b0

// @f4 0x14274d630
// <lambda_523ce1a6935cc369bb2a3e6e41db82ae>::operator()   bsscriptinternalvirtualmachine.cpp:6769
namespace f4m_14274d640 {
// Layouts and names follow the build's type information for BSScriptInternalVirtualMachine.obj
// (src: PDB 1.10.155).

template <unsigned int N>
struct FixedLengthMemoryManagementPol
{
    char pMemberString[N];  // 000
};

template <unsigned int N>
struct __declspec(align(8)) BSStringT : FixedLengthMemoryManagementPol<N>
{
    char* pString;           // after the member buffer
    unsigned short sLen;     // +8
    unsigned short sMaxLen;  // +10

    BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}
};

template <unsigned int N>
struct BSStaticStringT : BSStringT<N>
{
};

// BSScript::IObjectHandlePolicy (src: PDB 1.10.155): the handle policy converts an object handle
// into the fixed string that names the object, the slot the re-create error message calls.
struct IObjectHandlePolicy
{
    virtual void dtr_IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 h);
    virtual bool GetHandleType(unsigned __int64 h, unsigned int* puiType);
    virtual bool IsHandleLoaded(unsigned __int64 h);
    virtual bool IsHandleObjectAvailable(unsigned __int64 h);
    virtual bool ShouldAttemptToCleanHandle(unsigned __int64 h);
    virtual unsigned __int64 EmptyHandle();
    virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void* apObject);
    virtual bool HasParent(unsigned __int64 h);
    virtual unsigned __int64 GetParentHandle(unsigned __int64 h);
    virtual unsigned __int64 GetHandleScriptsMovedFrom(unsigned __int64 h);
    virtual unsigned __int64 GetSaveRemappedHandle(unsigned __int64 h);
    virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 h);
    virtual void PersistHandle(unsigned __int64 h);
    virtual void ReleaseHandle(unsigned __int64 h);
    virtual void ConvertHandleToString(unsigned __int64 h, BSFixedString* arName);
};

struct VirtualMachine
{
    char pad00[0x90];
    IObjectHandlePolicy* pHandlePolicy;  // 90
};

// Captures of the object-table load functor (src: PDB 1.10.155).
struct LoadObjectTableFunctor
{
    VirtualMachine* pVM;                 // 00
    bool* pbHandleRemapped;              // 08
    unsigned __int64* pNewObjHandle;     // 10
    unsigned __int64* pCobjHandle;       // 18
    unsigned __int64* pScriptHandle;     // 20
    BSFixedString* pObjTypeName;         // 28
};

extern "C" void BSFixedString_ctor(BSFixedString* a_string);                 // BSFixedString::BSFixedString
extern "C" const char* BSFixedString_QString(BSFixedString* a_string);          // BSFixedString::QString
extern "C" void BSFixedString_op_shift_left(BSFixedString* a_string, const char* a_source);  // BSFixedString::operator<<
extern "C" void BSFixedString_dtor(BSFixedString* a_string);                 // BSFixedString::~BSFixedString
// BSStringT<char,1024,FixedLengthMemoryManagementPol>::SPrintF
extern "C" void BSStringT_SPrintF_2(BSStaticStringT<1024>* a_string, const char* a_format,
                              unsigned __int64 uiArg1, const char* pArg2, const char* pArg3);

extern "C" const char DAT_142c4bb83[];   // ""
extern "C" const char DAT_14307ee90[];   // "Unable to re-create object 0x%016I64X - a %s object attached to %s"

// Builds the message for an object that could not be re-created while loading the object table.
// <lambda_523ce1a6935cc369bb2a3e6e41db82ae>::operator()  (src: PDB 1.10.155)
void lambda_523ce1a6_op_call(LoadObjectTableFunctor* a_functor, BSFixedString* arMessage)
{
    BSFixedString sobjAttachedTo;
    BSFixedString_ctor(&sobjAttachedTo);

    unsigned __int64 huiHandle;
    if (*a_functor->pbHandleRemapped)
        huiHandle = *a_functor->pNewObjHandle;
    else
        huiHandle = *a_functor->pCobjHandle;
    a_functor->pVM->pHandlePolicy->ConvertHandleToString(huiHandle, &sobjAttachedTo);

    BSStaticStringT<1024> sbuffer;
    const char* pAttachedToName = BSFixedString_QString(&sobjAttachedTo);
    const char* pTypeName = BSFixedString_QString(a_functor->pObjTypeName);
    BSStringT_SPrintF_2(&sbuffer, DAT_14307ee90, *a_functor->pScriptHandle, pTypeName, pAttachedToName);

    const char* pMessage = sbuffer.pString != nullptr ? sbuffer.pString : DAT_142c4bb83;
    BSFixedString_op_shift_left(arMessage, pMessage);
    sbuffer.pString = nullptr;
    BSFixedString_dtor(&sobjAttachedTo);
}
}   // namespace f4m_14274d640

// @f4 0x14274d790
// <lambda_d3213256c0da41944ac2c7abd30007e5>::operator()   bsscriptinternalvirtualmachine.cpp:6853
namespace f4m_14274d7a0 {
extern char DAT_142c4bb83[];
extern char DAT_14307eee0[];
struct Buffer_14274e200 {
    char data[0x400];
    char* text;       // 400
    uint32_t length;  // 408
};
void BSStringT_SPrintF_2(Buffer_14274e200* buffer, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Formats the heading (format at 0x14307eee0) for the value into a buffer and copies its text (empty when none) into the message.
void lambda_d3213256_op_call(void*** value, void* message)
{
    Buffer_14274e200 buffer;
    buffer.text = 0;
    buffer.length = 0;
    BSStringT_SPrintF_2(&buffer, DAT_14307eee0, **value);
    BSFixedString_op_shift_left(message, buffer.text ? buffer.text : DAT_142c4bb83);
}
}   // namespace f4m_14274d7a0

// @f4 0x14274d800
// <lambda_7ae6587ca2f2ac6677b89b6271cd5955>::operator()   bsscriptinternalvirtualmachine.cpp:6862
namespace f4m_14274d810 {
extern char DAT_142c4bb83[];
extern char DAT_14307ef60[];
struct Buffer_14274e200 {
    char data[0x400];
    char* text;       // 400
    uint32_t length;  // 408
};
void BSStringT_SPrintF_2(Buffer_14274e200* buffer, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Formats the heading (format at 0x14307ef60) for the value into a buffer and copies its text (empty when none) into the message.
void lambda_7ae6587c_op_call(void*** value, void* message)
{
    Buffer_14274e200 buffer;
    buffer.text = 0;
    buffer.length = 0;
    BSStringT_SPrintF_2(&buffer, DAT_14307ef60, **value);
    BSFixedString_op_shift_left(message, buffer.text ? buffer.text : DAT_142c4bb83);
}
}   // namespace f4m_14274d810

// @f4 0x14274d870
// <lambda_65ce5eb2fd29efd6f24701dd6e9e314a>::operator()   bsscriptinternalvirtualmachine.cpp:6874
namespace f4m_14274d880 {
extern char DAT_142c4bb83[];
extern char DAT_14307efd0[];
struct Buffer_14274e200 {
    char data[0x400];
    char* text;       // 400
    uint32_t length;  // 408
};
const char* BSFixedString_QString(void* name);
void BSStringT_SPrintF_2(Buffer_14274e200* buffer, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Formats the heading (format at 0x14307efd0) for the name into a buffer and copies its text (empty when none) into the message.
void lambda_65ce5eb2_op_call(void** name, void* message)
{
    Buffer_14274e200 buffer;
    buffer.text = 0;
    buffer.length = 0;
    BSStringT_SPrintF_2(&buffer, DAT_14307efd0, BSFixedString_QString(*name));
    BSFixedString_op_shift_left(message, buffer.text ? buffer.text : DAT_142c4bb83);
}
}   // namespace f4m_14274d880

// @f4 0x14274db00
// <lambda_d269bb3ca57dbb686bb88e6fad76d718>::operator()   bsscriptinternalvirtualmachine.cpp:6968
namespace f4m_14274db10 {
struct StructTableEntry
{
    uint64_t identifier;
};

struct FixedString;

int BSsprintf_f(char* buffer, size_t size, const char* format, ...);
FixedString* BSFixedString_op_shift_left(FixedString* destination, const char* text);

void lambda_d269bb3c_op_call(const StructTableEntry* const& entry, FixedString& message)
{
    char buffer[1024];
    BSsprintf_f(buffer, sizeof(buffer),
        "Failed to write struct table entry for struct 0x%016I64X to save game", entry->identifier);
    BSFixedString_op_shift_left(&message, buffer);
}
}   // namespace f4m_14274db10

// @f4 0x14274db60
// <lambda_313bb6085fdf73625826a32c5e4089ed>::operator()   bsscriptinternalvirtualmachine.cpp:7019
namespace f4m_14274db70 {
extern char DAT_14307f0c0[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_op_shift_left(void*, const char*);

void lambda_313bb608_op_call(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307f0c0, v2);
    BSFixedString_op_shift_left(apArg2, buffer);
}
}   // namespace f4m_14274db70

// @f4 0x14274dbc0
// <lambda_305d2cc57e463c54eb8f5e94ed3475d0>::operator()   bsscriptinternalvirtualmachine.cpp:7031
namespace f4m_14274dbd0 {
extern char DAT_14307f120[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_op_shift_left(void*, const char*);

void lambda_305d2cc5_op_call(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307f120, v2);
    BSFixedString_op_shift_left(apArg2, buffer);
}
}   // namespace f4m_14274dbd0

// @f4 0x14274dc20
// <lambda_03937cd3aeb16f62e8fdf01fb07b776b>::operator()   bsscriptinternalvirtualmachine.cpp:7142
namespace f4m_14274dc30 {
extern char DAT_14307f1e0[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_op_shift_left(void*, const char*);

void lambda_03937cd3_op_call(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307f1e0, v2);
    BSFixedString_op_shift_left(apArg2, buffer);
}
}   // namespace f4m_14274dc30

// @f4 0x14274dc80
// <lambda_9c72b51fbcbdda30778ba9cbbd1dab26>::operator()   bsscriptinternalvirtualmachine.cpp:7157
namespace f4m_14274dc90 {
extern char DAT_14307f238[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_op_shift_left(void*, const char*);

void lambda_9c72b51f_op_call(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307f238, v2);
    BSFixedString_op_shift_left(apArg2, buffer);
}
}   // namespace f4m_14274dc90

// @f4 0x14274df90
// <lambda_ece9c0d99a1a8c11fc117563cae02c17>::operator()   bsscriptinternalvirtualmachine.cpp:7396
namespace f4m_14274dfa0 {
extern char DAT_14307dc98[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_op_shift_left(void*, const char*);

void lambda_ece9c0d9_op_call(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307dc98, v2);
    BSFixedString_op_shift_left(apArg2, buffer);
}
}   // namespace f4m_14274dfa0

// @f4 0x14274dff0
// <lambda_9455d53f6ddf9bb6036f7e3b2c460dbe>::operator()   bsscriptinternalvirtualmachine.cpp:7450
namespace f4m_14274e000 {
extern char DAT_14307f488[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_op_shift_left(void*, const char*);

void lambda_9455d53f_op_call(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307f488, v2);
    BSFixedString_op_shift_left(apArg2, buffer);
}
}   // namespace f4m_14274e000

// @f4 0x14274e050
// <lambda_fb99de7700baf0f89fdf3217d5d971e0>::operator()   bsscriptinternalvirtualmachine.cpp:7462
namespace f4m_14274e060 {
extern char DAT_14307f4b8[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_op_shift_left(void*, const char*);

void lambda_fb99de77_op_call(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307f4b8, v2);
    BSFixedString_op_shift_left(apArg2, buffer);
}
}   // namespace f4m_14274e060

// @f4 0x14274e0f0
// <lambda_7749ac3992c77a9bda53d67a638dc77c>::operator()   bsscriptinternalvirtualmachine.cpp:7756
namespace f4m_14274e100 {
namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

class BSIntrusiveRefCounted {
    uint32_t uiRefCount;
};

namespace BSStorageDefs {
    enum ErrorCode { kSuccess };
    enum SeekMode : int;
    class StreamBuffer {
    public:
        // Names inferred from stream preparation and writes.
        uint64_t uiCapacity;
        uint8_t* pBegin;
        uint8_t* pCurrent;
    };
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t, BSStorageDefs::SeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t, uint8_t*) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t, const uint8_t*);

    template<class T> BSStorageDefs::ErrorCode Write(T value)
    {
        BSStorageDefs::ErrorCode result = BSStorageDefs::kSuccess;
        if (UseStreamBuffer && upStreamBuffer) {
            result = PrepareStreamBuffer(sizeof(T));
            if (result == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* buffer = upStreamBuffer.get();
                *reinterpret_cast<T*>(buffer->pCurrent) = value;
                buffer->pCurrent += sizeof(T);
            }
        } else {
            result = Write(sizeof(T), reinterpret_cast<const uint8_t*>(&value));
        }
        return result;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t);
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

namespace BSScript {
    class IVirtualMachine : public BSIntrusiveRefCounted {
    public:
        virtual ~IVirtualMachine();
    };
    class IVMObjectBindInterface {
    public:
        virtual ~IVMObjectBindInterface();
    };
    class IVMSaveLoadInterface {
    public:
        virtual ~IVMSaveLoadInterface();
    };
    class Variable {
        uint64_t typeInfo; // TypeInfo read by WriteVariable.
    public:
        bool WriteVariable(BSStorage&, const IVMSaveLoadInterface&) const;
    };
    namespace Internal {
        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface {
        public:
            struct PendingLatentReturn {
                // Names inferred from SavePendingLatentReturns.
                uint32_t uiStackID;
                Variable returnValue;
            };
        };
    }
}

struct lambda_7749ac3992c77a9bda53d67a638dc77c {
    bool& success;
    BSStorage& storage;
    const BSScript::Internal::VirtualMachine* vm;
    BSContainer::ForEachResult operator()(const std::unique_ptr<BSScript::Internal::VirtualMachine::PendingLatentReturn>& aspCurReturn) const;
};

// src: PC_PDB_2019 0x14274e100
BSContainer::ForEachResult lambda_7749ac3992c77a9bda53d67a638dc77c::operator()(
    const std::unique_ptr<BSScript::Internal::VirtualMachine::PendingLatentReturn>& aspCurReturn) const
{
    if (aspCurReturn) {
        success = storage.Write(aspCurReturn->uiStackID) == BSStorageDefs::kSuccess;
        success = success && aspCurReturn->returnValue.WriteVariable(storage, *vm);
    }
    return success ? BSContainer::Continue : BSContainer::Stop;
}
}   // namespace f4m_14274e100

// @f4 0x14274e1f0
// <lambda_86ddea8a4e72be7b8eb04c3a7a1c175d>::operator()   bsscriptinternalvirtualmachine.cpp:7792
namespace f4m_14274e200 {
extern char DAT_142c4bb83[];
extern char DAT_14307f720[];
struct Buffer_14274e200 {
    char data[0x400];
    char* text;       // 400
    uint32_t length;  // 408
};
void BSStringT_SPrintF_2(Buffer_14274e200* buffer, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Formats the heading for the value into a buffer and copies its text (empty when none) into the message.
void lambda_86ddea8a_op_call(int32_t* value, void* message)
{
    Buffer_14274e200 buffer;
    buffer.text = 0;
    buffer.length = 0;
    BSStringT_SPrintF_2(&buffer, DAT_14307f720, *value);
    BSFixedString_op_shift_left(message, buffer.text ? buffer.text : DAT_142c4bb83);
}
}   // namespace f4m_14274e200

// @f4 0x14274f000
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHash   bstscattertable.h:606
namespace f4m_14274f010 {
extern void* BSTSmartPointer_op_assign_4(void* dst, const void* src);
extern void BSTScatterTableEntry_dtor(void* entry);

struct SmartPtr_14274f010 {
    void* ptr;
    __forceinline SmartPtr_14274f010& operator=(const SmartPtr_14274f010& o) {
        BSTSmartPointer_op_assign_4(this, &o);
        return *this;
    }
};

struct ScatterEntry_14274f010 {
    uint64_t key;
    SmartPtr_14274f010 value;
    ScatterEntry_14274f010* next;

    __forceinline ~ScatterEntry_14274f010() {
        BSTScatterTableEntry_dtor(this);
    }
};

struct ExtractFunctor_14274f010 {
    SmartPtr_14274f010* outValue;
};

struct ScatterTable_14274f010 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14274f010* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_14274f010* entries, uint32_t hash, const uint64_t* key, ExtractFunctor_14274f010* pred);
};

// src: PC_PDB_2019 0x14274f010
bool ScatterTable_14274f010::ConditionalRemoveAt(ScatterEntry_14274f010* entries, uint32_t hash, const uint64_t* key, ExtractFunctor_14274f010* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_14274f010* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_14274f010* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry_14274f010* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_14274f010();
                    } else {
                        cur->~ScatterEntry_14274f010();
                        memcpy_s(cur, sizeof(ScatterEntry_14274f010), next, sizeof(ScatterEntry_14274f010));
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
}   // namespace f4m_14274f010

// @f4 0x14274f300
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHash   bstscattertable.h:606
namespace f4m_14274f310 {
struct ScatterTableEntry14274f310
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry14274f310* next;
};

extern void BSTScatterTableEntry_dtor(ScatterTableEntry14274f310* entry);   // entry destructor

struct ScatterTable14274f310
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14274f310* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_14274f310(ScatterTable14274f310* table, ScatterTableEntry14274f310* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14274f310* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14274f310* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14274f310* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        BSTScatterTableEntry_dtor(entry);
                    } else {
                        BSTScatterTableEntry_dtor(entry);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14274f310

// @f4 0x14274f3f0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,B   bsthashmap.h:244
namespace f4m_14274f400 {
struct HashTable;

void BSCRC32_GenerateCRC_2(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_ConditionalRemoveAt_2(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(hash, key, 0);
        return BSTScatterTableKernel_ConditionalRemoveAt_2(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_ConditionalRemoveAt(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_14274f400

// @f4 0x14274f450
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:606
namespace f4m_14274f460 {
extern "C" {
    void __fastcall BSFixedString_dtor(void* str);
}

struct RefObj_14274f460 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct Owner_14274f460 {
    uint8_t pad00[0x228];
    RefObj_14274f460** arr;
};

struct MatchFn_14274f460 {
    Owner_14274f460* owner;
    uint32_t idx;
};

struct Entry_14274f460 {
    uint64_t key;
    RefObj_14274f460* val;
    Entry_14274f460* next;

    __forceinline void DestroyEntry() {
        RefObj_14274f460* v = val;
        next = 0;
        if (v) {
            if (_InterlockedExchangeAdd(&v->refCount, -1) - 1 == 0) {
                v->Destroy(1);
            }
        }
        BSFixedString_dtor(&key);
    }
};

struct Table_14274f460 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_14274f460* sentinel;

    // Removes a scatter-table entry whose value matches the functor target and releases its references.
    // src: PC_PDB_2019 0x14274f460
    bool ConditionalRemoveAt(Entry_14274f460* entries, uint32_t hash, const uint64_t& key, MatchFn_14274f460& matchFn);
};

bool Table_14274f460::ConditionalRemoveAt(Entry_14274f460* entries, uint32_t hash, const uint64_t& key, MatchFn_14274f460& matchFn) {
    bool removed = false;
    if (entries) {
        Entry_14274f460* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint64_t k = key;
            Entry_14274f460* prev = 0;
            do {
                if (cur->key == k) {
                    removed = (cur->val == matchFn.owner->arr[matchFn.idx]);
                    if (removed) {
                        Entry_14274f460* sent = sentinel;
                        Entry_14274f460* next = cur->next;
                        if (next == sent) {
                            if (prev) {
                                prev->next = sent;
                            }
                            cur->DestroyEntry();
                        } else {
                            cur->DestroyEntry();
                            memcpy_s(cur, sizeof(Entry_14274f460), next, sizeof(Entry_14274f460));
                            next->next = 0;
                        }
                        ++freeCount;
                    } else {
                        cur = sentinel;
                    }
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14274f460

// @f4 0x14274f5b0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:1167
namespace f4m_14274f5c0 {
struct Entry;
struct LookupOwner;

struct LookupKey
{
    LookupOwner* owner;
    uint32_t index;
};

struct PointerTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool BSTScatterTableKernel_ConditionalRemoveAt_2(Entry* storage, uint32_t hash, const void* const& key,
                       const LookupKey& lookup);
    bool BSTScatterTableBase_ConditionalRemoveAtImpl(const void* const& key, const LookupKey& lookup);
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, const void* key, uint32_t seed);

bool PointerTable::BSTScatterTableBase_ConditionalRemoveAtImpl(const void* const& key, const LookupKey& lookup)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_2(entries, hash, key, lookup);
}
}   // namespace f4m_14274f5c0

// @f4 0x14274f610
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:1200
namespace f4m_14274f620 {
struct Entry {
  unsigned __int64 key;
  struct EventRelay *value;
  Entry *next;
};
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned __int64, unsigned);
extern void *BSTSmartPointer_op_assign_4(void *, void *);
extern void BSTScatterTableBase_KillTable(void *, void (*)(void *, void *), bool);
extern void BSTScatterTableKernel_NoOpFunctor(void *, void *);
extern void Internal_EventRelay_RemoveAllRelays(void *, const void *);

struct InnerTable {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  unsigned size() const { return capacity - freeCount; }
  bool empty() const { return size() == 0; }
};
struct EventRelay {
  long references;
  long pad[3];
  InnerTable table;
};
struct BSTSmartPointerObject;
struct RemoveAllEventRelaysFunctor {
  const BSTSmartPointerObject &kDestObj;
  bool operator()(const unsigned __int64 &, EventRelay *const &value) {
    if (value)
      Internal_EventRelay_RemoveAllRelays(value, &kDestObj);
    return !value || value->table.empty();
  }
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct BSTScatterTableDefaultKVStorage;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage> struct BSTScatterTableEntry;
template <class EntryType> struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Alloc,
          unsigned Alignment>
struct BSTScatterTableTraits;
typedef BSTSmartPointer<EventRelay, BSTSmartPointerIntrusiveRefCount> EntryPtr;
typedef BSTScatterTableEntry<unsigned __int64, EntryPtr,
                             BSTScatterTableDefaultKVStorage>
    TableEntry;
typedef BSTScatterTableTraits<unsigned __int64, EntryPtr,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<unsigned __int64>,
                              BSTScatterTableHeapAllocator<TableEntry>, 8>
    TableTraits;
template <class Traits> class BSTScatterTableBase {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  template <class Predicate> void ConditionalRemoveImpl(Predicate &aFunctor);
};
template <>
template <>
// src: PC_PDB_2019 0x14274f620
void BSTScatterTableBase<TableTraits>::ConditionalRemoveImpl(
    RemoveAllEventRelaysFunctor &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (pTable) {
    bound = pTable + capacity;
    first = Seek(pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = pTable ? pTable + capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC_2(hash, curr->key, 0);
            Entry *chain = pTable + (hash & (capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = sentinel;
            }
            removed = curr;
          } else {
            curr->key = next->key;
            BSTSmartPointer_op_assign_4(&curr->value, &next->value);
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          EventRelay *entry = removed->value;
          if (entry) {
            if (!_InterlockedDecrement(&entry->references)) {
              BSTScatterTableBase_KillTable(&entry->table, BSTScatterTableKernel_NoOpFunctor, true);
              MemoryManager::Instance().Deallocate(entry, false);
            }
          }
          ++freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace f4m_14274f620

// @f4 0x14274fd50
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrus   bsthashmap.inl:35
namespace f4m_14274fd60 {
struct Node_14274fd60
{
    uint64_t pad;
    uint64_t member;
};

void BSTScatterTableKernel_NoOpFunctor_2(void* member);
void BSTScatterTableBase_KillTable_2(void* member, void (*callback)(void*), bool flag);
void BSTScatterTableBase_ForEachImpl_5(void* member, Node_14274fd60** other);

void BSTHashMapBase_CopyTo(Node_14274fd60* dest, Node_14274fd60* src)
{
    if (dest != src)
    {
        BSTScatterTableBase_KillTable_2(&src->member, BSTScatterTableKernel_NoOpFunctor_2, true);
        Node_14274fd60* source = src;
        BSTScatterTableBase_ForEachImpl_5(&dest->member, &source);
    }
}
}   // namespace f4m_14274fd60

// @f4 0x14274fda0
// BSTArray<BSScript::Variable,BSTArrayHeapAllocator>::CopyTo<BSScript::Variable,BSScrapArrayAllocator>   bstarray.inl:166
namespace f4m_14274fdb0 {
namespace BSScript {
    // A script value: its type and its data.
    class Variable {
    public:
        Variable& operator=(const Variable& arRHS)
        {
            Assign(arRHS);
            return *this;
        }

    private:
        void Assign(const Variable& arRHS);

        uint64_t uiType;
        uint64_t uiValue;
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x14274fdb0
template <>
template <>
bool BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::CopyTo<BSScript::Variable, BSScrapArrayAllocator>(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arDestArray), uiCapacity, size, sizeof(BSScript::Variable))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (auto& rItem : *this) {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_14274fdb0

// @f4 0x142750120
// BSTArray<BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_2b59ae28629803acaff033cc11727b77> >   bstarray.h:712
namespace f4m_142750130 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_2b59ae28_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_2(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_2b59ae28_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_142750130

// @f4 0x142750190
// BSTSmallSharedArray<BSScript::Internal::AttachedScript>::ForEach<<lambda_2f92f184fc9824f2a16d35a05f0b239b> >   bstsmallsharedarray.h:201
namespace f4m_1427501a0 {
namespace std {
    __declspec(dllimport, noreturn) void _Xbad_function_call();
}

struct Callable_1427501a0 {
    virtual void unk00();
    virtual void unk08();
    virtual uint32_t unk10(uint64_t* value);
};

struct FunctionState_1427501a0 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    Callable_1427501a0* target;         
};

struct FunctionWrapper_1427501a0 {
    FunctionState_1427501a0* state;     
};

union ValueData_1427501a0 {
    uint64_t value;                     
    uint64_t* values;                   
};

struct ValueList_1427501a0 {
    uint32_t count;                     
    ValueData_1427501a0 data;           
};

void BSTSmallSharedArray_ForEach(ValueList_1427501a0* list, FunctionWrapper_1427501a0* function)
{
    uint32_t count = list->count;
    uint64_t* values = count > 1 ? list->data.values : &list->data.value;

    uint32_t result = 1;
    for (uint32_t i = 0; i < list->count; ++i)
    {
        if (result != 1)
            break;

        uint64_t masked = values[i];
        FunctionState_1427501a0* state = function->state;
        uint64_t arg = masked & ~1ULL;
        Callable_1427501a0* target = state->target;
        if (target == 0)
            std::_Xbad_function_call();

        result = target->unk10(&arg);
    }
}
}   // namespace f4m_1427501a0

// @f4 0x142750240
// BSTScrapSet<unsigned __int64>::ForEach<<lambda_51394d9e3e32395b04d882f0fd98b26c> >   bstscrapset.h:82
namespace f4m_142750250 {
// src: reasoned name unknown; kept as the placeholder.
// In-order walk of a B-tree node: each child subtree (BSTBTreePolicy_IterateNode, which returns 1 to go on), then each item,
// which is handed to the visitor's second virtual function.

class Visitor142750250
{
public:
    virtual void v00();
    virtual void Visit(void* item);
};

struct Target142750250
{
    uint8_t unk00[0x98];
    Visitor142750250* visitor;
};

struct Holder142750250
{
    Target142750250* target;
};

// The walk's functor, passed by value.
struct Walker142750250
{
    Holder142750250* holder;
};

struct Node142750250
{
    void* items[6];
    Node142750250* children[7];
    uint32_t count;
};

int BSTBTreePolicy_IterateNode(Node142750250* node, Walker142750250* walker);

struct Tree142750250
{
    void* unk00;
    void* unk08;
    Node142750250* root;

    void BSTScrapSet_ForEach(Holder142750250* holder);
};

void Tree142750250::BSTScrapSet_ForEach(Holder142750250* holder)
{
    Walker142750250 walker = { holder };
    Node142750250* node = root;
    if (!node)
        return;
    uint32_t count = node->count;
    if (!count)
        return;
    Node142750250** child = node->children;
    void** item = node->items;
    do
    {
        if (*child && BSTBTreePolicy_IterateNode(*child, &walker) != 1)
            return;
        walker.holder->target->visitor->Visit(*item);
        ++child;
        ++item;
    } while (--count);
    if (*child)
        BSTBTreePolicy_IterateNode(*child, &walker);
}
}   // namespace f4m_142750250

// @f4 0x1427503a0
// BSTArray<std::unique_ptr<BSScript::Internal::VirtualMachine::PendingLatentReturn,std::default_delete<BSScript::Internal::VirtualMachine::PendingLatentReturn> >,BSTArrayHeapAllocator>::ForEach<<lambda_   bstarray.h:712
namespace f4m_1427503b0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_7749ac39_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_3(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_7749ac39_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1427503b0

// @f4 0x142750410
// BSTArray<BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_7f79f4e6c88250f6f74578cc2379b4b4> >   bstarray.h:712
namespace f4m_142750420 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_7f79f4e6_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_4(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_7f79f4e6_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_142750420

// @f4 0x142750480
// BSTSmallSharedArray<BSScript::Internal::AttachedScript>::ForEach<<lambda_930cba5d84e5ab0d55e2fed36d85771f> >   bstsmallsharedarray.h:201
namespace f4m_142750490 {
// BSTSmallSharedArray_ForEach_2: hands each element of a small array to lambda_930cba5d_op_call with the visitor, in order, while it answers 1
// (go on); returns the last answer (1 for an empty array). The array keeps a single element in place and more on the
// heap. The array, its elements and the visitor are private stand-ins in own words.

struct ArrayElement
{
    uint8_t unknown000[0x8];
};

class ElementVisitor;

uint32_t lambda_930cba5d_op_call(ElementVisitor& visitor, ArrayElement* element);

struct SmallArray
{
    uint32_t BSTSmallSharedArray_ForEach_2(ElementVisitor& visitor);

    ArrayElement* data() { return count > 1 ? heapElements : &localElement; }

    uint32_t count;
    union
    {
        ArrayElement* heapElements;
        ArrayElement localElement;
    };
};

uint32_t SmallArray::BSTSmallSharedArray_ForEach_2(ElementVisitor& visitor)
{
    ArrayElement* elements = data();
    uint32_t result = 1;
    for (uint32_t i = 0; i < count && result == 1; ++i)
        result = lambda_930cba5d_op_call(visitor, &elements[i]);
    return result;
}
}   // namespace f4m_142750490

// @f4 0x1427504f0
// BSTSmallSharedArray<BSScript::Internal::AttachedScript>::ForEach<<lambda_930cba5d84e5ab0d55e2fed36d85771f> >   bstsmallsharedarray.h:212
namespace f4m_142750500 {
// BSTSmallSharedArray_ForEach_3: hands each element of a small array to lambda_930cba5d_op_call with the visitor, in order, while it answers 1
// (go on); returns the last answer (1 for an empty array). The array keeps a single element in place and more on the
// heap. The array, its elements and the visitor are private stand-ins in own words.

struct ArrayElement
{
    uint8_t unknown000[0x8];
};

class ElementVisitor;

uint32_t lambda_930cba5d_op_call(ElementVisitor& visitor, ArrayElement* element);

struct SmallArray
{
    uint32_t BSTSmallSharedArray_ForEach_3(ElementVisitor& visitor);

    ArrayElement* data() { return count > 1 ? heapElements : &localElement; }

    uint32_t count;
    union
    {
        ArrayElement* heapElements;
        ArrayElement localElement;
    };
};

uint32_t SmallArray::BSTSmallSharedArray_ForEach_3(ElementVisitor& visitor)
{
    ArrayElement* elements = data();
    uint32_t result = 1;
    for (uint32_t i = 0; i < count && result == 1; ++i)
        result = lambda_930cba5d_op_call(visitor, &elements[i]);
    return result;
}
}   // namespace f4m_142750500

// @f4 0x1427505e0
// BSTSmallSharedArray<BSScript::Internal::AttachedScript>::ForEach<<lambda_b22c91e95356f0fcd2a8e441819ee42e> >   bstsmallsharedarray.h:201
namespace f4m_1427505f0 {
extern "C" void BSScript_Object_DumpVarsPointingAtObjToLog(void* aObject, const char* apLinePrefix, void* aFunctor, void* arLogger);
extern "C" const char DAT_1430370d0[];

struct AttachedScriptArray {
    uint32_t uiSize;
    union { void* pExternalStorage; unsigned char InternalStorage[8]; };
};
struct BSStaticStringT64 { char Buffer[64]; char* pString; };
struct VirtualMachine { char pad[0x80]; void* rkErrorLogger; };
struct DumpVarsFunctor { void* aObject; VirtualMachine* thisPtr; BSStaticStringT64* indentedPrefix; };

// src: PC_PDB_2019 0x1427505f0
__int64 BSTSmallSharedArray_ForEach_4(const AttachedScriptArray* thisPtr, const DumpVarsFunctor& arFunctor)
{
    unsigned __int64* items = (thisPtr->uiSize > 1)
        ? (unsigned __int64*)thisPtr->pExternalStorage
        : (unsigned __int64*)thisPtr->InternalStorage;

    for (uint32_t i = 0; i < thisPtr->uiSize; ++i) {
        unsigned __int64 obj = items[i] & 0xFFFFFFFFFFFFFFFEULL;
        if (obj) {
            const char* text = "";
            if (arFunctor.indentedPrefix->pString)
                text = arFunctor.indentedPrefix->pString;
            BSScript_Object_DumpVarsPointingAtObjToLog((void*)obj, DAT_1430370d0 ? text : text, arFunctor.aObject, arFunctor.thisPtr->rkErrorLogger);
        }
    }
    return 1;
}
}   // namespace f4m_1427505f0

// @f4 0x142750680
// BSTArray<std::unique_ptr<BSScript::Internal::VirtualMachine::PendingLatentReturn,std::default_delete<BSScript::Internal::VirtualMachine::PendingLatentReturn> >,BSTArrayHeapAllocator>::ForEach<<lambda_   bstarray.h:700
namespace f4m_142750690 {
extern "C" void BSScript_Variable_PreSave(void* self, void* arg);

struct Cls_142750690 {
    void** data;
    uint64_t unk08;
    uint32_t size;
    uint32_t unk14;
};

extern "C" uint32_t BSTArray_ForEach_5(Cls_142750690* self, void** other)
{
    void** begin;
    if (self->size == 0) {
        begin = nullptr;
    } else {
        begin = self->data;
    }
    void** end;
    if (self->size == 0) {
        end = nullptr;
    } else {
        end = self->data + self->size;
    }
    while (begin != end) {
        void* item = *begin;
        if (item != nullptr) {
            void* arg = *other;
            void* rdx;
            if (arg != nullptr) {
                rdx = static_cast<uint8_t*>(arg) + 0x18;
            } else {
                rdx = nullptr;
            }
            BSScript_Variable_PreSave(static_cast<uint8_t*>(item) + 8, rdx);
        }
        ++begin;
    }
    return 1;
}
}   // namespace f4m_142750690

// @f4 0x142750780
// BSTSetBase<BSTSetTraits<BSFixedString,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<BSScript::Internal::`anonymous namespace'::BuildReloadListFunctor>   bstset.h:95
namespace f4m_142750790 {
extern "C" void Internal_BuildReloadListFunctor_ProcessType(void* ctx, const uint64_t* key);
struct _142750790_Entry {
    uint64_t key;
    _142750790_Entry* next;
};

struct _142750790_Iter {
    _142750790_Entry* cur;
    _142750790_Entry* end;

    _142750790_Iter(_142750790_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _142750790_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _142750790_Entry* entries;

    _142750790_Iter Begin() const {
        return _142750790_Iter(entries, cap);
    }

    _142750790_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x142750790
void _142750790_TraverseEntries(_142750790_Table* table, void* ctx) {
    _142750790_Iter it = table->Begin();
    _142750790_Entry* end = table->End();
    while (it.cur != end) {
        Internal_BuildReloadListFunctor_ProcessType(ctx, &it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_142750790

// @f4 0x142750830
// BSTArray<BSScript::Internal::FunctionMessage,BSTArrayHeapAllocator>::ForEach<BSScript::Internal::`anonymous namespace'::DumpEmptyWaitingCallsFunctor>   bstarray.h:676
namespace f4m_142750840 {
struct BSTObjectArenaScrapAlloc {};

template <class T>
struct BSTScrapSet {
    struct Entry {};
};

template <class Key, class Value, class Entry, class Alloc, uint32_t Size, bool Flag>
struct BSTBTreePolicy {
    bool SetAtImpl(const Key& key, const Value& value);

    bool SetAt(Key key) {
        return SetAtImpl(key, key);
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSScript {
    class ErrorLogger {};

    class Stack;

    namespace Internal {
        class IFuncCallQuery {};

        struct FunctionMessage {
            uint32_t type;
            uint32_t pad04;
            BSTSmartPointer<Stack> stack;
            BSTSmartPointer<IFuncCallQuery> funcQuery;
        };
    }

    class Stack {
    public:
        void DumpDebugInfo(
            const BSTSmartPointer<Internal::IFuncCallQuery>& funcQuery,
            ErrorLogger& logger) const;

        uint8_t pad00[0x58];
        uint32_t frames;
        uint8_t pad5C[0x24];
        uint32_t stackID;
    };
}

template <class T>
struct MessageArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    T* begin() const { return base.size == 0 ? 0 : static_cast<T*>(allocator.data); }
    T* end() const { return base.size == 0 ? 0 : static_cast<T*>(allocator.data) + base.size; }
};

struct DumpEmptyWaitingCallsFunctor {
    typedef BSTBTreePolicy<uint32_t, uint32_t, BSTScrapSet<uint32_t>::Entry, BSTObjectArenaScrapAlloc, 128, false> StackSet;

    StackSet& dumpedStacks;
    BSScript::ErrorLogger& logger;

    int operator()(const BSScript::Internal::FunctionMessage& msg) const {
        if (msg.type == 1 && msg.stack.ptr->frames == 0) {
            dumpedStacks.SetAt(msg.stack.ptr->stackID);
            msg.stack.ptr->DumpDebugInfo(msg.funcQuery, logger);
        }
        return 1;
    }
};

int BSTArray_ForEach_6(const MessageArray<BSScript::Internal::FunctionMessage>* messages,
                  DumpEmptyWaitingCallsFunctor& functor)
{
    for (const BSScript::Internal::FunctionMessage* it = messages->begin(), *last = messages->end(); it != last; ++it) {
        if (functor(*it) == 0) {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_142750840

// @f4 0x1427508d0
// BSTArray<BSScript::Internal::SuspendedStack,BSTArrayHeapAllocator>::ForEach<BSScript::Internal::`anonymous namespace'::DumpEmptyWaitingCallsFunctor>   bstarray.h:676
namespace f4m_1427508e0 {
struct Entry_1427508e0
{
    uint64_t key;
    uint64_t value;
};

struct EntryArray_1427508e0
{
    Entry_1427508e0* data;
    uint8_t unk08[8];
    uint32_t count;
};

struct Target_1427508e0
{
    uint8_t unk00[0x58];
    int32_t unk58;
    uint8_t unk5c[0x24];
    int32_t unk80;
};

struct Context_1427508e0
{
    void* unk00;
    void* unk08;
};

void BSTBTreePolicy_SetAtImpl(void* a, int* value, int* out);
void BSScript_Stack_DumpDebugInfo(Target_1427508e0* target, uint64_t* value, void* arg);

int BSTArray_ForEach_7(EntryArray_1427508e0* array, Context_1427508e0* context)
{
    Entry_1427508e0* end = 0;
    Entry_1427508e0* begin = 0;
    if (array->count != 0)
    {
        begin = array->data;
        end = begin + array->count;
    }
    for (Entry_1427508e0* entry = begin; entry != end; ++entry)
    {
        Target_1427508e0* target = (Target_1427508e0*)entry->key;
        if (target->unk58 == 0)
        {
            int value = target->unk80;
            BSTBTreePolicy_SetAtImpl(context->unk00, &value, &value);
            BSScript_Stack_DumpDebugInfo((Target_1427508e0*)entry->key, &entry->value, context->unk08);
        }
    }
    return 1;
}
}   // namespace f4m_1427508e0

// @f4 0x142750960
// BSTCommonLLMessageQueue<BSScript::Internal::FunctionMessage>::ForEach<BSScript::Internal::`anonymous namespace'::DumpEmptyWaitingCallsFunctor>   bstmessagequeue.h:467
namespace f4m_142750970 {
struct BSTSmartPointerIntrusiveRefCount;   // src: PC_PDB_2019 class layout BSTSmartPointer
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {   // src: PC_PDB_2019 class layout BSTSmartPointer (one pointer)
public:
    T* operator->() const { return pPtr; }   // src: reasoned
    T* pPtr;
};

// src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

// src: PC_PDB_2019 BSTScrapSet<unsigned int> (the B-tree map policy it is built on)
struct BSTObjectArenaScrapAlloc;
template <class T> class BSTScrapSet;
template <class Key, class Value, class Entry, class Alloc, unsigned int N, unsigned int M>
class BSTBTreePolicy {
public:
    bool SetAtImpl(const Key& akKey, const Value& akValue);   // shared symbol map
};
template <class T>
class BSTScrapSet {
public:
    struct Entry;
    typedef BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Map_t;   // src: reasoned (the map's policy type)
    bool Insert(T aValue) { return reinterpret_cast<Map_t*>(this)->SetAtImpl(aValue, aValue); }   // src: reasoned (a set stores the key as its own value); Q14: the set's map sits at offset 0 and is reached through its policy type
};

namespace BSScript {
    class ErrorLogger;
    class IMemoryPagePolicy;
    class IProfilePolicy;
    class StackFrame;

    // src: PC_PDB_2019 BSScript::TypeInfo
    class TypeInfo {
    public:
        unsigned __int64 uData;
    };
    // src: PC_PDB_2019 BSScript::Variable
    class Variable {
    public:
        TypeInfo VarType;
        unsigned __int64 uiValue;
    };

    namespace Internal { class IFuncCallQuery; }

    // src: PC_PDB_2019 BSScript::Stack (members up to uiStackID)
    class Stack : public BSIntrusiveRefCounted {
    public:
        struct MemoryPageData;
        enum State {};
        enum FreezeState {};
        void DumpDebugInfo(const BSTSmartPointer<Internal::IFuncCallQuery>& akFuncQuery, ErrorLogger& akErrorLogger) const;   // shared symbol map

        IMemoryPagePolicy& rkPolicy;
        IProfilePolicy* pProfilePolicy;
        BSTArray<MemoryPageData, BSTSmallArrayHeapAllocator<48> > kPages;
        unsigned int uiFrames;
        StackFrame* pTop;
        State eState;
        FreezeState eFreezeState;
        Variable kReturnValue;
        unsigned int uiStackID;
    };

    namespace Internal {
        // src: PC_PDB_2019 BSScript::Internal::FunctionMessage
        struct FunctionMessage {
            enum Type { kNone = 0, kCall = 1 };   // src: reasoned (1 = a call still waiting to run)
            Type eType;
            BSTSmartPointer<Stack> pStack;
            BSTSmartPointer<IFuncCallQuery> pFuncQuery;
        };
    }
}

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };   // src: PC_PDB_2019 BSContainer::ForEachResult (enumerator names src: reasoned)
}

// src: PC_PDB_2019 BSTMessageQueue<T>
template <class T>
class BSTMessageQueue {
public:
    virtual ~BSTMessageQueue();
};

// src: PC_PDB_2019 BSTCommonMessageQueue<T>
template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    bool TryLock() const   // src: reasoned (take the lock word 0 -> 1)
    {
        return _InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<unsigned int*>(&uiLock)), 1, 0) == 0;
    }

    void Unlock() const   // src: reasoned (give the lock word back 1 -> 0)
    {
        _mm_mfence();
        _InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<unsigned int*>(&uiLock)), 0, 1);
    }

    unsigned int uiLock;
};

template <class T> class BSTFreeList;
// src: PC_PDB_2019 BSTFreeListElem<T>
template <class T>
struct BSTFreeListElem {
    unsigned char RawElem[sizeof(T)];
    BSTFreeListElem* pNext;
};

// src: PC_PDB_2019 BSTCommonLLMessageQueue<T>
template <class T>
class BSTCommonLLMessageQueue : public BSTCommonMessageQueue<T> {
public:
    template <class F>
    void ForEach(F& akFunctor) const;

    BSTFreeList<T>* pFreeList;
    BSTFreeListElem<T>* pHead;
    BSTFreeListElem<T>** ppTail;
};

namespace BSScript {
    namespace Internal {
        namespace {
            // src: PC_PDB_2019 BSScript::Internal::`anonymous-namespace'::DumpEmptyWaitingCallsFunctor
            class DumpEmptyWaitingCallsFunctor {
            public:
                // src: PC_PDB_2019 0x14275e2d0 (inline here)
                BSContainer::ForEachResult operator()(const FunctionMessage& akMessage)
                {
                    if (akMessage.eType == FunctionMessage::kCall && akMessage.pStack->uiFrames == 0) {
                        rkStacksAlreadyDumped.Insert(akMessage.pStack->uiStackID);
                        akMessage.pStack->DumpDebugInfo(akMessage.pFuncQuery, rkErrorLogger);
                    }
                    return BSContainer::kContinue;
                }

                BSTScrapSet<unsigned int>& rkStacksAlreadyDumped;
                ErrorLogger& rkErrorLogger;
            };
        }
    }
}

// src: PC_PDB_2019 0x142750970
template <class T>
template <class F>
void BSTCommonLLMessageQueue<T>::ForEach(F& akFunctor) const
{
    bool bLocked = false;
    while (!bLocked) {
        bLocked = this->TryLock();
        if (bLocked) {
            _mm_mfence();
            for (BSTFreeListElem<T>* pElem = pHead; pElem; pElem = pElem->pNext) {
                if (akFunctor(*reinterpret_cast<const T*>(pElem->RawElem)) == BSContainer::kStop) {
                    break;
                }
            }
            this->Unlock();        }
    }

}

// the instance at this address
template void BSTCommonLLMessageQueue<BSScript::Internal::FunctionMessage>::ForEach<BSScript::Internal::DumpEmptyWaitingCallsFunctor>(BSScript::Internal::DumpEmptyWaitingCallsFunctor&) const;
}   // namespace f4m_142750970

// @f4 0x142750a10
// BSTCommonStaticMessageQueue<BSScript::Internal::SuspendedStack,128>::ForEach<BSScript::Internal::`anonymous namespace'::DumpEmptyWaitingCallsFunctor>   bstmessagequeue.h:311
namespace f4m_142750a20 {
// A script stack that is waiting while the virtual machine runs another one.
// src: PDB 1.10.155
struct BSScriptStack
{
    unsigned char pad0[0x58];
    unsigned int uiFrames;   // 0x58
    unsigned char pad1[0x24];
    unsigned int uiStackID;  // 0x80
};

namespace BSScript
{
namespace Internal
{
// One entry of the lock-free queue: the suspended stack and the function call
// query it was suspended on. // src: PDB 1.10.155
struct SuspendedStack
{
    BSScriptStack* pStack;                 // 0x00
    unsigned char FuncCallQuery[8];        // 0x08
};

namespace
{
// src: PC_PDB_2019 0x142750a20
struct DumpEmptyWaitingCallsFunctor
{
    void* rkStacksAlreadyDumped;   // 0x00
    void* rkErrorLogger;           // 0x08
};
}   // namespace
}   // namespace Internal
}   // namespace BSScript

using BSScript::Internal::SuspendedStack;
using BSScript::Internal::DumpEmptyWaitingCallsFunctor;

// BSTLocklessQueue::PtrMultiProdCons<BSScript::Internal::SuspendedStack,256,0>:
// the 256 slots followed by the cursors, each cursor on its own 128-byte line so
// the producers and the consumer do not share it. // src: PDB 1.10.155
struct SuspendedStackQueue
{
    SuspendedStack* slots[256];            // 0x000
    volatile unsigned int uiQueueStart;    // 0x800
    unsigned int padStart[31];
    volatile unsigned int uiQueueFetched;  // 0x880
    unsigned int padFetched[31];
    volatile unsigned int uiQueueEnd;      // 0x900
    unsigned int padEnd[31];
    volatile unsigned int uiQueueAlloced;  // 0x980
};

// BSTLocklessQueue::ObjMultiProdCons<BSScript::Internal::SuspendedStack,128,0>
// src: PDB 1.10.155
struct SuspendedStackPool
{
    SuspendedStack entries[128];   // 0x000
    SuspendedStackQueue Queued;    // 0x800
};

// BSTCommonStaticMessageQueue<BSScript::Internal::SuspendedStack,128>
// src: PDB 1.10.155
struct BSTCommonStaticMessageQueue
{
    unsigned char pad0[0x80];
    unsigned char QueueBuffer[0x1c00];   // 0x080
    SuspendedStackPool* pLLQueue;        // 0x1c80

    void ForEach(DumpEmptyWaitingCallsFunctor& akFunctor) const;
};

SuspendedStack* BSTLocklessQueue_PtrMultiProdCons_Next(SuspendedStackQueue* queue);
void BSTLocklessQueue_PtrMultiProdCons_Add(SuspendedStackQueue* queue, SuspendedStack* item);
void BSTBTreePolicy_SetAtImpl(void* map, const unsigned int* key, const unsigned int* value);
void BSScript_Stack_DumpDebugInfo(BSScriptStack* stack, void* funcCallQuery, void* logger);

// Takes every entry that is queued right now out of the queue and puts it back,
// so the queue comes out in the same order it went in, and reports the stacks
// that have no frames left: those are the calls that are still waiting.
// src: PC_PDB_2019 0x142750a20
void BSTCommonStaticMessageQueue::ForEach(DumpEmptyWaitingCallsFunctor& akFunctor) const
{
    SuspendedStackPool* pLLQueue = this->pLLQueue;
    unsigned int uiQueueEndRaw = pLLQueue->Queued.uiQueueEnd;
    unsigned int uiQueueStartRaw = pLLQueue->Queued.uiQueueStart;
    int uiQueueStart = (unsigned char)uiQueueStartRaw;
    int uiQueueEnd = (unsigned char)uiQueueEndRaw;
    unsigned int uiRemaining;

    if (uiQueueEnd >= uiQueueStart)
        uiRemaining = uiQueueEnd - uiQueueStart;
    else
        uiRemaining = uiQueueEnd - uiQueueStart + 0x100;

    if (uiRemaining == 0)
        return;

    bool bHaveEntry;
    do
    {
        SuspendedStack* pSuspended = BSTLocklessQueue_PtrMultiProdCons_Next(&this->pLLQueue->Queued);
        if (pSuspended)
        {
            if (pSuspended->pStack->uiFrames == 0)
            {
                unsigned int uiStackID = pSuspended->pStack->uiStackID;
                BSTBTreePolicy_SetAtImpl(akFunctor.rkStacksAlreadyDumped, &uiStackID, &uiStackID);
                BSScript_Stack_DumpDebugInfo(pSuspended->pStack, pSuspended->FuncCallQuery, akFunctor.rkErrorLogger);
            }
            bHaveEntry = true;
            BSTLocklessQueue_PtrMultiProdCons_Add(&this->pLLQueue->Queued, pSuspended);
        }
        else
        {
            bHaveEntry = false;
        }
        --uiRemaining;
    } while (uiRemaining != 0 && bHaveEntry);

    bool bKeepRotating = true;
    while (uiRemaining != 0)
    {
        --uiRemaining;
        if (!bKeepRotating)
            break;

        SuspendedStack* pSuspended = BSTLocklessQueue_PtrMultiProdCons_Next(&this->pLLQueue->Queued);
        if (pSuspended)
            BSTLocklessQueue_PtrMultiProdCons_Add(&this->pLLQueue->Queued, pSuspended);
        else
            bKeepRotating = false;
    }
}
}   // namespace f4m_142750a20

// @f4 0x142750b50
// BSTArray<BSScript::Internal::FunctionMessage,BSTArrayHeapAllocator>::ForEach<BSScript::Internal::`anonymous namespace'::PreSaveFunctor>   bstarray.h:676
namespace f4m_142750b60 {
namespace BSContainer
{
enum ForEachResult { kContinue = 1, kStop = 0 };
}

namespace BSScript {
class IVMSaveLoadInterface;
namespace Internal {

class IFuncCallQuery
{
public:
    void PreSave(IVMSaveLoadInterface& arSaveLoadInterface) const;
};

struct FunctionMessage
{
    char pad00[0x10];
    IFuncCallQuery* spFuncCallQuery;    // 0x10
};

namespace {
struct PreSaveFunctor
{
    BSContainer::ForEachResult operator()(FunctionMessage& arMsg)
    {
        if (arMsg.spFuncCallQuery)
            arMsg.spFuncCallQuery->PreSave(*pSaveLoadInterface);
        return BSContainer::kContinue;
    }
    IVMSaveLoadInterface* pSaveLoadInterface;
};
}

struct MessageArray_142750b60
{
    FunctionMessage* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    FunctionMessage* begin() { return size == 0 ? 0 : data; }
    FunctionMessage* end() { return size == 0 ? 0 : data + size; }
};

// src: PC_PDB_2019 0x142750b60
BSContainer::ForEachResult ForEach_142750b60(MessageArray_142750b60* self, PreSaveFunctor& functor)
{
    FunctionMessage* it = self->begin();
    FunctionMessage* last = self->end();
    for (; it != last; ++it)
        functor(*it);
    return BSContainer::kContinue;
}

}
}
}   // namespace f4m_142750b60

// @f4 0x142750bc0
// BSTArray<BSScript::Internal::SuspendedStack,BSTArrayHeapAllocator>::ForEach<BSScript::Internal::`anonymous namespace'::PreSaveFunctor>   bstarray.h:676
namespace f4m_142750bd0 {
struct ScriptObject
{
	void Internal_IFuncCallQuery_PreSave(void* a_arg);
};

struct ObjectEntry
{
	uint64_t      key;     // 00
	ScriptObject* object;  // 08
};

// Array of entries: data, capacity, size.
struct ObjectEntryArray
{
	ObjectEntry* begin() const
	{
		ObjectEntry* result = 0;
		if (size)
			result = data;
		return result;
	}
	ObjectEntry* end() const
	{
		ObjectEntry* result = 0;
		if (size)
			result = data + size;
		return result;
	}

	ObjectEntry* data;      // 00
	uint32_t     capacity;  // 08
	uint32_t     unk0C;     // 0C
	uint32_t     size;      // 10

	uint32_t BSTArray_ForEach_8(void** a_arg);
};

// src: reasoned - forwards the argument to every object in the array; always continues.
uint32_t ObjectEntryArray::BSTArray_ForEach_8(void** a_arg)
{
	ObjectEntry* it = begin();
	ObjectEntry* last = end();
	for (; it != last; ++it) {
		if (it->object)
			it->object->Internal_IFuncCallQuery_PreSave(*a_arg);
	}
	return 1;
}
}   // namespace f4m_142750bd0

// @f4 0x142750c30
// BSTArray<BSTSmartPointer<BSScript::Array,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<BSScript::Internal::`anonymous namespace'::PreSaveFunctor>   bstarray.h:676
namespace f4m_142750c40 {
class Element;

extern "C" void BSScript_Array_PreSave(Element* element, void* visitor);

class Visitor
{
public:
    void* visitorData;
    uint8_t unknown008[0x10];
    uint32_t count;
};

class ElementArray
{
public:
    Element** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t BSTArray_ForEach_9(ElementArray* array, Visitor* visitor)
{
    Element** begin = array->count == 0 ? 0 : array->items;
    Element** end = array->count == 0 ? 0 : array->items + array->count;
    for (Element** element = begin; element != end; ++element)
    {
        ++visitor->count;
        if (*element)
            BSScript_Array_PreSave(*element, visitor->visitorData);
    }
    return 1;
}
}   // namespace f4m_142750c40

// @f4 0x142750ca0
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<BSScript::Internal::`anonymous namespace'::PreSaveFunctor>   bstarray.h:676
namespace f4m_142750cb0 {
// A list of element pointers: the block, its capacity and the number of elements in use.
struct PointerList {
    void** items;
    uint64_t capacity;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : items; }
    void** end() const { return count == 0 ? 0 : items + count; }
};

void BSScript_Object_PreSave(void* element, void* value);

// Passes the value to every non-null element of the list.
int BSTArray_ForEach_10(PointerList* list, void** value)
{
    for (void* element : *list) {
        if (element != 0) {
            BSScript_Object_PreSave(element, *value);
        }
    }
    return 1;
}
}   // namespace f4m_142750cb0

// @f4 0x142750d00
// BSTArray<BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<BSScript::Internal::`anonymous namespace'::PreSaveFunctor>   bstarray.h:676
namespace f4m_142750d10 {
class Node;
class Processor;

extern "C" void BSScript_Struct_PreSave(Node* node, void* context);

class Processor
{
public:
    void* unknown000;
    uint8_t unknown008[0xC];
    uint32_t count;
};

class NodeArray
{
public:
    uint32_t BSTArray_ForEach_11(Processor* processor);

    Node** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t NodeArray::BSTArray_ForEach_11(Processor* processor)
{
    Node** current = count == 0 ? 0 : items;
    Node** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
    {
        ++processor->count;
        if (*current)
            BSScript_Struct_PreSave(*current, processor->unknown000);
    }
    return 1;
}
}   // namespace f4m_142750d10

// @f4 0x142750d70
// BSTCommonLLMessageQueue<BSScript::Internal::FunctionMessage>::ForEach<BSScript::Internal::`anonymous namespace'::PreSaveFunctor>   bstmessagequeue.h:467
namespace f4m_142750d80 {
extern "C" void Internal_IFuncCallQuery_PreSave(void* a, void* b);

struct Cls_142750d80 {
    uint8_t unk00[8];
    volatile long lock;
    uint8_t unk0c[4];
    uint8_t unk10[8];
    void* head;
};

struct Node_142750d80 {
    uint8_t unk00[0x10];
    void* unk10;
    Node_142750d80* next;
};

extern "C" void BSTCommonLLMessageQueue_ForEach_2(Cls_142750d80* self, void** arg)
{
    long one = 1;
    bool done;
    do {
        done = _InterlockedCompareExchange(&self->lock, one, 0) == 0;
    } while (!done);
    _mm_mfence();
    Node_142750d80* node = static_cast<Node_142750d80*>(self->head);
    if (node != nullptr) {
        do {
            void* p = node->unk10;
            if (p != nullptr) {
                Internal_IFuncCallQuery_PreSave(p, *arg);
            }
            node = node->next;
        } while (node != nullptr);
    }
    _mm_mfence();
    _InterlockedCompareExchange(&self->lock, 0, one);
}
}   // namespace f4m_142750d80

// @f4 0x142750df0
// BSTCommonStaticMessageQueue<BSScript::Internal::SuspendedStack,128>::ForEach<BSScript::Internal::`anonymous namespace'::PreSaveFunctor>   bstmessagequeue.h:311
namespace f4m_142750e00 {
struct LockFreePointerRing142767b00;
namespace BSScript {
class IVMSaveLoadInterface;
namespace Internal {
class IFuncCallQuery;
}
}
void * PopPointer_142767b00(LockFreePointerRing142767b00 *);
void BSTCommonStaticMessageQueue_ForEach_2(int64_t a1,uint64_t *a2);
namespace BSScript {
namespace Internal {
class IFuncCallQuery {
public:
    void PreSave(BSScript::IVMSaveLoadInterface &) const;
};
}
}

void BSTLocklessQueue_PtrMultiProdCons_Add(uint8_t *, uint8_t *);

struct Ring_FUN_142750e00 {
    uint8_t pad0000[0x1000];
    volatile uint32_t read;
    uint8_t pad1004[0xfc];
    volatile uint32_t write;
};

void BSTCommonStaticMessageQueue_ForEach_2(int64_t a1,uint64_t *a2)
{
    bool v1;
    uint8_t *v2;
    Ring_FUN_142750e00 *ring;
    uint32_t w;
    uint32_t r;
    int v3;
    int v4;
    int v5;

    ring = *(Ring_FUN_142750e00 **)(a1 + 0x1c80);
    w = ring->write;
    r = ring->read;
    v3 = (uint8_t)r;
    v4 = (uint8_t)w;
    if (v4 >= v3) {
        v5 = v4 - v3;
    }
    else {
        v5 = v4 - v3 + 0x100;
    }
    if (v5 != 0) {
        do {
            v2 = ((uint8_t *)(PopPointer_142767b00((LockFreePointerRing142767b00 *)((uint8_t *)(*(int64_t *)(a1 + 0x1c80) + 0x800))))) ;
            if (v2 != (uint8_t *)0x0) {
                if (*(uint8_t **)(v2 + 8) != (uint8_t *)0x0) {
                    ((BSScript::Internal::IFuncCallQuery *)(*(uint8_t **)(v2 + 8)))->PreSave(*(BSScript::IVMSaveLoadInterface *)((uint8_t *)*a2));
                }
                v1 = true;
                BSTLocklessQueue_PtrMultiProdCons_Add((uint8_t *)(*(int64_t *)(a1 + 0x1c80) + 0x800),v2);
            }
            else {
                v1 = false;
            }
            v5 = v5 + -1;
        } while ((v5 != 0) && (v1));
        v1 = true;
        while ((v5 != 0 && (v5 = v5 + -1, v1))) {
            v2 = ((uint8_t *)(PopPointer_142767b00((LockFreePointerRing142767b00 *)((uint8_t *)(*(int64_t *)(a1 + 0x1c80) + 0x800))))) ;
            if (v2 != (uint8_t *)0x0) {
                BSTLocklessQueue_PtrMultiProdCons_Add((uint8_t *)(*(int64_t *)(a1 + 0x1c80) + 0x800),v2);
            }
            else {
                v1 = false;
            }
        }
    }
    return;
}
}   // namespace f4m_142750e00

// @f4 0x142750f40
// BSTSmallSharedArray<BSScript::Internal::AttachedScript>::ForEach<BSScript::Internal::`anonymous namespace'::PreSaveFunctor>   bstsmallsharedarray.h:201
namespace f4m_142750f50 {
class BSContainer
{
public:
    enum ForEachResult
    {
        ForEachStop = 0,
        ForEachContinue = 1
    };
};

namespace BSScript
{
    class IVMSaveLoadInterface;

    class Object
    {
    public:
        void PreSave(IVMSaveLoadInterface& arSaveLoad) const;
    };

    namespace Internal
    {
        struct AttachedScript
        {
            unsigned __int64 uiPtrAndFlagsStorage;

            const Object* get() const
            {
                return (const Object*)(uiPtrAndFlagsStorage & ~1ULL);
            }

            operator bool() const
            {
                return get() != 0;
            }

            const Object* operator->() const
            {
                return get();
            }
        };

        struct PreSaveFunctor
        {
            IVMSaveLoadInterface& rSaveLoadInterface;
            unsigned char pad8[8];
            unsigned int uiCount;

            BSContainer::ForEachResult operator()(const AttachedScript& arScript)
            {
                ++uiCount;
                if (arScript)
                    arScript->PreSave(rSaveLoadInterface);
                return BSContainer::ForEachContinue;
            }
        };
    }
}

template<class T>
class BSTSmallSharedArray;

template<>
class BSTSmallSharedArray<BSScript::Internal::AttachedScript>
{
public:
    unsigned int uiSize;
    union
    {
        BSScript::Internal::AttachedScript* pExternalStorage;
        unsigned char InternalStorage[8];
    };
};

// src: PC_PDB_2019 0x142750f50
BSContainer::ForEachResult BSTSmallSharedArray_ForEach_5(
    const BSTSmallSharedArray<BSScript::Internal::AttachedScript>* a_this,
    BSScript::Internal::PreSaveFunctor& arFunctor)
{
    unsigned int uiSize = a_this->uiSize;
    const BSScript::Internal::AttachedScript* pData;

    if (uiSize > 1)
        pData = a_this->pExternalStorage;
    else
        pData = (const BSScript::Internal::AttachedScript*)a_this->InternalStorage;

    unsigned int uiIndex = 0;
    if (uiSize != 0)
    {
        do
        {
            if (arFunctor(pData[uiIndex]) == BSContainer::ForEachStop)
                return BSContainer::ForEachStop;
            ++uiIndex;
        } while (uiIndex < a_this->uiSize);
    }

    return BSContainer::ForEachContinue;
}
}   // namespace f4m_142750f50

// @f4 0x142750fc0
// BSTArray<BSTSmartPointer<BSScript::Array,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<BSScript::Internal::`anonymous namespace'::WriteArrayTableFunctor>   bstarray.h:688
namespace f4m_142750fd0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int Internal_WriteArrayTableFunctor_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_12(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = Internal_WriteArrayTableFunctor_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_142750fd0

// @f4 0x142751030
// BSTArray<BSTSmartPointer<BSScript::Array,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<BSScript::Internal::`anonymous namespace'::WriteArraysFunctor>   bstarray.h:688
namespace f4m_142751040 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int Internal_WriteArraysFunctor_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_13(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = Internal_WriteArraysFunctor_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_142751040

// @f4 0x1427510a0
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<BSScript::Internal::`anonymous namespace'::WriteDetachedObjectTableFunctor>   bstarray.h:688
namespace f4m_1427510b0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int Internal_WriteDetachedObjectTableFunctor_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_14(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = Internal_WriteDetachedObjectTableFunctor_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1427510b0

// @f4 0x142751120
// BSTArray<BSScript::Internal::FunctionMessage,BSTArrayHeapAllocator>::ForEach<BSScript::Internal::`anonymous namespace'::WriteFunctionMsgFunctor>   bstarray.h:676
namespace f4m_142751130 {
struct DataRecord;
struct SaveStream;
struct SaveContext;

bool Internal_FunctionMessage_WriteMessage(const DataRecord* record, SaveStream* stream, SaveContext* context);

struct DataRecord
{
    uint8_t type;
    void* key;
    void* value;
};

enum VisitResult
{
    kStop,
    kContinue
};

struct RecordWriter
{
    SaveStream* stream;
    SaveContext* context;
    bool success;

    VisitResult Visit(const DataRecord* record)
    {
        success = success && Internal_FunctionMessage_WriteMessage(record, stream, context);
        return success ? kContinue : kStop;
    }
};

struct RecordArray
{
    DataRecord* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    DataRecord* Begin() const { return count == 0 ? 0 : entries; }
    DataRecord* End() const { return count == 0 ? 0 : entries + count; }

    VisitResult BSTArray_ForEach(RecordWriter& writer) const;
};

VisitResult RecordArray::BSTArray_ForEach(RecordWriter& writer) const
{
    const DataRecord* current = Begin();
    const DataRecord* end = End();
    VisitResult result = kContinue;
    while (current != end)
    {
        const VisitResult step = writer.Visit(current);
        result = step;
        if (step != kContinue)
            break;
        ++current;
    }
    return result;
}
}   // namespace f4m_142751130

// @f4 0x1427511d0
// BSTCommonLLMessageQueue<BSScript::Internal::FunctionMessage>::ForEach<BSScript::Internal::`anonymous namespace'::WriteFunctionMsgFunctor>   bstmessagequeue.h:467
namespace f4m_1427511e0 {
struct VisitContext {
    void* first;
    void* second;
    bool keepGoing;
};

struct ListNode {
    bool Internal_FunctionMessage_WriteMessage(void* first, void* second);
    uint8_t unk00[0x18];
    ListNode* next;
};

struct NodeList {
    void BSTCommonLLMessageQueue_ForEach(VisitContext& context);

    uint64_t unk00;
    volatile long lock;
    uint32_t pad0c;
    uint64_t unk10;
    ListNode* head;
};

// Visits the nodes under the spin lock while the context keeps going.
void NodeList::BSTCommonLLMessageQueue_ForEach(VisitContext& context) {
    bool acquired;
    do {
        acquired = _InterlockedCompareExchange(&lock, 1, 0) == 0;
    } while (!acquired);
    _mm_mfence();
    for (ListNode* node = head; node; node = node->next) {
        context.keepGoing = context.keepGoing && node->Internal_FunctionMessage_WriteMessage(context.first, context.second);
        if (!context.keepGoing) {
            break;
        }
    }
    _mm_mfence();
    _InterlockedCompareExchange(&lock, 0, 1);
}
}   // namespace f4m_1427511e0

// @f4 0x142751280
// BSTSmallSharedArray<BSScript::Internal::AttachedScript>::ForEach<BSScript::Internal::`anonymous namespace'::WriteObjectTableEntryFunctor>   bstsmallsharedarray.h:201
namespace f4m_142751290 {
// BSTSmallSharedArray_ForEach_6: hands each element of a small array to Internal_WriteObjectTableEntryFunctor_op_call with the visitor, in order, while it answers 1
// (go on); returns the last answer (1 for an empty array). The array keeps a single element in place and more on the
// heap. The array, its elements and the visitor are private stand-ins in own words.

struct ArrayElement
{
    uint8_t unknown000[0x8];
};

class ElementVisitor;

uint32_t Internal_WriteObjectTableEntryFunctor_op_call(ElementVisitor& visitor, ArrayElement* element);

struct SmallArray
{
    uint32_t BSTSmallSharedArray_ForEach_6(ElementVisitor& visitor);

    ArrayElement* data() { return count > 1 ? heapElements : &localElement; }

    uint32_t count;
    union
    {
        ArrayElement* heapElements;
        ArrayElement localElement;
    };
};

uint32_t SmallArray::BSTSmallSharedArray_ForEach_6(ElementVisitor& visitor)
{
    ArrayElement* elements = data();
    uint32_t result = 1;
    for (uint32_t i = 0; i < count && result == 1; ++i)
        result = Internal_WriteObjectTableEntryFunctor_op_call(visitor, &elements[i]);
    return result;
}
}   // namespace f4m_142751290

// @f4 0x142751310
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<BSScript::Internal::`anonymous namespace'::WriteSingleObjectFunctor>   bstarray.h:688
namespace f4m_142751320 {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

namespace BSScript {
class Object;
namespace Internal {
namespace {

class WriteSingleObjectFunctor
{
public:
    BSContainer::ForEachResult operator()(Object* apObject)
    {
        Internal_WriteSingleObjectFunctor_WriteObjectToDisk(apObject);
        return bOK ? BSContainer::kContinue : BSContainer::kStop;
    }

    void Internal_WriteSingleObjectFunctor_WriteObjectToDisk(Object* apObject);

    char pad00[0x28];
    bool bOK;               // 0x28
};

}
}
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const { return size == 0 ? 0 : (T*)data; }
    T* end() const { return size == 0 ? 0 : (T*)data + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

template <class T>
class BSTSmartPointer
{
public:
    T* ptr;
};

// src: PC_PDB_2019 0x142751320
template <>
template <>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<BSScript::Object>, BSTArrayHeapAllocator>::ForEach<BSScript::Internal::WriteSingleObjectFunctor>(BSScript::Internal::WriteSingleObjectFunctor& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    BSTSmartPointer<BSScript::Object>* it = begin();
    BSTSmartPointer<BSScript::Object>* last = end();
    for (; it != last; ++it)
    {
        result = functor(it->ptr);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_142751320

// @f4 0x1427513a0
// BSTSmallSharedArray<BSScript::Internal::AttachedScript>::ForEach<BSScript::Internal::`anonymous namespace'::WriteSingleObjectFunctor>   bstsmallsharedarray.h:201
namespace f4m_1427513b0 {
extern "C" void Internal_WriteSingleObjectFunctor_WriteObjectToDisk(void* self, void* item);

struct Cls_1427513b0 {
    uint32_t count;
    uint32_t pad04;
    void* data;
};

extern "C" void BSTSmallSharedArray_ForEach_7(Cls_1427513b0* self, void* arg)
{
    void** r14;
    uint32_t ecx = self->count;
    if (ecx > 1) {
        r14 = static_cast<void**>(self->data);
    } else {
        r14 = &self->data;
    }
    uint32_t eax = 1;
    uint32_t ebx = 0;
    if (ecx != 0) {
        do {
            if (eax != 1) {
                break;
            }
            void* rdx = r14[ebx];
            rdx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(rdx) & 0xFFFFFFFFFFFFFFFEULL);
            Internal_WriteSingleObjectFunctor_WriteObjectToDisk(arg, rdx);
            eax = (static_cast<uint8_t*>(arg)[0x28] != 0) ? 1U : 0U;
            ++ebx;
        } while (ebx < self->count);
    }
}
}   // namespace f4m_1427513b0

// @f4 0x142751430
// BSTArray<BSScript::Internal::SuspendedStack,BSTArrayHeapAllocator>::ForEach<BSScript::Internal::`anonymous namespace'::WriteSuspendedStackFunctor>   bstarray.h:676
namespace f4m_142751440 {
// src: PC_PDB_2019 BSContainer
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: RTTI
class BSStorage;

namespace BSScript
{
    // src: RTTI
    class IVMSaveLoadInterface;

    namespace Internal
    {
        // src: PC_PDB_2019 0x142730940
        class SuspendedStack
        {
        public:
            bool WriteStack(BSStorage& arStorage, const IVMSaveLoadInterface& arInterface) const;
            uint64_t unk00;
            uint64_t unk08;
        };

        namespace
        {
            // src: PC_PDB_2019 0x142751440
            class WriteSuspendedStackFunctor
            {
            public:
                BSContainer::ForEachResult operator()(const SuspendedStack& arStack)
                {
                    bSuccess = bSuccess && arStack.WriteStack(*pStorage, *pInterface);
                    return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
                }

                BSStorage* pStorage;
                const IVMSaveLoadInterface* pInterface;
                bool bSuccess;
            };
        }
    }
}

// src: PC_PDB_2019 BSTArray
template <class T, class TAllocator = BSTArrayHeapAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apPtr) : pPtr(apPtr) {}
        T& operator*() const { return *pPtr; }
        iterator& operator++() { ++pPtr; return *this; }
        bool operator!=(const iterator& arOther) const { return pPtr != arOther.pPtr; }
    private:
        T* pPtr;
    };

    iterator begin()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(data));
    }

    iterator end()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(data) + size);
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(TFunctor& functor);
};

// src: PC_PDB_2019 0x142751440
template <>
template <>
BSContainer::ForEachResult
BSTArray<BSScript::Internal::SuspendedStack, BSTArrayHeapAllocator>::ForEach<BSScript::Internal::WriteSuspendedStackFunctor>(
    BSScript::Internal::WriteSuspendedStackFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_142751440

// @f4 0x1427514d0
// BSTCommonStaticMessageQueue<BSScript::Internal::SuspendedStack,128>::ForEach<BSScript::Internal::`anonymous namespace'::WriteSuspendedStackFunctor>   bstmessagequeue.h:311
namespace f4m_1427514e0 {
class BSStorage;

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace BSScript
{
    class IVMSaveLoadInterface;

    namespace Internal
    {
        struct SuspendedStack
        {
            bool WriteStack(BSStorage& arStorage, const IVMSaveLoadInterface& arInterface) const;

            uint64_t uiUnknown00;   // meaning unknown
            uint64_t uiUnknown08;   // meaning unknown
        };
    }
}

namespace BSTLocklessQueue
{
    template <class T, unsigned int N, unsigned int M>
    class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T* apItem);

        T* apItems[N];
        __declspec(align(128)) volatile unsigned int uiReadIndex;      // guess: advanced by Next
        __declspec(align(128)) volatile unsigned int uiUnknown880;     // meaning unknown
        __declspec(align(128)) volatile unsigned int uiWriteIndex;     // guess: advanced by Add once a slot is filled
        __declspec(align(128)) volatile unsigned int uiUnknown980;     // meaning unknown
    };

    template <class Ptr, class T, unsigned int N, unsigned int M>
    class ObjQueueBase
    {
    public:
        T aEntries[N];
        Ptr kUsed;   // guess: filled by Produce
        Ptr kFree;   // guess: the unused entries
    };

    template <class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M>
    {
    };
}

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
};

template <class T, unsigned int N>
class BSTCommonStaticMessageQueue : public BSTMessageQueue<T>
{
public:
    template <class F>
    void ForEach(F& akFunctor) const;

    // Storage the lockless queue object is constructed into (real pdb field, a raw buffer in the source).
    __declspec(align(128)) char QueueBuffer[7168];
    BSTLocklessQueue::ObjMultiProdCons<T, N, 0>* pLLQueue;
};

template <class T, unsigned int N>
template <class F>
void BSTCommonStaticMessageQueue<T, N>::ForEach(F& akFunctor) const
{
    BSTLocklessQueue::ObjMultiProdCons<T, N, 0>* pQueue = pLLQueue;
    unsigned int uiWrite = pQueue->kUsed.uiWriteIndex;
    unsigned int uiRead = pQueue->kUsed.uiReadIndex;
    int iRead = (unsigned char)uiRead;
    int iWrite = (unsigned char)uiWrite;
    unsigned int uiCount;
    if (iWrite >= iRead)
        uiCount = iWrite - iRead;
    else
        uiCount = iWrite - iRead + 2 * N;

    if (uiCount == 0)
        return;

    // Hand each item to the functor and put it back, until the functor stops.
    bool bContinue = true;

    do
    {
        T* pItem = pLLQueue->kUsed.Next();
        if (pItem)
        {
            bContinue = akFunctor(*pItem) == BSContainer::kContinue;
            pLLQueue->kUsed.Add(pItem);
        }
        else
        {
            bContinue = false;
        }
        --uiCount;
    } while (uiCount && bContinue);

    // Cycle the rest through so the queue keeps its order.
    bContinue = true;
    while (uiCount-- && bContinue)
    {
        T* pItem = pLLQueue->kUsed.Next();
        if (pItem)
            pLLQueue->kUsed.Add(pItem);
        else
            bContinue = false;
    }
}

namespace BSScript
{
    namespace Internal
    {
        namespace
        {
            struct WriteSuspendedStackFunctor
            {
                BSContainer::ForEachResult operator()(const SuspendedStack& arStack)
                {
                    bSuccess = bSuccess && arStack.WriteStack(rStorage, rInterface);
                    return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
                }

                BSStorage& rStorage;
                const IVMSaveLoadInterface& rInterface;
                bool bSuccess;
            };
        }
    }
}

// src: PC_PDB_2019 0x1427514e0
template void BSTCommonStaticMessageQueue<BSScript::Internal::SuspendedStack, 128>::ForEach<BSScript::Internal::WriteSuspendedStackFunctor>(BSScript::Internal::WriteSuspendedStackFunctor& akFunctor) const;
}   // namespace f4m_1427514e0

// @f4 0x142751720
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,   bstscattertable.h:1505
namespace f4m_142751730 {
namespace BSScript
{
    class ErrorLogger;

    // src: PC_PDB_2019 0x142705860
    class Stack
    {
    public:
        void DumpVarsPointingAtObjToLog(const char* typeName, unsigned __int64 handle, ErrorLogger& log) const;
    };
}

extern const char DAT_142c4bb83[];

struct BSFixedString
{
    const char* data;

    const char* c_str() const { return data ? data : ""; }
};

struct ObjectTypeInfo
{
    uint8_t unk00[0x40];
    BSFixedString name;     // 40
};

struct VirtualMachine
{
    uint8_t unk00[0x80];
    BSScript::ErrorLogger* errorLogger;    // 80
};

struct StackEntry
{
    uint32_t key;               // 00
    BSScript::Stack* value;     // 08
    StackEntry* next;           // 10
};

// The lambda: logs every stack that refers to the object.
struct DumpStacksFunctor
{
    unsigned __int64 handle;
    VirtualMachine* vm;
    ObjectTypeInfo& type;

    void operator()(const StackEntry& entry) const
    {
        if (entry.value)
            entry.value->DumpVarsPointingAtObjToLog(type.name.c_str(), handle, *vm->errorLogger);
    }
};

struct StackTable
{
    uint32_t unk00;             // 00
    uint32_t uiSize;            // 04
    uint32_t uiFree;            // 08
    uint32_t uiLastFree;        // 0C
    StackEntry* pSentinel;      // 10
    uint64_t unk18;             // 18
    StackEntry* pTable;         // 20

    struct const_iterator
    {
        const_iterator(StackEntry* entry, StackEntry* last) : current(entry), end(last) {}

        const StackEntry& operator*() const { return *current; }

        const_iterator& operator++()
        {
            do
            {
                ++current;
            } while (current < end && !current->next);
            return *this;
        }

        bool operator!=(const const_iterator& other) const { return current != other.current; }

        StackEntry* current;
        StackEntry* end;
    };

    const_iterator begin() const
    {
        StackEntry* first = 0;
        StackEntry* last = 0;
        if (pTable)
        {
            first = pTable;
            last = pTable + uiSize;
            bool found = false;
            while (!found && first < last)
            {
                if (first->next)
                    found = true;
                else
                    ++first;
            }
        }
        return const_iterator(first, last);
    }

    const_iterator end() const
    {
        StackEntry* last = 0;
        if (pTable)
            last = pTable + uiSize;
        return const_iterator(last, last);
    }

    void BSTScatterTableBase_ForEachImpl_3(const DumpStacksFunctor& aFunctor) const;
};

void StackTable::BSTScatterTableBase_ForEachImpl_3(const DumpStacksFunctor& aFunctor) const
{
    for (const StackEntry& entry : *this)
        aFunctor(entry);
}
}   // namespace f4m_142751730

// @f4 0x1427519e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:1505
namespace f4m_1427519f0 {
// src: PC_PDB_2019 0x1427519f0

struct Entry_1427519f0 {
    uint64_t key;
    void* val;
    Entry_1427519f0* next;
};

struct Iter_1427519f0 {
    Entry_1427519f0* cur;
    Entry_1427519f0* end;

    Iter_1427519f0(Entry_1427519f0* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table_1427519f0 {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry_1427519f0* entries;

    Iter_1427519f0 Begin() const {
        return Iter_1427519f0(entries, cap);
    }

    Entry_1427519f0* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Holder_1427519f0 {
    uint8_t pad00[0x40];
    const char* name;
};

struct Visitor_1427519f0 {
    uint64_t f00;
    void* f08;
    void* f10;
    Holder_1427519f0* f18;
};

extern "C" void __fastcall Internal_EventRelay_DumpEventsSentToObj(void* obj, const char* name, uint64_t key, uint64_t f00, void* f08, void* f10);

void BSTScatterTableBase_ForEachImpl_4(Table_1427519f0* table, Visitor_1427519f0* vis) {
    Iter_1427519f0 it = table->Begin();
    Entry_1427519f0* end = table->End();
    while (it.cur != end) {
        void* v = it.cur->val;
        if (v) {
            uint64_t k = it.cur->key;
            const char* name = vis->f18->name ? vis->f18->name : "";
            Internal_EventRelay_DumpEventsSentToObj(v, name, k, vis->f00, vis->f08, vis->f10);
        }
        it.Advance();
    }
}
}   // namespace f4m_1427519f0

// @f4 0x142751ac0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStri   bstscattertable.h:1520
namespace f4m_142751ad0 {
extern "C" void Internal_BuildReloadListFunctor_ProcessType(void* ctx, const uint64_t* key);
struct _142751ad0_Entry {
    uint64_t key;
    _142751ad0_Entry* next;
};

struct _142751ad0_Iter {
    _142751ad0_Entry* cur;
    _142751ad0_Entry* end;

    _142751ad0_Iter(_142751ad0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _142751ad0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _142751ad0_Entry* entries;

    _142751ad0_Iter Begin() const {
        return _142751ad0_Iter(entries, cap);
    }

    _142751ad0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x142751ad0
void _142751ad0_TraverseEntries(_142751ad0_Table* table, void** ctx) {
    _142751ad0_Iter it = table->Begin();
    _142751ad0_Entry* end = table->End();
    while (it.cur != end) {
        Internal_BuildReloadListFunctor_ProcessType(*ctx, &it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_142751ad0

// @f4 0x142751b60
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:1520
namespace f4m_142751b70 {
int Internal_BuildChildReferenceFunctor_op_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_6(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = Internal_BuildChildReferenceFunctor_op_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_142751b70

// @f4 0x142751c00
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1520
namespace f4m_142751c10 {
// src: PC_PDB_2019 0x142751c10
// BSTScatterTableBase<...>::ForEachImpl<BSScript::Internal::CollectObjectTypesFunctor>

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString&);

    const char* data;
};

struct BSFixedStringArray
{
    uint32_t size;          // 0x00
    uint32_t capacity;      // 0x04
    BSFixedString* data;    // 0x08
};

struct CollectObjectTypesFunctor
{
    BSFixedStringArray* array;  // 0x00
    uint32_t count;             // 0x08

    void operator()(const BSFixedString& key)
    {
        array->data[count] = key;
        ++count;
    }
};

class BSTScatterTableBase
{
public:
    struct Entry
    {
        BSFixedString key;  // 0x00
        uint32_t value;     // 0x08
        Entry* next;        // 0x10
    };

    static bool IsEmpty(const Entry* cur, const Entry* end)
    {
        return cur < end && cur->next == 0;
    }

    uint32_t pad00;       // 0x00
    uint32_t size;        // 0x04
    uint8_t pad08[0x18];  // 0x08
    Entry* entries;       // 0x20
};

void BSTScatterTableBase_ForEachImpl_7(const BSTScatterTableBase& table, CollectObjectTypesFunctor& aFunctor)
{
    BSTScatterTableBase::Entry* it = 0;
    BSTScatterTableBase::Entry* skipEnd = 0;
    if (table.entries)
    {
        it = table.entries;
        skipEnd = it + table.size;
        while (BSTScatterTableBase::IsEmpty(it, skipEnd))
            ++it;
    }

    BSTScatterTableBase::Entry* end = table.entries ? table.entries + table.size : 0;
    while (it != end)
    {
        aFunctor(it->key);
        do
        {
            ++it;
        } while (BSTScatterTableBase::IsEmpty(it, skipEnd));
    }
}
}   // namespace f4m_142751c10

// @f4 0x142751cb0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,   bstscattertable.h:1520
namespace f4m_142751cc0 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSScript
{
    class ErrorLogger;

    class Stack
    {
    public:
        void DumpDebugInfo(ErrorLogger& arLogger) const;
    };

    namespace Internal
    {
        struct StackIDSetNode
        {
            unsigned int Entries[8];        // +0x00
            StackIDSetNode* pNodes[9];      // +0x20
            unsigned int uiUsedEntries;     // +0x68
        };

        // BSTScrapSet<unsigned int>
        struct StackIDSet
        {
            // src: PC_PDB_2019 (BSTBTreePolicy::NoOpFunctor)
            struct NoOpFunctor
            {
                void operator()(const unsigned int&) const {}
            };

            // Walks down from apNode: a binary search for the first entry that is not below arKey, then either a
            // hit (the functor gets the stored entry) or the child at that position.
            // src: PC_PDB_2019 (BSTBTreePolicy::Search<NoOpFunctor>; its kept copy for unsigned int keys is 0x14022a780)
            template <class Functor>
            static bool Search(const StackIDSetNode* apNode, const unsigned int& arKey, Functor& arFunctor)
            {
                do
                {
                    const unsigned int uiCount = apNode->uiUsedEntries;
                    unsigned int uiLow = 0;
                    unsigned int uiHigh = uiCount;
                    while (uiLow < uiHigh)
                    {
                        const unsigned int uiMid = (uiLow + uiHigh) >> 1;
                        if (arKey <= apNode->Entries[uiMid])
                            uiHigh = uiMid;
                        else
                            uiLow = uiMid + 1;
                    }
                    if (uiHigh < uiCount && apNode->Entries[uiHigh] == arKey)
                    {
                        arFunctor(apNode->Entries[uiHigh]);
                        return true;
                    }
                    apNode = apNode->pNodes[uiHigh];
                } while (apNode);
                return false;
            }

            // src: reasoned
            bool Find(const unsigned int& arKey) const
            {
                NoOpFunctor kFunctor;
                if (!pRoot)
                    return false;
                return Search(pRoot, arKey, kFunctor);
            }

            void* pScrapHeap;               // +0x00
            unsigned int uiActiveEntry;     // +0x08
            unsigned int uiAllocatedSize;   // +0x0C
            StackIDSetNode* pRoot;          // +0x10
            StackIDSetNode* pAvailNodes;    // +0x18
        };
    }
}

// BSTScatterTableEntry<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,...>
struct StackTableEntry
{
    unsigned int uiStackID;         // +0x00
    BSScript::Stack* spStack;       // +0x08
    StackTableEntry* pNext;         // +0x10
};

struct StackTableIterator
{
    StackTableIterator(StackTableEntry* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
    {
        if (apData)
        {
            pEntry = apData;
            pEnd = apData + auiCapacity;
            while (!Done())
                ++pEntry;
        }
    }
    StackTableIterator(StackTableEntry* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
    bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
    StackTableIterator& operator++()
    {
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
        return *this;
    }
    bool operator!=(const StackTableIterator& aRhs) const { return pEntry != aRhs.pEntry; }

    StackTableEntry* pEntry;
    StackTableEntry* pEnd;
};

// BSScript::Internal::`anonymous namespace'::DumpRunningStacksFunctor
struct DumpRunningStacksFunctor
{
    // src: PC_PDB_2019 (its kept copy is 0x14275e390)
    BSContainer::ForEachResult operator()(unsigned int auiStackID, BSScript::Stack* const& akStack)
    {
        if (!kSuspendedStacks.Find(auiStackID))
            akStack->DumpDebugInfo(kLogger);
        return BSContainer::kContinue;
    }
    const BSScript::Internal::StackIDSet& kSuspendedStacks;
    BSScript::ErrorLogger& kLogger;
};

// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::Stack,...>,...,8> >
class StackTable
{
public:
    void BSTScatterTableBase_ForEachImpl(DumpRunningStacksFunctor& aFunctor) const;

    unsigned int uiUnknown00;       // meaning unknown
    unsigned int uiCapacity;        // +0x04
    unsigned int uiFree;            // +0x08
    unsigned int uiLastFree;        // +0x0C
    StackTableEntry* pSentinel;     // +0x10
    char cAllocator;                // +0x18
    StackTableEntry* pTable;        // +0x20
};

// BSTScatterTableBase<...>::ForEachImpl<BSScript::Internal::`anonymous namespace'::DumpRunningStacksFunctor>
void StackTable::BSTScatterTableBase_ForEachImpl(DumpRunningStacksFunctor& aFunctor) const
{
    StackTableIterator it(pTable, uiCapacity);
    StackTableIterator itEnd(pTable ? pTable + uiCapacity : 0);
    for (; it != itEnd; ++it)
        aFunctor(it.pEntry->uiStackID, it.pEntry->spStack);
}
}   // namespace f4m_142751cc0

// @f4 0x142751da0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,   bstscattertable.h:1520
namespace f4m_142751db0 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


struct BSTSmartPointerIntrusiveRefCount
{
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

namespace BSScript
{
    class Stack
    {
    public:
        // src: reasoned names (the run state and the freeze state)
        enum State
        {
            kRunning = 0
        };
        enum FreezeState
        {
            kUnfrozen = 0,
            kFreezing = 1
        };
        char cStackData[0x68];
        State eState;
        FreezeState eFreezeState;
    };

    namespace Internal
    {
        namespace
        {
            class FreezeStacksFunctor
            {
            public:
                BSContainer::ForEachResult operator()(const unsigned int&, const BSTSmartPointer<Stack>& arspStack)
                {
                    arspStack->eFreezeState = Stack::kFreezing;
                    return BSContainer::kContinue;
                }
            };
        }
    }
}

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSScript::Stack>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSScript::Stack>, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// BSTScatterTableBase<...>::ForEachImpl<BSScript::Internal::FreezeStacksFunctor>; the functor type cannot be named in a matching symbol
// (lambda or anonymous namespace), so the instantiation is written out here.
// src: PC_PDB_2019 0x142751db0
void BSTScatterTableBase_ForEachImpl_8(const TargetTable* apTable, BSScript::Internal::FreezeStacksFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace f4m_142751db0

// @f4 0x142751e20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,   bstscattertable.h:1520
namespace f4m_142751e30 {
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
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// A counted reference.  src: modding community (Buffout 4 PDB, name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return object; }
    operator T*() const { return object; }

    T* object;
};

namespace BSScript {
// The save and load interface of the script machine.  src: RTTI
class IVMSaveLoadInterface;
// The script machine.  src: RTTI
class IVirtualMachine;

// A script call stack.  src: modding community (Buffout 4 PDB, name)
class Stack {
public:
    // BSScript::Stack::PreSave  // src: modding community (Buffout 4 PDB)
    void BSScript_Stack_PreSave(IVMSaveLoadInterface& saveLoad, IVirtualMachine& vm);
};
}

// A hash table: stack ids to stacks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class StackTable {
public:
    struct Entry {
        uint32_t key;
        BSTSmartPointer<BSScript::Stack> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSScript::Internal::`anonymous_namespace'::PreSaveFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_9(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace BSScript {
namespace Internal {
namespace {
// Gets each stack ready to be saved.  src: modding community (Buffout 4 PDB, name)
struct PreSaveFunctor {
    BSContainer::ForEachResult operator()(uint32_t& id, BSTSmartPointer<Stack>& stack)
    {
        if (stack) {
            stack->BSScript_Stack_PreSave(saveLoad, vm);
        }
        return BSContainer::kContinue;
    }

    IVMSaveLoadInterface& saveLoad;
    IVirtualMachine& vm;
};
}
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void StackTable::BSTScatterTableBase_ForEachImpl_9<BSScript::Internal::PreSaveFunctor>(BSScript::Internal::PreSaveFunctor& functor)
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
}   // namespace f4m_142751e30

// @f4 0x142751ec0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSScript::Internal::AttachedScript>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BS   bstscattertable.h:1520
namespace f4m_142751ed0 {
// src: reasoned - visits every tagged entry of a bucket table.

struct Bucket
{
    char m_pad0[8];
    unsigned int m_count;
    unsigned int m_capacity;
    union
    {
        void** m_pItems;
        unsigned long long m_inline;
    };
    void* m_pOccupied;
};

struct Container
{
    unsigned int m_unknown0;
    unsigned int m_count;
    char m_pad[0x20 - 8];
    Bucket* m_pData;
};

struct Ctx
{
    void* m_p0;
    char m_pad[8];
    unsigned int m_counter;
};

void BSScript_Object_PreSave(void* item, void* ctx);

void BSTScatterTableBase_ForEachImpl_10(Container* self, Ctx* ctx)
{
    Bucket* data = self->m_pData;
    Bucket* p = 0;
    Bucket* end = 0;

    if (data)
    {
        p = data;
        end = p + self->m_count;

        for (;;)
        {
            bool stop = p >= end || p->m_pOccupied != 0;
            if (stop)
                break;
            ++p;
        }
    }

    Bucket* limit = self->m_pData ? self->m_pData + self->m_count : 0;

    while (p != limit)
    {
        unsigned int count = p->m_count;
        void** items = count > 1 ? (void**)p->m_pItems : (void**)&p->m_pItems;
        unsigned int i = 0;

        if (count != 0)
        {
            do
            {
                ++ctx->m_counter;
                void* value = items[i];
                value = (void*)((unsigned long long)value & ~1ULL);
                if (value)
                    BSScript_Object_PreSave(value, ctx->m_p0);
                ++i;
            } while (i < p->m_count);
        }

        do
        {
            ++p;
        } while (p < end && p->m_pOccupied == 0);
    }
}
}   // namespace f4m_142751ed0

// @f4 0x142751f90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:1520
namespace f4m_142751fa0 {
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
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
struct BSTSmartPointerIntrusiveRefCount;

// A pointer that holds a reference on its object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

namespace BSScript {
// The save and load interface of the script machine.  src: RTTI
class IVMSaveLoadInterface;

namespace Internal {
// The relay of a script event.  src: RTTI
class EventRelay {
public:
    // BSScript::Internal::EventRelay::PreSave  // src: modding community (Buffout 4 PDB)
    void Internal_EventRelay_PreSave(IVMSaveLoadInterface& saveLoad);
};
}
}

// A hash table: event ids to event relays.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class EventRelayTable {
public:
    struct Entry {
        uint64_t key;
        BSTSmartPointer<BSScript::Internal::EventRelay> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSScript::Internal::`anonymous_namespace'::PreSaveFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_11(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace BSScript {
namespace Internal {
namespace {
// Gets each event relay ready to save.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct PreSaveFunctor {
    BSContainer::ForEachResult operator()(uint64_t& id, BSTSmartPointer<EventRelay>& relay)
    {
        if (relay.get()) {
            relay->Internal_EventRelay_PreSave(saveLoad);
        }
        return BSContainer::kContinue;
    }

    IVMSaveLoadInterface& saveLoad;
};
}
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void EventRelayTable::BSTScatterTableBase_ForEachImpl_11<BSScript::Internal::PreSaveFunctor>(BSScript::Internal::PreSaveFunctor& functor)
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
}   // namespace f4m_142751fa0

// @f4 0x142752030
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,   bstscattertable.h:1520
namespace f4m_142752040 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

namespace BSScript
{
    class Stack
    {
    public:
        // src: reasoned names (the run state and the freeze state, both 0 when running/thawed)
        enum State
        {
            kRunning = 0
        };
        enum FreezeState
        {
            kUnfrozen = 0
        };
        char cStackData[0x68];
        State eState;
        FreezeState eFreezeState;
    };

    namespace Internal
    {
        namespace
        {
            class ThawStacksFunctor
            {
            public:
                BSContainer::ForEachResult operator()(const unsigned int&, const BSTSmartPointer<Stack>& arspStack)
                {
                    if (arspStack->eState != Stack::kRunning)
                        arspStack->eFreezeState = Stack::kUnfrozen;
                    return BSContainer::kContinue;
                }
            };
        }
    }
}

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSScript::Stack>, BSTScatterTableDefaultKVStorage,
                                                  BSTScatterTableDefaultHashPolicy<unsigned int>,
                                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSScript::Stack>, BSTScatterTableDefaultKVStorage> >,
                                                  8> >
    StackTable;

// BSTScatterTableBase<...>::ForEachImpl<BSScript::Internal::`anonymous namespace'::ThawStacksFunctor>; the
// anonymous-namespace functor cannot be named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x142752040
void BSTScatterTableBase_ForEachImpl_12(const StackTable* apTable, BSScript::Internal::ThawStacksFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace f4m_142752040

// @f4 0x1427520b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:1520
namespace f4m_1427520c0 {
extern "C" {
    bool __fastcall Internal_EventRelay_Save(uint64_t val, void* stream, void* ctx);
}

struct KeyWriter_1427520c0 {
    virtual void pad0();
    virtual void pad1();
    virtual bool WriteKey(void* stream, uint64_t key);
};

struct Visitor_1427520c0 {
    void* f00;
    KeyWriter_1427520c0* f08;
    void* f10;
    bool ok;
};

struct IterEntry_1427520c0 {
    uint64_t key;
    uint64_t val;
    IterEntry_1427520c0* next;
};

struct Iter_1427520c0 {
    IterEntry_1427520c0* cur;
    IterEntry_1427520c0* end;

    __forceinline Iter_1427520c0(IterEntry_1427520c0* e, uint32_t cap) : cur(0), end(0) {
        if (e) {
            cur = e;
            end = e + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    __forceinline void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct IterTable_1427520c0 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    IterEntry_1427520c0* entries;

    // Iterates all occupied scatter table entries and serializes each key-value pair through the visitor.
    // src: PC_PDB_2019 0x1427520c0
    void ForEach(Visitor_1427520c0* vis);
};

void IterTable_1427520c0::ForEach(Visitor_1427520c0* vis) {
    Iter_1427520c0 it(entries, capacity);
    IterEntry_1427520c0* endPtr = entries ? entries + capacity : 0;
    int32_t cont = 1;
    while (it.cur != endPtr && cont == 1) {
        vis->ok = vis->ok && vis->f08->WriteKey(vis->f00, it.cur->key);
        vis->ok = vis->ok && Internal_EventRelay_Save(it.cur->val, vis->f00, vis->f10);
        cont = vis->ok ? 1 : 0;
        it.Advance();
    }
}
}   // namespace f4m_1427520c0

// @f4 0x1427521a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSScript::Internal::AttachedScript>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BS   bstscattertable.h:1520
namespace f4m_1427521b0 {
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
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace BSScript {
namespace Internal {
// A script attached to an object.  src: modding community (Buffout 4 PDB, name)
struct AttachedScript;
}
}

// A small array that can share its storage.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16
// bytes)
template <class T>
struct BSTSmallSharedArray {
    uint64_t data[2];
};

// A hash table: object handles to attached scripts.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ObjectTable {
public:
    struct Entry {
        uint64_t key;
        BSTSmallSharedArray<BSScript::Internal::AttachedScript> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSScript::Internal::`anonymous_namespace'::WriteObjectTableFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_13(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace BSScript {
namespace Internal {
namespace {
// Writes each object to the save.  src: modding community (Buffout 4 PDB, name)
struct WriteObjectTableFunctor {
    // WriteObjectTableFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult Internal_WriteObjectTableFunctor_op_call(uint64_t key, BSTSmallSharedArray<AttachedScript>& value);

    BSContainer::ForEachResult operator()(uint64_t& key, BSTSmallSharedArray<AttachedScript>& value) { return Internal_WriteObjectTableFunctor_op_call(key, value); }
};
}
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void ObjectTable::BSTScatterTableBase_ForEachImpl_13<BSScript::Internal::WriteObjectTableFunctor>(BSScript::Internal::WriteObjectTableFunctor& functor)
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
}   // namespace f4m_1427521b0

// @f4 0x142752240
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSScript::Internal::AttachedScript>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BS   bstscattertable.h:1520
namespace f4m_142752250 {
extern "C" uint32_t Internal_WriteObjectsFunctor_op_call(void* visitor, uint64_t key, void* val);
struct _142752250_Entry {
    uint64_t key;
    uint64_t val[2];
    _142752250_Entry* next;
};

struct _142752250_Iter {
    _142752250_Entry* cur;
    _142752250_Entry* end;

    _142752250_Iter(_142752250_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _142752250_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _142752250_Entry* entries;

    _142752250_Iter Begin() const {
        return _142752250_Iter(entries, cap);
    }

    _142752250_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x142752250
void _142752250_TraverseEntries(_142752250_Table* table, void* visitor) {
    _142752250_Iter it = table->Begin();
    _142752250_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = Internal_WriteObjectsFunctor_op_call(visitor, it.cur->key, &it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_142752250

// @f4 0x1427522e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,   bstscattertable.h:1520
namespace f4m_1427522f0 {
int Internal_WriteStackTableFunctor_op_call(void* context, uint32_t id, void* value);
struct ListEntry { uint32_t id; uint32_t hint; void* value; void* owner; };
class EntryTable { public:
    uint32_t flag; uint32_t count; uint64_t reserved08; uint64_t reserved10; uint64_t reserved18; ListEntry* entries; };
struct Iter { ListEntry* cur; ListEntry* end;
  bool atEmpty() const { return cur < end && cur->owner == 0; } };
int BSTScatterTableBase_ForEachImpl_14(EntryTable* table, void* context)
{
    ListEntry* it = 0; ListEntry* end = 0;
    if (table->entries) {
        Iter i; i.cur = table->entries; i.end = i.cur + table->count;
        while (i.atEmpty()) ++i.cur;
        it = i.cur; end = i.end;
    }

    ListEntry* stop = 0;
    if (table->entries)
        stop = table->entries + table->count;
    int result = 1;
    while (it != stop) {
        if (result != 1)
            break;
        result = Internal_WriteStackTableFunctor_op_call(context, it->id, &it->value);
        do {
            ++it;
        } while (it < end && it->owner == 0);
    }
    return result;
}
}   // namespace f4m_1427522f0

// @f4 0x142752380
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,   bstscattertable.h:1520
namespace f4m_142752390 {
int Internal_WriteStacksFunctor_op_call(void* context, uint32_t id, void* value);
struct ListEntry { uint32_t id; uint32_t hint; void* value; void* owner; };
class EntryTable { public:
    uint32_t flag; uint32_t count; uint64_t reserved08; uint64_t reserved10; uint64_t reserved18; ListEntry* entries; };
struct Iter { ListEntry* cur; ListEntry* end;
  bool atEmpty() const { return cur < end && cur->owner == 0; } };
int BSTScatterTableBase_ForEachImpl_15(EntryTable* table, void* context)
{
    ListEntry* it = 0; ListEntry* end = 0;
    if (table->entries) {
        Iter i; i.cur = table->entries; i.end = i.cur + table->count;
        while (i.atEmpty()) ++i.cur;
        it = i.cur; end = i.end;
    }

    ListEntry* stop = 0;
    if (table->entries)
        stop = table->entries + table->count;
    int result = 1;
    while (it != stop) {
        if (result != 1)
            break;
        result = Internal_WriteStacksFunctor_op_call(context, it->id, &it->value);
        do {
            ++it;
        } while (it < end && it->owner == 0);
    }
    return result;
}
}   // namespace f4m_142752390

// @f4 0x142752420
// BSScript::Internal::VirtualMachine::ForEachLoadedType<BSScript::Internal::`anonymous namespace'::BuildChildReferenceFunctor>   bsscriptinternalvirtualmachine.h:586
namespace f4m_142752430 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
void BSTScatterTableBase_ForEachImpl_6(void* sub, void* arg);
}

struct _142752430_AutoLock {
    BSSpinLock* lock;
    _142752430_AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(l, 0); }
    ~_142752430_AutoLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct _LockedUpdater_142752430 {
    uint8_t pad00[0xc0];
    BSSpinLock lock;
    uint8_t pad_mid[0xa8];
    uint8_t sub[8];

    void UpdateMember_142752430(void* arg);
};

// Acquires member spin-lock and updates subobject via BSTScatterTableBase_ForEachImpl_6.
// src: reasoned name
void _LockedUpdater_142752430::UpdateMember_142752430(void* arg) {
    _142752430_AutoLock guard(&lock);
    BSTScatterTableBase_ForEachImpl_6(sub, arg);
}
}   // namespace f4m_142752430

// @f4 0x1427525a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHash   bstscattertable.h:342
namespace f4m_1427525b0 {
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

void BSTSmartPointer_op_assign_4(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_3(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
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
        BSTSmartPointer_op_assign_4(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_1427525b0

// @f4 0x142752720
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:342
namespace f4m_142752730 {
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

void BSTSmartPointer_op_assign_6(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_5(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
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
        BSTSmartPointer_op_assign_6(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_142752730

// @f4 0x142752fa0
// BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::IterateNode<BSTScrapSet<unsigned __int64>::SetForEachConstShimFunctor<<lambda_513   bstbtree.h:1018
namespace f4m_142752fb0 {
struct Node;
struct NodeCallback
{
    virtual void Reset();
    virtual void Visit(Node* node);
};

struct VisitBindings
{
    NodeCallback* callbacks[20];
};

struct VisitContext
{
    VisitBindings** bindings;
};

struct Node
{
    Node* values[6];
    Node* children[7];
    uint32_t count;

    int BSTBTreePolicy_IterateNode(VisitContext* context);
};

int Node::BSTBTreePolicy_IterateNode(VisitContext* context)
{
    uint32_t remaining = count;
    if (remaining)
    {
        Node** child = children;
        Node** value = values;
        do
        {
            if (*child)
            {
                int result = (*child)->BSTBTreePolicy_IterateNode(context);
                if (result != 1)
                    return result;
            }
            (*context->bindings)->callbacks[19]->Visit(*value);
            ++child;
            ++value;
        } while (--remaining);
        int result = *child ? (*child)->BSTBTreePolicy_IterateNode(context) : 1;
        return result;
    }
    return 1;
}
}   // namespace f4m_142752fb0

// @f4 0x142753330
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatt   bstscattertable.h:962
namespace f4m_142753340 {
extern "C" void Internal_ScriptNode_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSFixedString_dtor(void* self);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_142753340 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* data;
};

struct Entry_142753340 {
    volatile long refCount;
    uint32_t unk04;
    void* ptr;
    void* unk10;
};

extern "C" void BSTScatterTableBase_KillTable_5(Cls_142753340* self, void (*fn)(void*, void*), uint8_t flag)
{
    Entry_142753340* entry = static_cast<Entry_142753340*>(self->data);
    if (entry != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (entry->unk10 != nullptr) {
                    fn(entry, &entry->ptr);
                    Entry_142753340* p = static_cast<Entry_142753340*>(entry->ptr);
                    entry->unk10 = nullptr;
                    if (p != nullptr) {
                        if (_InterlockedDecrement(&p->refCount) == 0) {
                            Internal_ScriptNode_dtor(p);
                            if (DAT_1438cce00 != 2) {
                                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                            }
                            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
                        }
                    }
                    BSFixedString_dtor(entry);
                }
                entry = reinterpret_cast<Entry_142753340*>(reinterpret_cast<uint8_t*>(entry) + 0x18);
            } while (count != 0);
        }
        if (flag != 0) {
            void* block = self->data;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, false);
            self->count = 0;
            self->data = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t c = self->count;
    self->unk08 = c;
    self->unk0c = c;
}
}   // namespace f4m_142753340

// @f4 0x142753540
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::EventRelay::TargetList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefa   bstscattertable.h:962
namespace f4m_142753550 {
// Generic shapes for a table of named, reference-counted entries.
struct BSFixedString {
    uint64_t handle;
    ~BSFixedString();
};

struct RefTarget {
    uint32_t refCount;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
};

struct TableEntry {
    BSFixedString name;
    RefTarget* value;
    uint64_t flag;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    TableEntry* entries;
};

typedef void (*EntryCallback)(TableEntry* entry, RefTarget** value);

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* guard);
extern void BSTScatterTableBase_KillTable_7(void* object, void (*handler)(), bool flag);
extern void BSTScatterTableKernel_NoOpFunctor_3();

inline void ReleaseStorage(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

void BSTScatterTableBase_KillTable(EntryTable* table, EntryCallback callback, bool freeStorage)
{
    TableEntry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entries->flag != 0) {
                    callback(entries, &entries->value);
                    RefTarget* value = entries->value;
                    entries->flag = 0;
                    if (value) {
                        if (_InterlockedDecrement(reinterpret_cast<long*>(&value->refCount)) == 0) {
                            BSTScatterTableBase_KillTable_7(&value->field_10, BSTScatterTableKernel_NoOpFunctor_3, true);
                            ReleaseStorage(value);
                        }
                    }
                    entries->name.~BSFixedString();
                }
                ++entries;
            } while (remaining != 0);
        }
        if (freeStorage) {
            ReleaseStorage(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_142753550

// @f4 0x142753840
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSScript::Internal::AttachedScript>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BS   bstscattertable.h:962
namespace f4m_142753850 {
extern uint32_t BSScript_Object_DecRef(void* p);
extern void BSScript_Object_dtor(void* p);
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern void MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);

extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

__forceinline void BSFree_142753850(void* p) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, p, false);
}

struct SmallSharedArr_142753850 {
    uint32_t size;
    uint32_t unk04;
    uint64_t data;

    __forceinline ~SmallSharedArr_142753850() {
        if (size == 1) {
            data &= ~1ULL;
            void* p = (void*)data;
            if (p && BSScript_Object_DecRef(p) == 0) {
                BSScript_Object_dtor(p);
                BSFree_142753850(p);
            }
        }
    }
};

struct ScatterEntry_142753850 {
    uint64_t key;
    SmallSharedArr_142753850 value;
    ScatterEntry_142753850* next;

    __forceinline ~ScatterEntry_142753850() {
        next = 0;
    }
};

typedef void (*Callback_142753850)(const uint64_t&, const SmallSharedArr_142753850&);

struct ScatterTableBase_142753850 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142753850* sentinel;
    uint64_t unk18;
    ScatterEntry_142753850* entries;

    void KillTable(Callback_142753850 fn, bool freeMem);
};

// src: PC_PDB_2019 0x142753850
void ScatterTableBase_142753850::KillTable(Callback_142753850 fn, bool freeMem) {
    ScatterEntry_142753850* cur = entries;
    if (cur) {
        uint32_t rem = capacity;
        while (rem) {
            --rem;
            if (cur->next) {
                fn(cur->key, cur->value);
                cur->~ScatterEntry_142753850();
            }
            ++cur;
        }
        if (freeMem) {
            BSFree_142753850(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    lastFreeIndex = capacity;
}
}   // namespace f4m_142753850

// @f4 0x142753960
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:962
namespace f4m_142753970 {
extern char BSTScatterTableKernel_NoOpFunctor;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSTScatterTableBase_KillTable(void* object, void* table, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void BSTScatterTableBase_KillTable_10(EntryTable* table, EntryCallback callback, bool freeStorage) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    callback(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            BSTScatterTableBase_KillTable(&shared->payload, &BSTScatterTableKernel_NoOpFunctor, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_142753970

// @f4 0x1427540b0
// BSScript::ErrorLogger::PostError<<lambda_0333d0192dcba271222b8a769ecf64ba> >   bsscripterrorlogger.h:236
namespace f4m_1427540c0 {
extern char DAT_14307f920;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_9(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307f920;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427540c0

// @f4 0x142754130
// BSScript::ErrorLogger::PostError<<lambda_09405778e6c90dfad4217962044524a7> >   bsscripterrorlogger.h:236
namespace f4m_142754140 {
extern char DAT_14307f8f0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_10(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307f8f0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142754140

// @f4 0x1427541b0
// BSScript::ErrorLogger::PostError<<lambda_196222729b99521a093bbc916f34a3bb> >   bsscripterrorlogger.h:236
namespace f4m_1427541c0 {
extern char DAT_14307fa40;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_11(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307fa40;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427541c0

// @f4 0x142754230
// BSScript::ErrorLogger::PostError<<lambda_199e09d3489a851ba35b83a2b5a4c78a> >   bsscripterrorlogger.h:236
namespace f4m_142754240 {
// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessage142754240 {
    const void* const* vtable;
    void* capture;
    void* message;
};

extern const void* const DAT_14307f878[];
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage142754240* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage142754240* error);
void BSFixedString_ctor(void** str);
void BSFixedString_dtor(void** str);
void BSScript_ErrorLogger_PostCachedError(void* owner, CachedErrorMessage142754240* error, uint32_t severity);

// Builds a cached error message around the captured object and reports it.
void BSScript_ErrorLogger_PostError_12(void* owner, void* capture, uint32_t severity)
{
    CachedErrorMessage142754240 error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.vtable = DAT_14307f878;
    error.capture = capture;
    BSFixedString_ctor(&error.message);
    BSScript_ErrorLogger_PostCachedError(owner, &error, severity);
    BSFixedString_dtor(&error.message);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace f4m_142754240

// @f4 0x1427542b0
// BSScript::ErrorLogger::PostError<<lambda_1bea699fc0d60f626a403b1b5966905d> >   bsscripterrorlogger.h:236
namespace f4m_1427542c0 {
extern char DAT_14307f938;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_13(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307f938;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427542c0

// @f4 0x142754330
// BSScript::ErrorLogger::PostError<<lambda_3176f3e95b60e72406f3519039d44854> >   bsscripterrorlogger.h:236
namespace f4m_142754340 {
extern char DAT_14307f998;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_14(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307f998;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142754340

// @f4 0x1427543b0
// BSScript::ErrorLogger::PostError<<lambda_37f8c67697c25dce77618cdd8cacf708> >   bsscripterrorlogger.h:236
namespace f4m_1427543c0 {
extern char DAT_14307f9b0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_15(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307f9b0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427543c0

// @f4 0x142754430
// BSScript::ErrorLogger::PostError<<lambda_3a56500349bdb6ec53fce93c8a277463> >   bsscripterrorlogger.h:236
namespace f4m_142754440 {
extern char DAT_14307f8d8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_16(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307f8d8;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142754440

// @f4 0x1427544b0
// BSScript::ErrorLogger::PostError<<lambda_42ad8da096f4da23888a88ab6daca7dd> >   bsscripterrorlogger.h:236
namespace f4m_1427544c0 {
extern char DAT_14307f968;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_17(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307f968;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427544c0

// @f4 0x142754530
// BSScript::ErrorLogger::PostError<<lambda_48fecc7c9fa931e834800d15848059e6> >   bsscripterrorlogger.h:236
namespace f4m_142754540 {
extern char DAT_14307fa10;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_18(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307fa10;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142754540

// @f4 0x1427545b0
// BSScript::ErrorLogger::PostError<<lambda_5b5da570a496ebbb819cf0ff8b472897> >   bsscripterrorlogger.h:236
namespace f4m_1427545c0 {
extern char DAT_14307f8c0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_19(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307f8c0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427545c0

// @f4 0x142754630
// BSScript::ErrorLogger::PostError<<lambda_60beb8b81486c23f3295230a7cd21fc8> >   bsscripterrorlogger.h:236
namespace f4m_142754640 {
extern char DAT_14307f890;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_20(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307f890;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142754640

// @f4 0x1427546b0
// BSScript::ErrorLogger::PostError<<lambda_616ebea3a9b57e86466dea270db48a56> >   bsscripterrorlogger.h:236
namespace f4m_1427546c0 {
extern char DAT_14307f9c8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_21(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307f9c8;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427546c0

// @f4 0x142754730
// BSScript::ErrorLogger::PostError<<lambda_6c614d2155dc079018c9aef55ce7213b> >   bsscripterrorlogger.h:236
namespace f4m_142754740 {
extern char DAT_14307fa28;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_22(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307fa28;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142754740

// @f4 0x1427547b0
// BSScript::ErrorLogger::PostError<<lambda_727d175a0b87166e976c6a169bb24f55> >   bsscripterrorlogger.h:236
namespace f4m_1427547c0 {
extern char DAT_14307f8a8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_23(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307f8a8;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427547c0

// @f4 0x142754830
// BSScript::ErrorLogger::PostError<<lambda_7aa398cdaccc55373dffd32cf1008a9e> >   bsscripterrorlogger.h:236
namespace f4m_142754840 {
extern char DAT_14307fa58;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_24(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307fa58;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142754840

// @f4 0x1427548b0
// BSScript::ErrorLogger::PostError<<lambda_82258dc9b4d751c75d44bcf0d3678d6d> >   bsscripterrorlogger.h:236
namespace f4m_1427548c0 {
extern char DAT_14307f908;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_25(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307f908;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427548c0

// @f4 0x142754930
// BSScript::ErrorLogger::PostError<<lambda_8e322d145299d90c86338d331f1312cf> >   bsscripterrorlogger.h:236
namespace f4m_142754940 {
extern char DAT_14307f950;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_26(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307f950;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142754940

// @f4 0x1427549b0
// BSScript::ErrorLogger::PostError<<lambda_be3baeb0cd288915edf499e42c95298d> >   bsscripterrorlogger.h:236
namespace f4m_1427549c0 {
extern char DAT_14307f980;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_27(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307f980;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427549c0

// @f4 0x142754a30
// BSScript::ErrorLogger::PostError<<lambda_c87d990ee709e3868efa4bc47e3f910c> >   bsscripterrorlogger.h:236
namespace f4m_142754a40 {
extern char DAT_14307f9f8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_28(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307f9f8;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142754a40

// @f4 0x142754ab0
// BSScript::ErrorLogger::PostError<<lambda_f8b52b4df4e95fdb8a0b9e38874d6165> >   bsscripterrorlogger.h:236
namespace f4m_142754ac0 {
extern char DAT_14307f9e0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_29(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307f9e0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142754ac0

// @f4 0x1427554b0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_03937cd3aeb16f62e8fdf01fb07b776b> >   bsscriptivirtualmachine.h:537
namespace f4m_1427554c0 {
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

extern char DAT_14307fb48;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_20(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307fb48;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427554c0

// @f4 0x142755530
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_305d2cc57e463c54eb8f5e94ed3475d0> >   bsscriptivirtualmachine.h:537
namespace f4m_142755540 {
// src: PDB 1.10.155
extern const void *DAT_14307fb30[]; // CachedErrorMessageImpl<lambda>::`vftable'

// src: PDB 1.10.155
struct ICachedErrorMessage {
    const void *__vftable;
};

// src: PDB 1.10.155: the cached error handed to the logger adds the captured lambda to the base
struct CachedErrorMessage : ICachedErrorMessage {
    const void *message;
};

void BSScript_ICachedErrorMessage_ctor(void *self);        // ICachedErrorMessage::ICachedErrorMessage
void BSScript_ICachedErrorMessage_dtor(void *self);        // ICachedErrorMessage::~ICachedErrorMessage
void BSFixedString_ctor(BSFixedString *self); // BSFixedString::BSFixedString
void BSFixedString_dtor(BSFixedString *self); // BSFixedString::~BSFixedString

// BSScript::IVirtualMachine::PostErrorToLogger<lambda_305d2cc5>  // src: PDB 1.10.155
// Builds a cached error that carries the lambda and reports it to the logger at the given severity.
void BSScript_IVirtualMachine_PostErrorToLogger_21(void *this_, const void *functorOrString, int severity)
{
    CachedErrorMessage error;
    BSFixedString text[2]; // the formatted text keeps a stack slot of its own

    BSScript_ICachedErrorMessage_ctor(&error);
    error.message = functorOrString;
    error.__vftable = DAT_14307fb30;
    BSFixedString_ctor(&text[0]);

    // src: PDB 1.10.155: vtable slot 0x1e8 is PostCachedErrorToLogger
    typedef void(__fastcall * PostCachedErrorToLoggerFn)(void *, ICachedErrorMessage *, int);
    PostCachedErrorToLoggerFn *methods = *(PostCachedErrorToLoggerFn **)this_;
    methods[0x1e8 / sizeof(void *)](this_, &error, severity);

    BSFixedString_dtor(&text[0]);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace f4m_142755540

// @f4 0x1427555b0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_313bb6085fdf73625826a32c5e4089ed> >   bsscriptivirtualmachine.h:537
namespace f4m_1427555c0 {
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

extern char DAT_14307fb18;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_22(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307fb18;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427555c0

// @f4 0x142755630
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_523ce1a6935cc369bb2a3e6e41db82ae> >   bsscriptivirtualmachine.h:537
namespace f4m_142755640 {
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

extern char DAT_14307faa0;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_23(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307faa0;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142755640

// @f4 0x1427556b0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_65ce5eb2fd29efd6f24701dd6e9e314a> >   bsscriptivirtualmachine.h:537
namespace f4m_1427556c0 {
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

extern char DAT_14307fae8;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_24(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307fae8;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427556c0

// @f4 0x142755730
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_6f50e4aec7eea5303f28c19f17448291> >   bsscriptivirtualmachine.h:537
namespace f4m_142755740 {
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

extern char DAT_14307fad0;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_25(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307fad0;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142755740

// @f4 0x1427557b0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_7ae6587ca2f2ac6677b89b6271cd5955> >   bsscriptivirtualmachine.h:537
namespace f4m_1427557c0 {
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

extern char DAT_14307fa70;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_26(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307fa70;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427557c0

// @f4 0x142755830
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_7d3df9f885eea772d0b9a7fa8e04bd8a> >   bsscriptivirtualmachine.h:537
namespace f4m_142755840 {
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

extern char DAT_14307fbc0;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_27(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307fbc0;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142755840

// @f4 0x1427558b0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_86ddea8a4e72be7b8eb04c3a7a1c175d> >   bsscriptivirtualmachine.h:537
namespace f4m_1427558c0 {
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

extern char DAT_14307fa88;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_28(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307fa88;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427558c0

// @f4 0x142755930
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_897dc3f8fa35add8003d4ec74ce26701> >   bsscriptivirtualmachine.h:537
namespace f4m_142755940 {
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

extern char DAT_14307fb90;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_29(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307fb90;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142755940

// @f4 0x1427559b0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_9455d53f6ddf9bb6036f7e3b2c460dbe> >   bsscriptivirtualmachine.h:537
namespace f4m_1427559c0 {
// A stack-built cached error message entry: the interface base subobject is constructed
// first, then the entry's dispatch table and payload are set, and it is handed to the
// reporting virtual of the sink object.
struct LocalMsg {
    void* vfptr;      // +0x00
    void* field08;    // +0x08
};

// A handle over the reporting context, constructed before the call and released after it.
struct SmartHandle {
    void* field00;    // +0x00
    void* field08;    // +0x08
};

extern "C" char DAT_14307f848;                 // the CachedErrorMessageImpl dispatch table
extern "C" void BSScript_ICachedErrorMessage_ctor(void* msg);      // the ICachedErrorMessage base constructor
extern "C" void BSScript_ICachedErrorMessage_dtor(void* msg);      // the ICachedErrorMessage base destructor
extern "C" void BSFixedString_ctor(void* handle);   // the handle constructor
extern "C" void BSFixedString_dtor(void* handle);   // the handle release

// The sink interface stand-in: the report virtual sits at dispatch-table slot 61.
struct TheSink {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55(); virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59(); virtual void s60();
    virtual void Report(LocalMsg* msg, int a3);
};

void BSScript_IVirtualMachine_PostErrorToLogger_30(TheSink* a1, void* a2, int a3) {
    LocalMsg msg;
    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.field08 = a2;
    msg.vfptr = &DAT_14307f848;
    SmartHandle handle;
    BSFixedString_ctor(&handle);
    a1->Report(&msg, a3);
    BSFixedString_dtor(&handle);
    BSScript_ICachedErrorMessage_dtor(&msg);
}
}   // namespace f4m_1427559c0

// @f4 0x142755a30
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_9605dbb6caac1408269ee3684da356a9> >   bsscriptivirtualmachine.h:537
namespace f4m_142755a40 {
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

extern char DAT_14307f860;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_31(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307f860;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142755a40

// @f4 0x142755ab0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_9c72b51fbcbdda30778ba9cbbd1dab26> >   bsscriptivirtualmachine.h:537
namespace f4m_142755ac0 {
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

extern char DAT_14307fb60;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_32(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307fb60;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142755ac0

// @f4 0x142755b30
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_d269bb3ca57dbb686bb88e6fad76d718> >   bsscriptivirtualmachine.h:537
namespace f4m_142755b40 {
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

extern char DAT_14307fb00;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_33(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307fb00;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142755b40

// @f4 0x142755bb0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_d3213256c0da41944ac2c7abd30007e5> >   bsscriptivirtualmachine.h:537
namespace f4m_142755bc0 {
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

extern char DAT_14307fab8;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_34(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307fab8;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142755bc0

// @f4 0x142755c30
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_ece9c0d99a1a8c11fc117563cae02c17> >   bsscriptivirtualmachine.h:537
namespace f4m_142755c40 {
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

extern char DAT_14307fb78;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_35(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307fb78;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142755c40

// @f4 0x142755cb0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_fb99de7700baf0f89fdf3217d5d971e0> >   bsscriptivirtualmachine.h:537
namespace f4m_142755cc0 {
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

extern char DAT_14307fba8;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_36(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307fba8;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142755cc0

// @f4 0x142755d30
// BSScript::Internal::`anonymous namespace'::ProcessCleanup<BSTSmartPointer<BSScript::Array,BSTSmartPointerIntrusiveRefCount>,<lambda_afd63b3c9192debf7bae32361ea196a2> >   bsscriptinternalvirtualmachine.cpp:1146
namespace f4m_142755d40 {
struct TimedEntry {
    long refCount;
};

struct TimedEntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern float BSPrecisionTimer_fFrequencyMS;
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

int64_t BSPrecisionTimer_GetTimer();
void BSScript_Array_dtor(TimedEntry* entry);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);
void RemoveEntry(TimedEntryArray* entries, uint32_t index)
{
    uint32_t count = 1;
    uint32_t tail = entries->base.size - index - 1;
    TimedEntry* entry = static_cast<TimedEntry**>(entries->allocator.data)[index];
    if (tail < count) {
        count = tail;
    }
    if (entry && _InterlockedDecrement(&entry->refCount) == 0) {
        BSScript_Array_dtor(entry);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, entry, 0);
    }
    entries->base.MoveItems(entries->allocator.data, index, entries->base.size - count, count, sizeof(TimedEntry*));
    --entries->base.size;
}

bool BSScript_Internal_ProcessCleanup_2(float seconds, TimedEntryArray* entries, uint32_t* cursor)
{
    int64_t start = BSPrecisionTimer_GetTimer();
    bool empty = entries->base.size == 0;
    bool removed = false;
    int64_t budget = static_cast<int64_t>(BSPrecisionTimer_fFrequencyMS * seconds);
    if (*cursor >= entries->base.size) {
        *cursor = entries->base.size - 1;
    }
    uint32_t index = *cursor;
    if (!empty) {
        do {
            size_t slot = index;
            void** items = static_cast<void**>(entries->allocator.data);
            if (!items[slot] || static_cast<TimedEntry*>(items[slot])->refCount == 1) {
                removed = true;
                RemoveEntry(entries, index);
                empty = entries->base.size == 0;
                if (!empty && *cursor >= entries->base.size) {
                    *cursor = entries->base.size - 1;
                }
            } else {
                ++index;
            }
            if (index >= entries->base.size) {
                index = 0;
            }
            if (index == *cursor) {
                break;
            }
            if (seconds > 0.0f && BSPrecisionTimer_GetTimer() - start > budget) {
                break;
            }
        } while (!empty);
    }
    *cursor = index;
    return removed;
}
}   // namespace f4m_142755d40

// @f4 0x142755ed0
// BSScript::Internal::`anonymous namespace'::ProcessCleanup<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,<lambda_5e7f647e89e4ee8e9833a9bf18892111> >   bsscriptinternalvirtualmachine.cpp:1146
namespace f4m_142755ee0 {
// src: PC_PDB_2019 0x142755ee0

extern "C" float BSPrecisionTimer_fFrequencyMS;

class BSPrecisionTimer {
public:
    explicit BSPrecisionTimer(float afTargetMS)
        : iStartTime(GetTimer())
        , iTargetTime(static_cast<__int64>(BSPrecisionTimer_fFrequencyMS * afTargetMS))
    {
    }

    bool HasExpired() const
    {
        return (GetTimer() - iStartTime) > iTargetTime;
    }

    static __int64 GetTimer();

    __int64 iStartTime;
    __int64 iTargetTime;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0) {
            apObject->~T();
            MemoryManager::Instance().Deallocate(apObject, false);
        }
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (pPtr) {
            RefCount<T>::Release(pPtr);
        }
    }

    T* operator->() const
    {
        return pPtr;
    }

    bool operator!() const
    {
        return pPtr == 0;
    }

    T* pPtr;
};

namespace BSScript {
class IVirtualMachine;
struct ObjectCleanupFunctor;

class Object {
private:
    void ClearCircularRefsToSelf();

public:
    bool GetInUse(unsigned int aExtraRefs) const;
    unsigned int DecRef();
    ~Object();

    uint8_t pad_00[0x18];
    uintptr_t pLockStructure;
    uint64_t hHandle;
    uint32_t uiRefCountAndHandleLock;
    uint8_t pad_2c[0x4];

    friend struct ObjectCleanupFunctor;
};

struct ObjectCleanupFunctor {
    bool operator()(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apObject) const
    {
        bool bClean = !apObject;
        if (!bClean) {
            if ((apObject->pLockStructure & ~static_cast<uintptr_t>(1)) == 0) {
                apObject->ClearCircularRefsToSelf();
            }
            bClean = !apObject->GetInUse(0);
        }
        return bClean;
    }
};
}

struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSScript_Internal_ProcessCleanup(
    float afTimeBudget,
    ObjectArray& arElementsA,
    unsigned int& aruiNextToClean,
    const BSScript::ObjectCleanupFunctor& aCleanupFunctor,
    const char*,
    const BSScript::IVirtualMachine&)
{
    typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

    BSPrecisionTimer kTimer(afTimeBudget);
    bool bEmpty = (arElementsA.base.size == 0);
    bool bCleaned = false;

    if (aruiNextToClean >= arElementsA.base.size) {
        aruiNextToClean = arElementsA.base.size - 1;
    }

    unsigned int uiCurrent = aruiNextToClean;
    while (!bEmpty) {
        ObjectPtr* pData = static_cast<ObjectPtr*>(arElementsA.allocator.data);
        if (aCleanupFunctor(pData[uiCurrent])) {
            bCleaned = true;

            uint32_t uiMoveCount = 1;
            uint32_t uiTail = arElementsA.base.size - uiCurrent - 1;
            if (uiTail < uiMoveCount) {
                uiMoveCount = uiTail;
            }

            static_cast<ObjectPtr*>(arElementsA.allocator.data)[uiCurrent].~ObjectPtr();
            arElementsA.base.MoveItems(
                arElementsA.allocator.data,
                uiCurrent,
                arElementsA.base.size - uiMoveCount,
                uiMoveCount,
                sizeof(ObjectPtr));
            --arElementsA.base.size;

            bEmpty = (arElementsA.base.size == 0);
            if (!bEmpty) {
                if (aruiNextToClean >= arElementsA.base.size) {
                    aruiNextToClean = arElementsA.base.size - 1;
                }
            }
        } else {
            ++uiCurrent;
        }

        if (uiCurrent >= arElementsA.base.size) {
            uiCurrent = 0;
        }

        if (uiCurrent == aruiNextToClean) {
            break;
        }

        if (afTimeBudget > 0.0f && kTimer.HasExpired()) {
            break;
        }
    }

    aruiNextToClean = uiCurrent;
    return bCleaned;
}
}   // namespace f4m_142755ee0

// @f4 0x1427560a0
// BSScript::Internal::`anonymous namespace'::ProcessCleanup<BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>,<lambda_e4b8a5db02f9fc7d4d7f2a5acb599428> >   bsscriptinternalvirtualmachine.cpp:1146
namespace f4m_1427560b0 {
struct TimedEntry {
    long refCount;
};

struct TimedEntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern float BSPrecisionTimer_fFrequencyMS;
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

int64_t BSPrecisionTimer_GetTimer();
void BSScript_Struct_dtor(TimedEntry* entry);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);
void RemoveEntry(TimedEntryArray* entries, uint32_t index)
{
    uint32_t count = 1;
    uint32_t tail = entries->base.size - index - 1;
    TimedEntry* entry = static_cast<TimedEntry**>(entries->allocator.data)[index];
    if (tail < count) {
        count = tail;
    }
    if (entry && _InterlockedDecrement(&entry->refCount) == 0) {
        BSScript_Struct_dtor(entry);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, entry, 0);
    }
    entries->base.MoveItems(entries->allocator.data, index, entries->base.size - count, count, sizeof(TimedEntry*));
    --entries->base.size;
}

bool BSScript_Internal_ProcessCleanup_3(float seconds, TimedEntryArray* entries, uint32_t* cursor)
{
    int64_t start = BSPrecisionTimer_GetTimer();
    bool empty = entries->base.size == 0;
    bool removed = false;
    int64_t budget = static_cast<int64_t>(BSPrecisionTimer_fFrequencyMS * seconds);
    if (*cursor >= entries->base.size) {
        *cursor = entries->base.size - 1;
    }
    uint32_t index = *cursor;
    if (!empty) {
        do {
            size_t slot = index;
            void** items = static_cast<void**>(entries->allocator.data);
            if (!items[slot] || static_cast<TimedEntry*>(items[slot])->refCount == 1) {
                removed = true;
                RemoveEntry(entries, index);
                empty = entries->base.size == 0;
                if (!empty && *cursor >= entries->base.size) {
                    *cursor = entries->base.size - 1;
                }
            } else {
                ++index;
            }
            if (index >= entries->base.size) {
                index = 0;
            }
            if (index == *cursor) {
                break;
            }
            if (seconds > 0.0f && BSPrecisionTimer_GetTimer() - start > budget) {
                break;
            }
        } while (!empty);
    }
    *cursor = index;
    return removed;
}
}   // namespace f4m_1427560b0

// @f4 0x1427562c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int   bstscattertable.h:438
namespace f4m_1427562d0 {
struct RefCounted_1427562d0 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSScript_Stack_dtor(RefCounted_1427562d0* obj);
}

struct SmartPtr_1427562d0 {
    RefCounted_1427562d0* ptr;

    __forceinline SmartPtr_1427562d0& operator=(const SmartPtr_1427562d0& other) {
        RefCounted_1427562d0* old = ptr;
        RefCounted_1427562d0* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSScript_Stack_dtor(old);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_1427562d0(const SmartPtr_1427562d0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_1427562d0 value;
    UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_1427562d0& newValue, UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1427562d0* value);
};

bool UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1427562d0* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427562d0

// @f4 0x1427564a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int   bstscattertable.h:438
namespace f4m_1427564b0 {
struct RefCounted_1427564b0 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSScript_Stack_dtor(RefCounted_1427564b0* obj);
}

struct SmartPtr_1427564b0 {
    RefCounted_1427564b0* ptr;

    __forceinline SmartPtr_1427564b0& operator=(const SmartPtr_1427564b0& other) {
        RefCounted_1427564b0* old = ptr;
        RefCounted_1427564b0* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSScript_Stack_dtor(old);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_1427564b0(const SmartPtr_1427564b0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_1427564b0 {
    uint32_t key;
    SmartPtr_1427564b0 value;
    ScatterEntry_1427564b0* next;

    ScatterEntry_1427564b0(const uint32_t& newKey, const SmartPtr_1427564b0& newValue, ScatterEntry_1427564b0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1427564b0;
extern ScatterEntry_1427564b0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1427564b0* table, ScatterEntry_1427564b0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1427564b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1427564b0* sentinel;

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1427564b0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1427564b0* value);
};

bool ScatterTable_1427564b0::InsertEntry(ScatterEntry_1427564b0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1427564b0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1427564b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1427564b0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1427564b0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1427564b0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1427564b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1427564b0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1427564b0), entry, sizeof(ScatterEntry_1427564b0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1427564b0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427564b0

// @f4 0x142756680
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:438
namespace f4m_142756690 {
struct FixedStr_142756690 {
    const void* pData;
};

extern "C" void BSFixedString_ctor_3(FixedStr_142756690* dst, const FixedStr_142756690* src);

struct RefObj_142756690 {
    virtual ~RefObj_142756690();
    volatile long refCount;
};

struct SmartPtr_142756690 {
    RefObj_142756690* ptr;

    __forceinline void InitFrom(const SmartPtr_142756690& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }

    __forceinline void Assign(const SmartPtr_142756690& o) {
        RefObj_142756690* old = ptr;
        RefObj_142756690* np = o.ptr;
        if (np != old) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                delete old;
            }
        }
    }
};

struct ScatterEntry_142756690;
struct ScatterTable_142756690;

extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_142756690* dst, ScatterEntry_142756690* next, const FixedStr_142756690* key, const SmartPtr_142756690* value);
extern ScatterEntry_142756690* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_142756690* table, ScatterEntry_142756690* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_142756690 {
    FixedStr_142756690 key;
    SmartPtr_142756690 value;
    ScatterEntry_142756690* next;

    __forceinline ScatterEntry_142756690(ScatterEntry_142756690* nextEntry, const FixedStr_142756690& newKey, const SmartPtr_142756690& newValue) {
        BSFixedString_ctor_3(&key, &newKey);
        value.InitFrom(newValue);
        next = nextEntry;
    }
};

struct ScatterTable_142756690 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142756690* sentinel;

    bool SetAt(ScatterEntry_142756690* entries, uint32_t hash, const FixedStr_142756690* key, const SmartPtr_142756690* value);
};

// src: PC_PDB_2019 0x142756690
bool ScatterTable_142756690::SetAt(ScatterEntry_142756690* entries, uint32_t hash, const FixedStr_142756690* key, const SmartPtr_142756690* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142756690* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142756690(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142756690* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value.Assign(*value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142756690* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key.pData, 0);
                    ScatterEntry_142756690* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142756690), entry, sizeof(ScatterEntry_142756690));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142756690

// @f4 0x142756830
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:438
namespace f4m_142756840 {
struct FixedStr_142756840;
extern "C" void BSFixedString_ctor_3(FixedStr_142756840* dst, const FixedStr_142756840* src);

struct FixedStr_142756840 {
    void* pData;
    __forceinline FixedStr_142756840(const FixedStr_142756840& o) { BSFixedString_ctor_3(this, &o); }
};

struct RefObj_142756840 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void Internal_ScriptNode_dtor(RefObj_142756840* obj);
}

struct SmartPtr_142756840 {
    RefObj_142756840* ptr;

    __forceinline SmartPtr_142756840& operator=(const SmartPtr_142756840& other) {
        RefObj_142756840* old = ptr;
        RefObj_142756840* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                Internal_ScriptNode_dtor(old);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    __forceinline SmartPtr_142756840(const SmartPtr_142756840& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry_142756840;
extern "C" void BSTScatterTableKernel_ConstructEntry_2(ScatterEntry_142756840* dst, ScatterEntry_142756840* next, const FixedStr_142756840* key, const SmartPtr_142756840* value);

struct ScatterEntry_142756840 {
    FixedStr_142756840 key;
    SmartPtr_142756840 value;
    ScatterEntry_142756840* next;

    __forceinline ScatterEntry_142756840(ScatterEntry_142756840* nextEntry, const FixedStr_142756840& newKey, const SmartPtr_142756840& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_142756840;
extern ScatterEntry_142756840* BSTScatterTableKernel_GetNewEntry_3(ScatterTable_142756840* table, ScatterEntry_142756840* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_142756840 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142756840* sentinel;
    bool SetAt(ScatterEntry_142756840* entries, uint32_t hash, const FixedStr_142756840* key, const SmartPtr_142756840* value);
};

// src: PC_PDB_2019 0x142756840
bool ScatterTable_142756840::SetAt(ScatterEntry_142756840* entries, uint32_t hash, const FixedStr_142756840* key, const SmartPtr_142756840* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142756840* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142756840(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142756840* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142756840* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key.pData, 0);
                    ScatterEntry_142756840* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_2(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142756840), entry, sizeof(ScatterEntry_142756840));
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
}   // namespace f4m_142756840

// @f4 0x142756a00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSScript::Internal::VirtualMachine::LoadedArrayEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BST   bstscattertable.h:438
namespace f4m_142756a10 {
struct RefObj_142756a10 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSScript_Array_dtor(RefObj_142756a10* obj);
}

struct SmartPtr_142756a10 {
    RefObj_142756a10* ptr;

    __forceinline SmartPtr_142756a10& operator=(const SmartPtr_142756a10& other) {
        RefObj_142756a10* old = ptr;
        RefObj_142756a10* p = other.ptr;
        if (p != old) {
            if (p) { _InterlockedIncrement(&p->refCount); }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSScript_Array_dtor(old);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_142756a10(const SmartPtr_142756a10& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct LoadedArrayEntry_142756a10 {
    SmartPtr_142756a10 arr;
    uint32_t flag;
    LoadedArrayEntry_142756a10(const LoadedArrayEntry_142756a10& o) : arr(o.arr), flag(o.flag) {}
    __forceinline LoadedArrayEntry_142756a10& operator=(const LoadedArrayEntry_142756a10& o) {
        arr = o.arr;
        flag = o.flag;
        return *this;
    }
};

struct ScatterEntry_142756a10 {
    uint64_t key;
    LoadedArrayEntry_142756a10 value;
    ScatterEntry_142756a10* next;
    ScatterEntry_142756a10(const uint64_t& newKey, const LoadedArrayEntry_142756a10& newValue, ScatterEntry_142756a10* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_142756a10;
extern ScatterEntry_142756a10* BSTScatterTableKernel_GetNewEntry_4(ScatterTable_142756a10* table, ScatterEntry_142756a10* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_142756a10 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142756a10* sentinel;
    bool SetAt(ScatterEntry_142756a10* entries, uint32_t hash, const uint64_t* key, const LoadedArrayEntry_142756a10* value);
};

// src: PC_PDB_2019 0x142756a10
bool ScatterTable_142756a10::SetAt(ScatterEntry_142756a10* entries, uint32_t hash, const uint64_t* key, const LoadedArrayEntry_142756a10* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142756a10* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142756a10(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142756a10* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142756a10* freeEntry = BSTScatterTableKernel_GetNewEntry_4(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_142756a10* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_142756a10(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142756a10), entry, sizeof(ScatterEntry_142756a10));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_142756a10(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142756a10

// @f4 0x142756bf0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSScript::Internal::AttachedScript>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,   bstscattertable.h:438
namespace f4m_142756c00 {
struct SharedArr_142756c00 { uint64_t unk00[2]; };
extern "C" void BSTSmallSharedArray_op_assign(SharedArr_142756c00* dst, const SharedArr_142756c00* src);
struct ScatterEntry_142756c00;
struct ScatterTable_142756c00;

extern "C" {
void BSTScatterTableDefaultKVStorage_ctor(ScatterEntry_142756c00* dst, const uint64_t* key, const SharedArr_142756c00* value);
}
extern ScatterEntry_142756c00* BSTScatterTableKernel_GetNewEntry_5(ScatterTable_142756c00* table, ScatterEntry_142756c00* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterEntry_142756c00 {
    uint64_t key;
    SharedArr_142756c00 value;
    ScatterEntry_142756c00* next;

    __forceinline ScatterEntry_142756c00(ScatterEntry_142756c00* nextEntry, const uint64_t& newKey, const SharedArr_142756c00& newValue) {
        BSTScatterTableDefaultKVStorage_ctor(this, &newKey, &newValue); next = nextEntry;
    }
};

struct ScatterTable_142756c00 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142756c00* sentinel;

    bool SetAt(ScatterEntry_142756c00* entries, uint32_t hash, const uint64_t* key, const SharedArr_142756c00* value);
};

// src: PC_PDB_2019 0x142756c00
bool ScatterTable_142756c00::SetAt(ScatterEntry_142756c00* entries, uint32_t hash, const uint64_t* key, const SharedArr_142756c00* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142756c00* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142756c00(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142756c00* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmallSharedArray_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142756c00* freeEntry = BSTScatterTableKernel_GetNewEntry_5(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_142756c00* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_142756c00(entry->next, *key, *value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142756c00), entry, sizeof(ScatterEntry_142756c00));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_142756c00(sentinel, *key, *value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142756c00

// @f4 0x142756d50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHash   bstscattertable.h:438
namespace f4m_142756d60 {
struct RefObj_142756d60 {
    volatile long refCount;
};

struct SmartPtr_142756d60 {
    RefObj_142756d60* ptr;
    SmartPtr_142756d60(const SmartPtr_142756d60& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_142756d60 {
    uint64_t key;
    SmartPtr_142756d60 value;
    ScatterEntry_142756d60* next;
    ScatterEntry_142756d60(const uint64_t& newKey, const SmartPtr_142756d60& newValue, ScatterEntry_142756d60* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_142756d60;
extern ScatterEntry_142756d60* BSTScatterTableKernel_GetNewEntry_6(ScatterTable_142756d60* table, ScatterEntry_142756d60* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_4(SmartPtr_142756d60* dst, const SmartPtr_142756d60* src);

struct ScatterTable_142756d60 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142756d60* sentinel;
    bool SetAt(ScatterEntry_142756d60* entries, uint32_t hash, const uint64_t* key, const SmartPtr_142756d60* value);
};

// src: PC_PDB_2019 0x142756d60
bool ScatterTable_142756d60::SetAt(ScatterEntry_142756d60* entries, uint32_t hash, const uint64_t* key, const SmartPtr_142756d60* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142756d60* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142756d60(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142756d60* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmartPointer_op_assign_4(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142756d60* freeEntry = BSTScatterTableKernel_GetNewEntry_6(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_142756d60* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_142756d60(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142756d60), entry, sizeof(ScatterEntry_142756d60));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_142756d60(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142756d60

// @f4 0x142756ef0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigne   bstscattertable.h:438
namespace f4m_142756f00 {
struct ValObj_142756f00 { uint64_t unk00; };
extern "C" void BSScript_Object_IncRef(ValObj_142756f00* obj);

struct SmartPtr_142756f00 {
    ValObj_142756f00* ptr;
    __forceinline SmartPtr_142756f00(const SmartPtr_142756f00& other) : ptr(other.ptr) {
        if (other.ptr) {
            BSScript_Object_IncRef(other.ptr);
        }
    }
};

extern "C" void BSTSmartPointer_op_assign_5(SmartPtr_142756f00* dst, const SmartPtr_142756f00* src);

struct ScatterEntry_142756f00;
extern "C" void BSTScatterTableKernel_ConstructEntry_3(ScatterEntry_142756f00* dst, ScatterEntry_142756f00* next, const uint64_t* key, const SmartPtr_142756f00* value);

struct ScatterEntry_142756f00 {
    uint64_t key;
    SmartPtr_142756f00 value;
    ScatterEntry_142756f00* next;

    __forceinline ScatterEntry_142756f00(ScatterEntry_142756f00* nextEntry, const uint64_t& newKey, const SmartPtr_142756f00& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_142756f00;
extern ScatterEntry_142756f00* BSTScatterTableKernel_GetNewEntry_7(ScatterTable_142756f00* table, ScatterEntry_142756f00* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_142756f00 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142756f00* sentinel;
    bool SetAt(ScatterEntry_142756f00* entries, uint32_t hash, const uint64_t* key, const SmartPtr_142756f00* value);
};

// src: PC_PDB_2019 0x142756f00
bool ScatterTable_142756f00::SetAt(ScatterEntry_142756f00* entries, uint32_t hash, const uint64_t* key, const SmartPtr_142756f00* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142756f00* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142756f00(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142756f00* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmartPointer_op_assign_5(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142756f00* freeEntry = BSTScatterTableKernel_GetNewEntry_7(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_142756f00* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_3(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142756f00), entry, sizeof(ScatterEntry_142756f00));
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
}   // namespace f4m_142756f00

// @f4 0x142757070
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigne   bstscattertable.h:438
namespace f4m_142757080 {
struct RefObj_142757080 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSScript_Struct_dtor(RefObj_142757080* obj);
}

struct SmartPtr_142757080 {
    RefObj_142757080* ptr;

    __forceinline SmartPtr_142757080& operator=(const SmartPtr_142757080& other) {
        RefObj_142757080* old = ptr;
        RefObj_142757080* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSScript_Struct_dtor(old);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_142757080(const SmartPtr_142757080& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_142757080 {
    uint64_t key;
    SmartPtr_142757080 value;
    ScatterEntry_142757080* next;

    ScatterEntry_142757080(const uint64_t& newKey, const SmartPtr_142757080& newValue, ScatterEntry_142757080* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_142757080;
extern ScatterEntry_142757080* BSTScatterTableKernel_GetNewEntry_8(ScatterTable_142757080* table, ScatterEntry_142757080* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_142757080 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142757080* sentinel;

    bool SetAt(ScatterEntry_142757080* entries, uint32_t hash, const uint64_t* key, const SmartPtr_142757080* value);
};

// src: PC_PDB_2019 0x142757080
bool ScatterTable_142757080::SetAt(ScatterEntry_142757080* entries, uint32_t hash, const uint64_t* key, const SmartPtr_142757080* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142757080* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142757080(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142757080* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_142757080* freeEntry = BSTScatterTableKernel_GetNewEntry_8(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_142757080* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_142757080(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142757080), entry, sizeof(ScatterEntry_142757080));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_142757080(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142757080

// @f4 0x142757260
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,unsigned __int64,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:438
namespace f4m_142757270 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_9(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_2(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_9(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142757270

// @f4 0x142757560
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,   bstscattertable.h:1058
namespace f4m_142757570 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_3(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_3(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_142757570

// @f4 0x1427575f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,   bstscattertable.h:1058
namespace f4m_142757600 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_142757600

// @f4 0x142757680
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:1058
namespace f4m_142757690 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_3(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_4(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_142757690

// @f4 0x142757710
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatt   bstscattertable.h:1058
namespace f4m_142757720 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_4(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_5(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_4(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_4(table);
    }
}
}   // namespace f4m_142757720

// @f4 0x1427577a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSScript::Internal::VirtualMachine::LoadedArrayEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTSc   bstscattertable.h:1058
namespace f4m_1427577b0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_5(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_6(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_5(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_6(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_5(table);
    }
}
}   // namespace f4m_1427577b0

// @f4 0x142757830
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSScript::Internal::AttachedScript>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BS   bstscattertable.h:1058
namespace f4m_142757840 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_6(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_7(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_6(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_7(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_6(table);
    }
}
}   // namespace f4m_142757840

// @f4 0x1427578c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:1058
namespace f4m_1427578d0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_7(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_8(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_7(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_8(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_7(table);
    }
}
}   // namespace f4m_1427578d0

// @f4 0x142757950
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned    bstscattertable.h:1058
namespace f4m_142757960 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_8(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_9(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_8(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_9(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_8(table);
    }
}
}   // namespace f4m_142757960

// @f4 0x1427579e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned    bstscattertable.h:1058
namespace f4m_1427579f0 {
struct CacheEntry;
struct CacheValue;

struct CacheKey
{
    uint64_t value;
};

struct CacheTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    CacheEntry* chainEnd;
    void* allocator;
    CacheEntry* entries;

    void BSTScatterTableBase_SetAtImpl_9(const CacheKey& key, const CacheValue& value, bool& inserted);
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t value, uint32_t seed);
bool BSTScatterTableKernel_SetAt_10(CacheTable* table, CacheEntry* entries, uint32_t hash,
                   const CacheKey& key, const CacheValue& value, bool& inserted);
void BSTScatterTableBase_Rehash_9(CacheTable* table);

inline uint32_t HashKey(const CacheKey& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key.value, 0);
    return hash;
}

void CacheTable::BSTScatterTableBase_SetAtImpl_9(const CacheKey& key, const CacheValue& value, bool& inserted)
{
    uint32_t hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt_10(this, entries, hash, key, value, inserted))
        BSTScatterTableBase_Rehash_9(this);
}
}   // namespace f4m_1427579f0

// @f4 0x142757a70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,unsigned __int64,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1058
namespace f4m_142757a80 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_10(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_10(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_10(table);
    }
}
}   // namespace f4m_142757a80

// @f4 0x142757e90
// BSTArray<BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<BSScript::Internal::`anonymous namespa   bstarray.inl:43
namespace f4m_142757ea0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_10: construct the array allocator and base, then return it.
void* BSTArray_ctor_10(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142757ea0

// @f4 0x142758b50
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount> >::BSTScatterTableDefaultKVStorage<BSFixedString,B   bstscattertable.h:1611
namespace f4m_142758b60 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void BSFixedString_ctor_3(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* BSTScatterTableDefaultKVStorage_ctor_2(TargetObject* object, void* context, void** source)
{
    BSFixedString_ctor_3(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace f4m_142758b60

// @f4 0x142758cf0
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixe   bstscattertable.h:70
namespace f4m_142758d00 {
void BSFixedString_ctor_3(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_ctor(char* arg0, char* arg1, char* arg2, char* arg3)
{
    BSFixedString_ctor_3(arg0, arg2);
    char* value2 = *reinterpret_cast<char**>(arg3);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value2;
    char* value3 = *reinterpret_cast<char**>(arg3);
    if (value3 != 0) {
        long value4 = _InterlockedIncrement(reinterpret_cast<long*>(value3));
    }
    *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    return arg0;
}
}   // namespace f4m_142758d00

// @f4 0x1427592b0
// BSTStaticFreeList<BSScript::Internal::FunctionMessage,1024>::BSTStaticFreeList<BSScript::Internal::FunctionMessage,1024>   bstfreelist.h:350
namespace f4m_1427592c0 {
extern void* DAT_14307d5b0;

struct Node_1427592c0
{
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    Node_1427592c0* next;              
};

struct Pool_1427592c0
{
    void* vtable;                      
    long lock;                         
    Node_1427592c0* head;              
    Node_1427592c0 nodes[1024];        
};

Pool_1427592c0* BSTStaticFreeList_ctor(Pool_1427592c0* pool)
{
    pool->vtable = &DAT_14307d5b0;
    Node_1427592c0* first = &pool->nodes[0];
    pool->lock = 0;
    pool->head = 0;

    Node_1427592c0* node = first;
    for (int i = 1023; i >= 0; --i)
    {
        node->next = 0;
        ++node;
    }

    pool->head = first;

    while (_InterlockedCompareExchange((long*)&pool->lock, 1, 0) != 0)
    {
    }
    _mm_mfence();

    Node_1427592c0* current = first;
    for (uint64_t i = 0; i < 1023; ++i)
    {
        current->next = current + 1;
        ++current;
    }
    current->next = 0;

    _mm_mfence();
    _InterlockedCompareExchange((long*)&pool->lock, 0, 1);

    return pool;
}
}   // namespace f4m_1427592c0

// @f4 0x142759340
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_b16391e4ab5327cbdd6c720c787ed6c8>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:48
namespace f4m_142759350 {
struct Obj;

Obj* BSTThreadScrapSTLAllocator_ctor(Obj* self)
{
    return self;
}
}   // namespace f4m_142759350

// @f4 0x142759350
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_b16391e4ab5327cbdd6c720c787ed6c8>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:41
namespace f4m_142759360 {
struct Holder;

Holder* BSTThreadScrapSTLAllocator_ctor_2(Holder* self)
{
    return self;
}
}   // namespace f4m_142759360

// @f4 0x142759360
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0333d0192dcba271222b8a769ecf64ba> >::CachedErrorMessageImpl<<lambda_0333d0192dcba271222b8a769ecf64ba> >   bsscripterrorlogger.h:159
namespace f4m_142759370 {
// src: RTTI (vtable of BSScript::Internal::CachedErrorMessageImpl<lambda_0333d019...>);
// the two helpers are the base constructor and the smart-pointer member constructor.
extern "C" void BSScript_ICachedErrorMessage_ctor(void* self);
extern "C" void* BSFixedString_ctor(void* self);
extern "C" char DAT_14307f920[];

void* Internal_CachedErrorMessageImpl_ctor(void* self, uint64_t message)
{
    BSScript_ICachedErrorMessage_ctor(self);
    *(uint64_t*)((char*)self + 8) = message;
    *(uint64_t*)self = (uint64_t)&DAT_14307f920;
    BSFixedString_ctor((char*)self + 0x10);
    return self;
}
}   // namespace f4m_142759370

// @f4 0x1427593a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_03937cd3aeb16f62e8fdf01fb07b776b> >::CachedErrorMessageImpl<<lambda_03937cd3aeb16f62e8fdf01fb07b776b> >   bsscripterrorlogger.h:159
namespace f4m_1427593b0 {
extern void* DAT_14307fb48[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_2(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fb48;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427593b0

// @f4 0x1427593e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_09405778e6c90dfad4217962044524a7> >::CachedErrorMessageImpl<<lambda_09405778e6c90dfad4217962044524a7> >   bsscripterrorlogger.h:159
namespace f4m_1427593f0 {
extern void* DAT_14307f8f0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_3(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f8f0;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427593f0

// @f4 0x142759420
// BSScript::Internal::CachedErrorMessageImpl<<lambda_196222729b99521a093bbc916f34a3bb> >::CachedErrorMessageImpl<<lambda_196222729b99521a093bbc916f34a3bb> >   bsscripterrorlogger.h:159
namespace f4m_142759430 {
extern void* DAT_14307fa40[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_4(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fa40;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759430

// @f4 0x142759460
// BSScript::Internal::CachedErrorMessageImpl<<lambda_199e09d3489a851ba35b83a2b5a4c78a> >::CachedErrorMessageImpl<<lambda_199e09d3489a851ba35b83a2b5a4c78a> >   bsscripterrorlogger.h:159
namespace f4m_142759470 {
extern void* DAT_14307f878[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_5(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f878;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759470

// @f4 0x1427594a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1bea699fc0d60f626a403b1b5966905d> >::CachedErrorMessageImpl<<lambda_1bea699fc0d60f626a403b1b5966905d> >   bsscripterrorlogger.h:159
namespace f4m_1427594b0 {
extern void* DAT_14307f938[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_6(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f938;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427594b0

// @f4 0x1427594e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_305d2cc57e463c54eb8f5e94ed3475d0> >::CachedErrorMessageImpl<<lambda_305d2cc57e463c54eb8f5e94ed3475d0> >   bsscripterrorlogger.h:159
namespace f4m_1427594f0 {
extern void* DAT_14307fb30[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_7(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fb30;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427594f0

// @f4 0x142759520
// BSScript::Internal::CachedErrorMessageImpl<<lambda_313bb6085fdf73625826a32c5e4089ed> >::CachedErrorMessageImpl<<lambda_313bb6085fdf73625826a32c5e4089ed> >   bsscripterrorlogger.h:159
namespace f4m_142759530 {
struct CachedErrorMessageStorage {
    const void* const* vtable;
    const void* messageContext;
    unsigned char messageData;
};

extern const void* const DAT_14307fb18[];
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageStorage* message);
void BSFixedString_ctor(void* messageData);

// src: RTTI CachedErrorMessageImpl; REASONED initializes the cached message and its context.
CachedErrorMessageStorage* InitializeCachedErrorMessage(CachedErrorMessageStorage* message,
                                                       const void* context) {
    BSScript_ICachedErrorMessage_ctor(message);
    message->messageContext = context;
    message->vtable = DAT_14307fb18;
    BSFixedString_ctor(&message->messageData);
    return message;
}
}   // namespace f4m_142759530

// @f4 0x142759560
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3176f3e95b60e72406f3519039d44854> >::CachedErrorMessageImpl<<lambda_3176f3e95b60e72406f3519039d44854> >   bsscripterrorlogger.h:159
namespace f4m_142759570 {
extern char DAT_14307f998;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_8(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_14307f998;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_142759570

// @f4 0x1427595a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_37f8c67697c25dce77618cdd8cacf708> >::CachedErrorMessageImpl<<lambda_37f8c67697c25dce77618cdd8cacf708> >   bsscripterrorlogger.h:159
namespace f4m_1427595b0 {
extern void* DAT_14307f9b0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_9(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f9b0;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427595b0

// @f4 0x1427595e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3a56500349bdb6ec53fce93c8a277463> >::CachedErrorMessageImpl<<lambda_3a56500349bdb6ec53fce93c8a277463> >   bsscripterrorlogger.h:159
namespace f4m_1427595f0 {
extern void* DAT_14307f8d8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_10(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f8d8;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427595f0

// @f4 0x142759620
// BSScript::Internal::CachedErrorMessageImpl<<lambda_42ad8da096f4da23888a88ab6daca7dd> >::CachedErrorMessageImpl<<lambda_42ad8da096f4da23888a88ab6daca7dd> >   bsscripterrorlogger.h:159
namespace f4m_142759630 {
extern void* DAT_14307f968[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_11(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f968;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759630

// @f4 0x142759660
// BSScript::Internal::CachedErrorMessageImpl<<lambda_48fecc7c9fa931e834800d15848059e6> >::CachedErrorMessageImpl<<lambda_48fecc7c9fa931e834800d15848059e6> >   bsscripterrorlogger.h:159
namespace f4m_142759670 {
extern void* DAT_14307fa10[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_12(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fa10;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759670

// @f4 0x1427596a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_523ce1a6935cc369bb2a3e6e41db82ae> >::CachedErrorMessageImpl<<lambda_523ce1a6935cc369bb2a3e6e41db82ae> >   bsscripterrorlogger.h:159
namespace f4m_1427596b0 {
extern void* DAT_14307faa0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_13(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307faa0;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427596b0

// @f4 0x1427596e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5b5da570a496ebbb819cf0ff8b472897> >::CachedErrorMessageImpl<<lambda_5b5da570a496ebbb819cf0ff8b472897> >   bsscripterrorlogger.h:159
namespace f4m_1427596f0 {
extern void* DAT_14307f8c0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_14(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f8c0;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427596f0

// @f4 0x142759720
// BSScript::Internal::CachedErrorMessageImpl<<lambda_60beb8b81486c23f3295230a7cd21fc8> >::CachedErrorMessageImpl<<lambda_60beb8b81486c23f3295230a7cd21fc8> >   bsscripterrorlogger.h:159
namespace f4m_142759730 {
extern void* DAT_14307f890[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_15(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f890;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759730

// @f4 0x142759760
// BSScript::Internal::CachedErrorMessageImpl<<lambda_616ebea3a9b57e86466dea270db48a56> >::CachedErrorMessageImpl<<lambda_616ebea3a9b57e86466dea270db48a56> >   bsscripterrorlogger.h:159
namespace f4m_142759770 {
extern void* DAT_14307f9c8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_16(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f9c8;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759770

// @f4 0x1427597a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_65ce5eb2fd29efd6f24701dd6e9e314a> >::CachedErrorMessageImpl<<lambda_65ce5eb2fd29efd6f24701dd6e9e314a> >   bsscripterrorlogger.h:159
namespace f4m_1427597b0 {
extern void* DAT_14307fae8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_17(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fae8;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427597b0

// @f4 0x1427597e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6c614d2155dc079018c9aef55ce7213b> >::CachedErrorMessageImpl<<lambda_6c614d2155dc079018c9aef55ce7213b> >   bsscripterrorlogger.h:159
namespace f4m_1427597f0 {
extern void* DAT_14307fa28[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_18(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fa28;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427597f0

// @f4 0x142759820
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6f50e4aec7eea5303f28c19f17448291> >::CachedErrorMessageImpl<<lambda_6f50e4aec7eea5303f28c19f17448291> >   bsscripterrorlogger.h:159
namespace f4m_142759830 {
extern void* DAT_14307f8a8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_19(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f8a8;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759830

// @f4 0x142759860
// BSScript::Internal::CachedErrorMessageImpl<<lambda_727d175a0b87166e976c6a169bb24f55> >::CachedErrorMessageImpl<<lambda_727d175a0b87166e976c6a169bb24f55> >   bsscripterrorlogger.h:159
namespace f4m_142759870 {
extern void* DAT_14307fa58[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_20(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fa58;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759870

// @f4 0x1427598a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7aa398cdaccc55373dffd32cf1008a9e> >::CachedErrorMessageImpl<<lambda_7aa398cdaccc55373dffd32cf1008a9e> >   bsscripterrorlogger.h:159
namespace f4m_1427598b0 {
extern void* DAT_14307fad0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_21(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fad0;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427598b0

// @f4 0x1427598e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7ae6587ca2f2ac6677b89b6271cd5955> >::CachedErrorMessageImpl<<lambda_7ae6587ca2f2ac6677b89b6271cd5955> >   bsscripterrorlogger.h:159
namespace f4m_1427598f0 {
extern void* DAT_14307fa70[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_22(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fa70;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427598f0

// @f4 0x142759920
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7d3df9f885eea772d0b9a7fa8e04bd8a> >::CachedErrorMessageImpl<<lambda_7d3df9f885eea772d0b9a7fa8e04bd8a> >   bsscripterrorlogger.h:159
namespace f4m_142759930 {
extern void* DAT_14307f908[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_23(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f908;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759930

// @f4 0x142759960
// BSScript::Internal::CachedErrorMessageImpl<<lambda_82258dc9b4d751c75d44bcf0d3678d6d> >::CachedErrorMessageImpl<<lambda_82258dc9b4d751c75d44bcf0d3678d6d> >   bsscripterrorlogger.h:159
namespace f4m_142759970 {
extern void* DAT_14307fbc0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_24(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fbc0;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759970

// @f4 0x1427599a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_86ddea8a4e72be7b8eb04c3a7a1c175d> >::CachedErrorMessageImpl<<lambda_86ddea8a4e72be7b8eb04c3a7a1c175d> >   bsscripterrorlogger.h:159
namespace f4m_1427599b0 {
extern void* DAT_14307fa88[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_25(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fa88;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427599b0

// @f4 0x1427599e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_897dc3f8fa35add8003d4ec74ce26701> >::CachedErrorMessageImpl<<lambda_897dc3f8fa35add8003d4ec74ce26701> >   bsscripterrorlogger.h:159
namespace f4m_1427599f0 {
extern void* DAT_14307f950[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_26(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f950;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427599f0

// @f4 0x142759a20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_8e322d145299d90c86338d331f1312cf> >::CachedErrorMessageImpl<<lambda_8e322d145299d90c86338d331f1312cf> >   bsscripterrorlogger.h:159
namespace f4m_142759a30 {
extern void* DAT_14307fb90[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_27(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fb90;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759a30

// @f4 0x142759a60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9455d53f6ddf9bb6036f7e3b2c460dbe> >::CachedErrorMessageImpl<<lambda_9455d53f6ddf9bb6036f7e3b2c460dbe> >   bsscripterrorlogger.h:159
namespace f4m_142759a70 {
extern void* DAT_14307f848[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_28(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f848;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759a70

// @f4 0x142759aa0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9605dbb6caac1408269ee3684da356a9> >::CachedErrorMessageImpl<<lambda_9605dbb6caac1408269ee3684da356a9> >   bsscripterrorlogger.h:159
namespace f4m_142759ab0 {
extern void* DAT_14307f860[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_29(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f860;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759ab0

// @f4 0x142759ae0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9c72b51fbcbdda30778ba9cbbd1dab26> >::CachedErrorMessageImpl<<lambda_9c72b51fbcbdda30778ba9cbbd1dab26> >   bsscripterrorlogger.h:159
namespace f4m_142759af0 {
extern void* DAT_14307fb60[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_30(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fb60;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759af0

// @f4 0x142759b20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_be3baeb0cd288915edf499e42c95298d> >::CachedErrorMessageImpl<<lambda_be3baeb0cd288915edf499e42c95298d> >   bsscripterrorlogger.h:159
namespace f4m_142759b30 {
extern void* DAT_14307f980[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_31(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f980;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759b30

// @f4 0x142759b60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c87d990ee709e3868efa4bc47e3f910c> >::CachedErrorMessageImpl<<lambda_c87d990ee709e3868efa4bc47e3f910c> >   bsscripterrorlogger.h:159
namespace f4m_142759b70 {
extern void* DAT_14307f9f8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_32(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f9f8;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759b70

// @f4 0x142759ba0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_d269bb3ca57dbb686bb88e6fad76d718> >::CachedErrorMessageImpl<<lambda_d269bb3ca57dbb686bb88e6fad76d718> >   bsscripterrorlogger.h:159
namespace f4m_142759bb0 {
extern void* DAT_14307fb00[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_33(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fb00;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759bb0

// @f4 0x142759be0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_d3213256c0da41944ac2c7abd30007e5> >::CachedErrorMessageImpl<<lambda_d3213256c0da41944ac2c7abd30007e5> >   bsscripterrorlogger.h:159
namespace f4m_142759bf0 {
extern void* DAT_14307fab8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_34(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fab8;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759bf0

// @f4 0x142759c20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ece9c0d99a1a8c11fc117563cae02c17> >::CachedErrorMessageImpl<<lambda_ece9c0d99a1a8c11fc117563cae02c17> >   bsscripterrorlogger.h:159
namespace f4m_142759c30 {
extern void* DAT_14307fb78[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_35(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fb78;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759c30

// @f4 0x142759c60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f8b52b4df4e95fdb8a0b9e38874d6165> >::CachedErrorMessageImpl<<lambda_f8b52b4df4e95fdb8a0b9e38874d6165> >   bsscripterrorlogger.h:159
namespace f4m_142759c70 {
extern void* DAT_14307f9e0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_36(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f9e0;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759c70

// @f4 0x142759ca0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_fb99de7700baf0f89fdf3217d5d971e0> >::CachedErrorMessageImpl<<lambda_fb99de7700baf0f89fdf3217d5d971e0> >   bsscripterrorlogger.h:159
namespace f4m_142759cb0 {
extern void* DAT_14307fba8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_37(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fba8;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759cb0

// @f4 0x142759d10
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSScript::Internal::SuspendedStack,256,0>,BSScript::Internal::SuspendedStack,128,0>::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<B   bstlocklessqueue.h:386
namespace f4m_142759d20 {
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    T* _p;
};
namespace BSScript {
class Stack;
namespace Internal {
class IFuncCallQuery;
struct SuspendedStack {
    BSTSmartPointer<Stack> pStack;
    BSTSmartPointer<IFuncCallQuery> pFuncCallQuery;
};
}  // namespace Internal
}  // namespace BSScript
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x142759d20
template <>
ObjQueueBase<
    PtrMultiProdCons<BSScript::Internal::SuspendedStack, 256, 0>,
    BSScript::Internal::SuspendedStack,
    128,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 128; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_142759d20

// @f4 0x14275a090
// BSScript::Internal::`anonymous namespace'::BuildReloadListFunctor::BuildReloadListFunctor   bsscriptinternalvirtualmachine.cpp:1285
namespace f4m_14275a0a0 {
uint64_t BSTObjectArenaScrapAllocBase_ctor(uint64_t);
uint64_t BSTObjectArenaScrapAlloc_Allocate(uint64_t, uint32_t);
uint64_t Internal_BuildReloadListFunctor_BuildChildReferenceMap(uint64_t);

extern unsigned char DAT_1438becc0[];

uint64_t Internal_BuildReloadListFunctor_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg4;
    BSTObjectArenaScrapAllocBase_ctor((arg1 + 0x18));
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0;
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = 6;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(0);
    const uint64_t callResult2 = BSTObjectArenaScrapAlloc_Allocate(arg1 + 0x18, 0x80);
    *reinterpret_cast<uint32_t*>(callResult2 + 0x68) = 0;
    *reinterpret_cast<uint64_t*>(callResult2 + 0x30) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = callResult2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x44) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4c) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x60) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = reinterpret_cast<uintptr_t>(DAT_1438becc0);
    Internal_BuildReloadListFunctor_BuildChildReferenceMap(arg1);
    return arg1;
}
}   // namespace f4m_14275a0a0

// @f4 0x14275a200
// BSScript::Internal::`anonymous namespace'::DeadlockedStacksCollectionFunctor::DeadlockedStacksCollectionFunctor   bsscriptinternalvirtualmachine.cpp:1108
namespace f4m_14275a210 {
// Internal_DeadlockedStacksCollectionFunctor_ctor: 43 bytes.
// Constructor: the initializer list stores the incoming pointer in
// the first field and constructs the middle block, whose own
// constructor clears its two pointer fields and its counter field;
// the body then constructs the trailing subobject at offset 0x20 by
// calling its constructor function. Neither class is in the shared
// headers yet, so only the layout this function touches is declared
// here.

struct TrailingSubobject
{
    char reserved[8];
};

void BSTArrayBase_ctor(TrailingSubobject* self) throw();

struct MiddleFields
{
    void* field8;
    void* field10;
    unsigned int field18;
    unsigned int padding1c;

    MiddleFields()
        : field8(0), field10(0), field18(0)
    {
    }
};

struct BlockWithTrailingSubobject
{
    void* storedPointer;
    MiddleFields middle;
    TrailingSubobject trailing;

    BlockWithTrailingSubobject(void* value);
};

BlockWithTrailingSubobject::BlockWithTrailingSubobject(void* value)
    : storedPointer(value), middle()
{
    BSTArrayBase_ctor(&trailing);
}
}   // namespace f4m_14275a210

// @f4 0x14275a5d0
// BSScript::Internal::VirtualMachine::PendingLatentReturn::PendingLatentReturn   bsscriptinternalvirtualmachine.h:888
namespace f4m_14275a5e0 {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows BSScript::Internal::VirtualMachine::PendingLatentReturn here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};

// src: modding community - lock and pointer pair is the per-item state of a thread-safe table entry
struct N {
    PairOfUInt32 lock;
    void* ptr;
    N() : lock() { lock.first = 0; ptr = nullptr; }
};

void BSScript_Variable_Assign(void* n, void* b);

struct VirtualMachine_PendingLatentReturn_ctor {
    int field0;
    int pad;
    N n;
    VirtualMachine_PendingLatentReturn_ctor(int a, void* b);
};

VirtualMachine_PendingLatentReturn_ctor::VirtualMachine_PendingLatentReturn_ctor(int a, void* b) : field0(a), n() {
    BSScript_Variable_Assign(&n.lock, b);
}
}   // namespace f4m_14275a5e0

// @f4 0x14275a660
// BSScript::Internal::VirtualMachine::QueuedUnbindRefs::QueuedUnbindRefs   bsscriptinternalvirtualmachine.h:951
namespace f4m_14275a670 {
struct Holder_14275a670 {
    void* object;    // 00
    uint32_t kind;   // 08
};
void BSScript_Object_IncRef(void* object);

// Copies the pointer with a reference (BSScript_Object_IncRef) and sets the kind to 1.
Holder_14275a670* VirtualMachine_QueuedUnbindRefs_ctor_2(Holder_14275a670* holder, void* const* object)
{
    holder->object = *object;
    if (*object) {
        BSScript_Object_IncRef(*object);
    }
    holder->kind = 1;
    return holder;
}
}   // namespace f4m_14275a670

// @f4 0x14275a690
// BSScript::Internal::VirtualMachine::QueuedUnbindRefs::QueuedUnbindRefs   bsscriptinternalvirtualmachine.h:952
namespace f4m_14275a6a0 {
struct Object_14275a6a0 {
    void* ref;       // 00
    uint32_t value;  // 08
};
void BSScript_Object_IncRef(void* ref);

// Constructs the object from a reference (added through BSScript_Object_IncRef) and a value.
Object_14275a6a0* VirtualMachine_QueuedUnbindRefs_ctor_3(Object_14275a6a0* object, void** ref, uint32_t value)
{
    object->ref = *ref;
    if (*ref) {
        BSScript_Object_IncRef(*ref);
    }
    object->value = value;
    return object;
}
}   // namespace f4m_14275a6a0

// @f4 0x14275a770
// BSScript::Internal::`anonymous namespace'::ScriptNode::ScriptNode   bsscriptinternalvirtualmachine.cpp:1210
namespace f4m_14275a780 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A string kept once in the engine's string table.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

namespace BSScript {
namespace Internal {
namespace  {
// One script in the tree of loaded scripts.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ScriptNode {
public:
    ScriptNode(BSFixedString& name);

    uint32_t state;
    BSFixedString name;
    BSTArray children;
};

// src: modding community (Buffout 4 PDB)
ScriptNode::ScriptNode(BSFixedString& name) : state(0), name(name)
{
}
}
}
}
}   // namespace f4m_14275a780

// @f4 0x14275a9e0
// BSScrapArray<BSScript::Internal::CodeTasklet *>::~BSScrapArray<BSScript::Internal::CodeTasklet *>
namespace f4m_14275a9f0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14275a9f0

// @f4 0x14275aa10
// BSScrapArray<BSScript::Internal::SuspendedStack>::~BSScrapArray<BSScript::Internal::SuspendedStack>
namespace f4m_14275aa20 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSScrapArray_dtor_2(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_14275aa20

// @f4 0x14275ac50
// BSTArray<BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<BSScript::Internal::`anonymous namesp   bstarray.inl:155
namespace f4m_14275ac60 {
void BSTSmartPointerIntrusiveRefCount_Release(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_dtor_10(int64_t *argument1)

{
  uint64_t *value1;
  uint64_t value2;
  
  value1 = (uint64_t *)*argument1;
  if (value1 != (uint64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSTSmartPointerIntrusiveRefCount_Release((uint64_t)(*value1));
        value1 = value1 + 1;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_14275ac60

// @f4 0x14275b7b0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<BSFixedString,
namespace f4m_14275b7c0 {
struct TriggerEnterEventSink;

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

// Ref-counted block; the count word sits at +0x0.
struct RefCountedBlock_14275b7c0
{
    volatile long value;
};

// Object holding the block pointer at +8.
struct BlockHolder_14275b7c0
{
    void* unk00;
    RefCountedBlock_14275b7c0* block;
};

void Internal_ScriptNode_dtor(RefCountedBlock_14275b7c0* object);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,TriggerEnterEventSink*,int);
void BSFixedString_dtor(void* field);

// Drops the held block, then destroys the string field the holder starts with.
void BSTScatterTableDefaultKVStorage_dtor_2(BlockHolder_14275b7c0* holder)
{
    {
        RefCountedBlock_14275b7c0* object = holder->block;
        if (object != nullptr && _InterlockedDecrement(&object->value) == 0)
        {
            Internal_ScriptNode_dtor(object);

            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState((uint64_t*)&DAT_1438cc980, &DAT_1438cce00);

            MemoryManager_Deallocate((uint64_t*)&DAT_1438cc980, (TriggerEnterEventSink*)object, false);
        }
    }

    BSFixedString_dtor(holder);
}
}   // namespace f4m_14275b7c0

// @f4 0x14275b820
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::Internal::EventRelay::TargetList,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPoi
namespace f4m_14275b830 {
extern "C" void BSTScatterTableBase_KillTable_7(void* self, void* fn, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTScatterTableKernel_NoOpFunctor_3();
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_141318db0 {
    volatile long refCount;
};

struct Cls_141318db0 {
    uint64_t unk00;
    RefCounted_141318db0* ref;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_3(Cls_141318db0* self)
{
    RefCounted_141318db0* rbx = self->ref;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            BSTScatterTableBase_KillTable_7(reinterpret_cast<uint8_t*>(rbx) + 0x10, reinterpret_cast<void*>(&BSTScatterTableKernel_NoOpFunctor_3), true);
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
        }
    }
    BSFixedString_dtor(self);
}
}   // namespace f4m_14275b830

// @f4 0x14275b910
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<unsigned __int64,BSTSmartPointer<B
namespace f4m_14275b920 {
extern int DAT_1438cce00; extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* state);
void BSTScatterTableBase_KillTable(void* p, void (*fn)(), bool flag); void BSTScatterTableKernel_NoOpFunctor();
struct SharedBlock_14275b920 { volatile long refCount; uint32_t pad; uint64_t pad2; char data[1]; };
struct SharedHolder_14275b920 { void* owner; SharedBlock_14275b920* block; void Release(); };
void SharedHolder_14275b920::Release() { SharedBlock_14275b920* b = block; if (b && _InterlockedDecrement(&b->refCount) == 0) { BSTScatterTableBase_KillTable(b->data, &BSTScatterTableKernel_NoOpFunctor, true); if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00); ((MemoryManager*)DAT_1438cc980)->Deallocate(b, false); } }
}   // namespace f4m_14275b920

// @f4 0x14275ba90
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFix   bstscattertable.h:73
namespace f4m_14275baa0 {
extern "C" void Internal_ScriptNode_dtor(void* object);
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);
extern "C" void MemoryManager_Deallocate(void* manager, void* object, bool unk);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

// The engine's fixed string, used as the base class.  src: modding community (BSFixedString)
class BSFixedString
{
public:
    ~BSFixedString();

    void* m_pData;  // 0x00
};

// A reference-counted object.  src: reasoned name
struct RefObject
{
    volatile long m_uRefCount;  // 0x00
};

// The object being destroyed.  src: reasoned name
struct Derived : BSFixedString
{
    RefObject* m_pRef;   // 0x08
    uint64_t m_uField10; // 0x10
};

// src: reasoned name — releases the stored reference and the base string.
void BSTScatterTableEntry_dtor_3(Derived* self)
{
    RefObject* ref = self->m_pRef;
    self->m_uField10 = 0;

    if (ref)
    {
        if (_InterlockedDecrement(&ref->m_uRefCount) == 0)
        {
            Internal_ScriptNode_dtor(ref);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, ref, false);
        }
    }

    ((BSFixedString*)self)->~BSFixedString();
}
}   // namespace f4m_14275baa0

// @f4 0x14275bb90
// BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned __int64,BSTSmart   bstscattertable.h:73
namespace f4m_14275bba0 {
// Releases a reference to a shared hash map block and frees it when the last reference goes away.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct SharedMap_14275bba0;

typedef void (*SharedMapVisitor)(void* entry, void* value);

void BSTScatterTableKernel_NoOpFunctor(void* entry, void* value);
void BSTScatterTableBase_KillTable(SharedMap_14275bba0* map, SharedMapVisitor visitor, bool freeEntries);

struct SharedMap_14275bba0 {
    uint64_t unk00;
};

struct SharedMapBlock_14275bba0 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    SharedMap_14275bba0 map;
};

struct SharedMapHandle_14275bba0 {
    uint64_t unk00;
    SharedMapBlock_14275bba0* block;
    uint64_t cursor;
};

void BSTScatterTableEntry_dtor(SharedMapHandle_14275bba0* handle)
{
    SharedMapBlock_14275bba0* block = handle->block;
    handle->cursor = 0;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        BSTScatterTableBase_KillTable(&block->map, BSTScatterTableKernel_NoOpFunctor, true);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(block, false);
    }
}
}   // namespace f4m_14275bba0

// @f4 0x14275bf00
// BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_14275bf10 {
struct FUN_14275bf10_Object {
    volatile long refCount;
    uint8_t reserved[0xc];
    uint8_t member[1];
};

struct FUN_14275bf10_Pointer {
    FUN_14275bf10_Object* object;
};

void BSTScatterTableKernel_NoOpFunctor();
void BSTScatterTableBase_KillTable(void* member, void (*callback)(), bool flag);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Drops a reference; at zero runs the member cleanup and frees the object through the pool.
void BSTSmartPointer_dtor(FUN_14275bf10_Pointer* pointer)
{
    FUN_14275bf10_Object* object = pointer->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        BSTScatterTableBase_KillTable(object->member, BSTScatterTableKernel_NoOpFunctor, true);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
}
}   // namespace f4m_14275bf10

// @f4 0x14275bf60
// BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusive   bstsmartpointer.h:165
namespace f4m_14275bf70 {
// A reference-counted payload; the count occupies the first word.
struct RefCounted {
    long refCount;
};

// A counted handle holding a pointer to the payload at offset zero.
struct CountedHandle {
    RefCounted* ptr;
};

extern "C" {
void Internal_ScriptNode_dtor(void* obj);
void MemoryManager_UpdateInitState(void* registry, int* state);
void MemoryManager_Deallocate(void* registry, void* obj, int flags);
extern int DAT_1438cce00;
extern int DAT_1438cc980;
}

extern "C" void BSTSmartPointer_dtor_2(CountedHandle* handle)
{
    RefCounted* obj = handle->ptr;
    if (!obj)
        return;
    if (_InterlockedDecrement(&obj->refCount) != 0)
        return;

    Internal_ScriptNode_dtor(obj);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, obj, 0);
}
}   // namespace f4m_14275bf70

// @f4 0x14275bfc0
// BSTSmartPointer<BSScript::Internal::EventRelay::TargetList,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSScript::Internal::EventRelay::TargetList,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_14275bfd0 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_5[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_7(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_3(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    BSTScatterTableBase_KillTable_7(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_5, true);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_14275bfd0

// @f4 0x14275c040
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0333d0192dcba271222b8a769ecf64ba> >::~CachedErrorMessageImpl<<lambda_0333d0192dcba271222b8a769ecf64ba> >
namespace f4m_14275c050 {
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
}   // namespace f4m_14275c050

// @f4 0x14275c060
// BSScript::Internal::CachedErrorMessageImpl<<lambda_03937cd3aeb16f62e8fdf01fb07b776b> >::~CachedErrorMessageImpl<<lambda_03937cd3aeb16f62e8fdf01fb07b776b> >
namespace f4m_14275c070 {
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
}   // namespace f4m_14275c070

// @f4 0x14275c080
// BSScript::Internal::CachedErrorMessageImpl<<lambda_09405778e6c90dfad4217962044524a7> >::~CachedErrorMessageImpl<<lambda_09405778e6c90dfad4217962044524a7> >
namespace f4m_14275c090 {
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
}   // namespace f4m_14275c090

// @f4 0x14275c0a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_196222729b99521a093bbc916f34a3bb> >::~CachedErrorMessageImpl<<lambda_196222729b99521a093bbc916f34a3bb> >
namespace f4m_14275c0b0 {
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
}   // namespace f4m_14275c0b0

// @f4 0x14275c0c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_199e09d3489a851ba35b83a2b5a4c78a> >::~CachedErrorMessageImpl<<lambda_199e09d3489a851ba35b83a2b5a4c78a> >
namespace f4m_14275c0d0 {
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
}   // namespace f4m_14275c0d0

// @f4 0x14275c0e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1bea699fc0d60f626a403b1b5966905d> >::~CachedErrorMessageImpl<<lambda_1bea699fc0d60f626a403b1b5966905d> >
namespace f4m_14275c0f0 {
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
}   // namespace f4m_14275c0f0

// @f4 0x14275c100
// BSScript::Internal::CachedErrorMessageImpl<<lambda_305d2cc57e463c54eb8f5e94ed3475d0> >::~CachedErrorMessageImpl<<lambda_305d2cc57e463c54eb8f5e94ed3475d0> >
namespace f4m_14275c110 {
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
}   // namespace f4m_14275c110

// @f4 0x14275c120
// BSScript::Internal::CachedErrorMessageImpl<<lambda_313bb6085fdf73625826a32c5e4089ed> >::~CachedErrorMessageImpl<<lambda_313bb6085fdf73625826a32c5e4089ed> >
namespace f4m_14275c130 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_8();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_8()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c130

// @f4 0x14275c140
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3176f3e95b60e72406f3519039d44854> >::~CachedErrorMessageImpl<<lambda_3176f3e95b60e72406f3519039d44854> >
namespace f4m_14275c150 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_9();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_9()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c150

// @f4 0x14275c160
// BSScript::Internal::CachedErrorMessageImpl<<lambda_37f8c67697c25dce77618cdd8cacf708> >::~CachedErrorMessageImpl<<lambda_37f8c67697c25dce77618cdd8cacf708> >
namespace f4m_14275c170 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_10();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_10()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c170

// @f4 0x14275c180
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3a56500349bdb6ec53fce93c8a277463> >::~CachedErrorMessageImpl<<lambda_3a56500349bdb6ec53fce93c8a277463> >
namespace f4m_14275c190 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_11();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_11()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c190

// @f4 0x14275c1a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_42ad8da096f4da23888a88ab6daca7dd> >::~CachedErrorMessageImpl<<lambda_42ad8da096f4da23888a88ab6daca7dd> >
namespace f4m_14275c1b0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_12();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_12()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c1b0

// @f4 0x14275c1c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_48fecc7c9fa931e834800d15848059e6> >::~CachedErrorMessageImpl<<lambda_48fecc7c9fa931e834800d15848059e6> >
namespace f4m_14275c1d0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_13();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_13()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c1d0

// @f4 0x14275c1e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_523ce1a6935cc369bb2a3e6e41db82ae> >::~CachedErrorMessageImpl<<lambda_523ce1a6935cc369bb2a3e6e41db82ae> >
namespace f4m_14275c1f0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_14();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_14()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c1f0

// @f4 0x14275c200
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5b5da570a496ebbb819cf0ff8b472897> >::~CachedErrorMessageImpl<<lambda_5b5da570a496ebbb819cf0ff8b472897> >
namespace f4m_14275c210 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_15();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_15()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c210

// @f4 0x14275c220
// BSScript::Internal::CachedErrorMessageImpl<<lambda_60beb8b81486c23f3295230a7cd21fc8> >::~CachedErrorMessageImpl<<lambda_60beb8b81486c23f3295230a7cd21fc8> >
namespace f4m_14275c230 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_16();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_16()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c230

// @f4 0x14275c240
// BSScript::Internal::CachedErrorMessageImpl<<lambda_616ebea3a9b57e86466dea270db48a56> >::~CachedErrorMessageImpl<<lambda_616ebea3a9b57e86466dea270db48a56> >
namespace f4m_14275c250 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_17();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_17()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c250

// @f4 0x14275c260
// BSScript::Internal::CachedErrorMessageImpl<<lambda_65ce5eb2fd29efd6f24701dd6e9e314a> >::~CachedErrorMessageImpl<<lambda_65ce5eb2fd29efd6f24701dd6e9e314a> >
namespace f4m_14275c270 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_18();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_18()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c270

// @f4 0x14275c280
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6c614d2155dc079018c9aef55ce7213b> >::~CachedErrorMessageImpl<<lambda_6c614d2155dc079018c9aef55ce7213b> >
namespace f4m_14275c290 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_19();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_19()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c290

// @f4 0x14275c2a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6f50e4aec7eea5303f28c19f17448291> >::~CachedErrorMessageImpl<<lambda_6f50e4aec7eea5303f28c19f17448291> >
namespace f4m_14275c2b0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_20();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_20()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c2b0

// @f4 0x14275c2c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_727d175a0b87166e976c6a169bb24f55> >::~CachedErrorMessageImpl<<lambda_727d175a0b87166e976c6a169bb24f55> >
namespace f4m_14275c2d0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_21();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_21()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c2d0

// @f4 0x14275c2e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7aa398cdaccc55373dffd32cf1008a9e> >::~CachedErrorMessageImpl<<lambda_7aa398cdaccc55373dffd32cf1008a9e> >
namespace f4m_14275c2f0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_22();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_22()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c2f0

// @f4 0x14275c300
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7ae6587ca2f2ac6677b89b6271cd5955> >::~CachedErrorMessageImpl<<lambda_7ae6587ca2f2ac6677b89b6271cd5955> >
namespace f4m_14275c310 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_23();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_23()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c310

// @f4 0x14275c320
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7d3df9f885eea772d0b9a7fa8e04bd8a> >::~CachedErrorMessageImpl<<lambda_7d3df9f885eea772d0b9a7fa8e04bd8a> >
namespace f4m_14275c330 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_24();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_24()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c330

// @f4 0x14275c340
// BSScript::Internal::CachedErrorMessageImpl<<lambda_82258dc9b4d751c75d44bcf0d3678d6d> >::~CachedErrorMessageImpl<<lambda_82258dc9b4d751c75d44bcf0d3678d6d> >
namespace f4m_14275c350 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_25();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_25()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c350

// @f4 0x14275c360
// BSScript::Internal::CachedErrorMessageImpl<<lambda_86ddea8a4e72be7b8eb04c3a7a1c175d> >::~CachedErrorMessageImpl<<lambda_86ddea8a4e72be7b8eb04c3a7a1c175d> >
namespace f4m_14275c370 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_26();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_26()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c370

// @f4 0x14275c380
// BSScript::Internal::CachedErrorMessageImpl<<lambda_897dc3f8fa35add8003d4ec74ce26701> >::~CachedErrorMessageImpl<<lambda_897dc3f8fa35add8003d4ec74ce26701> >
namespace f4m_14275c390 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_27();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_27()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c390

// @f4 0x14275c3a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_8e322d145299d90c86338d331f1312cf> >::~CachedErrorMessageImpl<<lambda_8e322d145299d90c86338d331f1312cf> >
namespace f4m_14275c3b0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_28();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_28()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c3b0

// @f4 0x14275c3c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9455d53f6ddf9bb6036f7e3b2c460dbe> >::~CachedErrorMessageImpl<<lambda_9455d53f6ddf9bb6036f7e3b2c460dbe> >
namespace f4m_14275c3d0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_29();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_29()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c3d0

// @f4 0x14275c3e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9605dbb6caac1408269ee3684da356a9> >::~CachedErrorMessageImpl<<lambda_9605dbb6caac1408269ee3684da356a9> >
namespace f4m_14275c3f0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_30();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_30()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c3f0

// @f4 0x14275c400
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9c72b51fbcbdda30778ba9cbbd1dab26> >::~CachedErrorMessageImpl<<lambda_9c72b51fbcbdda30778ba9cbbd1dab26> >
namespace f4m_14275c410 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_31();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_31()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c410

// @f4 0x14275c420
// BSScript::Internal::CachedErrorMessageImpl<<lambda_be3baeb0cd288915edf499e42c95298d> >::~CachedErrorMessageImpl<<lambda_be3baeb0cd288915edf499e42c95298d> >
namespace f4m_14275c430 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_32();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_32()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c430

// @f4 0x14275c440
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c87d990ee709e3868efa4bc47e3f910c> >::~CachedErrorMessageImpl<<lambda_c87d990ee709e3868efa4bc47e3f910c> >
namespace f4m_14275c450 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_33();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_33()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c450

// @f4 0x14275c460
// BSScript::Internal::CachedErrorMessageImpl<<lambda_d269bb3ca57dbb686bb88e6fad76d718> >::~CachedErrorMessageImpl<<lambda_d269bb3ca57dbb686bb88e6fad76d718> >
namespace f4m_14275c470 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_34();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_34()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c470

// @f4 0x14275c480
// BSScript::Internal::CachedErrorMessageImpl<<lambda_d3213256c0da41944ac2c7abd30007e5> >::~CachedErrorMessageImpl<<lambda_d3213256c0da41944ac2c7abd30007e5> >
namespace f4m_14275c490 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_35();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_35()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c490

// @f4 0x14275c4a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ece9c0d99a1a8c11fc117563cae02c17> >::~CachedErrorMessageImpl<<lambda_ece9c0d99a1a8c11fc117563cae02c17> >
namespace f4m_14275c4b0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_36();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_36()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c4b0

// @f4 0x14275c4c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f8b52b4df4e95fdb8a0b9e38874d6165> >::~CachedErrorMessageImpl<<lambda_f8b52b4df4e95fdb8a0b9e38874d6165> >
namespace f4m_14275c4d0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_37();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_37()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c4d0

// @f4 0x14275c4e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_fb99de7700baf0f89fdf3217d5d971e0> >::~CachedErrorMessageImpl<<lambda_fb99de7700baf0f89fdf3217d5d971e0> >
namespace f4m_14275c4f0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_38();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_38()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14275c4f0

// @f4 0x14275c660
// BSScript::Internal::`anonymous namespace'::BuildReloadListFunctor::~BuildReloadListFunctor
namespace f4m_14275c670 {
struct Object_14275c670 {
    char pad00[0x18];
    char list[0x28];   // 18
    char table[1];     // 40
};
void BSTScatterTableKernel_NoOpFunctor_6();
void BSTScatterTableBase_KillTable_5(void* table, void (*visitor)(), bool flag);
void BSTBTreePolicy_dtor_3(void* list);

// Visits the table at +0x40 with BSTScatterTableKernel_NoOpFunctor_6, then runs BSTBTreePolicy_dtor_3 on the list at +0x18.
void Internal_BuildReloadListFunctor_dtor(Object_14275c670* object)
{
    BSTScatterTableBase_KillTable_5(object->table, BSTScatterTableKernel_NoOpFunctor_6, true);
    BSTBTreePolicy_dtor_3(object->list);
}
}   // namespace f4m_14275c670

// @f4 0x14275c700
// BSScript::Internal::`anonymous namespace'::DeadlockedStacksCollectionFunctor::~DeadlockedStacksCollectionFunctor
namespace f4m_14275c710 {
struct FUN_14275c710_Other
{
    uint8_t data[8];
};
struct FUN_14275c710_Part
{
    uint8_t             data[0x18];
    FUN_14275c710_Other other; // +0x18
};
void BSTArray_Clear(FUN_14275c710_Part* part, bool flag);
void BSTArrayBase_dtor(FUN_14275c710_Other* other);

// Reasoned: shuts down the part (0x08) and then the other part (0x20).
struct FUN_14275c710_Object
{
    void Internal_DeadlockedStacksCollectionFunctor_dtor();

    uint64_t            unk00;
    FUN_14275c710_Part  part;  // 0x08
};

void FUN_14275c710_Object::Internal_DeadlockedStacksCollectionFunctor_dtor()
{
    FUN_14275c710_Part* p = &part;
    BSTArray_Clear(p, true);
    BSTArrayBase_dtor(&p->other);
}
}   // namespace f4m_14275c710

// @f4 0x14275cea0
// BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::operator=   bstscattertable.h:75
namespace f4m_14275ceb0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void BSTSmartPointer_op_assign_4(uint64_t* destination, uint64_t* source);

Object* BSTScatterTableEntry_op_assign_3(Object* object, Object* source)
{
    object->unknown000 = source->unknown000;
    BSTSmartPointer_op_assign_4(&object->unknown008, &source->unknown008);
    object->unknown010 = source->unknown010;
    return object;
}
}   // namespace f4m_14275ceb0

// @f4 0x14275d0d0
// BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_14275d0e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t BSTScatterTableKernel_NoOpFunctor;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_op_assign_4(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable(previous->payload, &BSTScatterTableKernel_NoOpFunctor, true);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_14275d0e0

// @f4 0x14275d230
// BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_14275d240 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void Internal_ScriptNode_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_op_assign_6(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            Internal_ScriptNode_dtor(previous);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_14275d240

// @f4 0x14275de10
// BSTScrapSet<unsigned __int64>::SetForEachConstShimFunctor<<lambda_51394d9e3e32395b04d882f0fd98b26c> >::operator()   bstscrapset.h:125
namespace f4m_14275de20 {
struct Object;
struct Arg1;
struct Type2_0;
struct Type3_0;
class Type4_98;

struct Object
{
	Type2_0* p0;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Type2_0
{
	Type3_0* p0;
};

struct Type3_0
{
	char pad00[0x98];
	Type4_98* p98;
};

class Type4_98
{

public:
	virtual void V0();
	virtual void V1(unsigned __int64);
};



unsigned int BSTScrapSet_SetForEachConstShimFunctor_op_call(Object* apThis, Arg1* apArg1)
{
	apThis->p0->p0->p98->V1(apArg1->u0);
	return 1;
}
}   // namespace f4m_14275de20

// @f4 0x14275de40
// BSTSetBase<BSTSetTraits<BSFixedString,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachShimFunctor<BSScript::Internal::`anonymous namespace'::BuildReloadListFunctor>::operat   bstset.h:136
namespace f4m_14275de50 {
void Internal_BuildReloadListFunctor_ProcessType(void* target);

int32_t BSTSetBase_SetForEachShimFunctor_op_call(void** owner)
{
    Internal_BuildReloadListFunctor_ProcessType(*owner);
    return true;
}
}   // namespace f4m_14275de50

// @f4 0x14275df40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHash   bstscattertable.h:137
namespace f4m_14275df50 {
void BSTSmartPointer_op_assign_4(void*, void*);

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_op_call_3(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmartPointer_op_assign_4(*(void**)apArg1, apArg3);
    return true;
}
}   // namespace f4m_14275df50

// @f4 0x14275e1a0
// BSScript::Internal::`anonymous namespace'::BuildReloadListFunctor::operator()   bsscriptinternalvirtualmachine.cpp:1294
namespace f4m_14275e1b0 {
void Internal_BuildReloadListFunctor_ProcessType();

int Internal_BuildReloadListFunctor_op_call()
{
    Internal_BuildReloadListFunctor_ProcessType();
    return 1;
}
}   // namespace f4m_14275e1b0

// @f4 0x14275e1c0
// BSScript::Internal::`anonymous namespace'::CollectObjectTypesFunctor::operator()   bsscriptinternalvirtualmachine.cpp:1088
namespace f4m_14275e1d0 {
uint64_t BSFixedString_op_assign(uint64_t, uint64_t, uint64_t, uint32_t);

uint32_t Internal_CollectObjectTypesFunctor_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
    BSFixedString_op_assign(value3 + (static_cast<uint64_t>(value2) * 8), arg2, value3, value2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) + 1);
    return 1;
}
}   // namespace f4m_14275e1d0

// @f4 0x14275e1f0
// BSScript::Internal::`anonymous namespace'::DeadlockedStacksCollectionFunctor::operator()   bsscriptinternalvirtualmachine.cpp:1115
namespace f4m_14275e200 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* get() const { return pObject; }

    T* pObject;
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& arItem);
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::Stack: its state at 0x68, its id at 0x80)
    class Stack
    {
    public:
        char cData00[0x68];
        uint32_t uiState;            // 0x68
        char cData6C[0x80 - 0x6c];
        uint32_t uiStackID;          // 0x80
    };

    namespace Internal
    {
        class IFuncCallQuery;

        // src: PC_PDB_2019 (SuspendedStack, 16 bytes)
        struct SuspendedStack
        {
            BSTSmartPointer<Stack> pStack;                    // 0x00
            BSTSmartPointer<IFuncCallQuery> pFuncCallQuery;   // 0x08
        };

        // src: reasoned (a B-tree set of stack IDs: 8 keys and 9 children per node)
        class StackIDSet
        {
        public:
            struct Node
            {
                uint32_t Keys[8];        // 0x00
                Node* Children[9];       // 0x20
                uint32_t uiCount;        // 0x68
            };

            bool Contains(uint32_t auiKey) const
            {
                for (const Node* pNode = pRoot; pNode; )
                {
                    const uint32_t uiCount = pNode->uiCount;
                    uint32_t uiLow = 0;
                    uint32_t uiHigh = uiCount;
                    while (uiLow < uiHigh)
                    {
                        const uint32_t uiMiddle = (uiLow + uiHigh) >> 1;
                        if (auiKey <= pNode->Keys[uiMiddle])
                            uiHigh = uiMiddle;
                        else
                            uiLow = uiMiddle + 1;
                    }
                    if (uiHigh < uiCount && pNode->Keys[uiHigh] == auiKey)
                        return true;
                    pNode = pNode->Children[uiHigh];
                }
                return false;
            }

            char cSetData[0x10];
            Node* pRoot;                 // 0x10
        };
        namespace
        {
            // Collects the suspended stacks that are in the set and still running (and marks them for removal).
            // src: PC_PDB_2019 (anonymous DeadlockedStacksCollectionFunctor)
            class DeadlockedStacksCollectionFunctor
            {
            public:
                BSContainer::ForEachResult operator()(const SuspendedStack& akCurStack, bool& arbRemove);

                const StackIDSet* pWaiting;                                  // 0x00
                BSTArray<SuspendedStack, BSScrapArrayAllocator> Deadlocked;  // 0x08
            };

            // src: PC_PDB_2019 0x14275e200
            BSContainer::ForEachResult DeadlockedStacksCollectionFunctor::operator()(const SuspendedStack& akCurStack, bool& arbRemove)
            {
                const Stack* pStack = akCurStack.pStack.get();
                arbRemove = pStack && pWaiting->Contains(pStack->uiStackID) && pStack->uiState != 0;
                if (arbRemove)
                    Deadlocked.Add(akCurStack);
                return BSContainer::kContinue;
            }
        }
    }
}
}   // namespace f4m_14275e200

// @f4 0x14275e2c0
// BSScript::Internal::`anonymous namespace'::DumpEmptyWaitingCallsFunctor::operator()   bsscriptinternalvirtualmachine.cpp:104
namespace f4m_14275e2d0 {
struct LoadedAsset
{
    uint32_t State() const
    {
        return ReadField(0x58);
    }

    uint32_t Id() const
    {
        return ReadField(0x80);
    }

private:
    uint32_t ReadField(size_t offset) const
    {
        const uint8_t* base = reinterpret_cast<const uint8_t*>(this);
        return *reinterpret_cast<const uint32_t*>(base + offset);
    }
};

struct SourceStream;
struct AssetContext;
struct AssetIdTable;

struct AssetEvent
{
    uint32_t kind;
    LoadedAsset* asset;
    SourceStream* stream;
};

struct AssetVisitor
{
    AssetIdTable* visited;
    AssetContext* context;

    int Internal_DumpEmptyWaitingCallsFunctor_op_call(const AssetEvent& event);
};

void BSTBTreePolicy_SetAtImpl(AssetIdTable* table, const uint32_t& key, const uint32_t& value);
void BSScript_Stack_DumpDebugInfo(LoadedAsset* asset, SourceStream* const& stream, AssetContext* context);

int AssetVisitor::Internal_DumpEmptyWaitingCallsFunctor_op_call(const AssetEvent& event)
{
    if (event.kind == 1 && event.asset->State() == 0)
    {
        const uint32_t id = event.asset->Id();
        BSTBTreePolicy_SetAtImpl(visited, id, id);
        BSScript_Stack_DumpDebugInfo(event.asset, event.stream, context);
    }
    return 1;
}
}   // namespace f4m_14275e2d0

// @f4 0x14275e320
// BSScript::Internal::`anonymous namespace'::DumpEmptyWaitingCallsFunctor::operator()   bsscriptinternalvirtualmachine.cpp:120
namespace f4m_14275e330 {
uint64_t BSTBTreePolicy_SetAtImpl(uint64_t, uint64_t, uint64_t);
uint64_t BSScript_Stack_DumpDebugInfo(uint64_t, uint64_t, uint64_t);

uint32_t Internal_DumpEmptyWaitingCallsFunctor_op_call_2(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x58);
    if (value2 != 0) {
        return 1;
    }
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value1 + 0x80);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = value3;
    BSTBTreePolicy_SetAtImpl(value4, reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg2);
    BSScript_Stack_DumpDebugInfo(value8, arg2 + 0x8, value7);
    return 1;
}
}   // namespace f4m_14275e330

// @f4 0x14275e380
// BSScript::Internal::`anonymous namespace'::DumpRunningStacksFunctor::operator()   bsscriptinternalvirtualmachine.cpp:153
namespace f4m_14275e390 {
namespace BSContainer
{
enum ForEachResult
{
	kStop = 0,
	kContinue = 1
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
	T* pPtr;
};

namespace BSScript
{
class ErrorLogger;

class Stack
{
public:
	void DumpDebugInfo(ErrorLogger& arLogger) const; // src: PC_PDB_2019
};

// A B-tree of keys: every node holds up to eight sorted keys and one more child than keys.
// src: reasoned (the engine's BSTBTreePolicy, of which only the search is modelled here)
template <class Key>
class BSTBTree
{
public:
	struct Node
	{
		Key keys[8];
		Node* children[9];
		unsigned int uiCount;
	};

	struct NoOpFunctor
	{
		void operator()(const Key&) const {}
	};

	// Walks down from apNode: a binary search for the first key that is not below arKey, then either a hit
	// (the functor gets the stored key) or the child at that position.
	// src: PC_PDB_2019 (BSTBTreePolicy::Search<NoOpFunctor>; its kept copy for unsigned int keys is 0x14022a780)
	template <class Functor>
	static bool Search(const Node* apNode, const Key& arKey, Functor& arFunctor)
	{
		do
		{
			const unsigned int uiCount = apNode->uiCount;
			unsigned int uiLow = 0;
			unsigned int uiHigh = uiCount;
			while (uiLow < uiHigh)
			{
				const unsigned int uiMid = (uiLow + uiHigh) >> 1;
				if (arKey <= apNode->keys[uiMid])
				{
					uiHigh = uiMid;
				}
				else
				{
					uiLow = uiMid + 1;
				}
			}
			if (uiHigh < uiCount && apNode->keys[uiHigh] == arKey)
			{
				arFunctor(apNode->keys[uiHigh]);
				return true;
			}
			apNode = apNode->children[uiHigh];
		} while (apNode);
		return false;
	}

	char pad[0x10];
	Node* m_pRoot;

	// src: reasoned
	bool Contains(const Key& arKey) const
	{
		NoOpFunctor kFunctor;
		if (!m_pRoot)
		{
			return false;
		}
		return Search(m_pRoot, arKey, kFunctor);
	}
};

namespace Internal
{
namespace
{
// Dumps every stack that is not in the set of stacks already dumped.
class DumpRunningStacksFunctor
{
public:
	const BSTBTree<unsigned int>* pDumpedStacks; // src: reasoned
	ErrorLogger* pLogger;                        // src: reasoned

	BSContainer::ForEachResult operator()(
		unsigned int auiStackID,
		const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& akStack);
};

// src: PC_PDB_2019 0x14275e390
BSContainer::ForEachResult DumpRunningStacksFunctor::operator()(
	unsigned int auiStackID,
	const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& akStack)
{
	if (!pDumpedStacks->Contains(auiStackID))
	{
		akStack.pPtr->DumpDebugInfo(*pLogger);
	}
	return BSContainer::kContinue;
}
}
}
}
}   // namespace f4m_14275e390

// @f4 0x14275e430
// BSScript::Internal::`anonymous namespace'::PreSaveFunctor::operator()   bsscriptinternalvirtualmachine.cpp:371
namespace f4m_14275e440 {
uint64_t Internal_IFuncCallQuery_PreSave(uint64_t, uint64_t);

uint32_t Internal_PreSaveFunctor_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    Internal_IFuncCallQuery_PreSave(value1, value2);
    return 1;
}
}   // namespace f4m_14275e440

// @f4 0x14275e460
// BSScript::Internal::`anonymous namespace'::PreSaveFunctor::operator()   bsscriptinternalvirtualmachine.cpp:380
namespace f4m_14275e470 {
struct Source_14275e470 {
    char pad00[8];
    void* target;  // 08
};
void Internal_IFuncCallQuery_PreSave(void* target, void* value);

// Runs Internal_IFuncCallQuery_PreSave on the source's target at +8 (if any); answers 1.
uint32_t Internal_PreSaveFunctor_op_call_2(void** value, Source_14275e470* source)
{
    void* target = source->target;
    if (target) {
        Internal_IFuncCallQuery_PreSave(target, *value);
    }
    return 1;
}
}   // namespace f4m_14275e470

// @f4 0x14275e490
// BSScript::Internal::`anonymous namespace'::PreSaveFunctor::operator()   bsscriptinternalvirtualmachine.cpp:344
namespace f4m_14275e4a0 {
uint64_t BSScript_Array_PreSave(uint64_t, uint64_t);

uint32_t Internal_PreSaveFunctor_op_call_3(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x18) + 1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value2 == 0) {
        return 1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    BSScript_Array_PreSave(value2, value3);
    return 1;
}
}   // namespace f4m_14275e4a0

// @f4 0x14275e4c0
// BSScript::Internal::`anonymous namespace'::PreSaveFunctor::operator()   bsscriptinternalvirtualmachine.cpp:309
namespace f4m_14275e4d0 {
uint64_t BSScript_Object_PreSave(uint64_t, uint64_t);

uint32_t Internal_PreSaveFunctor_op_call_4(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    BSScript_Object_PreSave(value1, value2);
    return 1;
}
}   // namespace f4m_14275e4d0

// @f4 0x14275e4f0
// BSScript::Internal::`anonymous namespace'::PreSaveFunctor::operator()   bsscriptinternalvirtualmachine.cpp:328
namespace f4m_14275e500 {
uint64_t BSScript_Struct_PreSave(uint64_t, uint64_t);

uint32_t Internal_PreSaveFunctor_op_call_5(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x14) + 1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value2 == 0) {
        return 1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    BSScript_Struct_PreSave(value2, value3);
    return 1;
}
}   // namespace f4m_14275e500

// @f4 0x14275e520
// BSScript::Internal::`anonymous namespace'::PreSaveFunctor::operator()   bsscriptinternalvirtualmachine.cpp:265
namespace f4m_14275e530 {
uint64_t BSScript_Object_PreSave(uint64_t, uint64_t);

uint32_t Internal_PreSaveFunctor_op_call_6(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) + 1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    if ((value2 & 0xfffffffffffffffeULL) == 0) {
        return 1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    BSScript_Object_PreSave((value2 & 0xfffffffffffffffeULL), value3);
    return 1;
}
}   // namespace f4m_14275e530

// @f4 0x14275e550
// BSScript::Internal::`anonymous namespace'::PreSaveFunctor::operator()   bsscriptinternalvirtualmachine.cpp:361
namespace f4m_14275e560 {
struct Context_14275e560 {
    void* first;   // 00
    void* second;  // 08
};
void BSScript_Stack_PreSave(void* target, void* first, void* second);

// Runs BSScript_Stack_PreSave on the target the third argument holds (if any); answers 1.
uint32_t Internal_PreSaveFunctor_op_call_7(Context_14275e560* context, void* unused, void** target)
{
    void* object = *target;
    if (object) {
        BSScript_Stack_PreSave(object, context->first, context->second);
    }
    return 1;
}
}   // namespace f4m_14275e560

// @f4 0x14275e580
// BSScript::Internal::`anonymous namespace'::PreSaveFunctor::operator()   bsscriptinternalvirtualmachine.cpp:282
namespace f4m_14275e590 {
namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 1  // src: reasoned name
    };
}

namespace BSScript
{
    class IVMSaveLoadInterface;

    class Object
    {
    public:
        void PreSave(IVMSaveLoadInterface& saveLoad) const;
    };

    namespace Internal
    {
        class AttachedScript
        {
        public:
            const Object* operator->() const
            {
                return reinterpret_cast<const Object*>(taggedObject & ~uintptr_t(1));
            }

            operator bool() const { return operator->() != nullptr; }

        private:
            uintptr_t taggedObject;  // src: reasoned name
        };
    }
}

template <class T>
class BSTSmallSharedArray
{
public:
    unsigned int uiSize;
    union
    {
        T* pExternalStorage;
        T InternalStorage;
    };
};

namespace BSScript
{
    namespace Internal
    {
        namespace
        {
            struct PreSaveFunctor
            {
                IVMSaveLoadInterface* saveLoad;  // src: reasoned name
                void* saveContext;               // src: reasoned name
                unsigned int scriptCount;        // src: reasoned name

                BSContainer::ForEachResult operator()(
                    unsigned __int64, const BSTSmallSharedArray<AttachedScript>& aList);
            };

            // src: PC_PDB_2019 0x14275e590
            BSContainer::ForEachResult PreSaveFunctor::operator()(
                unsigned __int64, const BSTSmallSharedArray<AttachedScript>& aList)
            {
                const AttachedScript* scripts =
                    aList.uiSize > 1 ? aList.pExternalStorage : &aList.InternalStorage;

                for (unsigned int index = 0; index < aList.uiSize; ++index)
                {
                    ++scriptCount;
                    const AttachedScript& script = scripts[index];
                    if (script)
                        script->PreSave(*saveLoad);
                }

                return BSContainer::kContinue;
            }
        }
    }
}
}   // namespace f4m_14275e590

// @f4 0x14275e5f0
// BSScript::Internal::`anonymous namespace'::PreSaveFunctor::operator()   bsscriptinternalvirtualmachine.cpp:390
namespace f4m_14275e600 {
uint64_t Internal_EventRelay_PreSave(uint64_t, uint64_t);

uint32_t Internal_PreSaveFunctor_op_call_8(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    Internal_EventRelay_PreSave(value1, value2);
    return 1;
}
}   // namespace f4m_14275e600

// @f4 0x14275e620
// BSScript::Internal::`anonymous namespace'::RemoveAllEventRelaysFunctor::operator()   bsscriptinternalvirtualmachine.cpp:1398
namespace f4m_14275e630 {
// Step callback: advances the object (Internal_EventRelay_RemoveAllRelays with the context's first value) and reports through `done`
// whether it has finished (its two counters at +0x14/+0x18 agree, or there is no object). Always returns 1.
// Real names unknown.

struct Object14275e630
{
    char unk00[0x14];
    uint32_t position;   // 14
    uint32_t end;        // 18
};

void Internal_EventRelay_RemoveAllRelays(Object14275e630* object, void* value);

struct Context14275e630
{
    void* value;   // 00
};

int32_t Internal_RemoveAllEventRelaysFunctor_op_call(Context14275e630* context, void* unused, Object14275e630** object, bool* done)
{
    if (*object) {
        Internal_EventRelay_RemoveAllRelays(*object, context->value);
        if (*object && (*object)->position - (*object)->end != 0) {
            *done = false;
            return 1;
        }
    }
    *done = true;
    return 1;
}
}   // namespace f4m_14275e630

// @f4 0x14275ebc0
// BSScript::Internal::`anonymous namespace'::WriteDetachedObjectTableFunctor::operator()   bsscriptinternalvirtualmachine.cpp:558
namespace f4m_14275ebd0 {
// src: PDB name in the pack (BSScript/BSScriptInternalVirtualMachine.cpp)

extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context
extern const char DAT_14307db30[];                  // format string for the error message

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;

    const char* pData;
};

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };

    enum SeekMode
    {
    };
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSStorage
{
public:
    struct StreamBuffer
    {
        char* pStart;      // 00
        char* pEnd;        // 08
        char* pCurrent;    // 10
    };

    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(size_t auiOffset, BSStorageDefs::SeekMode aeMode) const;
    virtual BSStorageDefs::ErrorCode Read(size_t auiBytes, char* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(size_t auiBytes, const char* apBuffer);

    template <class T>
    __forceinline bool SaveData(T aData)
    {
        if (bUseStreamBuffer && pStreamBuffer)
        {
            if (PrepareStreamBuffer(sizeof(T)) != BSStorageDefs::kSuccess)
                return false;
            StreamBuffer* pBuffer = pStreamBuffer;
            *(T*)pBuffer->pCurrent = aData;
            pBuffer->pCurrent += sizeof(T);
            return true;
        }
        return Write(sizeof(T), (const char*)&aData) == BSStorageDefs::kSuccess;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t auiBytes);

public:
    uint32_t uiRefCount;            // 08
    StreamBuffer* pStreamBuffer;    // 10
    bool bUseStreamBuffer;          // 18
};

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->iRefCount);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->iRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->iRefCount) == 0)
            delete pPtr;
    }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};


namespace BSScript
{
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        long iRefCount;         // 08
        BSFixedString sName;    // 10
    };

    class Object
    {
    public:
        uint32_t uiFlags;                                // 00
        ObjectTypeInfo* GetTypeInfo() const { return spTypeInfo.pPtr; }

        BSTSmartPointer<ObjectTypeInfo> spTypeInfo;      // 08
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual const char* GetErrorMsgAsString() const = 0;
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) : kMessage(aMessage) {}
            virtual const char* GetErrorMsgAsString() const;

            T kMessage;                       // 08
            mutable BSFixedString sCached;    // 10
        };

        class WritableStringTable
        {
        public:
            bool WriteString(BSStorage& arStorage, const BSFixedString& arString) const;
        };
    }
}

namespace BSScript
{
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual void VirtualFunction01();
        virtual void VirtualFunction02();
        virtual void VirtualFunction03();
        virtual void VirtualFunction04();
        virtual void VirtualFunction05();
        virtual void VirtualFunction06();
        virtual void VirtualFunction07();
        virtual uint64_t GetSaveHandleForObject(const Object* apObject) const;
        virtual void VirtualFunction09();
        virtual void VirtualFunction10();
        virtual void VirtualFunction11();
        virtual void VirtualFunction12();
        virtual void VirtualFunction13();
        virtual void VirtualFunction14();
        virtual void VirtualFunction15();
        virtual void VirtualFunction16();
        virtual void VirtualFunction17();
        virtual void VirtualFunction18();
        virtual const Internal::WritableStringTable* GetWritableStringTable() const;
    };

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void VirtualFunction01();
        virtual void VirtualFunction02();
        virtual void VirtualFunction03();
        virtual void VirtualFunction04();
        virtual void VirtualFunction05();
        virtual void VirtualFunction06();
        virtual void VirtualFunction07();
        virtual void VirtualFunction08();
        virtual void VirtualFunction09();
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
        virtual void VirtualFunction30();
        virtual void VirtualFunction31();
        virtual void VirtualFunction32();
        virtual void VirtualFunction33();
        virtual void VirtualFunction34();
        virtual void VirtualFunction35();
        virtual void VirtualFunction36();
        virtual void VirtualFunction37();
        virtual void VirtualFunction38();
        virtual void VirtualFunction39();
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
        virtual void VirtualFunction60();
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity) const;
    };

    namespace Internal
    {
        namespace
        {
            class WriteDetachedObjectTableFunctor
            {
            public:
                BSContainer::ForEachResult operator()(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& akObj) throw();

                BSStorage* pStorage;                    // 00
                IVMSaveLoadInterface* pSaveLoad;        // 08
                IVirtualMachine* pVM;                   // 10
                bool bSuccess;                          // 18
            };

            BSContainer::ForEachResult WriteDetachedObjectTableFunctor::operator()(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& akObj) throw()
            {
                BSFixedString sTypeName;
                uint64_t uiHandle = 0;
                if (akObj)
                {
                    uiHandle = pSaveLoad->GetSaveHandleForObject(akObj.pPtr);
                    ObjectTypeInfo* pTypeInfo = akObj->GetTypeInfo();
                    if (pTypeInfo)
                    {
                        BSTSmartPointer<ObjectTypeInfo> spTypeInfo(pTypeInfo);
                        sTypeName = spTypeInfo->sName;
                    }
                }

                bSuccess = bSuccess && pStorage->SaveData(uiHandle);
                bSuccess = bSuccess && pSaveLoad->GetWritableStringTable()->WriteString(*pStorage, sTypeName);
                if (!bSuccess)
                {
                    MemoryContextScope kScope(0x12);
                    char acBuffer[1024];
                    FormatTextBuffer(acBuffer, sizeof(acBuffer), DAT_14307db30, sTypeName.QString());
                    const IVirtualMachine* pLogger = pVM;
                    pLogger->PostCachedErrorToLogger(CachedErrorMessageImpl<char*>(acBuffer), ErrorLogger::kError);
                }
                return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
            }
        }
    }
}
}   // namespace f4m_14275ebd0

// @f4 0x14275edb0
// BSScript::Internal::`anonymous namespace'::WriteEventRelayFunctor::operator()   bsscriptinternalvirtualmachine.cpp:1062
namespace f4m_14275edc0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual unsigned char vf2(void*, void*);
};

struct Object3
{
    void* m0; // +0x0
};

unsigned char Internal_EventRelay_Save(void*, void*, void*);

unsigned int Internal_WriteEventRelayFunctor_op_call(Object* apArg1, void* apArg2, Object3* apArg3)
{
    int value;
    int value2;
    if (apArg1->m18 != 0)
    {
        if ((apArg1->m8->vf2(apArg1->m0, apArg2)) != 0)
        {
            value = 0 + 1;
            goto L_3e;
        }
    }
    value = 0;
    L_3e: ;
    apArg1->m18 = value;
    value2 = 0 + 1;
    if ((uint8_t)value == 0 || (Internal_EventRelay_Save(apArg3->m0, apArg1->m0, apArg1->m10)) == 0)
    {
        value2 = 0;
    }
    apArg1->m18 = value2;
    return ((uint8_t)value2 != 0);
}
}   // namespace f4m_14275edc0

// @f4 0x14275ee30
// BSScript::Internal::`anonymous namespace'::WriteFunctionMsgFunctor::operator()   bsscriptinternalvirtualmachine.cpp:1001
namespace f4m_14275ee40 {
struct DataRecord;
struct SaveStream;
struct SaveContext;

bool Internal_FunctionMessage_WriteMessage(const DataRecord* record, SaveStream* stream, SaveContext* context);

enum VisitResult
{
    kStop,
    kContinue
};

struct RecordWriter
{
    SaveStream* stream;
    SaveContext* context;
    bool success;

    VisitResult Internal_WriteFunctionMsgFunctor_op_call(const DataRecord* record);
};

VisitResult RecordWriter::Internal_WriteFunctionMsgFunctor_op_call(const DataRecord* record)
{
    success = success && Internal_FunctionMessage_WriteMessage(record, stream, context);
    return success ? kContinue : kStop;
}
}   // namespace f4m_14275ee40

// @f4 0x14275f140
// BSScript::Internal::`anonymous namespace'::WriteObjectTableFunctor::operator()   bsscriptinternalvirtualmachine.cpp:521
namespace f4m_14275f150 {
// The five captured quadwords shared by the visitor and its copy.  src: reasoned name
struct VisitorBase
{
    uint64_t m_auCapture[5];  // 0x00
};

// The visitor the caller passes in.  src: reasoned name
struct Visitor
{
    VisitorBase m_kBase;      // 0x00
    bool m_bResult;           // 0x28
};

// The visitor copy with the run context.  src: reasoned name
struct VisitorCopy
{
    VisitorBase m_kBase;      // 0x00
    void* m_pContext;         // 0x28
    bool m_bState;            // 0x30
};

// The small array of 8-byte elements.  src: reasoned name
struct SmallArray
{
    uint32_t m_uiCount;       // 0x00
    union
    {
        uint64_t m_auInline[1];  // 0x08
        uint64_t* m_pData;       // 0x08
    };
};

// Invokes the visitor for each element.  src: reasoned name
extern "C" int32_t Internal_WriteObjectTableEntryFunctor_op_call(VisitorCopy* pVisitor, const void* pElement);

// Visits each element of the small array.  src: reasoned name
int32_t Internal_WriteObjectTableFunctor_op_call(Visitor* pVisitor, void* pContext, SmallArray* pArray)
{
    VisitorCopy kCopy;
    kCopy.m_kBase = pVisitor->m_kBase;
    kCopy.m_pContext = pContext;
    kCopy.m_bState = true;

    uint64_t* pData = pArray->m_uiCount > 1 ? pArray->m_pData : pArray->m_auInline;
    int32_t iResult = 1;
    uint32_t i = 0;
    if (pArray->m_uiCount != 0)
    {
        do
        {
            if (iResult != 1)
                break;
            iResult = Internal_WriteObjectTableEntryFunctor_op_call(&kCopy, &pData[i]);
            ++i;
        } while (i < pArray->m_uiCount);
    }
    pVisitor->m_bResult = pVisitor->m_bResult && kCopy.m_bState;
    int32_t iReturn = pVisitor->m_bResult != 0;
    return iReturn;
}
}   // namespace f4m_14275f150

// @f4 0x14275f210
// BSScript::Internal::`anonymous namespace'::WriteObjectsFunctor::operator()   bsscriptinternalvirtualmachine.cpp:836
namespace f4m_14275f220 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

// src: PC_PDB_2019 (BSTSmallSharedArray<T>: the count, then one element in place or a pointer to the elements)
template <class T>
class BSTSmallSharedArray
{
public:
    const T* QData() const { return uiSize > 1 ? pExternalStorage : reinterpret_cast<const T*>(InternalStorage); }

    // Calls the functor on every element until it asks to stop.
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& arFunctor) const
    {
        const T* pElements = QData();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (unsigned int i = 0; i < uiSize && eResult == BSContainer::kContinue; ++i)
            eResult = arFunctor(pElements[i]);
        return eResult;
    }

    unsigned int uiSize;                      // 0x00
    union
    {
        T* pExternalStorage;                  // 0x08
        unsigned char InternalStorage[8];
    };
};

class BSStorage;

namespace BSScript
{
    class Object;

    namespace Internal
    {
        class IVMSaveLoadInterface;

        // src: PC_PDB_2019 (AttachedScript: the script object, its low bit a flag)
        class AttachedScript
        {
        public:
            Object* QObject() const { return reinterpret_cast<Object*>(uiBits & ~static_cast<uint64_t>(1)); }

            uint64_t uiBits;
        };

        namespace
        {
            // Writes one script object of a handle (it carries the writer's four context pointers along).
            // src: PC_PDB_2019 (anonymous WriteSingleObjectFunctor)
            class WriteSingleObjectFunctor
            {
            public:
                WriteSingleObjectFunctor(void* apData0, void* apData8, void* apData10, void* apData18, uint64_t akObjHandle)
                    : pData0(apData0), pData8(apData8), pData10(apData10), pData18(apData18), uiHandle(akObjHandle), bSuccess(true)
                {
                }

                BSContainer::ForEachResult operator()(const AttachedScript& arScript)
                {
                    WriteObjectToDisk(arScript.QObject());
                    return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
                }

            private:
                void WriteObjectToDisk(const Object* apObject);

            public:
                void* pData0;      // 0x00
                void* pData8;      // 0x08
                void* pData10;     // 0x10
                void* pData18;     // 0x18
                uint64_t uiHandle; // 0x20
                bool bSuccess;     // 0x28
            };

            // Writes the script objects of every handle.
            // src: PC_PDB_2019 (anonymous WriteObjectsFunctor)
            class WriteObjectsFunctor
            {
            public:
                BSContainer::ForEachResult operator()(uint64_t akObjHandle, const BSTSmallSharedArray<AttachedScript>& akList);

                void* pData0;      // 0x00
                void* pData8;      // 0x08
                void* pData10;     // 0x10
                void* pData18;     // 0x18
                bool bSuccess;     // 0x20
            };

            // src: PC_PDB_2019 0x14275f220
            BSContainer::ForEachResult WriteObjectsFunctor::operator()(uint64_t akObjHandle, const BSTSmallSharedArray<AttachedScript>& akList)
            {
                WriteSingleObjectFunctor kfunctor(pData0, pData8, pData18, pData10, akObjHandle);
                akList.ForEach(kfunctor);
                bSuccess = bSuccess && kfunctor.bSuccess;
                return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
            }
        }
    }
}
}   // namespace f4m_14275f220

// @f4 0x14275f2e0
// BSScript::Internal::`anonymous namespace'::WriteSingleObjectFunctor::operator()   bsscriptinternalvirtualmachine.cpp:752
namespace f4m_14275f2f0 {
struct Object_14275f2f0 {
    char pad00[0x28];
    bool found;  // 28
};
void Internal_WriteSingleObjectFunctor_WriteObjectToDisk(Object_14275f2f0* object, void* value);

// Runs Internal_WriteSingleObjectFunctor_WriteObjectToDisk for the value and answers the flag at +0x28.
bool Internal_WriteSingleObjectFunctor_op_call(Object_14275f2f0* object, void** value)
{
    Internal_WriteSingleObjectFunctor_WriteObjectToDisk(object, *value);
    return object->found != 0;
}
}   // namespace f4m_14275f2f0

// @f4 0x14275f300
// BSScript::Internal::`anonymous namespace'::WriteSingleObjectFunctor::operator()   bsscriptinternalvirtualmachine.cpp:743
namespace f4m_14275f310 {
uint64_t Internal_WriteSingleObjectFunctor_WriteObjectToDisk(uint64_t, uint64_t);

bool Internal_WriteSingleObjectFunctor_op_call_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    Internal_WriteSingleObjectFunctor_WriteObjectToDisk(arg1, (value1 & 0xfffffffffffffffeULL));
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg1 + 0x28);
    return value3 != static_cast<uint8_t>(0);
}
}   // namespace f4m_14275f310

// @f4 0x14275f7b0
// BSScript::Internal::`anonymous namespace'::WriteSuspendedStackFunctor::operator()   bsscriptinternalvirtualmachine.cpp:1031
namespace f4m_14275f7c0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSStorage;

namespace BSScript
{
    class IVMSaveLoadInterface;

    namespace Internal
    {
        struct SuspendedStack
        {
            bool WriteStack(BSStorage& arStorage, const IVMSaveLoadInterface& arSaveLoad) const;
        };

        namespace
        {
            // src: PC_PDB_2019 (WriteSuspendedStackFunctor, fields reasoned from use)
            class WriteSuspendedStackFunctor
            {
            public:
                BSContainer::ForEachResult operator()(const SuspendedStack& akStack);

                BSStorage* pStorage;                       // 00
                const IVMSaveLoadInterface* pSaveLoad;     // 08
                bool bSuccess;                             // 10
            };

            // src: PC_PDB_2019 0x14275f7c0
            BSContainer::ForEachResult WriteSuspendedStackFunctor::operator()(const SuspendedStack& akStack)
            {
                bSuccess = bSuccess && akStack.WriteStack(*pStorage, *pSaveLoad);
                return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
            }
        }
    }
}
}   // namespace f4m_14275f7c0

// @f4 0x14275fad0
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor
namespace f4m_14275fae0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableEntry_dtor_3(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_3(apArg1, apArg2);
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
}   // namespace f4m_14275fae0

// @f4 0x14275fb30
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::Internal::EventRelay::TargetList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14275fb40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableDefaultKVStorage_dtor_3(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSTScatterTableDefaultKVStorage_dtor_3(apArg1, apArg2);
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
}   // namespace f4m_14275fb40

// @f4 0x14275fcb0
// BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14275fcc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableEntry_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_6(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor(apArg1, apArg2);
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
}   // namespace f4m_14275fcc0

// @f4 0x14275ff30
// BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_14275ff40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct Object_14275ff40 {
    void* member;  // 00
};
void BSTSmartPointerIntrusiveRefCount_Release(void* member);

// Destroys the object (BSTSmartPointerIntrusiveRefCount_Release on its member), freeing it on the engine heap when flags bit 0 is set.
Object_14275ff40* BSTSmartPointer_scalar_deleting_destructor_2(Object_14275ff40* object, uint32_t flags)
{
    BSTSmartPointerIntrusiveRefCount_Release(object->member);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14275ff40

// @f4 0x14275ff90
// BSTStaticFreeList<BSScript::Internal::FunctionMessage,1024>::`scalar deleting destructor'
namespace f4m_14275ffa0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_14307d5a0[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink14275ffa0 {
    const void* const* vftable;

    EventSink14275ffa0* BSTStaticFreeList_scalar_deleting_destructor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14275ffa0* EventSink14275ffa0::BSTStaticFreeList_scalar_deleting_destructor(uint32_t flags)
{
    vftable = DAT_14307d5a0;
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
}   // namespace f4m_14275ffa0

// @f4 0x14275ffe0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0333d0192dcba271222b8a769ecf64ba> >::`scalar deleting destructor'
namespace f4m_14275fff0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_0333d019 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_0333d019* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_0333d019* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_0333d019* CachedErrorMessageImpl_0333d019::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_14275fff0

// @f4 0x142760050
// BSScript::Internal::CachedErrorMessageImpl<<lambda_03937cd3aeb16f62e8fdf01fb07b776b> >::`scalar deleting destructor'
namespace f4m_142760060 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_03937cd3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_03937cd3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_03937cd3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_03937cd3* CachedErrorMessageImpl_03937cd3::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760060

// @f4 0x1427600c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_09405778e6c90dfad4217962044524a7> >::`scalar deleting destructor'
namespace f4m_1427600d0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_09405778 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_09405778* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_09405778* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_09405778* CachedErrorMessageImpl_09405778::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1427600d0

// @f4 0x142760130
// BSScript::Internal::CachedErrorMessageImpl<<lambda_196222729b99521a093bbc916f34a3bb> >::`scalar deleting destructor'
namespace f4m_142760140 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_19622272 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_19622272* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_19622272* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_19622272* CachedErrorMessageImpl_19622272::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760140

// @f4 0x1427601a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_199e09d3489a851ba35b83a2b5a4c78a> >::`scalar deleting destructor'
namespace f4m_1427601b0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_199e09d3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_199e09d3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_199e09d3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_199e09d3* CachedErrorMessageImpl_199e09d3::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1427601b0

// @f4 0x142760210
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1bea699fc0d60f626a403b1b5966905d> >::`scalar deleting destructor'
namespace f4m_142760220 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_1bea699f {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_1bea699f* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_1bea699f* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_1bea699f* CachedErrorMessageImpl_1bea699f::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760220

// @f4 0x142760280
// BSScript::Internal::CachedErrorMessageImpl<<lambda_305d2cc57e463c54eb8f5e94ed3475d0> >::`scalar deleting destructor'
namespace f4m_142760290 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_305d2cc5 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_305d2cc5* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_305d2cc5* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_305d2cc5* CachedErrorMessageImpl_305d2cc5::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760290

// @f4 0x1427602f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_313bb6085fdf73625826a32c5e4089ed> >::`scalar deleting destructor'
namespace f4m_142760300 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_313bb608 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_313bb608* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_313bb608* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_313bb608* CachedErrorMessageImpl_313bb608::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760300

// @f4 0x142760360
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3176f3e95b60e72406f3519039d44854> >::`scalar deleting destructor'
namespace f4m_142760370 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_3176f3e9 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_3176f3e9* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_3176f3e9* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_3176f3e9* CachedErrorMessageImpl_3176f3e9::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760370

// @f4 0x1427603d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_37f8c67697c25dce77618cdd8cacf708> >::`scalar deleting destructor'
namespace f4m_1427603e0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_37f8c676 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_37f8c676* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_37f8c676* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_37f8c676* CachedErrorMessageImpl_37f8c676::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1427603e0

// @f4 0x142760440
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3a56500349bdb6ec53fce93c8a277463> >::`scalar deleting destructor'
namespace f4m_142760450 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_3a565003 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_3a565003* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_3a565003* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_3a565003* CachedErrorMessageImpl_3a565003::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760450

// @f4 0x1427604b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_42ad8da096f4da23888a88ab6daca7dd> >::`scalar deleting destructor'
namespace f4m_1427604c0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSFixedString_dtor(void* member);
void BSScript_ICachedErrorMessage_dtor(void* self);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct CachedErrorMessageImpl {
    uint8_t prefix[0x10];
    uint8_t field_0x10;
};

// Destroys the member at offset 0x10, then the object itself, and frees its memory when the low flag bit is set.
void* Internal_CachedErrorMessageImpl_scalar_deleting_destructor(CachedErrorMessageImpl* object, uint32_t flags)
{
    BSFixedString_dtor(&object->field_0x10);
    BSScript_ICachedErrorMessage_dtor(object);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1427604c0

// @f4 0x142760520
// BSScript::Internal::CachedErrorMessageImpl<<lambda_48fecc7c9fa931e834800d15848059e6> >::`scalar deleting destructor'
namespace f4m_142760530 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_48fecc7c {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_48fecc7c* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_48fecc7c* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_48fecc7c* CachedErrorMessageImpl_48fecc7c::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760530

// @f4 0x142760590
// BSScript::Internal::CachedErrorMessageImpl<<lambda_523ce1a6935cc369bb2a3e6e41db82ae> >::`scalar deleting destructor'
namespace f4m_1427605a0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_523ce1a6 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_523ce1a6* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_523ce1a6* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_523ce1a6* CachedErrorMessageImpl_523ce1a6::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1427605a0

// @f4 0x142760600
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5b5da570a496ebbb819cf0ff8b472897> >::`scalar deleting destructor'
namespace f4m_142760610 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_5b5da570 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_5b5da570* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_5b5da570* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_5b5da570* CachedErrorMessageImpl_5b5da570::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760610

// @f4 0x142760670
// BSScript::Internal::CachedErrorMessageImpl<<lambda_60beb8b81486c23f3295230a7cd21fc8> >::`scalar deleting destructor'
namespace f4m_142760680 {
struct MemoryManager;
struct StringEntry;

struct FixedString
{
    StringEntry* entry;
};

struct CachedErrorMessage
{
    void* vtable;
    uint32_t referenceCount;
    FixedString message;

    CachedErrorMessage* Internal_CachedErrorMessageImpl_scalar_deleting_destructor_2(uint32_t deletionFlags);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSFixedString_dtor(FixedString* string);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

CachedErrorMessage* CachedErrorMessage::Internal_CachedErrorMessageImpl_scalar_deleting_destructor_2(uint32_t deletionFlags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142760680

// @f4 0x1427606e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_616ebea3a9b57e86466dea270db48a56> >::`scalar deleting destructor'
namespace f4m_1427606f0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_616ebea3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_616ebea3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_616ebea3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_616ebea3* CachedErrorMessageImpl_616ebea3::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1427606f0

// @f4 0x142760750
// BSScript::Internal::CachedErrorMessageImpl<<lambda_65ce5eb2fd29efd6f24701dd6e9e314a> >::`scalar deleting destructor'
namespace f4m_142760760 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_65ce5eb2 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_65ce5eb2* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_65ce5eb2* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_65ce5eb2* CachedErrorMessageImpl_65ce5eb2::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760760

// @f4 0x1427607c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6c614d2155dc079018c9aef55ce7213b> >::`scalar deleting destructor'
namespace f4m_1427607d0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_6c614d21 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_6c614d21* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_6c614d21* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_6c614d21* CachedErrorMessageImpl_6c614d21::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1427607d0

// @f4 0x142760830
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6f50e4aec7eea5303f28c19f17448291> >::`scalar deleting destructor'
namespace f4m_142760840 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_727d175a {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_727d175a* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_727d175a* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_727d175a* CachedErrorMessageImpl_727d175a::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760840

// @f4 0x1427608a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_727d175a0b87166e976c6a169bb24f55> >::`scalar deleting destructor'
namespace f4m_1427608b0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_7aa398cd {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_7aa398cd* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_7aa398cd* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_7aa398cd* CachedErrorMessageImpl_7aa398cd::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1427608b0

// @f4 0x142760910
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7aa398cdaccc55373dffd32cf1008a9e> >::`scalar deleting destructor'
namespace f4m_142760920 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_7ae6587c {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_7ae6587c* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_7ae6587c* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_7ae6587c* CachedErrorMessageImpl_7ae6587c::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760920

// @f4 0x142760980
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7ae6587ca2f2ac6677b89b6271cd5955> >::`scalar deleting destructor'
namespace f4m_142760990 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_7d3df9f8 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_7d3df9f8* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_7d3df9f8* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_7d3df9f8* CachedErrorMessageImpl_7d3df9f8::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760990

// @f4 0x1427609f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7d3df9f885eea772d0b9a7fa8e04bd8a> >::`scalar deleting destructor'
namespace f4m_142760a00 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_82258dc9 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_82258dc9* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_82258dc9* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_82258dc9* CachedErrorMessageImpl_82258dc9::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760a00

// @f4 0x142760a60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_82258dc9b4d751c75d44bcf0d3678d6d> >::`scalar deleting destructor'
namespace f4m_142760a70 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_86ddea8a {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_86ddea8a* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_86ddea8a* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_86ddea8a* CachedErrorMessageImpl_86ddea8a::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760a70

// @f4 0x142760ad0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_86ddea8a4e72be7b8eb04c3a7a1c175d> >::`scalar deleting destructor'
namespace f4m_142760ae0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_897dc3f8 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_897dc3f8* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_897dc3f8* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_897dc3f8* CachedErrorMessageImpl_897dc3f8::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760ae0

// @f4 0x142760b40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_897dc3f8fa35add8003d4ec74ce26701> >::`scalar deleting destructor'
namespace f4m_142760b50 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_8e322d14 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_8e322d14* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_8e322d14* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_8e322d14* CachedErrorMessageImpl_8e322d14::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760b50

// @f4 0x142760bb0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_8e322d145299d90c86338d331f1312cf> >::`scalar deleting destructor'
namespace f4m_142760bc0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_9455d53f {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_9455d53f* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_9455d53f* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_9455d53f* CachedErrorMessageImpl_9455d53f::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760bc0

// @f4 0x142760c20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9455d53f6ddf9bb6036f7e3b2c460dbe> >::`scalar deleting destructor'
namespace f4m_142760c30 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_94a0b9b0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_94a0b9b0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_94a0b9b0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_94a0b9b0* CachedErrorMessageImpl_94a0b9b0::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760c30

// @f4 0x142760c90
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9605dbb6caac1408269ee3684da356a9> >::`scalar deleting destructor'
namespace f4m_142760ca0 {
// Scalar deleting destructor of CachedErrorMessageImpl<lambda>.  // src: PDB 1.10.155
// Layout of the cached error message object.  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;      // +0x00
    const char* Message;      // +0x08
    void* sCachedValue;       // +0x10 - BSFixedString is one pointer wide
};

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" {
void BSFixedString_dtor(void* self);                        // BSFixedString destructor  // src: PDB 1.10.155
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* self);          // ICachedErrorMessage destructor  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);     // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* buffer, void* p, bool free);  // MemoryManager::Deallocate  // src: PDB 1.10.155
}

CachedErrorMessage* Internal_CachedErrorMessageImpl_scalar_deleting_destructor_3(CachedErrorMessage* self, int flags)
{
    BSFixedString_dtor(&self->sCachedValue);
    BSScript_ICachedErrorMessage_dtor(self);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_142760ca0

// @f4 0x142760d00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9c72b51fbcbdda30778ba9cbbd1dab26> >::`scalar deleting destructor'
namespace f4m_142760d10 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_9c72b51f {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_9c72b51f* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_9c72b51f* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_9c72b51f* CachedErrorMessageImpl_9c72b51f::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760d10

// @f4 0x142760d70
// BSScript::Internal::CachedErrorMessageImpl<<lambda_be3baeb0cd288915edf499e42c95298d> >::`scalar deleting destructor'
namespace f4m_142760d80 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_be3baeb0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_be3baeb0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_be3baeb0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_be3baeb0* CachedErrorMessageImpl_be3baeb0::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760d80

// @f4 0x142760de0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c87d990ee709e3868efa4bc47e3f910c> >::`scalar deleting destructor'
namespace f4m_142760df0 {
// Scalar deleting destructor of CachedErrorMessageImpl<lambda_c87d990ee709e3868efa4bc47e3f910c>, reached through
// the vtable. Tears down the member subobject and the base, then, when the low flag bit is set, releases the
// object through the shared heap.

struct CachedErrorMessageImpl {
    unsigned char base_00[0x10];
    unsigned char member_10[1];
};

void BSFixedString_dtor(void* subobject);
void BSScript_ICachedErrorMessage_dtor(void* base);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* block, int zero);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void* Internal_CachedErrorMessageImpl_scalar_deleting_destructor_4(CachedErrorMessageImpl* self, unsigned int flags) {
    BSFixedString_dtor(&self->member_10);
    BSScript_ICachedErrorMessage_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_142760df0

// @f4 0x142760e50
// BSScript::Internal::CachedErrorMessageImpl<<lambda_d269bb3ca57dbb686bb88e6fad76d718> >::`scalar deleting destructor'
namespace f4m_142760e60 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_d269bb3c {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_d269bb3c* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_d269bb3c* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_d269bb3c* CachedErrorMessageImpl_d269bb3c::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760e60

// @f4 0x142760ec0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_d3213256c0da41944ac2c7abd30007e5> >::`scalar deleting destructor'
namespace f4m_142760ed0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_d3213256 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_d3213256* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_d3213256* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_d3213256* CachedErrorMessageImpl_d3213256::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760ed0

// @f4 0x142760f30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ece9c0d99a1a8c11fc117563cae02c17> >::`scalar deleting destructor'
namespace f4m_142760f40 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_ece9c0d9 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_ece9c0d9* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_ece9c0d9* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_ece9c0d9* CachedErrorMessageImpl_ece9c0d9::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760f40

// @f4 0x142760fa0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f8b52b4df4e95fdb8a0b9e38874d6165> >::`scalar deleting destructor'
namespace f4m_142760fb0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_f8b52b4d {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_f8b52b4d* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_f8b52b4d* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_f8b52b4d* CachedErrorMessageImpl_f8b52b4d::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142760fb0

// @f4 0x142761010
// BSScript::Internal::CachedErrorMessageImpl<<lambda_fb99de7700baf0f89fdf3217d5d971e0> >::`scalar deleting destructor'
namespace f4m_142761020 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_fb99de77 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_fb99de77* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_fb99de77* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_fb99de77* CachedErrorMessageImpl_fb99de77::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_142761020

// @f4 0x142761080
// std::_Func_impl<std::_Callable_obj<<lambda_b16391e4ab5327cbdd6c720c787ed6c8>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_142761090 {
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
}   // namespace f4m_142761090

// @f4 0x1427612d0
// BSScript::Internal::EventRelay::`scalar deleting destructor'
namespace f4m_1427612e0 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSTScatterTableKernel_NoOpFunctor(void* member);
void BSTScatterTableBase_KillTable(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* Internal_EventRelay_scalar_deleting_destructor(ManagedObject* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable(object->members, BSTScatterTableKernel_NoOpFunctor, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1427612e0

// @f4 0x1427615b0
// BSScript::Internal::`anonymous namespace'::ScriptNode::`scalar deleting destructor'
namespace f4m_1427615c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void Internal_ScriptNode_dtor(void*, int);

void* Internal_ScriptNode_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Internal_ScriptNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1427615c0

// @f4 0x142761670
// BSScript::Internal::EventRelay::TargetList::`scalar deleting destructor'
namespace f4m_142761680 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSTScatterTableKernel_NoOpFunctor_3(void* member);
void BSTScatterTableBase_KillTable_7(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* EventRelay_TargetList_scalar_deleting_destructor(ManagedObject* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_7(object->members, BSTScatterTableKernel_NoOpFunctor_3, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142761680

// @f4 0x1427616e0
// BSScript::Internal::VirtualMachine::`scalar deleting destructor'
namespace f4m_1427616f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void Internal_VirtualMachine_dtor(void*, int);

void* Internal_VirtualMachine_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Internal_VirtualMachine_dtor(apArg1, apArg2);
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
}   // namespace f4m_1427616f0

// @f4 0x142761cc0
// BSTArray<BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_142761cd0 {
// An object whose first field is an intrusive reference count.
struct RefCounted {
    volatile long refCount;
};

// A reference-counting pointer to a RefCounted object.
struct SmartPointer_142761cd0 {
    SmartPointer_142761cd0(const SmartPointer_142761cd0& other) : ptr(other.ptr)
    {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }

    RefCounted* ptr;
};

// A BSTArray of reference-counting pointers.
struct SmartPointerArray_142761cd0 {
    uint32_t Push(const SmartPointer_142761cd0& item);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a copy of item, taking a reference on the object it points to.  src: reasoned name
uint32_t SmartPointerArray_142761cd0::Push(const SmartPointer_142761cd0& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(SmartPointer_142761cd0));
    if (index != 0xFFFFFFFF) {
        new (static_cast<SmartPointer_142761cd0*>(allocator.data) + index) SmartPointer_142761cd0(item);
    }
    return index;
}
}   // namespace f4m_142761cd0

// @f4 0x142761f80
// BSScript::Internal::`anonymous namespace'::BuildReloadListFunctor::AddNodeAndChildrenToList   bsscriptinternalvirtualmachine.cpp:1328
namespace f4m_142761f90 {
struct ScriptNode141761f90
{
    char pad00[0x10];
    ScriptNode141761f90** children;
    char pad18[0x8];
    uint32_t childCount;
};

struct SmartPointer141761f90
{
    ScriptNode141761f90* pPtr;
};

struct BuildReloadListFunctor141761f90;

extern void Internal_BuildReloadListFunctor_AddScriptToList(BuildReloadListFunctor141761f90* functor, void* script);

struct BuildReloadListFunctor141761f90
{
    void AddNodeAndChildrenToList(const SmartPointer141761f90& apNode);
};

// src: PC_PDB_2019 0x142761f90
void BuildReloadListFunctor141761f90::AddNodeAndChildrenToList(const SmartPointer141761f90& apNode)
{
    const SmartPointer141761f90* nodePtr = &apNode;
    ScriptNode141761f90* node = nodePtr->pPtr;
    if (node != nullptr)
    {
        Internal_BuildReloadListFunctor_AddScriptToList(this, reinterpret_cast<uint8_t*>(node) + 8);
        for (uint32_t index = 0; index < nodePtr->pPtr->childCount; ++index)
            AddNodeAndChildrenToList(reinterpret_cast<SmartPointer141761f90*>(nodePtr->pPtr->children)[index]);
    }
}
}   // namespace f4m_142761f90

// @f4 0x142761fe0
// BSScript::Internal::`anonymous namespace'::BuildReloadListFunctor::AddScriptToList   bsscriptinternalvirtualmachine.cpp:1316
namespace f4m_142761ff0 {
struct BSFixedString;
void BSFixedString_ctor_3(BSFixedString* string, const BSFixedString* source) throw();

// A pooled, shared string.  src: modding community
struct BSFixedString {
    BSFixedString(const BSFixedString& other) throw() { BSFixedString_ctor_3(this, &other); }

    void* data;
};

// An arena of strings that hands out room for one more.
struct StringArena {
    void* BSTObjectArena_Reserve() throw();

    void Add(const BSFixedString& string) { new (BSTObjectArena_Reserve()) BSFixedString(string); }
};

// A node of the tree behind the string map.
struct StringTreeNode {
    bool BSTBTreePolicy_Search_2(const BSFixedString& key, uint32_t& index) const;
};

// A sorted map from string to string, kept as a tree.
struct StringMap {
    void BSTBTreePolicy_SetAtImpl_3(const BSFixedString& key, const BSFixedString& value);

    bool Contains(const BSFixedString& key) const
    {
        uint32_t index;
        return root && root->BSTBTreePolicy_Search_2(key, index);
    }

    uint64_t unk00;
    uint64_t unk08;
    StringTreeNode* root;
};

// Collects script names, each of them once.  The name is the one an earlier attempt reported; it is not verified.
struct BuildReloadListFunctor {
    void Internal_BuildReloadListFunctor_AddScriptToList(const BSFixedString& scriptName);

    uint64_t unk00;
    uint64_t unk08;
    StringArena* scriptList;
    StringMap seen;
};

// Adds a script name to the list unless it has been added before.
void BuildReloadListFunctor::Internal_BuildReloadListFunctor_AddScriptToList(const BSFixedString& scriptName)
{
    if (!seen.Contains(scriptName)) {
        scriptList->Add(scriptName);
        seen.BSTBTreePolicy_SetAtImpl_3(scriptName, scriptName);
    }
}
}   // namespace f4m_142761ff0

// @f4 0x142762290
// BSTArray<BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1427622a0 {
struct BSTSmartPointerBSScript_Internal_Anonymous_namespace_ScriptNodeBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::Internal::`anonymous_namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSScript::Internal::`anonymous_namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSScript_Internal_Anonymous_namespace_ScriptNodeBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSScript_Internal_Anonymous_namespace_ScriptNodeBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSScript::Internal::`anonymous_namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1427622a0

// @f4 0x1427624a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>   bstscattertable.h:1665
namespace f4m_1427624b0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1427624b0

// @f4 0x142762590
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1427625a0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_6(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1427625a0

// @f4 0x142762ff0
// BSTArray<BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_142763000 {
void BSTSmartPointerIntrusiveRefCount_Release(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_Clear_10(int64_t *argument1,char argument2)



{

  uint64_t *value1;

  uint64_t value2;

  

  value1 = (uint64_t *)*argument1;

  if (value1 != (uint64_t *)0x0) {

    if (*(uint32_t *)(argument1 + 2) != 0) {

      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);

      do {

        BSTSmartPointerIntrusiveRefCount_Release((uint64_t)(*value1));

        value1 = value1 + 1;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    if (argument2 != '\0') {

      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));

    }

    *(uint32_t *)(argument1 + 2) = 0;

  }

  return;

}
}   // namespace f4m_142763000

// @f4 0x142763800
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:209
namespace f4m_142763810 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_3(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_2(TargetObject* object, void* value, void* context, void** source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_3(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    object->unknown010 = value;
}
}   // namespace f4m_142763810

// @f4 0x142763a70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>   bstscattertable.h:1666
namespace f4m_142763a80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142763a80

// @f4 0x142763af0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::Internal::EventRelay::TargetList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Dealloc   bstscattertable.h:1666
namespace f4m_142763b00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_5(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142763b00

// @f4 0x142763bb0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_142763bc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_8(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142763bc0

// @f4 0x1427641e0
// BSTArray<BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1427641f0 {
void BSTSmartPointerIntrusiveRefCount_Release(void* object);

struct PointerArrayOwner_1427641f0
{
    void** items;
};

void BSTArray_DestructItems_5(PointerArrayOwner_1427641f0* owner, uint32_t index, uint32_t count)
{
    void** item = &owner->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BSTSmartPointerIntrusiveRefCount_Release(*item);
        ++item;
    }
}
}   // namespace f4m_1427641f0

// @f4 0x1427643d0
// BSTCommonLLMessageQueue<BSScript::Internal::FunctionMessage>::DoTryPop   bstmessagequeue.h:513
namespace f4m_1427643e0 {
namespace BSScript
{
    namespace Internal
    {
        struct FunctionMessage;
        struct IFuncCallQuery;
    }
    struct Stack;
}

struct RefCountedObject
{
    virtual void Destroy(int);
    int refCount;
};

struct BSTSmartPointerStack
{
    BSScript::Stack* ptr;
};

struct BSTSmartPointerFuncQuery
{
    BSScript::Internal::IFuncCallQuery* ptr;
};

namespace BSScript
{
    namespace Internal
    {
        struct FunctionMessage
        {
            int eType;
            uint8_t pad04[4];
            BSTSmartPointerStack pStack;
            BSTSmartPointerFuncQuery pFuncQuery;
        };
    }
}

struct BSTFreeListElemFunctionMessage
{
    BSScript::Internal::FunctionMessage value;
    BSTFreeListElemFunctionMessage* next;
};

struct BSTCommonLLMessageQueueFunctionMessage
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual bool DoTryPop(BSScript::Internal::FunctionMessage& aMessage);
    uint8_t pad08[8];
    void* pFreeList;
    BSTFreeListElemFunctionMessage* pHead;
    BSTFreeListElemFunctionMessage** ppTail;
};

void Internal_FunctionMessage_dtor(BSScript::Internal::FunctionMessage* message);
void BSTSmartPointer_op_assign_2(BSTSmartPointerStack* dst, BSTSmartPointerStack* src);

// src: PC_PDB_2019 0x1427643e0
bool BSTCommonLLMessageQueueFunctionMessage::DoTryPop(BSScript::Internal::FunctionMessage& aMessage)
{
    BSTFreeListElemFunctionMessage* elem = this->pHead;
    if (elem != 0)
    {
        int result = 1;
        aMessage.eType = elem->value.eType;
        BSTSmartPointer_op_assign_2((BSTSmartPointerStack*)((uint8_t*)&aMessage + 8), (BSTSmartPointerStack*)((uint8_t*)&elem->value + 8));

        RefCountedObject* newRef = (RefCountedObject*)elem->value.pFuncQuery.ptr;
        RefCountedObject* oldRef = (RefCountedObject*)aMessage.pFuncQuery.ptr;
        if (newRef != oldRef)
        {
            if (newRef != 0)
            {
                _InterlockedIncrement((long*)&newRef->refCount);
            }
            aMessage.pFuncQuery.ptr = (BSScript::Internal::IFuncCallQuery*)newRef;
            if (oldRef != 0)
            {
                if (_InterlockedDecrement((long*)&oldRef->refCount) == 0)
                {
                    oldRef->Destroy(result);
                }
            }
        }

        RefCountedObject* freeList = (RefCountedObject*)this->pFreeList;
        this->pHead = elem->next;
        Internal_FunctionMessage_dtor(&elem->value);

        long expected = 0;
        while (_InterlockedCompareExchange((long*)&freeList->refCount, result, expected) != expected)
        {
        }
        _mm_mfence();

        elem->next = *(BSTFreeListElemFunctionMessage**)((uint8_t*)freeList + 0x10);
        *(BSTFreeListElemFunctionMessage**)((uint8_t*)freeList + 0x10) = elem;
        _mm_mfence();

        long zero = 0;
        _InterlockedCompareExchange((long*)&freeList->refCount, zero, result);
        return (result & 0xff) != 0;
    }
    return false;
}
}   // namespace f4m_1427643e0

// @f4 0x1427644b0
// BSTCommonLLMessageQueue<BSScript::Internal::FunctionMessage>::DoTryPush   bstmessagequeue.h:489
namespace f4m_1427644c0 {
struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript {
    // src: RTTI (intrusive count at +0x00, no vtable)
    class Stack {
    public:
        long uiRefCount;
    };

    namespace Internal {
        // src: PC_PDB_2019 (class name; intrusive count at +0x08)
        class IFuncCallQuery {
        public:
            virtual ~IFuncCallQuery();

            long uiRefCount;
        };
    }

}

// Intrusive smart pointer.  src: PC_PDB_2019
template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr) {
            _InterlockedIncrement(&pPtr->uiRefCount);
        }
    }
    ~BSTSmartPointer();

    T* pPtr;
};

namespace BSScript {
    namespace Internal {
        // src: PC_PDB_2019 (class name; members reasoned from the copy)
        struct FunctionMessage {
            unsigned int eType;
            BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> pStack;
            BSTSmartPointer<IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> pFuncQuery;
        };
    }
}

// src: PC_PDB_2019 (class names)
template <class T>
struct BSTFreeListElem {
    T elem;
    BSTFreeListElem* next;
};

template <class T>
class BSTFreeList {
public:
    template <class U>
    bool Allocate(BSTFreeListElem<T>*& arElement, U aValue);
};

// src: PC_PDB_2019
template <class T>
class BSTCommonMessageQueue {
public:
    virtual ~BSTCommonMessageQueue();
    virtual bool Push(const T& aMessage);
    virtual bool TryPush(const T& aMessage);
    virtual bool Pop(T& aMessage);
    virtual bool TryPop(T& aMessage);
    virtual bool DoTryPush(const T& aMessage);
    virtual bool DoTryPop(T& aMessage);

    long lock;
};

// src: PC_PDB_2019
template <class T>
class BSTCommonLLMessageQueue : public BSTCommonMessageQueue<T> {
public:
    virtual bool DoTryPush(const T& aMessage);

    BSTFreeList<T>* pFreeList;
    BSTFreeListElem<T>* pHead;
    BSTFreeListElem<T>** ppTail;
};

typedef BSScript::Internal::FunctionMessage FunctionMessage;

// src: PC_PDB_2019 0x1427644c0
template <>
bool BSTCommonLLMessageQueue<FunctionMessage>::DoTryPush(const FunctionMessage& aMessage)
{
    BSTFreeListElem<FunctionMessage>* element = nullptr;
    bool pushed = false;
    if (pFreeList && pFreeList->Allocate(element, aMessage)) {
        if (!pHead) {
            ppTail = &pHead;
        }
        BSTFreeListElem<FunctionMessage>* added = element;
        *ppTail = added;
        pushed = true;
        BSTFreeListElem<FunctionMessage>** next = &added->next;
        *next = nullptr;
        ppTail = next;
    }
    return pushed;
}
}   // namespace f4m_1427644c0

// @f4 0x1427647c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:1354
namespace f4m_1427647d0 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_9(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_1427647d0

// @f4 0x1427647f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:1340
namespace f4m_142764800 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_10(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_142764800

// @f4 0x142764950
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,B   bsthashmap.h:211
namespace f4m_142764960 {
struct HashTable;

void BSCRC32_GenerateCRC_2(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(hash, key, 0);
        return BSTScatterTableKernel_GetAt(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_142764960

// @f4 0x1427649c0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,B   bsthashmap.h:211
namespace f4m_1427649d0 {
struct HashTable;

void BSCRC32_GenerateCRC_2(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_2(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(hash, key, 0);
        return BSTScatterTableKernel_GetAt_2(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_2(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1427649d0

// @f4 0x142764a20
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::Variable,BSTDefaultScrapScatterTable<BSFixedString,BSScript::Variable> > >::GetAt   bsthashmap.h:388
namespace f4m_142764a30 {
extern "C" void BSFixedString_op_assign(void* self, void* ptr);
extern "C" void BSScript_Variable_Assign(void* self, void* ptr);

extern "C" void BSTHashMapBase_GetAt_3(void* self, void** ptrPtr, void* r8, void* r9)
{
    void* ptr = *ptrPtr;
    if (ptr != nullptr) {
        BSFixedString_op_assign(r8, ptr);
        BSScript_Variable_Assign(r9, reinterpret_cast<uint8_t*>(*ptrPtr) + 8);
    }
}
}   // namespace f4m_142764a30

// @f4 0x142764a60
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSScript::Internal::VirtualMachine::LoadedArrayEntry,BSTDefaultScatterTable<unsigned __int64,BSScript::Internal::VirtualMachine::LoadedArrayEntry> > >:   bsthashmap.h:211
namespace f4m_142764a70 {
struct HashTable;

void BSCRC32_GenerateCRC_2(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_9(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(hash, key, 0);
        return BSTScatterTableKernel_GetAt_9(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_4(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_142764a70

// @f4 0x142764bf0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:301
namespace f4m_142764c00 {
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

    TableEntry* BSTScatterTableKernel_GetAt_12(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_12(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_142764c00

// @f4 0x142764da0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHash   bstscattertable.h:301
namespace f4m_142764db0 {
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

    TableEntry* BSTScatterTableKernel_GetAt_14(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_14(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_142764db0

// @f4 0x142764f20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,   bstscattertable.h:1133
namespace f4m_142764f30 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_2(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_2(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_op_assign_2(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_142764f30

// @f4 0x142764fe0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:1133
namespace f4m_142764ff0 {
// BSTScatterTableBase_GetAtImpl_3: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_142764ff0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_3(void* const& a_key, void* a_value);
};

void Table_142764ff0::BSTScatterTableBase_GetAtImpl_3(void* const& a_key, void* a_value)
{
	Table_142764ff0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_142764ff0

// @f4 0x142765040
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatt   bstscattertable.h:1133
namespace f4m_142765050 {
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

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_op_assign_6(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_4(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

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
        BSTSmartPointer_op_assign_6(destination, &found->value);
    return result;
}
}   // namespace f4m_142765050

// @f4 0x1427650e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:1133
namespace f4m_1427650f0 {
// BSTScatterTableBase_GetAtImpl_5: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1427650f0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_2(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_5(void* const& a_key, void* a_value);
};

void Table_1427650f0::BSTScatterTableBase_GetAtImpl_5(void* const& a_key, void* a_value)
{
	Table_1427650f0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_2(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1427650f0

// @f4 0x142765140
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTable   bstscattertable.h:1406
namespace f4m_142765150 {
extern "C" void BSFixedString_op_assign(void* self, void* ptr);
extern "C" void BSScript_Variable_Assign(void* self, void* ptr);

extern "C" void BSTScatterTableBase_GetAtImpl_6(void* self, void** ptrPtr, void* r8, void* r9)
{
    void* ptr = *ptrPtr;
    if (ptr != nullptr) {
        BSFixedString_op_assign(r8, ptr);
        BSScript_Variable_Assign(r9, reinterpret_cast<uint8_t*>(*ptrPtr) + 8);
    }
}
}   // namespace f4m_142765150

// @f4 0x142765180
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSScript::Internal::VirtualMachine::LoadedArrayEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTSc   bstscattertable.h:1133
namespace f4m_142765190 {
// BSTScatterTableBase_GetAtImpl_7: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_142765190
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_9(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_7(void* const& a_key, void* a_value);
};

void Table_142765190::BSTScatterTableBase_GetAtImpl_7(void* const& a_key, void* a_value)
{
	Table_142765190* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_9(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_142765190

// @f4 0x142765200
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<BSScript::Internal::AttachedScript>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BS   bstscattertable.h:1133
namespace f4m_142765210 {
extern "C" void BSCRC32_GenerateCRC_2(void* out, void* data, uint32_t len);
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

extern "C" bool BSTScatterTableBase_GetAtImpl_8(Cls_1426ea5a0* self, void** keyPtr, void* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *keyPtr, 0);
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
}   // namespace f4m_142765210

// @f4 0x1427652a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:1133
namespace f4m_1427652b0 {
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

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_op_assign_4(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_9(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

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
        BSTSmartPointer_op_assign_4(destination, &found->value);
    return result;
}
}   // namespace f4m_1427652b0

// @f4 0x142765340
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned    bstscattertable.h:1133
namespace f4m_142765350 {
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

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_op_assign_5(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_10(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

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
        BSTSmartPointer_op_assign_5(destination, &found->value);
    return result;
}
}   // namespace f4m_142765350

// @f4 0x1427653e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned    bstscattertable.h:1133
namespace f4m_1427653f0 {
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

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_op_assign_7(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_11(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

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
        BSTSmartPointer_op_assign_7(destination, &found->value);
    return result;
}
}   // namespace f4m_1427653f0

// @f4 0x142765480
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,unsigned __int64,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1133
namespace f4m_142765490 {
void BSCRC32_GenerateCRC_2(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_12(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_142765490

// @f4 0x142765520
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0333d0192dcba271222b8a769ecf64ba> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142765530 {
struct ScriptString
{
    void* data;
};

struct MessageSource
{
    void* unk00;
    void*** context;
    ScriptString message;

    void Internal_CachedErrorMessageImpl_GetErrorMsg(void* output);
};

extern ScriptString DAT_1458d4170; // empty-message sentinel
extern uint32_t DAT_1458d4178;     // initialisation guard of the sentinel
extern const char DAT_142c4bb83[];
extern const char DAT_14307e820[];

void BSFixedString_ctor_2(ScriptString* string, const char* text);
void BSFixedString_op_shift_left(ScriptString* string, const char* text);
void BSFixedString_op_assign(void* output, ScriptString* string);
void BSScript_FormatError(void* sink, const char* format, int32_t level, char* buffer, uint32_t size);
int atexit_f(void (*callback)());
void QEmptyString_2_destroy_empty_2();

// Returns the cached message, formatting it on first use.
void MessageSource::Internal_CachedErrorMessageImpl_GetErrorMsg(void* output)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message.data == DAT_1458d4170.data)
    {
        char buffer[0x400];
        BSScript_FormatError(**context, DAT_14307e820, 2, buffer, sizeof(buffer));
        BSFixedString_op_shift_left(&message, buffer);
    }
    return BSFixedString_op_assign(output, &message);
}
}   // namespace f4m_142765530

// @f4 0x1427655d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_03937cd3aeb16f62e8fdf01fb07b776b> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427655e0 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern const char DAT_14307f1e0[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_03937cd3aeb16f62e8fdf01fb07b776b>
class CachedErrorMessage_1427655e0 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_03937cd3...>; format "Duplicate array handle 0x%016I64X loaded from array handl...")
void CachedErrorMessage_1427655e0::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, DAT_14307f1e0, **capture);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_1427655e0

// @f4 0x142765680
// BSScript::Internal::CachedErrorMessageImpl<<lambda_09405778e6c90dfad4217962044524a7> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142765690 {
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
void lambda_09405778_op_call(void* owner, StringHandle* name);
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
        lambda_09405778_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142765690

// @f4 0x142765700
// BSScript::Internal::CachedErrorMessageImpl<<lambda_196222729b99521a093bbc916f34a3bb> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142765710 {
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
void lambda_19622272_op_call(void* owner, StringHandle* name);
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
        lambda_19622272_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142765710

// @f4 0x142765780
// BSScript::Internal::CachedErrorMessageImpl<<lambda_199e09d3489a851ba35b83a2b5a4c78a> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142765790 {
struct BSFixedString_142765790 {
    const char* data;
    bool operator==(const BSFixedString_142765790& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_142765790 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern const char DAT_14307e1c8[];
    void QEmptyString_2_destroy_empty_2();
    int atexit(void (*fn)());
    BSFixedString_142765790* BSFixedString_ctor_2(BSFixedString_142765790* self, const char* s);
    void BSStringT_SPrintF_2(void* buf, const char* fmt, const char* arg);
    BSFixedString_142765790* BSFixedString_op_shift_left(BSFixedString_142765790* self, const char* s);
    BSFixedString_142765790* BSFixedString_op_assign(BSFixedString_142765790* self, const BSFixedString_142765790& rhs);
}

struct BSStringT_142765790 {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT_142765790() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : DAT_142c4bb83; }
};

struct CachedErrorMessageImpl_142765790 {
    void* vtbl;
    const char** pStr;
    BSFixedString_142765790 cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x142765790
    void GetErrorMsg(BSFixedString_142765790* arMessage) const;
};

void CachedErrorMessageImpl_142765790::GetErrorMsg(BSFixedString_142765790* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty_2);
    }
    if (cachedMsg == DAT_1458d4170) {
        const char* s = *pStr;
        {
            BSStringT_142765790 b;
            BSStringT_SPrintF_2(&b, DAT_14307e1c8, s);
            const char* c = b.CStr();
            BSFixedString_op_shift_left(const_cast<BSFixedString_142765790*>(&cachedMsg), c);
        }
    }
    BSFixedString_op_assign(arMessage, cachedMsg);
}
}   // namespace f4m_142765790

// @f4 0x142765850
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1bea699fc0d60f626a403b1b5966905d> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142765860 {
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
void lambda_1bea699f_op_call(void* owner, StringHandle* name);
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
        lambda_1bea699f_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142765860

// @f4 0x1427658d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_305d2cc57e463c54eb8f5e94ed3475d0> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427658e0 {
// The interned string this unit builds and returns.  src: reasoned name (BSFixedString)
struct BSFixedString {
    const char* data;  // +0x00
};

// The script struct reference the message names.  src: reasoned name
struct StructReference {
    uint64_t m_uFormId;     // +0x00
};

// The reporter: the object that owns the diagnostic message.  src: reasoned name
struct ErrorContext {
    char pad00[0x08];
    StructReference** provider;  // +0x08
    BSFixedString message;       // +0x10
};

// The empty text an unset message is compared against.  src: string in the executable
extern "C" char DAT_142c4bb83[];

// The "Unable to re-create struct" format text.  src: string in the executable
extern "C" char DAT_14307f120[];

// The interned message the whole program shares, and the flag that guards its
// one-time construction.  src: reasoned name (function-local static)
extern "C" char* DAT_1458d4170;
extern "C" int DAT_1458d4178;

// The runtime's exit-handler table.  src: CRT
extern "C" char QEmptyString_2_destroy_empty[];

// Constructs an interned string from text.  src: reasoned name
extern "C" void BSFixedString_ctor_2(void* self, const char* text);

// Registers the message's destructor with the runtime.  src: CRT
extern "C" int atexit_f(void* table);

// Assigns text to an interned string.  src: reasoned name
extern "C" void BSFixedString_op_shift_left(void* self, const char* text);

// Assigns one interned string to another.  src: reasoned name
extern "C" void BSFixedString_op_assign(void* dest, const void* source);

// Formats text into a buffer.  src: reasoned name
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds the "Unable to re-create struct" diagnostic and hands the caller the
// message.  src: reasoned name
void Internal_CachedErrorMessageImpl_GetErrorMsg_5(ErrorContext* self, void* out)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }

    if (self->message.data == DAT_1458d4170)
    {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, DAT_14307f120,
                         (*self->provider)->m_uFormId);
        BSFixedString_op_shift_left(&self->message, buffer);
    }

    BSFixedString_op_assign(out, &self->message);
}
}   // namespace f4m_1427658e0

// @f4 0x142765980
// BSScript::Internal::CachedErrorMessageImpl<<lambda_313bb6085fdf73625826a32c5e4089ed> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142765990 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern const char DAT_14307f0c0[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_313bb6085fdf73625826a32c5e4089ed>
class CachedErrorMessage_142765990 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_313bb608...>; format "Duplicate struct handle 0x%016I64X loaded from struct han...")
void CachedErrorMessage_142765990::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, DAT_14307f0c0, **capture);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_142765990

// @f4 0x142765a30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3176f3e95b60e72406f3519039d44854> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142765a40 {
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
void lambda_3176f3e9_op_call(void* owner, StringHandle* name);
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
        lambda_3176f3e9_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142765a40

// @f4 0x142765ab0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_37f8c67697c25dce77618cdd8cacf708> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142765ac0 {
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
void lambda_37f8c676_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_7(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_37f8c676_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142765ac0

// @f4 0x142765b30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3a56500349bdb6ec53fce93c8a277463> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142765b40 {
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
void lambda_3a565003_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_8(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_3a565003_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142765b40

// @f4 0x142765bb0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_42ad8da096f4da23888a88ab6daca7dd> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142765bc0 {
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
void lambda_42ad8da0_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_9(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_42ad8da0_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142765bc0

// @f4 0x142765c30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_48fecc7c9fa931e834800d15848059e6> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142765c40 {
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
void lambda_48fecc7c_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_10(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_48fecc7c_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142765c40

// @f4 0x142765cb0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_523ce1a6935cc369bb2a3e6e41db82ae> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142765cc0 {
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
void lambda_523ce1a6_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_11(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_523ce1a6_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142765cc0

// @f4 0x142765d30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5b5da570a496ebbb819cf0ff8b472897> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142765d40 {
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
void lambda_5b5da570_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_12(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_5b5da570_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142765d40

// @f4 0x142765db0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_60beb8b81486c23f3295230a7cd21fc8> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142765dc0 {
struct BSFixedString_142765dc0 {
    const char* data;
    bool operator==(const BSFixedString_142765dc0& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_142765dc0 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern const char DAT_14307e1e0[];
    void QEmptyString_2_destroy_empty_2();
    int atexit(void (*fn)());
    BSFixedString_142765dc0* BSFixedString_ctor_2(BSFixedString_142765dc0* self, const char* s);
    void BSStringT_SPrintF_2(void* buf, const char* fmt, const char* arg);
    BSFixedString_142765dc0* BSFixedString_op_shift_left(BSFixedString_142765dc0* self, const char* s);
    BSFixedString_142765dc0* BSFixedString_op_assign(BSFixedString_142765dc0* self, const BSFixedString_142765dc0& rhs);
}

struct BSStringT_142765dc0 {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT_142765dc0() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : DAT_142c4bb83; }
};

struct CachedErrorMessageImpl_142765dc0 {
    void* vtbl;
    const char** pStr;
    BSFixedString_142765dc0 cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x142765dc0
    void GetErrorMsg(BSFixedString_142765dc0* arMessage) const;
};

void CachedErrorMessageImpl_142765dc0::GetErrorMsg(BSFixedString_142765dc0* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty_2);
    }
    if (cachedMsg == DAT_1458d4170) {
        const char* s = *pStr;
        {
            BSStringT_142765dc0 b;
            BSStringT_SPrintF_2(&b, DAT_14307e1e0, s);
            const char* c = b.CStr();
            BSFixedString_op_shift_left(const_cast<BSFixedString_142765dc0*>(&cachedMsg), c);
        }
    }
    BSFixedString_op_assign(arMessage, cachedMsg);
}
}   // namespace f4m_142765dc0

// @f4 0x142765e80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_616ebea3a9b57e86466dea270db48a56> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142765e90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* BSFixedString_ctor_2(void*, void*);
void* BSFixedString_op_shift_left(void*, void*);
void BSFixedString_op_assign(void*, void*);
void* BSScript_FormatError(void*, void*, int, void*, int);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty_2();

void Internal_CachedErrorMessageImpl_GetErrorMsg_13(Object* apArg1, void* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)DAT_1458d4170)
        {
            BSScript_FormatError(apArg1->m8->m0->m0, apArg1->m8->m8, 1, tmp, 0x400);
            BSFixedString_op_shift_left(&apArg1->m10, tmp);
        }
    }
    BSFixedString_op_assign(apArg2, &apArg1->m10);
}
}   // namespace f4m_142765e90

// @f4 0x142765f30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_65ce5eb2fd29efd6f24701dd6e9e314a> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142765f40 {
struct BSStringPool {
    struct Entry; // src: PDB 1.10.155
};

struct BSStringT_char_1024 { // src: PDB 1.10.155
    char buffer[1024];
    char* pString;
    unsigned int sLen;
    unsigned int sMaxLen;
};

struct CachedErrorMessageImpl_lambda_65ce { // src: PDB 1.10.155
    void* vtable;
    BSStringPool::Entry** Functor; // src: PDB 1.10.155 (offset 0x8, double pointer)
    BSFixedString sCachedValue; // src: PDB 1.10.155 (offset 0x10)
};

// Callee declarations
extern "C" void BSFixedString_ctor_2(BSFixedString* dest, const void* src);
extern "C" void BSFixedString_op_shift_left(BSFixedString* dest, const char* src);
extern "C" void BSFixedString_op_assign(BSFixedString* dest, const BSFixedString* src);
extern "C" BSStringPool::Entry* BSFixedString_QString(BSStringPool::Entry* str);
extern "C" void BSStringT_SPrintF_2(BSStringT_char_1024* dest, const char* format, BSStringPool::Entry* arg);
extern "C" __int64 atexit_f(void (*func)(void));
extern "C" void QEmptyString_2_destroy_empty_2(void);

// Globals (from DECLS.txt)
extern const unsigned char DAT_142c4bb83[];
extern const char DAT_14307efd0[];
extern unsigned __int64 DAT_1458d4170;
extern unsigned int DAT_1458d4178;

// Internal_CachedErrorMessageImpl_GetErrorMsg_14: GetErrorMsg // src: PDB 1.10.155
void Internal_CachedErrorMessageImpl_GetErrorMsg_14(CachedErrorMessageImpl_lambda_65ce* self, BSFixedString* arMessage) {
    const char* pString = (char*)&DAT_142c4bb83;

    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1u;
        BSFixedString_ctor_2((BSFixedString*)&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }

    if (self->sCachedValue.pData == (void*)DAT_1458d4170) {
        BSStringT_char_1024 v6;
        v6.pString = nullptr;
        v6.sLen = 0u;

        BSStringPool::Entry* pTypeName = *self->Functor;
        BSStringPool::Entry* v5 = BSFixedString_QString(pTypeName);
        BSStringT_SPrintF_2(&v6, DAT_14307efd0, v5);

        if (v6.pString != nullptr)
            pString = v6.pString;

        BSFixedString_op_shift_left(&self->sCachedValue, pString);
    }

    BSFixedString_op_assign(arMessage, &self->sCachedValue);
}
}   // namespace f4m_142765f40

// @f4 0x142766000
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6c614d2155dc079018c9aef55ce7213b> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142766010 {
struct ScriptString
{
    void* data;
};

struct LocalizationService;

struct MessageSource
{
    void* dispatch;
    LocalizationService*** context;
    ScriptString message;

    ScriptString* Internal_CachedErrorMessageImpl_GetErrorMsg_15(ScriptString* output);
};

extern ScriptString DAT_1458d4170; // empty-message sentinel
extern uint32_t DAT_1458d4178;     // initialisation guard of the sentinel

void BSFixedString_ctor_2(ScriptString* string, const char* text);
void BSFixedString_op_shift_left(ScriptString* string, const char* text);
ScriptString* BSFixedString_op_assign(ScriptString* output, const ScriptString* string);
void BSScript_FormatError(LocalizationService* localization, const char* source, uint32_t options, char* destination, uint32_t capacity);
int atexit_f(void (*callback)());
void QEmptyString_2_destroy_empty_2();

// Returns the cached message, formatting it on first use.
ScriptString* MessageSource::Internal_CachedErrorMessageImpl_GetErrorMsg_15(ScriptString* output)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, "");
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message.data == DAT_1458d4170.data)
    {
        char buffer[0x400];
        BSScript_FormatError(**context, "Unable to obtain function call information - returning None", 2, buffer, sizeof(buffer));
        BSFixedString_op_shift_left(&message, buffer);
    }
    return BSFixedString_op_assign(output, &message);
}
}   // namespace f4m_142766010

// @f4 0x142766160
// BSScript::Internal::CachedErrorMessageImpl<<lambda_727d175a0b87166e976c6a169bb24f55> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427660c0 {
struct BSFixedString_1427660c0 {
    const char* data;
    bool operator==(const BSFixedString_1427660c0& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_1427660c0 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern const char DAT_14307e1f8[];
    void QEmptyString_2_destroy_empty_2();
    int atexit(void (*fn)());
    BSFixedString_1427660c0* BSFixedString_ctor_2(BSFixedString_1427660c0* self, const char* s);
    void BSStringT_SPrintF_2(void* buf, const char* fmt, const char* arg);
    BSFixedString_1427660c0* BSFixedString_op_shift_left(BSFixedString_1427660c0* self, const char* s);
    BSFixedString_1427660c0* BSFixedString_op_assign(BSFixedString_1427660c0* self, const BSFixedString_1427660c0& rhs);
}

struct BSStringT_1427660c0 {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT_1427660c0() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : DAT_142c4bb83; }
};

struct CachedErrorMessageImpl_1427660c0 {
    void* vtbl;
    const char** pStr;
    BSFixedString_1427660c0 cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x1427660c0
    void GetErrorMsg(BSFixedString_1427660c0* arMessage) const;
};

void CachedErrorMessageImpl_1427660c0::GetErrorMsg(BSFixedString_1427660c0* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty_2);
    }
    if (cachedMsg == DAT_1458d4170) {
        const char* s = *pStr;
        {
            BSStringT_1427660c0 b;
            BSStringT_SPrintF_2(&b, DAT_14307e1f8, s);
            const char* c = b.CStr();
            BSFixedString_op_shift_left(const_cast<BSFixedString_1427660c0*>(&cachedMsg), c);
        }
    }
    BSFixedString_op_assign(arMessage, cachedMsg);
}
}   // namespace f4m_1427660c0

// @f4 0x142766230
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7aa398cdaccc55373dffd32cf1008a9e> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142766190 {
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
void lambda_7aa398cd_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_16(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_7aa398cd_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142766190

// @f4 0x1427662b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7ae6587ca2f2ac6677b89b6271cd5955> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142766210 {
// Engine string handle, stored as one pointer-sized field.
struct BSFixedString {
    const char* handle;
};

struct CachedErrorMessageStandIn {
    void* field_00;
    void*** field_08;
    BSFixedString name;
};

struct FormattedMessageBuffer {
    char text[0x400];
    const char* formatted;
    int length;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern char DAT_142c4bb83[];
extern char DAT_14307ef60[];

void BSFixedString_ctor_2(BSFixedString* message, const char* text);
void BSFixedString_op_shift_left(BSFixedString* message, const char* text);
void atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
void* BSStringT_SPrintF_2(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_op_assign(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_17(CachedErrorMessageStandIn* self, void* name) {
    const char* text = DAT_142c4bb83;
    uint32_t guard = DAT_1458d4178;
    if ((guard & 1) == 0) {
        guard |= 1;
        DAT_1458d4178 = guard;
        BSFixedString_ctor_2(&DAT_1458d4170, text);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (self->name.handle == DAT_1458d4170.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        BSStringT_SPrintF_2(&buffer, DAT_14307ef60, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_op_shift_left(&self->name, text);
    }
    return BSFixedString_op_assign(name, &self->name);
}
}   // namespace f4m_142766210

// @f4 0x142766380
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7d3df9f885eea772d0b9a7fa8e04bd8a> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427662e0 {
// Engine string handle, stored as one pointer-sized field.
struct BSFixedString {
    const char* handle;
};

struct CachedErrorMessageStandIn {
    void* field_00;
    void*** field_08;
    BSFixedString name;
};

struct FormattedMessageBuffer {
    char text[0x400];
    const char* formatted;
    int length;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern char DAT_142c4bb83[];
extern char DAT_14307ee30[];

void BSFixedString_ctor_2(BSFixedString* message, const char* text);
void BSFixedString_op_shift_left(BSFixedString* message, const char* text);
void atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
void* BSStringT_SPrintF_2(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_op_assign(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_18(CachedErrorMessageStandIn* self, void* name) {
    const char* text = DAT_142c4bb83;
    uint32_t guard = DAT_1458d4178;
    if ((guard & 1) == 0) {
        guard |= 1;
        DAT_1458d4178 = guard;
        BSFixedString_ctor_2(&DAT_1458d4170, text);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (self->name.handle == DAT_1458d4170.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        BSStringT_SPrintF_2(&buffer, DAT_14307ee30, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_op_shift_left(&self->name, text);
    }
    return BSFixedString_op_assign(name, &self->name);
}
}   // namespace f4m_1427662e0

// @f4 0x142766450
// BSScript::Internal::CachedErrorMessageImpl<<lambda_82258dc9b4d751c75d44bcf0d3678d6d> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427663b0 {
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
void lambda_82258dc9_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_19(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_82258dc9_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427663b0

// @f4 0x1427664d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_86ddea8a4e72be7b8eb04c3a7a1c175d> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142766430 {
struct Object_14276deb0;

struct String_142766430
{
    const char* data;                     
};

struct SubObject_142766430
{
    uint32_t id;                          
};

struct Object_142766430
{
    uint64_t unk00;                       
    SubObject_142766430* sub;             
    String_142766430 name;                
};

struct FormatBuffer_142766430
{
    char text[0x400];                     
    const char* result;                   
    uint32_t length;                      
};

extern const char DAT_142c4bb83[];
extern char DAT_14307f720[];
extern uint8_t QEmptyString_2_destroy_empty;
extern Object_14276deb0 DAT_1458d4170;
extern uint32_t DAT_1458d4178;

extern "C" {
    void atexit_f(void* target);
    void BSStringT_SPrintF_2(FormatBuffer_142766430* buffer, const char* format, uint32_t value);
    void BSFixedString_ctor_2(Object_14276deb0*,const char*);
    void BSFixedString_op_shift_left(void* self, const char* text);
    void BSFixedString_op_assign(void*,const Object_14276deb0*);
}

void Internal_CachedErrorMessageImpl_GetErrorMsg_20(Object_142766430* object, void* owner)
{
    const char* text = ((char*)&DAT_142c4bb83);

    if (!((*reinterpret_cast<int*>(&DAT_1458d4178)) & 1))
    {
        (*reinterpret_cast<int*>(&DAT_1458d4178)) |= 1;
        BSFixedString_ctor_2((Object_14276deb0*)(reinterpret_cast<uint64_t*>(&DAT_1458d4170)), text);
        atexit_f(reinterpret_cast<uint64_t*>(&QEmptyString_2_destroy_empty));
    }

    if (object->name.data == *(const char**)reinterpret_cast<uint64_t*>(&DAT_1458d4170))
    {
        FormatBuffer_142766430 buffer;
        buffer.result = 0;
        buffer.length = 0;
        BSStringT_SPrintF_2(&buffer, DAT_14307f720, object->sub->id);
        const char* formatted = buffer.result;
        if (formatted)
            text = formatted;
        BSFixedString_op_shift_left(&object->name, text);
    }

    BSFixedString_op_assign(owner, (const Object_14276deb0*)&object->name);
}
}   // namespace f4m_142766430

// @f4 0x1427665a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_897dc3f8fa35add8003d4ec74ce26701> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142766500 {
// Engine string handle, stored as one pointer-sized field.
struct BSFixedString {
    const char* handle;
};

struct CachedErrorMessageStandIn {
    void* field_00;
    void*** field_08;
    BSFixedString name;
};

struct FormattedMessageBuffer {
    char text[0x400];
    const char* formatted;
    int length;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern char DAT_142c4bb83[];
extern char DAT_14307ee30[];

void BSFixedString_ctor_2(BSFixedString* message, const char* text);
void BSFixedString_op_shift_left(BSFixedString* message, const char* text);
void atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
void* BSStringT_SPrintF_2(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_op_assign(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_21(CachedErrorMessageStandIn* self, void* name) {
    const char* text = DAT_142c4bb83;
    uint32_t guard = DAT_1458d4178;
    if ((guard & 1) == 0) {
        guard |= 1;
        DAT_1458d4178 = guard;
        BSFixedString_ctor_2(&DAT_1458d4170, text);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (self->name.handle == DAT_1458d4170.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        BSStringT_SPrintF_2(&buffer, DAT_14307ee30, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_op_shift_left(&self->name, text);
    }
    return BSFixedString_op_assign(name, &self->name);
}
}   // namespace f4m_142766500

// @f4 0x142766670
// BSScript::Internal::CachedErrorMessageImpl<<lambda_8e322d145299d90c86338d331f1312cf> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427665d0 {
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
void lambda_8e322d14_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_22(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_8e322d14_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427665d0

// @f4 0x1427666f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9455d53f6ddf9bb6036f7e3b2c460dbe> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142766650 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern const char DAT_14307f488[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_9455d53f6ddf9bb6036f7e3b2c460dbe>
class CachedErrorMessage_142766650 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_9455d53f...>; format "Unable to load struct 0x%016I64X from save game")
void CachedErrorMessage_142766650::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, DAT_14307f488, **capture);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_142766650

// @f4 0x1427667a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9605dbb6caac1408269ee3684da356a9> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427667b0 {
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
void lambda_9605dbb6_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_23(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_9605dbb6_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427667b0

// @f4 0x142766820
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9c72b51fbcbdda30778ba9cbbd1dab26> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142766830 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern const char DAT_14307f238[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_9c72b51fbcbdda30778ba9cbbd1dab26>
class CachedErrorMessage_142766830 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_9c72b51f...>; format "Unable to re-create array 0x%016I64X")
void CachedErrorMessage_142766830::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, DAT_14307f238, **capture);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_142766830

// @f4 0x1427668d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_be3baeb0cd288915edf499e42c95298d> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427668e0 {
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
void lambda_be3baeb0_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_24(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_be3baeb0_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427668e0

// @f4 0x142766950
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c87d990ee709e3868efa4bc47e3f910c> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142766960 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* BSFixedString_ctor_2(void*, void*);
void* BSFixedString_op_shift_left(void*, void*);
void BSFixedString_op_assign(void*, void*);
void* BSScript_FormatError(void*, void*, int, void*, int);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty_2();

void Internal_CachedErrorMessageImpl_GetErrorMsg_25(Object* apArg1, void* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)DAT_1458d4170)
        {
            BSScript_FormatError(apArg1->m8->m0->m0, apArg1->m8->m8, 2, tmp, 0x400);
            BSFixedString_op_shift_left(&apArg1->m10, tmp);
        }
    }
    BSFixedString_op_assign(apArg2, &apArg1->m10);
}
}   // namespace f4m_142766960

// @f4 0x142766a00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_d269bb3ca57dbb686bb88e6fad76d718> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142766a10 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern const char DAT_14307f040[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_d269bb3ca57dbb686bb88e6fad76d718>
class CachedErrorMessage_142766a10 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_d269bb3c...>; format "Failed to write struct table entry for struct 0x%016I64X ...")
void CachedErrorMessage_142766a10::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, DAT_14307f040, **capture);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_142766a10

// @f4 0x142766ab0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_d3213256c0da41944ac2c7abd30007e5> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142766ac0 {
// Engine string handle, stored as one pointer-sized field.
struct BSFixedString {
    const char* handle;
};

struct CachedErrorMessageStandIn {
    void* field_00;
    void*** field_08;
    BSFixedString name;
};

struct FormattedMessageBuffer {
    char text[0x400];
    const char* formatted;
    int length;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern char DAT_142c4bb83[];
extern char DAT_14307eee0[];

void BSFixedString_ctor_2(BSFixedString* message, const char* text);
void BSFixedString_op_shift_left(BSFixedString* message, const char* text);
void atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
void* BSStringT_SPrintF_2(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_op_assign(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_26(CachedErrorMessageStandIn* self, void* name) {
    const char* text = DAT_142c4bb83;
    uint32_t guard = DAT_1458d4178;
    if ((guard & 1) == 0) {
        guard |= 1;
        DAT_1458d4178 = guard;
        BSFixedString_ctor_2(&DAT_1458d4170, text);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (self->name.handle == DAT_1458d4170.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        BSStringT_SPrintF_2(&buffer, DAT_14307eee0, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_op_shift_left(&self->name, text);
    }
    return BSFixedString_op_assign(name, &self->name);
}
}   // namespace f4m_142766ac0

// @f4 0x142766b80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ece9c0d99a1a8c11fc117563cae02c17> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142766b90 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern const char DAT_14307dc98[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_ece9c0d99a1a8c11fc117563cae02c17>
class CachedErrorMessage_142766b90 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_ece9c0d9...>; format "Failed to write array 0x%016I64X to save game")
void CachedErrorMessage_142766b90::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, DAT_14307dc98, **capture);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_142766b90

// @f4 0x142766c30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f8b52b4df4e95fdb8a0b9e38874d6165> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142766c40 {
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
void lambda_f8b52b4d_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_27(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_f8b52b4d_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142766c40

// @f4 0x142766cb0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_fb99de7700baf0f89fdf3217d5d971e0> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142766cc0 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty_2();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern const char DAT_14307f4b8[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_fb99de7700baf0f89fdf3217d5d971e0>
class CachedErrorMessage_142766cc0 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_fb99de77...>; format "Struct 0x%016I64X not found on load")
void CachedErrorMessage_142766cc0::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, DAT_14307f4b8, **capture);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_142766cc0

// @f4 0x142766f80
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:236
namespace f4m_142766f90 {
// One 24-byte slot of a scatter table; a null next pointer marks it free.
struct ScatterTableEntry
{
    void* key;
    void* value;
    ScatterTableEntry* next;  // +0x10
};

// The counters of a BSTScatterTable (the entries live in the allocator, passed in).
struct ScatterTableHeader
{
    ScatterTableEntry* GetFreeEntry(ScatterTableEntry* entries);

    uint32_t pad00;
    uint32_t capacity;   // +0x04
    uint32_t freeCount;  // +0x08
    uint32_t freeIndex;  // +0x0c
};

// src: reasoned name (BSTScatterTable get_free_entry): walks down from the last free slot to the next unused one.
ScatterTableEntry* ScatterTableHeader::GetFreeEntry(ScatterTableEntry* entries)
{
    ScatterTableEntry* entry = 0;
    if (freeCount)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            ScatterTableEntry* candidate = &entries[freeIndex];
            if (!candidate->next)
                entry = candidate;
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_142766f90

// @f4 0x142767080
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHash   bstscattertable.h:236
namespace f4m_142767090 {
// BSTScatterTableEntry<unsigned___int64, BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UInt64BSTSmartPointerBSScript_Internal_EventRelayBSTSmartPointerIntrusiveRefCountEntry {
    uint64_t key;
    void* value;
    UInt64BSTSmartPointerBSScript_Internal_EventRelayBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UInt64BSTSmartPointerBSScript_Internal_EventRelayBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64BSTSmartPointerBSScript_Internal_EventRelayBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UInt64BSTSmartPointerBSScript_Internal_EventRelayBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64BSTSmartPointerBSScript_Internal_EventRelayBSTSmartPointerIntrusiveRefCountEntry* UInt64BSTSmartPointerBSScript_Internal_EventRelayBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UInt64BSTSmartPointerBSScript_Internal_EventRelayBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UInt64BSTSmartPointerBSScript_Internal_EventRelayBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_142767090

// @f4 0x142767930
// BSTArray<BSScript::Internal::VirtualMachine::QueuedUnbindRefs,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_142767940 {
struct BSScript_Internal_VirtualMachine_QueuedUnbindRefs;  // BSScript::Internal::VirtualMachine::QueuedUnbindRefs

// BSTArray<BSScript::Internal::VirtualMachine::QueuedUnbindRefs, BSTArrayHeapAllocator>
struct BSScript_Internal_VirtualMachine_QueuedUnbindRefsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSScript_Internal_VirtualMachine_QueuedUnbindRefsArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSScript::Internal::VirtualMachine::QueuedUnbindRefs) */);
}
}   // namespace f4m_142767940

// @f4 0x142767bd0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:148
namespace f4m_142767be0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_6()
{
}
}   // namespace f4m_142767be0

// @f4 0x142767bf0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::EventRelay::TargetList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:148
namespace f4m_142767c00 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_142767c00

// @f4 0x142767c20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHash   bstscattertable.h:148
namespace f4m_142767c30 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_12()
{
}
}   // namespace f4m_142767c30

// @f4 0x142767fd0
// BSTCommonStaticMessageQueue<BSScript::Internal::SuspendedStack,128>::Pop   bstmessagequeue.h:298
namespace f4m_142767fe0 {
void BSTCommonStaticMessageQueue_TryPop();

void BSTCommonStaticMessageQueue_Pop(void)
{
    BSTCommonStaticMessageQueue_TryPop();
    return;
}
}   // namespace f4m_142767fe0

// @f4 0x142768040
// BSTCommonStaticMessageQueue<BSScript::Internal::SuspendedStack,128>::Push   bstmessagequeue.h:270
namespace f4m_142768050 {
void BSTCommonStaticMessageQueue_TryPush();

void BSTCommonStaticMessageQueue_Push(void)
{
    BSTCommonStaticMessageQueue_TryPush();
    return;
}
}   // namespace f4m_142768050

// @f4 0x1427682d0
// BSScript::Internal::EventRelay::QHasRelays   bsscriptinternaleventrelay.h:52
namespace f4m_1427682e0 {
// An object with two signed 32-bit values at +0x14 and +0x18.
struct Counter_1427682e0
{
	void* unk00;   // 00
	void* unk08;   // 08
	int unk10;     // 10
	int m_first;   // 14
	int m_second;  // 18

	bool Internal_EventRelay_QHasRelays() const;
};

// True when the two values differ (their difference is not zero).
bool Counter_1427682e0::Internal_EventRelay_QHasRelays() const
{
	return m_first - m_second != 0;
}
}   // namespace f4m_1427682e0

// @f4 0x142768310
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount> >::QKey   bstscattertable.h:1615
namespace f4m_142768320 {
// Returns the object it is given.
void* BSTScatterTableDefaultKVStorage_QKey_2(void* object)
{
    return object;
}
}   // namespace f4m_142768320

// @f4 0x142768320
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::Internal::EventRelay::TargetList,BSTSmartPointerIntrusiveRefCount> >::QKey   bstscattertable.h:1615
namespace f4m_142768330 {
// Returns its argument unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_3(void* object)
{
    return object;
}
}   // namespace f4m_142768330

// @f4 0x142768350
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount> >::QKey   bstscattertable.h:1615
namespace f4m_142768360 {
// Returns the pointer it is given (identity).
void* BSTScatterTableDefaultKVStorage_QKey_6(void* object)
{
    return object;
}
}   // namespace f4m_142768360

// @f4 0x1427683a0
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1427683b0 {
// Returns its argument unchanged.
void* BSTScatterTableEntry_QKey_2(void* object)
{
    return object;
}
}   // namespace f4m_1427683b0

// @f4 0x1427683b0
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::Internal::EventRelay::TargetList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1427683c0 {
// Returns its argument unchanged.
void* BSTScatterTableEntry_QKey_3(void* object)
{
    return object;
}
}   // namespace f4m_1427683c0

// @f4 0x1427683e0
// BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1427683f0 {
struct Obj;

Obj* BSTScatterTableEntry_QKey_6(Obj* self)
{
    return self;
}
}   // namespace f4m_1427683f0

// @f4 0x142768460
// BSScript::Internal::`anonymous namespace'::PreSaveFunctor::QObjectCount   bsscriptinternalvirtualmachine.cpp:251
namespace f4m_142768470 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    int unk10;
};

int Internal_PreSaveFunctor_QObjectCount(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_142768470

// @f4 0x142768500
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::EventRelay::TargetList,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<BSScript   bsthashmap.h:309
namespace f4m_142768510 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_5(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_142768510

// @f4 0x142768520
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned __int64,BSTSmartPointer<BSScript::Inte   bsthashmap.h:309
namespace f4m_142768530 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_7(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_142768530

// @f4 0x142768590
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::EventRelay::TargetList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefa   bstscattertable.h:1243
namespace f4m_1427685a0 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8_1427685a0(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace f4m_1427685a0

// @f4 0x1427685b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:1243
namespace f4m_1427685c0 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8_1427685c0(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace f4m_1427685c0

// @f4 0x1427685e0
// BSScript::Internal::`anonymous namespace'::PreSaveFunctor::QStructCount   bsscriptinternalvirtualmachine.cpp:255
namespace f4m_1427685f0 {
struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

uint32_t Internal_PreSaveFunctor_QStructCount(Object* self)
{
    return self->unk14;
}
}   // namespace f4m_1427685f0

// @f4 0x1427685f0
// BSScript::Internal::`anonymous namespace'::WriteArrayTableFunctor::QSuccess   bsscriptinternalvirtualmachine.cpp:612
namespace f4m_142768600 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

unsigned int Internal_WriteArrayTableFunctor_QSuccess(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_142768600

// @f4 0x142768600
// BSScript::Internal::`anonymous namespace'::WriteArraysFunctor::QSuccess   bsscriptinternalvirtualmachine.cpp:864
namespace f4m_142768610 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

unsigned int Internal_WriteArraysFunctor_QSuccess(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_142768610

// @f4 0x142768610
// BSScript::Internal::`anonymous namespace'::WriteDetachedObjectTableFunctor::QSuccess   bsscriptinternalvirtualmachine.cpp:552
namespace f4m_142768620 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

unsigned int Internal_WriteDetachedObjectTableFunctor_QSuccess(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_142768620

// @f4 0x142768620
// BSScript::Internal::`anonymous namespace'::WriteEventRelayFunctor::QSuccess   bsscriptinternalvirtualmachine.cpp:1055
namespace f4m_142768630 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

unsigned int Internal_WriteEventRelayFunctor_QSuccess(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_142768630

// @f4 0x142768630
// BSScript::Internal::`anonymous namespace'::WriteFunctionMsgFunctor::QSuccess   bsscriptinternalvirtualmachine.cpp:995
namespace f4m_142768640 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int Internal_WriteFunctionMsgFunctor_QSuccess(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_142768640

// @f4 0x142768640
// BSScript::Internal::`anonymous namespace'::WriteObjectTableEntryFunctor::QSuccess   bsscriptinternalvirtualmachine.cpp:443
namespace f4m_142768650 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

unsigned int Internal_WriteObjectTableEntryFunctor_QSuccess(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_142768650

// @f4 0x142768650
// BSScript::Internal::`anonymous namespace'::WriteObjectTableFunctor::QSuccess   bsscriptinternalvirtualmachine.cpp:514
namespace f4m_142768660 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

unsigned int Internal_WriteObjectTableFunctor_QSuccess(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_142768660

// @f4 0x142768660
// BSScript::Internal::`anonymous namespace'::WriteObjectsFunctor::QSuccess   bsscriptinternalvirtualmachine.cpp:829
namespace f4m_142768670 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

unsigned int Internal_WriteObjectsFunctor_QSuccess(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_142768670

// @f4 0x142768670
// BSScript::Internal::`anonymous namespace'::WriteSingleObjectFunctor::QSuccess   bsscriptinternalvirtualmachine.cpp:737
namespace f4m_142768680 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

unsigned int Internal_WriteSingleObjectFunctor_QSuccess(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_142768680

// @f4 0x142768680
// BSScript::Internal::`anonymous namespace'::WriteStackTableFunctor::QSuccess   bsscriptinternalvirtualmachine.cpp:692
namespace f4m_142768690 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int Internal_WriteStackTableFunctor_QSuccess(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_142768690

// @f4 0x142768690
// BSScript::Internal::`anonymous namespace'::WriteStacksFunctor::QSuccess   bsscriptinternalvirtualmachine.cpp:927
namespace f4m_1427686a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

unsigned int Internal_WriteStacksFunctor_QSuccess(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1427686a0

// @f4 0x1427686a0
// BSScript::Internal::`anonymous namespace'::WriteSuspendedStackFunctor::QSuccess   bsscriptinternalvirtualmachine.cpp:1025
namespace f4m_1427686b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int Internal_WriteSuspendedStackFunctor_QSuccess(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1427686b0

// @f4 0x1427686e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:163
namespace f4m_1427686f0 {
extern char DAT_1438becc0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_4() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_4() const
{
    return &DAT_1438becc0;
}
}   // namespace f4m_1427686f0

// @f4 0x142768700
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::EventRelay::TargetList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:163
namespace f4m_142768710 {
extern char DAT_1438bec98;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_6() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_6() const
{
    return &DAT_1438bec98;
}
}   // namespace f4m_142768710

// @f4 0x142768730
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHash   bstscattertable.h:163
namespace f4m_142768740 {
extern char DAT_1438becbc;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_9() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_9() const
{
    return &DAT_1438becbc;
}
}   // namespace f4m_142768740

// @f4 0x142768790
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount> >::QValue   bstscattertable.h:1616
namespace f4m_1427687a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427687a0

// @f4 0x1427687a0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::Internal::EventRelay::TargetList,BSTSmartPointerIntrusiveRefCount> >::QValue   bstscattertable.h:1616
namespace f4m_1427687b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427687b0

// @f4 0x1427687d0
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount> >::QValue   bstscattertable.h:1616
namespace f4m_1427687e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427687e0

// @f4 0x142768820
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_142768830 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142768830

// @f4 0x142768830
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::Internal::EventRelay::TargetList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_142768840 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142768840

// @f4 0x142768860
// BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_142768870 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142768870

// @f4 0x142768f00
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatt   bstscattertable.h:916
namespace f4m_142768f10 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_15(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_4(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_15(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_142768f10

// @f4 0x142769230
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:916
namespace f4m_142769240 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_18(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_7(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_18(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_142769240

// @f4 0x142769670
// BSTSmartPointerIntrusiveRefCount<BSScript::Internal::EventRelay>::Release   bstsmartpointer.h:428
namespace f4m_142769680 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_15(void* item);

// A BSIntrusiveRefCounted container.
struct Shared142769680 {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_Release_2(Shared142769680* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        BSTScatterTableBase_KillTable(shared->contents, BSTScatterTableKernel_NoOpFunctor_15, true);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_142769680

// @f4 0x1427696d0
// BSTSmartPointerIntrusiveRefCount<BSScript::Internal::`anonymous namespace'::ScriptNode>::Release   bstsmartpointer.h:428
namespace f4m_1427696e0 {
class MemoryManager;

struct ReferencedResourceStorag1427696e0 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void Internal_ScriptNode_dtor(ReferencedResourceStorag1427696e0* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1427696e0(ReferencedResourceStorag1427696e0* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        Internal_ScriptNode_dtor(resource);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1427696e0

// @f4 0x142769720
// BSTSmartPointerIntrusiveRefCount<BSScript::Internal::EventRelay::TargetList>::Release   bstsmartpointer.h:428
namespace f4m_142769730 {
// Drops one reference to a shared block; the last reference clears the block's contents (destroying each entry with
// BSTScatterTableKernel_NoOpFunctor_3) and frees it to the heap.

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSTScatterTableKernel_NoOpFunctor_3(void* a_entry);

struct EntryTable
{
	void BSTScatterTableBase_KillTable_7(void (*a_destroy)(void*), bool a_freeMemory);

	uint64_t unk00;  // 00
};

struct SharedBlock
{
	long refCount;     // 00
	uint32_t unk04;    // 04
	uint64_t unk08;    // 08
	EntryTable table;  // 10
};

void BSTSmartPointerIntrusiveRefCount_Release_3(SharedBlock* a_block)
{
	if (a_block && _InterlockedDecrement(&a_block->refCount) == 0) {
		a_block->table.BSTScatterTableBase_KillTable_7(BSTScatterTableKernel_NoOpFunctor_3, true);
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
		DAT_1438cc980.MemoryManager_Deallocate(a_block, false);
	}
}
}   // namespace f4m_142769730

// @f4 0x142769780
// BSTArray<BSScript::Internal::VirtualMachine::QueuedUnbindRefs,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_142769790 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct ScriptObject
{
    uint32_t BSScript_Object_DecRef();
    void BSScript_Object_dtor();
};

// 16-byte array entry holding a counted reference to a script object.
struct ObjectEntry
{
    ScriptObject* object;
    uint64_t unk08;

    void Release()
    {
        ScriptObject* current = object;
        if (current && current->BSScript_Object_DecRef() == 0)
        {
            current->BSScript_Object_dtor();
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(current, false);
        }
    }
};

struct ObjectEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_DestructItems_7(uint32_t index, uint32_t count);
    void BSTArray_Remove(uint32_t index, uint32_t count);
};

// Removes count entries starting at index; removing every entry releases them all in place.
void ObjectEntryArray::BSTArray_Remove(uint32_t index, uint32_t count)
{
    if (count == size)
    {
        ObjectEntry* entries = static_cast<ObjectEntry*>(data);
        if (entries)
        {
            uint32_t entryCount = size;
            for (uint32_t i = 0; i < entryCount; ++i)
            {
                entries->Release();
                ++entries;
            }
            size = 0;
        }
    }
    else
    {
        BSTArray_DestructItems_7(index, count);
        MoveItems(data, index, index + count, size - index - count, sizeof(ObjectEntry));
        size -= count;
    }
}
}   // namespace f4m_142769790

// @f4 0x142769860
// BSTArray<BSScript::Internal::SuspendedStack,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_142769870 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void BSTArray_DestructItems_8();

void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct SharedData_FUN_142703a20 {
    volatile long refCount;

    ~SharedData_FUN_142703a20() throw();

    static void operator delete(void* memory) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }
};

class RefObject_142769870 {
public:
    virtual ~RefObject_142769870() throw();

    volatile long refCount;
};

struct Entry_142769870 {
    SharedData_FUN_142703a20* data;
    RefObject_142769870* object;

};

class EntryArray_142769870
{
public:
    Entry_142769870* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    BSTArrayBase base;          // 0x10

    void BSTArray_Remove_2(uint32_t index, uint32_t count);
};

void EntryArray_142769870::BSTArray_Remove_2(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        if (data)
        {
            Entry_142769870* it = data;
            if (base.size)
            {
                uint64_t i = base.size;
                do
                {
                    RefObject_142769870* o = it->object;
                    if (o && _InterlockedDecrement(&o->refCount) == 0)
                        delete o;
                    SharedData_FUN_142703a20* d = it->data;
                    if (d && _InterlockedDecrement(&d->refCount) == 0)
                        delete d;
                    ++it;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
        return;
    }
    BSTArray_DestructItems_8();
    base.MoveItems(data, index, index + count, base.size - index - count, 16);
    base.size -= count;
}
}   // namespace f4m_142769870

// @f4 0x142769a00
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned __int64,BSTSmartPointer<BSScript::Inte   bsthashmap.h:238
namespace f4m_142769a10 {
struct UnkTable_142769a10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_142769a10
{
    uint64_t unk00;
    UnkTable_142769a10 table;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_5(UnkTable_142769a10* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_3(UnkOwner_142769a10* owner, uint64_t* key)
{
    UnkTable_142769a10* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_5(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_142769a10

// @f4 0x142769a90
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHash   bstscattertable.h:691
namespace f4m_142769aa0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_5(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_3(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_5(self, a, b, c, scratch);
}
}   // namespace f4m_142769aa0

// @f4 0x142769ab0
// BSTArray<BSScript::Internal::SuspendedStack,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_142769ac0 {
// BSTArrayIterator<BSScript::Internal::SuspendedStack>  // src: PDB 1.10.155
struct SuspendedStackIterator { void* pCurrent; };

// BSTArray<BSScript::Internal::SuspendedStack,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct SuspendedStackArray
{
    void* pBuffer;
    unsigned int allocSize;
    unsigned int pad;
    BSTArrayBase base;
};

struct ElementIndex
{
    __int64 value;
    ElementIndex(const SuspendedStackIterator& where, const SuspendedStackArray* array)
        : value(((char*)where.pCurrent - (char*)array->pBuffer) >> 4) {}
};

// BSTArray<BSScript::Internal::SuspendedStack,BSTArrayHeapAllocator>::Remove  // src: PDB 1.10.155
void BSTArray_Remove_2(SuspendedStackArray* array, unsigned int index, unsigned int count);

// Removes the element at the iterator's position and returns the iterator for that index.  // src: PDB 1.10.155
SuspendedStackIterator* BSTArray_RemoveAt(
    SuspendedStackArray* array,
    SuspendedStackIterator* result,
    const SuspendedStackIterator& where)
{
    ElementIndex idx(where, array);
    BSTArray_Remove_2(array, (unsigned int)idx.value, 1u);
    if (array->base.size == 0)
        result->pCurrent = nullptr;
    else
        result->pCurrent = (char*)array->pBuffer + 16 * (uint64_t)(uint32_t)idx.value;
    return result;
}
}   // namespace f4m_142769ac0

// @f4 0x142769c20
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned __int64,BSTSmartPointer<BSScript::Inte   bsthashmap.h:228
namespace f4m_142769c30 {
// BSTHashMapBase_RemoveAt_5: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_142769c30
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_7(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_142769c30
{
	void*           vtbl;   // 00
	Table_142769c30 table;  // 08

	void BSTHashMapBase_RemoveAt_5(void* const& a_key, void* a_value);
};
void Owner_142769c30::BSTHashMapBase_RemoveAt_5(void* const& a_key, void* a_value)
{
	Table_142769c30* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_7(t->entries, hash, a_key, value);
}
}   // namespace f4m_142769c30

// @f4 0x142769ce0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHash   bstscattertable.h:681
namespace f4m_142769cf0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_7(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_3(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_7(a, b, c, d, &value);
}
}   // namespace f4m_142769cf0

// @f4 0x142769fe0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:1442
namespace f4m_142769ff0 {
struct Value
{
    uint64_t data;
};

struct HashEntry
{
    uint64_t key;
    Value value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

struct HashIterator
{
    HashEntry* current;
    HashEntry* end;
};

extern void BSTScatterTableEntry_dtor(HashEntry* entry);
extern void BSTSmartPointer_op_assign_4(Value* destination, Value* source);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry an iterator refers to and returns an iterator at the next occupied entry.
HashIterator* BSTScatterTableBase_RemoveAtImpl_5(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* entry = position->current;
    if (entry) {
        HashEntry* next = entry->next;
        if (next) {
            HashEntry* removed;
            if (next == table->chainEnd) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                HashEntry* bucket = &table->entries[size_t(hash) & (table->capacity - 1)];
                if (bucket != entry) {
                    HashEntry* previous = bucket;
                    while (previous->next != entry)
                        previous = previous->next;
                    previous->next = table->chainEnd;
                }
                removed = entry;
                ++entry;
            } else {
                entry->key = next->key;
                BSTSmartPointer_op_assign_4(&entry->value, &next->value);
                entry->next = next->next;
                if (next < entry)
                    ++entry;
                removed = next;
            }
            BSTScatterTableEntry_dtor(removed);
            ++table->freeCount;
        }
        while (IsEmpty(entry, position->end))
            ++entry;
    }
    HashEntry* last = position->end;
    result->current = entry;
    result->end = last;
    return result;
}
}   // namespace f4m_142769ff0

// @f4 0x14276a0e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:1150
namespace f4m_14276a0f0 {
// BSTScatterTableBase_RemoveAtImpl_6: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_14276a0f0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_7(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_6(void* const& a_key, void* a_value);
};

void Table_14276a0f0::BSTScatterTableBase_RemoveAtImpl_6(void* const& a_key, void* a_value)
{
	Table_14276a0f0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_7(t->entries, hash, a_key, value);
}
}   // namespace f4m_14276a0f0

// @f4 0x14276a6f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:1159
namespace f4m_14276a700 {
struct HashMap_14276a700
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_5(HashMap_14276a700* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_3(HashMap_14276a700* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_2(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_5(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14276a700

// @f4 0x14276b100
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:370
namespace f4m_14276b110 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_15(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_14276b110

// @f4 0x14276b590
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHash   bstscattertable.h:370
namespace f4m_14276b5a0 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_6(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_18(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_6(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_14276b5a0

// @f4 0x14276bd10
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::`anonymous namespace'::ScriptNode,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatt   bstscattertable.h:1077
namespace f4m_14276bd20 {
// Computes a 32-bit hash of an eight-byte key into the first argument.
extern "C" void BSCRC32_GenerateCRC_2(void* outHash, uint64_t key, uint32_t seed);
// Inserts or finds a key in the table; returns true when the entry is ready.
extern "C" bool BSTScatterTableKernel_SetAt_5(void* self, void* table, uint32_t hash, uint64_t* key, void* value, void* out);
// Rebuilds a larger table for the map.
extern "C" void BSTScatterTableBase_Rehash_4(void* self);

struct HashMap {
    char pad[0x20];
    void* table;
};

// Associates a value with a key, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_15(HashMap* self, uint64_t* key, void* value) {
    uint16_t out;
    uint32_t hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, *key, 0);
    uint32_t hash = hashOut;
    while (!BSTScatterTableKernel_SetAt_5(self, self->table, hash, key, value, &out)) {
        BSTScatterTableBase_Rehash_4(self);
    }
}
}   // namespace f4m_14276bd20

// @f4 0x14276bec0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<BSScript::Internal::EventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:1077
namespace f4m_14276bed0 {
struct HashMap_14276bed0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_8(HashMap_14276bed0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_7(HashMap_14276bed0* map);

void BSTScatterTableBase_SetAtImpl_17(HashMap_14276bed0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_8(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_7(map);
}
}   // namespace f4m_14276bed0

// @f4 0x14276c5b0
// BSScript::Internal::VirtualMachine::StackExists   bsscriptinternalvirtualmachine.h:687
namespace f4m_14276c5c0 {
extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* apManager, int32_t* apInitState);
void MemoryManager_Deallocate(void* apManager, void* apMemory, bool abAligned);
void BSScript_Stack_dtor(void* apStack);

namespace BSScript {

struct Stack {
    volatile long uiRefCount;
};

struct StackPtr {
    Stack* pObject;

    void Release() {
        Stack* p = pObject;
        if (p) {
            if (_InterlockedDecrement(&p->uiRefCount) == 0) {
                BSScript_Stack_dtor(p);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, p, false);
            }
        }
    }
};

struct IVirtualMachine {
    virtual void Pad00();
    virtual void Pad01();
    virtual void Pad02();
    virtual void Pad03();
    virtual void Pad04();
    virtual void Pad05();
    virtual void Pad06();
    virtual void Pad07();
    virtual void Pad08();
    virtual void Pad09();
    virtual void Pad0A();
    virtual void Pad0B();
    virtual void Pad0C();
    virtual void Pad0D();
    virtual void Pad0E();
    virtual void Pad0F();
    virtual void Pad10();
    virtual void Pad11();
    virtual bool FindStack(uint32_t auiStackID, StackPtr& arOut);
};

namespace Internal {

class VirtualMachine {
public:
    void* pPad00[3];
    IVirtualMachine kVM;

    bool StackExists(uint32_t auiStackID);
};

// src: PC_PDB_2019 0x14276c5c0
bool VirtualMachine::StackExists(uint32_t auiStackID)
{
    StackPtr kTemp;
    kTemp.pObject = 0;
    bool bResult = kVM.FindStack(auiStackID, kTemp);
    kTemp.Release();
    return bResult;
}

}
}
}   // namespace f4m_14276c5c0

// @f4 0x14276c660
// BSTCommonMessageQueue<BSScript::Internal::FunctionMessage>::TryPop   bstmessagequeue.h:160
namespace f4m_14276c670 {
namespace BSScript
{
    namespace Internal
    {
        struct FunctionMessage;
    }
}

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& aMessage) = 0;
    virtual bool TryPush(const T& aMessage) = 0;
    virtual bool Pop(T& aMessage) = 0;
    virtual bool TryPop(T& aMessage) = 0;
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T>
{
public:
    virtual bool TryPop(T& aMessage);
protected:
    virtual bool DoTryPush(const T& aMessage) = 0;
    virtual bool DoTryPop(T& aMessage) = 0;

    bool TryLock() { bool bLocked = _InterlockedCompareExchange((long*)&uiLock, 1, 0) == 0; return bLocked; }
    void Unlock() { _InterlockedCompareExchange((long*)&uiLock, 0, 1); }

    unsigned int uiLock;       // 0x08
};

// src: PC_PDB_2019 0x14276c670
template <>
bool BSTCommonMessageQueue<BSScript::Internal::FunctionMessage>::TryPop(BSScript::Internal::FunctionMessage& aMessage)
{
    bool bResult = false;
    if (TryLock())
    {
        _mm_mfence();
        bResult = DoTryPop(aMessage);
        _mm_mfence();
        Unlock();
    }
    return bResult;
}
}   // namespace f4m_14276c670

// @f4 0x14276c780
// BSTCommonMessageQueue<BSScript::Internal::FunctionMessage>::TryPush   bstmessagequeue.h:142
namespace f4m_14276c790 {
namespace BSScript { namespace Internal { struct FunctionMessage; } }

struct BSTCommonMessageQueue_FunctionMessage_Vtbl;

class BSTCommonMessageQueue_FunctionMessage {
public:
    virtual ~BSTCommonMessageQueue_FunctionMessage();
    virtual void Push(const BSScript::Internal::FunctionMessage& aMessage);
    virtual bool TryPush(const BSScript::Internal::FunctionMessage& aMessage);
    virtual void Pop(BSScript::Internal::FunctionMessage& aMessage);
    virtual bool TryPop(BSScript::Internal::FunctionMessage& aMessage);
    virtual bool DoTryPush(const BSScript::Internal::FunctionMessage& aMessage);

    volatile long uiLock;
};

struct BSTCommonMessageQueue_FunctionMessage_Vtbl {
    void* slots[5];
    bool (*DoTryPush)(BSTCommonMessageQueue_FunctionMessage* self, const BSScript::Internal::FunctionMessage& aMessage);
};

// src: PC_PDB_2019 0x14276c790
bool BSTCommonMessageQueue_FunctionMessage::TryPush(const BSScript::Internal::FunctionMessage& aMessage)
{
    bool result = false;
    bool acquired = _InterlockedCompareExchange(&uiLock, 1, 0) == 0;
    if (acquired) {
        _mm_mfence();
        result = DoTryPush(aMessage);
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace f4m_14276c790

// @f4 0x14276cbc0
// std::_Func_impl<std::_Callable_obj<<lambda_b16391e4ab5327cbdd6c720c787ed6c8>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14276cbd0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307fbd8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b16391e4ab5327cbdd6c720c787ed6c8>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_b16391e4_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_14307fbd8;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_14276cbd0

// @f4 0x14276cc90
// std::_Func_impl<std::_Callable_obj<<lambda_b16391e4ab5327cbdd6c720c787ed6c8>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14276cca0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b16391e4...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdab16391e4FuncImpl
{
    virtual Lambdab16391e4FuncImpl* _Copy(void* where) = 0;
    virtual Lambdab16391e4FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdab16391e4FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdab16391e4FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14276cca0

// @f4 0x14276ccf0
// std::_Func_impl<std::_Callable_obj<<lambda_b16391e4ab5327cbdd6c720c787ed6c8>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14276cd00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_b16391e4_op_call(void*);

void std_Func_impl_Do_call(Object* apArg1)
{
    lambda_b16391e4_op_call(&apArg1->m8);
}
}   // namespace f4m_14276cd00

// @f4 0x14276cd10
// std::_Callable_base<<lambda_b16391e4ab5327cbdd6c720c787ed6c8>,0>::_Get   xrefwrap:326
namespace f4m_14276cd20 {
// Returns the object it is given.
void* std_Callable_base_Get(void* object)
{
    return object;
}
}   // namespace f4m_14276cd20

// @f4 0x14276cd20
// std::_Callable_base<<lambda_b16391e4ab5327cbdd6c720c787ed6c8>,0>::_Get   xrefwrap:321
namespace f4m_14276cd30 {
void* std_Callable_base_Get_2(void* self) {
    return self;
}
}   // namespace f4m_14276cd30

// @f4 0x14276cd30
// std::_Func_impl<std::_Callable_obj<<lambda_b16391e4ab5327cbdd6c720c787ed6c8>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14276cd40 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14276cd40

// @f4 0x14276cd40
// std::_Func_impl<std::_Callable_obj<<lambda_b16391e4ab5327cbdd6c720c787ed6c8>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14276cd50 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307fbd8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b16391e4ab5327cbdd6c720c787ed6c8>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_b16391e4_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_14307fbd8;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_14276cd50

// @f4 0x14276cdc0
// std::_Func_impl<std::_Callable_obj<<lambda_b16391e4ab5327cbdd6c720c787ed6c8>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14276cdd0 {
// src: reasoned name

extern unsigned char DAT_1438becd0[];

void* std_Func_impl_Target_type()
{
    return DAT_1438becd0;
}
}   // namespace f4m_14276cdd0

// @f4 0x14276cdd0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_b16391e4ab5327cbdd6c720c787ed6c8>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14276cde0 {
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
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14276cde0

// @f4 0x14276d070
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_b16391e4ab5327cbdd6c720c787ed6c8>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14276d080 {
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
}   // namespace f4m_14276d080

// @f4 0x142b48dd0
// BSScript::Internal::`anonymous namespace'::`dynamic initializer for 'sOnInitEventNameC''   bsscriptinternalvirtualmachine.cpp:45
namespace f4m_142b48de0 {
class BSFixedString;

extern BSFixedString sOnInitEventNameC_f;
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void BSScript_Internal_destroy_sOnInitEventNameC();

// src: The initializer's string literal supplies the name.
void InitializeOnInitFixedString()
{
    BSFixedString_ctor_2(&sOnInitEventNameC_f, "OnInit");
    atexit_f(BSScript_Internal_destroy_sOnInitEventNameC);
}
}   // namespace f4m_142b48de0

// @f4 0x142c07a50
// BSScript::Internal::`anonymous namespace'::`dynamic atexit destructor for 'sOnInitEventNameC''
namespace f4m_142c07a60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnInitEventNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Internal_destroy_sOnInitEventNameC() { BSFixedString_dtor(&sOnInitEventNameC_f); }
}   // namespace f4m_142c07a60
