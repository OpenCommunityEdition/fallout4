#include "f4_common.h"


// @f4 0x141f72780
// BSRandomAlarmModifier::isValid   bsrandomalarmmodifier.cpp:80
namespace f4m_141f72790 {
struct Object;

struct Object
{
	char pad00[0x58];
	float f58;
	float f5c;
	unsigned int u60;
};

extern char DAT_142ea63c0[];
extern char DAT_142ea6400[];
extern char DAT_142ea6440[];
extern char DAT_142ea6490[];
void hkStringPtr_op_assign(unsigned __int64, void*, float);

unsigned char BSRandomAlarmModifier_isValid(Object* apThis, void*, unsigned __int64 auiArg2)
{
	float v0 = apThis->f58;
	if (v0 < 0.0f)
	{
	hkStringPtr_op_assign(auiArg2, DAT_142ea63c0, 0.0f);
	return 0;
	}
	float v1 = apThis->f5c;
	if (v1 < 0.0f)
	{
	hkStringPtr_op_assign(auiArg2, DAT_142ea6400, 0.0f);
	return 0;
	}
	if (v0 > v1)
	{
	hkStringPtr_op_assign(auiArg2, DAT_142ea6440, 0.0f);
	return 0;
	}
	if (apThis->u60 == 0xffffffff)
	{
	hkStringPtr_op_assign(auiArg2, DAT_142ea6490, 0.0f);
	return 0;
	}
	return 1;
}
}   // namespace f4m_141f72790

// @f4 0x141f72810
// BSRandomAlarmModifier::update   bsrandomalarmmodifier.cpp:100
namespace f4m_141f72820 {
class BSRandomAlarmModifier;
class hkbContext;
class BSRandomAlarmModifier {
public:
    virtual void update(hkbContext const & context, float timestep);
protected:
    float ChooseNewRandomNumber(hkbContext const &);
};

void hkQueue_enqueue(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x141f72820
void BSRandomAlarmModifier::update(hkbContext const & context, float timestep)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&context;
    int v1;
    int64_t *v2;
    uint64_t v3;
    uint8_t *this_00;
    float v4;
    struct { int f0 [2]; uint64_t f1; uint8_t *f2; } m_s38;

    v4 = *(float *)(self + 0x74) - timestep;
    if ((0.0f <= v4) || (*(float *)(self + 0x74) < 0.0f)) {
        *(float *)(self + 0x74) = v4;
        return;
    }
    v1 = *(int *)(self + 0x60);
    if (v1 != -1) {
        this_00 = *(uint8_t **)(a1 + 0x20);
        v2 = *(int64_t **)(*(int64_t *)(a1 + 0x10) + 0xf0);
        if (this_00 == (uint8_t *)0x0) {
            this_00 = *(uint8_t **)(*(int64_t *)a1 + 0xb8);
        }
        m_s38.f1 = *(uint64_t *)(self + 0x68);
        m_s38.f0[0] = v1;
        m_s38.f2 = self;
        if (v2 != (int64_t *)0x0) {
            v3 = (*(uint64_t (**)(int64_t *, int))(*v2 + 0x20))(v2,v1);
            m_s38.f0[0] = (int)v3;
        }
        hkQueue_enqueue(this_00,(uint8_t *)m_s38.f0);
    }
    if (self[0x70] != (uint8_t)0x0) {
        v4 = ((BSRandomAlarmModifier *)(self))->ChooseNewRandomNumber(*(hkbContext const *)(a1));
        *(float *)(self + 0x74) = v4;
        return;
    }
    *(float *)(self + 0x74) = v4;
    return;
}
}   // namespace f4m_141f72820
