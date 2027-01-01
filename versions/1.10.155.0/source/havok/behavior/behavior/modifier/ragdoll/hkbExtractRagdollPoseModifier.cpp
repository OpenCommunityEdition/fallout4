#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>

// @f4 0x141ed4e50
// hkbExtractRagdollPoseModifier::hkbExtractRagdollPoseModifier   hkbextractragdollposemodifier.cpp:21
namespace f4m_141ed4e60 {
typedef short hkInt16;
class hkBool
{
public:
	hkBool() {}
	hkBool(bool b) : m_bool(static_cast<char>(b)) {}

	char m_bool;
};

enum hkbNodeType
{
	HKB_NODE_TYPE_EXTRACT_RAGDOLL_POSE_MODIFIER = 0x67
};

class __declspec(novtable) hkbNode
{
public:
	hkbNode(hkbNodeType nodeType);
	virtual ~hkbNode();

	unsigned char pad08[0x50 - 8];
};

class __declspec(novtable) hkbModifier : public hkbNode
{
public:
	hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}

	hkBool m_enable;
	unsigned char pad51[0x58 - 0x51];
};

class hkbExtractRagdollPoseModifier : public hkbModifier
{
public:
	hkbExtractRagdollPoseModifier();

	hkInt16 m_poseMatchingBone0;
	hkInt16 m_poseMatchingBone1;
	hkInt16 m_poseMatchingBone2;
	hkBool m_enableComputeWorldFromModel;
};

// src: PC_PDB_2019 0x141ed4e60
hkbExtractRagdollPoseModifier::hkbExtractRagdollPoseModifier() :
	hkbModifier(HKB_NODE_TYPE_EXTRACT_RAGDOLL_POSE_MODIFIER),
	m_poseMatchingBone0(-1),
	m_poseMatchingBone1(-1),
	m_poseMatchingBone2(-1),
	m_enableComputeWorldFromModel(false)
{
}
}   // namespace f4m_141ed4e60

// @f4 0x141ed4ea0
// hkbExtractRagdollPoseModifier::hkbExtractRagdollPoseModifier   hkbextractragdollposemodifier.cpp:30
namespace f4m_141ed4eb0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned short m58; // +0x58
    unsigned short m5a; // +0x5a
    unsigned short m5c; // +0x5c
    unsigned char m5e; // +0x5e
};

struct Object2
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned short m58; // +0x58
    unsigned short m5a; // +0x5a
    unsigned short m5c; // +0x5c
    unsigned char m5e; // +0x5e
};

extern unsigned char DAT_142def588[];
extern unsigned char DAT_142e9ebf8[];
void hkbNode_ctor(void*, void*);

void* hkbExtractRagdollPoseModifier_ctor(Object* apArg1, Object2* apArg2)
{
    hkbNode_ctor(apArg1, apArg2);
    apArg1->m0 = DAT_142def588;
    apArg1->m50 = apArg2->m50;
    apArg1->m0 = DAT_142e9ebf8;
    apArg1->m58 = apArg2->m58;
    apArg1->m5a = apArg2->m5a;
    apArg1->m5c = apArg2->m5c;
    apArg1->m5e = apArg2->m5e;
    return apArg1;
}
}   // namespace f4m_141ed4eb0

// @f4 0x141ed4f10
// hkbExtractRagdollPoseModifier::isValid   hkbextractragdollposemodifier.cpp:43
namespace f4m_141ed4f20 {
class hkbCharacter;
class hkbNodeInfo;

class hkbVariableBindingSet : public hkReferencedObject
{
public:
    struct Binding;
    const Binding* findBindingByMemberPath(const char* memberPath) const;
};

class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    hkUlong m_userData;
    hkStringPtr m_name;
    hkInt16 m_id;
    hkInt8 m_cloneState;
    hkInt8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbModifier : public hkbNode
{
public:
    hkBool m_enable;
    hkUint8 m_padModifier[3];
};

class hkbExtractRagdollPoseModifier : public hkbModifier
{
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    hkInt16 m_poseMatchingBone0;
    hkInt16 m_poseMatchingBone1;
    hkInt16 m_poseMatchingBone2;
    hkBool m_enableComputeWorldFromModel;
};

// src: PC_PDB_2019 0x141ed4f20
bool hkbExtractRagdollPoseModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    const hkbVariableBindingSet* bindingSet = m_variableBindingSet;
    if (m_enableComputeWorldFromModel || (bindingSet && bindingSet->findBindingByMemberPath("enableComputeWorldFromModel")))
    {
        const bool bone0Set = (m_poseMatchingBone0 >= 0) || (bindingSet && bindingSet->findBindingByMemberPath("poseMatchingBone0"));
        const bool bone1Set = (m_poseMatchingBone1 >= 0) || (bindingSet && bindingSet->findBindingByMemberPath("poseMatchingBone1"));
        const bool bone2Set = (m_poseMatchingBone2 >= 0) || (bindingSet && bindingSet->findBindingByMemberPath("poseMatchingBone2"));
        const int numBonesSet = int(bone0Set) + int(bone1Set) + int(bone2Set);
        if (numBonesSet > 0)
        {
            if (numBonesSet < 3)
            {
                errorString = "You must specify all three pose matching bones.";
                return false;
            }
            if ((m_poseMatchingBone0 != -1 && m_poseMatchingBone0 == m_poseMatchingBone1) ||
                (m_poseMatchingBone1 != -1 && m_poseMatchingBone1 == m_poseMatchingBone2) ||
                (m_poseMatchingBone2 != -1 && m_poseMatchingBone2 == m_poseMatchingBone0))
            {
                errorString = "Each pose matching bone must be unique.";
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_141ed4f20

// @f4 0x141ed5080
// hkbExtractRagdollPoseModifier::cloneNode   hkbextractragdollposemodifier.cpp:89
namespace f4m_141ed5090 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbExtractRagdollPoseModifier_ctor(uint64_t, uint64_t);

void hkbExtractRagdollPoseModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x60));
  if (value1 == 0) {
    return;
  }
  hkbExtractRagdollPoseModifier_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ed5090

// @f4 0x141ed50d0
// hkbExtractRagdollPoseModifier::modify   hkbextractragdollposemodifier.cpp:94
namespace f4m_141ed50e0 {
// src: PC_PDB_2019 0x141ed50e0
struct hkBool { char m_bool; operator bool() const { return m_bool != 0; } };

class hkbRagdollInterface
{
public:
    virtual ~hkbRagdollInterface();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual bool isRagdollActive() const; // slot 4 (+0x20)
};

class hkbContext;
class hkbGeneratorOutput;

class hkbRagdollDriver
{
public:
    char pad[0x70];
    hkbRagdollInterface* m_ragdollInterface; // +0x70
private:
    void extractRagdollPoseInternal(const hkbContext& context, hkbGeneratorOutput& inOut, float a, float b, bool c, bool d, int e, int f, int g);
    friend class hkbExtractRagdollPoseModifier;
};

class hkbCharacter
{
public:
    char pad[0x40];
    hkbRagdollDriver* m_ragdollDriver; // +0x40
};

class hkbContext
{
public:
    hkbCharacter* m_character;
};

class hkbModifier
{
public:
    virtual ~hkbModifier();
};

class hkbExtractRagdollPoseModifier : public hkbModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);
    char pad08[0x50];
    short m_poseMatchingBone0;              // +0x58
    short m_poseMatchingBone1;              // +0x5a
    short m_poseMatchingBone2;              // +0x5c
    hkBool m_enableComputeWorldFromModel;   // +0x5e
};

void hkbExtractRagdollPoseModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    hkbRagdollDriver* driver = context.m_character->m_ragdollDriver;
    if (driver && driver->m_ragdollInterface && driver->m_ragdollInterface->isRagdollActive())
    {
        driver->extractRagdollPoseInternal(context, inOut, 0.0f, 0.0f, false, m_enableComputeWorldFromModel,
                                           m_poseMatchingBone0, m_poseMatchingBone1, m_poseMatchingBone2);
    }
}
}   // namespace f4m_141ed50e0

// @f4 0x141ed5170
// hkbExtractRagdollPoseModifier::hkbExtractRagdollPoseModifier   hkbextractragdollposemodifier.cpp:35
namespace f4m_141ed5180 {
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbNode {
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();
    uint8_t m_data[0x3b];   // 08
    uint8_t m_type;         // 43
};
class __declspec(novtable) hkbModifier : public hkbNode {
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}
};
class hkbExtractRagdollPoseModifier : public hkbModifier {
public:
    enum { HKB_NODE_TYPE_EXTRACT_RAGDOLL_POSE_MODIFIER = 0x67 };
    hkbExtractRagdollPoseModifier(hkFinishLoadedObjectFlag flag);
    virtual ~hkbExtractRagdollPoseModifier();
};

// src: PC_PDB_2019 0x141ed5180
hkbExtractRagdollPoseModifier::hkbExtractRagdollPoseModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag) {
    if (flag.m_finishing)
        m_type = HKB_NODE_TYPE_EXTRACT_RAGDOLL_POSE_MODIFIER;
}
}   // namespace f4m_141ed5180

// @f4 0x141ed51b0
// hkbExtractRagdollPoseModifier::operator new   hkbextractragdollposemodifier.h:22
namespace f4m_141ed51c0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbExtractRagdollPoseModifier_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ed51c0

// @f4 0x141ed51e0
// hkbExtractRagdollPoseModifier::operator delete   hkbextractragdollposemodifier.h:22
namespace f4m_141ed51f0 {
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

void hkbExtractRagdollPoseModifier_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ed51f0

// @f4 0x141ed5230
// hkbExtractRagdollPoseModifier::`scalar deleting destructor'
namespace f4m_141ed5240 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbNode_dtor(void* self);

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

hkObj* target_141ed5240(hkObj* self, uint32_t flags) {
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ed5240

// @f4 0x141ed5290
// hkbRagdollDriver::extractRagdollPose   hkbragdolldriver.inl:55
namespace f4m_141ed52a0 {
class hkbContext;
class hkbGeneratorOutput;
class hkbRagdollDriver;

class hkbRagdollDriver
{
public:
    // src: PC_PDB_2019 0x141ed52a0
    void extractRagdollPose(const hkbContext&, hkbGeneratorOutput&, bool, int, int, int);
private:
    // src: PC_PDB_2019 0x141700e70
    void extractRagdollPoseInternal(const hkbContext&, hkbGeneratorOutput&, float, float, bool, bool, int, int, int);
};

// src: PC_PDB_2019 0x141ed52a0 (function name)
// src: PDB 1.10.155 (parameter names)
void hkbRagdollDriver::extractRagdollPose(const hkbContext& context, hkbGeneratorOutput& out, bool computeWorldFromModel, int poseMatchingBone0, int poseMatchingBone1, int poseMatchingBone2)
{
    extractRagdollPoseInternal(context, out, 0.0, 0.0, false, computeWorldFromModel, poseMatchingBone0, poseMatchingBone1, poseMatchingBone2);
}
}   // namespace f4m_141ed52a0
