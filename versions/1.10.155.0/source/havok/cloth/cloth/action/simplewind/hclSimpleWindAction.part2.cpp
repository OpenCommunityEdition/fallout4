#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e24c40
// hclSimpleWindAction::hclSimpleWindAction   hclsimplewindaction.cpp:19
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141e24c50 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hclAction : public hkReferencedObject
{
public:
    hclAction();  // hclAction_ctor
};

class hclSimpleWindAction : public hclAction
{
public:
    hclSimpleWindAction(hkVector4f const& windDirection);
    virtual ~hclSimpleWindAction();

    hkVector4f m_windDirection;   // 0x10
    float m_windMinSpeed;         // 0x20
    float m_windMaxSpeed;         // 0x24
    float m_windFrequency;        // 0x28
    float m_maximumDrag;          // 0x2c
    hkVector4f m_airVelocity;     // 0x30
    float m_currentTime;          // 0x40

protected:
    void hclSimpleWindAction_updateAirVelocity();  // _updateAirVelocity
};

// src: PC_PDB_2019 0x141e24c50
hclSimpleWindAction::hclSimpleWindAction(hkVector4f const& windDirection)
    : hclAction()
    , m_windDirection(windDirection)
{
    m_windDirection.normalizeIfNotZero<3>();
    m_currentTime = 0.0f;
    m_windMaxSpeed = 5.0f;
    m_windMinSpeed = -1.0f;
    m_windFrequency = 0.5f;
    m_maximumDrag = 3.0f;
    hclSimpleWindAction_updateAirVelocity();
}
}   // namespace f4m_141e24c50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
