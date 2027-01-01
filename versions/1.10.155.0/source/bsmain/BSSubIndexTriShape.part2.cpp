#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <new>
#include "BSTArray.h"

// @f4 0x141cd4b60
// BSSubIndexTriShape::CreateClone   bssubindextrishape.cpp:174
namespace f4m_141cd4b70 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern "C" long _InterlockedIncrement(volatile long* addend);
extern "C" long _InterlockedDecrement(volatile long* addend);

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kCamera = 0x3b
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    bool DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        return count != 0;
    }

private:
    volatile long m_uiRefCount;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0x10, true);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, true);
    }

    NiObject* Clone();
};

class NiCloningProcess;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_ptr(nullptr) {}

    NiPointer& operator=(T* fresh)
    {
        T* old = m_ptr;
        if (old != fresh)
        {
            if (fresh)
                fresh->IncRefCount();
            m_ptr = fresh;
            if (old && !old->DecRefCount())
                old->DeleteThis();
        }
        return *this;
    }

    T* operator->() const
    {
        return m_ptr;
    }

private:
    T* m_ptr;
};

class BSGeometrySegmentData : public NiObject
{
};

class BSGeometry : public NiObject
{
public:
    __declspec(nothrow) BSGeometry();

protected:
    unsigned char m_padding[344 - 16];
    unsigned char ucType;

private:
    unsigned char m_tail[352 - 345];
};

class BSTriShape : public BSGeometry
{
public:
    __declspec(nothrow) BSTriShape();
    void CopyMembers(BSTriShape* clone, NiCloningProcess& kCloning);

private:
    unsigned char m_padding[368 - 352];
};

class BSSubIndexTriShape : public BSTriShape
{
public:
    BSSubIndexTriShape()
        : spSegmentData(), pCustomIndexBuffer(nullptr), uiNumCustomIndices(0)
    {
        ucType = 8;
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    NiPointer<BSGeometrySegmentData> spSegmentData;
    void* pCustomIndexBuffer;
    unsigned int uiNumCustomIndices;
    unsigned char m_padding[12];
};

static_assert(sizeof(BSSubIndexTriShape) == 400, "layout");

// src: PC_PDB_2019 0x141cd4b70
NiObject* BSSubIndexTriShape::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kCamera);
    BSSubIndexTriShape* clone = new BSSubIndexTriShape;
    BSTriShape::CopyMembers(clone, kCloning);
    clone->spSegmentData = static_cast<BSGeometrySegmentData*>(spSegmentData->Clone());
    return clone;
}
}   // namespace f4m_141cd4b70

// @f4 0x141cd5390
// <lambda_015c17859f0575e30197519f136997f7>::operator()   bssubindextrishape.cpp:115
namespace f4m_141cd53a0 {
extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(char* apBuffer, uint32_t* apInitFence);

extern "C" BSFixedString BSSegmentDataStorage_TagS;

class BSSegmentData : public NiRefObject
{
public:
    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* m_pObject;
};

class NiExtraData : public NiRefObject
{
public:
    NiExtraData(const BSFixedString& arName);

    BSFixedString m_kName;
};

class BSSegmentDataStorage : public NiExtraData
{
public:
    static void* operator new(size_t aSize)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(aSize, 0, false);
    }

    BSSegmentDataStorage(BSSegmentData* apSegmentData)
        : NiExtraData(BSSegmentDataStorage_TagS)
        , m_spSegmentData(apSegmentData)
    {
    }

    virtual ~BSSegmentDataStorage();

    NiPointer<BSSegmentData> m_spSegmentData;
};

class BSSubIndexTriShape
{
public:
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
    uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    uint64_t m_kField60; uint64_t m_kField68; uint64_t m_kField70; uint64_t m_kField78;
    uint64_t m_kField80; uint64_t m_kField88; uint64_t m_kField90; uint64_t m_kField98;
    uint64_t m_kFieldA0; uint64_t m_kFieldA8; uint64_t m_kFieldB0; uint64_t m_kFieldB8;
    uint64_t m_kFieldC0; uint64_t m_kFieldC8; uint64_t m_kFieldD0; uint64_t m_kFieldD8;
    uint64_t m_kFieldE0; uint64_t m_kFieldE8; uint64_t m_kFieldF0; uint64_t m_kFieldF8;
    uint64_t m_kField100; uint64_t m_kField108; uint64_t m_kField110; uint64_t m_kField118;
    uint64_t m_kField120; uint64_t m_kField128; uint64_t m_kField130; uint64_t m_kField138;
    uint64_t m_kField140; uint64_t m_kField148; uint64_t m_kField150; uint64_t m_kField158;
    uint64_t m_kField160; uint64_t m_kField168;
    BSSegmentData* m_pSegmentData;
};

struct SegmentStorageCreator
{
    BSSubIndexTriShape* m_pShape;

    BSSegmentDataStorage* lambda_015c1785_op_call() const;
};

// src: PC_PDB_2019 0x141cd53a0
BSSegmentDataStorage* SegmentStorageCreator::lambda_015c1785_op_call() const
{
    return new BSSegmentDataStorage(m_pShape->m_pSegmentData);
}
}   // namespace f4m_141cd53a0

// @f4 0x141cd5440
// NiExtraDataContainer::GetOrCreate<<lambda_015c17859f0575e30197519f136997f7> >   niextradata.h:166
namespace f4m_141cd5450 {
class BSReadWriteLock
{
public:
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockCount;
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

class BSAutoWriteLock_141cd5450
{
public:
    explicit BSAutoWriteLock_141cd5450(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSAutoWriteLock_141cd5450()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct SortedEntryList_141cd5450
{
    void** entries;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t count;
    uint32_t unk14;
    BSReadWriteLock lock;
};

int NiExtraDataContainer_FindIndex(SortedEntryList_141cd5450* list, void* key);
void BSTArray_Add(SortedEntryList_141cd5450* list, void* entry);
void NiExtraDataContainer_CheckLargeSize(SortedEntryList_141cd5450* list);
void* lambda_015c1785_op_call(void* data);

void* NiExtraDataContainer_GetOrCreate(SortedEntryList_141cd5450* list, void* key, void* data)
{
    BSAutoWriteLock_141cd5450 guard(&list->lock);
    void* entry;
    int index = NiExtraDataContainer_FindIndex(list, key);
    if (index >= 0)
    {
        entry = list->entries[(uint32_t)index];
    }
    else
    {
        entry = lambda_015c1785_op_call(data);
        if (entry)
        {
            BSTArray_Add(list, entry);
            NiExtraDataContainer_CheckLargeSize(list);
        }
    }
    return entry;
}
}   // namespace f4m_141cd5450
