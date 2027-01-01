#include "f4_common.h"


// @f4 0x140a22b00
// HUDComponentBase::UpdateDisplayObject   hudcomponentbase.cpp:85
namespace f4m_140a22b10 {
extern float DAT_145b5b6d4;
extern float DAT_142c48d60;
extern float DAT_142c4b1f0;
extern float DAT_142c4b7a8;

struct StateObject_140a22b10
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual bool unk38();

    uint8_t unk08Bytes[0xe0];    
    float factor;                
    uint32_t state;              
};

struct Solver_140a22b10
{
    uint8_t unk00[0x1d0];        
};

void BSGFxDisplayObjectScopedUpdate_ctor(Solver_140a22b10* solver, StateObject_140a22b10* object);
float BSGFxDisplayObjectScopedUpdate_ModifyAlpha(Solver_140a22b10* solver, float value);
void BSGFxDisplayObjectScopedUpdate_dtor(Solver_140a22b10* solver);

void HUDComponentBase_UpdateDisplayObject(StateObject_140a22b10* object)
{
    uint32_t state = object->state;
    if (state - 2 <= 1)
    {
        Solver_140a22b10 solver;
        float base = DAT_145b5b6d4 * object->factor;
        bool increasing = (state == 2);
        float signedValue = (increasing ? DAT_142c48d60 : DAT_142c4b1f0) * base;
        BSGFxDisplayObjectScopedUpdate_ctor(&solver, object);
        float result = BSGFxDisplayObjectScopedUpdate_ModifyAlpha(&solver, signedValue);
        if (signedValue > 0.0f ? result == DAT_142c4b7a8 : result == 0.0f)
            object->state = increasing ? 0 : 1;
        BSGFxDisplayObjectScopedUpdate_dtor(&solver);
    }
    if (object->unk38())
    {
        if (object->state != 0)
            object->state = 2;
    }
    else
    {
        if (object->state != 1)
            object->state = 3;
    }
}
}   // namespace f4m_140a22b10
