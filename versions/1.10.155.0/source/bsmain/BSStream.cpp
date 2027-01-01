#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x141cdfb30
// BSStream::ObjectRefRec   bsstream.cpp:185
namespace f4m_141cdfb40 {
namespace BSCRC32 {
    enum ForceCaseMode { kNoForceCase };
    unsigned int GenerateCRC(unsigned int& result, const char* __restrict text,
                             ForceCaseMode mode, unsigned int seed);
}

struct NiRTTI {
    const char* name;
    const NiRTTI* base;
};

extern "C" const NiRTTI NiAVObject_ms_RTTI; // NiAVObject

class NiNode;
class NiAVObject;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiAVObject* AsAVObject();
    virtual NiNode* AsNode();

    static NiObject* DynamicCast(const NiRTTI* type, const NiObject* object)
    {
        if (!object)
            return 0;
        return object->IsKindOf(type) ? const_cast<NiObject*>(object) : 0;
    }

    bool IsKindOf(const NiRTTI* type) const
    {
        for (const NiRTTI* current = GetRTTI(); current; current = current->base) {
            if (current == type)
                return true;
        }
        return false;
    }
};

class NiTimeController;
class NiExtraDataContainer;

class NiObjectNET : public NiObject {
public:
    const BSFixedString& GetName() const { return m_kName; }
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiAVObject : public NiObjectNET {
public:
    unsigned char pad_0028[0x128 - sizeof(NiObjectNET)];
};

class NiNode : public NiAVObject {
public:
    NiPointer<NiAVObject>* children;
    unsigned short capacity;
    unsigned short childCount;
};

template <class Key, class Value, class Policy>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const Key& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, BSCRC32::kNoForceCase, 0);
        return hash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* entries;
};

template <class Key, class Value, class Policy, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Policy> Entry;
    typedef HashPolicy Hasher;
    typedef Allocator Storage;
};

template <class Traits>
struct BSTScatterTableKernel {
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {};

    template <class Functor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value, Functor& onPrevious);

    unsigned int pad_0000;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* sentinel;
    unsigned char pad_0018[8];
    typename Traits::Storage storage;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::Entry Entry;
    typedef typename Traits::Hasher Hasher;
public:
    bool Contains(const Key& key) const
    {
        unsigned int hash = Hasher::Hash(key);
        Entry* entries = storage.entries;
        if (entries) {
            Entry* entry = &entries[(capacity - 1) & hash];
            if (entry && entry->next) {
                do {
                    if (entry->key == key)
                        return true;
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return false;
    }

    void Insert(const Key& key, const Value& value)
    {
        typename Kernel::NoOpPreviousValueFunctor onPrevious;
        unsigned int hash = Hasher::Hash(key);
        while (!SetAt(storage.entries, hash, key, value, onPrevious))
            Rehash();
    }

    // Q14: Keep the removal path inline with the name lookup.
    __forceinline void Remove(const Key& key)
    {
        unsigned int hash = Hasher::Hash(key);
        Entry* entries = storage.entries;
        if (!entries)
            return;
        Entry* entry = &entries[(capacity - 1) & hash];
        if (!entry->next)
            return;

        Entry* previous = 0;
        do {
            if (entry->key == key) {
                Entry* next = entry->next;
                if (next == sentinel) {
                    if (previous)
                        previous->next = sentinel;
                    entry->next = 0;
                } else {
                    entry->next = 0;
                    memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                    unsigned char* p=(unsigned char*)&next->next; *p++=0; *p++=0; *p++=0; *p++=0; *p++=0; *p++=0; *p++=0; *p++=0;
                }
                ++freeCount;
                return;
            }
            previous = entry;
            entry = entry->next;
        } while (entry != sentinel);
    }

private:
    void Rehash();
};

class BSStreamObjectRefMap {
public:
    struct KVSPol {};
    typedef BSTScatterTableEntry<const char*, NiObjectNET*, KVSPol> Entry;
    typedef BSTScatterTableTraits<const char*, NiObjectNET*, KVSPol,
            BSTScatterTableDefaultHashPolicy<const char*>,
            BSTScatterTableHeapAllocator<Entry>, 8> Traits;

    virtual ~BSStreamObjectRefMap();
    BSTScatterTableBase<Traits> objects;
};

class BSNodeReferences;
class BSStream {
public:
    void ObjectRefRec(NiObjectNET* apObject, unsigned int aiLevels);
    unsigned char pad_0000[0x6f8];
    BSStreamObjectRefMap* pObjectRefMap;
    NiPointer<BSNodeReferences> spNodeReferences;
};

// src: PC_PDB_2019 0x141cdfb40
void BSStream::ObjectRefRec(NiObjectNET* apObject, unsigned int aiLevels)
{
    // Q14: Keep the node pointer separate from the value passed to the table by reference.
    NiObjectNET* original = apObject;
    if (!pObjectRefMap)
        return;

    if (original->GetName().QString()) {
        if (aiLevels & 0x80) {
            if (!pObjectRefMap->objects.Contains(original->GetName().QString()))
                pObjectRefMap->objects.Insert(original->GetName().QString(), apObject);
        } else {
            pObjectRefMap->objects.Remove(original->GetName().QString());
        }
    }

    // Only scene nodes can contribute child references.
    if (aiLevels & 0x1f) {
        NiAVObject* avObject = static_cast<NiAVObject*>(NiObject::DynamicCast(&NiAVObject_ms_RTTI, original));
        if (avObject) {
            NiNode* node = original->AsNode();
            if (node && (aiLevels & 1)) {
                unsigned int i = node->childCount;
                while (i) {
                    NiAVObject* child = node->children[--i];
                    if (child && (!(aiLevels & 3) || child->AsNode()))
                        ObjectRefRec(child, aiLevels);
                }
            }
        }
    }
}
}   // namespace f4m_141cdfb40

// @f4 0x141cdfde0
// BSStream::FreeAllObjects   bsstream.cpp:396
namespace f4m_141cdfdf0 {
// The object being reset; its spin lock sits at +0x3a8.
struct Self
{
    unsigned char pad3a8[0x3a8];
    BSSpinLock field3a8;      // 0x3a8
};

extern "C" void NiStream_RemoveAllObjects(void* self);
extern "C" void NiStream_FreeLoadData(void* self);

// Resets the sub-object, clears the lock and tears the rest down.
extern "C" void BSStream_FreeAllObjects(Self* self)
{
    NiStream_RemoveAllObjects(self);
    memset(&self->field3a8, 0, sizeof(self->field3a8));
    NiStream_FreeLoadData(self);
}
}   // namespace f4m_141cdfdf0

// @f4 0x141cdfe10
// BSStream::Load   bsstream.cpp:122
namespace f4m_141cdfe20 {
struct NiBinaryStream {
    virtual ~NiBinaryStream() throw();
};

NiBinaryStream* NiFile_GetFile(const char* apName, int aeMode, uint32_t auiFlags) throw();
void NiStandardizeFilePath(char* apPath) throw();

struct NiStream {
    virtual bool NiStream_Load(NiBinaryStream* apStream) throw();
    uint8_t pad8[0x200];
    char m_acFileName[0x104];
};

struct BSStream : NiStream {
    bool BSStream_Load(const char* apFileName, NiBinaryStream* apStream);
};

struct OwnedStream {
    NiBinaryStream* p;
    OwnedStream() : p(0) {}
    ~OwnedStream() throw() {
        if (p) {
            delete p;
        }
    }
};

bool BSStream::BSStream_Load(const char* apFileName, NiBinaryStream* apStream)
{
    OwnedStream pOwnedStream;
    if (!apStream)
    {
        apStream = NiFile_GetFile(apFileName, 0, 0x2800);
        if (apStream)
        {
            pOwnedStream.p = apStream;
        }
    }
    bool result = false;
    if (apStream)
    {
        if (apFileName)
        {
            strcpy_s(m_acFileName, 0x104, apFileName);
            NiStandardizeFilePath(m_acFileName);
        }
        result = NiStream::NiStream_Load(apStream);
    }
    return result;
}
}   // namespace f4m_141cdfe20

// @f4 0x141cdfed0
// BSStream::Load   bsstream.cpp:154
namespace f4m_141cdfee0 {
void BSStream_Load(void*, void*, int);

void BSStream_Load_2(void* apArg1, void* apArg2)
{
    BSStream_Load(apArg1, apArg2, 0);
}
}   // namespace f4m_141cdfee0

// @f4 0x141cdfee0
// BSStream::Save   bsstream.cpp:163
namespace f4m_141cdfef0 {
// A data source that can be deleted through its virtual destructor.
class Source {
public:
    virtual ~Source() throw();
};

Source* NiFile_GetFile(const char* name, int mode, int flags) throw();

// Owns a source and deletes it when it goes out of scope.
struct SourceHolder {
    SourceHolder(Source* source) throw() : source(source) {}
    ~SourceHolder() throw() { delete source; }

    Source* source;
};

// src: RTTI
class BSStream {
public:
    virtual void Unk00() throw();
    virtual void Unk01() throw();
    virtual void Unk02() throw();
    virtual void Unk03() throw();
    virtual void Unk04() throw();
    virtual void Unk05() throw();
    virtual bool BSStream_Save(const char* name) throw();

    bool NiStream_Save(Source* source) throw();
};

// Opens the named source and reads from it; the source is closed on the way out.
bool BSStream::BSStream_Save(const char* name) throw()
{
    SourceHolder holder(NiFile_GetFile(name, 1, 0x2800));
    if (holder.source) {
        return NiStream_Save(holder.source);
    }
    return false;
}
}   // namespace f4m_141cdfef0

// @f4 0x141ce0190
// BSStream::Load   bsstream.cpp:61
namespace f4m_141ce01a0 {
void NiStream_Load_2();

void BSStream_Load_3(void)
{
    NiStream_Load_2();
    return;
}
}   // namespace f4m_141ce01a0

// @f4 0x141ce01a0
// BSStream::Save   bsstream.cpp:62
namespace f4m_141ce01b0 {
void NiStream_Save_2();

void BSStream_Save_2(void)
{
    NiStream_Save_2();
    return;
}
}   // namespace f4m_141ce01b0

// @f4 0x141ce01b0
// BSStream::Load   bsstream.cpp:64
namespace f4m_141ce01c0 {
void NiStream_Load();

void BSStream_Load_4(void)
{
    NiStream_Load();
    return;
}
}   // namespace f4m_141ce01c0

// @f4 0x141ce01c0
// BSStream::Save   bsstream.cpp:65
namespace f4m_141ce01d0 {
void NiStream_Save();

void BSStream_Save_3(void)
{
    NiStream_Save();
    return;
}
}   // namespace f4m_141ce01d0

// @f4 0x141ce01d0
// BSStream::RegisterLoadersINI   bsstream.cpp:429
namespace f4m_141ce01e0 {
class CreatorMap_141ce0420;

extern char DAT_142c4bc50[];
extern char DAT_142c50118[];
extern char DAT_142c4bb83[];
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

typedef void* (*LoaderFactory_141ce01e0)();

struct LoaderNode_141ce01e0
{
    LoaderNode_141ce01e0* next;                 
    void* unk08;                                
    LoaderFactory_141ce01e0 loader;             
};

struct LoaderRegistry_141ce01e0
{
    virtual void unk00();                                  
    virtual uint32_t unk08(const char* name);              
    virtual bool unk10(const char* name, void* data);      
    void* unk08Data;                                       
    LoaderNode_141ce01e0** nodes;                          
};

extern CreatorMap_141ce0420* NiStream_ms_pkLoaders;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
int NiStream_RegisterLoader(const char* name, LoaderFactory_141ce01e0 factory);

void BSStream_RegisterLoadersINI(const char* filename)
{
    char path[0x104];
    char parserName[0x80];
    char sectionNames[0x1000];

    strcpy_s(path, 0x104, filename);
    size_t pathLength = strlen(path);
    if (pathLength < 4 || path[pathLength - 4] != '.')
    {
        if (path[pathLength - 1] != '\\')
            strcat_s(path, 0x104, DAT_142c4bc50);
        strcat_s(path, 0x104, "Loaders.ini");
    }

    if (GetPrivateProfileStringA("Loaders", 0, DAT_142c50118, sectionNames, 0x400, path) == 0)
        return;

    const char* section = sectionNames;
    if (sectionNames[0] == 0)
        return;

    do
    {
        if (GetPrivateProfileStringA("Loaders", section, DAT_142c4bb83, parserName, 0x80, path) != 0)
        {
            LoaderRegistry_141ce01e0* registry = (*reinterpret_cast<LoaderRegistry_141ce01e0**>(&NiStream_ms_pkLoaders));
            uint32_t index = registry->unk08(parserName);
            for (LoaderNode_141ce01e0* node = registry->nodes[index]; node; node = node->next)
            {
                if (registry->unk10(parserName, node->unk08))
                {
                    LoaderFactory_141ce01e0 factory = node->loader;
                    if (factory)
                    {
                        size_t nameLength = strlen(section);
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        char* name = (char*)MemoryManager_Allocate(&DAT_1438cc980, nameLength + 1, 0, false);
                        strcpy_s(name, nameLength + 1, section);
                        NiStream_RegisterLoader(name, factory);
                    }
                    break;
                }
            }
        }
        section += strlen(section) + 1;
    } while (*section);
}
}   // namespace f4m_141ce01e0

// @f4 0x141ce0410
// BSStream::GetCreatorFunction   bsstream.cpp:409
namespace f4m_141ce0420 {
// src: RTTI
class NiObject;

typedef NiObject* (*CreateFunction_141ce0420)();

struct CreatorItem_141ce0420
{
    CreatorItem_141ce0420* pNext;
    const char* pKey;
    CreateFunction_141ce0420 pfnCreate;
};

class CreatorMap_141ce0420
{
public:
    virtual ~CreatorMap_141ce0420();
    // src: PC_PDB_2019 0x141bbe910
    virtual uint32_t KeyToHashIndex(const char* apKey) const;
    // src: PC_PDB_2019 0x141bbe8a0
    virtual bool IsKeysEqual(const char* apKey1, const char* apKey2) const;

    // src: PC_PDB_2019 0x141bbe5c0
    bool GetAt(const char* apKey, CreateFunction_141ce0420& arValue) const
    {
        uint32_t uiIndex = KeyToHashIndex(apKey);
        CreatorItem_141ce0420* pItem = ppHashTable[uiIndex];
        while (pItem)
        {
            if (IsKeysEqual(apKey, pItem->pKey))
            {
                arValue = pItem->pfnCreate;
                return true;
            }
            pItem = pItem->pNext;
        }
        return false;
    }

    uint32_t uiHashSize;
    CreatorItem_141ce0420** ppHashTable;
};

extern CreatorMap_141ce0420* NiStream_ms_pkLoaders;

// src: RTTI
class BSStream
{
public:
    static NiObject* (*GetCreatorFunction(const char* apObjectName))();
};

// src: PC_PDB_2019 0x141ce0420
NiObject* (*BSStream::GetCreatorFunction(const char* apObjectName))()
{
    CreateFunction_141ce0420 pfnCreate = 0;
    NiStream_ms_pkLoaders->GetAt(apObjectName, pfnCreate);
    return pfnCreate;
}
}   // namespace f4m_141ce0420

// @f4 0x141ce04a0
// BSStream::InitLoaders   bsstream.cpp:74
namespace f4m_141ce04b0 {
class NiObject;
class NiStream;
typedef NiObject* (*ObjectFactory)(NiStream&);
extern __declspec(thread) unsigned int etMemContextS;
void NiStream_RegisterLoader(const char* typeName, ObjectFactory factory);

NiObject* CreateNS_BSReference_Create(NiStream&);
NiObject* CreateNS_BSNodeReferences_Create(NiStream&);
NiObject* CreateNS_BSBound_Create(NiStream&);
NiObject* CreateNS_BSXFlags_Create(NiStream&);
NiObject* CreateNS_BSWindModifier_Create(NiStream&);
NiObject* CreateNS_BSParentVelocityModifier_Create(NiStream&);
NiObject* BSFurnitureMarkerNode_CreateObject(NiStream&);
NiObject* CreateNS_BSInvMarker_Create(NiStream&);
NiObject* CreateNS_BSPSysArrayEmitter_Create(NiStream&);
NiObject* CreateNS_BSWArray_Create(NiStream&);
NiObject* CreateNS_BSDamageStage_Create(NiStream&);
NiObject* CreateNS_BSBlastNode_Create(NiStream&);
NiObject* CreateNS_BSValueNode_Create(NiStream&);
NiObject* CreateNS_BSPSysMultiTargetEmitterCtlr_Create(NiStream&);
NiObject* CreateNS_BSMasterParticleSystem_Create(NiStream&);
NiObject* CreateNS_BSMultiBound_Create(NiStream&);
NiObject* CreateNS_BSMultiBoundNode_Create(NiStream&);
NiObject* CreateNS_BSMultiBoundAABB_Create(NiStream&);
NiObject* CreateNS_BSMultiBoundOBB_Create(NiStream&);
NiObject* CreateNS_BSMultiBoundCapsule_Create(NiStream&);
NiObject* CreateNS_BSMultiBoundSphere_Create(NiStream&);
NiObject* CreateNS_BSDebrisNode_Create(NiStream&);
NiObject* CreateNS_BSPSysStripUpdateModifier_Create(NiStream&);
NiObject* CreateNS_BSPSysSubTexModifier_Create(NiStream&);
NiObject* CreateNS_BSPSysScaleModifier_Create(NiStream&);
NiObject* CreateNS_BSBoneLODExtraData_Create(NiStream&);
NiObject* CreateNS_BSBehaviorGraphExtraData_Create(NiStream&);
NiObject* CreateNS_BSProceduralLightningController_Create(NiStream&);
NiObject* CreateNS_BSLagBoneController_Create(NiStream&);
NiObject* CreateNS_BSNonUniformScaleExtraData_Create(NiStream&);
NiObject* CreateNS_BSSubIndexTriShape_Create(NiStream&);
NiObject* CreateNS_BSCombinedTriShape_Create(NiStream&);
NiObject* CreateNS_BSDistantObjectInstanceDataBlock_Create(NiStream&);

// src: reasoned from the BS class names registered with their factories.
void RegisterBethesdaSceneObjectFactories()
{
    const unsigned int previous = etMemContextS;
    etMemContextS = 9;

    NiStream_RegisterLoader("BSReference", CreateNS_BSReference_Create);
    NiStream_RegisterLoader("BSNodeReferences", CreateNS_BSNodeReferences_Create);
    NiStream_RegisterLoader("BSBound", CreateNS_BSBound_Create);
    NiStream_RegisterLoader("BSXFlags", CreateNS_BSXFlags_Create);
    NiStream_RegisterLoader("BSWindModifier", CreateNS_BSWindModifier_Create);
    NiStream_RegisterLoader("BSParentVelocityModifier", CreateNS_BSParentVelocityModifier_Create);
    NiStream_RegisterLoader("BSFurnitureMarkerNode", BSFurnitureMarkerNode_CreateObject);
    NiStream_RegisterLoader("BSInvMarker", CreateNS_BSInvMarker_Create);
    NiStream_RegisterLoader("BSPSysArrayEmitter", CreateNS_BSPSysArrayEmitter_Create);
    NiStream_RegisterLoader("BSWArray", CreateNS_BSWArray_Create);
    NiStream_RegisterLoader("BSDamageStage", CreateNS_BSDamageStage_Create);
    NiStream_RegisterLoader("BSBlastNode", CreateNS_BSBlastNode_Create);
    NiStream_RegisterLoader("BSValueNode", CreateNS_BSValueNode_Create);
    NiStream_RegisterLoader("BSPSysMultiTargetEmitterCtlr", CreateNS_BSPSysMultiTargetEmitterCtlr_Create);
    NiStream_RegisterLoader("BSMasterParticleSystem", CreateNS_BSMasterParticleSystem_Create);
    NiStream_RegisterLoader("BSMultiBound", CreateNS_BSMultiBound_Create);
    NiStream_RegisterLoader("BSMultiBoundNode", CreateNS_BSMultiBoundNode_Create);
    NiStream_RegisterLoader("BSMultiBoundAABB", CreateNS_BSMultiBoundAABB_Create);
    NiStream_RegisterLoader("BSMultiBoundOBB", CreateNS_BSMultiBoundOBB_Create);
    NiStream_RegisterLoader("BSMultiBoundCapsule", CreateNS_BSMultiBoundCapsule_Create);
    NiStream_RegisterLoader("BSMultiBoundSphere", CreateNS_BSMultiBoundSphere_Create);
    NiStream_RegisterLoader("BSDebrisNode", CreateNS_BSDebrisNode_Create);
    NiStream_RegisterLoader("BSPSysStripUpdateModifier", CreateNS_BSPSysStripUpdateModifier_Create);
    NiStream_RegisterLoader("BSPSysSubTexModifier", CreateNS_BSPSysSubTexModifier_Create);
    NiStream_RegisterLoader("BSPSysScaleModifier", CreateNS_BSPSysScaleModifier_Create);
    NiStream_RegisterLoader("BSBoneLODExtraData", CreateNS_BSBoneLODExtraData_Create);
    NiStream_RegisterLoader("BSBehaviorGraphExtraData", CreateNS_BSBehaviorGraphExtraData_Create);
    NiStream_RegisterLoader("BSProceduralLightningController", CreateNS_BSProceduralLightningController_Create);
    NiStream_RegisterLoader("BSLagBoneController", CreateNS_BSLagBoneController_Create);
    NiStream_RegisterLoader("BSNonUniformScaleExtraData", CreateNS_BSNonUniformScaleExtraData_Create);
    NiStream_RegisterLoader("BSSubIndexTriShape", CreateNS_BSSubIndexTriShape_Create);
    NiStream_RegisterLoader("BSCombinedTriShape", CreateNS_BSCombinedTriShape_Create);
    NiStream_RegisterLoader("BSDistantObjectInstanceDataBlock", CreateNS_BSDistantObjectInstanceDataBlock_Create);

    etMemContextS = previous;
}
}   // namespace f4m_141ce04b0

// @f4 0x141ce0760
// BSStream::LoadStream   bsstream.cpp:248
namespace f4m_141ce0770 {
struct NiRTTI {
    const char* name;      // src: PDB 1.10.155
    const NiRTTI* base;    // src: PDB 1.10.155
};
extern const NiRTTI NiObjectNET_ms_RTTI;

struct NiObject;
struct BSStream;

struct StreamObjectMethods {
    void* saved0[2];
    const NiRTTI* (*GetRTTI)(const NiObject*);
    void* saved3[24];
    void (*LoadObjects)(NiObject*, BSStream*);
    void (*LinkObjects)(NiObject*, BSStream*);
    void* saved29[4];
    void (*PostLinkObjects)(NiObject*, BSStream*);
};

struct NiObject {
    const StreamObjectMethods* methods;
    unsigned char reserved[8];
    const void* name;
};

struct StreamMethods {
    void* saved0[12];
    bool (*Begin)(BSStream*);
    void* saved13[4];
    void (*CompleteLoading)(BSStream*);
};

// src: PDB 1.10.155  (BSStream : NiStream)
struct BSStream {
    bool LoadStream() throw();  // src: PC_PDB_2019 0x141ce0770

    const StreamMethods* methods;
    unsigned char preObjects[0x318];
    NiObject** objects;
    uint32_t objectCount;
    unsigned char progressState[0xac];
    uint32_t loadIndex;
    uint32_t linkIndex;
    uint32_t postLinkIndex;
    unsigned char afterIndices[0x314];
    void* pObjectRefMap;
};

bool NiStream_LoadStream(BSStream*) throw();
void NiStream_RemoveAllObjects(BSStream*) throw();
bool NiStream_LoadRTTI(BSStream*) throw();
void NiStream_LoadObjectGroups(BSStream*) throw();
void NiStream_SetSelectiveUpdateFlagsForOldVersions(BSStream*) throw();
void NiStream_FreeLoadData(BSStream*) throw();
const char* BSFixedString_QString(const void*) throw();
NiObject* BSStream_GetObjectReference(BSStream*, const char*) throw();

static __forceinline bool IsNamedObject(NiObject* object) throw()
{
    for (const NiRTTI* type = object->methods->GetRTTI(object); type != nullptr; type = type->base) {
        if (type == &NiObjectNET_ms_RTTI)
            return true;
    }
    return false;
}

bool BSStream::LoadStream() throw()
{
    if (pObjectRefMap != nullptr) {
        if (!methods->Begin(this))
            return false;

        linkIndex = 0;
        postLinkIndex = 0;
        loadIndex = 0;
        NiStream_RemoveAllObjects(this);
        if (!NiStream_LoadRTTI(this))
            return false;
        NiStream_LoadObjectGroups(this);

        unsigned int count = objectCount;
        for (; loadIndex < count; ++loadIndex) {
            NiObject* object = objects[loadIndex];
            object->methods->LoadObjects(object, this);
        }
        methods->CompleteLoading(this);

        for (; linkIndex < count; ++linkIndex) {
            NiObject* object = objects[linkIndex];
            if (object != nullptr) {
                NiObject* named = IsNamedObject(object) ? object : nullptr;
                if (named != nullptr && BSStream_GetObjectReference(this, BSFixedString_QString(&named->name)) != nullptr)
                    continue;
            }
            object->methods->LinkObjects(object, this);
        }
        for (; postLinkIndex < count; ++postLinkIndex) {
            NiObject* object = objects[postLinkIndex];
            if (object != nullptr) {
                NiObject* named = IsNamedObject(object) ? object : nullptr;
                if (named != nullptr && BSStream_GetObjectReference(this, BSFixedString_QString(&named->name)) != nullptr)
                    continue;
            }
            object->methods->PostLinkObjects(object, this);
        }

        NiStream_SetSelectiveUpdateFlagsForOldVersions(this);
        NiStream_FreeLoadData(this);
        return true;
    }
    return NiStream_LoadStream(this);
}
}   // namespace f4m_141ce0770

// @f4 0x141ce0a90
// BSStream::LoadShaderTextures   bsstream.cpp:493
namespace f4m_141ce0aa0 {
struct Counted_141ce0aa0
{
    virtual void Dummy0();
    virtual void DeleteThis() throw();
    volatile long count;            // 0x08
};

struct Request_141ce0aa0
{
    char data[0x110];
};

struct Source_141ce0aa0;

extern Source_141ce0aa0* scpSuffixes[];     // null-terminated

void BSStream_GetModifiedTextureFilename(Request_141ce0aa0* request, void* context, Source_141ce0aa0* source) throw();
void BSTextureDB_Demand(Request_141ce0aa0* request, Counted_141ce0aa0** result, bool a, uint64_t b, uint32_t c, bool d, bool e, bool f) throw();

void BSStream_LoadShaderTextures(void* unused, void* context, void* unused2)
{
    for (Source_141ce0aa0** it = scpSuffixes; *it; ++it)
    {
        Request_141ce0aa0 request;
        BSStream_GetModifiedTextureFilename(&request, context, *it);
        Counted_141ce0aa0* result = 0;
        BSTextureDB_Demand(&request, &result, true, 0, 0, false, false, true);
        Counted_141ce0aa0* object = result;
        if (object && _InterlockedDecrement(&object->count) == 0)
            object->DeleteThis();
    }
}
}   // namespace f4m_141ce0aa0

// @f4 0x141ce0b50
// BSStream::GetModifiedTextureFilename   bsstream.cpp:555
namespace f4m_141ce0b60 {
class BSStream
{
protected:
    // src: PC_PDB_2019 0x141ce0b60
    static void GetModifiedTextureFilename(char* out, const char* path, const char* suffix);
};

// src: PC_PDB_2019 0x141ce0b60
void BSStream::GetModifiedTextureFilename(char* out, const char* path, const char* suffix)
{
    char filename[0x104];
    strcpy_s(filename, 0x104, path);
    out[0] = 0;

    char* dot = strrchr(filename, '.');
    char* slash = strrchr(filename, '\\');
    char* underscore = strrchr(filename, '_');
    if (slash && underscore && underscore < slash)
        underscore = 0;

    if (dot) {
        char extension[0xa];
        strcpy_s(extension, 0xa, dot);
        if (underscore)
            *underscore = 0;
        *dot = 0;

        if (filename[0] == '\\' || filename[1] == ':' || _strnicmp(filename, "data", 4) == 0) {
            strcpy_s(out, 0x104, filename);
        } else {
            strcpy_s(out, 0x104, "DATA\\");
            strcat_s(out, 0x104, filename);
        }
        strcat_s(out, 0x104, suffix);
        strcat_s(out, 0x104, extension);
    }
}
}   // namespace f4m_141ce0b60

// @f4 0x141ce0cc0
// <lambda_a599df83f462fb7f1be819307c782967>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141ce0cd0 {
struct Resource;
struct ResourcePriorityQueue;

struct ResourceManager
{
    ResourcePriorityQueue& GetPriorityQueue()
    {
        const size_t priorityQueueOffset = 0x200;
        return *reinterpret_cast<ResourcePriorityQueue*>(reinterpret_cast<char*>(this) + priorityQueueOffset);
    }
};

extern ResourceManager* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(ResourcePriorityQueue* queue, Resource* resource, uint32_t priority);

struct SetResourcePriority
{
    uint32_t priority;

    bool lambda_a599df83_op_call(Resource* const& entry) const;
};

bool SetResourcePriority::lambda_a599df83_op_call(Resource* const& entry) const
{
    Resource* resource = entry;
    if (resource)
        BSResource_Streamer_RescheduleEntry(&DAT_1458d0800->GetPriorityQueue(), resource, priority);
    return false;
}
}   // namespace f4m_141ce0cd0

// @f4 0x141ce0d50
// <lambda_e53af82e074ad980d1891ca72ae65c24>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141ce0d60 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_e53af82e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141ce0d60

// @f4 0x141ce0d70
// <lambda_e53af82e074ad980d1891ca72ae65c24>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141ce0d80 {
struct Manager {
    void BSResource_EntryDB_Force(void* item);
};

extern Manager* DAT_1458d0800;

// Hands the item to the manager; always returns true.
bool lambda_e53af82e(void* item)
{
    DAT_1458d0800->BSResource_EntryDB_Force(item);
    return true;
}
}   // namespace f4m_141ce0d80

// @f4 0x141ce0da0
// BSTScatterTableKernel<BSTScatterTableTraits<char const *,NiObjectNET *,BSStreamObjectRefMap::KVSPol,BSTScatterTableDefaultHashPolicy<char const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<cha   bstscattertable.h:606
namespace f4m_141ce0db0 {
struct ScatterTableEntry141ce0db0
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry141ce0db0* next;
};

struct ScatterTable141ce0db0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141ce0db0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_141ce0db0(ScatterTable141ce0db0* table, ScatterTableEntry141ce0db0* entries, uint32_t hash, const uint64_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141ce0db0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141ce0db0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry141ce0db0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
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
}   // namespace f4m_141ce0db0

// @f4 0x141ce0e80
// BSTScatterTableKernel<BSTScatterTableTraits<char const *,NiObjectNET *,BSStreamObjectRefMap::KVSPol,BSTScatterTableDefaultHashPolicy<char const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<cha   bstscattertable.h:342
namespace f4m_141ce0e90 {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool BSTScatterTableKernel_GetAt(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_141ce0e90

// @f4 0x141ce0ef0
// BSTScatterTableKernel<BSTScatterTableTraits<char const *,NiObjectNET *,BSStreamObjectRefMap::KVSPol,BSTScatterTableDefaultHashPolicy<char const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<cha   bstscattertable.h:438
namespace f4m_141ce0f00 {
// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; QString 0x141b41fe0)
class BSFixedString
{
public:
    const char* QString() const throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does

    void* pData;
};

class NiObject : public NiRefObject
{
};

class NiTimeController;
class NiExtraDataContainer;

// src: PC_PDB_2019 (NiObjectNET: the object's name at +0x10)
class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;                 // 0x10
    NiTimeController* m_spControllers;     // 0x18
    NiExtraDataContainer* pExtra;          // 0x20
};

namespace BSCRC32
{
enum ForceCaseMode
{
    FORCE_NONE
};
unsigned int GenerateCRC(unsigned int& auiCRC, const char* __restrict apData, ForceCaseMode aeMode, unsigned int auiLength);   // the map spells the pointer __restrict
}

// src: PC_PDB_2019 (BSStreamObjectRefMap::KVSPol: the entry's key is its object's name)
class BSStreamObjectRefMap
{
public:
    struct KVSPol
    {
    };
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry;

// An object reference map entry: the key is the object's name string (24 bytes: key, value, next).
template <>
struct BSTScatterTableEntry<const char*, NiObjectNET*, BSStreamObjectRefMap::KVSPol>
{
    BSTScatterTableEntry(const char* const&, NiObjectNET* apValue, BSTScatterTableEntry* apNext)
        : key(apValue->m_kName.QString()), value(apValue), pNext(apNext)
    {
    }

    const char* key;
    NiObjectNET* value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, BSCRC32::FORCE_NONE, 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<const char*, NiObjectNET*, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<const char*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const char*, NiObjectNET*, BSStreamObjectRefMap::KVSPol> >, 8>
    ObjectRefMapTraits_t;
typedef BSTScatterTableKernel<ObjectRefMapTraits_t> ObjectRefMapKernel_t;

// src: PC_PDB_2019 0x141ce0f00
template bool ObjectRefMapKernel_t::SetAt<ObjectRefMapKernel_t::NoOpPreviousValueFunctor>(
    ObjectRefMapKernel_t::Entry* apTable, unsigned int auiHashValue, const ObjectRefMapKernel_t::Key& aKey, const ObjectRefMapKernel_t::Value& aValue, ObjectRefMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace f4m_141ce0f00

// @f4 0x141ce1050
// BSTScatterTableBase<BSTScatterTableTraits<char const *,NiObjectNET *,BSStreamObjectRefMap::KVSPol,BSTScatterTableDefaultHashPolicy<char const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<char    bstscattertable.h:1058
namespace f4m_141ce1060 {
struct Owner_141ce1060 {
    uint8_t unk00[0x20];
    void* unk20;
};

void BSCRC32_GenerateCRC(uint32_t* out, void* source, uint32_t zero1, uint32_t zero2);
bool BSTScatterTableKernel_SetAt(Owner_141ce1060* owner, void* unk20, uint32_t count, void* source, void* arg1, void* arg2);
void BSTScatterTableBase_Rehash(Owner_141ce1060* owner);

void BSTScatterTableBase_SetAtImpl(Owner_141ce1060* owner, void* source, void* arg1, void* arg2)
{
    uint32_t count;
    uint32_t* out = &count;
    BSCRC32_GenerateCRC(out, *(void**)source, 0, 0);

    const uint32_t total = count;
    void* unk = owner->unk20;
    bool ok = BSTScatterTableKernel_SetAt(owner, unk, total, source, arg1, arg2);

    for (;;)
    {
        if (ok)
            return;

        BSTScatterTableBase_Rehash(owner);
        ok = BSTScatterTableKernel_SetAt(owner, owner->unk20, total, source, arg1, arg2);
    }
}
}   // namespace f4m_141ce1060

// @f4 0x141ce10f0
// BSTScatterTableEntry<char const *,NiObjectNET *,BSStreamObjectRefMap::KVSPol>::BSTScatterTableEntry<char const *,NiObjectNET *,BSStreamObjectRefMap::KVSPol>   bstscattertable.h:70
namespace f4m_141ce1100 {
struct Source_141ce1100
{
    uint8_t unk00[0x10];
    uint8_t name[8]; // 0x10
};

void* BSFixedString_QString(const void* name);

struct Entry_141ce1100
{
    Entry_141ce1100* BSTScatterTableEntry_ctor(void* owner, void* unused, Source_141ce1100* source); // constructor

    void*             name;   // 0x00
    Source_141ce1100* source; // 0x08
    void*             owner;  // 0x10
};

Entry_141ce1100* Entry_141ce1100::BSTScatterTableEntry_ctor(void* o, void* unused, Source_141ce1100* s)
{
    name = BSFixedString_QString(s->name);
    source = s;
    owner = o;
    return this;
}
}   // namespace f4m_141ce1100

// @f4 0x141ce1140
// BSStreamObjectRefMap::KVSPol<char const *,NiObjectNET *>::KVSPol<char const *,NiObjectNET *>   bsstream.h:88
namespace f4m_141ce1150 {
// Resolves the value stored in the sub-object.  src: reasoned name
extern "C" void* BSFixedString_QString(void* aSub);

// The owner of the sub-object.  src: reasoned name
struct Owner
{
    char pad000[0x10];
    char m_sub[0x10];  // 0x10
};

// The two-word result.  src: reasoned name
struct Result
{
    void* m_p0;  // 0x00
    void* m_p8;  // 0x08
};

// Resolves the value and fills the result.
// src: reasoned name
Result* BSStreamObjectRefMap_KVSPol_ctor(Result* result, void* a2, Owner* a3)
{
    void* value = BSFixedString_QString(a3->m_sub);
    result->m_p0 = value;
    result->m_p8 = a3;
    return result;
}
}   // namespace f4m_141ce1150

// @f4 0x141ce1180
// NiTArray<NiAVObject *,NiTMallocInterface<NiAVObject *> >::NiTArray<NiAVObject *,NiTMallocInterface<NiAVObject *> >   nitarray.inl:19
namespace f4m_141ce1190 {
// NiTArray<NiAVObject*, NiTMallocInterface<NiAVObject*>> (Gamebryo array of 8-byte NiAVObject* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiAVObject {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiAVObject*, NiTMallocInterface<NiAVObject*>> (src: RTTI)
extern const void* const DAT_142e32980[];
// NiTMallocInterface allocation
void* NiMalloc(size_t bytes);

// src: RTTI: constructor of NiTArray<NiAVObject*, NiTMallocInterface<NiAVObject*>>(maxSize, growBy)
NiTArray_NiAVObject* ConstructNiTArray_NiAVObject(NiTArray_NiAVObject* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e32980;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_141ce1190

// @f4 0x141ce11d0
// NiTPrimitiveArray<NiAVObject *>::NiTPrimitiveArray<NiAVObject *>   nitarray.inl:471
namespace f4m_141ce11e0 {
// NiTPrimitiveArray<NiAVObject*>, a NiTArray<NiAVObject*, NiTMallocInterface<NiAVObject*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_NiAVObject {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<NiAVObject*, NiTMallocInterface<NiAVObject*>> base and of NiTPrimitiveArray<NiAVObject*> (src: RTTI)
extern const void* const DAT_142e32980[];
extern const void* const DAT_142e32990[];
// NiTMallocInterface allocation
void* NiMalloc(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<NiAVObject*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_NiAVObject* ConstructNiTPrimitiveArray_NiAVObject(NiTPrimitiveArray_NiAVObject* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e32980;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_142e32990;
    return array;
}
}   // namespace f4m_141ce11e0

// @f4 0x141ce1240
// BSNodeReferences::BSNodeReferences   bsreference.h:87
namespace f4m_141ce1250 {
struct NiAVObject;
struct NodeReferences;

extern const void* const DAT_142e329a8[];
extern const void* const DAT_142e32990[];
void NiObject_ctor(NodeReferences* references);

struct NodeArray
{
    const void* dispatch;
    NiAVObject** nodes;
    uint16_t capacity;
    uint16_t endIndex;
    uint16_t count;
    uint16_t growth;

    void Initialize()
    {
        dispatch = DAT_142e32990;
        capacity = 0;
        endIndex = 0;
        count = 0;
        growth = 1;
        nodes = 0;
    }
};

struct NodeReferences
{
    const void* dispatch;
    uint32_t referenceCount;
    NodeArray array;

    NodeReferences* BSNodeReferences_ctor();
};

NodeReferences* NodeReferences::BSNodeReferences_ctor()
{
    NiObject_ctor(this);
    dispatch = DAT_142e329a8;
    array.Initialize();
    return this;
}
}   // namespace f4m_141ce1250

// @f4 0x141ce1280
// BSReference::BSReference   bsreference.h:56
namespace f4m_141ce1290 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
};

extern void* DAT_142e32838[];
void NiObject_ctor();
void BSReference_SetName(Object*, unsigned __int64);

Object* BSReference_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	NiObject_ctor();
	apThis->pVtable = DAT_142e32838;
	apThis->u10 = 0;
	BSReference_SetName(apThis, auiArg1);
	return apThis;
}
}   // namespace f4m_141ce1290

// @f4 0x141ce1320
// BSNodeReferences::~BSNodeReferences   bsreference.h:89
namespace f4m_141ce1330 {
extern void NiFree(void* memory);
extern long NiRefObject_ms_uiObjects;

extern void* DAT_142e329a8;
extern void* DAT_142e32980;
extern void* DAT_142c4cc38;

struct NodeReferences_141ce1330 {
    void* vtable;          
    uint8_t unk08[0x8];    
    void* arrayVtable;     
    void** array;          
    uint16_t unk20;        
    uint16_t count;        
    uint16_t unk24;        
};

void BSNodeReferences_dtor(NodeReferences_141ce1330* object)
{
    object->vtable = &DAT_142e329a8;

    uint16_t index = 0;
    while (index < object->count) {
        object->array[index] = 0;
        ++index;
    }

    (&object->count)[0] = 0;
    object->unk24 = 0;

    void** array = object->array;
    object->arrayVtable = &DAT_142e32980;
    NiFree(array);

    object->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace f4m_141ce1330

// @f4 0x141ce1390
// BSReference::~BSReference   bsreference.h:59
namespace f4m_141ce13a0 {
extern "C" void* DAT_142e32838;
extern "C" void* DAT_142c4cc38;
extern "C" void BSReference_SetName(void* self, int32_t arg);
extern "C" volatile long NiRefObject_ms_uiObjects;

extern "C" void BSReference_dtor(void* self)
{
    *reinterpret_cast<void**>(self) = &DAT_142e32838;
    BSReference_SetName(self, 0);
    *reinterpret_cast<void**>(self) = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace f4m_141ce13a0

// @f4 0x141ce13d0
// BSTSmartPointer<NiBinaryStream,BSTSmartPointerAutoPtr>::operator=   bstsmartpointer.h:175
namespace f4m_141ce13e0 {
class DispatchInterface141ce13e0_21 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t BSTSmartPointer_op_assign(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (arg2 == value1) {
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    if (value1 == 0) {
        return arg1;
    }
    reinterpret_cast<DispatchInterface141ce13e0_21*>(value1)->Invoke(1);
    return arg1;
}
}   // namespace f4m_141ce13e0

// @f4 0x141ce1400
// NiPointer<BSNodeReferences>::operator=   nismartpointer.h:155
namespace f4m_141ce1410 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141ce1410

// @f4 0x141ce1440
// NiPointer<BSReference>::operator=   nismartpointer.h:155
namespace f4m_141ce1450 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141ce1450

// @f4 0x141ce14f0
// NiTArray<NiAVObject *,NiTMallocInterface<NiAVObject *> >::`scalar deleting destructor'
namespace f4m_141ce1500 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e32980[];
void NiFree(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiTArray_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142e32980;
    NiFree(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141ce1500

// @f4 0x141ce1560
// NiTPrimitiveArray<NiAVObject *>::`scalar deleting destructor'
namespace f4m_141ce1570 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e32980[];
void NiFree(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiTPrimitiveArray_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142e32980;
    NiFree(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141ce1570

// @f4 0x141ce15d0
// BSNodeReferences::`scalar deleting destructor'
namespace f4m_141ce15e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSNodeReferences_dtor(void*, int);

void* BSNodeReferences_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSNodeReferences_dtor(apArg1, apArg2);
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
}   // namespace f4m_141ce15e0

// @f4 0x141ce1630
// BSReference::`scalar deleting destructor'
namespace f4m_141ce1640 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


extern int DAT_1438cce00;
extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142e32838[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSReference_SetName(Object*, int);

Object* BSReference_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e32838;
    BSReference_SetName(apArg1, 0);
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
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
}   // namespace f4m_141ce1640

// @f4 0x141ce16e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *,NiObjectNET *,BSStreamObjectRefMap::KVSPol> >::Allocate   bstscattertable.h:1665
namespace f4m_141ce16f0 {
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

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141ce16f0

// @f4 0x141ce1750
// BSTScatterTableKernel<BSTScatterTableTraits<char const *,NiObjectNET *,BSStreamObjectRefMap::KVSPol,BSTScatterTableDefaultHashPolicy<char const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<cha   bstscattertable.h:209
namespace f4m_141ce1760 {
void* BSFixedString_QString(void* object);

struct PairHolder_141ce1760
{
    void* unk00;
    void* unk08;
    void* unk10;
};

void BSTScatterTableKernel_ConstructEntry(PairHolder_141ce1760* holder, void* first, void* unused, void** source)
{
    if (holder == 0)
        return;
    void* object = *source;
    void* result = BSFixedString_QString((char*)object + 0x10);
    holder->unk08 = object;
    holder->unk10 = first;
    holder->unk00 = result;
}
}   // namespace f4m_141ce1760

// @f4 0x141ce17c0
// BSTScatterTableKernel<BSTScatterTableTraits<char const *,NiObjectNET *,BSStreamObjectRefMap::KVSPol,BSTScatterTableDefaultHashPolicy<char const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<cha   bstscattertable.h:301
namespace f4m_141ce17d0 {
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
}   // namespace f4m_141ce17d0

// @f4 0x141ce1820
// BSTScatterTableBase<BSTScatterTableTraits<char const *,NiObjectNET *,BSStreamObjectRefMap::KVSPol,BSTScatterTableDefaultHashPolicy<char const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<char    bstscattertable.h:1133
namespace f4m_141ce1830 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket_141ce1830
{
    uint64_t key;       // 0x00
    uint64_t value;     // 0x08
    TableBucket_141ce1830* next;  // 0x10
};

struct HashTable_141ce1830
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket_141ce1830* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket_141ce1830* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed, uint32_t flags);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl(HashTable_141ce1830* table, const uint64_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0, 0);

    TableBucket_141ce1830* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket_141ce1830* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_141ce1830

// @f4 0x141ce18c0
// BSTScatterTableKernel<BSTScatterTableTraits<char const *,NiObjectNET *,BSStreamObjectRefMap::KVSPol,BSTScatterTableDefaultHashPolicy<char const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<cha   bstscattertable.h:236
namespace f4m_141ce18d0 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace f4m_141ce18d0

// @f4 0x141ce1920
// BSStream::GetObjectReference   bsstream.h:280
namespace f4m_141ce1930 {
struct Entry_141ce1930
{
    const char* key;                  // 0x00
    void* value;                      // 0x08
    Entry_141ce1930* next;            // 0x10: null when the slot is empty
};

struct Table_141ce1930
{
    uint32_t pad00;
    uint32_t pad04;
    uint32_t pad08;
    uint32_t capacity;                // 0x0c
    uint64_t pad10;
    Entry_141ce1930* sentinel;        // 0x18
    uint64_t pad20;
    Entry_141ce1930* entries;         // 0x28
};

struct Owner_141ce1930
{
    char pad[0x6f8];
    Table_141ce1930* table;           // 0x6f8

    void* BSStream_GetObjectReference(const char* key);
};

void BSCRC32_GenerateCRC(uint32_t* out, const char* text, uint32_t a, uint32_t b) throw();

static Entry_141ce1930* Find(Table_141ce1930* table, uint32_t hash, const char* key)
{
    Entry_141ce1930* result = 0;
    if (table->entries)
    {
        Entry_141ce1930* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

void* Owner_141ce1930::BSStream_GetObjectReference(const char* key)
{
    void* result = 0;
    Table_141ce1930* t = table;
    if (t && key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0, 0);
        Entry_141ce1930* found = Find(t, hash, key);
        if (found)
            result = found->value;
    }
    return result;
}
}   // namespace f4m_141ce1930

// @f4 0x141ce19d0
// BSNodeReferences::GetRTTI   bsreference.h:81
namespace f4m_141ce19e0 {
class NiRTTI;
class BSNodeReferences;
extern const NiRTTI BSNodeReferences_ms_RTTI;

// src: RTTI identifies the receiver of BSNodeReferences_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSNodeReferences_GetRTTI(const BSNodeReferences*)
{
    return &BSNodeReferences_ms_RTTI;
}
}   // namespace f4m_141ce19e0

// @f4 0x141ce19e0
// BSReference::GetRTTI   bsreference.h:47
namespace f4m_141ce19f0 {
class NiRTTI;
class BSReference;
extern const NiRTTI BSReference_ms_RTTI;

// src: RTTI identifies the receiver of BSReference_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSReference_GetRTTI(const BSReference*)
{
    return &BSReference_ms_RTTI;
}
}   // namespace f4m_141ce19f0

// @f4 0x141ce19f0
// BSTScatterTableDefaultHashPolicy<char const *>::Hash   bstscattertable.h:1634
namespace f4m_141ce1a00 {
uint64_t BSCRC32_GenerateCRC(uint64_t, uint64_t, uint32_t, uint32_t);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    BSCRC32_GenerateCRC(reinterpret_cast<uintptr_t>(&outputValue1), value1, 0, 0);
    const uint32_t value3 = outputValue1;
    return value3;
}
}   // namespace f4m_141ce1a00

// @f4 0x141ce1a80
// BSTScatterTableBase<BSTScatterTableTraits<char const *,NiObjectNET *,BSStreamObjectRefMap::KVSPol,BSTScatterTableDefaultHashPolicy<char const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<char    bstscattertable.h:916
namespace f4m_141ce1a90 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned __int64 key, unsigned int seed, unsigned int flags);

struct Entry_FUN_141ce1a90
{
    unsigned __int64 key;
    void* value[1];
    Entry_FUN_141ce1a90* next;
};

struct Table_FUN_141ce1a90
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141ce1a90* entries;
};

void BSTScatterTableKernel_SetAt_2(Table_FUN_141ce1a90* table, Entry_FUN_141ce1a90* entries, unsigned int hash, Entry_FUN_141ce1a90* source);

void BSTScatterTableBase_Rehash(Table_FUN_141ce1a90* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141ce1a90* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141ce1a90* entries = (Entry_FUN_141ce1a90*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141ce1a90), 0, false);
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
        Entry_FUN_141ce1a90* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0, 0);
                BSTScatterTableKernel_SetAt_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141ce1a90

// @f4 0x141ce1bf0
// BSTHashMapBase<BSTHashMapTraits<char const *,NiObjectNET *,BSStreamObjectRefMap::MPol<char const *,NiObjectNET *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_141ce1c00 {
struct ScatterTableEntry141ce0db0;
unsigned int BSCRC32_GenerateCRC(unsigned int* hash, const char* name, unsigned int mode, unsigned int seed);
struct ScatterTable141ce0db0
{
    uint32_t pad00;
    uint32_t capacity;                      // 0x04
    uint32_t free;                          // 0x08
    uint32_t pad0c;
    void* sentinel;                         // 0x10
    void* pad18;
    ScatterTableEntry141ce0db0* entries;    // 0x20
};

struct ExtractFunctor_141ce1c00
{
    ExtractFunctor_141ce1c00(unsigned long long* v) : pValue(v) {}
    unsigned long long* pValue;
};
bool ScatterTable_Remove_141ce0db0(ScatterTable141ce0db0* table, ScatterTableEntry141ce0db0* entries,
                                   unsigned int hash, const unsigned long long* key, unsigned long long** extract);
// The table's default hash policy: CRC32 of the key string.
inline unsigned int HashKey_141ce1c00(const char* key)
{
    unsigned int hash;
    BSCRC32_GenerateCRC(&hash, key, 0, 0);
    return hash;
}

class NiObjectNET;

struct StreamObjectRefMap_141ce1c00
{
    uint64_t pad00;
    ScatterTable141ce0db0 table;            // 0x08

    bool RemoveAt(const char* const& aKey, NiObjectNET*& aValue);
};

// src: PC_PDB_2019 0x141ce1c00
bool StreamObjectRefMap_141ce1c00::RemoveAt(const char* const& aKey, NiObjectNET*& aValue)
{
    ScatterTable141ce0db0* t = &table;
    unsigned int hash = HashKey_141ce1c00(aKey);
    unsigned long long* extract = (unsigned long long*)&aValue;
    return ScatterTable_Remove_141ce0db0(t, t->entries, hash, (const unsigned long long*)&aKey, &extract);
}
}   // namespace f4m_141ce1c00

// @f4 0x141ce1c50
// BSTScatterTableKernel<BSTScatterTableTraits<char const *,NiObjectNET *,BSStreamObjectRefMap::KVSPol,BSTScatterTableDefaultHashPolicy<char const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<cha   bstscattertable.h:681
namespace f4m_141ce1c60 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_141ce1c60

// @f4 0x141ce1c80
// BSTScatterTableBase<BSTScatterTableTraits<char const *,NiObjectNET *,BSStreamObjectRefMap::KVSPol,BSTScatterTableDefaultHashPolicy<char const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<char    bstscattertable.h:1150
namespace f4m_141ce1c90 {
uint64_t BSCRC32_GenerateCRC(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t BSTScatterTableKernel_ConditionalRemoveAt(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t BSTScatterTableBase_RemoveAtImpl(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint32_t outputValue1;
    uint64_t outputValue2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    BSCRC32_GenerateCRC(reinterpret_cast<uintptr_t>(&outputValue1), value1, 0, 0);
    const uint32_t value3 = outputValue1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    outputValue2 = arg3;
    const uint64_t callResult2 = BSTScatterTableKernel_ConditionalRemoveAt(arg1, value4, value3, arg2, reinterpret_cast<uintptr_t>(&outputValue2));
    return callResult2;
}
}   // namespace f4m_141ce1c90

// @f4 0x141ce1cf0
// BSTScatterTableKernel<BSTScatterTableTraits<char const *,NiObjectNET *,BSStreamObjectRefMap::KVSPol,BSTScatterTableDefaultHashPolicy<char const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<cha   bstscattertable.h:370
namespace f4m_141ce1d00 {
struct ScatterEntry_141ce1d00 {
    const char* key;
    uint64_t value;
    ScatterEntry_141ce1d00* next;
};

struct ScatterTable_141ce1d00;
extern ScatterEntry_141ce1d00* BSTScatterTableKernel_GetNewEntry(ScatterTable_141ce1d00* table, ScatterEntry_141ce1d00* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t len, uint32_t seed);

struct ScatterTable_141ce1d00 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141ce1d00* sentinel;

    // src: reasoned name (insert pre-packed string-key scatter table entry without growing)
    bool InsertEntry(ScatterEntry_141ce1d00* entries, uint32_t hash, const ScatterEntry_141ce1d00* entry);
};

bool ScatterTable_141ce1d00::InsertEntry(ScatterEntry_141ce1d00* entries, uint32_t hash, const ScatterEntry_141ce1d00* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry_141ce1d00* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry_141ce1d00), entry, sizeof(ScatterEntry_141ce1d00));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry_141ce1d00* freeSlot = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0, 0);
            ScatterEntry_141ce1d00* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry_141ce1d00), entry, sizeof(ScatterEntry_141ce1d00));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry_141ce1d00), bucket, sizeof(ScatterEntry_141ce1d00));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry_141ce1d00), entry, sizeof(ScatterEntry_141ce1d00));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_141ce1d00

// @f4 0x141ce1e50
// BSTScatterTableBase<BSTScatterTableTraits<char const *,NiObjectNET *,BSStreamObjectRefMap::KVSPol,BSTScatterTableDefaultHashPolicy<char const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<char    bstscattertable.h:1077
namespace f4m_141ce1e60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void BSCRC32_GenerateCRC(void*, void*, int, int);
unsigned char BSTScatterTableKernel_SetAt(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash(void*);

void BSTScatterTableBase_SetAtImpl_2(Object2* apArg1, Object* apArg2, void* apArg3)
{
    int tmp;
    char tmp2;
    BSCRC32_GenerateCRC(&tmp, apArg2->m0, 0, 0);
    int value = tmp;
    if ((BSTScatterTableKernel_SetAt(apArg1, apArg1->m20, tmp, apArg2, apArg3, &tmp2)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash(apArg1);
        } while ((BSTScatterTableKernel_SetAt(apArg1, apArg1->m20, value, apArg2, apArg3, &tmp2)) == 0);
    }
}
}   // namespace f4m_141ce1e60
