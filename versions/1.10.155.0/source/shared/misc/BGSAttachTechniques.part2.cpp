#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <string.h>
#include <new>
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140171460
// BGSAttachTechniques::AttachItem   bgsattachtechniques.cpp:325
namespace f4m_140171470 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_140171470
{
    explicit ScopedMemoryContext_140171470(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140171470() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Target_140171470
{
    virtual void Dummy0();
};

struct Target2_140171470
{
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual Target_140171470* Get();
};

struct Item_140171470
{
    char pad[0x28];
    void* link;
    char pad2[0x134 - 0x30];
    uint16_t count;
    bool Has() const { return count > 0; }
};

struct Owner_140171470
{
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void Dummy53();
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Attach(Item_140171470* item, bool flag);
};

class BGSAttachTechniquesUtil
{
public:
    class AttachTechniquesFunctor
    {
    public:
        virtual void Run();
    };
};

struct Util_140171470
{
    char pad[8];
    Owner_140171470* owner;
    void* source;

    bool BGSAttachTechniques_AttachItem();
};

void BGSAttachTechniquesUtil_ProcessAttachTechniques(Util_140171470* self, BGSAttachTechniquesUtil::AttachTechniquesFunctor* functor);
void BGSAttachTechniques_AddLightsAndAddonNodes(Item_140171470* item);
void* NiControllerManager_GetNiControllerManager(Item_140171470* item);

bool Util_140171470::BGSAttachTechniques_AttachItem()
{
    if (source)
    {
        ScopedMemoryContext_140171470 guard(0x5c);
        BGSAttachTechniquesUtil::AttachTechniquesFunctor functor;
        BGSAttachTechniquesUtil_ProcessAttachTechniques(this, &functor);
        Item_140171470* item = (Item_140171470*)((Target2_140171470*)source)->Get();
        if (item && !item->link)
        {
            bool found = item->Has();
            if (!found)
                found = NiControllerManager_GetNiControllerManager(item) != 0;
            if (found)
                owner->Attach(item, true);
        }
        BGSAttachTechniques_AddLightsAndAddonNodes(item);
    }
    return true;
}
}   // namespace f4m_140171470

// @f4 0x140171c20
// BGSParticleArrayAttach::Attach   bgsattachtechniques.cpp:646
namespace f4m_140171c30 {

// BGSParticleArrayAttach_Attach: BGSParticleArrayAttach, virtual function slot 1. Collects the emitters of
// both attach sources into a temporary policy, lets the policy finish, then releases it.

struct ArrayAllocator
{
    void* data;
    unsigned int capacity;
};

struct ArrayCount
{
    unsigned int size;
};

void BSTArrayHeapAllocator_ctor(ArrayAllocator* a_alloc) throw();
void BSTArrayHeapAllocator_dtor(ArrayAllocator* a_alloc) throw();
void BSTArrayHeapAllocator_Deallocate(ArrayAllocator* a_alloc) throw();
void BSTArrayBase_ctor(ArrayCount* a_count) throw();
void BSTArrayBase_dtor(ArrayCount* a_count) throw();

struct EmitterArray
{
    EmitterArray() throw()
    {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&count);
    }

    ~EmitterArray() throw()
    {
        clear();
        BSTArrayBase_dtor(&count);
        BSTArrayHeapAllocator_dtor(&alloc);
    }

    void clear() throw()
    {
        if (alloc.data) {
            BSTArrayHeapAllocator_Deallocate(&alloc);
            count.size = 0;
        }
    }

    ArrayAllocator alloc;
    ArrayCount count;
};

class BGSParticleArrayAttach
{
public:
    class CollectEmitterPolicy
    {
    public:
        virtual void Unk_00();
        virtual void Unk_01();
        virtual void Finish() throw();

        CollectEmitterPolicy() throw() {}

        ~CollectEmitterPolicy() throw()
        {
            for (unsigned int i = 0; i < emitters.count.size; ++i) {
                static_cast<void**>(emitters.alloc.data)[i] = 0;
            }
            emitters.clear();
        }

        EmitterArray emitters;
    };

    virtual void Unk_00();
    virtual bool BGSParticleArrayAttach_Attach(void* a_args);
};

struct PolicyRef
{
    BGSParticleArrayAttach::CollectEmitterPolicy* policy;
};

struct AttachSource
{
    unsigned char pad00[0x28];
    void* emitterRoot;
};

struct AttachArgs
{
    void* unk00;
    AttachSource* source;
    void* node;
};

void BSVisit_TraverseScenegraphAVObjects(void* a_node, PolicyRef* a_ref) throw();
void BSVisit_TraverseScenegraphAVObjects_2(void* a_root, PolicyRef* a_ref) throw();

bool BGSParticleArrayAttach::BGSParticleArrayAttach_Attach(void* a_args)
{
    AttachArgs* args = static_cast<AttachArgs*>(a_args);
    CollectEmitterPolicy policy;
    PolicyRef nodeRef = { &policy };
    BSVisit_TraverseScenegraphAVObjects(args->node, &nodeRef);
    PolicyRef rootRef = { &policy };
    BSVisit_TraverseScenegraphAVObjects_2(args->source->emitterRoot, &rootRef);
    nodeRef.policy->Finish();
    return true;
}
}   // namespace f4m_140171c30

// @f4 0x140171d60
// BGSParticleArrayAttach::Init   bgsattachtechniques.cpp:619
namespace f4m_140171d70 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140171d70Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The separators between the names of the list.
extern const char DAT_142c5aa80[];

// The game setting sParticleArrayAttachExcludeList.  src: f4decomp_symbols.json
extern SettingT<GameSettingCollection> BGSParticleArrayAttach_sParticleArrayAttachExcludeList;

// The engine heap.  src: f4decomp_symbols.json (MemoryManager::AutoScrapBuffer members)
class MemoryManager {
public:
    // A block of scrap memory freed when it goes out of scope.
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();

        void* pPtr;
    };
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(BSFixedString&& arString);
    ~BSFixedString();

    const char* pString;
};

// A BSTArray<BSFixedString>.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown140171d70Array {
    void Clear()
    {
        if (allocator.data) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void Add(BSFixedString&& item)
    {
        Unknown140171d70Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        BSFixedString* slot = static_cast<BSFixedString*>(allocator.data) + index;
        if (slot) {
            new (slot) BSFixedString(static_cast<BSFixedString&&>(item));
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The names of the nodes particle arrays are not attached to.  src: PC_PDB_2019 (BGSParticleArrayAttach::ExcludeListA)
extern Unknown140171d70Array BGSParticleArrayAttach_ExcludeListA;

namespace BSAttachTechniques {
// src: PC_PDB_2019 BSAttachTechniques::BSAttachTechnique
class BSAttachTechnique {
public:
    virtual ~BSAttachTechnique();
    virtual void Init();
};
}

// src: PC_PDB_2019 BGSParticleArrayAttach
class BGSParticleArrayAttach : public BSAttachTechniques::BSAttachTechnique {
public:
    virtual void Init();
};

// Rebuilds the exclude list from the game setting's names.
// src: PC_PDB_2019 0x140171d70
void BGSParticleArrayAttach::Init()
{
    const char* setting = BGSParticleArrayAttach_sParticleArrayAttachExcludeList.uValue.str;
    uint32_t length = static_cast<uint32_t>(strlen(setting)) + 1;
    MemoryManager::AutoScrapBuffer buffer(length, 8);
    char* text = static_cast<char*>(buffer.pPtr);
    strcpy_s(text, length, setting);
    BGSParticleArrayAttach_ExcludeListA.Clear();
    char* ptokContext = nullptr;
    for (char* token = strtok_s(text, DAT_142c5aa80, &ptokContext); token; token = strtok_s(nullptr, DAT_142c5aa80, &ptokContext)) {
        BGSParticleArrayAttach_ExcludeListA.Add(BSFixedString(token));
    }
}
}   // namespace f4m_140171d70

// @f4 0x1401723e0
// <lambda_7639f01d616946b53d8251e41eee5fae>::operator()   bgsattachtechniques.cpp:1307
namespace f4m_1401723f0 {
namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}

class NiMatrix3 {
public:
    float entry[3][4];
};

class NiTransform {
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

extern const NiTransform NiTransform_IDENTITY;

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = NULL) : m_pObject(apObject) {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject) m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class NiObject : public NiRefObject {
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_name;
    void* m_spControllers;
    void* m_spExtra;
};

class NiBound {
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiObjectNET {
public:
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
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
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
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
    virtual void HandleMissingAttachBone(NiAVObject* apBone, bool abWarn);

    void* m_pkParent;
    NiTransform m_local;
    NiTransform m_world;
    NiBound m_kWorldBound;
    NiTransform m_previousWorld;
    void* m_spCollisionObject;
    unsigned long long m_flags;
};

class NiNode : public NiAVObject {
public:
    void* m_pChildrenVTable;
    void* m_pChildrenBase;
    unsigned short m_usChildrenSize;
    unsigned short m_usChildrenESize;
    unsigned short m_usChildrenTSize;
    unsigned short m_usChildrenGrowBy;
    void* m_pExtraNodeData128;
    void* m_pExtraNodeData130;
    void* m_pExtraNodeData138;
};

class BSFlattenedBoneTree : public NiNode {
public:
    struct BoneEntry {
        NiTransform m_local;
        NiTransform m_world;
        short m_sParentIndex;
        short m_sChildIndex;
        short m_sNextIndex;
        short m_sFlags;
        NiPointer<NiAVObject> m_spNode;
        BSFixedString m_name;
        void* m_pUserData;
    };

    static bool GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, class BSFlattenedBoneRef& arFoundBone);

    unsigned int m_uiNumBones;
    unsigned int m_uiBonePad;
    BoneEntry* m_pBones;
};

class BSFlattenedBoneRef {
public:
    BSFlattenedBoneRef() : spTree(NULL), iBoneIndex(-1) {}

    const NiTransform& GetWorldTransform() const {
        const NiTransform* pTransform = &NiTransform_IDENTITY;
        if (spTree) {
            if (iBoneIndex >= 0) {
                const BSFlattenedBoneTree::BoneEntry& rEntry = spTree->m_pBones[iBoneIndex];
                pTransform = rEntry.m_spNode ? &rEntry.m_spNode->m_world : &rEntry.m_world;
            } else {
                pTransform = &spTree->m_world;
            }
        }
        return *pTransform;
    }

    NiPointer<BSFlattenedBoneTree> spTree;
    int iBoneIndex;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

struct BoneAttachData {
    void* m_pUnk00;
    void* m_pUnk08;
    BSTArray<NiAVObject*> m_kBoneObjects;
    BSTArray<const NiTransform*> m_kTransforms;
};

struct AttachBoneClosure {
    NiAVObject** m_ppRoot;
    BoneAttachData** m_ppData;
    uint32_t* m_pIndex;
};

inline void SetBoneEntry(BoneAttachData* pData, uint32_t uiIndex, NiAVObject* pObj) {
    pData->m_kBoneObjects[uiIndex] = pObj;
    pData->m_kTransforms[uiIndex] = pObj ? &pObj->m_world : NULL;
}

// src: PC_PDB_2019 0x1401723f0
BSContainer::ForEachResult lambda_7639f01d_op_call(AttachBoneClosure* pThis, const NiPointer<NiAVObject>& apBone) {
    BSFlattenedBoneRef foundBone;
    if (BSFlattenedBoneTree::GetBoneByName(*pThis->m_ppRoot, apBone->m_name, foundBone)) {
        if (foundBone.iBoneIndex < 0) {
            SetBoneEntry(*pThis->m_ppData, *pThis->m_pIndex, foundBone.spTree);
        } else {
            SetBoneEntry(*pThis->m_ppData, *pThis->m_pIndex, NULL);
            (*pThis->m_ppData)->m_kTransforms[*pThis->m_pIndex] = &foundBone.GetWorldTransform();
        }
    } else {
        (*pThis->m_ppRoot)->HandleMissingAttachBone(apBone, true);
    }
    ++(*pThis->m_pIndex);
    return BSContainer::CONTINUE;
}
}   // namespace f4m_1401723f0

// @f4 0x140172f40
// BSStringUtilities::Split<BSFixedString,BSTArrayHeapAllocator>   bsstringutilities.h:33
namespace f4m_140172f50 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140172f50Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The empty string.
extern const char DAT_142c4bb83[];

// The engine heap.  src: f4decomp_symbols.json (MemoryManager::AutoScrapBuffer members)
class MemoryManager {
public:
    // A block of scrap memory freed when it goes out of scope.
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();

        void* pPtr;
    };
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(BSFixedString&& arString);
    ~BSFixedString();

    const char* pString;
};

// A BSTArray<BSFixedString, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown140172f50Array {
    // BSTArray<BSFixedString,BSTArrayHeapAllocator>::Add, out of line.  src: PC_PDB_2019 0x140174a80
    uint32_t BSTArray_Add(BSFixedString&& amValue);

    void Clear()
    {
        if (allocator.data) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void Push(BSFixedString&& item)
    {
        Unknown140172f50Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        BSFixedString* slot = static_cast<BSFixedString*>(allocator.data) + index;
        if (slot) {
            new (slot) BSFixedString(static_cast<BSFixedString&&>(item));
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Splits the string at every character of apSplitOn into arSplitStrings; with abAllowEmptyFields, separators that
// follow each other, and separators at either end, give empty strings.
// src: PC_PDB_2019 0x140172f50 (BSStringUtilities::Split<BSFixedString,BSTArrayHeapAllocator>)
void BSStringUtilities_Split(const char* apString, const char* apSplitOn, Unknown140172f50Array& arSplitStrings, bool abAllowEmptyFields)
{
    uint32_t length = static_cast<uint32_t>(strlen(apString)) + 1;
    MemoryManager::AutoScrapBuffer buff(length, 8);
    char* text = static_cast<char*>(buff.pPtr);
    strcpy_s(text, length, apString);
    arSplitStrings.Clear();
    if (abAllowEmptyFields && length > 1 && apSplitOn && *apString == *apSplitOn) {
        arSplitStrings.BSTArray_Add(BSFixedString(DAT_142c4bb83));
    }
    char* ptokContext = nullptr;
    for (char* token = strtok_s(text, apSplitOn, &ptokContext); token; token = strtok_s(nullptr, apSplitOn, &ptokContext)) {
        arSplitStrings.Push(BSFixedString(token));
        if (abAllowEmptyFields) {
            while (*ptokContext && strchr(apSplitOn, *ptokContext)) {
                *ptokContext = '\0';
                arSplitStrings.Push(BSFixedString(ptokContext));
                ++ptokContext;
            }
        }
    }
    if (abAllowEmptyFields && length > 1 && strchr(apSplitOn, apString[length - 2])) {
        arSplitStrings.BSTArray_Add(BSFixedString(DAT_142c4bb83));
    }
}
}   // namespace f4m_140172f50

// @f4 0x140173d40
// BGSParticleArrayAttach::CollectEmitterPolicy::~CollectEmitterPolicy   bgsattachtechniques.cpp:486
namespace f4m_140173d50 {
void BSTArrayBase_dtor(BSTArrayBase*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

class BSPSysArrayEmitter;

struct LocalAllocator : BSTArrayHeapAllocator {
    ~LocalAllocator() {
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct LocalBase : BSTArrayBase {
    ~LocalBase() {
        BSTArrayBase_dtor(this);
    }
};

template <class T>
class LocalBSTArray : public LocalAllocator, public LocalBase {
public:
    ~LocalBSTArray() {
        Clear();
    }

    void Clear() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

namespace BGSParticleArrayAttach {

class EmitterPolicy {
public:
    virtual ~EmitterPolicy() {}
};

class CollectEmitterPolicy : public EmitterPolicy {
public:
    virtual ~CollectEmitterPolicy();
    LocalBSTArray<BSPSysArrayEmitter*> EmittersA;
};

// src: PC_PDB_2019 0x140173d50
CollectEmitterPolicy::~CollectEmitterPolicy() {
    for (uint32_t i = 0; i < EmittersA.size; ++i) {
        static_cast<BSPSysArrayEmitter**>(EmittersA.data)[i] = 0;
    }
    EmittersA.Clear();
}

} // namespace BGSParticleArrayAttach
}   // namespace f4m_140173d50

// @f4 0x140175310
// BGSMultiTechniqueAttach::PerformMultiAttach   bgsattachtechniques.cpp:1040
namespace f4m_140175320 {
class NiNode;
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
class __declspec(align(16)) NiPoint4 {
public:
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &p) {
    Set(p.x, p.y, p.z, p.w);
    return *this;
  }
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
};
extern const NiPoint3 NiPoint3_ZERO;
extern const NiMatrix3 NiMatrix3_IDENTITY;
struct NiTransform {
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};
class NiAVObject {
public:
  void **methods;
  long m_uiRefCount;
  char objectState[36];
  NiTransform m_kLocal;
  char worldState[176];
  NiNode *AsNode() {
    typedef NiNode *(*AsNodeFn)(NiAVObject *);
    return reinterpret_cast<AsNodeFn>(methods[4])(this);
  }
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    unsigned count = _InterlockedDecrement(&m_uiRefCount);
    if (count == 0) {
      typedef void (*DeleteFn)(NiAVObject *);
      reinterpret_cast<DeleteFn>(methods[1])(this);
    }
  }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer(T *p) : m_pObject(p) {
    if (p)
      p->IncRefCount();
  }
  NiPointer(const NiPointer &p) : m_pObject(p.m_pObject) {
    Acquire(p.m_pObject);
  }
  void Acquire(T *p) {
    if (p)
      p->IncRefCount();
    m_pObject = p;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(const NiPointer &p) {
    T *old = m_pObject;
    if (old != p.m_pObject) {
      if (p.m_pObject)
        p.m_pObject->IncRefCount();
      m_pObject = p.m_pObject;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
class NiNode : public NiAVObject {
public:
  void *arrayVtable;
  NiPointer<NiAVObject> *m_children;
  unsigned short m_capacity, m_emptyRunStart;
};
extern const void *DAT_142c4a948[], *DAT_142c496c8[];
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  bool contains(const T &item) const {
    unsigned found = ~0u;
    for (unsigned i = 0; i < size && found == ~0u; ++i)
      if (static_cast<T *>(data)[i].m_pObject == item.m_pObject)
        found = i;
    return found != ~0u;
  }
  void push(const T &item) {
    struct Functor {
      const void **table;
      Allocator *allocator;
    } functor = {DAT_142c4a948, this};
    unsigned i = AddUninitialized(
        reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.table = DAT_142c496c8;
    if (i != ~0u)
      new (static_cast<T *>(data) + i) T(item);
  }
};
struct RefAttachTechniqueInput {
  void *attachState[2];
  NiPointer<NiAVObject> pAttachNode;
};
extern const void *DAT_142c5a998[], *DAT_142c5a980[];
namespace BGSAttachTechniquesUtil {
struct ProcessTechniquesFunctor {
  const void **table;
};
struct AttachTechniquesFunctor : ProcessTechniquesFunctor {
  AttachTechniquesFunctor() { table = DAT_142c5a998; }
  ~AttachTechniquesFunctor() { table = DAT_142c5a980; }
};
bool ProcessAttachTechniques(RefAttachTechniqueInput &,
                             ProcessTechniquesFunctor &);
} // namespace BGSAttachTechniquesUtil
class BGSMultiTechniqueAttach {
  static void PerformMultiAttach(BSTArray<NiPointer<NiAVObject>> &,
                                 RefAttachTechniqueInput &);
};
// src: PC_PDB_2019 0x140175320
void BGSMultiTechniqueAttach::PerformMultiAttach(
    BSTArray<NiPointer<NiAVObject>> &arAttachObjsA,
    RefAttachTechniqueInput &arData) {
  NiPointer<NiNode> root = arData.pAttachNode.m_pObject->AsNode();
  for (unsigned i = 0; i < root.m_pObject->m_emptyRunStart; ++i) {
    NiPointer<NiAVObject> child = root.m_pObject->m_children[i].m_pObject;
    if (child.m_pObject) {
      arData.pAttachNode = child.m_pObject;
      BGSAttachTechniquesUtil::AttachTechniquesFunctor attachFunctor;
      if (BGSAttachTechniquesUtil::ProcessAttachTechniques(arData,
                                                           attachFunctor)) {
        child.m_pObject->m_kLocal.m_Translate = NiPoint3_ZERO;
        child.m_pObject->m_kLocal.m_Rotate = NiMatrix3_IDENTITY;
        child.m_pObject->m_kLocal.m_fScale = static_cast<float>(fabs(1.0));
        if (!arAttachObjsA.contains(child))
          arAttachObjsA.push(child);
      }
    }
  }
  arData.pAttachNode = root.m_pObject;
}
}   // namespace f4m_140175320
