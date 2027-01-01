#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include <emmintrin.h>
#include "NiRefObject.h"
#include <xmmintrin.h>
#include <new>
#include <stdint.h>
#include "BSScrapArray.h"
#include <functional>
#include <memory>
#include "BSSpinLock.h"
#include <string.h>
#include "MemoryManager.h"
#include <type_traits>
#include <float.h>
#include <utility>
#include <stdarg.h>
#include <stdio.h>
#include <vector>

// @f4 0x1402991a0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402991b0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402991b0

// @f4 0x1402991f0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140299200 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140299200

// @f4 0x140299240
// BSDismember::GetReferencePoseForBone   bsdismemberutils.cpp:893
namespace f4m_140299250 {
struct NiNode;
struct NiAVObject;
struct __declspec(align(16)) NiPoint4 {
    NiPoint4& operator=(const NiPoint4& src) { Set(src.x, src.y, src.z, src.w); return *this; }
    void Set(float fX, float fY, float fZ, float fW) { x = fX; y = fY; z = fZ; w = fW; }
    float x, y, z, w;
};
struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
};
struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct NiAVObject : NiRefObject {
    char pad[0x60];
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

struct NiUpdateData {
    float fTime;
    void* pCamera;
    void* pReserved;
    int uiFlags;
    NiUpdateData() throw() : fTime(0.0f), pCamera(0), pReserved(0), uiFlags(0) {}
};

struct ArgsType {
    void* pExtra;
    unsigned char uiLow : 5;
    unsigned char bFlag : 1;
    unsigned char uiHigh : 2;
    ArgsType() throw() : pExtra(0) { uiLow = 0; bFlag = 1; }
};

struct NiNodePtr {
    NiNode* p;
    NiNodePtr() : p(0) {}
    ~NiNodePtr() throw() {
        if (p) {
            NiRefObject* o = (NiRefObject*)p;
            unsigned int newRefCount = _InterlockedDecrement(&o->m_uiRefCount);
            if (newRefCount == 0) o->DeleteThis();
        }
    }
};

struct Actor;
const char* TESObjectREFR_GetModel(void* actor);

void BSModelDB_Demand(const char* path, NiNode*& out, ArgsType& args);
void NiAVObject_Update(NiNode* node, NiUpdateData& data);
NiAVObject* BSUtilities_GetObjectByName(NiNode* root, const BSFixedString& name, bool a, bool b);

// src: PC_PDB_2019 0x140299250
bool BSDismember_GetReferencePoseForBone(Actor* apActor, const BSFixedString& arBoneName, NiTransform& arReferencePose) throw()
{
    bool result = false;
    if (apActor) {
        NiNodePtr spskeleton;
        const char* model = TESObjectREFR_GetModel(apActor);
        ArgsType argstype;
        BSModelDB_Demand(model, spskeleton.p, argstype);
        NiUpdateData update;
        NiAVObject_Update(spskeleton.p, update);
        NiAVObject* bone = BSUtilities_GetObjectByName(spskeleton.p, arBoneName, true, true);
        if (bone) {
            arReferencePose = bone->m_kLocal;
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_140299250

// @f4 0x1402993c0
// BSDismember::CalculateBoneOriginOffset   bsdismemberutils.cpp:955
namespace f4m_1402993d0 {
class NiAVObject;
class NiNode;
class BSGeometry;

class TESObjectREFR {
public:
    virtual void UnidentifiedVirtual00();
    virtual void UnidentifiedVirtual01();
    virtual void UnidentifiedVirtual02();
    virtual void UnidentifiedVirtual03();
    virtual void UnidentifiedVirtual04();
    virtual void UnidentifiedVirtual05();
    virtual void UnidentifiedVirtual06();
    virtual void UnidentifiedVirtual07();
    virtual void UnidentifiedVirtual08();
    virtual void UnidentifiedVirtual09();
    virtual void UnidentifiedVirtual0A();
    virtual void UnidentifiedVirtual0B();
    virtual void UnidentifiedVirtual0C();
    virtual void UnidentifiedVirtual0D();
    virtual void UnidentifiedVirtual0E();
    virtual void UnidentifiedVirtual0F();
    virtual void UnidentifiedVirtual10();
    virtual void UnidentifiedVirtual11();
    virtual void UnidentifiedVirtual12();
    virtual void UnidentifiedVirtual13();
    virtual void UnidentifiedVirtual14();
    virtual void UnidentifiedVirtual15();
    virtual void UnidentifiedVirtual16();
    virtual void UnidentifiedVirtual17();
    virtual void UnidentifiedVirtual18();
    virtual void UnidentifiedVirtual19();
    virtual void UnidentifiedVirtual1A();
    virtual void UnidentifiedVirtual1B();
    virtual void UnidentifiedVirtual1C();
    virtual void UnidentifiedVirtual1D();
    virtual void UnidentifiedVirtual1E();
    virtual void UnidentifiedVirtual1F();
    virtual void UnidentifiedVirtual20();
    virtual void UnidentifiedVirtual21();
    virtual void UnidentifiedVirtual22();
    virtual void UnidentifiedVirtual23();
    virtual void UnidentifiedVirtual24();
    virtual void UnidentifiedVirtual25();
    virtual void UnidentifiedVirtual26();
    virtual void UnidentifiedVirtual27();
    virtual void UnidentifiedVirtual28();
    virtual void UnidentifiedVirtual29();
    virtual void UnidentifiedVirtual2A();
    virtual void UnidentifiedVirtual2B();
    virtual void UnidentifiedVirtual2C();
    virtual void UnidentifiedVirtual2D();
    virtual void UnidentifiedVirtual2E();
    virtual void UnidentifiedVirtual2F();
    virtual void UnidentifiedVirtual30();
    virtual void UnidentifiedVirtual31();
    virtual void UnidentifiedVirtual32();
    virtual void UnidentifiedVirtual33();
    virtual void UnidentifiedVirtual34();
    virtual void UnidentifiedVirtual35();
    virtual void UnidentifiedVirtual36();
    virtual void UnidentifiedVirtual37();
    virtual void UnidentifiedVirtual38();
    virtual void UnidentifiedVirtual39();
    virtual void UnidentifiedVirtual3A();
    virtual void UnidentifiedVirtual3B();
    virtual void UnidentifiedVirtual3C();
    virtual void UnidentifiedVirtual3D();
    virtual void UnidentifiedVirtual3E();
    virtual void UnidentifiedVirtual3F();
    virtual void UnidentifiedVirtual40();
    virtual void UnidentifiedVirtual41();
    virtual void UnidentifiedVirtual42();
    virtual void UnidentifiedVirtual43();
    virtual void UnidentifiedVirtual44();
    virtual void UnidentifiedVirtual45();
    virtual void UnidentifiedVirtual46();
    virtual void UnidentifiedVirtual47();
    virtual void UnidentifiedVirtual48();
    virtual void UnidentifiedVirtual49();
    virtual void UnidentifiedVirtual4A();
    virtual void UnidentifiedVirtual4B();
    virtual void UnidentifiedVirtual4C();
    virtual void UnidentifiedVirtual4D();
    virtual void UnidentifiedVirtual4E();
    virtual void UnidentifiedVirtual4F();
    virtual void UnidentifiedVirtual50();
    virtual void UnidentifiedVirtual51();
    virtual void UnidentifiedVirtual52();
    virtual void UnidentifiedVirtual53();
    virtual void UnidentifiedVirtual54();
    virtual void UnidentifiedVirtual55();
    virtual void UnidentifiedVirtual56();
    virtual void UnidentifiedVirtual57();
    virtual void UnidentifiedVirtual58();
    virtual void UnidentifiedVirtual59();
    virtual void UnidentifiedVirtual5A();
    virtual void UnidentifiedVirtual5B();
    virtual void UnidentifiedVirtual5C();
    virtual void UnidentifiedVirtual5D();
    virtual void UnidentifiedVirtual5E();
    virtual void UnidentifiedVirtual5F();
    virtual void UnidentifiedVirtual60();
    virtual void UnidentifiedVirtual61();
    virtual void UnidentifiedVirtual62();
    virtual void UnidentifiedVirtual63();
    virtual void UnidentifiedVirtual64();
    virtual void UnidentifiedVirtual65();
    virtual void UnidentifiedVirtual66();
    virtual void UnidentifiedVirtual67();
    virtual void UnidentifiedVirtual68();
    virtual void UnidentifiedVirtual69();
    virtual void UnidentifiedVirtual6A();
    virtual void UnidentifiedVirtual6B();
    virtual void UnidentifiedVirtual6C();
    virtual void UnidentifiedVirtual6D();
    virtual void UnidentifiedVirtual6E();
    virtual void UnidentifiedVirtual6F();
    virtual void UnidentifiedVirtual70();
    virtual void UnidentifiedVirtual71();
    virtual void UnidentifiedVirtual72();
    virtual void UnidentifiedVirtual73();
    virtual void UnidentifiedVirtual74();
    virtual void UnidentifiedVirtual75();
    virtual void UnidentifiedVirtual76();
    virtual void UnidentifiedVirtual77();
    virtual void UnidentifiedVirtual78();
    virtual void UnidentifiedVirtual79();
    virtual void UnidentifiedVirtual7A();
    virtual void UnidentifiedVirtual7B();
    virtual void UnidentifiedVirtual7C();
    virtual void UnidentifiedVirtual7D();
    virtual void UnidentifiedVirtual7E();
    virtual void UnidentifiedVirtual7F();
    virtual void UnidentifiedVirtual80();
    virtual void UnidentifiedVirtual81();
    virtual void UnidentifiedVirtual82();
    virtual void UnidentifiedVirtual83();
    virtual void UnidentifiedVirtual84();
    virtual void UnidentifiedVirtual85();
    virtual void UnidentifiedVirtual86();
    virtual void UnidentifiedVirtual87();
    virtual void UnidentifiedVirtual88();
    virtual void UnidentifiedVirtual89();
    virtual void UnidentifiedVirtual8A();
    virtual NiAVObject* Get3D(bool firstPerson);
};

struct NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};

struct NiBound {
    NiPoint3 center;
    float radius;
};

class NiAVObject {
public:
    virtual void UnidentifiedVirtual00();
    virtual void UnidentifiedVirtual01();
    virtual void UnidentifiedVirtual02();
    virtual void UnidentifiedVirtual03();
    virtual NiNode* IsNode();
    virtual void UnidentifiedVirtual05();
    virtual void UnidentifiedVirtual06();
    virtual void UnidentifiedVirtual07();
    virtual BSGeometry* IsGeometry();

    uint32_t refCount;
    const char* name;
    void* controller;
    void* extraData;
    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiTransform previousWorld;
    NiBound worldBound;
    void* collisionObject;
    uint64_t flags;
    void* userData;
    float fadeAmount;
    float lastUpdated;
};

class NiChildArray {
public:
    virtual ~NiChildArray();

    NiAVObject** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
    uint16_t growBy;
};

class NiNode : public NiAVObject {
public:
    NiChildArray children;
};

enum VisitResult {
    kContinue,
    kStop,
};

struct ReferenceGeometryVisitor {
    TESObjectREFR*& reference;
};

void BSDismember_CalculateBoneOriginOffset(TESObjectREFR* reference, BSGeometry* geometry);
VisitResult BSVisit_TraverseScenegraphGeometries(NiAVObject* object, ReferenceGeometryVisitor& visitor);

// src: reasoned name from the reference's scene geometry traversal.
void VisitReferenceGeometry(TESObjectREFR* reference)
{
    NiAVObject* root = reference->Get3D(false);
    VisitResult result = kContinue;
    ReferenceGeometryVisitor visitor = {reference};

    if (!root)
        return;

    if (BSGeometry* geometry = root->IsGeometry()) {
        BSDismember_CalculateBoneOriginOffset(visitor.reference, geometry);
        return;
    }

    if (NiNode* node = root->IsNode()) {
        unsigned int size = node->children.size;
        for (unsigned int index = 0; index < size; ++index) {
            if (result == kStop)
                break;

            NiAVObject* child = node->children.data[index];
            result = BSVisit_TraverseScenegraphGeometries(child, visitor);
        }
    }
}
}   // namespace f4m_1402993d0

// @f4 0x140299490
// BSDismember::CalculateBoneOriginOffset   bsdismemberutils.cpp:920
namespace f4m_1402994a0 {
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *begin() { return !size ? 0 : static_cast<T *>(this->data); }
  T *end() { return !size ? 0 : static_cast<T *>(this->data) + size; }
  template <class F> void ForEach(F &f) {
    for (T *it = begin(), *last = end(); it != last; ++it)
      if (f(*it) != 1)
        break;

  }
};

class __declspec(align(16)) NiPoint4 {
public:
  NiPoint4 &operator=(const NiPoint4 &src) {
    Set(src.x, src.y, src.z, src.w);
    return *this;
  }
  void Set(float fX, float fY, float fZ, float fW) {
    x = fX;
    y = fY;
    z = fZ;
    w = fW;
  }
  float x, y, z, w;
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
};
class NiTransform {
public:
  NiTransform() : m_fScale(1.0f) {}
  bool IsIdentity() const;
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};

class NiAVObject;
class Actor;

class BSSkinInstance {
public:
  void *vtable;
  unsigned int refCount;
  BSTArray<NiAVObject *> kBones;
  char pad28[0x60 - 0x28];
  NiTransform kRootParentToSkin;
};
class BSGeometry {
public:
  char pad0[0x140];
  BSSkinInstance *spSkinInstance;
};

struct BoneOriginVisitor {
  Actor *const &apActor;
  BSSkinInstance *const &pskin;
  unsigned int &currboneindex;
  int operator()(NiAVObject *const &apBone) const;
};
extern int lambda_db6fec29_op_call(const BoneOriginVisitor &aVisitor, NiAVObject *const &apBone);
inline int BoneOriginVisitor::operator()(NiAVObject *const &apBone) const { return lambda_db6fec29_op_call(*this, apBone); }

namespace BSDismember {
void CalculateBoneOriginOffset(Actor *apActor, BSGeometry *apGeometry);
}

// src: PC_PDB_2019 0x1402994a0
void BSDismember::CalculateBoneOriginOffset(Actor *apActor, BSGeometry *apGeometry) {
  BSSkinInstance *pskin = apGeometry->spSkinInstance;
  if (apActor) {
    if (pskin) {
      NiTransform pivotoffset;
      pivotoffset = pskin->kRootParentToSkin;
      if (pivotoffset.IsIdentity()) {
        unsigned int currboneindex = 0;
        BoneOriginVisitor visitor = {apActor, pskin, currboneindex};
        pskin->kBones.ForEach(visitor);
      }
    }
  }
}
}   // namespace f4m_1402994a0

// @f4 0x140299620
// BSDismember::CalculateValidDismembermentLocations   bsdismemberutils.cpp:1270
namespace f4m_140299630 {
class Context_140299630
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual void V98();
    virtual void V99();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void* GetTarget() throw();     // 0x468
};

void BSTObjectArenaScrapAllocBase_ctor(void* self) throw();

class ChunkQueue_1402a0190
{
public:
    ~ChunkQueue_1402a0190() throw();

    char head[8];
    void* first;
    void** cursor;
    void* second;
    __m128i zero;
    void* tail;
    uint32_t count;
};

struct Capture_140299630
{
    Capture_140299630(bool* f, Context_140299630** c) throw() : flag(f), context(c) {}
    bool* flag;
    Context_140299630** context;
};

void BSVisit_TraverseScenegraphGeometries_2(void* target, ChunkQueue_1402a0190** queue) throw();
void BSTObjectArena_ForEach(ChunkQueue_1402a0190* queue, const Capture_140299630& capture) throw();

void BSDismember_CalculateValidDismembermentLocations(Context_140299630* context, bool flag)
{
    uint64_t storage[8];
    ChunkQueue_1402a0190* queue = (ChunkQueue_1402a0190*)storage;
    BSTObjectArenaScrapAllocBase_ctor(queue->head);
    queue->first = 0;
    queue->cursor = &queue->first;
    queue->second = 0;
    queue->zero = _mm_setzero_si128();
    queue->tail = 0;
    queue->count = 0;
    ChunkQueue_1402a0190* pointer = queue;
    BSVisit_TraverseScenegraphGeometries_2(context->GetTarget(), &pointer);
    BSTObjectArena_ForEach(queue, Capture_140299630(&flag, &context));
    queue->ChunkQueue_1402a0190::~ChunkQueue_1402a0190();
}
}   // namespace f4m_140299630

// @f4 0x1402996d0
// BSDismember::CalculateValidDismembermentLocations   bsdismemberutils.cpp:1304
namespace f4m_1402996e0 {
struct ItemBlock_1402996e0
{
    void* items[0x20];
    ItemBlock_1402996e0* next;
};

struct Collection_1402996e0
{
    void* unk00;
    ItemBlock_1402996e0* head;
    ItemBlock_1402996e0** headRef;
    void* unk18;
    void* unk20;
    void* unk28;
    void** current;
    uint32_t count;
};

extern "C" void BSTObjectArenaScrapAllocBase_ctor(Collection_1402996e0* collection);
extern "C" void BSVisit_TraverseScenegraphGeometries_3(void* source, Collection_1402996e0** result);
extern "C" void BSDismember_CalculateValidDismembermentLocations_2(void* context, void* item);
extern "C" void BSTObjectArena_dtor(Collection_1402996e0* collection);

// src: PC_PDB_2019 0x1402996e0
void BSDismember_CalculateValidDismembermentLocations_3(void* context, void* source)
{
    Collection_1402996e0 collection;
    BSTObjectArenaScrapAllocBase_ctor(&collection);
    collection.head = nullptr;
    collection.headRef = &collection.head;
    collection.unk18 = nullptr;
    collection.unk20 = nullptr;
    collection.unk28 = nullptr;
    collection.current = nullptr;
    collection.count = 0;

    Collection_1402996e0* result = &collection;
    BSVisit_TraverseScenegraphGeometries_3(source, &result);

    ItemBlock_1402996e0* block = collection.head;
    uint32_t remaining = collection.count;
    void** it = collection.current;
    void** end = (void**)((char*)block + 0x100);

    while (remaining != 0)
    {
        void* item = *it;
        --remaining;
        BSDismember_CalculateValidDismembermentLocations_2(context, item);
        ++it;
        if (it >= end)
        {
            block = block->next;
            if (block)
            {
                it = (void**)block;
                end = (void**)((char*)block + 0x100);
            }
        }
    }

    BSTObjectArena_dtor(&collection);
}
}   // namespace f4m_1402996e0

// @f4 0x1402997b0
// BSDismember::CalculateValidDismembermentLocations   bsdismemberutils.cpp:976
namespace f4m_1402997c0 {
class Arg1;
struct Local18;
struct Localm38;
struct Type3_0;
struct Result0;
struct Type5_10;
struct Type6_10;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual Result0* V59();
};

struct Local18
{
	Type3_0* p0;
};

struct Localm38
{
	void* p0;
	void* p8;
	void* p10;
	void* p18;
	void* p20;
	void* p28;
};

struct Type3_0
{
	char pad00[0x10];
	Type6_10* p10;
};

struct Result0
{
	char pad00[0x10];
	Type5_10* p10;
};

struct Type5_10
{
	char pad00[0x60];
	unsigned char u60;
};

struct Type6_10
{
	char pad00[0x60];
	unsigned char u60;
};

unsigned __int64 Actor_GetBodyPartData(unsigned __int64);
void BGSBodyPartData_ForEachPart(unsigned __int64, void*);

Type3_0* BSDismember_CalculateValidDismembermentLocations_2(unsigned __int64 auiArg0, Arg1* apArg1)
{
	Localm38 kLocalm38;
	Local18 kLocal18;
	Result0* r0 = apArg1->V59();
	kLocalm38.p0 = &kLocal18;
	kLocal18.p0 = (Type3_0*)r0;
	kLocalm38.p8 = &auiArg0;
	kLocalm38.p10 = &apArg1;
	kLocalm38.p18 = &auiArg0;
	kLocalm38.p20 = &kLocal18;
	kLocalm38.p28 = &kLocalm38;
	Type3_0* v4;
	v4 = (Type3_0*)r0;
	if (r0)
	{
	Type5_10* v0 = (Type5_10*)r0->p10;
	Type3_0* v3;
	v3 = (Type3_0*)v0;
	if (!v0 || !v0->u60)
	{
	unsigned __int64 r1 = Actor_GetBodyPartData(auiArg0);
	BGSBodyPartData_ForEachPart(r1, &kLocalm38.p18);
	Type3_0* v1 = (Type3_0*)kLocal18.p0;
	Type6_10* v2 = (Type6_10*)v1->p10;
	if (v2)
	{
	v2->u60 = 1;
	}
	v3 = (Type3_0*)v1;
	}
	v4 = (Type3_0*)v3;
	}
	return v4;
}
}   // namespace f4m_1402997c0

// @f4 0x140299860
// BSDismember::CalculateBoneOriginOffset   bsdismemberutils.cpp:858
namespace f4m_140299870 {
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *begin() { return !size ? 0 : static_cast<T *>(this->data); }
  T *end() { return !size ? 0 : static_cast<T *>(this->data) + size; }
  template <class F> void ForEach(F &f) {
    for (T *it = begin(), *last = end(); it != last; ++it)
      if (f(*it) != 1)
        break;

  }
};

class __declspec(align(16)) NiPoint4 {
public:
  NiPoint4 &operator=(const NiPoint4 &src) {
    Set(src.x, src.y, src.z, src.w);
    return *this;
  }
  void Set(float fX, float fY, float fZ, float fW) {
    x = fX;
    y = fY;
    z = fZ;
    w = fW;
  }
  float x, y, z, w;
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
};
class NiTransform {
public:
  NiTransform() : m_fScale(1.0f) {}
  bool IsIdentity() const;
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};

class NiAVObject;
class TESRace;
enum SEX {};

class BSSkinInstance {
public:
  void *vtable;
  unsigned int refCount;
  BSTArray<NiAVObject *> kBones;
  char pad28[0x60 - 0x28];
  NiTransform kRootParentToSkin;
};
class BSGeometry {
public:
  char pad0[0x140];
  BSSkinInstance *spSkinInstance;
};

struct BoneOriginVisitor {
  TESRace *const &apRace;
  const SEX &aeGender;
  BSSkinInstance *const &pskin;
  unsigned int &currboneindex;
  int operator()(NiAVObject *const &apBone) const;
};
extern int lambda_aae1f05c_op_call(const BoneOriginVisitor &aVisitor, NiAVObject *const &apBone);
inline int BoneOriginVisitor::operator()(NiAVObject *const &apBone) const { return lambda_aae1f05c_op_call(*this, apBone); }

namespace BSDismember {
void CalculateBoneOriginOffset(TESRace *apRace, BSGeometry *apGeometry, SEX aeGender);
}

// src: PC_PDB_2019 0x140299870
void BSDismember::CalculateBoneOriginOffset(TESRace *apRace, BSGeometry *apGeometry, SEX aeGender) {
  BSSkinInstance *pskin = apGeometry->spSkinInstance;
  if (apRace) {
    if (pskin) {
      NiTransform pivotoffset;
      pivotoffset = pskin->kRootParentToSkin;
      if (pivotoffset.IsIdentity()) {
        unsigned int currboneindex = 0;
        BoneOriginVisitor visitor = {apRace, aeGender, pskin, currboneindex};
        pskin->kBones.ForEach(visitor);
      }
    }
  }
}
}   // namespace f4m_140299870

// @f4 0x14029a320
// BSDismember::FindSkinnedBoneIndex   bsdismemberutils.cpp:1334
namespace f4m_14029a330 {
struct Object_14029a330 {
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint64_t unk28;             
    uint64_t unk30;             
    uint64_t unk38;             
    uint64_t unk40;             
    void* unk48;                
};

struct Context_14029a330 {
    void** result;              
    Object_14029a330** object;  
};

struct NameInfo_14029a330 {
    const char* name;           
    uint32_t unk08;             
};

struct Scratch_14029a330 {
    char buffer[0x1000];        
    NameInfo_14029a330 info;    
};

struct String_14029a330 {
    const char* text;           
};

extern "C" const char DAT_142c4bb83;
extern "C" void* BSFlattenedBoneTree_Find(void* allocator, int count);
extern "C" int lambda_8f881acc_op_call(Context_14029a330* context, const void* value);
extern "C" const char* BSFixedString_QString(const char* name);
extern "C" void BSStringT_SPrintF(char* buffer, const char* format, const char* value);
extern "C" void* BSFixedString_ctor(String_14029a330* self, const char* text);
extern "C" void BSFixedString_dtor(String_14029a330* self);

int BSDismember_FindSkinnedBoneIndex(Object_14029a330* object, const char* name)
{
    String_14029a330 value;
    void* result = BSFlattenedBoneTree_Find(object->unk48, 1);
    Context_14029a330 context;
    context.result = &result;
    context.object = &object;
    int status = lambda_8f881acc_op_call(&context, name);
    if (status != -1)
        return status;

    Scratch_14029a330 scratch;
    scratch.info.name = 0;
    scratch.info.unk08 = 0;
    const char* source = BSFixedString_QString(name);
    BSStringT_SPrintF(scratch.buffer, "%s_skin", source);
    const char* chosen = scratch.info.name != 0 ? scratch.info.name : &DAT_142c4bb83;
    void* built = BSFixedString_ctor(&value, chosen);
    int outcome = lambda_8f881acc_op_call(&context, built);
    BSFixedString_dtor(&value);
    return outcome;
}
}   // namespace f4m_14029a330

// @f4 0x14029a710
// BSDismember::ExtractVertexData   bsdismemberutils.cpp:65
namespace f4m_14029a720 {
struct Object;

struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010[0x10];
    uint8_t unknown020[0x10];
    uint8_t unknown030[0x10];
    uint8_t unknown040[0x10];
    uint8_t unknown050[0x10];
    uint8_t unknown060[0x10];
    uint8_t unknown070[0x10];
    uint8_t unknown080[0x1];
    uint8_t unknown081[0x1];
    uint8_t unknown082[0x1];
    uint8_t unknown083[0xd];
    uint16_t unknown090;
};

void BSGraphics_Utility_UnpackVertexData(void*, uint16_t, uint64_t, uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint8_t*, Object*, uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint8_t*);  // BSGraphics::Utility::UnpackVertexData (src: PDB 1.10.155)

namespace BSDismember {
    void ExtractVertexData(void*, uint16_t, uint64_t, Object*);
}

// src: PDB 1.10.155 (function name, parameter names)
void BSDismember::ExtractVertexData(void* vertices, uint16_t index, uint64_t vertexDesc, Object* vD)
{
    vD->unknown090 = index;
    BSGraphics_Utility_UnpackVertexData(vertices, index, vertexDesc, vD->unknown020, vD->unknown060, vD->unknown070, vD->unknown030, vD->unknown040, vD->unknown050, vD, vD->unknown010, vD->unknown080, vD->unknown081, vD->unknown082, vD->unknown083);
}
}   // namespace f4m_14029a720

// @f4 0x14029b0a0
// BSDismember::StoreTriData   bsdismemberutils.cpp:249
namespace f4m_14029b0b0 {
struct Vec3_14029b0b0
{
    float x;
    float y;
    float z;

    Vec3_14029b0b0& operator=(const Vec3_14029b0b0& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct Vec4_14029b0b0
{
    float x;
    float y;
    float z;
    float w;
};

// One input vertex of a triangle.
struct Vertex_14029b0b0
{
    Vec4_14029b0b0 vectorA;             // 0x00
    Vec4_14029b0b0 vectorB;             // 0x10
    Vec3_14029b0b0 point0;              // 0x20
    char pad2C[0x30 - 0x2C];
    Vec3_14029b0b0 point1;              // 0x30
    char pad3C[0x40 - 0x3C];
    Vec3_14029b0b0 point2;              // 0x40
    char pad4C[0x50 - 0x4C];
    Vec3_14029b0b0 point3;              // 0x50
    char pad5C[0x60 - 0x5C];
    unsigned __int64 value60;           // 0x60
    char pad68[0x80 - 0x68];
    unsigned char color[4];             // 0x80
    char pad84[0x90 - 0x84];
    unsigned short key;                 // 0x90
    char pad92[0xA0 - 0x92];
    unsigned short slot;                // 0xA0
    char padA2[0xB0 - 0xA2];
    unsigned int valueB0;               // 0xB0
};

// Vertex and index storage for up to 0x800 vertices, one array per attribute.
struct TriangleBatch_14029b0b0
{
    Vec3_14029b0b0 points[4][0x800];    // 0x000000
    unsigned __int64 values[0x800];     // 0x018000
    char pad1C000[0x20000 - 0x1C000];
    Vec4_14029b0b0 vectors[2][0x800];   // 0x020000
    unsigned char colors[0x800][4];     // 0x030000
    unsigned int extras[0x800];         // 0x032000
    unsigned short indices[0x1800];     // 0x034000
    unsigned short keys[0x800];         // 0x037000
    char pad38000[0x346000 - 0x38000];
    unsigned short triangleTags[0x800]; // 0x346000
    unsigned short indexCount;          // 0x347000
    unsigned short vertexCount;         // 0x347002
};

void BSDismember_StoreTriData(Vertex_14029b0b0* first, Vertex_14029b0b0* second, Vertex_14029b0b0* third,
                   TriangleBatch_14029b0b0* batch, unsigned char tag)
{
    unsigned short foundThird = 0xFFFF;
    unsigned short foundSecond = 0xFFFF;
    unsigned short foundFirst = 0xFFFF;
    for (unsigned short i = 0; i < batch->vertexCount; ++i)
    {
        if (first->key != 0xFFFF && batch->keys[i] == first->key)
            foundFirst = i;
        else if (first->slot != 0xFFFF)
            foundFirst = first->slot;

        if (second->key != 0xFFFF && batch->keys[i] == second->key)
            foundSecond = i;
        else if (second->slot != 0xFFFF)
            foundSecond = second->slot;

        if (third->key != 0xFFFF && batch->keys[i] == third->key)
            foundThird = i;
        else if (third->slot != 0xFFFF)
            foundThird = third->slot;
    }

    if (foundFirst != 0xFFFF)
    {
        batch->indices[batch->indexCount] = foundFirst;
    }
    else if (batch->vertexCount < 0x800)
    {
        batch->points[0][batch->vertexCount] = first->point0;
        batch->points[1][batch->vertexCount] = first->point1;
        batch->points[2][batch->vertexCount] = first->point2;
        batch->points[3][batch->vertexCount] = first->point3;
        batch->vectors[0][batch->vertexCount] = first->vectorA;
        batch->values[batch->vertexCount] = first->value60;
        batch->vectors[1][batch->vertexCount] = first->vectorB;
        batch->colors[batch->vertexCount][0] = first->color[0];
        batch->colors[batch->vertexCount][1] = first->color[1];
        batch->colors[batch->vertexCount][2] = first->color[2];
        batch->colors[batch->vertexCount][3] = first->color[3];
        batch->extras[batch->vertexCount] = first->valueB0;
        batch->keys[batch->vertexCount] = first->key;
        first->slot = batch->vertexCount;
        batch->indices[batch->indexCount] = first->slot;
        ++batch->vertexCount;
    }
    ++batch->indexCount;

    if (foundSecond != 0xFFFF)
    {
        batch->indices[batch->indexCount] = foundSecond;
    }
    else if (batch->vertexCount < 0x800)
    {
        batch->points[0][batch->vertexCount] = second->point0;
        batch->points[1][batch->vertexCount] = second->point1;
        batch->points[2][batch->vertexCount] = second->point2;
        batch->points[3][batch->vertexCount] = second->point3;
        batch->vectors[0][batch->vertexCount] = second->vectorA;
        batch->values[batch->vertexCount] = second->value60;
        batch->vectors[1][batch->vertexCount] = second->vectorB;
        batch->colors[batch->vertexCount][0] = second->color[0];
        batch->colors[batch->vertexCount][1] = second->color[1];
        batch->colors[batch->vertexCount][2] = second->color[2];
        batch->colors[batch->vertexCount][3] = second->color[3];
        batch->extras[batch->vertexCount] = second->valueB0;
        batch->keys[batch->vertexCount] = second->key;
        second->slot = batch->vertexCount;
        batch->indices[batch->indexCount] = second->slot;
        ++batch->vertexCount;
    }
    ++batch->indexCount;

    if (foundThird != 0xFFFF)
    {
        batch->indices[batch->indexCount] = foundThird;
    }
    else if (batch->vertexCount < 0x800)
    {
        batch->points[0][batch->vertexCount] = third->point0;
        batch->points[1][batch->vertexCount] = third->point1;
        batch->points[2][batch->vertexCount] = third->point2;
        batch->points[3][batch->vertexCount] = third->point3;
        batch->vectors[0][batch->vertexCount] = third->vectorA;
        batch->values[batch->vertexCount] = third->value60;
        batch->vectors[1][batch->vertexCount] = third->vectorB;
        batch->colors[batch->vertexCount][0] = third->color[0];
        batch->colors[batch->vertexCount][1] = third->color[1];
        batch->colors[batch->vertexCount][2] = third->color[2];
        batch->colors[batch->vertexCount][3] = third->color[3];
        batch->extras[batch->vertexCount] = third->valueB0;
        batch->keys[batch->vertexCount] = third->key;
        third->slot = batch->vertexCount;
        batch->indices[batch->indexCount] = third->slot;
        ++batch->vertexCount;
    }
    ++batch->indexCount;

    batch->triangleTags[batch->indexCount / 3 - 1] = tag;
}
}   // namespace f4m_14029b0b0

// @f4 0x14029c1e0
// BSDismember::GetReferencePoseForBone   bsdismemberutils.cpp:831
namespace f4m_14029c1f0 {
class NiPoint4
{
public:
    struct NiPoint4Struct
    {
        float x;
        float y;
        float z;
        float w;
    };

    void Set(float fX, float fY, float fZ, float fW) throw() { v.x = fX; v.y = fY; v.z = fZ; v.w = fW; }
    NiPoint4& operator=(const NiPoint4& pt) throw() { Set(pt.v.x, pt.v.y, pt.v.z, pt.v.w); return *this; }

    union
    {
        NiPoint4Struct v;
        float m_pt[4];
    };
};

class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& mat) throw()
    {
        for (int i = 0; i < 3; i++)
            m_pEntry[i] = mat.m_pEntry[i];
        return *this;
    }

    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiAVObject : public NiRefObject
{
public:
    unsigned char pad10[0x70 - 0x10];
    NiTransform m_kWorld;
};

class NiNode : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const throw() { return m_pObject; }

    T* m_pObject;
};

class TESModel
{
public:
    void* pVTable;
    BSFixedString cModel;
    unsigned char pad10[0x20];
};

class TESRace
{
public:
    unsigned char pad00[0xc0];
    TESModel pSkeletonModel[2];
};

enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE = 0
    };
}

namespace BSModelDB
{
namespace DBTraits
{
    struct ArgsType
    {
        ArgsType() throw() : pData(0), bFlag0(false), bFlag1(false), bFlag2(false), bFlag3(false), bFlag4(false), bFlag5(true) {}

        void* pData;
        unsigned char bFlag0 : 1;
        unsigned char bFlag1 : 1;
        unsigned char bFlag2 : 1;
        unsigned char bFlag3 : 1;
        unsigned char bFlag4 : 1;
        unsigned char bFlag5 : 1;
    };
}
}

namespace BSModelDB
{
    BSResource::ErrorCode Demand(const char* apPath, NiPointer<NiNode>& arspNode, const DBTraits::ArgsType& arArgs) throw();
}

struct UpdateRequest
{
    UpdateRequest() throw() : fTime(0.0f), pData0(0), pData1(0), uiFlags(0) {}

    float fTime;
    void* pData0;
    void* pData1;
    unsigned int uiFlags;
};

void ProcessForwardableRequest(void* apObject, void* apRequest) throw();

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryCore, bool abDFS) throw();
};

namespace BSDismember
{
    // src: PC_PDB_2019 0x14029c1f0
    bool GetReferencePoseForBone(TESRace* apRace, BSFixedString const& arBoneName, NiTransform& arReferencePose, SEX aeGender) throw()
    {
        bool bFound = false;
        if (apRace)
        {
            TESModel* pModel = &apRace->pSkeletonModel[aeGender];
            if (!pModel->cModel.QLength())
                pModel = &apRace->pSkeletonModel[SEX_MALE];

            NiPointer<NiNode> spNode;
            BSModelDB::DBTraits::ArgsType argstype;
            BSModelDB::Demand(pModel->cModel.QString(), spNode, argstype);

            UpdateRequest request;
            ProcessForwardableRequest(spNode, &request);

            bool update = true;
            NiAVObject* spskeleton = BSUtilities::GetObjectByName(spNode, arBoneName, update, update);
            if (spskeleton)
            {
                bFound = true;
                arReferencePose = spskeleton->m_kWorld;
            }
        }
        return bFound;
    }
}
}   // namespace f4m_14029c1f0

// @f4 0x14029c3c0
// <lambda_aae1f05c74a05630a59d8cf23889b48a>::operator()   bsdismemberutils.cpp:868
namespace f4m_14029c3d0 {
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;

struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};

struct PackedRotation {
  __m128 row[3];
  __m128 rotate(__m128 v) const {
    PackedRotation weighted;
    weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
    weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
    weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
    __m128 sum = _mm_add_ps(weighted.row[1], weighted.row[0]);
    return _mm_add_ps(sum, weighted.row[2]);
  }
};

struct AffineMatrix {
  PackedRotation rotation;
  __m128 origin;
  __m128 vector() const { return origin; }
  void setVector(__m128 v) { origin = v; }
};

struct NiMatrix3 {
  struct Row {
    float cells[4];
    Row &operator=(const Row &rhs) {
      cells[0] = rhs.cells[0];
      cells[1] = rhs.cells[1];
      cells[2] = rhs.cells[2];
      cells[3] = rhs.cells[3];
      return *this;
    }
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];
};
// The translation and uniform scale occupy one aligned four-float row.
struct NiTransform {
  NiMatrix3 rotation;
  union {
    float packed[4];
    struct {
      NiPoint3 translation;
      float scale;
    };
  };

  __m128 vector() const { return _mm_load_ps(packed); }
  void setVector(__m128 v) { _mm_store_ps(packed, v); }

  NiTransform() : scale(1.0f) {}

  explicit NiTransform(const AffineMatrix &m) : scale(1.0f) { store(m); }

  NiTransform &operator=(const NiTransform &src) {
    store(src.load());
    return *this;
  }
  AffineMatrix load() const {
    AffineMatrix value;
    value.setVector(vector());
    value.rotation.row[2] = static_cast<__m128>(rotation.row[2]);
    value.rotation.row[0] = static_cast<__m128>(rotation.row[0]);
    value.rotation.row[1] = static_cast<__m128>(rotation.row[1]);
    return value;
  }
  void store(const AffineMatrix &value) {
    rotation.row[0] = value.rotation.row[0];
    rotation.row[1] = value.rotation.row[1];
    rotation.row[2] = value.rotation.row[2];
    setVector(value.vector());
  }
};

struct TransformKey {
  const char *text;
};
struct SourceRecord {
  void *recordHeader[2];
  TransformKey name;
};
struct TransformEntry {
  void *entryData[2];
  NiTransform transform;
};
struct TransformList {
  void *listHeader[2];
  TransformEntry *entries;
};
struct TransformTarget {
  unsigned char state[0x40];
  TransformList *list;
  unsigned char geometry[0x18];
  NiTransform transform;
};
struct TransformLookup;
extern bool BSDismember_GetReferencePoseForBone_2(TransformLookup *, const TransformKey &,
                          NiTransform &, unsigned int);
struct TransformSearch {
  TransformLookup *const &lookup;
  const unsigned int &key;
  TransformTarget *const &target;
  unsigned int &index;
};
int lambda_aae1f05c_op_call(const TransformSearch &search, SourceRecord *const &record) {
  NiTransform found;
  if (record && BSDismember_GetReferencePoseForBone_2(search.lookup, record->name, found, search.key)) {
    TransformTarget *target = search.target;
    const NiTransform &rhs = target->list->entries[search.index].transform;
    AffineMatrix product;
    const AffineMatrix right = rhs.load();
    const AffineMatrix left = found.load();
    const PackedRotation &basis = left.rotation;
    product.rotation.row[0] = basis.rotate(right.rotation.row[0]);
    product.rotation.row[1] = basis.rotate(right.rotation.row[1]);
    product.rotation.row[2] = basis.rotate(right.rotation.row[2]);
    const __m128 offset = right.vector();
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0), basis.row[0]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0xaa), basis.row[2]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0x55), basis.row[1]);
    __m128 rotated = _mm_add_ps(_mm_add_ps(y, x), z);
    __m128 factor = _mm_shuffle_ps(left.vector(), left.vector(), 0xff);
    __m128 translation = _mm_and_ps(left.vector(), DirectX_g_XMMask3);
    __m128 w = _mm_and_ps(right.vector(), DirectX_g_XMMaskW);
    __m128 xyz = _mm_and_ps(rotated, DirectX_g_XMMask3);
    __m128 composed = _mm_or_ps(w, xyz);
    product.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
    NiTransform result;
    result = NiTransform(product);
    target->transform.rotation = result.rotation;
    target->transform.translation = result.translation;
    target->transform.scale = result.scale;
    return 0;
  }
  ++search.index;
  return 1;
}
}   // namespace f4m_14029c3d0

// @f4 0x14029c6a0
// <lambda_db6fec291fd6fddd2461b16db5302b3b>::operator()   bsdismemberutils.cpp:930
namespace f4m_14029c6b0 {
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;

struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};

struct PackedRotation {
  __m128 row[3];
  __m128 rotate(__m128 v) const {
    PackedRotation weighted;
    weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
    weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
    weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
    __m128 sum = _mm_add_ps(weighted.row[1], weighted.row[0]);
    return _mm_add_ps(sum, weighted.row[2]);
  }
};

struct AffineMatrix {
  PackedRotation rotation;
  __m128 origin;
  __m128 vector() const { return origin; }
  void setVector(__m128 v) { origin = v; }
};

struct NiMatrix3 {
  struct Row {
    float cells[4];
    Row &operator=(const Row &rhs) {
      cells[0] = rhs.cells[0];
      cells[1] = rhs.cells[1];
      cells[2] = rhs.cells[2];
      cells[3] = rhs.cells[3];
      return *this;
    }
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];
};
// The translation and uniform scale occupy one aligned four-float row.
struct NiTransform {
  NiMatrix3 rotation;
  union {
    float packed[4];
    struct {
      NiPoint3 translation;
      float scale;
    };
  };

  __m128 vector() const { return _mm_load_ps(packed); }
  void setVector(__m128 v) { _mm_store_ps(packed, v); }

  NiTransform() : scale(1.0f) {}

  explicit NiTransform(const AffineMatrix &m) : scale(1.0f) { store(m); }

  NiTransform &operator=(const NiTransform &src) {
    store(src.load());
    return *this;
  }
  AffineMatrix load() const {
    AffineMatrix value;
    value.setVector(vector());
    value.rotation.row[2] = static_cast<__m128>(rotation.row[2]);
    value.rotation.row[0] = static_cast<__m128>(rotation.row[0]);
    value.rotation.row[1] = static_cast<__m128>(rotation.row[1]);
    return value;
  }
  void store(const AffineMatrix &value) {
    rotation.row[0] = value.rotation.row[0];
    rotation.row[1] = value.rotation.row[1];
    rotation.row[2] = value.rotation.row[2];
    setVector(value.vector());
  }
};

struct TransformKey {
  const char *text;
};
struct SourceRecord {
  void *recordHeader[2];
  TransformKey name;
};
struct TransformEntry {
  void *entryData[2];
  NiTransform transform;
};
struct TransformList {
  void *listHeader[2];
  TransformEntry *entries;
};
struct TransformTarget {
  unsigned char state[0x40];
  TransformList *list;
  unsigned char geometry[0x18];
  NiTransform transform;
};
struct TransformLookup;
extern bool BSDismember_GetReferencePoseForBone(TransformLookup *, const TransformKey &,
                          NiTransform &);
struct TransformSearch {
  TransformLookup *const &lookup;
  TransformTarget *const &target;
  unsigned int &index;
};
int lambda_db6fec29_op_call(const TransformSearch &search, SourceRecord *const &record) {
  NiTransform found;
  if (record && BSDismember_GetReferencePoseForBone(search.lookup, record->name, found)) {
    TransformTarget *target = search.target;
    const NiTransform &rhs = target->list->entries[search.index].transform;
    AffineMatrix product;
    const AffineMatrix right = rhs.load();
    const AffineMatrix left = found.load();
    const PackedRotation &basis = left.rotation;
    product.rotation.row[0] = basis.rotate(right.rotation.row[0]);
    product.rotation.row[1] = basis.rotate(right.rotation.row[1]);
    product.rotation.row[2] = basis.rotate(right.rotation.row[2]);
    const __m128 offset = right.vector();
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0), basis.row[0]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0xaa), basis.row[2]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0x55), basis.row[1]);
    __m128 rotated = _mm_add_ps(_mm_add_ps(y, x), z);
    __m128 factor = _mm_shuffle_ps(left.vector(), left.vector(), 0xff);
    __m128 translation = _mm_and_ps(left.vector(), DirectX_g_XMMask3);
    __m128 w = _mm_and_ps(right.vector(), DirectX_g_XMMaskW);
    __m128 xyz = _mm_and_ps(rotated, DirectX_g_XMMask3);
    __m128 composed = _mm_or_ps(w, xyz);
    product.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
    NiTransform result;
    result = NiTransform(product);
    target->transform.rotation = result.rotation;
    target->transform.translation = result.translation;
    target->transform.scale = result.scale;
    return 0;
  }
  ++search.index;
  return 1;
}
}   // namespace f4m_14029c6b0

// @f4 0x14029c970
// <lambda_96ea360c0e44a5005a260c32b4dd14f8>::operator()   bsdismemberutils.cpp:959
namespace f4m_14029c980 {
struct Target
{
	void BSDismember_CalculateBoneOriginOffset();
};

// src: reasoned - functor: runs BSDismember_CalculateBoneOriginOffset on the captured object; always returns 0.
struct DeferredCall
{
	uint32_t lambda_96ea360c_op_call();

	Target** target;  // 00
};

uint32_t DeferredCall::lambda_96ea360c_op_call()
{
	(*target)->BSDismember_CalculateBoneOriginOffset();
	return 0;
}
}   // namespace f4m_14029c980

// @f4 0x14029d830
// <lambda_fd9da5dd8443d2262bef46937ec3954a>::operator()   bsdismemberutils.cpp:1200
namespace f4m_14029d840 {
// The target vtable a heap-stored callable starts with, the memory manager's
// instance buffer and its init fence.
extern const unsigned char DAT_142c6a6e8[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

class Actor;
class BSFlattenedBoneTree;
class NiNode;
class ProcessBone;
struct BGSBodyPart;
struct BonePartVisitor;
struct BoneSegmentVisitor;
struct BoneVisitorFunction;
struct FuncTarget;

void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* initFence);                               // MemoryManager::UpdateInitState   // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int alignment, bool aligned);    // MemoryManager::Allocate         // src: PDB 1.10.155
NiNode* Actor_GetNodeFromBodyPart(Actor* apActor, unsigned char cLimb);                               // Actor::GetNodeFromBodyPart      // src: PDB 1.10.155
BSFlattenedBoneTree* BSFlattenedBoneTree_Find(NiNode* apRoot, int iFirstPerson);                   // BSFlattenedBoneTree::Find       // src: PDB 1.10.155
int BSFlattenedBoneTree_GetBoneIndex(BSFlattenedBoneTree* apTree, const BSFixedString* apBoneName);          // BSFlattenedBoneTree::GetBoneIndex  // src: PDB 1.10.155
void BSFlattenedBoneTree_ForEachChild(BSFlattenedBoneTree* apTree, int iBoneIndex, BoneVisitorFunction* pfn); // BSFlattenedBoneTree::ForEachChild<std::function<...> >  // src: PDB 1.10.155
void lambda_2a0e6c0b_op_call(ProcessBone* apProcessBone, NiNode* apNode, unsigned int uiSegmentId); // <lambda_2a0e6c0b...>::operator()  // src: PDB 1.10.155
void BSVisit_TraverseScenegraphNodes(NiNode* apRoot, const BoneSegmentVisitor* pVisitor);                   // BSVisit::TraverseScenegraphNodes<...>  // src: PDB 1.10.155

// A scene graph node; only its name is read here.  // src: PDB 1.10.155
class NiNode
{
public:
    void* apVtbl;              // 0x00
    unsigned int m_uiRefCount; // 0x08
    unsigned int pad0C;        // 0x0C
    BSFixedString m_kName;     // 0x10
};

// A skinned mesh's segment table: how many segments it has and whether the
// dismemberment code treats it as a single one.  // src: PDB 1.10.155
class BSGeometrySegmentData
{
public:
    struct Segment;
    struct DrawData;

    void* apVtbl;                             // 0x00
    unsigned int m_uiRefCount;                // 0x08
    unsigned int pad0C;                       // 0x0C
    void* spSharedData;                       // 0x10
    Segment* pSegments;                       // 0x18
    DrawData* pSegmentDrawData;               // 0x20
    unsigned int uiNumDraws;                  // 0x28
    unsigned int uiNumSegments;               // 0x2C
    unsigned int uiTotalNumSegments;          // 0x30
    unsigned int uiTotalNumPrimitives;        // 0x34
    unsigned int uiSegToZeroMap;              // 0x38
    bool bSegmentsChanged;                    // 0x3C
    bool bIgnoreSegments;                     // 0x3D
};

// One body part's damage and dismemberment data.  // src: PDB 1.10.155
struct PART_DATA
{
    unsigned char pad00[0x94];              // 0x00: damage, debris and impact data
    unsigned __int8 cFlags;                 // 0x94
    unsigned __int8 cType;                  // 0x95
    unsigned char pad96[0x0A];              // 0x96: the remaining counts
    unsigned __int8 cGeometrySegmentIndex;  // 0xA0
};

// A body part of the actor's body part table.  // src: PDB 1.10.155
struct BGSBodyPart
{
    unsigned char pad00[0x80];  // 0x00: names, hit reaction data and the models
    PART_DATA Data;             // 0x80
};

// The bone stand-in the visitors of the dismemberment code capture.  // src: PC_PDB_2019
class ProcessBone
{
public:
    BSGeometrySegmentData** psegdata;  // 0x00
    Actor** apActor;                   // 0x08
    void** apGeometry;                 // 0x10
};

// What the body part visitor captures.  // src: PC_PDB_2019
struct BonePartVisitor
{
    Actor** apActor;                 // 0x00
    BSGeometrySegmentData** psegdata; // 0x08
    ProcessBone* pProcessBone;       // 0x10
};

// What the scene graph walk captures.  // src: PC_PDB_2019
struct BoneSegmentVisitor
{
    ProcessBone* pProcessBone;  // 0x00
    unsigned int* pSegmentId;   // 0x08
};

// Actor's vtable as far as this visitor needs it: the 3D getter.  // src: CommonLibF4
struct ActorVtbl
{
    void* apSlots[0x8B];                                               // 0x000
    NiNode* (*pGet3D)(Actor* apActor, bool abFirstPerson);             // 0x458
};

// The 0x20-byte function wrapper the bone walk fills: small-object storage and
// the heap target it points at.  // src: PDB 1.10.155
struct BoneVisitorFunction
{
    void* apStorage[3];  // 0x00
    FuncTarget* pTarget; // 0x18
};

// What the bone visitor the walk stores captures: the bone stand-in, the segment
// the part's geometry uses and the wrapper itself.  // src: PC_PDB_2019
struct BoneVisitorLambda
{
    ProcessBone* pProcessBone;    // 0x00
    unsigned int* pSegmentId;     // 0x08
    BoneVisitorFunction* pfn;     // 0x10
};

// The wrapper's target vtable: copy, move, call, type and the self-deleter.
// src: PDB 1.10.155
struct FuncTargetVtbl
{
    void* apCopy;                                                         // 0x00
    void* apMove;                                                         // 0x08
    void* apCall;                                                         // 0x10
    void* apType;                                                         // 0x18
    void (*pDeleteThis)(FuncTarget* pTarget, bool abDeallocate);          // 0x20
};

// The vtable of the callable base class (std::_Func_base), which its constructor sets first.
extern "C" const unsigned char DAT_142c6a698[];

// std::_Func_base: the heap block a function wrapper points at starts with its vtable.  // src: PDB 1.10.155
struct FuncTarget
{
    FuncTarget() : apVtbl((const FuncTargetVtbl*)DAT_142c6a698) {}

    const FuncTargetVtbl* apVtbl;    // 0x00
};

// std::_Func_impl up to its own vtable.
struct BoneVisitorTargetHeader : FuncTarget
{
    BoneVisitorTargetHeader() { apVtbl = (const FuncTargetVtbl*)DAT_142c6a6e8; }
};

// std::_Callable_obj: the stored lambda.
struct BoneVisitorCallee
{
    BoneVisitorCallee(const BoneVisitorLambda& arLambda) : kObject(arLambda) {}

    BoneVisitorLambda kObject;       // 0x00
};

// std::allocator: empty.
struct BoneVisitorAllocator
{
    BoneVisitorAllocator() {}
    BoneVisitorAllocator(const BoneVisitorAllocator&) {}
};

// The callable the walk stores: the lambda and the allocator it came from.  // src: PDB 1.10.155
struct BoneVisitorTarget : BoneVisitorTargetHeader
{
    BoneVisitorTarget(const BoneVisitorLambda& arLambda, const BoneVisitorAllocator& arAllocator)
        : kCallee(arLambda), kAllocator(arAllocator)
    {
    }

    BoneVisitorCallee kCallee;       // 0x08: the callable the walk stores
    BoneVisitorAllocator kAllocator; // 0x20: to 0x28, the size the wrapper asks for
};

// Checks one body part for dismemberment: finds the bone it hangs from and walks
// that bone's children with the segment the part's geometry uses.
// src: PC_PDB_2019 0x14029d840 (<lambda_fd9da5dd8443d2262bef46937ec3954a>::operator())
char lambda_fd9da5dd_op_call(BonePartVisitor* this_, const BGSBodyPart* apBodyPart)
{
    unsigned char cFlags = apBodyPart->Data.cFlags;
    if ((cFlags & 1) != 0 && (cFlags & 0x10) == 0)
    {
        unsigned int segmentid = apBodyPart->Data.cGeometrySegmentIndex;
        NiNode* pNode = Actor_GetNodeFromBodyPart(*this_->apActor, apBodyPart->Data.cType);
        if (pNode != nullptr)
        {
            BSGeometrySegmentData* psegdata = *this_->psegdata;
            unsigned int uiNumSegments = psegdata->bIgnoreSegments ? 1 : psegdata->uiNumSegments;
            if (uiNumSegments > segmentid)
            {
                NiNode* pGeometry = (*(ActorVtbl**)*this_->apActor)->pGet3D(*this_->apActor, false);
                BSFlattenedBoneTree* pBoneTree = BSFlattenedBoneTree_Find(pGeometry, 1);
                BoneVisitorFunction fn;
                if (pBoneTree != nullptr)
                {
                    BoneVisitorLambda kLambda;
                    kLambda.pProcessBone = this_->pProcessBone;
                    kLambda.pSegmentId = &segmentid;
                    kLambda.pfn = &fn;
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    BoneVisitorAllocator kAllocator;
                    void* pMemory = MemoryManager_Allocate(DAT_1438cc980, sizeof(BoneVisitorTarget), 0, false);
                    if (pMemory == nullptr)
                    {
                        std::_Xbad_alloc();
                        __debugbreak();
                    }
                    FuncTarget* pTarget = ::new (pMemory) BoneVisitorTarget(kLambda, kAllocator);
                    fn.pTarget = pTarget;
                    lambda_2a0e6c0b_op_call(this_->pProcessBone, pNode, segmentid);
                    int iBoneIndex = BSFlattenedBoneTree_GetBoneIndex(pBoneTree, &pNode->m_kName);
                    BSFlattenedBoneTree_ForEachChild(pBoneTree, iBoneIndex, &fn);
                    if (fn.pTarget != nullptr)
                        fn.pTarget->apVtbl->pDeleteThis(fn.pTarget, fn.pTarget != (FuncTarget*)&fn);
                }
                else
                {
                    BoneSegmentVisitor* pVisitor = (BoneSegmentVisitor*)&fn;   // the walk reuses the wrapper's storage
                    pVisitor->pProcessBone = this_->pProcessBone;
                    pVisitor->pSegmentId = &segmentid;
                    BSVisit_TraverseScenegraphNodes(pNode, pVisitor);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_14029d840

// @f4 0x14029da00
// <lambda_58e31d7c1dd6056d2cf2741969a949de>::operator()   bsdismemberutils.cpp:1117
namespace f4m_14029da10 {
struct Context_14029da10
{
    char pad[0x347158];
    uint32_t current;               // 0x347158
};

struct Table_14029da10;

bool BSGeometrySegmentData_IsSubSegmentCuttable(Table_14029da10* table, uint32_t id, uint32_t current);
int BSGeometrySegmentData_FindFirstEmptyCutOffsetEntry(Table_14029da10* table, uint32_t id, uint32_t value);
void BSGeometrySegmentData_SetValidCutOffset(Table_14029da10* table, uint32_t id, uint32_t current, int index, float amount);
void BSDismember_ProcessSegmentFaceCut(Context_14029da10* ctx, uint32_t a, uint32_t b, uint32_t c, uint32_t* out);
bool BSDismember_ValidateMeatCapData(Context_14029da10* ctx);

struct Lambda_14029da10
{
    Context_14029da10** ctx;        // 0x00
    Table_14029da10** table;        // 0x08
    uint32_t* id;                  // 0x10
    Table_14029da10** table2;       // 0x18
    float* amount;                 // 0x20
    bool* found;                   // 0x28

    int lambda_58e31d7c_op_call(uint32_t value);
};

int Lambda_14029da10::lambda_58e31d7c_op_call(uint32_t value)
{
    int result = 1;
    (*ctx)->current = value;
    if (BSGeometrySegmentData_IsSubSegmentCuttable(*table, *id, (*ctx)->current))
    {
        uint32_t unused;
        BSDismember_ProcessSegmentFaceCut(*ctx, 0, 0, 0, &unused);
        Context_14029da10* c = *ctx;
        if (BSDismember_ValidateMeatCapData(c))
        {
            int index = BSGeometrySegmentData_FindFirstEmptyCutOffsetEntry(*table, *id, value);
            if (index != -1)
                BSGeometrySegmentData_SetValidCutOffset(*table2, *id, (*ctx)->current, index, *amount);
            else
                *found = true;
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_14029da10

// @f4 0x14029db20
// <lambda_df3f751e4063cc55eb9b1b40f2ea0816>::operator()   bsdismemberutils.cpp:1217
namespace f4m_14029db30 {
extern "C" void* BSFlattenedBoneTree_GetBoneNode(void* self, uint32_t id);
extern "C" void lambda_2a0e6c0b_op_call(void* a, void* b, uint32_t c);
extern "C" void BSFlattenedBoneTree_ForEachChild(void* self, uint32_t id, void* arg);

struct Cls_14029db30 {
    void* unk00;
    uint32_t* unk08;
    void* unk10;
};

extern "C" void lambda_df3f751e_op_call(Cls_14029db30* self, void* a, uint32_t id)
{
    void* p = BSFlattenedBoneTree_GetBoneNode(a, id);
    if (p != nullptr && *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x100) != nullptr) {
        lambda_2a0e6c0b_op_call(self->unk00, p, *self->unk08);
    }
    BSFlattenedBoneTree_ForEachChild(a, id, self->unk10);
}
}   // namespace f4m_14029db30

// @f4 0x14029dbb0
// <lambda_b23c6cc715853700ee4e0440c5cece9b>::operator()   bsdismemberutils.cpp:1238
namespace f4m_14029dbc0 {
uint64_t lambda_2a0e6c0b_op_call(uint64_t, uint64_t, uint32_t);

uint32_t lambda_b23c6cc7_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x100);
    if (value1 == 0) {
        return 0;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value2);
    lambda_2a0e6c0b_op_call(value3, arg2, value4);
    return 0;
}
}   // namespace f4m_14029dbc0

// @f4 0x14029dbf0
// <lambda_7f50d6b812ffeb7603c2ea7ac6aa04bd>::operator()   bsdismemberutils.cpp:1274
namespace f4m_14029dc00 {
class DispatchInterface14029dc00_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BSTObjectArena_Reserve(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern uint64_t FixedStrings_strSkinnedDecalNode;

uint32_t lambda_7f50d6b8_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult191 = reinterpret_cast<DispatchInterface14029dc00_13*>(arg2)->Invoke();
    if (!(callResult191 == 0)) {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(callResult191 + 0x28);
        const uint64_t value341 = FixedStrings_strSkinnedDecalNode;
        const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value301 + 0x10);
        if (!(value411 == value341)) {
            const uint64_t value471 = *reinterpret_cast<const uint64_t*>(arg1);
            const uint64_t callResult501 = BSTObjectArena_Reserve(value471, value341, value301);
            if (!(callResult501 == 0)) {
                *reinterpret_cast<uint64_t*>(callResult501) = callResult191;
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult191)->value);
            }
        }
    }
    return 0;
}
}   // namespace f4m_14029dc00

// @f4 0x14029dc70
// <lambda_c15769e4b8e7df94f868658a5bb455d3>::operator()   bsdismemberutils.cpp:1282
namespace f4m_14029dc80 {
uint64_t BSDismember_CalculateBoneOriginOffset_2(uint64_t);
uint64_t BSDismember_CalculateValidDismembermentLocations_2(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback14029dc80_1e)(uint64_t);
typedef uint64_t (*MemberCallback14029dc80_2f)(uint64_t);
typedef uint64_t (*MemberCallback14029dc80_49)(uint64_t);
uint64_t BSGeometrySegmentSharedData_ClearValidCutOffsets(uint64_t);

uint32_t lambda_c15769e4_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value191 = *reinterpret_cast<const uint8_t*>(value101);
    if (!(value191 == 0)) {
        const uint64_t value241 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t value271 = *reinterpret_cast<const uint64_t*>(value241);
        const uint64_t callResult301 = (*reinterpret_cast<const MemberCallback14029dc80_1e*>(value271 + 0x1d8))(value241);
        if (!(callResult301 == 0)) {
            const uint64_t value411 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value411);
            const uint64_t callResult471 = (*reinterpret_cast<const MemberCallback14029dc80_2f*>(value441 + 0x1d8))(value411);
            const uint64_t value531 = *reinterpret_cast<const uint64_t*>(callResult471 + 0x10);
            if (!(value531 == 0)) {
                BSGeometrySegmentSharedData_ClearValidCutOffsets(value531);
            }
            const uint64_t value671 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value671);
            const uint64_t callResult731 = (*reinterpret_cast<const MemberCallback14029dc80_49*>(value701 + 0x1d8))(value671);
            const uint64_t value791 = *reinterpret_cast<const uint64_t*>(callResult731 + 0x10);
            if (!(value791 == 0)) {
                *reinterpret_cast<uint8_t*>(value791 + 0x60) = 0;
            }
        }
    }
    const uint64_t value921 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value961 = *reinterpret_cast<const uint64_t*>(value921);
    BSDismember_CalculateBoneOriginOffset_2(value961);
    const uint64_t value1041 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value1081 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value1111 = *reinterpret_cast<const uint64_t*>(value1041);
    BSDismember_CalculateValidDismembermentLocations_2(value1111, value1081);
    return 1;
}
}   // namespace f4m_14029dc80

// @f4 0x14029dd10
// <lambda_40041bb632408e92aace41d6ea91315a>::operator()   bsdismemberutils.cpp:1308
namespace f4m_14029dd20 {
class DispatchInterface14029dd20_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BSTObjectArena_Reserve(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint32_t lambda_40041bb6_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult191 = reinterpret_cast<DispatchInterface14029dd20_13*>(arg2)->Invoke();
    if (!(callResult191 == 0)) {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult331 = BSTObjectArena_Reserve(value301);
        if (!(callResult331 == 0)) {
            *reinterpret_cast<uint64_t*>(callResult331) = callResult191;
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult191)->value);
        }
    }
    return 0;
}
}   // namespace f4m_14029dd20

// @f4 0x14029dd70
// <lambda_97616fedea39acfe278efa16e49b2a0e>::operator()   bsdismemberutils.cpp:1316
namespace f4m_14029dd80 {
extern "C" {
    void BSDismember_CalculateValidDismembermentLocations_2(void* param_rcx, void* param_rdx);
}

int32_t lambda_97616fed_op_call(void* param_rcx, void* param_rdx)
{
    void* param_rcx_deref_1 = *(void**)param_rcx;
    void* param_rdx_deref = *(void**)param_rdx;
    void* param_rcx_deref_2 = *(void**)param_rcx_deref_1;

    BSDismember_CalculateValidDismembermentLocations_2(param_rcx_deref_2, param_rdx_deref);

    return 1;
}
}   // namespace f4m_14029dd80

// @f4 0x14029e060
// <lambda_ddd42e682d4216e409fc4b0785ce0db0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14029e070 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_ddd42e68_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14029e070

// @f4 0x14029e0e0
// <lambda_36ad7138d9420750f0540101101fa1ee>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14029e0f0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_36ad7138_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14029e0f0

// @f4 0x14029e170
// <lambda_a509bc0d8f7fddfa006876dfb41d129e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14029e180 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_a509bc0d_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14029e180

// @f4 0x14029e190
// <lambda_a509bc0d8f7fddfa006876dfb41d129e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14029e1a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_a509bc0d(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14029e1a0

// @f4 0x14029e1e0
// <lambda_388f7affbb17bea53f68b61784666735>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14029e1f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_388f7aff_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14029e1f0

// @f4 0x14029e230
// <lambda_388f7affbb17bea53f68b61784666735>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14029e240 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_388f7aff(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14029e240

// @f4 0x14029e350
// std::function<enum BSContainer::ForEachResult __cdecl(BSFlattenedBoneTree const &,int)>::function<enum BSContainer::ForEachResult __cdecl(BSFlattenedBoneTree const &,int)><<lambda_df3f751e4063cc55eb9b   functional:673
namespace f4m_14029e360 {
struct MemoryManager
{
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142c6a6e8;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct Closure
{
    void* first;
    void* second;
    void* third;
};

struct Implementation
{
    const void* vtable;
    Closure closure;
    char allocator;
};

struct Callback
{
    void* space[3];
    Implementation* implementation;
};

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

// Stores a heap copy of a three-pointer closure in a callback wrapper and returns the wrapper.
Callback* std_function_ctor(Callback* callback, Closure& closure)
{
    Implementation* object = std::allocator<Implementation>().allocate(1);
    object->vtable = &DAT_142c6a6e8;
    object->closure = closure;
    callback->implementation = object;
    return callback;
}
}   // namespace f4m_14029e360

// @f4 0x14029e3f0
// BSTObjectArena<NiPointer<BSSubIndexTriShape>,BSTObjectArenaScrapAlignAlloc<16>,32>::Add<BSSubIndexTriShape *>   bstobjectarena.h:195
namespace f4m_14029e400 {
extern "C" void* BSTObjectArena_Reserve(void* self);

struct FUN_14029e400_Struct {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct FUN_14029e400_Ref {
    void* unk00;
    volatile long refCount;
};

extern "C" uint32_t BSTObjectArena_Add(FUN_14029e400_Struct* self, void* value)
{
    void** slot = reinterpret_cast<void**>(BSTObjectArena_Reserve(self));
    if (slot != nullptr) {
        *slot = value;
        if (value != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<FUN_14029e400_Ref*>(value)->refCount);
        }
    }
    return self->unk38 - 1;
}
}   // namespace f4m_14029e400

// @f4 0x14029e430
// BSTObjectArena<BSDismember::DismembermentData,BSTObjectArenaScrapAlignAlloc<16>,1>::Allocate<BSDismember::DismembermentData::InitParams>   bstobjectarena.h:169
namespace f4m_14029e440 {
void* BSTObjectArena_Reserve_2();
void BSDismember_DismembermentData_ctor(void*, void*);

void BSTObjectArena_Allocate(void*, void* object)
{
    void* result = BSTObjectArena_Reserve_2();
    if (result != 0) {
        BSDismember_DismembermentData_ctor(result, object);
    }
}
}   // namespace f4m_14029e440

// @f4 0x14029e460
// ArrayPartitionRecursive<BSDismember::SortedBoneData,<lambda_d340c0ac30dc938d4568bad2024053b0>,BSScrapArrayAllocator>   bstarrayalg.inl:49
namespace f4m_14029e470 {
// src: PC_PDB_2019 0x14029e470

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::data)[aiIndex]; }
};

namespace BSDismember {
	struct SortedBoneData {
		unsigned char ucIndex;
		float fAveragedWeight;
	};
}

struct BoneWeightFunctor {
	bool operator()(const BSDismember::SortedBoneData& arLeft, const BSDismember::SortedBoneData& arRight) const
	{
		return arLeft.fAveragedWeight < arRight.fAveragedWeight;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot))
			--uiHigh;
		while (uiLow < uiHigh && !arFunctor(arArray[uiLow], kPivot))
			++uiLow;
		if (uiLow < uiHigh) {
			unsigned __int64* pFirst = (unsigned __int64*)&arArray[uiLow];
			unsigned __int64* pSecond = (unsigned __int64*)&arArray[uiHigh];
			unsigned __int64 kTemp = *pFirst;
			*pFirst = *pSecond;
			*pSecond = kTemp;
		}
	}
	unsigned __int64* pFirst = (unsigned __int64*)&arArray[aiLowIndex];
	unsigned __int64* pSecond = (unsigned __int64*)&arArray[uiHigh];
	unsigned __int64 kTemp = *pFirst;
	*pFirst = *pSecond;
	*pSecond = kTemp;
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BSDismember::SortedBoneData, BoneWeightFunctor, BSScrapArrayAllocator>(BSTArray<BSDismember::SortedBoneData, BSScrapArrayAllocator>&, const BoneWeightFunctor&, unsigned int, unsigned int);
}   // namespace f4m_14029e470

// @f4 0x14029e580
// ArrayQuickSortRecursive<BSDismember::SortedBoneData,<lambda_d340c0ac30dc938d4568bad2024053b0>,BSScrapArrayAllocator>   bstarrayalg.inl:75
namespace f4m_14029e590 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_f(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_14029e590

// @f4 0x14029e610
// BSTArray<BSDismember::ConnectedTRI,BSScrapArrayAllocator>::ConstructItems<BSDismember::ConnectedTRI const &>   bstarray.inl:1352
namespace f4m_14029e620 {
// addr: 0x14029e620
// src: reasoned

void __fastcall BSTArray_ctor(void* dst, const void* src);

struct ConnectedTRI_14029e620 {
    uint64_t uiMyTriID;
    char data8[32];
    uint8_t bVisited;
};

struct ConnectedTRIArray_14029e620 {
    void* pad0;
    ConnectedTRI_14029e620* pBuffer;
};

void __fastcall BSTArray_ConstructItems(ConnectedTRIArray_14029e620* pArray, uint32_t aiStartIndex, uint32_t aiCount, const ConnectedTRI_14029e620* apItem)
{
    ConnectedTRI_14029e620* pCurrent = &pArray->pBuffer[aiStartIndex];
    if (aiCount != 0) {
        uint64_t count = aiCount;
        do {
            if (pCurrent != nullptr) {
                pCurrent->uiMyTriID = apItem->uiMyTriID;
                BSTArray_ctor(pCurrent->data8, apItem->data8);
                pCurrent->bVisited = apItem->bVisited;
            }
            ++pCurrent;
            --count;
        } while (count != 0);
    }
}
}   // namespace f4m_14029e620

// @f4 0x14029e750
// BSTArray<NiTransform const *,BSTArrayHeapAllocator>::ForEach<<lambda_2964c14f2b551bd6e10a5ddbc50f738e> >   bstarray.h:712
namespace f4m_14029e760 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_2964c14f_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_2964c14f_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14029e760

// @f4 0x14029e7c0
// BSTObjectArena<unsigned int,BSTObjectArenaScrapAlignAlloc<16>,32>::ForEach<<lambda_58e31d7c1dd6056d2cf2741969a949de> >   bstobjectarena.h:401
namespace f4m_14029e7d0 {
namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

class BSGeometrySegmentData
{
public:
    bool IsSubSegmentCuttable(unsigned int auiSegment, unsigned int auiSubSegment) const;
    unsigned int FindFirstEmptyCutOffsetEntry(unsigned int auiSegment, unsigned int auiSubSegment);
    void SetValidCutOffset(unsigned int auiSegment, unsigned int auiSubSegment,
                           unsigned int auiEntry, float afOffset) const;
};

namespace BSDismember
{
    struct MeatCapData
    {
        unsigned char data[0x347158];
    };

    class DismembermentData
    {
    public:
        MeatCapData kMeatCapData;
        unsigned int uiSubSegment;
    };

    bool ProcessSegmentFaceCut(DismembermentData*, bool, bool, bool, bool&);
    bool ValidateMeatCapData(MeatCapData*);
}

struct lambda_58e31d7c1dd6056d2cf2741969a949de
{
    BSDismember::DismembermentData*& rpDismembermentData;
    BSGeometrySegmentData*& rpSegmentData;
    unsigned int& ruiSegment;
    BSGeometrySegmentData*& rpValidCutData;
    float& rfCutOffset;
    bool& rbNoFreeCutOffset;

    __forceinline BSContainer::ForEachResult operator()(unsigned int auiSubSegment) const
    {
        rpDismembermentData->uiSubSegment = auiSubSegment;
        if (rpSegmentData->IsSubSegmentCuttable(ruiSegment, rpDismembermentData->uiSubSegment)) {
            bool bFaceCut;
            BSDismember::ProcessSegmentFaceCut(rpDismembermentData, false, false, false, bFaceCut);
            // Q14: Name the meat cap before validation.
            BSDismember::MeatCapData& rMeatCapData = rpDismembermentData->kMeatCapData;
            if (BSDismember::ValidateMeatCapData(&rMeatCapData)) {
                const unsigned int uiEntry =
                    rpSegmentData->FindFirstEmptyCutOffsetEntry(ruiSegment, auiSubSegment);
                if (uiEntry != static_cast<unsigned int>(-1))
                    rpValidCutData->SetValidCutOffset(
                        ruiSegment, rpDismembermentData->uiSubSegment, uiEntry, rfCutOffset);
                else
                    rbNoFreeCutOffset = true;
                return BSContainer::kStop;
            }
        }
        return BSContainer::kContinue;
    }
};

template <unsigned int Alignment>
class BSTObjectArenaScrapAlignAlloc
{
    void* pAllocator;
};

template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator
{
    struct Page
    {
        T aItems[PageSize];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

public:
    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& aFunctor) const;
};

// src: PC_PDB_2019 0x14029e7d0
template <>
template <>
BSContainer::ForEachResult BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::
    ForEach(const lambda_58e31d7c1dd6056d2cf2741969a949de& aFunctor) const
{
    const Page* pPage = pHead;
    unsigned int uiRemaining = Size;
    const unsigned int* pItem = reinterpret_cast<const unsigned int*>(pCurrHeadPos);
    const unsigned int* pEnd = pPage->aItems + 32;
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (uiRemaining--) {
        if (eResult != BSContainer::kContinue)
            break;
        eResult = aFunctor(*pItem);
        ++pItem;
        if (pItem >= pEnd) {
            pPage = pPage->pNext;
            if (pPage) {
                pItem = pPage->aItems;
                pEnd = pPage->aItems + 32;
            }
        }
    }
    return eResult;
}
}   // namespace f4m_14029e7d0

// @f4 0x14029e960
// BSTObjectArena<NiPointer<BSSubIndexTriShape>,BSTObjectArenaScrapAlignAlloc<16>,32>::ForEach<<lambda_97616fedea39acfe278efa16e49b2a0e> >   bstobjectarena.h:401
namespace f4m_14029e970 {
struct ChunkPage_14029e970 {
    uint64_t items[32];
    ChunkPage_14029e970* next;
};

extern "C" void BSDismember_CalculateValidDismembermentLocations_2(void* obj, uint64_t item);

struct ChunkQueue_14029e970 {
    uint64_t u00;
    ChunkPage_14029e970* headPage;
    uint64_t u10;
    uint64_t u18;
    uint64_t u20;
    uint64_t u28;
    uint64_t* headPtr;
    uint32_t count;

    uint32_t BSTObjectArena_ForEach_2(void*** visitor);
};

// Iterates over queued items across 256-byte pages and invokes BSDismember_CalculateValidDismembermentLocations_2 for each.
// src: reasoned name
uint32_t ChunkQueue_14029e970::BSTObjectArena_ForEach_2(void*** visitor) {
    ChunkPage_14029e970* page = headPage;
    uint32_t rem = count;
    uint64_t* cur = headPtr;
    uint64_t* pageEnd = page->items + 32;
    while (rem) {
        --rem;
        BSDismember_CalculateValidDismembermentLocations_2(**visitor, *cur);
        ++cur;
        if (cur >= pageEnd) {
            page = page->next;
            if (page) {
                cur = page->items;
                pageEnd = page->items + 32;
            }
        }
    }
    return 1;
}
}   // namespace f4m_14029e970

// @f4 0x14029ea00
// BSTArray<NiAVObject const *,BSTArrayHeapAllocator>::ForEach<<lambda_aae1f05c74a05630a59d8cf23889b48a> >   bstarray.h:712
namespace f4m_14029ea10 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_aae1f05c_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_2(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_aae1f05c_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14029ea10

// @f4 0x14029ea70
// BSTObjectArena<NiPointer<BSSubIndexTriShape>,BSTObjectArenaScrapAlignAlloc<16>,32>::ForEach<<lambda_c15769e4b8e7df94f868658a5bb455d3> >   bstobjectarena.h:401
namespace f4m_14029ea80 {
// addr: 0x14029ea80
// src: PC_PDB_2019 0x14029ea80
// src: public symbol name, PC_PDB_2019 0x14029ea80

struct Shared_14029ea80
{
    uint8_t pad00[0x60];
    uint8_t bFlag;
    void BSGeometrySegmentSharedData_ClearValidCutOffsets() throw();
};

struct SegData_14029ea80
{
    uint8_t pad00[0x10];
    Shared_14029ea80* pShared;
};

struct Geom_14029ea80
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
    virtual void v44();
    virtual void v45();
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
    virtual SegData_14029ea80* GetSegments();
};

struct Block_14029ea80
{
    Geom_14029ea80* items[32];
    Block_14029ea80* pNext;
};

struct Ref_14029ea80;
struct Actor_14029ea80;
void BSDismember_CalculateBoneOriginOffset_2(Ref_14029ea80* a) throw();
void BSDismember_CalculateValidDismembermentLocations_2(Actor_14029ea80* a, Geom_14029ea80* g) throw();

struct Lambda_14029ea80
{
    bool* pFlag;
    Ref_14029ea80** ppActor;
};

struct Arena_14029ea80
{
    uint64_t pad00;
    Block_14029ea80* pHead;
    uint8_t pad10[0x20];
    Geom_14029ea80** pCurr;
    uint32_t uiSize;
};

int BSTObjectArena_ForEach(Arena_14029ea80* self, const Lambda_14029ea80* f) throw()
{
    Block_14029ea80* pBlock = self->pHead;
    uint32_t n = self->uiSize;
    Geom_14029ea80** p = self->pCurr;
    Geom_14029ea80** pEnd = pBlock->items + 32;
    while (n != 0)
    {
        n--;
        if (*f->pFlag)
        {
            if ((*p)->GetSegments())
            {
                SegData_14029ea80* s = (*p)->GetSegments();
                if (s->pShared)
                    s->pShared->BSGeometrySegmentSharedData_ClearValidCutOffsets();
                s = (*p)->GetSegments();
                if (s->pShared)
                    s->pShared->bFlag = 0;
            }
        }
        BSDismember_CalculateBoneOriginOffset_2(*f->ppActor);
        BSDismember_CalculateValidDismembermentLocations_2((Actor_14029ea80*)*f->ppActor, *p);
        p++;
        if (p >= pEnd)
        {
            pBlock = pBlock->pNext;
            if (pBlock)
            {
                p = pBlock->items;
                pEnd = pBlock->items + 32;
            }
        }
    }
    return 1;
}
}   // namespace f4m_14029ea80

// @f4 0x14029eb60
// BSTArray<NiAVObject const *,BSTArrayHeapAllocator>::ForEach<<lambda_db6fec291fd6fddd2461b16db5302b3b> >   bstarray.h:712
namespace f4m_14029eb70 {
struct Entry14029eb70;
struct Visitor14029eb70;

struct EntryArray14029eb70 {
    Entry14029eb70** entries;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    Entry14029eb70** At(uint32_t index) const
    {
        Entry14029eb70** entry = 0;
        if (size)
            entry = entries + index;
        return entry;
    }
};

int32_t lambda_db6fec29_op_call(Visitor14029eb70* visitor, Entry14029eb70** entry);

// Visits every entry; stops and returns the result as soon as one is not 1 (continue).
int32_t BSTArray_ForEach_3(EntryArray14029eb70* array, Visitor14029eb70* visitor)
{
    int32_t result = 1;
    Entry14029eb70** it = array->At(0);
    Entry14029eb70** end = array->At(array->size);
    for (; it != end; ++it) {
        result = lambda_db6fec29_op_call(visitor, it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14029eb70

// @f4 0x14029ec50
// BSFlattenedBoneTree::ForEachChild<std::function<enum BSContainer::ForEachResult __cdecl(BSFlattenedBoneTree const &,int)> >   bsflattenedbonetree.h:353
namespace f4m_14029ec60 {
namespace BSContainer
{
    enum ForEachResult { kAbort = 0, kContinue = 1 };
}

class BSFlattenedBoneTree
{
public:
    struct FlattenedBone
    {
        char pad00[0x82];
        uint16_t firstChild;     // 0x82
        uint16_t childCount;    // 0x84
        uint16_t nextSibling;    // 0x86
        char pad88[0xa0 - 0x88];
    };

    template <class F>
    BSContainer::ForEachResult ForEachChild(int aBoneIndex, const F& arFunctor) const;

    char pad00[0x148];
    FlattenedBone* pBoneA;      // 0x148
};

// src: PC_PDB_2019 0x14029ec60
template <class F>
BSContainer::ForEachResult BSFlattenedBoneTree::ForEachChild(int aBoneIndex, const F& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    const FlattenedBone& bone = pBoneA[aBoneIndex];
    int count = bone.childCount;
    if (count)
    {
        uint16_t child = bone.firstChild;
        for (int i = 0; i < count; ++i)
        {
            const FlattenedBone& current = pBoneA[(int16_t)child];
            result = arFunctor(*this, (int16_t)child);
            if (result == BSContainer::kAbort)
                break;
            child = current.nextSibling;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSFlattenedBoneTree::ForEachChild<std::function<BSContainer::ForEachResult (const BSFlattenedBoneTree&, int)> >(int, const std::function<BSContainer::ForEachResult (const BSFlattenedBoneTree&, int)>&) const;
}   // namespace f4m_14029ec60

// @f4 0x14029ed10
// BGSBodyPartData::ForEachPart<<lambda_fd9da5dd8443d2262bef46937ec3954a> >   bgsbodypartdata.h:75
namespace f4m_14029ed20 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

extern const unsigned char DAT_142c6a6e8[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

struct NiNode
{
    uint8_t reserved00[0x10];
    uint8_t kName[8];
};

struct ActorRef_14029ed20;
struct ActorVtable_14029ed20
{
    void* reservedSlots[139];
    NiNode* (*GetRootNode)(ActorRef_14029ed20* actor, int mode);
};

struct ActorRef_14029ed20
{
    ActorVtable_14029ed20* vtable;
};

struct BSGeometrySegmentData
{
    uint8_t reserved00[0x2c];
    uint32_t uiNumSegments;
    uint8_t reserved30[0xd];
    uint8_t bIgnoreSegments;
};

struct ProcessBoneCallable;
struct BGSBodyPart;

struct DismembermentFunctor
{
    ActorRef_14029ed20** apActor;
    BSGeometrySegmentData** psegdata;
    ProcessBoneCallable* processBone;
    inline void operator()(BGSBodyPart* part) const;
};

struct BGSBodyPart
{
    uint8_t reserved00[0x114];
    uint8_t cFlags;
    uint8_t cType;
    uint8_t reserved116[0xa];
    uint8_t cGeometrySegmentIndex;
};

struct DismembermentFunctor;

struct BGSBodyPartData
{
    uint8_t reserved00[0x58];
    BGSBodyPart* pPartArray[26];

    void BGSBodyPartData_ForEachPart(DismembermentFunctor* arFunctor);
};

struct BoneTree;

struct BoneFunctionImpl;
struct BoneTreeFunction;

struct BoneFunctionVtable
{
    void* reservedSlots[4];
    void (*_Delete_this)(BoneFunctionImpl* impl, bool deallocate);
};

struct BoneFunctionBase
{
    const BoneFunctionVtable* vtable;

    BoneFunctionBase(const BoneFunctionVtable* vtable_) : vtable(vtable_) {}
    BoneFunctionBase() : vtable(nullptr) {}
};

struct BoneTreeFunction;

struct BoneCallable
{
    ProcessBoneCallable* processBone;
    const unsigned int* segmentIndex;
    BoneTreeFunction* function;

    BoneCallable(ProcessBoneCallable* processBone_, const unsigned int* segmentIndex_, BoneTreeFunction* function_)
        : processBone(processBone_), segmentIndex(segmentIndex_), function(function_)
    {
    }
};

struct BoneFunctionImpl : BoneFunctionBase
{
    ProcessBoneCallable* processBone;
    const unsigned int* segmentIndex;
    BoneTreeFunction* function;

    BoneFunctionImpl() {}
    BoneFunctionImpl(BoneCallable callable)
        : BoneFunctionBase((const BoneFunctionVtable*)DAT_142c6a6e8), processBone(callable.processBone), segmentIndex(callable.segmentIndex), function(callable.function)
    {
    }
};

struct BoneTreeFunction
{
    uint8_t space[0x18];
    BoneFunctionImpl* impl;
};

struct FallbackVisitor
{
    ProcessBoneCallable* processBone;
    const unsigned int* segmentIndex;
};

NiNode* Actor_GetNodeFromBodyPart(ActorRef_14029ed20* actor, unsigned int limb) throw(); // Q14:
BoneTree* BSFlattenedBoneTree_Find(NiNode* rootNode, int mode) throw(); // Q14:
void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* initFence) throw(); // Q14:
void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int alignment, bool aligned) throw(); // Q14:
void lambda_2a0e6c0b_op_call(ProcessBoneCallable* processBone, NiNode* node, unsigned int segmentIndex) throw(); // Q14:
int BSFlattenedBoneTree_GetBoneIndex(BoneTree* boneTree, const uint8_t* name) throw(); // Q14:
int BSFlattenedBoneTree_ForEachChild(BoneTree* boneTree, int boneIndex, BoneTreeFunction* function) throw(); // Q14:
void BSVisit_TraverseScenegraphNodes(NiNode* node, FallbackVisitor* visitor) throw(); // Q14:

inline void DismembermentFunctor::operator()(BGSBodyPart* part) const
{
    uint8_t cFlags = part->cFlags;
    if ((cFlags & 1) != 0 && (cFlags & 0x10) == 0)
    {
        unsigned int cType = part->cType;
        unsigned int cGeometrySegmentIndex = part->cGeometrySegmentIndex;
        NiNode* nodeFromBodyPart = Actor_GetNodeFromBodyPart(*this->apActor, cType);
        if (nodeFromBodyPart != nullptr)
        {
            BSGeometrySegmentData* segmentData = *this->psegdata;
            unsigned int uiNumSegments = 1;
            if (segmentData->bIgnoreSegments == 0)
                uiNumSegments = segmentData->uiNumSegments;
            if (uiNumSegments > cGeometrySegmentIndex)
            {
                NiNode* rootNode = (*this->apActor)->vtable->GetRootNode(*this->apActor, 0);
                BoneTree* boneTree = BSFlattenedBoneTree_Find(rootNode, 1);
                if (boneTree != nullptr)
                {
                    ProcessBoneCallable* processBone = this->processBone;
                    BoneTreeFunction function;
                    BoneFunctionImpl stackImpl;
                    stackImpl.vtable = (const BoneFunctionVtable*)DAT_142c6a6e8;
                    stackImpl.processBone = processBone;
                    stackImpl.segmentIndex = &cGeometrySegmentIndex;
                    stackImpl.function = &function;
                    BoneTreeFunction* functionPtr = &function;
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    BoneFunctionImpl* impl = (BoneFunctionImpl*)MemoryManager_Allocate(DAT_1438cc980, 0x28, 0, false);
                    if (impl == nullptr)
                    {
                        std::_Xbad_alloc();
                        __debugbreak();
                    }
                    impl = new (impl) BoneFunctionImpl(stackImpl);
                    function.impl = impl;
                    lambda_2a0e6c0b_op_call(this->processBone, nodeFromBodyPart, cGeometrySegmentIndex);
                    int boneIndex = BSFlattenedBoneTree_GetBoneIndex(boneTree, nodeFromBodyPart->kName);
                    BSFlattenedBoneTree_ForEachChild(boneTree, boneIndex, functionPtr);
                    if (function.impl != nullptr)
                        function.impl->vtable->_Delete_this(function.impl, function.impl != (BoneFunctionImpl*)function.space);
                }
                else
                {
                    FallbackVisitor visitor;
                    visitor.processBone = this->processBone;
                    visitor.segmentIndex = &cGeometrySegmentIndex;
                    BSVisit_TraverseScenegraphNodes(nodeFromBodyPart, &visitor);
                }
            }
        }
    }
}

// src: PC_PDB_2019 0x14029ed20
void BGSBodyPartData::BGSBodyPartData_ForEachPart(DismembermentFunctor* arFunctor)
{
    for (unsigned int i = 0; i < 26; ++i)
    {
        if (pPartArray[i])
        {
            (*arFunctor)(pPartArray[i]);
        }
    }
}
}   // namespace f4m_14029ed20

// @f4 0x14029ef00
// QuickSort<BSDismember::SortedBoneData,<lambda_d340c0ac30dc938d4568bad2024053b0>,BSScrapArrayAllocator>   bstarrayalg.inl:99
namespace f4m_14029ef10 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_f(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_f(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_f(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_14029ef10

// @f4 0x14029ef80
// BSVisit::TraverseScenegraphGeometries<<lambda_40041bb632408e92aace41d6ea91315a> >   bsnodevisitation.h:165
namespace f4m_14029ef90 {
class NiNode;
class BSGeometry;
class BSSubIndexTriShape;

// src: RTTI / vtable layout (slot 4 IsNode, slot 8 IsGeometry, slot 13 IsSubIndexTriShape return this in the
// matching classes)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual BSGeometry* IsGeometry();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();

    long m_uiRefCount;  // 08 (NiRefObject)
};

class BSGeometry : public NiAVObject
{
};

class BSSubIndexTriShape : public BSGeometry
{
};

class NiNode : public NiAVObject
{
public:
    char pad10[0x110];          // NiAVObject data, not used here
    void* childrenVtable;       // 120 NiTObjectArray<NiPointer<NiAVObject>>
    NiAVObject** children;      // 128
    uint16_t childrenCapacity;  // 130
    uint16_t childrenSize;      // 132
};

// src: Gamebryo NiPointer (smart pointer that holds a reference)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }

    T* m_pObject;
};

template <unsigned int ALIGN>
struct BSTObjectArenaScrapAlignAlloc
{
};

// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, PAGE>; only what this function uses)
template <class T, class Allocator, unsigned int PAGE>
class BSTObjectArena
{
public:
    template <class Arg>
    void Add(Arg arg)
    {
        void* pSlot = Reserve();
        if (pSlot)
            new (pSlot) T(arg);
    }

private:
    void* Reserve();
};

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };

    typedef BSTObjectArena<NiPointer<BSSubIndexTriShape>, BSTObjectArenaScrapAlignAlloc<16>, 32> SubIndexArena;

    // The geometry visitor of this instantiation (BSDismemberUtils): collects every sub-index tri shape.
    struct CollectSubIndexTriShapes
    {
        BSVisitControl operator()(BSGeometry* apGeometry) const
        {
            BSSubIndexTriShape* pShape = apGeometry->IsSubIndexTriShape();
            if (pShape)
                rArena.Add(pShape);
            return kContinue;
        }

        SubIndexArena& rArena;
    };

    // src: PC_PDB_2019 (BSVisit::TraverseScenegraphGeometries, depth-first walk calling the visitor on each geometry)
    template <class Visitor>
    BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, const Visitor& visitor)
    {
        BSVisitControl result = kContinue;
        if (apAVObject) {
            BSGeometry* pGeometry = apAVObject->IsGeometry();
            if (pGeometry) {
                result = visitor(pGeometry);
            } else {
                NiNode* pNode = apAVObject->IsNode();
                if (pNode) {
                    uint32_t count = pNode->childrenSize;
                    for (uint32_t i = 0; i < count; ++i) {
                        if (result == kStop)
                            break;
                        NiAVObject* pChild = pNode->children[i];
                        result = TraverseScenegraphGeometries(pChild, visitor);
                    }
                }
            }
        }
        return result;
    }

    template BSVisitControl TraverseScenegraphGeometries<CollectSubIndexTriShapes>(NiAVObject* apAVObject,
        const CollectSubIndexTriShapes& visitor);
}
}   // namespace f4m_14029ef90

// @f4 0x14029f050
// BSVisit::TraverseScenegraphGeometries<<lambda_7f50d6b812ffeb7603c2ea7ac6aa04bd> >   bsnodevisitation.h:165
namespace f4m_14029f060 {
extern "C" extern void* FixedStrings_strSkinnedDecalNode;
extern "C" void** BSTObjectArena_Reserve(void* arr);

struct Inner_14029f060 { uint8_t pad00[0x10]; void* key; };
struct Sub_14029f060 { uint64_t vt; volatile long refCount; uint32_t pad0c; uint8_t pad10[0x18]; Inner_14029f060* inner; };

struct NiNode_14029f060;
struct BSGeom_14029f060 {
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
    virtual Sub_14029f060* GetSub();
};
struct NiAVObject_14029f060 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_14029f060* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom_14029f060* IsGeometry();
};
struct NiNode_14029f060 : public NiAVObject_14029f060 {
    uint8_t pad08[0x120];
    NiAVObject_14029f060** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_14029f060 {
    void* arr;
    uint32_t operator()(BSGeom_14029f060* g) const {
        Sub_14029f060* s = g->GetSub();
        if (s && s->inner->key != FixedStrings_strSkinnedDecalNode) {
            void** slot = BSTObjectArena_Reserve(arr);
            if (slot) {
                *slot = s;
                _InterlockedIncrement(&s->refCount);
            }
        }
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x14029f060
uint32_t Traverse_14029f060(NiAVObject_14029f060* obj, Functor_14029f060& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom_14029f060* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode_14029f060* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject_14029f060* child = node->children[i];
                    res = Traverse_14029f060(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace f4m_14029f060

// @f4 0x14029f130
// BSVisit::TraverseScenegraphGeometries<<lambda_96ea360c0e44a5005a260c32b4dd14f8> >   bsnodevisitation.h:165
namespace f4m_14029f140 {
extern "C" void BSDismember_CalculateBoneOriginOffset(void* a, void* g);

struct NiNode_14029f140;
struct BSGeom_14029f140 {

};
struct NiAVObject_14029f140 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_14029f140* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom_14029f140* IsGeometry();
};
struct NiNode_14029f140 : public NiAVObject_14029f140 {
    uint8_t pad08[0x120];
    NiAVObject_14029f140** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_14029f140 {
    void** pTarget;
    uint32_t operator()(BSGeom_14029f140* g) const {
        BSDismember_CalculateBoneOriginOffset(*pTarget, g);
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x14029f140
uint32_t Traverse_14029f140(NiAVObject_14029f140* obj, Functor_14029f140& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom_14029f140* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode_14029f140* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject_14029f140* child = node->children[i];
                    res = Traverse_14029f140(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace f4m_14029f140

// @f4 0x14029f1e0
// BSVisit::TraverseScenegraphNodes<<lambda_b23c6cc715853700ee4e0440c5cece9b> >   bsnodevisitation.h:92
namespace f4m_14029f1f0 {
void lambda_2a0e6c0b_op_call(void* arg1, void* arg2, uint32_t arg3);

uint32_t BSVisit_TraverseScenegraphNodes(void* object, void* context)
{
    uint32_t result = 0;

    if (object != 0) {
        void* node = ((void* (__fastcall**)(void*))*(void**)object)[4](object);
        if (node != 0) {
            if (*(void**)((char*)node + 0x100) != 0) {
                lambda_2a0e6c0b_op_call(*(void**)context, node, **(uint32_t**)((char*)context + 8));
            }

            uint32_t count = *(uint16_t*)((char*)node + 0x132);
            uint32_t index = 0;
            if (count != 0) {
                uintptr_t offset = 0;
                do {
                    if (result == 1) {
                        break;
                    }
                    void* child = *(void**)(*(char**)((char*)node + 0x128) + offset);
                    if (child != 0) {
                        result = BSVisit_TraverseScenegraphNodes(child, context);
                    }
                    ++index;
                    offset += 8;
                } while (index < count);
            }
        }
    }

    return result;
}
}   // namespace f4m_14029f1f0

// @f4 0x14029f2e0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_df3f751e4063cc55eb9b1b40f2ea0816>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil   xmemory0:22
namespace f4m_14029f2f0 {
// The scrap-heap manager and the word holding its one-time setup state.
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

namespace std {
    __declspec(dllimport, noreturn) void _Xbad_alloc(void);
}

// Take a block from the shared scrap heap, setting the manager up on first use.
inline void* ScrapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
}

void* std_Allocate(size_t count)
{
    void* ptr = 0;
    if (count == 0)
        ;
    else if (((size_t)(-1) / 40 < count) || (ptr = ScrapAllocate(count * 40)) == 0)
        std::_Xbad_alloc();
    return ptr;
}
}   // namespace f4m_14029f2f0

// @f4 0x14029f350
// std::_Callable_obj<<lambda_df3f751e4063cc55eb9b1b40f2ea0816>,0>::_ApplyX<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int>   xrefwrap:431
namespace f4m_14029f360 {
struct Arg2;
struct Result0;
struct Object;
struct Type3_8;

struct Arg2
{
	unsigned int u0;
};

struct Result0
{
	char pad00[0x100];
	unsigned __int64 u100;
};

struct Object
{
	unsigned __int64 u0;
	Type3_8* p8;
	unsigned __int64 u10;
};

struct Type3_8
{
	unsigned int u0;
};

Result0* BSFlattenedBoneTree_GetBoneNode(unsigned __int64, unsigned int);
void lambda_2a0e6c0b_op_call(unsigned __int64, Result0*, unsigned int);
void BSFlattenedBoneTree_ForEachChild(unsigned __int64, unsigned int, unsigned __int64);

void std_Callable_obj_ApplyX(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	unsigned int v0 = apArg2->u0;
	Result0* r0 = BSFlattenedBoneTree_GetBoneNode(auiArg1, v0);
	Result0* v1 = r0;
	if (v1)
	{
	if (v1->u100)
	{
	lambda_2a0e6c0b_op_call(apThis->u0, v1, apThis->p8->u0);
	}
	}
	BSFlattenedBoneTree_ForEachChild(auiArg1, v0, apThis->u10);
}
}   // namespace f4m_14029f360

// @f4 0x14029f3b0
// std::_Func_class<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<<lambda_df3f751e4063cc   functional:516
namespace f4m_14029f3c0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142c6a6e8;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct Closure
{
    void* first;
    void* second;
    void* third;
};

struct Implementation
{
    const void* vtable;
    Closure closure;
    char allocator;
};

struct Callback
{
    void* space[3];
    Implementation* implementation;
};

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

// Stores a heap copy of a three-pointer closure in a callback wrapper.
void std_Func_class_Do_alloc(Callback* callback, Closure& closure)
{
    Implementation* object = std::allocator<Implementation>().allocate(1);
    object->vtable = &DAT_142c6a6e8;
    object->closure = closure;
    callback->implementation = object;
}
}   // namespace f4m_14029f3c0

// @f4 0x14029f440
// std::_Func_class<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset<<lambda_df3f751e4063cc55eb9b1b40f2ea0816> >   functional:516
namespace f4m_14029f450 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142c6a6e8;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct Closure
{
    void* first;
    void* second;
    void* third;
};

struct Implementation
{
    const void* vtable;
    Closure closure;
    char allocator;
};

struct Callback
{
    void* space[3];
    Implementation* implementation;
};

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

// Stores a heap copy of a three-pointer closure in a callback wrapper.
void std_Func_class_Reset(Callback* callback, Closure& closure)
{
    Implementation* object = std::allocator<Implementation>().allocate(1);
    object->vtable = &DAT_142c6a6e8;
    object->closure = closure;
    callback->implementation = object;
}
}   // namespace f4m_14029f450

// @f4 0x14029f4d0
// std::_Func_class<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_df3f751e4063cc55eb9b1b40f2ea0816>,std::allocat   functional:516
namespace f4m_14029f4e0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142c6a6e8;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct Closure
{
    void* first;
    void* second;
    void* third;
};

struct Implementation
{
    const void* vtable;
    Closure closure;
    char allocator;
};

struct Callback
{
    void* space[3];
    Implementation* implementation;
};

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

// Stores a heap copy of a three-pointer closure in a callback wrapper.
void std_Func_class_Reset_alloc(Callback* callback, Closure& closure)
{
    Implementation* object = std::allocator<Implementation>().allocate(1);
    object->vtable = &DAT_142c6a6e8;
    object->closure = closure;
    callback->implementation = object;
}
}   // namespace f4m_14029f4e0

// @f4 0x14029f5e0
// BSScrapArray<unsigned int>::BSScrapArray<unsigned int>   bsscraparray.inl:72
namespace f4m_14029f5f0 {
void BSTArray_ctor(void* apThis);

void* BSScrapArray_ctor(void* apThis)
{
	BSTArray_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14029f5f0

// @f4 0x14029f600
// BSScrapArray<BSDismember::ConnectedTRI>::BSScrapArray<BSDismember::ConnectedTRI>   bsscraparray.inl:23
namespace f4m_14029f610 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14029f610 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14029f610* BSScrapArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls14029f610* Cls14029f610::BSScrapArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14029f610

// @f4 0x14029f630
// BSScrapArray<BSDismember::SortedBoneData>::BSScrapArray<BSDismember::SortedBoneData>   bsscraparray.inl:23
namespace f4m_14029f640 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14029f640 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14029f640* BSScrapArray_ctor_3();
};

extern void BSTArrayBase_ctor(void*);

Cls14029f640* Cls14029f640::BSScrapArray_ctor_3()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14029f640

// @f4 0x14029f660
// BSStaticStringT<4096>::BSStaticStringT<4096>   bsstring.h:953
namespace f4m_14029f670 {
struct S {
    char pad00[0x1000];
    uint64_t a1000;
    uint32_t a1008;
};

S* BSStaticStringT_ctor(S* self)
{
    self->a1000 = 0;
    self->a1008 = 0;
    return self;
}
}   // namespace f4m_14029f670

// @f4 0x14029f680
// BSStringT<char,4096,FixedLengthMemoryManagementPol>::BSStringT<char,4096,FixedLengthMemoryManagementPol>   bsstring.h:480
namespace f4m_14029f690 {
struct S {
    char pad00[0x1000];
    uint64_t a1000;
    uint32_t a1008;
};

S* BSStringT_ctor(S* self)
{
    self->a1000 = 0;
    self->a1008 = 0;
    return self;
}
}   // namespace f4m_14029f690

// @f4 0x14029f6a0
// BSTArray<unsigned int,BSScrapArrayAllocator>::BSTArray<unsigned int,BSScrapArrayAllocator>   bstarray.inl:102
namespace f4m_14029f6b0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14029f6b0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown14029f6b0Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray<unsigned int, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x14029f6b0
class Unknown14029f6b0 {
public:
    // The copy constructor.  src: PC_PDB_2019 0x14029f6b0
    Unknown14029f6b0* BSTArray_ctor(const Unknown14029f6b0& aCopy);

    const uint32_t* begin() const
    {
        const uint32_t* first = nullptr;
        if (base.size) {
            first = static_cast<const uint32_t*>(allocator.data);
        }
        return first;
    }
    const uint32_t* end() const
    {
        const uint32_t* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const uint32_t*>(allocator.data) + base.size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown14029f6b0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(uint32_t));
    }

    void Add(const uint32_t& item)
    {
        Unknown14029f6b0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(item);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

Unknown14029f6b0* Unknown14029f6b0::BSTArray_ctor(const Unknown14029f6b0& aCopy)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    const uint32_t* item = aCopy.begin();
    const uint32_t* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_14029f6b0

// @f4 0x14029f790
// BSTArray<BSDismember::ConnectedTRI,BSScrapArrayAllocator>::BSTArray<BSDismember::ConnectedTRI,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_14029f7a0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14029f7a0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14029f7a0* BSTArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls14029f7a0* Cls14029f7a0::BSTArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14029f7a0

// @f4 0x14029f7c0
// BSTArray<BSDismember::SortedBoneData,BSScrapArrayAllocator>::BSTArray<BSDismember::SortedBoneData,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_14029f7d0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14029f7d0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14029f7d0* BSTArray_ctor_3();
};

extern void BSTArrayBase_ctor(void*);

Cls14029f7d0* Cls14029f7d0::BSTArray_ctor_3()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14029f7d0

// @f4 0x14029f820
// BSTObjectArena<unsigned int,BSTObjectArenaScrapAlignAlloc<16>,32>::BSTObjectArena<unsigned int,BSTObjectArenaScrapAlignAlloc<16>,32>   bstobjectarena.h:145
namespace f4m_14029f830 {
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
}   // namespace f4m_14029f830

// @f4 0x14029f860
// BSTObjectArena<NiPointer<BSSubIndexTriShape>,BSTObjectArenaScrapAlignAlloc<16>,32>::BSTObjectArena<NiPointer<BSSubIndexTriShape>,BSTObjectArenaScrapAlignAlloc<16>,32>   bstobjectarena.h:145
namespace f4m_14029f870 {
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

void* BSTObjectArena_ctor_2(void* apArg1)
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
}   // namespace f4m_14029f870

// @f4 0x14029f8a0
// BSTObjectArena<BSDismember::DismembermentData,BSTObjectArenaScrapAlignAlloc<16>,1>::BSTObjectArena<BSDismember::DismembermentData,BSTObjectArenaScrapAlignAlloc<16>,1>   bstobjectarena.h:145
namespace f4m_14029f8b0 {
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

void* BSTObjectArena_ctor_3(void* apArg1)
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
}   // namespace f4m_14029f8b0

// @f4 0x14029f8e0
// BSTObjectArenaScrapAlignAlloc<16>::BSTObjectArenaScrapAlignAlloc<16>   bstobjectarena.h:632
namespace f4m_14029f8f0 {
void BSTObjectArenaScrapAllocBase_ctor(void* apThis);

void* BSTObjectArenaScrapAlignAlloc_ctor(void* apThis)
{
	BSTObjectArenaScrapAllocBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14029f8f0

// @f4 0x14029f910
// NiPointer<BSSubIndexTriShape>::NiPointer<BSSubIndexTriShape>   nismartpointer.h:106
namespace f4m_14029f920 {
// An object with an intrusive reference count at +8.
struct RefCounted14029f920 {
    void* unk00;
    long refCount;
};

// A counted reference to a RefCounted14029f920.
struct RefPointer14029f920 {
    RefPointer14029f920(RefCounted14029f920* object);

    RefCounted14029f920* object;
};

// Takes a new reference to the object.
RefPointer14029f920::RefPointer14029f920(RefCounted14029f920* object) : object(object)
{
    if (object)
        _InterlockedIncrement(&object->refCount);
}
}   // namespace f4m_14029f920

// @f4 0x14029f930
// std::_Callable_obj<<lambda_df3f751e4063cc55eb9b1b40f2ea0816>,0>::_Callable_obj<<lambda_df3f751e4063cc55eb9b1b40f2ea0816>,0>   xrefwrap:409
namespace f4m_14029f940 {
struct Copy3_14029f940 { uint64_t a; uint64_t b; uint64_t c; };
Copy3_14029f940* std_Callable_obj_ctor(Copy3_14029f940* self, Copy3_14029f940* src)
{
    self->a = src->a;
    self->b = src->b;
    self->c = src->c;
    return self;
}
}   // namespace f4m_14029f940

// @f4 0x14029f950
// std::_Callable_obj<<lambda_df3f751e4063cc55eb9b1b40f2ea0816>,0>::_Callable_obj<<lambda_df3f751e4063cc55eb9b1b40f2ea0816>,0>   xrefwrap:404
namespace f4m_14029f960 {
struct Copy3_14029f960 { uint64_t a; uint64_t b; uint64_t c; };
Copy3_14029f960* std_Callable_obj_ctor_2(Copy3_14029f960* self, Copy3_14029f960* src)
{
    self->a = src->a;
    self->b = src->b;
    self->c = src->c;
    return self;
}
}   // namespace f4m_14029f960

// @f4 0x14029f970
// std::_Func_base<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Func_base<enum BSContainer::ForEachResult,BSFlattenedBoneTree const
namespace f4m_14029f980 {
struct DispatchObject14029f980 { const void* dispatch; };
extern const char DAT_142c6a698[];

DispatchObject14029f980* std_Func_base_ctor(DispatchObject14029f980* self)
{
    self->dispatch = DAT_142c6a698;
    return self;
}
}   // namespace f4m_14029f980

// @f4 0x14029f980
// std::_Func_impl<std::_Callable_obj<<lambda_df3f751e4063cc55eb9b1b40f2ea0816>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_14029f990 {
extern char DAT_142c6a6e8;
struct Src_14029f990 { uint64_t a, b, c; };
struct Dst_14029f990 { void* vtbl; uint64_t a, b, c; };
Dst_14029f990* std_Func_impl_ctor(Dst_14029f990* self, Src_14029f990* src)
{
    self->vtbl = &DAT_142c6a6e8;
    self->a = src->a;
    self->b = src->b;
    self->c = src->c;
    return self;
}
}   // namespace f4m_14029f990

// @f4 0x14029f9b0
// std::allocator<std::_Func_class<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >::allocator<std::_Func_class<enum BSContainer::ForEa   xmemory0:569
namespace f4m_14029f9c0 {
// Returns the object itself.
void* std_allocator_ctor(void* self) { return self; }
}   // namespace f4m_14029f9c0

// @f4 0x14029f9c0
// std::allocator<std::_Func_class<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >::allocator<std::_Func_class<enum BSContainer::ForEa   xmemory0:565
namespace f4m_14029f9d0 {
// Returns the object itself.
void* std_allocator_ctor_2(void* self) { return self; }
}   // namespace f4m_14029f9d0

// @f4 0x14029f9d0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_df3f751e4063cc55eb9b1b40f2ea0816>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil   xmemory0:569
namespace f4m_14029f9e0 {
// Returns the object itself.
void* std_allocator_ctor_3(void* self) { return self; }
}   // namespace f4m_14029f9e0

// @f4 0x14029f9e0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_df3f751e4063cc55eb9b1b40f2ea0816>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil   xmemory0:565
namespace f4m_14029f9f0 {
// Returns the object itself.
void* std_allocator_ctor_4(void* self) { return self; }
}   // namespace f4m_14029f9f0

// @f4 0x14029f9f0
// BSDismember::ConnectedTRI::ConnectedTRI
namespace f4m_14029fa00 {
extern "C" void BSTArray_ctor(void* self, void* src);

extern "C" void* BSDismember_ConnectedTRI_ctor(void* self, void* src)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(self);
    uint8_t* s = reinterpret_cast<uint8_t*>(src);
    *reinterpret_cast<uint64_t*>(dst) = *reinterpret_cast<uint64_t*>(s);
    BSTArray_ctor(dst + 8, s + 8);
    dst[0x28] = s[0x28];
    return self;
}
}   // namespace f4m_14029fa00

// @f4 0x14029fa30
// BSDismember::ConnectedTRI::ConnectedTRI   bsdismemberutils.cpp:674
namespace f4m_14029fa40 {
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.  src: modding community (Buffout 4 PDB)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

namespace BSDismember {
// A TRI file joined to a dismembered part.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ConnectedTRI {
    ConnectedTRI(uint64_t id);

    // BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
    static void BSTArrayBase_ctor(void* array);

    uint64_t id;
    BSScrapArrayAllocator allocator;
    uint8_t items[8];
    bool loaded;
};

// src: modding community (Buffout 4 PDB)
ConnectedTRI::ConnectedTRI(uint64_t id) : id(id)
{
    BSTArrayBase_ctor(items);
    loaded = false;
}
}
}   // namespace f4m_14029fa40

// @f4 0x14029fa60
// BSDismember::DismembermentData::DismembermentData   bsdismember.h:328
namespace f4m_14029fa70 {
// src: PC_PDB_2019 0x14029fa70
// BSDismember::DismembermentData::DismembermentData(const InitParams& arInitParams): copies the cut transforms and
// plane, resolves the triangle shape's vertex/index streams and allocates one flag byte per triangle.

struct NiMatrix3 {
    __m128 entry[3];

    NiMatrix3() {}
    NiMatrix3(const NiMatrix3& other) {
        _mm_store_ps(reinterpret_cast<float*>(&entry[0]), _mm_load_ps(reinterpret_cast<const float*>(&other.entry[0])));
        _mm_store_ps(reinterpret_cast<float*>(&entry[1]), _mm_load_ps(reinterpret_cast<const float*>(&other.entry[1])));
        _mm_store_ps(reinterpret_cast<float*>(&entry[2]), _mm_load_ps(reinterpret_cast<const float*>(&other.entry[2])));
    }
};

struct NiTransform {
    NiMatrix3 m_Rotate;    // 00
    union {
        struct {
            NiPoint3 m_Translate;  // 30
            float m_fScale;        // 3c
        };
        __m128 m_TranslateScale;
    };

    NiTransform() : m_fScale(1.0f) {}
    NiTransform(const NiTransform& other) : m_Rotate(other.m_Rotate) {
        m_fScale = 1.0f;
        _mm_store_ps(reinterpret_cast<float*>(&m_TranslateScale), _mm_load_ps(reinterpret_cast<const float*>(&other.m_TranslateScale)));
    }
};

namespace BSGraphics {
struct TriShapeDataAccess {
    void* pDirect;              // 00
    uint8_t unknown08[0x18];    // 08
    uint32_t uiDataOffset;      // 20
    uint32_t unknown24;         // 24
    uint8_t* pData;             // 28
    uint8_t* pFallback;         // 30
};
}

struct IndexBuffer;

struct TriShapeVtbl {
    void* unknownSlots[61];
    IndexBuffer* (*GetCustomIndexBuffer)(void* shape);  // 1e8
};

struct TriShape {
    TriShapeVtbl* vtable;           // 000
    uint8_t unknown008[0x148];      // 008
    uint64_t uiVertexDesc;          // 150
    uint8_t unknown158[0x8];        // 158
    uint32_t uiNumTris;             // 160
    uint8_t unknown164[0x1c];       // 164
    uint32_t uiNumCustomIndices;    // 180
};

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t BSGraphics_gRenderer;
extern const __m128 DAT_142c6a740;
extern const __m128 DAT_142c6a750;

BSGraphics::TriShapeDataAccess* BSGraphics_Utility_GetTriShapeDataAccess(TriShape* shape, bool create);                                   // Utility::GetTriShapeDataAccess
BSGraphics::TriShapeDataAccess* BSGraphics_Renderer_GetTriShapeDataAccess(void* renderer, IndexBuffer* buffer, bool create);  // Renderer::GetTriShapeDataAccess
uint64_t BSGeometry_GetVertexDesc(TriShape* shape);                                                                        // BSGeometry::GetVertexDesc
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);                                                             // MemoryManager::UpdateInitState
void* MemoryManager_GetThreadScrapHeap(void* manager);                                                                             // MemoryManager::GetThreadScrapHeap
void* ScrapHeap_Allocate(void* scrapHeap, uint64_t size, uint64_t alignment);                                        // ScrapHeap::Allocate

namespace BSDismember {
struct MeatCapData;
void BSDismember_MeatCapData_ctor(MeatCapData* data);  // MeatCapData::MeatCapData

struct MeatCapData {
    MeatCapData() { BSDismember_MeatCapData_ctor(this); }

    uint8_t data[0x347010];
};

struct DismembermentData {
    struct InitParams {
        NiTransform kSharedXForm;   // 00
        NiTransform kOriginOffset;  // 40
        __m128 vCutPos;             // 80
        __m128 vCutNormal;          // 90
        TriShape* pOriginalTri;     // a0
    };

    DismembermentData(const InitParams& arInitParams);

    MeatCapData MCData;                          // 000000
    NiTransform kRefPose;                        // 347010
    NiTransform kSharedXForm;                    // 347050
    NiTransform kOriginOffset;                   // 347090
    __m128 vCutPos;                              // 3470d0
    __m128 vCutNormal;                           // 3470e0
    __m128 vMinExtents;                          // 3470f0
    __m128 vMaxExtents;                          // 347100
    TriShape* pOriginalTri;                      // 347110
    BSGraphics::TriShapeDataAccess* pTriData;    // 347118
    BSGraphics::TriShapeDataAccess* pCustomData; // 347120
    const uint8_t* pVerts;                       // 347128
    const uint8_t* pIndices;                     // 347130
    const uint8_t* pBones;                       // 347138
    uint8_t* pFlags;                             // 347140
    uint64_t uiVertDesc;                         // 347148
    uint32_t uiStride;                           // 347150
    uint32_t uiSegment;                          // 347154
    uint32_t uiSubSegment;                       // 347158
    uint32_t uiNumTris;                          // 34715c
    bool bNoBodyStump;                           // 347160
    bool bForceBody;                             // 347161
    bool bForceLimb;                             // 347162
    bool bValid;                                 // 347163
};

DismembermentData::DismembermentData(const InitParams& arInitParams)
    : kSharedXForm(arInitParams.kSharedXForm),
      kOriginOffset(arInitParams.kOriginOffset),
      vCutPos(arInitParams.vCutPos),
      vCutNormal(arInitParams.vCutNormal),
      pOriginalTri(arInitParams.pOriginalTri),
      pTriData(0),
      pCustomData(0) {
    if (pOriginalTri) {
        pTriData = BSGraphics_Utility_GetTriShapeDataAccess(pOriginalTri, true);
        pVerts = pTriData->pData;
        pBones = pVerts + ((pOriginalTri->uiVertexDesc >> 26) & 0x3c);
        IndexBuffer* customIndices = pOriginalTri->vtable->GetCustomIndexBuffer(pOriginalTri);
        if (customIndices) {
            uiNumTris = pOriginalTri->uiNumCustomIndices / 3;
            pCustomData = BSGraphics_Renderer_GetTriShapeDataAccess(&BSGraphics_gRenderer, customIndices, true);
            pIndices = pCustomData->pDirect ? pCustomData->pData + pCustomData->uiDataOffset : pCustomData->pFallback;
        } else {
            uiNumTris = pOriginalTri->uiNumTris;
            pIndices = pTriData->pDirect ? pTriData->pData + pTriData->uiDataOffset : pTriData->pFallback;
        }
        uiVertDesc = BSGeometry_GetVertexDesc(pOriginalTri);
        uiStride = static_cast<uint32_t>((uiVertDesc << 2) & 0x3c);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        pFlags = static_cast<uint8_t*>(ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), uiNumTris, 16));
        memset(pFlags, 0, uiNumTris);
        const __m128 minExtents = _mm_load_ps(reinterpret_cast<const float*>(&DAT_142c6a740));
        const __m128 maxExtents = _mm_load_ps(reinterpret_cast<const float*>(&DAT_142c6a750));
        _mm_store_ps(reinterpret_cast<float*>(&vMinExtents), minExtents);
        _mm_store_ps(reinterpret_cast<float*>(&vMaxExtents), maxExtents);
    }
}
}
}   // namespace f4m_14029fa70

// @f4 0x14029fd60
// BSDismember::MeatCapData::MeatCapData   bsdismember.h:95
namespace f4m_14029fd70 {
struct Element_14029fd70
{
    uint64_t first;              
    uint64_t second;             
};

struct Cell_14029fd70
{
    uint16_t unk00;              
    uint16_t unk02;              
    uint16_t unk04;              
    uint16_t unk06;              
    uint8_t unk08[0x200];        
};

struct Object_14029fd70
{
    uint8_t unk00[0x20000];              
    Element_14029fd70 array1[2048];      
    Element_14029fd70 array2[2048];      
    uint8_t unk30000[0xa200];            
    Cell_14029fd70 array3[6144];         
    uint8_t unk346200[0xe00];            
    uint32_t field347000;                
    uint16_t field347004;                
    uint16_t unk347006;                  
    uint32_t field347008;                
};

void BSDismember_MeatCapData_Init(Object_14029fd70* object);

Object_14029fd70* BSDismember_MeatCapData_ctor(Object_14029fd70* object)
{
    uint64_t* first = &object->array1[0].second;
    for (int i = 0x7ff; i >= 0; --i)
    {
        first[-1] = 0;
        first[0] = 0;
        first += 2;
    }

    uint64_t* second = &object->array2[0].second;
    for (int i = 0x7ff; i >= 0; --i)
    {
        second[-1] = 0;
        second[0] = 0;
        second += 2;
    }

    Cell_14029fd70* cell = object->array3;
    for (int i = 0x17ff; i >= 0; --i)
    {
        cell->unk04 = 0;
        cell->unk06 = 0;
        ++cell;
    }

    object->field347000 = 0;
    object->field347004 = 0;
    object->field347008 = 0;
    BSDismember_MeatCapData_Init(object);
    return object;
}
}   // namespace f4m_14029fd70

// @f4 0x14029fe40
// BSDismember::VertexData::VertexData   bsdismember.h:175
namespace f4m_14029fe50 {
union __declspec(align(16)) NiColorA
{
public:
    struct
    {
        float r, g, b, a;
    };
    struct
    {
        uint32_t rBits, gBits, bBits, aBits;
    };
    struct
    {
        uint64_t rg;
        uint64_t ba;
    };

    NiColorA()
    {
        rg = 0;
        ba = 0;
    }
};

struct __declspec(align(16)) NiPoint3A
{
    float x, y, z, w;

    NiPoint3A& operator=(const NiPoint3A& value)
    {
        _mm_store_ps(&x, _mm_load_ps(&value.x));
        return *this;
    }
};

union __declspec(align(16)) NiPoint2
{
public:
    struct
    {
        float x, y;
    };
    uint64_t bits;

    NiPoint2& operator=(const NiPoint2& value)
    {
        bits = value.bits;
        return *this;
    }
};

struct __declspec(align(16)) BoneIndex
{
    unsigned char value[4];
};

struct __declspec(align(16)) Index
{
    uint16_t value;
};

union __declspec(align(16)) EyeData
{
    float value;
    uint32_t bits;
};

extern uint32_t NiColorA_WHITE;
extern uint32_t DAT_143848ca4;
extern uint32_t DAT_143848ca8;
extern uint32_t DAT_143848cac;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern NiPoint2 NiPoint2_ZERO;

namespace BSDismember
{
struct VertexData
{
    NiColorA Color;
    NiColorA BoneWeights;
    NiPoint3A Position;
    NiPoint3A Normal;
    NiPoint3A Binormal;
    NiPoint3A Tangent;
    NiPoint2 TexCoord0;
    NiPoint2 TexCoord1;
    BoneIndex uiBoneIndex;
    Index uiOriginalIndex;
    Index uiMyIndex;
    EyeData fEyeData;

    VertexData();
};

// src: PC_PDB_2019 0x14029fe50
VertexData::VertexData()
{
    __m128 zero = _mm_setzero_ps();
    Color.rBits = NiColorA_WHITE;
    Color.gBits = DAT_143848ca4;
    Color.bBits = DAT_143848ca8;
    const uint32_t alpha = DAT_143848cac;

    _mm_store_ss(&BoneWeights.r, zero);
    Color.aBits = alpha;
    _mm_store_ss(&BoneWeights.g, zero);
    _mm_store_ss(&BoneWeights.b, zero);
    _mm_store_ss(&BoneWeights.a, zero);

    Tangent.x = NiPoint3_ZERO;
    Tangent.y = DAT_145c08da4;
    Tangent.z = DAT_145c08da8;
    Position = Normal = Binormal = Tangent;

    TexCoord0 = TexCoord1 = NiPoint2_ZERO;
    memset(uiBoneIndex.value, 0, sizeof(uiBoneIndex.value));
    fEyeData.bits = 0;
    uiMyIndex.value = 0xffff;
}
}
}   // namespace f4m_14029fe50

// @f4 0x14029ff00
// BSScrapArray<BSDismember::ConnectedTRI>::~BSScrapArray<BSDismember::ConnectedTRI>
namespace f4m_14029ff10 {
void BSTArray_dtor();

void BSScrapArray_dtor(void)
{
    BSTArray_dtor();
    return;
}
}   // namespace f4m_14029ff10

// @f4 0x14029ff10
// BSScrapArray<BSDismember::SortedBoneData>::~BSScrapArray<BSDismember::SortedBoneData>
namespace f4m_14029ff20 {
struct BSDismember_SortedBoneData;  // BSDismember::SortedBoneData
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSDismember::SortedBoneData, BSScrapArrayAllocator>
struct BSDismember_SortedBoneDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSDismember_SortedBoneDataArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_14029ff20

// @f4 0x14029ff40
// BSStaticStringT<4096>::~BSStaticStringT<4096>
namespace f4m_14029ff50 {
struct S_14029ff50 { char pad0[0x1000]; void* p; };
void BSStaticStringT_dtor(S_14029ff50* self)
{
    if (self->p)
        self->p = 0;
}
}   // namespace f4m_14029ff50

// @f4 0x14029ff60
// BSStringT<char,4096,FixedLengthMemoryManagementPol>::~BSStringT<char,4096,FixedLengthMemoryManagementPol>   bsstring.h:670
namespace f4m_14029ff70 {
struct S_14029ff70 { char pad0[0x1000]; void* p; };
void BSStringT_dtor(S_14029ff70* self)
{
    if (self->p)
        self->p = 0;
}
}   // namespace f4m_14029ff70

// @f4 0x14029ff80
// BSTArray<BSDismember::ConnectedTRI,BSScrapArrayAllocator>::~BSTArray<BSDismember::ConnectedTRI,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14029ff90 {
extern void BSTArrayBase_dtor(uint64_t);
extern void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_dtor(int64_t argument1)
{
  uint32_t *value1;
  uint64_t value2;

  if (*(int64_t *)(argument1 + 8) != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value1 = (uint32_t *)(*(int64_t *)(argument1 + 8) + 0x20);
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        if (*(int64_t *)(value1 + -4) != 0) {
          BSScrapArrayAllocator_Deallocate((uint64_t)(value1 + -6));
          *value1 = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value1));
        value1 = value1 + 0xc;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x18));
  return;
}
}   // namespace f4m_14029ff90

// @f4 0x1402a0000
// BSTArray<BSDismember::SortedBoneData,BSScrapArrayAllocator>::~BSTArray<BSDismember::SortedBoneData,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1402a0010 {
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

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1402a0010

// @f4 0x1402a0060
// BSTObjectArena<unsigned int,BSTObjectArenaScrapAlignAlloc<16>,32>::~BSTObjectArena<unsigned int,BSTObjectArenaScrapAlignAlloc<16>,32>   bstobjectarena.h:149
namespace f4m_1402a0070 {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Page_1402a0070 {
    uint32_t items[32];
    Page_1402a0070* next;
};

struct ChunkQueue_1402a0070 {
    void* alloc;
    Page_1402a0070* head;
    Page_1402a0070** tailNext;
    Page_1402a0070* tail;
    Page_1402a0070* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;

    void PopFrontPage(Page_1402a0070* cur, Page_1402a0070* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        ScrapHeap_Deallocate(alloc, cur);
        head = next;
    }

    ~ChunkQueue_1402a0070();
};

// Drains remaining uint32 items and returns pages via the queue allocator.
// src: reasoned name
ChunkQueue_1402a0070::~ChunkQueue_1402a0070() {
    while (count != 0) {
        Page_1402a0070* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_1402a0070* next = freeList->next;
        ScrapHeap_Deallocate(alloc, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1402a0070

// @f4 0x1402a0180
// BSTObjectArena<NiPointer<BSSubIndexTriShape>,BSTObjectArenaScrapAlignAlloc<16>,32>::~BSTObjectArena<NiPointer<BSSubIndexTriShape>,BSTObjectArenaScrapAlignAlloc<16>,32>   bstobjectarena.h:149
namespace f4m_1402a0190 {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct RefObj_1402a0190 {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long refCount;

    uint32_t DecRef() {
        uint32_t r = _InterlockedDecrement(&refCount);
        if (r == 0) {
            ReleaseThis();
        }
        return r;
    }
};

struct Item_1402a0190 {
    RefObj_1402a0190* ptr;

    ~Item_1402a0190() {
        if (ptr) {
            ptr->DecRef();
        }
    }
};

struct Page_1402a0190 {
    Item_1402a0190 items[32];
    Page_1402a0190* next;
};

struct ChunkQueue_1402a0190 {
    void* alloc;
    Page_1402a0190* head;
    Page_1402a0190** tailNext;
    Page_1402a0190* tail;
    Page_1402a0190* freeList;
    Item_1402a0190* headPtr;
    Item_1402a0190* curItem;
    uint32_t count;

    void PopFrontPage(Page_1402a0190* cur, Page_1402a0190* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        ScrapHeap_Deallocate(alloc, cur);
        head = next;
    }

    ~ChunkQueue_1402a0190();
};

// Releases remaining smart-pointer items and returns pages via the queue allocator.
// src: reasoned name
ChunkQueue_1402a0190::~ChunkQueue_1402a0190() {
    while (count != 0) {
        curItem->~Item_1402a0190();
        Page_1402a0190* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_1402a0190* next = freeList->next;
        ScrapHeap_Deallocate(alloc, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1402a0190

// @f4 0x1402a02b0
// BSTObjectArena<BSDismember::DismembermentData,BSTObjectArenaScrapAlignAlloc<16>,1>::~BSTObjectArena<BSDismember::DismembermentData,BSTObjectArenaScrapAlignAlloc<16>,1>   bstobjectarena.h:149
namespace f4m_1402a02c0 {
void BSTObjectArena_Clear(void*, unsigned char);
void BSTObjectArenaScrapAllocBase_dtor(void*);

void BSTObjectArena_dtor_2(void* apArg1)
{
    BSTObjectArena_Clear(apArg1, 1);
    BSTObjectArenaScrapAllocBase_dtor(apArg1);
}
}   // namespace f4m_1402a02c0

// @f4 0x1402a02f0
// NiPointer<BSSubIndexTriShape>::~NiPointer<BSSubIndexTriShape>   nismartpointer.h:119
namespace f4m_1402a0300 {
struct RObj_1402a0300 { void (**vt)(RObj_1402a0300*); long ref; };
struct RHold_1402a0300 { RObj_1402a0300* p; };
void NiPointer_dtor(RHold_1402a0300* self)
{
    RObj_1402a0300* o = self->p;
    if (o && _InterlockedDecrement(&o->ref) == 0)
        o->vt[1](o);
}
}   // namespace f4m_1402a0300

// @f4 0x1402a0310
// std::_Func_base<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_base<enum BSContainer::ForEachResult,BSFlattenedBoneTree cons   functional:148
namespace f4m_1402a0320 {
extern void* DAT_142c6a698[];

void std_Func_base_dtor(void** apObject)
{
	*apObject = DAT_142c6a698;
}
}   // namespace f4m_1402a0320

// @f4 0x1402a0320
// std::_Func_class<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<enum BSContainer::ForEachResult,BSFlattenedBoneTree co   functional:516
namespace f4m_1402a0330 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1402a0330

// @f4 0x1402a0360
// std::function<enum BSContainer::ForEachResult __cdecl(BSFlattenedBoneTree const &,int)>::~function<enum BSContainer::ForEachResult __cdecl(BSFlattenedBoneTree const &,int)>   functional:637
namespace f4m_1402a0370 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor();
};

void ObjectStub::std_function_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1402a0370

// @f4 0x1402a03b0
// BSDismember::ConnectedTRI::~ConnectedTRI   bsdismemberutils.cpp:675
namespace f4m_1402a03c0 {
extern "C" {
    void BSScrapArrayAllocator_Deallocate(void* param);
    void BSTArrayBase_dtor(void* param);
}

struct TargetObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint32_t field_18;
};

void BSDismember_ConnectedTRI_dtor(TargetObject* self) {
    TargetObject* sub_obj = reinterpret_cast<TargetObject*>(reinterpret_cast<uint8_t*>(self) + 8);

    if (self->field_10 != 0) {
        BSScrapArrayAllocator_Deallocate(sub_obj);
        sub_obj->field_18 = 0;
    }

    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(sub_obj) + 0x18));
}
}   // namespace f4m_1402a03c0

// @f4 0x1402a03e0
// BSDismember::DismembermentData::~DismembermentData   bsdismember.h:368
namespace f4m_1402a03f0 {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern char BSGraphics_gRenderer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);
void BSGraphics_Renderer_ReleaseTriShapeDataAccess(void* pool, void* block);

class Holder_1402a03f0
{
public:
    void BSDismember_DismembermentData_dtor();

    char pad[0x347118];
    void* blockA;       // 0x347118
    void* blockB;       // 0x347120
    char pad2[0x347140 - 0x347128];
    void* scrapBlock;   // 0x347140
};

void Holder_1402a03f0::BSDismember_DismembermentData_dtor()
{
    if (scrapBlock)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(DAT_1438cc980.GetThreadScrapHeap(), scrapBlock);
    }
    if (blockA)
        BSGraphics_Renderer_ReleaseTriShapeDataAccess(&BSGraphics_gRenderer, blockA);
    if (blockB)
        BSGraphics_Renderer_ReleaseTriShapeDataAccess(&BSGraphics_gRenderer, blockB);
}
}   // namespace f4m_1402a03f0

// @f4 0x1402a0510
// BSStringT<char,4096,FixedLengthMemoryManagementPol>::operator char const *   bsstring.h:587
namespace f4m_1402a0520 {
extern char DAT_142c4bb83;
struct S_1402a0520 { char pad0[0x1000]; void* p; };
void* BSStringT_op_convert(S_1402a0520* self)
{
    return self->p ? self->p : (void*)&DAT_142c4bb83;
}
}   // namespace f4m_1402a0520

// @f4 0x1402a0530
// BSTSmartPointer<BSGeometrySegmentSharedData,BSTSmartPointerIntrusiveRefCount>::operator void (__cdecl*)(void)   bstsmartpointer.h:264
namespace f4m_1402a0540 {
extern void BSTSmartPointerPrivate_IfHelperDummy();
struct S_1402a0540 { void* p; };
void (*BSTSmartPointer_op_convert(S_1402a0540* self))()
{
    void (*r)() = &BSTSmartPointerPrivate_IfHelperDummy;
    if (!self->p) r = 0;
    return r;
}
}   // namespace f4m_1402a0540

// @f4 0x1402a0550
// NiPointer<BSSubIndexTriShape>::operator BSSubIndexTriShape *   nismartpointer.h:125
namespace f4m_1402a0560 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402a0560 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_op_convert(Owner_1402a0560* p) { return p->value; }
}   // namespace f4m_1402a0560

// @f4 0x1402a0560
// DirectX::XMVECTORU32::operator __m128   directxmath.h:301
namespace f4m_1402a0570 {
// Four floats held as one 16-byte vector.
struct Quad_1402a0570
{
	__m128 m_value;  // 00

	Quad_1402a0570 DirectX_XMVECTORU32_op_convert() const;
};

// Returns a copy of the vector (through the hidden result pointer).
Quad_1402a0570 Quad_1402a0570::DirectX_XMVECTORU32_op_convert() const
{
	Quad_1402a0570 result;
	result.m_value = m_value;
	return result;
}
}   // namespace f4m_1402a0570

// @f4 0x1402a0570
// BSTSmartPointer<BSGeometrySegmentSharedData,BSTSmartPointerIntrusiveRefCount>::operator->   bstsmartpointer.h:255
namespace f4m_1402a0580 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402a0580 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_op_arrow(Owner_1402a0580* p) { return p->value; }
}   // namespace f4m_1402a0580

// @f4 0x1402a0580
// NiPointer<BSSubIndexTriShape>::operator->   nismartpointer.h:137
namespace f4m_1402a0590 {
uint64_t NiPointer_op_arrow(const unsigned char* object)
{
    return *reinterpret_cast<const uint64_t*>(object);
}
}   // namespace f4m_1402a0590

// @f4 0x1402a0590
// BSTArrayConstIterator<NiTransform const *>::operator*   bstarray.inl:1602
namespace f4m_1402a05a0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402a05a0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayConstIterator_op_times(Owner_1402a05a0* p) { return p->value; }
}   // namespace f4m_1402a05a0

// @f4 0x1402a05a0
// BSTArrayIterator<BSDismember::ConnectedTRI>::operator*   bstarray.inl:1707
namespace f4m_1402a05b0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402a05b0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_op_times(Owner_1402a05b0* p) { return p->value; }
}   // namespace f4m_1402a05b0

// @f4 0x1402a05b0
// NiPointer<BSSkin::BoneData>::operator*   nismartpointer.h:131
namespace f4m_1402a05c0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402a05c0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_op_times(Owner_1402a05c0* p) { return p->value; }
}   // namespace f4m_1402a05c0

// @f4 0x1402a05c0
// operator*   nicolor.inl:248
namespace f4m_1402a05d0 {
struct V4_1402a05d0 { float x, y, z, w; };
V4_1402a05d0* op_times(V4_1402a05d0* self, float s, V4_1402a05d0* src)
{
    *self = *src;
    self->x *= s;
    self->y *= s;
    self->z *= s;
    self->w *= s;
    return self;
}
}   // namespace f4m_1402a05d0

// @f4 0x1402a0610
// operator*   nipoint2.inl:97
namespace f4m_1402a0620 {
struct V2_1402a0620 { float x, y; };
V2_1402a0620* op_times_2(V2_1402a0620* self, float s, V2_1402a0620* src)
{
    *self = *src;
    self->x *= s;
    self->y *= s;
    return self;
}
}   // namespace f4m_1402a0620

// @f4 0x1402a0630
// operator*   nipoint3.h:335
namespace f4m_1402a0640 {
struct __declspec(align(16)) V4a_1402a0640 { float x, y, z, w; };
V4a_1402a0640* op_times_3(V4a_1402a0640* self, float s, V4a_1402a0640* src)
{
    __m128 sc = _mm_set1_ps(s);
    __m128 v = _mm_load_ps(&src->x);
    __m128 r = _mm_mul_ps(v, sc);
    _mm_store_ps(&self->x, r);
    return self;
}
}   // namespace f4m_1402a0640

// @f4 0x1402a0650
// NiColorA::operator*   nicolor.inl:203
namespace f4m_1402a0660 {
struct V4_1402a0660 { float x, y, z, w; };
V4_1402a0660* NiColorA_op_times(V4_1402a0660* src, V4_1402a0660* out, float s)
{
    *out = *src;
    out->x *= s;
    out->y *= s;
    out->z *= s;
    out->w *= s;
    return out;
}
}   // namespace f4m_1402a0660

// @f4 0x1402a06a0
// NiMatrix3::operator*   nimatrix3.inl:283
namespace f4m_1402a06b0 {
struct __declspec(align(16)) V4a_1402a06b0 { float x, y, z, w; };
struct __declspec(align(16)) M3_1402a06b0 { V4a_1402a06b0 c0, c1, c2; };
V4a_1402a06b0* NiMatrix3_op_times(M3_1402a06b0* m, V4a_1402a06b0* out, V4a_1402a06b0* v)
{
    __m128 vv = _mm_load_ps(&v->x);
    __m128 vy = _mm_shuffle_ps(vv, vv, 0x55);
    __m128 vx = _mm_shuffle_ps(vv, vv, 0x00);
    __m128 vz = _mm_shuffle_ps(vv, vv, 0xaa);
    __m128 p1 = _mm_mul_ps(vy, _mm_load_ps(&m->c1.x));
    __m128 p0 = _mm_mul_ps(vx, _mm_load_ps(&m->c0.x));
    __m128 p2 = _mm_mul_ps(vz, _mm_load_ps(&m->c2.x));
    __m128 r = _mm_add_ps(p1, p0);
    r = _mm_add_ps(r, p2);
    _mm_store_ps(&out->x, r);
    return out;
}
}   // namespace f4m_1402a06b0

// @f4 0x1402a06d0
// NiTransform::operator*   nitransform.h:198
namespace f4m_1402a06e0 {
struct __declspec(align(16)) V4a_1402a06e0 { float x, y, z, w; };
struct __declspec(align(16)) M4_1402a06e0 { V4a_1402a06e0 c0, c1, c2, c3; };
V4a_1402a06e0* NiTransform_op_times(M4_1402a06e0* m, V4a_1402a06e0* out, V4a_1402a06e0* v)
{
    __m128 vv = _mm_load_ps(&v->x);
    __m128 c3 = _mm_load_ps(&m->c3.x);
    __m128 vy = _mm_shuffle_ps(vv, vv, 0x55);
    __m128 vx = _mm_shuffle_ps(vv, vv, 0x00);
    __m128 vz = _mm_shuffle_ps(vv, vv, 0xaa);
    __m128 p1 = _mm_mul_ps(vy, _mm_load_ps(&m->c1.x));
    __m128 p0 = _mm_mul_ps(vx, _mm_load_ps(&m->c0.x));
    __m128 p2 = _mm_mul_ps(vz, _mm_load_ps(&m->c2.x));
    __m128 r = _mm_add_ps(p1, p0);
    r = _mm_add_ps(r, p2);
    __m128 vw = _mm_shuffle_ps(c3, c3, 0xff);
    r = _mm_mul_ps(r, vw);
    r = _mm_add_ps(r, c3);
    _mm_store_ps(&out->x, r);
    return out;
}
}   // namespace f4m_1402a06e0

// @f4 0x1402a0710
// BSTArrayConstIterator<NiTransform const *>::operator++   bstarray.inl:1627
namespace f4m_1402a0720 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayConstIterator_op_increment(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1402a0720

// @f4 0x1402a0720
// BSTArrayIterator<BSDismember::ConnectedTRI>::operator++   bstarray.inl:1729
namespace f4m_1402a0730 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayIterator_op_increment(Obj* self) { self->m_value += 0x30; return self; }
}   // namespace f4m_1402a0730

// @f4 0x1402a0730
// NiColorA::operator-   nicolor.inl:193
namespace f4m_1402a0740 {
// NiColorA_op_minus: four-component float subtraction, returning this minus a_rhs by value.

struct Float4
{
    Float4& operator-=(const Float4& a_rhs)
    {
        x -= a_rhs.x;
        y -= a_rhs.y;
        z -= a_rhs.z;
        w -= a_rhs.w;
        return *this;
    }

    Float4 NiColorA_op_minus(const Float4& a_rhs) const;

    float x;
    float y;
    float z;
    float w;
};

Float4 Float4::NiColorA_op_minus(const Float4& a_rhs) const
{
    Float4 result(*this);
    result -= a_rhs;
    return result;
}
}   // namespace f4m_1402a0740

// @f4 0x1402a0790
// NiPoint2::operator-   nipoint2.inl:60
namespace f4m_1402a07a0 {
struct Point2 {
    float x;
    float y;

    Point2() {}
    Point2 NiPoint2_op_minus(const Point2& other) const;
};

// NiPoint2_op_minus: the difference of two points (this minus other).  src: reasoned name (placeholder kept)
Point2 Point2::NiPoint2_op_minus(const Point2& other) const
{
    Point2 result = *this;
    result.x -= other.x;
    result.y -= other.y;
    return result;
}
}   // namespace f4m_1402a07a0

// @f4 0x1402a07c0
// NiColorA::operator+   nicolor.inl:183
namespace f4m_1402a07d0 {
// Four-float addition from the reviewed New Vegas reference.
struct Float4 {
 float r,g,b,a;
 Float4 NiColorA_op_plus(const Float4& d) const;
};
Float4 Float4::NiColorA_op_plus(const Float4& d) const {
 Float4 c=*this;
 c.r+=d.r; c.g+=d.g; c.b+=d.b; c.a+=d.a;
 return c;
}
}   // namespace f4m_1402a07d0

// @f4 0x1402a0820
// std::_Func_class<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:516
namespace f4m_1402a0830 {
// The callable's vtable: slot 2 takes the value and the referenced argument.  src: reasoned name
struct CallableVtbl
{
    void* m_pad00[2];
    void (*slot2)(void* self, int a2, int& a3);   // +0x10
};

// The callable stored by the functor.  src: reasoned name
struct Callable
{
    CallableVtbl* m_pVtable;   // +0x00
};

// The functor that owns the callable.  src: reasoned name
struct Functor
{
    uint8_t   m_pad00[0x18];
    Callable* m_pCallable;     // +0x18
};

// Reports a call on an empty functor.  src: symbol (std::_Xbad_function_call)
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_function_call();
}

// Invokes the stored callable.  src: reasoned name
void std_Func_class_op_call(Functor* self, int a2, int a3)
{
    Callable* pCallable = self->m_pCallable;
    if (pCallable == NULL)
        std::_Xbad_function_call();

    pCallable->m_pVtable->slot2(pCallable, a2, a3);
}
}   // namespace f4m_1402a0830

// @f4 0x1402a0860
// NiPointer<BSSubIndexTriShape>::`scalar deleting destructor'
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1402a0870 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_scalar_deleting_destructor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402a0870
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402a08d0
// std::_Func_base<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_1402a08e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6a698;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_base_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6a698;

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
}   // namespace f4m_1402a08e0

// @f4 0x1402a0920
// std::_Func_impl<std::_Callable_obj<<lambda_df3f751e4063cc55eb9b1b40f2ea0816>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil,std::_Nil,std:
namespace f4m_1402a0930 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6a698;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6a698;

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
}   // namespace f4m_1402a0930

// @f4 0x1402a0970
// BSDismember::ConnectedTRI::`scalar deleting destructor'
namespace f4m_1402a0980 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* pScrapHeap;         // 00
    void* pBuffer;            // 08
    unsigned int uiCapacity;  // 10
};

// BSTArrayBase::~BSTArrayBase (protected; called by placeholder until BSTArray.h declares it)
void BSTArrayBase_dtor(BSTArrayBase* apBase);

// src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

namespace BSDismember {
    // src: PC_PDB_2019 (struct and member names, layout)
    struct ConnectedTRI {
        static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
        static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

        uint64_t uiMyTriID;                    // 00
        BSScrapArray<unsigned int> EdgeIndex;  // 08
        bool bVisited;                         // 28
    };

    // src: PC_PDB_2019 0x1402a0980 (the compiler-generated scalar deleting destructor, emitted by these deletes)
    inline void DeleteConnectedTRIs(ConnectedTRI** appTris)
    {
        for (int i = 0; i < 3; ++i)
            delete appTris[i];
    }

    extern void (*const spfnDeleteConnectedTRIs)(ConnectedTRI**) = &DeleteConnectedTRIs;
}
}   // namespace f4m_1402a0980

// @f4 0x1402a09f0
// BSDismember::DismembermentData::`scalar deleting destructor'
namespace f4m_1402a0a00 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSDismember_DismembermentData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSDismember_DismembermentData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSDismember_DismembermentData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402a0a00

// @f4 0x1402a0b10
// BSTArray<BSDismember::SortedBoneData,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1402a0b20 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1402a0b20

// @f4 0x1402a0b70
// BSTArray<BSDismember::ConnectedTRI,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402a0b80 {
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
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 48);
}
}   // namespace f4m_1402a0b80

// @f4 0x1402a0bb0
// BSTArray<BSDismember::SortedBoneData,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402a0bc0 {
struct BSDismember_SortedBoneData;  // BSDismember::SortedBoneData
class ScrapHeap;

// BSTArray<BSDismember::SortedBoneData, BSScrapArrayAllocator>
struct BSDismember_SortedBoneDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSDismember_SortedBoneDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSDismember::SortedBoneData) */);
}
}   // namespace f4m_1402a0bc0

// @f4 0x1402a0c20
// BSTArray<BSDismember::ConnectedTRI,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402a0c30 {
struct ScrapHeap;

template <class Entry>
struct ScrapArray
{
    ScrapHeap* heap;
    Entry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct EntryData;
struct ArrayEntry
{
    uint64_t key;
    ScrapArray<EntryData> values;
    uint64_t entryState;
};

void BSScrapArrayAllocator_Deallocate(void* storage);
void BSTArrayBase_dtor(uint32_t* count);

inline void ClearValues(ScrapArray<EntryData>& values)
{
    if (values.entries)
    {
        BSScrapArrayAllocator_Deallocate(&values);
        values.count = 0;
    }
    BSTArrayBase_dtor(&values.count);
}

void BSTArray_Clear(ScrapArray<ArrayEntry>* array, bool freeStorage)
{
    ArrayEntry* entry = array->entries;
    if (entry)
    {
        const uint32_t count = array->count;
        if (count)
        {
            size_t remaining = count;
            do
            {
                ClearValues(entry->values);
                ++entry;
            } while (--remaining);
        }
        if (freeStorage)
            BSScrapArrayAllocator_Deallocate(array);
        array->count = 0;
    }
}
}   // namespace f4m_1402a0c30

// @f4 0x1402a0cb0
// BSTArray<BSDismember::SortedBoneData,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402a0cc0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1402a0cc0

// @f4 0x1402a0ce0
// BSTObjectArena<unsigned int,BSTObjectArenaScrapAlignAlloc<16>,32>::Clear   bstobjectarena.h:367
namespace f4m_1402a0cf0 {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* page);

struct Page_1402a0cf0 {
    uint32_t items[32];
    Page_1402a0cf0* next;
};

struct ChunkQueue_1402a0cf0 {
    void* alloc;
    Page_1402a0cf0* head;
    Page_1402a0cf0** tailNext;
    Page_1402a0cf0* tail;
    Page_1402a0cf0* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;

    void PopFrontPage(Page_1402a0cf0* cur, Page_1402a0cf0* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            ScrapHeap_Deallocate(alloc, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Clears queued 32-bit items and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_1402a0cf0::Clear(bool freePages) {
    while (count != 0) {
        Page_1402a0cf0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_1402a0cf0* next = freeList->next;
            ScrapHeap_Deallocate(alloc, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1402a0cf0

// @f4 0x1402a0e30
// BSTObjectArena<NiPointer<BSSubIndexTriShape>,BSTObjectArenaScrapAlignAlloc<16>,32>::Clear   bstobjectarena.h:367
namespace f4m_1402a0e40 {
// Hands a page back to the allocator the queue was built with.
extern "C" void ScrapHeap_Deallocate(void* alloc, void* page);

struct RefObj_1402a0e40 {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long refCount;
};

struct Item_1402a0e40 {
    RefObj_1402a0e40* obj;
};

struct Page_1402a0e40 {
    enum { ITEMS_PER_PAGE = 32 };

    Item_1402a0e40 items[ITEMS_PER_PAGE];
    Page_1402a0e40* next;
};

struct ChunkQueue_1402a0e40 {
    void* alloc;
    Page_1402a0e40* head;
    Page_1402a0e40** tailNext;
    Page_1402a0e40* tail;
    Page_1402a0e40* freeList;
    Item_1402a0e40* headPtr;
    Item_1402a0e40* curItem;
    uint32_t count;

    // Drops the front page: the queue either recycles it into the free list or hands it back.
    void PopFrontPage(Page_1402a0e40* cur, Page_1402a0e40* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            ScrapHeap_Deallocate(alloc, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Empties the queue: releases every held object, then drains the remaining pages and the free list.
// src: reasoned name
void ChunkQueue_1402a0e40::Clear(bool freePages) {
    while (count != 0) {
        RefObj_1402a0e40* obj = curItem->obj;
        if (obj != NULL) {
            long left = _InterlockedDecrement(&obj->refCount);
            if (left == 0) {
                obj->ReleaseThis();
            }
        }
        Page_1402a0e40* cur = head;
        ++curItem;
        if (curItem >= cur->items + Page_1402a0e40::ITEMS_PER_PAGE) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_1402a0e40* next = freeList->next;
            ScrapHeap_Deallocate(alloc, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1402a0e40

// @f4 0x1402a0f90
// BSTObjectArena<BSDismember::DismembermentData,BSTObjectArenaScrapAlignAlloc<16>,1>::Clear   bstobjectarena.h:367
namespace f4m_1402a0fa0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t BSGraphics_gRenderer[];
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_GetThreadScrapHeap(void* mgr);
void __fastcall ScrapHeap_Deallocate(void* heap, void* ptr);
void __fastcall BSGraphics_Renderer_ReleaseTriShapeDataAccess(void* pool, void* ptr);
}

struct Item_1402a0fa0 {
    uint8_t pad0[0x347118];
    void* pA;
    void* pB;
    uint8_t pad1[0x18];
    void* pBuf;
    uint8_t pad2[0x28];

    ~Item_1402a0fa0() {
        if (pBuf) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            void* heap = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
            ScrapHeap_Deallocate(heap, pBuf);
        }
        if (pA) {
            BSGraphics_Renderer_ReleaseTriShapeDataAccess(BSGraphics_gRenderer, pA);
        }
        if (pB) {
            BSGraphics_Renderer_ReleaseTriShapeDataAccess(BSGraphics_gRenderer, pB);
        }
    }
};

struct Page_1402a0fa0 {
    Item_1402a0fa0 items[1];
    Page_1402a0fa0* next;
};

struct Arena_1402a0fa0 {
    void* pHeap;
    Page_1402a0fa0* head;
    Page_1402a0fa0** tailNext;
    Page_1402a0fa0* tail;
    Page_1402a0fa0* freeList;
    Item_1402a0fa0* headPtr;
    Item_1402a0fa0* curItem;
    uint32_t count;

    void PopFrontPage(Page_1402a0fa0* cur, Page_1402a0fa0* next, bool freePages) {
        if (cur == tail) {
            headPtr = 0;
            curItem = 0;
            tailNext = &head;
            tail = 0;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            ScrapHeap_Deallocate(pHeap, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys all arena objects and optionally frees active and free-list pages.
// src: PC_PDB_2019 0x1402a0fa0
void Arena_1402a0fa0::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1402a0fa0();
        Page_1402a0fa0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[1]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != 0) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = 0;
    headPtr = 0;
    curItem = 0;
    tailNext = &head;
    if (freePages) {
        while (freeList != 0) {
            Page_1402a0fa0* next = freeList->next;
            ScrapHeap_Deallocate(pHeap, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1402a0fa0

// @f4 0x1402a1160
// BSTObjectArena<unsigned int,BSTObjectArenaScrapAlignAlloc<16>,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1402a1170 {
// src: reasoned
struct ScrapHeap_1402a1170;

void ScrapHeap_Deallocate(ScrapHeap_1402a1170* heap, void* memory);  // frees a scrap-heap block  src: reasoned

// src: PC_PDB_2019 0x1402a1170 (BSTObjectArenaScrapAlignAlloc<16>)
struct BSTObjectArenaScrapAlignAlloc_1402a1170 {
    ScrapHeap_1402a1170* pHeap;  // src: reasoned

    void Free(void* memory) { ScrapHeap_Deallocate(pHeap, memory); }
};

// src: PC_PDB_2019 0x1402a1170 (BSTObjectArena<unsigned int,BSTObjectArenaScrapAlignAlloc<16>,32>)
struct BSTObjectArena_1402a1170 : BSTObjectArenaScrapAlignAlloc_1402a1170 {
    // src: PC_PDB_2019 0x1402a1170 (BSTObjectArena::Page)
    struct Page {
        unsigned int Data[32];  // src: reasoned
        Page* pNext;            // src: reasoned
    };

    Page* pHead;          // src: PC_PDB_2019 0x1402a1170
    Page** ppTail;        // src: PC_PDB_2019 0x1402a1170
    Page* pCurr;          // src: PC_PDB_2019 0x1402a1170
    Page* pAvail;         // src: PC_PDB_2019 0x1402a1170
    char* pCurrAddPos;    // src: PC_PDB_2019 0x1402a1170
    char* pCurrHeadPos;   // src: PC_PDB_2019 0x1402a1170
    unsigned int Size;    // src: PC_PDB_2019 0x1402a1170

    void BSTObjectArena_ClearFront(bool abFreeMemory);
};

// src: PC_PDB_2019 0x1402a1170 (BSTObjectArena<...>::ClearFront(abFreeMemory))
void BSTObjectArena_1402a1170::BSTObjectArena_ClearFront(bool abFreeMemory) {
    pCurrHeadPos += sizeof(unsigned int);
    Page* page = pHead;
    if (pCurrHeadPos >= (char*)&page->pNext) {
        Page* next = page->pNext;
        if (page == pCurr) {
            ppTail = &pHead;
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            pCurr = 0;
        } else {
            pCurrHeadPos = (char*)next;
        }
        if (abFreeMemory) {
            Free(page);
        } else {
            page->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }
    --Size;
}
}   // namespace f4m_1402a1170

// @f4 0x1402a11f0
// BSTObjectArena<NiPointer<BSSubIndexTriShape>,BSTObjectArenaScrapAlignAlloc<16>,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1402a1200 {
// NiRefObject (reasoned name: the engine base of reference-counted objects): the count at +8, deleted through its second virtual when the count reaches zero.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;
};

struct SmartPointerQueue_1402a1200;
void BSTObjectArena_RemoveHeadPage(SmartPointerQueue_1402a1200* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 32 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue_1402a1200
{
	void* m_unk00;
	NiRefObject** m_block;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	NiRefObject** m_cursor;
	int m_count;

	void BSTObjectArena_ClearFront_2(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void SmartPointerQueue_1402a1200::BSTObjectArena_ClearFront_2(bool a_flag)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 32)
		BSTObjectArena_RemoveHeadPage(this, a_flag);
	--m_count;
}
}   // namespace f4m_1402a1200

// @f4 0x1402a1250
// BSTObjectArena<BSDismember::DismembermentData,BSTObjectArenaScrapAlignAlloc<16>,1>::ClearFront   bstobjectarena.h:346
namespace f4m_1402a1260 {
struct ScrapHeap;
struct WorkBlock;

struct WorkRecord
{
    std::aligned_storage<0x347170, 8>::type recordState;
};

struct WorkRecordPool
{
    ScrapHeap* heap;
    WorkBlock* firstBlock;
    WorkBlock** tailLink;
    WorkBlock* currentBlock;
    WorkBlock* freeBlocks;
    WorkRecord* nextRecord;
    WorkRecord* firstRecord;
    uint32_t recordCount;

    void BSTObjectArena_ClearFront_3(bool releaseBlock);
};

void BSDismember_DismembermentData_dtor(WorkRecord* record);
void BSTObjectArena_RemoveHeadPage_2(WorkRecordPool* pool, bool releaseBlock);

void WorkRecordPool::BSTObjectArena_ClearFront_3(bool releaseBlock)
{
    BSDismember_DismembermentData_dtor(firstRecord);
    WorkRecord* firstBlockRecord = reinterpret_cast<WorkRecord*>(firstBlock);
    ++firstRecord;
    if (firstRecord >= firstBlockRecord + 1)
        BSTObjectArena_RemoveHeadPage_2(this, releaseBlock);
    --recordCount;
}
}   // namespace f4m_1402a1260

// @f4 0x1402a12a0
// BSGeometrySegmentSharedData::ClearValidCutOffsets   bsgeometrysegmentdata.h:142
namespace f4m_1402a12b0 {
struct FloatRecordCache
{
    void* allocator;
    void* allocation;
    uint32_t capacity;
    uint32_t count;
    size_t allocatedBytes;
    float* values;

    void BSGeometrySegmentSharedData_ClearValidCutOffsets();
};

void FloatRecordCache::BSGeometrySegmentSharedData_ClearValidCutOffsets()
{
    // Reset the cached values while retaining the first two fields of each record.
    for (uint32_t index = 0; index < count; ++index)
    {
        const size_t valuesPerRecord = 10;
        const size_t start = static_cast<size_t>(index) * valuesPerRecord;
        values[start + 2] = FLT_MAX;
        values[start + 3] = FLT_MAX;
        values[start + 4] = FLT_MAX;
        values[start + 5] = FLT_MAX;
        values[start + 6] = FLT_MAX;
        values[start + 7] = FLT_MAX;
        values[start + 8] = FLT_MAX;
        values[start + 9] = FLT_MAX;
    }
}
}   // namespace f4m_1402a12b0

// @f4 0x1402a1330
// NiPoint3A::CloseEnough   nipoint3.h:304
namespace f4m_1402a1340 {
struct __declspec(align(16)) V4a_1402a1340 { float x, y, z, w; };
bool NiPoint3A_CloseEnough(V4a_1402a1340* a, V4a_1402a1340* b, float eps)
{
    __m128 av = _mm_load_ps(&a->x);
    __m128 z = _mm_setzero_ps();
    __m128 d = _mm_sub_ps(av, _mm_load_ps(&b->x));
    __m128 ad = _mm_max_ps(_mm_sub_ps(z, d), d);
    __m128 e = _mm_set1_ps(eps);
    __m128 c = _mm_cmple_ps(ad, e);
    return (_mm_movemask_ps(c) & 7) == 7;
}
}   // namespace f4m_1402a1340

// @f4 0x1402a1360
// BSStringT<char,4096,FixedLengthMemoryManagementPol>::CopyFrom   bsstring.h:607
namespace f4m_1402a1370 {
struct S_1402a1370 { char pad0[0x1000]; char* buf; char pad1008[2]; uint16_t size; };
void BSStringT_CopyFrom(S_1402a1370* self, size_t off, char* dst, size_t dstSize)
{
    uint64_t avail = (uint64_t)self->size - off;
    uint64_t n = avail < dstSize ? avail : dstSize;
    char* src = self->buf + off;
    if (dst + dstSize > src && self->buf + n > dst)
        memmove_s(src, n, dst, dstSize);
    else
        memcpy_s(src, n, dst, dstSize);
}
}   // namespace f4m_1402a1370

// @f4 0x1402a13b0
// BSTObjectArenaScrapAlignAlloc<16>::Deallocate   bstobjectarena.h:641
namespace f4m_1402a13c0 {
void ScrapHeap_Deallocate(void*);

void BSTObjectArenaScrapAlignAlloc_Deallocate(void* apArg1)
{
    ScrapHeap_Deallocate(*(void**)apArg1);
}
}   // namespace f4m_1402a13c0

// @f4 0x1402a13c0
// FixedLengthMemoryManagementPol<char,4096>::Deallocate   bsstring.h:939
namespace f4m_1402a13d0 {
// An object whose method hands back an empty pointer through an out parameter.
struct Object1402a13d0 {
    void FixedLengthMemoryManagementPol_Deallocate(void** out);
};

// Clears the caller's pointer: this object has nothing to return.
void Object1402a13d0::FixedLengthMemoryManagementPol_Deallocate(void** out)
{
    *out = nullptr;
}
}   // namespace f4m_1402a13d0

// @f4 0x1402a13d0
// BSTArray<BSDismember::ConnectedTRI,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1402a13e0 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    unsigned capacity;
};

extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator*);
extern void BSTArrayBase_dtor(BSTArrayBase*);

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
private:
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

namespace BSDismember {
    struct ConnectedTRI {
        const void* triangle;
        BSTArray<unsigned, BSScrapArrayAllocator> connections;
        bool visited;
    };
}

template<>
// src: PC_PDB_2019 0x1402a13e0
void BSTArray<BSDismember::ConnectedTRI, BSScrapArrayAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    BSDismember::ConnectedTRI* next = static_cast<BSDismember::ConnectedTRI*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~ConnectedTRI();
}
}   // namespace f4m_1402a13e0

// @f4 0x1402a1630
// BSFlattenedBoneRef::GetName   bsflattenedbonetree.h:449
namespace f4m_1402a1640 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x137];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* BSFixedString_ctor(void*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void* BSFlattenedBoneRef_GetName(Object* apArg1)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (apArg1->m0 != 0)
    {
        if (apArg1->m8 >= 0)
        {
            return (uint8_t*)&apArg1->m0->m148->m90 + ((__int64)apArg1->m8 * 160);
        }
        return &apArg1->m0->m10;
    }
    return DAT_1458d4170;
}
}   // namespace f4m_1402a1640

// @f4 0x1402a1770
// BSDismember::MeatCapData::Init   bsdismember.h:101
namespace f4m_1402a1780 {
struct RecS_1402a1780 { uint16_t first; char rest[0x206]; };
struct S_1402a1780 {
    char pad0[0x32000];
    uint64_t q[0x400];
    char pad34000[0x3000];
    uint16_t a[0x1800];
    char pad3a000[0x206];
    RecS_1402a1780 b[0x1800];
};
void BSDismember_MeatCapData_Init(S_1402a1780* self)
{
    for (int i = 0; i < 0x1800; ++i) {
        self->a[i] = 0xffff;
        self->b[i].first = 0;
    }
    uint64_t* p = self->q;
    for (int i = 0; i < 0x80; ++i) {
        p[0] = 0; p[1] = 0; p[2] = 0;
        p += 8;
        p[-5] = 0; p[-4] = 0; p[-3] = 0; p[-2] = 0; p[-1] = 0;
    }
}
}   // namespace f4m_1402a1780

// @f4 0x1402a17f0
// BGSBodyPart::IsMeatCapSeverPart   bgsbodypart.h:155
namespace f4m_1402a1800 {
struct Flags
{
	char pad00[0x114];
	unsigned char ucLow : 4;
	unsigned char ucField : 1;
};

bool BGSBodyPart_IsMeatCapSeverPart(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1402a1800

// @f4 0x1402a1800
// BGSBodyPart::IsSeverablePart   bgsbodypart.h:148
namespace f4m_1402a1810 {
struct Object_1402a1810
{
    bool BGSBodyPart_IsSeverablePart() const;

    uint8_t unk00[0x114];
    bool flag : 1; // 0x114, bit 0
};

// Whether flag bit 0 is set.
bool Object_1402a1810::BGSBodyPart_IsSeverablePart() const
{
    return flag;
}
}   // namespace f4m_1402a1810

// @f4 0x1402a1810
// NiMatrix3ApplyToV4   nimatrix3.inl:70
namespace f4m_1402a1820 {
struct __declspec(align(16)) V4a_1402a1820 { float x, y, z, w; };
struct __declspec(align(16)) M3_1402a1820 { V4a_1402a1820 c0, c1, c2; };
__m128 NiMatrix3ApplyToV4_f(M3_1402a1820* m, V4a_1402a1820* v)
{
    __m128 vv = _mm_load_ps(&v->x);
    __m128 vy = _mm_shuffle_ps(vv, vv, 0x55);
    __m128 vx = _mm_shuffle_ps(vv, vv, 0x00);
    __m128 vz = _mm_shuffle_ps(vv, vv, 0xaa);
    __m128 p1 = _mm_mul_ps(vy, _mm_load_ps(&m->c1.x));
    __m128 p0 = _mm_mul_ps(vx, _mm_load_ps(&m->c0.x));
    __m128 p2 = _mm_mul_ps(vz, _mm_load_ps(&m->c2.x));
    __m128 r = _mm_add_ps(p1, p0);
    r = _mm_add_ps(r, p2);
    return r;
}
}   // namespace f4m_1402a1820

// @f4 0x1402a1840
// BSTObjectArena<unsigned int,BSTObjectArenaScrapAlignAlloc<16>,32>::PageEnd   bstobjectarena.h:66
namespace f4m_1402a1850 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd(Obj* self) { return (Obj*)((char*)self + 0x80); }
}   // namespace f4m_1402a1850

// @f4 0x1402a1850
// BSTObjectArena<NiPointer<BSSubIndexTriShape>,BSTObjectArenaScrapAlignAlloc<16>,32>::PageEnd   bstobjectarena.h:66
namespace f4m_1402a1860 {
void* BSTObjectArena_PageEnd_2(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1402a1860

// @f4 0x1402a1860
// BSTObjectArena<BSDismember::DismembermentData,BSTObjectArenaScrapAlignAlloc<16>,1>::PageEnd   bstobjectarena.h:66
namespace f4m_1402a1870 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_3(Obj* self) { return (Obj*)((char*)self + 0x347170); }
}   // namespace f4m_1402a1870

// @f4 0x1402a1870
// BSTObjectArena<unsigned int,BSTObjectArenaScrapAlignAlloc<16>,32>::PageEndT   bstobjectarena.h:68
namespace f4m_1402a1880 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEndT(Obj* self) { return (Obj*)((char*)self + 0x80); }
}   // namespace f4m_1402a1880

// @f4 0x1402a1880
// BSTObjectArena<NiPointer<BSSubIndexTriShape>,BSTObjectArenaScrapAlignAlloc<16>,32>::PageEndT   bstobjectarena.h:68
namespace f4m_1402a1890 {
void* BSTObjectArena_PageEndT_2(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1402a1890

// @f4 0x1402a1890
// DirectX::Internal::PermuteHelper<68,0,0,1,1>::Permute   directxmath.h:1414
namespace f4m_1402a18a0 {
__m128 Internal_PermuteHelper_Permute(const __m128* left, const __m128* right)
{
    __m128 first = *left;
    return _mm_shuffle_ps(first, *right, _MM_SHUFFLE(1, 0, 1, 0));
}
}   // namespace f4m_1402a18a0

// @f4 0x1402a18a0
// DirectX::Internal::PermuteHelper<224,0,1,0,0>::Permute   directxmath.h:1380
namespace f4m_1402a18b0 {
extern __m128 DAT_142c6a6d0;
struct __declspec(align(16)) V4a_1402a18b0 { float x, y, z, w; };
__m128 Internal_PermuteHelper_Permute_2(V4a_1402a18b0* a, V4a_1402a18b0* b)
{
    __m128 vb0 = _mm_load_ps(&b->x);
    __m128 va0 = _mm_load_ps(&a->x);
    __m128 vb = _mm_shuffle_ps(vb0, vb0, 0xe0);
    __m128 va = _mm_shuffle_ps(va0, va0, 0xe0);
    __m128 m = DAT_142c6a6d0;
    __m128 r = _mm_or_ps(_mm_and_ps(vb, m), _mm_andnot_ps(m, va));
    return r;
}
}   // namespace f4m_1402a18b0

// @f4 0x1402a18d0
// BSSkin::Instance::QBoneData   bsskininstance.h:147
namespace f4m_1402a18e0 {
struct Object_1402a18e0
{
    uint8_t unk00[0x40];
    uint64_t value; // 0x40
};

// Returns the 64-bit field at offset 0x40.
uint64_t BSSkin_Instance_QBoneData(const Object_1402a18e0* object)
{
    return object->value;
}
}   // namespace f4m_1402a18e0

// @f4 0x1402a18e0
// BSTAlignedHeapArrayAllocatorBase::QBuffer   bstalignedheaparrayallocator.h:45
namespace f4m_1402a18f0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402a18f0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTAlignedHeapArrayAllocatorBase_QBuffer(Owner_1402a18f0* p) { return p->value; }
}   // namespace f4m_1402a18f0

// @f4 0x1402a18f0
// BSDismember::FindLoopFunctor::QConnected   bsdismemberutils.cpp:757
namespace f4m_1402a1900 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402a1900 {
    uint8_t unknown0[24];
    int value;
};

// Reads the value through argument 1.
int BSDismember_FindLoopFunctor_QConnected(Owner_1402a1900* p) { return p->value; }
}   // namespace f4m_1402a1900

// @f4 0x1402a1900
// BSTObjectArena<unsigned int,BSTObjectArenaScrapAlignAlloc<16>,32>::QEmpty   bstobjectarena.h:157
namespace f4m_1402a1910 {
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
}   // namespace f4m_1402a1910

// @f4 0x1402a1910
// BSTObjectArena<NiPointer<BSSubIndexTriShape>,BSTObjectArenaScrapAlignAlloc<16>,32>::QEmpty   bstobjectarena.h:157
namespace f4m_1402a1920 {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty_2();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty_2()
{
    return flags == 0;
}
}   // namespace f4m_1402a1920

// @f4 0x1402a1920
// BSTObjectArena<BSDismember::DismembermentData,BSTObjectArenaScrapAlignAlloc<16>,1>::QEmpty   bstobjectarena.h:157
namespace f4m_1402a1930 {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty_3();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty_3()
{
    return flags == 0;
}
}   // namespace f4m_1402a1930

// @f4 0x1402a1930
// BSDismember::DismembermentData::QIndex   bsdismember.h:386
namespace f4m_1402a1940 {
// Reasoned: entry i of the 16-bit table at 0x347130.
struct FUN_1402a1940_Object
{
    uint16_t BSDismember_DismembermentData_QIndex(uint32_t index) const;

    uint8_t   unk000000[0x347130];
    uint16_t* table; // 0x347130
};

uint16_t FUN_1402a1940_Object::BSDismember_DismembermentData_QIndex(uint32_t index) const
{
    return table[index];
}
}   // namespace f4m_1402a1940

// @f4 0x1402a1940
// BSStringT<char,4096,FixedLengthMemoryManagementPol>::QMaxLength   bsstring.h:516
namespace f4m_1402a1950 {
// src: REASONED reads an unsigned field at a fixed offset.
uint16_t ReadWordAt100A(const uint16_t* fields) {
    return fields[2053];
}
}   // namespace f4m_1402a1950

// @f4 0x1402a1950
// BSDismember::DismembermentData::QMeatCapData   bsdismember.h:383
namespace f4m_1402a1960 {
// Returns the object itself.
void* BSDismember_DismembermentData_QMeatCapData(void* self) { return self; }
}   // namespace f4m_1402a1960

// @f4 0x1402a1960
// TESModel::QModelAsFixedString   tesmodel.h:93
namespace f4m_1402a1970 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* TESModel_QModelAsFixedString(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402a1970

// @f4 0x1402a1970
// NiAVObject::QNoDismemberValidity   niavobject.h:257
namespace f4m_1402a1980 {
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t NiAVObject_QNoDismemberValidity() const;
};

// The 1-bit field at bit 21.
uint32_t Flags::NiAVObject_QNoDismemberValidity() const
{
    return (bits >> 21) & 1;
}
}   // namespace f4m_1402a1980

// @f4 0x1402a1980
// BSSkin::Instance::QNumBones   bsskininstance.h:145
namespace f4m_1402a1990 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402a1990 {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BSSkin_Instance_QNumBones(Owner_1402a1990* p) { return p->value; }
}   // namespace f4m_1402a1990

// @f4 0x1402a1990
// BSSubIndexTriShape::QNumCustomIndices   bssubindextrishape.h:58
namespace f4m_1402a19a0 {
struct Obj {
    char m_pad[0x180];
    int m_value;
};

int BSSubIndexTriShape_QNumCustomIndices(Obj* self) { return self->m_value; }
}   // namespace f4m_1402a19a0

// @f4 0x1402a19a0
// BSDismember::DismembermentData::QOriginalTri   bsdismember.h:380
namespace f4m_1402a19b0 {
struct Obj {
    char m_pad_0x0[0x347110];
    void* m_value;
};

void* BSDismember_DismembermentData_QOriginalTri(Obj* self) { return self->m_value; }
}   // namespace f4m_1402a19b0

// @f4 0x1402a19b0
// BSGeometrySegmentData::QProcessedCutOffsets   bsgeometrysegmentdata.h:278
namespace f4m_1402a19c0 {
struct O_1402a19c0 { char pad0[0x60]; uint8_t flag; };
struct S_1402a19c0 { char pad0[0x10]; O_1402a19c0* o; };
uint32_t BSGeometrySegmentData_QProcessedCutOffsets(S_1402a19c0* self)
{
    return self->o ? self->o->flag : 0;
}
}   // namespace f4m_1402a19c0

// @f4 0x1402a19c0
// BSSkin::Instance::QRootParent   bsskininstance.h:143
namespace f4m_1402a19d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

void* BSSkin_Instance_QRootParent(UnkObject* self) {
    return self->unk48;
}
}   // namespace f4m_1402a19d0

// @f4 0x1402a19d0
// BSTObjectArena<unsigned int,BSTObjectArenaScrapAlignAlloc<16>,32>::QSize   bstobjectarena.h:154
namespace f4m_1402a19e0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402a19e0 {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BSTObjectArena_QSize(Owner_1402a19e0* p) { return p->value; }
}   // namespace f4m_1402a19e0

// @f4 0x1402a19e0
// BSTObjectArena<NiPointer<BSSubIndexTriShape>,BSTObjectArenaScrapAlignAlloc<16>,32>::QSize   bstobjectarena.h:154
namespace f4m_1402a19f0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402a19f0 {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BSTObjectArena_QSize_2(Owner_1402a19f0* p) { return p->value; }
}   // namespace f4m_1402a19f0

// @f4 0x1402a19f0
// BSDismember::DismembermentData::QStride   bsdismember.h:393
namespace f4m_1402a1a00 {
unsigned int BSDismember_DismembermentData_QStride(void* self)
{
    return *(unsigned int*)((char*)self + 0x347150);
}
}   // namespace f4m_1402a1a00

// @f4 0x1402a1a00
// BSStringT<char,4096,FixedLengthMemoryManagementPol>::QString   bsstring.h:698
namespace f4m_1402a1a10 {
extern char DAT_142c4bb83;
struct S_1402a1a10 { char pad0[0x1000]; void* p; };
void* BSStringT_QString(S_1402a1a10* self)
{
    return self->p ? self->p : (void*)&DAT_142c4bb83;
}
}   // namespace f4m_1402a1a10

// @f4 0x1402a1a20
// BSFlattenedBoneRef::QValid   bsflattenedbonetree.h:76
namespace f4m_1402a1a30 {
// src: reasoned - true when the pointer the argument points at is not null.
bool BSFlattenedBoneRef_QValid(void* const* block)
{
    return block[0] != NULL;
}
}   // namespace f4m_1402a1a30

// @f4 0x1402a1a30
// BSDismember::DismembermentData::QVertexDesc   bsdismember.h:392
namespace f4m_1402a1a40 {
struct Obj {
    char m_pad_0x0[0x347148];
    void* m_value;
};

void* BSDismember_DismembermentData_QVertexDesc(Obj* self) { return self->m_value; }
}   // namespace f4m_1402a1a40

// @f4 0x1402a1a40
// BSDismember::DismembermentData::QVertices   bsdismember.h:385
namespace f4m_1402a1a50 {
struct Obj {
    char m_pad_0x0[0x347128];
    void* m_value;
};

void* BSDismember_DismembermentData_QVertices(Obj* self) { return self->m_value; }
}   // namespace f4m_1402a1a50

// @f4 0x1402a1a50
// NiPointer<BSSubIndexTriShape>::Release   nismartpointer.h:82
namespace f4m_1402a1a60 {
struct RObj_1402a1a60 { void (**vt)(RObj_1402a1a60*); long ref; };
void NiPointer_Release(void* self, RObj_1402a1a60* o)
{
    if (o && _InterlockedDecrement(&o->ref) == 0)
        o->vt[1](o);
}
}   // namespace f4m_1402a1a60

// @f4 0x1402a1a70
// BSTObjectArena<unsigned int,BSTObjectArenaScrapAlignAlloc<16>,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1402a1a80 {
struct Pool;
struct Block
{
    Block*& Next()
    {
        const size_t nextOffset = 0x80;
        return *reinterpret_cast<Block**>(reinterpret_cast<unsigned char*>(this) + nextOffset);
    }
};

struct BlockQueue
{
    Pool* pool;
    Block* head;
    Block** insertionLink;
    Block* last;
    Block* recycled;
    Block* readBlock;
    Block* nextReadBlock;
};

void ScrapHeap_Deallocate(Pool* pool, Block* block);

void BSTObjectArena_RemoveHeadPage_3(BlockQueue* queue, bool release)
{
    Block*& head = queue->head;
    Block* removed = head;
    Block* next = removed->Next();
    if (removed == queue->last)
    {
        queue->insertionLink = &head;
        queue->readBlock = 0;
        queue->nextReadBlock = 0;
        queue->last = 0;
    }
    else
        queue->nextReadBlock = next;

    if (release)
    {
        ScrapHeap_Deallocate(queue->pool, removed);
        head = next;
    }
    else
    {
        removed->Next() = queue->recycled;
        std::swap(head, next);
        queue->recycled = next;
    }
}
}   // namespace f4m_1402a1a80

// @f4 0x1402a1af0
// BSTObjectArena<NiPointer<BSSubIndexTriShape>,BSTObjectArenaScrapAlignAlloc<16>,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1402a1b00 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void ScrapHeap_Deallocate(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->ScrapHeap_Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for NiPointer<BSSubIndexTriShape> (8 bytes, read from the page size).  src: reasoned
struct NiPointerBSSubIndexTriShapeItem {
    uint8_t bytes[0x8];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<NiPointerBSSubIndexTriShapeItem, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace f4m_1402a1b00

// @f4 0x1402a1b70
// BSTObjectArena<BSDismember::DismembermentData,BSTObjectArenaScrapAlignAlloc<16>,1>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1402a1b80 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void ScrapHeap_Deallocate(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->ScrapHeap_Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for BSDismember::DismembermentData (3436912 bytes, read from the page size).  src: reasoned
struct BSDismember_DismembermentDataItem {
    uint8_t bytes[0x347170];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSDismember_DismembermentDataItem, BSTObjectArenaScrapAlignAlloc<16>, 1>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace f4m_1402a1b80

// @f4 0x1402a1bf0
// BSTObjectArena<NiPointer<BSSubIndexTriShape>,BSTObjectArenaScrapAlignAlloc<16>,32>::Reserve   bstobjectarena.h:72
namespace f4m_1402a1c00 {
extern "C" void* ScrapHeap_Allocate(void* allocator, uint32_t size, uint32_t alignment);

struct FUN_1402a1c00_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" void* BSTObjectArena_Reserve(FUN_1402a1c00_Struct* self)
{
    uint64_t* node = reinterpret_cast<uint64_t*>(self->unk18);
    if (node == nullptr || self->unk28 == reinterpret_cast<uint64_t>(node) + 0x100)
    {
        uint64_t* next = reinterpret_cast<uint64_t*>(self->unk20);
        if (next != nullptr)
        {
            self->unk20 = next[0x100 / 8];
        }
        else
        {
            next = reinterpret_cast<uint64_t*>(ScrapHeap_Allocate(reinterpret_cast<void*>(self->unk00), 0x108, 0x10));
        }
        if (next != nullptr)
        {
            uint64_t* link = next + 0x100 / 8;
            *link = 0;
            *reinterpret_cast<uint64_t**>(self->unk10) = next;
            self->unk10 = reinterpret_cast<uint64_t>(link);
        }
        self->unk18 = reinterpret_cast<uint64_t>(next);
        self->unk28 = reinterpret_cast<uint64_t>(next);
        if (self->unk30 == 0)
        {
            self->unk30 = reinterpret_cast<uint64_t>(next);
        }
    }
    uint64_t* result = reinterpret_cast<uint64_t*>(self->unk28);
    ++self->unk38;
    self->unk28 = reinterpret_cast<uint64_t>(result + 1);
    return result;
}
}   // namespace f4m_1402a1c00

// @f4 0x1402a1c80
// BSTObjectArena<BSDismember::DismembermentData,BSTObjectArenaScrapAlignAlloc<16>,1>::Reserve   bstobjectarena.h:72
namespace f4m_1402a1c90 {
struct ScrapHeap;
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, size_t alignment);

struct WorkRecord
{
    uint8_t storage[0x347170];
};

struct WorkBlock
{
    WorkRecord record;
    WorkBlock* next;
};

struct WorkRecordPool
{
    ScrapHeap* heap;
    WorkBlock* firstBlock;
    WorkBlock** tailLink;
    WorkBlock* currentBlock;
    WorkBlock* freeBlocks;
    WorkRecord* nextRecord;
    WorkRecord* firstRecord;
    uint32_t recordCount;

    WorkRecord* BSTObjectArena_Reserve_2();
};

WorkRecord* WorkRecordPool::BSTObjectArena_Reserve_2()
{
    if (!currentBlock || nextRecord == &currentBlock->record + 1)
    {
        WorkBlock* block = freeBlocks;
        if (block)
            freeBlocks = block->next;
        else
            block = static_cast<WorkBlock*>(ScrapHeap_Allocate(heap, sizeof(WorkBlock), 16));

        if (block)
        {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }

        currentBlock = block;
        nextRecord = reinterpret_cast<WorkRecord*>(block);
        if (!firstRecord)
            firstRecord = nextRecord;
    }

    WorkRecord* result = nextRecord;
    ++recordCount;
    nextRecord = reinterpret_cast<WorkRecord*>(reinterpret_cast<uintptr_t>(result) + sizeof(WorkRecord));
    return result;
}
}   // namespace f4m_1402a1c90

// @f4 0x1402a1d20
// BSStringT<char,4096,FixedLengthMemoryManagementPol>::SPrintF   bsstring.h:813
namespace f4m_1402a1d30 {
class BSString
{
public:
	int Format(char* apFormat, char* apArgs);
};

int BSStringT_SPrintF(BSString* apThis, char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	return apThis->Format(apFormat, kArgs);
}
}   // namespace f4m_1402a1d30

// @f4 0x1402a1d50
// BSStringT<char,4096,FixedLengthMemoryManagementPol>::Set   bsstring.h:717
namespace f4m_1402a1d60 {
struct _1402a1d60_StaticString {
    char buf[0x1000];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set_1402a1d60(const char* src, size_t maxLen);
};


bool _1402a1d60_StaticString::Set_1402a1d60(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x1000;
        if (maxLen > 0x1000) {
            maxLen = 0x1000;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace f4m_1402a1d60

// @f4 0x1402a1fb0
// BSStringT<char,4096,FixedLengthMemoryManagementPol>::VSPrintF   bsstring.h:779
namespace f4m_1402a1fc0 {
// A string with 0x1000 bytes of inline storage followed by the active data pointer, its length and its
// capacity.  src: reasoned name
class BSString {
public:
    char inlineBuffer[0x1000];
    char* data;
    uint16_t length;
    uint16_t capacity;

    BSString()
        : data(NULL)
        , length(0)
        , capacity(0)
    {
    }

    __forceinline bool Set(const char* src, size_t count = 0)
    {
        size_t len = src ? strlen(src) : 0;
        size_t needed = (count ? count : len) + 1;
        if (needed > capacity) {
            data = inlineBuffer;
            capacity = 0x1000;
            if (needed > 0x1000)
                needed = 0x1000;
        }
        if (needed <= len)
            len = needed - 1;
        if (!data)
            return len != 0;
        if (!src) {
            if (needed)
                *data = 0;
            length = 0;
        } else {
            uint16_t newLength;
            if (capacity >= 1) {
                size_t n = capacity < len ? capacity : len;
                if (src + len > data && data + n > src)
                    memmove_s(data, n, src, len);
                else
                    memcpy_s(data, n, src, len);
                data[len] = 0;
                newLength = (uint16_t)(len <= 0xFFFF ? len : 0xFFFF);
            } else {
                newLength = 0;
            }
            length = newLength;
        }
        return len != 0;
    }

    int Format(char* format, va_list args);
};

// Formats into a scratch buffer, then hands the text to the inline string.
int BSString::Format(char* format, va_list args)
{
    char buffer[0x1000];
    if (strlen(format) > 0x1000)
        format[0xFFF] = 0;
    int result = vsprintf_s(buffer, 0x1000, format, args);
    Set(buffer);
    return result;
}
}   // namespace f4m_1402a1fc0

// @f4 0x1402a2200
// std::_Func_impl<std::_Callable_obj<<lambda_df3f751e4063cc55eb9b1b40f2ea0816>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_1402a2210 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* DAT_142c6a6e8[];

Object* std_Func_impl_Copy(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x28, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142c6a6e8;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace f4m_1402a2210

// @f4 0x1402a2280
// std::_Func_impl<std::_Callable_obj<<lambda_df3f751e4063cc55eb9b1b40f2ea0816>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_1402a2290 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_df3f751e...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdadf3f751eFuncImpl
{
    virtual Lambdadf3f751eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdadf3f751eFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdadf3f751eFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdadf3f751eFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1402a2290

// @f4 0x1402a22e0
// std::_Func_impl<std::_Callable_obj<<lambda_df3f751e4063cc55eb9b1b40f2ea0816>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_1402a22f0 {
struct Arg2;
struct Result0;
struct Object;
struct Type3_10;

struct Arg2
{
	unsigned int u0;
};

struct Result0
{
	char pad00[0x100];
	unsigned __int64 u100;
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	Type3_10* p10;
	unsigned __int64 u18;
};

struct Type3_10
{
	unsigned int u0;
};

Result0* BSFlattenedBoneTree_GetBoneNode(unsigned __int64, unsigned int);
void lambda_2a0e6c0b_op_call(unsigned __int64, Result0*, unsigned int);
void BSFlattenedBoneTree_ForEachChild(unsigned __int64, unsigned int, unsigned __int64);

void std_Func_impl_Do_call(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	unsigned int v0 = apArg2->u0;
	Result0* r0 = BSFlattenedBoneTree_GetBoneNode(auiArg1, v0);
	Result0* v1 = r0;
	if (v1)
	{
	if (v1->u100)
	{
	lambda_2a0e6c0b_op_call(apThis->u8, v1, apThis->p10->u0);
	}
	}
	BSFlattenedBoneTree_ForEachChild(auiArg1, v0, apThis->u18);
}
}   // namespace f4m_1402a22f0

// @f4 0x1402a2370
// std::_Func_impl<std::_Callable_obj<<lambda_df3f751e4063cc55eb9b1b40f2ea0816>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_1402a2380 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402a2380

// @f4 0x1402a2380
// std::_Func_class<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:516
namespace f4m_1402a2390 {
class NiPointer {
public:
    bool std_Func_class_Local();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local()
{
    return pointer == this;
}
}   // namespace f4m_1402a2390

// @f4 0x1402a2390
// std::_Func_impl<std::_Callable_obj<<lambda_df3f751e4063cc55eb9b1b40f2ea0816>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_1402a23a0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* DAT_142c6a6e8[];

Object* std_Func_impl_Move(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x28, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142c6a6e8;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace f4m_1402a23a0

// @f4 0x1402a2420
// std::_Func_impl<std::_Callable_obj<<lambda_df3f751e4063cc55eb9b1b40f2ea0816>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_1402a2430 {
// src: reasoned name

extern unsigned char DAT_1436dfa00[];

void* std_Func_impl_Target_type()
{
    return DAT_1436dfa00;
}
}   // namespace f4m_1402a2430

// @f4 0x1402a2430
// std::_Func_class<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_1402a2440 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1402a2440

// @f4 0x1402a2460
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_df3f751e4063cc55eb9b1b40f2ea0816>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil   xmemory0:590
namespace f4m_1402a2470 {
// std_allocator_allocate: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1402a2470 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1402a2470(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1402a2470 {
    Item_1402a2470* std_allocator_allocate(size_t a_count);
};

Item_1402a2470* Allocator_1402a2470::std_allocator_allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1402a2470) < a_count ||
               (block = HeapAllocate_1402a2470(a_count * sizeof(Item_1402a2470))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1402a2470*>(block);
}
}   // namespace f4m_1402a2470

// @f4 0x1402a24d0
// BSTArray<NiTransform const *,BSTArrayHeapAllocator>::begin   bstarray.inl:276
namespace f4m_1402a24e0 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1402a24e0 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin(Owner_1402a24e0* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1402a24e0

// @f4 0x1402a24f0
// BSTArray<BSDismember::ConnectedTRI,BSScrapArrayAllocator>::begin   bstarray.inl:286
namespace f4m_1402a2500 {
struct S_1402a2500 { char pad0[8]; void* p; char pad10[8]; uint32_t flag; };
void** BSTArray_begin_2(S_1402a2500* self, void** out)
{
    if (!self->flag) { *out = 0; return out; }
    *out = self->p;
    return out;
}
}   // namespace f4m_1402a2500

// @f4 0x1402a2510
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_df3f751e4063cc55eb9b1b40f2ea0816>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,BSFlattenedBoneTree const &,int,std::_Nil   xmemory0:585
namespace f4m_1402a2520 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1402a2520

// @f4 0x1402a2550
// BSTArray<NiTransform const *,BSTArrayHeapAllocator>::end   bstarray.inl:297
namespace f4m_1402a2560 {
struct Iterator1402a2560 {
    Iterator1402a2560(void** item) : item(item) {}

    void** item;
};

struct PointerArray1402a2560 {
    void** items;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    Iterator1402a2560 BSTArray_end();
};

// The position past the last item, or an empty iterator for an empty array.
Iterator1402a2560 PointerArray1402a2560::BSTArray_end()
{
    if (size == 0)
        return Iterator1402a2560(nullptr);
    return Iterator1402a2560(items + size);
}
}   // namespace f4m_1402a2560

// @f4 0x1402a2580
// BSTArray<BSDismember::ConnectedTRI,BSScrapArrayAllocator>::end   bstarray.inl:308
namespace f4m_1402a2590 {
struct S_1402a2590 { char pad0[8]; char* base; char pad10[8]; uint32_t count; };
char** BSTArray_end_2(S_1402a2590* self, char** out)
{
    uint32_t n = self->count;
    if (!n) { *out = 0; return out; }
    uint64_t k = (uint64_t)n * 48;
    *out = self->base + k;
    return out;
}
}   // namespace f4m_1402a2590

// @f4 0x1429bf790
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429bf7a0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429bf7a0

// @f4 0x1429bf7c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429bf7d0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429bf7d0

// @f4 0x1429bf7d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429bf7e0 {
extern void destroy_MaxKeyValue();
extern void atexit_f(void (*cleanup)());

void init_MaxKeyValue() {
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429bf7e0

// @f4 0x1429bf7e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429bf7f0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429bf7f0

// @f4 0x1429bf7f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429bf800 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429bf800

// @f4 0x1429bf800
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429bf810 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429bf810

// @f4 0x1429bf820
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429bf830 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429bf830

// @f4 0x1429bf840
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429bf850 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429bf850

// @f4 0x1429bf850
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429bf860 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429bf860

// @f4 0x1429bf870
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429bf880 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429bf880

// @f4 0x1429bf890
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429bf8a0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429bf8a0

// @f4 0x1429bf8b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429bf8c0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429bf8c0

// @f4 0x1429bf8d0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429bf8e0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e2954;
extern "C" float DAT_1458e2958;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e2954 = v;
    DAT_1458e2958 = v;
}
}   // namespace f4m_1429bf8e0

// @f4 0x1429bf900
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429bf910 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e2944;
extern "C" float DAT_1458e2948;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e2944 = v;
    DAT_1458e2948 = v;
}
}   // namespace f4m_1429bf910

// @f4 0x142b61dc0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b61dd0 {
class BSHandleRefObject142b61dd0 {
public:
    virtual ~BSHandleRefObject142b61dd0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b61dd0 {
    BSHandleRefObject142b61dd0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b61dd0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b61dd0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b61dd0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b61dd0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b61dd0

// @f4 0x142b61e20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b61e30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b61e30

// @f4 0x142b61e30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b61e40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b61e40

// @f4 0x142b61e40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b61e50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b61e50
