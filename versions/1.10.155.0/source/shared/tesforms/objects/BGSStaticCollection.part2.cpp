#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "Setting.h"

// @f4 0x1402fce30
// BGSStaticCollection::InitItemImpl   bgsstaticcollection.cpp:264
namespace f4m_1402fce40 {
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...);

class TESFile {
public:
    bool GetSmallFile() const;

    char pad00[0x70];
    char cFileName[0x104];
};

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

extern char DAT_1436e25e0[];

template <class Key, class Value>
class BSTScatterTableBase {
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    class iterator {
    public:
        iterator(Entry* apTable, uint32_t auiSize) : pCur(0), pEnd(0)
        {
            if (apTable) {
                pCur = apTable;
                pEnd = apTable + auiSize;
                while (pCur < pEnd ? !pCur->pNext : false)
                    ++pCur;
            }
        }
        iterator(Entry* apEnd) : pCur(apEnd), pEnd(0) {}
        iterator& operator++()
        {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
        bool operator!=(const iterator& aRhs) const { return pCur != aRhs.pCur; }
        Entry* operator->() const { return pCur; }

        Entry* pCur;
        Entry* pEnd;
    };

    ~BSTScatterTableBase();
    BSTScatterTableBase() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator((Entry*)DAT_1436e25e0), pTable(0) {}

    iterator begin() { return iterator(pTable, uiSize); }
    iterator end() { return iterator(pTable ? pTable + uiSize : 0); }

    template <class F>
    __forceinline void ForEach(F& arFunctor)
    {
        iterator it = begin();
        iterator e = end();
        int result = 1;
        for (; it != e && result == 1; ++it)
            result = arFunctor(it->key, it->value);
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
    uint64_t unk18;
    Entry* pTable;
};

template <class T>
class BSSimpleList;

class TESBoundObject;

template <class Key, class Value>
class BSTScatterTable_FUN_140302740 : public BSTScatterTableBase<Key, Value> {
public:
    ~BSTScatterTable_FUN_140302740();
};

template <class Key, class Value>
class BSTHashMap {
public:
    BSTHashMap() {}

    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    uint64_t unk00;
    BSTScatterTable_FUN_140302740<Key, Value> table;
};

class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex);
    void TESForm_SetInitialized(bool abInitialized);

    char pad08[0x08];
    uint32_t uiFormFlags;
    uint32_t uiFormID;
};

class BGSModelMaterialSwap {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void SetModel(const char* apModel);
};

class BGSStaticCollection;

inline bool TestBit(uint32_t auiFlags, int aiBit) { return (auiFlags >> aiBit) & 1; }


class BGSStaticCollection : public TESForm {
public:
    struct REF_COL_DATA;
    typedef BSTHashMap<TESBoundObject*, BSSimpleList<REF_COL_DATA>*> DataMap;

    struct CopyDataFunctor {
        __declspec(noalias) BSContainer::ForEachResult lambda_ecc785d9_op_call(TESBoundObject* apObject, BSSimpleList<REF_COL_DATA>* apList);
        BSContainer::ForEachResult operator()(TESBoundObject* apObject, BSSimpleList<REF_COL_DATA>* apList) { return lambda_ecc785d9_op_call(apObject, apList); }

        BGSStaticCollection* pThis;
    };

    virtual void InitItemImpl();

    char pad18[0x68 - 0x18];
    BGSModelMaterialSwap modelSwap;
    char pad70[0xa8 - 0x70];
    DataMap* pDataMap;
};

extern const char DAT_142c59088[];

// src: PC_PDB_2019 0x1402fce40
void BGSStaticCollection::InitItemImpl()
{
    MemoryContextScope context(0x62);
    if (TestBit(uiFormFlags, 3))
        return;
    char cid[0x104];
    TESFile* pFile = GetFile(0);
    const char* pFileName = pFile ? pFile->cFileName : "NONE";
    uint32_t uiMask = pFile && pFile->GetSmallFile() ? 0xfff : 0xffffff;
    BSsprintf(cid, 0x104, "SCOL\\%s\\CM%08X.NIF", pFileName, uiFormID & uiMask);
    modelSwap.SetModel(cid);
    if (pDataMap) {
        DataMap* pOld = pDataMap;
        pDataMap = new DataMap;
        CopyDataFunctor func = { this };
        pOld->table.ForEach(func);
        delete pOld;
    }
    TESForm_SetInitialized(true);
}
}   // namespace f4m_1402fce40

// @f4 0x1402ff180
// <lambda_e6d70c674457c8c8950a90ff3fb17e47>::operator()   bgsstaticcollection.cpp:700
namespace f4m_1402ff190 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// ---------------------------------------------------------------------------------------------------------------
// Engine memory

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);

static inline void* AllocateFromManager(size_t size, unsigned alignment, bool aligned)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, alignment, aligned);
}

// ---------------------------------------------------------------------------------------------------------------
// Havok memory

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

static inline hkMemoryAllocator& ContainerAllocator() { return hkContainerHeapAllocator_s_alloc; }

struct hkLifoAllocator : hkMemoryAllocator {
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);             // allocateFromNewSlab
    void hkLifoAllocator_slowBlockFree(void* p, int numBytes);     // slowBlockFree

    inline void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 127) & ~127;
        void* ret = m_cur;
        void* nextCur = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextCur <= m_end) {
            m_cur = nextCur;
            return ret;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    inline void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            hkLifoAllocator_slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
    void* m_cachedEmptySlab;
    hkMemoryAllocator* m_slabAllocator;
    hkMemoryAllocator* m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkMemoryRouter {
    static inline hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    hkLifoAllocator m_stack;
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
};

// ---------------------------------------------------------------------------------------------------------------
// Havok reference counting

struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void firstVirtualTableFunction();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    inline void addReference()
    {
        if (m_memSizeAndFlags) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_word;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&m_word, newValue, oldValue) != oldValue);
        }
    }

    inline void removeReference()
    {
        if (m_memSizeAndFlags) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_word;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&m_word, newValue, oldValue) != oldValue);
            if ((newValue & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        long m_word;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

// ---------------------------------------------------------------------------------------------------------------
// Havok containers

template <class T>
struct hkArrayBase {
    static const int CAPACITY_MASK = 0x3fffffff;
    static const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        T* data = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        m_size = 0;
    }

    T& expandOne()
    {
        if (m_size == getCapacity()) {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        }
        ::new (m_data + m_size) T();
        return m_data[m_size++];
    }

    template <class A>
    void pushBack(const A& a)
    {
        if (m_size == getCapacity()) {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        }
        ::new (m_data + m_size) T(a);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
struct hkArray : hkArrayBase<T> {
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
    __forceinline ~hkArray()
    {
        this->clear();
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0) {
            ContainerAllocator().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        }
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

template <class T>
struct hkLocalArray : hkArray<T> {
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        if (capacity) {
            this->m_data = static_cast<T*>(hkMemoryRouter::getInstance().m_stack.fastBlockAlloc(capacity * sizeof(T)));
        } else {
            this->m_data = 0;
        }
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data) {
            this->clear();
        }
        void* memory = m_localMemory;
        int numBytes = (m_initialCapacity * sizeof(T) + 127) & ~127;
        hkMemoryRouter::getInstance().m_stack.fastBlockFree(memory, numBytes);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

// ---------------------------------------------------------------------------------------------------------------
// Havok math

extern __declspec(align(16)) const float DAT_142c72ce0[4];
extern __declspec(align(16)) const float DAT_142c72cf0[4];
extern __declspec(align(16)) const float DAT_142c72d10[4];
extern const float fHk2BSScaleSC;

struct hkVector4f {
    hkVector4f() {}

    inline float getComponent(const float* mask) const
    {
        __m128 selected = _mm_and_ps(_mm_load_ps(mask), m_quad);
        selected = _mm_or_ps(_mm_shuffle_ps(selected, selected, 0x4e), selected);
        selected = _mm_or_ps(_mm_shuffle_ps(selected, selected, 0xb1), selected);
        return _mm_cvtss_f32(selected);
    }

    __m128 m_quad;
};

// ---------------------------------------------------------------------------------------------------------------
// Havok physics data

class hknpShape : public hkReferencedObject {
};
class hknpCompressedMeshShape : public hknpShape {
};

struct hkStringPtr {
    void* m_stringAndFlag;
};
void hkStringPtr_dtor(hkStringPtr* self);          // ~hkStringPtr

void hknpBodyCinfo_ctor(void* self);                 // hknpBodyCinfo::hknpBodyCinfo

struct hknpBodyCinfo {
    hknpBodyCinfo() { hknpBodyCinfo_ctor(this); }
    ~hknpBodyCinfo()
    {
        hkReferencedObject* frame = m_localFrame;
        if (frame)
            frame->removeReference();
        m_localFrame = 0;
        hkStringPtr_dtor(&m_name);
    }

    hknpShape* m_shape;
    unsigned m_reservedBodyId;
    unsigned m_motionId;
    unsigned char m_qualityId;
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo;
    unsigned m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    unsigned long long m_userData;
    __m128 m_position;
    __m128 m_orientation;
    unsigned long long m_spuFlags;
    hkReferencedObject* m_localFrame;
};

struct hknpMaterial;
void hknpMaterial_ctor(hknpMaterial* self);                                  // hknpMaterial::hknpMaterial
hknpMaterial& hknpMaterial_op_assign(hknpMaterial* self, const hknpMaterial& that);   // hknpMaterial::operator=

struct hknpMaterial {
    hknpMaterial() { hknpMaterial_ctor(this); }
    hknpMaterial& operator=(const hknpMaterial& that) { return hknpMaterial_op_assign(this, that); }

    unsigned long long m_fields[10];
};

struct hkReferencedObjectPtr {
    hkReferencedObjectPtr(hkReferencedObject* p)
    {
        if (p)
            p->addReference();
        m_pntr = p;
    }
    hkReferencedObject* m_pntr;
};

class hknpPhysicsSystemData;
hknpPhysicsSystemData* hknpPhysicsSystemData_ctor(void* self);   // hknpPhysicsSystemData::hknpPhysicsSystemData

class hknpPhysicsSystemData : public hkReferencedObject {
public:
    hkArrayBase<hknpMaterial> m_materials;
    hkArrayBase<char> m_motionProperties;
    hkArrayBase<char> m_motionCinfos;
    hkArrayBase<hknpBodyCinfo> m_bodyCinfos;
    hkArrayBase<char> m_constraintCinfos;
    hkArrayBase<hkReferencedObjectPtr> m_referencedObjects;
    void* m_name;
};

extern hknpCompressedMeshShape* bhkUtilFunctions_GenerateCombinedShape(void* arCombinedBodies, hkVector4f& arCombinedBodyPosOUT);

// ---------------------------------------------------------------------------------------------------------------
// Scene graph

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    inline void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    inline void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount;
};

class NiObjectNET : public NiObject {
public:
    char m_reserved[0x50];
};
struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    float x;
    float y;
    float z;
};

class NiAVObject : public NiObjectNET {
public:
    NiPoint3 m_translate;
};
class NiNode : public NiAVObject {
public:
    NiNode(unsigned int uiArrayLength);
};

class NiCollisionObject : public NiObject {
};
class bhkPhysicsSystem;

void NiAVObject_SetCollisionObject(NiAVObject* self, NiCollisionObject* pkCollisionObject);   // NiAVObject::SetCollisionObject
bool NiObjectNET_AddExtraData(NiObjectNET* self, NiExtraData* pkExtra);                   // NiObjectNET::AddExtraData
bhkPhysicsSystem* bhkPhysicsSystem_ctor(void* mem, hknpPhysicsSystemData* data);
NiCollisionObject* bhkNPCollisionObject_ctor(void* mem, unsigned flags, bhkPhysicsSystem* system);
NiExtraData* BSXFlags_ctor(void* mem, unsigned value);

template <class T>
struct NiPointer {
    NiPointer(T* p) : m_pObject(p)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& other)
    {
        m_pObject = other.m_pObject;
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

struct NodeArena {
    NiPointer<NiNode>* BSTObjectArena_Reserve();   // Reserve
};

// ---------------------------------------------------------------------------------------------------------------
// The lambda and its helpers

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

template <class T>
struct BSTArrayIterator {
    BSTArrayIterator(T* p) : m_ptr(p) {}
    BSTArrayIterator& operator++()
    {
        ++m_ptr;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return m_ptr != other.m_ptr; }
    T& operator*() const { return *m_ptr; }

    T* m_ptr;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class Item;
class StaticCollection;

struct CollectLambda {
    unsigned* aLayer;
    BSTArray<Item*>* items;
};

struct CombineLambda {
    hkLocalArray<hknpBodyCinfo>* combinedStaticBodies;
    NodeArena* arena;
    int lambda_2e21cd35_op_call(Item* item);
};

struct BuildLambda {
    StaticCollection* collection;
    NodeArena* arena;
    hknpMaterial* material;
};

void BSTObjectArena_ForEach(StaticCollection* collection, CollectLambda* functor);

// src: PC_PDB_2019 0x1402ff190
int lambda_e6d70c67_op_call(BuildLambda* self, unsigned aLayer)
{
    BSTArray<Item*> items;
    CollectLambda collect = { &aLayer, &items };
    BSTObjectArena_ForEach(self->collection, &collect);

    hkLocalArray<hknpBodyCinfo> combinedStaticBodies(items.size);
    CombineLambda combine = { &combinedStaticBodies, self->arena };
    Item** it = items.size == 0 ? 0 : static_cast<Item**>(items.data);
    Item** end = items.size == 0 ? 0 : static_cast<Item**>(items.data) + items.size;
    Item*** cursor = &it;
    for (; *cursor != end; ++*cursor) {
        if (combine.lambda_2e21cd35_op_call(**cursor) != 1)
            break;
    }

    if (combinedStaticBodies.m_size) {
        hkVector4f combinedBodyPos;
        hknpCompressedMeshShape* colA = bhkUtilFunctions_GenerateCombinedShape(&combinedStaticBodies, combinedBodyPos);
        if (colA) {
            NiNode* nodeMemory = static_cast<NiNode*>(AllocateFromManager(0x140, 16, true));
            NiPointer<NiNode> node(new (nodeMemory) NiNode(0));

            void* dataMemory = hkMemoryRouter::getInstance().m_heap->blockAlloc(0x78);
            hknpPhysicsSystemData* data = dataMemory ? hknpPhysicsSystemData_ctor(dataMemory) : 0;

            hknpBodyCinfo& cinfo = data->m_bodyCinfos.expandOne();
            cinfo.m_shape = colA;
            cinfo.m_collisionFilterInfo = aLayer;
            colA->addReference();
            data->m_referencedObjects.pushBack(colA);
            colA->removeReference();
            colA->removeReference();

            data->m_materials.expandOne() = *self->material;

            void* systemMemory = AllocateFromManager(0x28, 0, false);
            bhkPhysicsSystem* system = systemMemory ? bhkPhysicsSystem_ctor(systemMemory, data) : 0;
            data->removeReference();

            void* collisionMemory = AllocateFromManager(0x30, 0, false);
            NiPointer<NiCollisionObject> collision(collisionMemory ? bhkNPCollisionObject_ctor(collisionMemory, 0, system) : 0);
            NiAVObject_SetCollisionObject(node.m_pObject, collision.m_pObject);

            void* extraMemory = AllocateFromManager(0x20, 0, false);
            NiObjectNET_AddExtraData(node.m_pObject, extraMemory ? BSXFlags_ctor(extraMemory, 2) : 0);

            NodeArena* arena = self->arena;
            NiPoint3 translate;
            translate.x = combinedBodyPos.getComponent(DAT_142c72ce0) * fHk2BSScaleSC;
            translate.y = combinedBodyPos.getComponent(DAT_142c72cf0) * fHk2BSScaleSC;
            translate.z = combinedBodyPos.getComponent(DAT_142c72d10) * fHk2BSScaleSC;
            node.m_pObject->m_translate = translate;

            NiPointer<NiNode>* slot = arena->BSTObjectArena_Reserve();
            if (slot) {
                new (slot) NiPointer<NiNode>(node);
                slot->m_pObject = node.m_pObject;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1402ff190

// @f4 0x1403009d0
// BSResource::EntryDB<BSModelDB::DBTraits>::DemandUserCreate<<lambda_fc72efbd854bd25c192f1686e44bde2e> >   bsresourceentrydb.h:1641
namespace f4m_1403009e0 {

class NiNode : public NiRefObject {
};

class BSFadeNode : public NiNode {
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}

    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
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

    NiPointer& operator=(const NiPointer& arPtr) {
        return operator=(arPtr.m_pObject);
    }
};

namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase {
        uint8_t pad00[0x20];
    };

    struct EntryDBBaseUtil {
        enum RequestAction {
            kAction_None = 0,
            kAction_Create = 1
        };

        static RequestAction DemandUserCreateAction(EntryBase* apEntry);
        static void PostDemandEntryAction(EntryBase* apEntry);
    };

    template <class TTraits>
    class EntryDB {};

    template <class TTraits, class TDB>
    struct EntryDBTraits {
        struct CArgs {};
    };

    template <class TData, class TArgs>
    class Entry : public EntryBase {
    public:
        TData data;
    };

    template <class TEntry, class TDB>
    class RHandleType {
    public:
        TEntry* pEntry;
    };
}

struct BGSStaticCollectionCreateModel;

class BGSStaticCollection {
protected:
    BSFadeNode* Build3D(bool abArg1, bool abArg2) const;

    friend struct BGSStaticCollectionCreateModel;
};

struct BGSStaticCollectionCreateModel {
    const BGSStaticCollection* pThis;
    bool bArg2;
    bool bArg1;

    void operator()(NiPointer<NiNode>& arObject) const {
        arObject = pThis->Build3D(bArg1, bArg2);
    }
};

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelEntryDB;
typedef BSResource::Entry<
    NiPointer<NiNode>,
    BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelEntryDB>::CArgs
> ModelEntry;
typedef BSResource::RHandleType<ModelEntry, ModelEntryDB> ModelHandle;

// src: PC_PDB_2019 0x1403009e0
bool BSResource_EntryDB_DemandUserCreate(
    ModelEntryDB*,
    const ModelHandle& arHandle,
    const BGSStaticCollectionCreateModel& arCreate) {
    bool bResult = false;
    if (arHandle.pEntry) {
        if (BSResource::EntryDBBaseUtil::DemandUserCreateAction(arHandle.pEntry) ==
            BSResource::EntryDBBaseUtil::kAction_Create) {
            NiPointer<NiNode> spObject;
            arCreate(spObject);
            arHandle.pEntry->data = spObject;
            BSResource::EntryDBBaseUtil::PostDemandEntryAction(arHandle.pEntry);
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1403009e0

// @f4 0x140301c50
// ConcreteObjectFormFactory<BGSStaticCollection,37,69,9>::ConcreteObjectFormFactory<BGSStaticCollection,37,69,9>   tesform.h:231
namespace f4m_140301c60 {
// The constructor of ConcreteObjectFormFactory<BGSStaticCollection, 37, 69, 9>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 37 (0x25); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSStaticCollection;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_140301c60 {
public:
    IFormFactory_140301c60(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_140301c60();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_140301c60* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_140301c60 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_140301c60(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSStaticCollection, 37, 69, 9>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_140301c60

// @f4 0x140301ff0
// BGSStaticCollection::RootFacade::RootFacade   bgsstaticcollection.cpp:97
namespace f4m_140302000 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

static inline void* HeapAllocate(uint64_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
}

class Collection_FUN_1427d04c0 {
public:
    Collection_FUN_1427d04c0();
    virtual ~Collection_FUN_1427d04c0();
    uint8_t unk08[0x1b8];
};

class BGSStaticCollection {
public:
    class RootFacade : public Collection_FUN_1427d04c0 {
    public:
        class HandleArray {
        public:
            HandleArray(uint32_t count);
            static void* operator new(size_t size) { return HeapAllocate(size); }
            uint32_t refCount;
            uint32_t unk04;
            void* unk08[3];
        };

        RootFacade(uint32_t count);
        virtual ~RootFacade() {}

        HandleArray* handles;
        void* unk1c8;
    };
};

BGSStaticCollection::RootFacade::RootFacade(uint32_t count)
{
    HandleArray* array = new HandleArray(count);
    handles = array;
    if (array)
        _InterlockedIncrement((long*)&array->refCount);
    unk1c8 = 0;
}
}   // namespace f4m_140302000

// @f4 0x1403023a0
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_1403023b0 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: PC_PDB_2019 0x141b14580
    void Deallocate(void* block);
};

// The base of the scrap-heap page allocators: holds the heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase  // src: PC_PDB_2019 0x141b13890
    ~BSTObjectArenaScrapAllocBase();

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// The page allocator of an object arena: pages from the scrap heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAlloc::Deallocate  // src: PC_PDB_2019 0x141b138c0
    void Deallocate(void* block) const;
};

// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A pointer that holds a reference to a Gamebryo object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    T* object;
};

// src: PC_PDB_2019 (class name)
class NiAVObject : public NiRefObject {
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    typedef T value_type;

    ~BSTObjectArena();

    void ClearFront(bool freePages);
    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::ClearFront(bool freePages)
{
    front->~T();
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<T*>(link)) {
        Page* next = *link;
        if (page == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(page);
            head = next;
        } else {
            *link = this->freePages;
            this->freePages = head;
            head = next;
        }
    }
    --size;
}

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::Clear(bool freePages)
{
    while (size) {
        ClearFront(freePages);
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}

// Frees every item and page.  src: PC_PDB_2019 0x1403023b0
template <>
BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace f4m_1403023b0

// @f4 0x140302890
// ConcreteObjectFormFactory<BGSStaticCollection,37,69,9>::~ConcreteObjectFormFactory<BGSStaticCollection,37,69,9>
namespace f4m_1403028a0 {
// The destructor of ConcreteFormFactory<BGSStaticCollection, 37>: clears the factory slot of form type 37 (0x25), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1403028a0 {
public:
    virtual ~FormFactoryBase_1403028a0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSStaticCollection;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1403028a0 {
public:
    void ConcreteObjectFormFactory_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSStaticCollection, 37>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_1403028a0

// @f4 0x140302940
// hkLocalArray<hknpBodyCinfo>::~hkLocalArray<hknpBodyCinfo>   hklocalarray.h:54
namespace f4m_140302950 {
template <class T> class hkLocalArray : public hkArray<T> {
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }
    ~hkLocalArray();

    T *m_localMemory;
    int m_initialCapacity;
};

class hkLocalFrame : public hkReferencedObject {};

// stand-in: body construction info (0x60 bytes); only the members with destructors are laid out
struct hknpBodyCinfo {
    char m_header[0x20];
    hkStringPtr m_name;
    char m_body[0x30];
    hkRefPtr<const hkLocalFrame> m_localFrame;
};

// src: PC_PDB_2019 0x140302950
template <class T> hkLocalArray<T>::~hkLocalArray() {
    if (wasReallocated() != true) {
        hkArray<T>::clear();
    }
    hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
}

template hkLocalArray<hknpBodyCinfo>::~hkLocalArray();
}   // namespace f4m_140302950

// @f4 0x140302c40
// `anonymous namespace'::QueuedBGSStaticCollection::~QueuedBGSStaticCollection   bgsstaticcollection.cpp:452
namespace f4m_140302c50 {
class NiNode;

template <class T>
class NiPointer;   // NiPointer.h (Gamebryo): the counted node pointer, at global scope

enum IO_TASK_PRIORITY;
enum BS_TASK_STATE;

// The resource system's entry database types this file needs (BSResource/EntryDB.h, BSResource/EntryQueue.h). Not in include/ yet.
namespace BSResource
{
    // One entry of the database: its state word (interlocked) and the link the queues thread it on.
    struct EntryBase
    {
        unsigned int unk00;
        unsigned int unk04;
        unsigned int unk08;
        unsigned int uiState;   // 0x0c: interlocked; ReleaseEntryAction decides on it
        unsigned char unk10[8];
        EntryBase* pNext;   // 0x18
    };

    template <class TDBTraits, class TEntryDB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class TDBTraits>
    class EntryDB;

    template <class T, class TArgs>
    class Entry : public EntryBase
    {
    };

    // A locked list of entries on one queue: spin lock, then the intrusive chain's first and last link.
    template <class T>
    class EntryQueue
    {
    public:
        void Push(T* apEntry);   // EntryQueue<T>::Push, 0x14000e6f0

    private:
        unsigned int uiLock;   // 0x00
        T* pFirst;             // 0x08
        T* pLast;              // 0x10
    };

    class EntryDBBaseUtil
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);   // 0x141b6e100
    };

    class IEntryDB
    {
    public:
        class PostFlushNotify
        {
        public:
            virtual ~PostFlushNotify();   // 0x141b6d090
            virtual bool DoOnNotify() = 0;   // slot 1: BSQueuedResourceCollectionBase overrides it (0x141ca8a50)
            virtual void unresolved_vfunc_2() = 0;   // slot 2: the override at 0x141ca8b50 releases the owning task

        private:
            unsigned char unk68[0x10];   // the notifier's own state
        };
    };
}

// The model database's traits (BSModelDB/BSModelDB.h): its resource is a node model. Not in include/ yet.
namespace BSModelDB
{
    struct DBTraits
    {
        typedef NiPointer<NiNode> T;
    };
}

namespace BSResource
{
    // The model database: released entries wait in a ring of queues until the next flush.
    template <class TDBTraits>
    class EntryDB
    {
    public:
        typedef Entry<typename TDBTraits::T, typename EntryDBTraits<TDBTraits, EntryDB<TDBTraits> >::CArgs> TEntry;
        typedef EntryQueue<TEntry> TReleaseQueue;

        static const unsigned int kNumReleaseQueues = 512;

        unsigned char unk0000[0x88700];   // the entry database (IEntryDB, the entry cache, the streamer): not modelled
        TReleaseQueue releaseQueues[kNumReleaseQueues];   // 0x88700
        unsigned int uiReleaseQueue;   // 0x8b700: the queue the next flush takes
    };
}

// The queued file behind a resource request (QueuedFile.h: an IOTask with a parent) and the queued-resource collection
// that groups requests (BSQueuedResourceCollection.h). The task's own slots are not modelled here. Not in include/ yet.
class QueuedFile
{
public:
    virtual ~QueuedFile();   // 0x141ca7c70
    virtual void Finish();   // 0x141ca7ef0 (slot 3)
    virtual void Cancel(BS_TASK_STATE aeState, void* apResult);   // 0x141ca7f90 (slot 4)
    virtual void Requeue(IO_TASK_PRIORITY aePriority);   // 0x141ca7f00 (slot 7)

private:
    unsigned char unk08[0x58];   // IOTask and QueuedFile fields
};

class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify
{
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abArg);   // 0x141ca8880

protected:
    virtual bool DoOnNotify();   // 0x141ca8a50

private:
    unsigned int unk78;   // 0x78: zeroed by DoOnNotify
    unsigned int uiState;   // 0x7c: 5 when constructed
    bool b80;   // 0x80: true when constructed
    unsigned char unk81[7];
};

template <class TEntryDB>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
private:
    unsigned int unk88;   // 0x88: 0x80000000 when constructed
    unsigned char unk8C[0x34];
    unsigned int uiHandleCount;   // 0xc0: the handle array (BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<48>>) starts here
    unsigned char unkC4[4];
};

namespace BSModelDB
{
    // The queued handles of a model request (BSModelDB/BSModelDB.h).
    class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<DBTraits> >
    {
    public:
        virtual ~QueuedHandles();   // 0x141c8e4a0
    };
}

namespace TESModelDB
{
    // The queued handles of a form's models (TESModelDB/TESModelDB.h): the model database's handles with the form requests.
    class TESQueuedHandles : public BSModelDB::QueuedHandles
    {
    public:
        TESQueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);   // 0x14007a160
        virtual ~TESQueuedHandles() {}

    private:
        int unkC8;   // 0xc8: -1 when constructed
    };
}

namespace
{
    // The queued models of a static collection (Shared/TESForms/Objects/BGSStaticCollection.cpp): the form's queued handles
    // plus the collection's own entry in the model database.
    class QueuedBGSStaticCollection : public TESModelDB::TESQueuedHandles
    {
    public:
        QueuedBGSStaticCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);   // 0x140301ea0
        virtual ~QueuedBGSStaticCollection();   // src: PC_PDB_2019 0x140302c50

    private:
        BSResource::EntryDB<BSModelDB::DBTraits>::TEntry* pEntry;   // 0xd0: the collection's model entry
    };
}

namespace
{
    typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;   // the model database (BSModelDB::DBTraits)
}

extern ModelDB* DAT_1458cd0a0;   // BSResource::EntryDB<BSModelDB::DBTraits>::pinstanceS (not named in the shared map)

QueuedBGSStaticCollection::~QueuedBGSStaticCollection()
{
    ModelDB::TEntry* pQueuedEntry = pEntry;
    if (pQueuedEntry)
    {
        ModelDB* pDB = DAT_1458cd0a0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pQueuedEntry))
        {
            // The queue before the one the next flush takes, wrapping round the ring: (uiReleaseQueue + 512 - 1) & 511.
            // Q14: the mask is written in this form on purpose: as a plain `t & 511` the compiler folds the + 511 into a
            // decrement (`dec`, then `and`), where the game's code keeps `add 511`, then `and 511`.
            unsigned long long t = (unsigned int)(pDB->uiReleaseQueue + 0x1ff);
            const unsigned long long idx = t ^ (t & 0xfffffffffffffe00ull);
            pDB->releaseQueues[idx].Push(pQueuedEntry);
        }
    }
}
}   // namespace f4m_140302c50

// @f4 0x142b636f0
// `anonymous namespace'::`dynamic atexit destructor for 'sStaticCollFactory''
namespace f4m_142b63700 {
// Destroys the global ConcreteFormFactory<BGSStaticCollection, 37>: clears the factory slot of form type 37 (0x25), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b63700 {
public:
    virtual ~FormFactoryBase_142b63700() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSStaticCollection;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b63700 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSStaticCollection (form type 37).
extern ConcreteFormFactory<BGSStaticCollection, 37> sStaticCollFactory_f;

// Destroys the global factory at shutdown.
void destroy_sStaticCollFactory()
{
    sStaticCollFactory_f.ConcreteFormFactory<BGSStaticCollection, 37>::~ConcreteFormFactory();
}
}   // namespace f4m_142b63700
