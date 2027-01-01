#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>

// @f4 0x141a66190
// hkbProceduralBlenderGenerator::hkbProceduralBlenderGenerator   hkbproceduralblendergenerator.cpp:19
namespace f4m_141a661a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    int8_t pad51[0x27];
    void* m78; // +0x78
    uint8_t pad80[8];
    void* m88; // +0x88
};

extern unsigned char DAT_142dc2218[];
extern unsigned char DAT_142dfec28[];
void hkbGeneratorPartitionInfo_ctor(void*);
void hkbNode_ctor(void*);

void* hkbProceduralBlenderGenerator_ctor(Object* apArg1)
{
    hkbNode_ctor(apArg1);
    apArg1->m0 = DAT_142dc2218;
    hkbGeneratorPartitionInfo_ctor(&apArg1->m50);
    apArg1->m78 = 0;
    apArg1->m0 = DAT_142dfec28;
    (&apArg1->m88)[0] = 0;
    return apArg1;
}
}   // namespace f4m_141a661a0

// @f4 0x141a661e0
// hkbProceduralBlenderGenerator::~hkbProceduralBlenderGenerator   hkbproceduralblendergenerator.cpp:22
namespace f4m_141a661f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x80];
    void* m88; // +0x88
};


extern unsigned char DAT_142dfec28[];
void hkbGenerator_dtor(void*);
void* hkbProceduralBlenderGenerator_cleanup(Object*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbProceduralBlenderGenerator_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142dfec28;
    hkbProceduralBlenderGenerator_cleanup(apArg1);
    if (apArg1->m88 != 0)
    {
        HkRemoveReference(apArg1->m88);
    }
    apArg1->m88 = 0;
    hkbGenerator_dtor(apArg1);
}
}   // namespace f4m_141a661f0

// @f4 0x141a66260
// hkbProceduralBlenderGenerator::hkbProceduralBlenderGenerator   hkbproceduralblendergenerator.cpp:29
namespace f4m_141a66270 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
};

extern unsigned char DAT_142dc2218[];
extern unsigned char DAT_142dfec28[];
void hkbGeneratorPartitionInfo_ctor(void*);
void hkbNode_ctor_2(void*);

void* hkbProceduralBlenderGenerator_ctor_2(Object* apArg1)
{
    hkbNode_ctor_2(apArg1);
    apArg1->m0 = DAT_142dc2218;
    hkbGeneratorPartitionInfo_ctor(&apArg1->m50);
    apArg1->m0 = DAT_142dfec28;
    return apArg1;
}
}   // namespace f4m_141a66270

// @f4 0x141a662a0
// hkbProceduralBlenderGenerator::hkbProceduralBlenderGenerator   hkbproceduralblendergenerator.cpp:34
namespace f4m_141a662b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    void* m78; // +0x78
    uint8_t pad80[0x8];
    void* m88; // +0x88
};

struct Object2
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
};


extern unsigned char DAT_142dc2218[];
extern unsigned char DAT_142dfec28[];
void hkbGeneratorPartitionInfo_ctor(void*);
void hkbNode_ctor_3(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* hkbProceduralBlenderGenerator_ctor_3(Object* apArg1, Object2* apArg2)
{
    hkbNode_ctor_3(apArg1, apArg2);
    apArg1->m0 = DAT_142dc2218;
    hkbGeneratorPartitionInfo_ctor(&apArg1->m50);
    apArg1->m0 = DAT_142dfec28;
    apArg1->m78 = 0;
    if (apArg2->m88 != 0)
    {
        HkAddReference(apArg2->m88);
    }
    apArg1->m88 = apArg2->m88;
    return apArg1;
}
}   // namespace f4m_141a662b0

// @f4 0x141a66340
// hkbProceduralBlenderGenerator::activate   hkbproceduralblendergenerator.cpp:37
namespace f4m_141a66350 {
struct Object;

struct Object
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
    virtual void vf14(void*);
};

void hkbProceduralBlenderGenerator_updateWeights(Object*, void*);

void hkbProceduralBlenderGenerator_activate(Object* apArg1, void* apArg2)
{
    apArg1->vf14(apArg2);
    hkbProceduralBlenderGenerator_updateWeights(apArg1, apArg2);
}
}   // namespace f4m_141a66350

// @f4 0x141a66380
// hkbProceduralBlenderGenerator::getMaxNumChildren   hkbproceduralblendergenerator.cpp:45
namespace f4m_141a66390 {
struct Vtable_141a66390 {
    void* pad0[30];
    void (*unkf0)(void* self);
};

struct Object_141a66390 {
    Vtable_141a66390* vtable;
};

int hkbProceduralBlenderGenerator_getMaxNumChildren(Object_141a66390* self, uint8_t flag) {
    if (flag & 1)
        return 1;
    return ((int (*)(void*))self->vtable->unkf0)(self);
}
}   // namespace f4m_141a66390

// @f4 0x141a663a0
// hkbProceduralBlenderGenerator::getChildren   hkbproceduralblendergenerator.cpp:57
#pragma push_macro("s_alloc")
namespace f4m_141a663b0 {
#define s_alloc hkContainerHeapAllocator_s_alloc
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo()
      : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false),
        m_stopped(false) {}
};
class hkbNode : public hkReferencedObject {
public:
  struct ChildrenInfo {
    hkArray<hkbNodeChildInfo> &m_childInfos;
  };
};
class hkbGenerator : public hkbNode {
  char m_generatorState[120];
};
class hkbBlenderGenerator;
class hkbProceduralBlenderGenerator : public hkbGenerator {
public:
  hkbBlenderGenerator *m_blender;
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
  virtual void vpadx();
  virtual void vpady();
  virtual void vpad0();
  virtual void vpad1();
  virtual void vpad2();
  virtual void vpad3();
  virtual void vpad4();
  virtual void vpad5();
  virtual void vpad6();
  virtual void vpad7();
  virtual void vpad8();
  virtual void vpad9();
  virtual void vpad10();
  virtual void vpad11();
  virtual void vpad12();
  virtual void vpad13();
  virtual void vpad14();
  virtual void vpad15();
  virtual void vpad16();
  virtual void vpad17();
  virtual void vpad18();
  virtual void vpad19();
  virtual void vpad20();
  virtual void vpad21();
  virtual void vpad22();
  virtual int getNumGenerators() const;
  virtual hkbGenerator *getGenerator(int generatorIdx) const;
};

// src: PC_PDB_2019 0x141a663b0
void hkbProceduralBlenderGenerator::getChildren(int flags, ChildrenInfo &childrenInfo) {
  if (flags & 1) {
    if (m_blender) {
      hkbNodeChildInfo &info = childrenInfo.m_childInfos.expandOne();
      info.m_node = (hkbNode *)m_blender;
      info.m_syncToParent = true;
    }
  } else if (m_blender) {
    hkbNodeChildInfo &info = childrenInfo.m_childInfos.expandOne();
    info.m_node = (hkbNode *)m_blender;
  } else {
    for (int i = 0; i < getNumGenerators(); i++) {
      hkbNodeChildInfo &info = childrenInfo.m_childInfos.expandOne();
      info.m_node = getGenerator(i);
    }
  }
}
}   // namespace f4m_141a663b0
#pragma pop_macro("s_alloc")

// @f4 0x141a66580
// hkbProceduralBlenderGenerator::isValid   hkbproceduralblendergenerator.cpp:86
namespace f4m_141a66590 {
// src: PC_PDB_2019 0x141a66590

class hkbCharacter;
class hkStringPtr;

// hkbProceduralBlenderGenerator, virtual function slot 13.
// Only the members this stub needs are declared here.
class hkbProceduralBlenderGenerator
{
public:
    virtual bool isValid(hkbCharacter const* character, hkStringPtr& errorString) const;
};

bool hkbProceduralBlenderGenerator::isValid(hkbCharacter const* character, hkStringPtr& errorString) const
{
    return true;
}
}   // namespace f4m_141a66590

// @f4 0x141a66590
// hkbProceduralBlenderGenerator::precompute   hkbproceduralblendergenerator.cpp:92
namespace f4m_141a665a0 {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);
extern void hkStringPtr_ctor(uint64_t);
extern void hkStringPtr_dtor(uint64_t);
extern void hkbProceduralBlenderGenerator_createBlender(uint64_t, uint64_t);

void hkbProceduralBlenderGenerator_precompute(int64_t *argument1,uint64_t argument2)
{
  char value1;
  uint8_t buffer8 [8];

  hkStringPtr_ctor((uint64_t)(buffer8));
  value1 = (char)(((Callback3R)(*(uint64_t *)(*argument1 + 0x68)))((uint64_t)(argument1), (uint64_t)(0), (uint64_t)(buffer8)));
  if (value1 != '\0') {
    hkbProceduralBlenderGenerator_createBlender((uint64_t)(argument1), (uint64_t)(argument2));
  }
  hkStringPtr_dtor((uint64_t)(buffer8));
  return;
}
}   // namespace f4m_141a665a0

// @f4 0x141a665f0
// hkbProceduralBlenderGenerator::generate   hkbproceduralblendergenerator.cpp:101
namespace f4m_141a66600 {
struct Obj_141a66600 {
    uint8_t unk00[0x88];
    void* field88;              
};

struct Inner_141a66600 {
    uint8_t unk00[0x30];
    void** field30;             
    uint8_t unk38[0x78 - 0x38];
    void* field78;              
};

struct Inner78_141a66600 {
    uint8_t unk00[0x20];
    void* field20;              
};

struct Inner20_141a66600 {
    uint8_t unk00[0x30];
    uint32_t field30;           
    uint8_t unk34[0x38 - 0x34];
    void* field38;              
};

struct Inner30_141a66600 {
    void* field00;              
};

struct Inner00_141a66600 {
    uint8_t unk00[0x14];
    int16_t field14;            
};

extern void hkbGeneratorOutputUtils_copyGeneratorOutput(void* dst, void* src);
extern void hkbReferencePoseGeneratorUtils_generateInternal(void* a, void* b, uint32_t c);

void hkbProceduralBlenderGenerator_generate(Obj_141a66600* self, void** a, void** b, void* c)
{
    if (self->field88 != 0)
    {
        void* src = *b;
        if (c == src)
            return;
        hkbGeneratorOutputUtils_copyGeneratorOutput(src, c);
        return;
    }

    Inner_141a66600* inner = (Inner_141a66600*)*a;
    Inner78_141a66600* i78 = (Inner78_141a66600*)inner->field78;
    Inner20_141a66600* i20 = (Inner20_141a66600*)i78->field20;
    Inner30_141a66600* i30 = (Inner30_141a66600*)inner->field30;
    Inner00_141a66600* i00 = (Inner00_141a66600*)i30->field00;
    void* p = (uint8_t*)i00 + i00->field14;
    hkbReferencePoseGeneratorUtils_generateInternal(p, i20->field38, i20->field30);
}
}   // namespace f4m_141a66600

// @f4 0x141a66640
// hkbProceduralBlenderGenerator::canRecycleOutput   hkbproceduralblendergenerator.cpp:118
namespace f4m_141a66650 {
// hkbProceduralBlenderGenerator, virtual function slot 24: this generator's
// output is always safe to recycle.
struct hkbProceduralBlenderGenerator {
    virtual bool canRecycleOutput() const;
};

// src: PC_PDB_2019 0x141a66650
bool hkbProceduralBlenderGenerator::canRecycleOutput() const {
    return true;
}
}   // namespace f4m_141a66650

// @f4 0x141a66650
// hkbProceduralBlenderGenerator::updateSync   hkbproceduralblendergenerator.cpp:123
namespace f4m_141a66660 {
// src: PC_PDB_2019 0x141a66660

namespace hkString {
void memCpy(void* destination, const void* value, int count);
}

struct hkbGeneratorSyncInfo {
    char m_pad00[0x80];
    void* m_data80;
    unsigned int m_value88;
    char m_value8c;
    char m_value8d;
    char m_value8e;
    char m_value8f;
    char m_pad90[0x10];
    int m_valuea0;
    unsigned int m_valuea4;
    hkbGeneratorSyncInfo() throw();
};

class hkbNode {
public:
    char m_pad00[0x78];
    hkbGeneratorSyncInfo* m_syncInfo;
};

class hkbBlenderGenerator : public hkbNode {
};

class hkbBehaviorGraph {
public:
    hkbNode* getNodeClone(hkbNode* node) const;
};

class hkbCharacter {
public:
    char m_pad00[0x80];
    hkbBehaviorGraph* m_rootBehavior;
};

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    char m_pad10[0x50];
};

class hkbProceduralBlenderGenerator {
public:
    virtual void updateSync(hkbContext const& context);
    char m_pad08[0x70];
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad80[8];
    hkbBlenderGenerator* m_blender;
};

typedef void (*MemSetFn)(void*, const void*, int);

void hkbProceduralBlenderGenerator::updateSync(hkbContext const& context)
{
    if (m_blender != 0) {
        hkbBehaviorGraph* behaviorGraph = context.m_rootBehavior;
        if (behaviorGraph == 0)
            behaviorGraph = context.m_character->m_rootBehavior;
        hkbNode* node = behaviorGraph->getNodeClone(m_blender);
        hkbGeneratorSyncInfo* source = node->m_syncInfo;
        struct Sync { hkbGeneratorSyncInfo* p; } sync = { m_syncInfo };
        if (sync.p == 0) {
            void* memory = hkMemoryRouter::getInstance().heap().blockAlloc(0xa8);
            sync.p = memory ? new (memory) hkbGeneratorSyncInfo() : 0;
            m_syncInfo = sync.p;
        }
        hkbGeneratorSyncInfo* info = m_syncInfo;
        ((MemSetFn)&hkString::memCpy)(info, source, sizeof(hkbGeneratorSyncInfo));
        info->m_value8e = 0;
    } else {
        if (m_syncInfo == 0) {
            void* memory = hkMemoryRouter::getInstance().heap().blockAlloc(0xa8);
            m_syncInfo = memory ? new (memory) hkbGeneratorSyncInfo() : 0;
        }
        hkbGeneratorSyncInfo* info = m_syncInfo;
        info->m_value8c = 0;
        info->m_data80 = 0;
        info->m_value88 = 0x3f800000;
        info->m_valuea4 = 0x3f800000;
        info->m_valuea0 = 0xbf800000;
    }
}
}   // namespace f4m_141a66660

// @f4 0x141a66770
// hkbProceduralBlenderGenerator::preUpdate   hkbproceduralblendergenerator.cpp:138
namespace f4m_141a66780 {
void hkbProceduralBlenderGenerator_updateWeights();

void hkbProceduralBlenderGenerator_preUpdate(void)
{
    hkbProceduralBlenderGenerator_updateWeights();
    return;
}
}   // namespace f4m_141a66780

// @f4 0x141a66780
// hkbProceduralBlenderGenerator::cleanup   hkbproceduralblendergenerator.cpp:143
namespace f4m_141a66790 {
void hkbProceduralBlenderGenerator_destroyBlender();

void hkbProceduralBlenderGenerator_cleanup(void)
{
    hkbProceduralBlenderGenerator_destroyBlender();
    return;
}
}   // namespace f4m_141a66790

// @f4 0x141a66790
// hkbProceduralBlenderGenerator::getBlender   hkbproceduralblendergenerator.cpp:148
namespace f4m_141a667a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
};


void* hkbProceduralBlenderGenerator_getBlender(Object* apArg1)
{
    return apArg1->m88;
}
}   // namespace f4m_141a667a0

// @f4 0x141a667a0
// hkbProceduralBlenderGenerator::setBlender   hkbproceduralblendergenerator.cpp:153
namespace f4m_141a667b0 {
struct Object;

struct Object
{
    uint8_t pad0[136];
    void* m88; // +0x88
};



struct HkReferencedObject
{
    virtual void vf0() throw();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* __restrict word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((0xffff & newVal) == 0)
        {
            o->vf3();
        }
    }
}

void hkbProceduralBlenderGenerator_setBlender(Object* apArg1, void* apArg2)
{
    if (0 != apArg2)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m88 != 0)
    {
        HkRemoveReference(apArg1->m88);
    }
    apArg1->m88 = apArg2;
}
}   // namespace f4m_141a667b0

// @f4 0x141a66b20
// hkbProceduralBlenderGenerator::destroyBlender   hkbproceduralblendergenerator.cpp:194
namespace f4m_141a66b30 {
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class __declspec(novtable) hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable long m_refCountWord;
        struct { uint16_t m_referenceCount; uint16_t m_memSizeAndFlags; };
    };
};
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};
class hkbProceduralBlender : public hkReferencedObject {};
class hkbProceduralBlenderGenerator {
private:
    void destroyBlender();
public:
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
    uint64_t unk80;
    hkbProceduralBlender* m_blender;   // 88
};

// src: PC_PDB_2019 0x141a66b30
void hkbProceduralBlenderGenerator::destroyBlender() {
    if (m_blender)
        m_blender->removeReference();
    m_blender = 0;
}
}   // namespace f4m_141a66b30

// @f4 0x141a66d80
// hkRefPtr<hkbBlenderGenerator>::~hkRefPtr<hkbBlenderGenerator>   hkrefptr.inl:61
namespace f4m_141a66d90 {
// src: reasoned - Havok-style reference counted object (count in the low half of +8,
// memory size in the high half; size 0 = not heap owned, never released).
class hkReferencedObject
{
public:
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void deleteThisReferencedObject();  // 18

	union
	{
		uint32_t memSizeAndRefCount;  // 08
		struct
		{
			uint16_t referenceCount;  // 08
			uint16_t memSize;         // 0A
		};
	};

	void removeReference()
	{
		if (memSize != 0) {
			uint32_t oldValue;
			uint32_t newValue;
			do {
				oldValue = memSizeAndRefCount;
				newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
			} while ((uint32_t)_InterlockedCompareExchange((long*)&memSizeAndRefCount, newValue, oldValue) != oldValue);
			if ((uint16_t)newValue == 0)
				deleteThisReferencedObject();
		}
	}
};

class hkbBlenderGenerator : public hkReferencedObject
{
};

template <class T> class hkRefPtr
{
public:
	~hkRefPtr();
	T* m_pntr;
};

// src: PC_PDB_2019 0x141a66d90
template <>
hkRefPtr<hkbBlenderGenerator>::~hkRefPtr()
{
	if (m_pntr)
		m_pntr->removeReference();
	m_pntr = 0;
}
}   // namespace f4m_141a66d90

// @f4 0x141a66de0
// hkbProceduralBlenderGenerator::operator delete   hkbproceduralblendergenerator.h:20
namespace f4m_141a66df0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbProceduralBlenderGenerator_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a66df0

// @f4 0x141a66e30
// hkRefPtr<hkbBlenderGenerator>::operator=   hkrefptr.inl:109
namespace f4m_141a66e40 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141a66e40 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141a66e40
template <>
void hkRefPtr<Obj_141a66e40>::operator=(Obj_141a66e40* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141a66e40

// @f4 0x141a66ee0
// hkbProceduralBlenderGenerator::`scalar deleting destructor'
namespace f4m_141a66ef0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbProceduralBlenderGenerator_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141a66ef0(hkObj* self, uint32_t flags) {
    hkbProceduralBlenderGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a66ef0

// @f4 0x141a66f40
// hkArrayBase<hkbNodeChildInfo>::_expandOne   hkarray.inl:361
namespace f4m_141a66f50 {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // src: PC_PDB_2019 0x141a66f50
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbNode;
class hkbNodeInfo;

struct hkbNodeChildInfo
{
    hkbNodeChildInfo() : m_node(0), m_nodeInfo(0), m_weight(0) {}

    hkbNode*     m_node;
    hkbNodeInfo* m_nodeInfo;
    int          m_weight;
};

template hkbNodeChildInfo& hkArrayBase<hkbNodeChildInfo>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace f4m_141a66f50

// @f4 0x141a66fb0
// hkArray<hkbNodeChildInfo,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141a66fc0 {
class hkBool
{
public:
    hkBool() : m_bool(0) {}

private:
    char m_bool;
};

class hkbNode;

struct hkbNodeChildInfo
{
    hkbNodeChildInfo() : m_node(0), m_nodeClone(0) {}

    hkbNode* m_node;
    hkbNode* m_nodeClone;
    hkBool m_ignoreEvents;
    hkBool m_reset;
    hkBool m_syncToParent;
    hkBool m_stopped;
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141a66fc0
template <>
hkbNodeChildInfo& hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkbNodeChildInfo));
    new (m_data + m_size) hkbNodeChildInfo;
    return m_data[m_size++];
}
}   // namespace f4m_141a66fc0

// @f4 0x141a67020
// hkRefPtr<hkbBlenderGenerator>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141a67030 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_141a67030 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141a67030
template <>
void hkRefPtr<Obj_141a67030>::setAndDontIncrementRefCount(Obj_141a67030* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141a67030
