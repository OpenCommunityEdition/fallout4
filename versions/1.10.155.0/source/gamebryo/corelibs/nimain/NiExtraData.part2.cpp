#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSReadWriteLock.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray_inst.h"

// @f4 0x141b96510
// NiExtraData::CreateObject   niextradata.cpp:321
namespace f4m_141b96520 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, uint32_t* state);
extern void NiObject_ctor(void* obj);
extern void BSFixedString_ctor(void* str);

extern __declspec(thread) int32_t etMemContextS;

struct AutoMemContext {
    int32_t prev;
    AutoMemContext(int32_t ctx) : prev(etMemContextS) { etMemContextS = ctx; }
    ~AutoMemContext() { etMemContextS = prev; }
};

class BSFixedString {
public:
    const char* data;
    BSFixedString() { BSFixedString_ctor(this); }
};

class __declspec(novtable) NiObject {
public:
    NiObject() { NiObject_ctor(this); }
    virtual ~NiObject();
    uint32_t refCount;
};

class NiExtraData : public NiObject {
public:
    BSFixedString name;

    NiExtraData() {}

    static NiObject* CreateObject();  // src: RTTI
};

NiObject* NiExtraData::CreateObject() {
    AutoMemContext ctx(0x3c);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = DAT_1438cc980.Allocate(sizeof(NiExtraData), 0, false);
    if (mem) {
        return new (mem) NiExtraData();
    }
    return nullptr;
}
}   // namespace f4m_141b96520

// @f4 0x141b966f0
// NiExtraDataContainer::Clone   niextradata.cpp:30
namespace f4m_141b96700 {
// src: PC_PDB_2019 0x141b96700
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

class NiCloningProcess;

class NiExtraData : public NiRefObject {
public:
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual NiExtraData* Clone(NiCloningProcess& arCloning);
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual bool CanClone();
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* pObject) : m_pObject(pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

struct ExtraArray : BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator> {
    struct iterator : public BSTArrayIteratorBase {
        NiPointer<NiExtraData>* ptr;
        iterator(NiPointer<NiExtraData>* p) : ptr(p) {}
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
        iterator& operator++() { ++ptr; return *this; }
        NiPointer<NiExtraData>& operator*() const { return *ptr; }
    };
    iterator begin() {
        NiPointer<NiExtraData>* first = 0;
        if (size) {
            first = static_cast<NiPointer<NiExtraData>*>(QBuffer());
        }
        return iterator(first);
    }
    iterator end() {
        NiPointer<NiExtraData>* last;
        if (!size) {
            last = 0;
        } else {
            last = static_cast<NiPointer<NiExtraData>*>(QBuffer()) + size;
        }
        return iterator(last);
    }
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* pLock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* pLock);
struct LockBits { uint32_t uiWriterThread; volatile uint32_t uiLock; };
LockBits* BSReadWriteLock_ctor(BSReadWriteLock* pLock);

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) {
        BSReadWriteLock_LockForRead(pLock);
    }
    ~BSAutoReadLock() {
        if (pLock) {
            BSReadWriteLock_UnlockRead(pLock);
        }
    }

    BSReadWriteLock* pLock;
};

class NiExtraDataContainer {
public:
    __forceinline NiExtraDataContainer(unsigned int uiInitialSize) {
        ExtraA.InitialReserve(
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&ExtraA),
            uiInitialSize,
            sizeof(NiPointer<NiExtraData>));
        *BSReadWriteLock_ctor(&Lock);
    }

    NiExtraDataContainer* Clone(NiCloningProcess& arCloning);

    ExtraArray ExtraA;
    BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x141b96700
NiExtraDataContainer* NiExtraDataContainer::Clone(NiCloningProcess& arCloning) {
    BSAutoReadLock kLock(Lock);

    NiExtraDataContainer* pkClone = 0;
    unsigned int uiCloneable = 0;
    for (auto& rExtra : ExtraA) {
        if (rExtra->CanClone()) {
            uiCloneable++;
        }
    }

    if (uiCloneable) {
        void* pMem = MemoryManager::Instance().Allocate(sizeof(NiExtraDataContainer), 0, false);
        pkClone = pMem ? new (pMem) NiExtraDataContainer(uiCloneable) : 0;

        for (auto& rExtra : ExtraA) {
            if (rExtra && rExtra->CanClone()) {
                NiExtraData* pkCloned = rExtra->Clone(arCloning);
                unsigned int uiIndex = pkClone->ExtraA.AddUninitialized(
                    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&pkClone->ExtraA),
                    pkClone->ExtraA.QAllocSize(),
                    sizeof(NiPointer<NiExtraData>));
                if (uiIndex != static_cast<unsigned int>(-1)) {
                    NiPointer<NiExtraData>* pSlot =
                        static_cast<NiPointer<NiExtraData>*>(pkClone->ExtraA.QBuffer()) + uiIndex;
                    new (pSlot) NiPointer<NiExtraData>(pkCloned);
                }
            }
        }
    }

    return pkClone;
}
}   // namespace f4m_141b96700

// @f4 0x141b969e0
// NiExtraDataContainer::FindIndex   niextradata.cpp:99
namespace f4m_141b969f0 {
// src: PC_PDB_2019 0x141b969f0

class BSFixedString
{
public:
    const char* QString() const;

    const char* m_pcString;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

// Keeps the read lock for as long as the guard lives.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : m_pkLock(apLock)
    {
        m_pkLock->LockForRead();
    }

    ~BSAutoReadLock()
    {
        if (m_pkLock)
        {
            m_pkLock->UnlockRead();
        }
    }

    BSReadWriteLock* m_pkLock;
};

class NiExtraData
{
public:
    uint8_t m_auUnknown00[0x10];
    BSFixedString m_kName;  // +0x10
};

class NiExtraDataContainer
{
protected:
    int FindIndex(const BSFixedString& arKey) const;

public:
    NiExtraData** m_ppkExtraData;     // +0x00
    uint32_t m_uiCapacity;            // +0x08
    uint32_t m_uiUnknown0C;           // +0x0C
    uint32_t m_uiSize;                // +0x10
    uint32_t m_uiUnknown14;           // +0x14
    mutable BSReadWriteLock m_kLock;  // +0x18
};

int NiExtraDataContainer::FindIndex(const BSFixedString& arKey) const
{
    BSAutoReadLock kLock(&m_kLock);
    const char* key = arKey.QString();
    int index = -1;
    for (uint32_t i = 0; i < m_uiSize; ++i)
    {
        NiExtraData* data;
        {
            BSAutoReadLock kArrayLock(&m_kLock);
            data = m_ppkExtraData[i];
        }
        if (data && data->m_kName.QString() == key)
        {
            index = static_cast<int>(i);
            break;
        }
    }
    return index;
}
}   // namespace f4m_141b969f0

// @f4 0x141b96b00
// NiExtraDataContainer::MoveExtras   niextradata.cpp:169
namespace f4m_141b96b10 {
// src: PC_PDB_2019 0x141b96b10

class NiExtraData : public NiRefObject
{
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* apLock);
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* apLock);

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear()
    {
        T* pData = static_cast<T*>(this->data);
        if (pData) {
            uint32_t uiCount = size;
            if (uiCount) {
                unsigned __int64 uiLeft = uiCount;
                do {
                    pData->~T();
                    ++pData;
                } while (--uiLeft);
            }
            size = 0;
        }
    }
};

typedef BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator> ExtraArray;

void BSTArray_AppendTo(ExtraArray* apThis, ExtraArray& arOther);

class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { BSReadWriteLock_LockForWrite(pLock); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            BSReadWriteLock_UnlockWrite(pLock);
    }
    BSReadWriteLock* pLock;
};

class NiExtraDataContainer
{
public:
    void MoveExtras(NiExtraDataContainer& arFrom);

    ExtraArray ExtraA;
    BSReadWriteLock Lock;
};

void NiExtraDataContainer::MoveExtras(NiExtraDataContainer& arFrom)
{
    BSAutoWriteLock kLock(&Lock);
    BSAutoWriteLock kFromLock(&arFrom.Lock);
    BSTArray_AppendTo(&ExtraA, arFrom.ExtraA);
    arFrom.ExtraA.Clear();
}
}   // namespace f4m_141b96b10

// @f4 0x141b96c70
// NiExtraDataContainer::LinkObject   niextradata.cpp:201
namespace f4m_141b96c80 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141b96c80Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's reader/writer lock.  src: PC_PDB_2019 BSReadWriteLock, f4decomp_symbols.json
struct BSReadWriteLock {
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// Locks a BSReadWriteLock for writing through the engine's scoped guard.
template <class T>
struct Unknown141b96c80WritePolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

// A reference-counted engine object.  src: PC_PDB_2019 NiRefObject (layout)
class NiObject {
public:
    virtual ~NiObject();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }

    uint32_t m_uiRefCount;
};

// Extra data attached to a scene graph object.  src: PC_PDB_2019 NiExtraData
class NiExtraData : public NiObject {
};

// Reads and writes scene graph files.  src: f4decomp_symbols.json (NiStream::GetObjectFromLinkID)
class NiStream {
public:
    NiObject* GetObjectFromLinkID();
};

// A NiPointer<NiExtraData>.  src: PC_PDB_2019 (field type)
class Unknown141b96c80Ptr {
public:
    explicit Unknown141b96c80Ptr(NiExtraData* object) : m_pObject(object)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    NiExtraData* m_pObject;
};

// A BSTArray<NiPointer<NiExtraData>> on the heap allocator.
struct Unknown141b96c80Array {
    void Add(NiExtraData* pData)
    {
        Unknown141b96c80Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown141b96c80Ptr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown141b96c80Ptr* slot = static_cast<Unknown141b96c80Ptr*>(allocator.data) + index;
            if (slot) {
                new (slot) Unknown141b96c80Ptr(pData);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The extra data of a scene graph object.  src: PC_PDB_2019 NiExtraDataContainer (layout)
class NiExtraDataContainer {
protected:
    void LinkObject(NiStream& arStream, unsigned int auiNumLinks);

public:
    Unknown141b96c80Array ExtraA;
    BSReadWriteLock Lock;
};

// Resolves the links of the loaded extra data and adds each object to the list.  src: PC_PDB_2019 0x141b96c80
void NiExtraDataContainer::LinkObject(NiStream& arStream, unsigned int auiNumLinks)
{
    BSAutoLock<BSReadWriteLock, Unknown141b96c80WritePolicy> guard(Lock);
    while (auiNumLinks--) {
        NiExtraData* pData = static_cast<NiExtraData*>(arStream.GetObjectFromLinkID());
        ExtraA.Add(pData);
    }
}
}   // namespace f4m_141b96c80

// @f4 0x141b96d60
// NiExtraDataContainer::SaveBinary   niextradata.cpp:216
namespace f4m_141b96d70 {
// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

    private:
        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

// src: Gamebryo (NiObject: slot 42 tells whether the object is saved)
class NiObject
{
public:
    virtual ~NiObject();
    virtual void Unknown008();
    virtual void Unknown010();
    virtual void Unknown018();
    virtual void Unknown020();
    virtual void Unknown028();
    virtual void Unknown030();
    virtual void Unknown038();
    virtual void Unknown040();
    virtual void Unknown048();
    virtual void Unknown050();
    virtual void Unknown058();
    virtual void Unknown060();
    virtual void Unknown068();
    virtual void Unknown070();
    virtual void Unknown078();
    virtual void Unknown080();
    virtual void Unknown088();
    virtual void Unknown090();
    virtual void Unknown098();
    virtual void Unknown0a0();
    virtual void Unknown0a8();
    virtual void Unknown0b0();
    virtual void Unknown0b8();
    virtual void Unknown0c0();
    virtual void Unknown0c8();
    virtual void Unknown0d0();
    virtual void Unknown0d8();
    virtual void Unknown0e0();
    virtual void Unknown0e8();
    virtual void Unknown0f0();
    virtual void Unknown0f8();
    virtual void Unknown100();
    virtual void Unknown108();
    virtual void Unknown110();
    virtual void Unknown118();
    virtual void Unknown120();
    virtual void Unknown128();
    virtual void Unknown130();
    virtual void Unknown138();
    virtual void Unknown140();
    virtual void Unknown148();
    virtual bool IsStreamable() const throw();   // slot 42 (+0x150)
};

// src: Gamebryo (NiExtraData)
class NiExtraData : public NiObject
{
};

// src: Gamebryo (NiBinaryStream: the absolute position at 0x8; slot 6 writes)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual unsigned __int64 Read(void* apBuffer, unsigned __int64 auiBytes);
    virtual unsigned __int64 Write(const void* apBuffer, unsigned __int64 auiBytes) throw();   // slot 6

    // Writes the bytes and advances the position by what was written.
    unsigned __int64 BinaryWrite(const void* apBuffer, unsigned __int64 auiBytes)
    {
        const unsigned __int64 uiWritten = Write(apBuffer, auiBytes);
        uiAbsoluteCurrentPos += uiWritten;
        return uiWritten;
    }

    unsigned __int64 uiAbsoluteCurrentPos;   // 0x08
};

// src: Gamebryo (NiStream: the output stream at 0x3a0; slot 11 saves an object's link id)
class NiStream
{
public:
    virtual ~NiStream();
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
    virtual void SaveLinkID(const NiObject* apObject) throw();   // slot 11 (+0x58)

    char cStreamData[0x3a0 - 0x8];
    NiBinaryStream* pOStr;   // 0x3a0
};

// src: PC_PDB_2019 (NiExtraDataContainer: the extra data at 0x0, its lock at 0x18)
class NiExtraDataContainer
{
protected:
    void SaveBinary(NiStream& arStream);

    BSTArray<NiExtraData*> kExtraData;   // 0x00
    BSReadWriteLock kLock;               // 0x18
};

// Saves the links to the extra data that is saved: their count, then each link.
// src: PC_PDB_2019 0x141b96d70
void NiExtraDataContainer::SaveBinary(NiStream& arStream)
{
    BSAutoReadLock kLocker(&kLock);
    unsigned int uiCount = 0;
    for (BSTArray<NiExtraData*>::iterator it = kExtraData.begin(), itEnd = kExtraData.end(); it != itEnd; ++it)
    {
        if ((*it)->IsStreamable())
            ++uiCount;
    }
    arStream.pOStr->BinaryWrite(&uiCount, sizeof(uiCount));
    if (uiCount)
    {
        for (BSTArray<NiExtraData*>::iterator it = kExtraData.begin(), itEnd = kExtraData.end(); it != itEnd; ++it)
        {
            if (*it && (*it)->IsStreamable())
                arStream.SaveLinkID(*it);
        }
    }
}
}   // namespace f4m_141b96d70
