#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x140567ed0
// BGSIdleMarker::InitItemImpl   bgsidlemarker.cpp:50
namespace f4m_140567ee0 {
struct TESForm;

struct ModelNode
{
    void** vtable;
};

union KeywordSlot
{
    uint32_t formID;
    TESForm* form;
};

struct BGSIdleMarker
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags10;
    uint32_t unk14;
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
    ModelNode node88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    KeywordSlot keyword1;
    KeywordSlot keyword2;

    void BGSIdleMarker_InitItemImpl();
};

extern bool DAT_14378f110;
extern void* DAT_1436cb140;   // RTTI type descriptor of TESForm (src: RTTI)
extern void* DAT_1436cdf48;   // RTTI type descriptor of BGSKeyword (src: RTTI)

int BSFixedString_QLength(void* object);
void* TESForm_GetFile(BGSIdleMarker* self, int32_t value);
void TESForm_AddCompileIndex(uint32_t* formID, void* handle);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void TESForm_SetInitialized(BGSIdleMarker* self, bool value);

// Runtime helper of the cast operator: object, base offset, source and target type descriptors, is-reference.
extern "C" void* RTDynamicCast(void* object, int32_t baseOffset, void* sourceType, void* targetType, int32_t isReference);

void BGSIdleMarker::BGSIdleMarker_InitItemImpl()
{
    uint8_t flags = (uint8_t)(this->flags10 >> 3);
    if (flags & 1)
        return;

    if (DAT_14378f110)
    {
        if (!BSFixedString_QLength(&this->unk90))
            ((void (*)(ModelNode*, const char*))this->node88.vtable[8])(&this->node88, "marker_idle.nif");
    }

    uint32_t formID = this->keyword1.formID;
    if (formID)
    {
        TESForm_AddCompileIndex(&formID, TESForm_GetFile(this, -1));
        this->keyword1.form = (TESForm*)RTDynamicCast(TESForm_GetFormByNumericID(formID), 0, &DAT_1436cb140, &DAT_1436cdf48, 0);
    }

    formID = this->keyword2.formID;
    if (formID)
    {
        TESForm_AddCompileIndex(&formID, TESForm_GetFile(this, -1));
        this->keyword2.form = (TESForm*)RTDynamicCast(TESForm_GetFormByNumericID(formID), 0, &DAT_1436cb140, &DAT_1436cdf48, 0);
    }

    TESForm_SetInitialized(this, true);
}
}   // namespace f4m_140567ee0

// @f4 0x140567fe0
// BGSIdleMarker::Clone3D   bgsidlemarker.cpp:120
namespace f4m_140567ff0 {
class BSFixedString;
class MemoryManager;
void BGSIdleMarker_Clone3D(uint8_t *self,uint8_t *a1,uint8_t *a2);
class BSFixedString {
public:
    unsigned int QLength() const;
};
class MemoryManager {
    friend void BGSIdleMarker_Clone3D(uint8_t *self,uint8_t *a1,uint8_t *a2);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern char DAT_14378f110;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void TESBoundObject_Clone3DMarker(uint8_t *, uint8_t *, uint8_t *, uint8_t *, char *, float);

uint64_t BSFixedString_ctor(uint8_t *);
uint64_t BSFixedString_ctor_2(uint8_t *, char *);
void BSFixedString_dtor(uint8_t *);

uint8_t NiObjectNET_SetName(uint64_t, uint64_t);
uint64_t BSFadeNode_ctor(uint8_t *);

inline uint32_t decref_17(int64_t * v1, int64_t * v2)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v2 + 8))(v2);
    }
    return count;
}

void BGSIdleMarker_Clone3D(uint8_t *self,uint8_t *a1,uint8_t *a2)
{
    int64_t *v1;
    int64_t *v2;
    uint64_t v3;
    uint32_t v4;
    char *v5;
    uint8_t *v6;
    uint8_t *this_00;
    int64_t *v7;
    uint64_t v8;
    uint64_t home_20;
    uint8_t s28[16];

    v2 = *(int64_t **)a2;
    v7 = (int64_t *)0x0;
    if (v2 != (int64_t *)0x0) {
        *(uint64_t *)a2 = 0;
        v1 = v2 + 1;
        decref_17(v1, v2);
    }
    if (DAT_14378f110 != '\0') {
        v4 = ((BSFixedString *)((uint8_t *)(self + 0x90)))->QLength();
        if (v4 != 0) {
            v5 = (char *)(*(uint64_t (**)(uint8_t *))(*(int64_t *)(self + 0x88) + 0x38))(self + 0x88);
        }
        else {
            v5 = "marker_idle.nif";
        }
        v6 = (uint8_t *)BSFixedString_ctor((uint8_t *)(&home_20));
        TESBoundObject_Clone3DMarker((uint8_t *)self,(uint8_t *)0x0,a2,v6,v5,1.0f);
        v6 = (uint8_t *)(&home_20);
    }
    else {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x1c0, 0x10, true)));
        if (this_00 != (uint8_t *)0x0) {
            v7 = (int64_t *)BSFadeNode_ctor(this_00);
        }
        v2 = *(int64_t **)a2;
        if (v2 != v7) {
            if (v7 != (int64_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v7 + 1));
            }
            *(int64_t **)a2 = v7;
            if (v2 != (int64_t *)0x0) {
                v7 = v2 + 1;
                if (_InterlockedDecrement((long *)&*(int *)v7) == 0) {
                    (*(void (**)(int64_t *))(*v2 + 8))(v2);
                }
            }
        }
        v3 = *(uint64_t *)a2;
        v5 = (char *)(*(uint64_t (**)(uint8_t *))(*(int64_t *)self + 0x1d0))(self);
        v8 = BSFixedString_ctor_2(s28,v5);
        NiObjectNET_SetName(v3,v8);
        v6 = s28;
    }
    BSFixedString_dtor(v6);
    return;
}
}   // namespace f4m_140567ff0

// @f4 0x1429d3be0
// `anonymous namespace'::`dynamic initializer for 'sIdleMarkerFactory''   bgsidlemarker.cpp:32
namespace f4m_1429d3bf0 {
extern void* sIdleMarkerFactory_f;
extern void* DAT_142cb5118[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sIdleMarkerFactory();
int atexit_f(void (*apFunc)());

void init_sIdleMarkerFactory()
{
	IFormFactory_RegisterFormFactory(0x31, &sIdleMarkerFactory_f);
	sIdleMarkerFactory_f = DAT_142cb5118;
	atexit_f(destroy_sIdleMarkerFactory);
}
}   // namespace f4m_1429d3bf0
