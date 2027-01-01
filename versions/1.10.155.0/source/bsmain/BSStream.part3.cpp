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
