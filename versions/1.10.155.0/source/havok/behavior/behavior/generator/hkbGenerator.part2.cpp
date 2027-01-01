#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418a4de0
// hkbGenerator::~hkbGenerator   hkbgenerator.cpp:14
namespace f4m_1418a4df0 {
extern void* DAT_142dc2218[];
void hkbGenerator_discardSyncInfo(void* apThis);
void hkbNode_dtor(void* apThis);

void hkbGenerator_dtor(void** apThis)
{
	*apThis = DAT_142dc2218;
	hkbGenerator_discardSyncInfo(apThis);
	hkbNode_dtor(apThis);
}
}   // namespace f4m_1418a4df0

// @f4 0x1418a4e20
// hkbGenerator::updateSync   hkbgenerator.cpp:24
namespace f4m_1418a4e30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x78];
    Object4* m78; // +0x78
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct Object4
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
    int m88; // +0x88
    unsigned char m8c; // +0x8c
    uint8_t pad8d[0x13];
    unsigned int ma0; // +0xa0
    int ma4; // +0xa4
};

extern int hkMemoryRouter_s_memoryRouter;
void* hkbGeneratorSyncInfo_ctor(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkbGenerator_updateSync(Object* apArg1)
{
    if (apArg1->m78 == 0)
    {
        Object2* result = (Object2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* result2 = result->m58->vf1(0xa8);
        void* value4 = result2;
        if (result2 != 0)
        {
            void* result3 = hkbGeneratorSyncInfo_ctor(result2);
            value4 = result3;
        }
        apArg1->m78 = (Object4*)value4;
    }
    Object4* value5 = apArg1->m78;
    apArg1->m78->m8c = 0;
    value5->m80 = 0;
    value5->m88 = 0x3f800000;
    value5->ma4 = 0x3f800000;
    value5->ma0 = 0xbf800000;
    return value5;
}
}   // namespace f4m_1418a4e30

// @f4 0x1418a4eb0
// hkbGenerator::computePartitionInfo   hkbgenerator.cpp:29
namespace f4m_1418a4ec0 {
class hkaSkeleton;
class hkbGeneratorPartitionInfo {
public:
    hkbGeneratorPartitionInfo();
    void mergePartitionInfos(const hkaSkeleton &skeleton, const hkbGeneratorPartitionInfo &info);
    unsigned m_boneMask[8], m_partitionMask[1];
    short m_numBones, m_numMaxPartitions;
};
class hkbSetup {
public:
    char m_pad[0x20];
    hkaSkeleton *m_skeleton;
};
class hkbCharacter {
public:
    char m_pad[0x78];
    hkbSetup *m_setup;
};
class hkbContext {
public:
    hkbCharacter *m_character;
};
class hkbGenerator;
struct hkbNodeChildInfo {
    hkbGenerator *m_node;
    hkbGenerator *m_nodeClone;
    hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};
class hkbGenerator : public hkReferencedObject {
public:
    char m_pad[0x40];
    hkbGeneratorPartitionInfo m_partitionInfo;
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo> &activeChildren, const hkbContext &context);
};

// src: PC_PDB_2019 0x1418a4ec0
void hkbGenerator::computePartitionInfo(const hkArray<hkbNodeChildInfo> &activeChildren, const hkbContext &context) {
    int numChildren = activeChildren.getSize();
    if (numChildren == 0) {
        hkbGeneratorPartitionInfo info;
        m_partitionInfo = info;
    } else {
        m_partitionInfo = activeChildren[0].m_nodeClone->m_partitionInfo;
    }
    const hkaSkeleton *skeleton = context.m_character->m_setup->m_skeleton;
    for (int i = 1; i < numChildren; ++i) {
        m_partitionInfo.mergePartitionInfos(*skeleton, activeChildren[i].m_nodeClone->m_partitionInfo);
    }
}
}   // namespace f4m_1418a4ec0
