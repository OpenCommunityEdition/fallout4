#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSTArray.h"

// @f4 0x140138100
// BGSAttackDataForm::~BGSAttackDataForm   bgsattackdataform.cpp:24
namespace f4m_140138110 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	NiRefObject* p8;
};
extern void* DAT_142c57c48[];
extern void* DAT_142c4bf38[];

void BGSAttackDataForm_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c57c48;
	if (NiRefObject* p8 = apThis->p8)
	{
		if (_InterlockedDecrement(&p8->m_uiRefCount) == 0)
			p8->DeleteThis();
	}
	apThis->pVtable = DAT_142c4bf38;
}
}   // namespace f4m_140138110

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

// @f4 0x140138790
// BGSAttackDataForm::`scalar deleting destructor'
namespace f4m_1401387a0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct RefObject1401387a0 {
    virtual ~RefObject1401387a0();
    virtual void DeleteThis();

    volatile long refCount;
};

// src: RTTI
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() throw() {}
};

// src: RTTI
class BGSAttackDataForm : public BaseFormComponent {
public:
    virtual ~BGSAttackDataForm() throw()
    {
        RefObject1401387a0* map = attackDataMap;
        if (map && _InterlockedDecrement(&map->refCount) == 0)
            map->DeleteThis();
    }

    RefObject1401387a0* attackDataMap;
};

// Deleting destructor: drops the attack data map and frees the component when asked to.
BGSAttackDataForm* BGSAttackDataForm_scalar_deleting_destructor(BGSAttackDataForm* form, uint32_t flags)
{
    form->BGSAttackDataForm::~BGSAttackDataForm();
    if (flags & 1)
        MemoryManager_Deallocate(GetMemoryManager(), form, false);
    return form;
}
}   // namespace f4m_1401387a0
