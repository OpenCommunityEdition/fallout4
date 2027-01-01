#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stddef.h>
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141f5e630
// BSBoneSwitchGenerator::BSBoneSwitchGenerator   bsboneswitchgenerator.cpp:31
namespace f4m_141f5e640 {
class hkbNode_FUN_1418bb520 {
public:
    explicit hkbNode_FUN_1418bb520(int nodeType) throw();
    virtual void Update();
protected:
    unsigned char nodeState[0x28];
    uint64_t flags;                 // 0x30
    unsigned char nodeTail[0x18];
};

class GeneratorState_FUN_141872490 {
public:
    GeneratorState_FUN_141872490() throw();
private:
    unsigned char state[0x28];
};

// src: RTTI.
class hkbGenerator : public hkbNode_FUN_1418bb520 {
protected:
    explicit hkbGenerator(int nodeType) throw() : hkbNode_FUN_1418bb520(nodeType), output(0) {}
private:
    GeneratorState_FUN_141872490 generatorState;
    void* output;
    unsigned char generatorPadding[0x10];
};

struct BoneArray_141f5e640 {
    BoneArray_141f5e640() throw() : data(0), size(0), capacityFlags(0x80000000u) {}
    void* data;
    uint32_t size;
    uint32_t capacityFlags;
};

// src: RTTI.
class BSBoneSwitchGenerator : public hkbGenerator {
public:
    BSBoneSwitchGenerator();
private:
    void* defaultGenerator;
    BoneArray_141f5e640 children;
};

BSBoneSwitchGenerator::BSBoneSwitchGenerator()
    : hkbGenerator(0x11), defaultGenerator(0)
{
    flags |= 1;
}
}   // namespace f4m_141f5e640

// @f4 0x141f5e6a0
// BSBoneSwitchGenerator::BSBoneSwitchGenerator   bsboneswitchgenerator.cpp:39
namespace f4m_141f5e6b0 {
struct hkbGeneratorPartitionInfo
{
    uint8_t data[0x30];
};

struct hkbGenerator
{
    const void** vtable;
    uint8_t data[0x4f];
    uint8_t flags;
};

struct BSBoneSwitchGenerator : hkbGenerator
{
    uint8_t data90[0x10];
    hkbGeneratorPartitionInfo partitionInfo;
    uint8_t data80[0x10];
    hkbGenerator* m_pDefaultGenerator;
    uint8_t children[0x18];

    BSBoneSwitchGenerator(hkFinishLoadedObjectFlag aFlag);
};

extern const void* DAT_142dc2218[];
extern const void* DAT_142ea3e28[];

void hkbNode_ctor(hkbGenerator* obj, hkFinishLoadedObjectFlag aFlag);
void hkbGeneratorPartitionInfo_ctor(hkbGeneratorPartitionInfo* obj);

// src: PC_PDB_2019 0x141f5e6b0
BSBoneSwitchGenerator::BSBoneSwitchGenerator(hkFinishLoadedObjectFlag aFlag)
{
    hkbNode_ctor(this, aFlag);
    this->vtable = DAT_142dc2218;
    hkbGeneratorPartitionInfo_ctor(reinterpret_cast<hkbGeneratorPartitionInfo*>(reinterpret_cast<uint8_t*>(this) + 0x50));
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(this) + 0x30) |= 1;
    bool finishing = aFlag.m_finishing != 0;
    this->vtable = DAT_142ea3e28;
    if (finishing)
        reinterpret_cast<uint8_t*>(this)[0x43] = 0x11;
}
}   // namespace f4m_141f5e6b0

// @f4 0x141f5e850
// BSBoneSwitchGenerator::collectBindables   bsboneswitchgenerator.cpp:89
namespace f4m_141f5e860 {
class BSBoneSwitchGenerator;

// src: reasoned. The node visitor handed down the behavior graph; vtable slot 0 visits one node.
class NodeVisitor {
public:
    virtual void Visit(BSBoneSwitchGenerator* node);
};

// src: reasoned. A child generator; vtable slot 4 passes a visitor through it.
class ChildGenerator {
public:
    virtual ~ChildGenerator();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Accept(NodeVisitor& visitor);
};

// src: RTTI (.?AVBSBoneSwitchGenerator@@); fields from this function
class BSBoneSwitchGenerator {
public:
    virtual ~BSBoneSwitchGenerator();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    ChildGenerator** children;  // 98 (array storage)
    int32_t childCount;         // A0
};

// src: RTTI (slot 4 of BSBoneSwitchGenerator's vtable) and a reasoned name. Visits the generator, then passes the
// visitor through each of its child generators.
void Accept(BSBoneSwitchGenerator* generator, NodeVisitor& visitor)
{
    visitor.Visit(generator);
    int64_t count = generator->childCount;
    for (int64_t i = 0; i < count; ++i) {
        generator->children[i]->Accept(visitor);
    }
}
}   // namespace f4m_141f5e860

// @f4 0x141f5e8d0
// BSBoneSwitchGenerator::activate   bsboneswitchgenerator.cpp:104
namespace f4m_141f5e8e0 {
struct Local8;
class Object;
struct Arg1;

struct Local8
{
	char pad00[0x8];
};

class Object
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
	virtual void V13(unsigned __int64, void*);
};

struct Arg1
{
	unsigned __int64 u0;
};

void hkStringPtr_ctor(void*);
void hkStringPtr_dtor(void*);

void BSBoneSwitchGenerator_activate(Object* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	hkStringPtr_ctor(&kLocal8);
	apThis->V13(apArg1->u0, &kLocal8);
	hkStringPtr_dtor(&kLocal8);
}
}   // namespace f4m_141f5e8e0

// @f4 0x141f5e920
// BSBoneSwitchGenerator::getMaxNumChildren   bsboneswitchgenerator.cpp:112
namespace f4m_141f5e930 {
class BSBoneSwitchGenerator;

// src: RTTI (slot 11 of BSBoneSwitchGenerator's vtable); the function's name is not known. Returns the child count at
// +0xA0, plus one when the default generator (+0x90) is set.
int BSBoneSwitchGenerator_getMaxNumChildren(BSBoneSwitchGenerator* object)
{
    const char* bytes = reinterpret_cast<const char*>(object);
    return (*reinterpret_cast<void* const*>(bytes + 0x90) != 0) + *reinterpret_cast<const int*>(bytes + 0xA0);
}
}   // namespace f4m_141f5e930

// @f4 0x141f5e940
// BSBoneSwitchGenerator::getChildren   bsboneswitchgenerator.cpp:119
namespace f4m_141f5e950 {
struct hkbVariableBindingSet;
class hkbBindable : public hkReferencedObject {
  hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
  hkArray<hkbBindable *> m_cachedBindables;
  hkBool m_areBindablesCached, m_hasEnableChanged;
};
struct hkbNodeInfo;
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo() : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false), m_stopped(false) {}
};
class hkbNode : public hkbBindable {
public:
  hkUint64 m_userData;
  hkStringPtr m_name;
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
  hkbNodeInfo *m_nodeInfo;
  struct ChildrenInfo {
    hkArray<hkbNodeChildInfo> &m_childInfos;
  };
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual int getMaxNumChildren(int flags);
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
};
struct hkbGeneratorPartitionInfo {
  hkUint32 m_boneMask[8], m_partitionMask;
  hkInt16 m_numBones, m_numMaxPartitions;
};
struct hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
public:
  hkbGeneratorPartitionInfo m_partitionInfo;
  hkbGeneratorSyncInfo *m_syncInfo;
  char m_pad[4];
};
struct hkbBoneWeightArray;
struct BSBoneSwitchGeneratorBoneData : hkbBindable {
  hkbGenerator *m_pGenerator;
  hkRefPtr<hkbBoneWeightArray> m_spBoneWeight;
};
class BSBoneSwitchGenerator : public hkbGenerator {
  unsigned char unknown88[8];
  hkbGenerator *m_pDefaultGenerator;
  hkArray<BSBoneSwitchGeneratorBoneData *> m_ChildrenA;

public:
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
};

// src: PC_PDB_2019 0x141f5e950
void BSBoneSwitchGenerator::getChildren(int flags, ChildrenInfo &childrenInfo) {
  int numChildren = getMaxNumChildren(flags);
  childrenInfo.m_childInfos.setSize(numChildren);
  int index = 0;
  if (m_pDefaultGenerator) {
    hkbNodeChildInfo &info = childrenInfo.m_childInfos[index];
    info.m_node = m_pDefaultGenerator;
    info.m_syncToParent = false;
    ++index;
  }
  const long long n = m_ChildrenA.getSize();
  for (long long i = 0; i < n; ++i) {
    hkbNodeChildInfo &info = childrenInfo.m_childInfos[index];
    info.m_node = m_ChildrenA.begin()[i]->m_pGenerator;
    info.m_syncToParent = false;
    ++index;
  }
}
}   // namespace f4m_141f5e950

// @f4 0x141f5ed00
// BSBoneSwitchGenerator::cloneNode   bsboneswitchgenerator.cpp:191
namespace f4m_141f5ed10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread's memory router

struct Allocator_141f5ed10 {
    virtual void Unused0();
    virtual void* BlockAlloc(int size);
};

struct BSBoneSwitchGenerator_141f5ed10;

void* BSBoneSwitchGenerator_ctor(void* memory, const BSBoneSwitchGenerator_141f5ed10* source);

// src: RTTI (slot 15 of BSBoneSwitchGenerator's vtable); the function's name is not known. Clones the generator: a
// 0xB0-byte block from the thread's heap, copy-constructed with BSBoneSwitchGenerator_ctor (null when out of memory).
void* BSBoneSwitchGenerator_cloneNode(const BSBoneSwitchGenerator_141f5ed10* object)
{
    char* router = static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void* memory = (*reinterpret_cast<Allocator_141f5ed10**>(router + 0x58))->BlockAlloc(0xB0);
    if (memory) {
        return BSBoneSwitchGenerator_ctor(memory, object);
    }
    return 0;
}
}   // namespace f4m_141f5ed10

// @f4 0x141f5ed50
// BSBoneSwitchGenerator::generate   bsboneswitchgenerator.cpp:204
namespace f4m_141f5ed60 {
struct Arg2;

struct Arg2
{
	unsigned __int64 u0;
};

void hkbGeneratorOutputUtils_copyGeneratorOutput(unsigned __int64, unsigned __int64);
void BSBoneSwitchGeneratorUtils_generateInternal(unsigned __int64, Arg2*, unsigned __int64);

void BSBoneSwitchGenerator_generate(unsigned __int64 auiArg0, void*, Arg2* apArg2, unsigned __int64 auiArg3)
{
	hkbGeneratorOutputUtils_copyGeneratorOutput(apArg2->u0, auiArg3);
	BSBoneSwitchGeneratorUtils_generateInternal(auiArg0, apArg2, auiArg3);
}
}   // namespace f4m_141f5ed60

// @f4 0x141f5eda0
// BSBoneSwitchGenerator::canRecycleOutput   bsboneswitchgenerator.cpp:213
namespace f4m_141f5edb0 {
class BSBoneSwitchGenerator;

bool BSBoneSwitchGenerator_canRecycleOutput(const BSBoneSwitchGenerator*)
{
    return false;
}
}   // namespace f4m_141f5edb0

// @f4 0x141f5edb0
// BSBoneSwitchGenerator::updateSync   bsboneswitchgenerator.cpp:219
namespace f4m_141f5edc0 {
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern void* hkbBehaviorGraph_getNodeClone(void* graph, void* generator);
extern void* hkbGeneratorSyncInfo_ctor(void* info);
extern void hkString_memCpy(void* destination, const void* source, size_t size);
struct GeneratorSyncContext { void* character; void* rootBehavior; };
// src: reasoned name; copies a selected generator's sync state and clears its mirrored flag.
void UpdateBoneSwitchGeneratorSync(void* generator, const GeneratorSyncContext* context)
{
    void* root = context->rootBehavior;
    void* graph;
    if (root)
        graph = root;
    else
        graph = *reinterpret_cast<void**>(static_cast<char*>(context->character) + 0x80);
    if (graph) {
        if (!root)
            root = *reinterpret_cast<void**>(static_cast<char*>(context->character) + 0x80);
        char* state = static_cast<char*>(generator);
        void* clone = hkbBehaviorGraph_getNodeClone(root, *reinterpret_cast<void**>(state + 0x90));
        const void* source = *reinterpret_cast<void**>(static_cast<char*>(clone) + 0x78);
        if (!*reinterpret_cast<void**>(state + 0x78)) {
            void* router = TlsGetValue(hkMemoryRouter_s_memoryRouter);
            void* allocator = *reinterpret_cast<void**>(static_cast<char*>(router) + 0x58);
            typedef void* (*Allocate)(void*, size_t);
            void* info = ((Allocate)(*static_cast<void***>(allocator))[1])(allocator, 0xa8);
            if (info)
                info = hkbGeneratorSyncInfo_ctor(info);
            *reinterpret_cast<void**>(state + 0x78) = info;
        }
        void* info = *reinterpret_cast<void**>(state + 0x78);
        hkString_memCpy(info, source, 0xa8);
        *(static_cast<char*>(info) + 0x8e) = 0;
    }
}
}   // namespace f4m_141f5edc0

// @f4 0x141f5f0c0
// BSBoneSwitchGenerator::operator new   bsboneswitchgenerator.h:30
namespace f4m_141f5f0d0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSBoneSwitchGenerator_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f5f0d0

// @f4 0x141f5f0f0
// BSBoneSwitchGeneratorBoneData::operator new   bsboneswitchgeneratorbonedata.h:31
namespace f4m_141f5f100 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSBoneSwitchGeneratorBoneData_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f5f100

// @f4 0x141f5f120
// BSBoneSwitchGenerator::operator delete   bsboneswitchgenerator.h:30
namespace f4m_141f5f130 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSBoneSwitchGenerator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f5f130

// @f4 0x141f5f180
// BSBoneSwitchGenerator::`scalar deleting destructor'
namespace f4m_141f5f190 {
// BSBoneSwitchGenerator_scalar_deleting_destructor: BSBoneSwitchGenerator, virtual function slot 0 (the deleting destructor).
// Runs the destructor body, then frees the object to the thread's Havok heap, using the stored
// allocation size unless it is the 0xffff marker (then the class size, 0xb0).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class HavokHeap
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void BlockFree(void* a_block, int a_bytes);
};

struct HavokMemoryRouter
{
    unsigned char pad00[0x58];
    HavokHeap* heap;
};

class BSBoneSwitchGenerator
{
public:
    virtual void Unk_00();

    BSBoneSwitchGenerator* BSBoneSwitchGenerator_scalar_deleting_destructor(unsigned int a_flags);
    void BSBoneSwitchGenerator_dtor();

    uint16_t pad08;
    uint16_t memSizeAndFlags;
};

BSBoneSwitchGenerator* BSBoneSwitchGenerator::BSBoneSwitchGenerator_scalar_deleting_destructor(unsigned int a_flags)
{
    BSBoneSwitchGenerator_dtor();
    if (a_flags & 1) {
        int size = 0xb0;
        if (memSizeAndFlags != 0xffff) {
            size = memSizeAndFlags;
        }
        static_cast<HavokMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->BlockFree(this, size);
    }
    return this;
}
}   // namespace f4m_141f5f190
