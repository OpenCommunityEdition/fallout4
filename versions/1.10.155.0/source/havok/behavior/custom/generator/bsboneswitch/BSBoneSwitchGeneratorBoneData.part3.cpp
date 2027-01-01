#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x141f62150
// BSBoneSwitchGeneratorBoneData::collectBindables   bsboneswitchgeneratorbonedata.cpp:56
namespace f4m_141f62160 {
struct Target_141f62160 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

extern "C" void BSBoneSwitchGeneratorBoneData_collectBindables(Target_141f62160* self, void** obj)
{
    void** vtable = reinterpret_cast<void**>(*obj);
    typedef void (*Func0)(void*, void*);
    reinterpret_cast<Func0>(vtable[0])(obj, self);

    void* sub = self->unk38;
    if (sub != nullptr) {
        void** subVtable = reinterpret_cast<void**>(*reinterpret_cast<void**>(sub));
        typedef void (*Func20)(void*, void*);
        reinterpret_cast<Func20>(subVtable[4])(sub, obj);
    }
}
}   // namespace f4m_141f62160

// @f4 0x141f62190
// BSBoneSwitchGeneratorBoneData::BSBoneSwitchGeneratorBoneData   bsboneswitchgeneratorbonedata.cpp:28
namespace f4m_141f621a0 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned int u24;
};
extern void* DAT_142ea4108[];

Object* BSBoneSwitchGeneratorBoneData_ctor(Object* apThis)
{
	apThis->u24 = 0x80000000;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->pVtable = DAT_142ea4108;
	return apThis;
}
}   // namespace f4m_141f621a0
