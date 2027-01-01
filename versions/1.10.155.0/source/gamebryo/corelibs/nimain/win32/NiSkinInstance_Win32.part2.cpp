#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x141bda510
// NiSkinInstance::~NiSkinInstance   niskininstance_win32.cpp:21
namespace f4m_141bda520 {
extern "C" char DAT_142e191b8[];
extern "C" char DAT_142c4cc38[];
extern "C" long NiRefObject_ms_uiObjects;
extern "C" long _InterlockedDecrement(volatile long* value);

void NiFree(void* ptr);
void NiAlignedFree(void* ptr);
void BSFixedString_dtor(void* ptr);
void BSTScatterTableBase_dtor(void* ptr);

struct ReleaseVTable {
    void* reserved;
    void (*release)(void* object);
};

struct RefObj {
    ReleaseVTable* vtable;
    volatile long refCount;
};

class Skin {
public:
    void* vftable;
    int unk08;
    RefObj* ref10;
    RefObj* ref18;
    int unk20;
    void* ptr28;
    void* ptr30;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    void* ptr48;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int sub68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int sub90;

};

void NiSkinInstance_dtor(Skin* self) {
    self->vftable = DAT_142e191b8;
    NiFree(self->ptr28);
    NiFree(self->ptr30);
    NiAlignedFree(self->ptr48);
    BSFixedString_dtor(&self->sub90);
    BSTScatterTableBase_dtor(&self->sub68);

    RefObj* first = self->ref18;
    if (first) {
        long remaining = _InterlockedDecrement(&first->refCount);
        if (!remaining)
            first->vtable->release(first);
    }

    RefObj* second = self->ref10;
    if (second) {
        long remaining = _InterlockedDecrement(&second->refCount);
        if (!remaining)
            second->vtable->release(second);
    }

    self->vftable = DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace f4m_141bda520
