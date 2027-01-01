#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"


// 1.10.163: 0x14041dcf0
namespace f4m_14041dcf0 {
struct Condition;

struct ConditionSet {
    uint8_t conditionState[0x128];
    Condition** entries;
    uint16_t capacity;
    uint16_t count;
};

struct ConditionVisit {
    bool* matched;
    const uint8_t* mode;
};

extern bool FUN_1404163c0(Condition* condition, uint8_t mode);

uint32_t FUN_14041dcf0(const ConditionSet* conditions, const ConditionVisit* visit) {
    uint32_t index = 0;
    uint32_t status = 1;
    do {
        if (index >= conditions->count)
            break;
        Condition* condition = conditions->entries[index];
        if (condition) {
            *visit->matched = FUN_1404163c0(condition, *visit->mode);
            status = *visit->matched ? 0 : 1;
        }
        ++index;
    } while (status == 1);
    return status;
}
}   // namespace f4m_14041dcf0

// 1.10.163: 0x14041dd70
namespace f4m_14041dd70 {
// Walks a node's children, forwarding a matching body-part node to the task
// queue and refreshing the actor's AI process with the remaining node tree.
// src: PC_PDB_2019 0x14041dd70

class NiAVObject;
class NiNode;
class AIProcess;
class BGSBodyPartData;
class Actor;
class TaskQueueInterface;

extern void* DAT_1458d5010;
extern TaskQueueInterface* DAT_145ac64f0;

class NiAVObject {
public:
    virtual void* FirstVirtual() = 0;
    virtual void* SecondVirtual() = 0;
    virtual void* ThirdVirtual() = 0;
    virtual void* FourthVirtual() = 0;
    virtual void* GetMatchingNode() = 0;

    void* m_unused;
    void* m_typeTag;
};

class NiNode {
public:
    char m_padding[0x128];
    NiAVObject** m_children;
    char m_padding2[2];
    uint16_t m_childCount;
};

class BGSBodyPartData {};
class AIProcess {};

class Actor {
public:
    char m_padding[0x300];
    AIProcess* m_process;
};

class TaskQueueInterface {};

void FUN_140d58ae0(TaskQueueInterface* queue, NiAVObject* node);
BGSBodyPartData* FUN_140d6fdc0(Actor* actor);
void FUN_140e783c0(AIProcess* process, NiNode* node, BGSBodyPartData* parts);

struct Functor {
    Actor** m_actor;
    NiNode** m_node;
};

int FUN_14041dd70(const NiNode* node, const Functor& functor) {
    int result = 1;
    unsigned int i = 0;
    while (result == 1) {
        unsigned int count = node->m_childCount;
        if (i >= count)
            break;
        NiAVObject* child = node->m_children[i];
        if (child) {
            if (child->GetMatchingNode() && child->m_typeTag == DAT_1458d5010) {
                FUN_140d58ae0(DAT_145ac64f0, child);
                Actor* actor = *functor.m_actor;
                if (actor) {
                    AIProcess* process = actor->m_process;
                    if (process) {
                        FUN_140e783c0(process, *functor.m_node, FUN_140d6fdc0(actor));
                    }
                }
                result = 0;
            } else {
                result = 1;
            }
        }
        ++i;
    }
    return result;
}
}   // namespace f4m_14041dd70

// 1.10.163: 0x14041de40
namespace f4m_14041de40 {
struct Node_14041de40 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void* unk40() = 0;
};

struct Info_14041de40 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t flags;
    uint8_t byteValue;
};

struct BigObject_14041de40 {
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
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t flags108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    void* expected2e0;
};

struct Self_14041de40 {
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
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    Node_14041de40** nodes;
    uint16_t unk130;
    uint16_t count;
};

struct Context_14041de40 {
    uint8_t* value;
    BigObject_14041de40** target;
    void* lookupContext;
    BigObject_14041de40** flagTarget;
};

extern char DAT_146542bd8;
extern void* DAT_145ac64f0;

Info_14041de40* FUN_141b97a10(Node_14041de40* node, const char* name);
void* FUN_14003ca20(uint32_t flags, const uint8_t* data, uint8_t value);
void* FUN_140411410(void* context, uint64_t* out);
void FUN_140d58c80(void* manager, void* item, Node_14041de40* node, bool flag);

int FUN_14041de40(Self_14041de40* self, Context_14041de40* context)
{
    int result = 1;
    uint32_t index = 0;
    for (; result == 1; ++index)
    {
        if (index >= self->count)
            break;
        Node_14041de40* node = self->nodes[index];
        if (node == 0)
            continue;
        result = 1;
        if (node->unk40() == 0)
            continue;
        Info_14041de40* info = FUN_141b97a10(node, &DAT_146542bd8);
        if (info == 0)
            continue;
        uint32_t flags = info->flags;
        if (flags == 0)
            continue;
        uint8_t* valuePtr = context->value;
        uint8_t value = *valuePtr;
        if (value != 0xff && info->byteValue != value)
            continue;
        void* found = FUN_14003ca20(flags, valuePtr, value);
        if (found != context->target[0]->expected2e0)
            continue;
        void* manager = DAT_145ac64f0;
        uint64_t scratch;
        void* item = FUN_140411410(context->lookupContext, &scratch);
        FUN_140d58c80(manager, item, node, true);
        context->flagTarget[0]->flags108 &= 0xffffffffbfffffffULL;
        result = 0;
    }
    return result;
}
}   // namespace f4m_14041de40

// 1.10.163: 0x14041df40
namespace f4m_14041df40 {
typedef uint64_t code_t(...);

void FUN_141b9cd00(void*);

static bool HasNext(void* node, uint32_t index)
{
    return index < *(uint16_t*)((uint8_t*)node + 0x132) && node != 0;
}

int FUN_14041df40(void* node)
{
    uint32_t i = 0;
    while (HasNext(node, i))
    {
        void** children = *(void***)((uint8_t*)node + 0x128);
        void* child = children[i];
        if (child != 0)
        {
            void* step = (void*)((code_t**)*(void**)child)[8](child);
            if (step != 0)
            {
                uint64_t result = ((code_t**)*(void**)step)[0x1d8 / 8](step);
                if (result != 0)
                {
                    FUN_141b9cd00((void*)result);
                }
            }
        }
        ++i;
    }
    return 1;
}
}   // namespace f4m_14041df40

// 1.10.163: 0x14041dfb0
namespace f4m_14041dfb0 {
// Walks a list of entries in order: each entry present becomes the target's current object (with its count, at
// least 1, passed to the target's helper when it has one) and is handed to the context's step. The walk ends
// early when a step answers other than 1; returns the last answer, or 1.

typedef unsigned int uint32_t;

class Object;
class Context;

struct Entry
{
    uint32_t count;
    Object* object;
};

struct Helper
{
    unsigned char unknown000[0x20];
    uint32_t count;
};

struct Target
{
    void SetCurrent(Object* object, uint32_t count)
    {
        current = object;
        if (helper)
            helper->count = count < 1 ? 1 : count;
    }

    Object* current;
    Helper* helper;
};

uint32_t FUN_1404284d0(Context* context, Target* target);  // one step

struct StepArguments
{
    uint32_t Visit(Entry* entry) const
    {
        uint32_t result = 1;
        if (entry)
        {
            target->SetCurrent(entry->object, entry->count);
            result = FUN_1404284d0(context, target);
        }
        return result;
    }

    Target* target;
    Context* context;
};


class EntryList
{
public:
    uint32_t FUN_14041dfb0(const StepArguments& arguments);

    unsigned char unknown000[8];
    Entry** entries;
    uint32_t count;
};

uint32_t EntryList::FUN_14041dfb0(const StepArguments& arguments)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < count; ++index)
    {
        result = arguments.Visit(entries[index]);
        if (result != 1)
            index = count;
    }
    return result;
}
}   // namespace f4m_14041dfb0
