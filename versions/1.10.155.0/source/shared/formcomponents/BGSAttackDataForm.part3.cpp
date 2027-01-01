#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSTArray.h"

// @f4 0x140138180
// BGSAttackDataForm::CopyComponent   bgsattackdataform.cpp:41
namespace f4m_140138190 {
class AttackData {
public:
    virtual void V00();
    virtual void DeleteThis();
    int32_t refCount;
};

class BaseFormComponent {
public:
    virtual void V00();
};

class BGSAttackDataForm : public BaseFormComponent {
public:
    AttackData* data;
};

struct AttackHolder {
    void* unk00;
    AttackData* data;
};

void BGSAttackDataForm_CopyComponent(AttackHolder* self, BaseFormComponent* component)
{
    BGSAttackDataForm* form = dynamic_cast<BGSAttackDataForm*>(component);
    if (form) {
        AttackData* source = form->data;
        AttackData* old = self->data;
        if (source) {
            if (old == source)
                return;
            _InterlockedIncrement((long*)&source->refCount);
            self->data = source;
        } else {
            if (!old)
                return;
            self->data = 0;
        }
        if (old) {
            if (_InterlockedDecrement((long*)&old->refCount) == 0)
                old->DeleteThis();
        }
    }
}
}   // namespace f4m_140138190
