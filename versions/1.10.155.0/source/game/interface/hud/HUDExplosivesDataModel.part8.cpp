#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"

// @f4 0x140a309b0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140a309c0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140a309c0

// @f4 0x140a30a10
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140a30a20 {
class AllTestItem;

// src: reasoned name. The test asked about each item (virtual slot 4).
class AllTestTesterS4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Test(AllTestItem* item);  // 04 (reasoned name)
};

// src: reasoned name. A visitor that ANDs the tester's answer for every item into a result flag.
struct AllTestVisitorS4 {
    bool* result;           // 00
    AllTestTesterS4* tester;  // 08
};

// src: reasoned name (one instance of a visitor template). ANDs the tester's answer for a non-null item into the
// result and asks for the next item.
uint32_t lambda_8070c6ed_op_call(AllTestVisitorS4* visitor, void* unused, AllTestItem* item)
{
    if (item) {
        *visitor->result &= visitor->tester->Test(item);
    }
    return 1;
}
}   // namespace f4m_140a30a20

// @f4 0x140a30ea0
// HUDExplosivesDataModel::ProcessEvent   hudexplosivesdatamodel.cpp:52
namespace f4m_140a30eb0 {
class QueuedItem;

// src: reasoned name. A queue at +0x38 of its owner.
class ItemQueue {
public:
    void HUDModes_OnHUDModesChanged(QueuedItem* item);  // queues one item
};

// src: reasoned name. A visitor that queues each item it is given and stops after the first.
class QueueItemVisitor {
public:
    uint32_t HUDExplosivesDataModel_ProcessEvent(QueuedItem* const& item);

    char unk00[0x38];
    ItemQueue queue;  // 38
};

// Queues the item and stops the walk (0).
uint32_t QueueItemVisitor::HUDExplosivesDataModel_ProcessEvent(QueuedItem* const& item)
{
    queue.HUDModes_OnHUDModesChanged(item);
    return 0;
}
}   // namespace f4m_140a30eb0
