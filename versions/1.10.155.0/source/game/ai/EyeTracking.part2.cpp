#include "f4_common.h"
#include "NiObject.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "BSNonReentrantSpinLock.h"
#include <math.h>

// @f4 0x1409bdf70
// `anonymous namespace'::GetSinAndReciprocalFromSetting   eyetracking.cpp:122
namespace f4m_1409bdf80 {
extern "C" float sinf(float x);
extern "C" float DEG_TO_RAD;
extern "C" float DAT_142c48d60;

extern "C" void GetSinAndReciprocalFromSetting_f(void* self, float* outSin, float* outCsc)
{
    float angle = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 8);
    float s = sinf(DEG_TO_RAD * angle);
    *outSin = s;
    float csc = 0.0f;
    if (s != 0.0f) {
        csc = DAT_142c48d60 / s;
    }
    *outCsc = csc;
}
}   // namespace f4m_1409bdf80

// @f4 0x1409bdfc0
// `anonymous namespace'::UpdateEyeUpMaximumAngleConstants   eyetracking.cpp:129
namespace f4m_1409bdfd0 {
extern "C" float sinf(float x);

extern "C" float DEG_TO_RAD;
extern "C" float DAT_143757e3c;
extern "C" float DAT_142c48d60;
extern "C" float DAT_143757e48;

extern "C" void UpdateEyeUpMaximumAngleConstants_f(void* self)
{
    float angle = DEG_TO_RAD * *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 8);
    float s = sinf(angle);
    DAT_143757e3c = s;
    if (s != 0.0f) {
        DAT_143757e48 = DAT_142c48d60 / s;
    } else {
        DAT_143757e48 = 0.0f;
    }
}
}   // namespace f4m_1409bdfd0

// @f4 0x1409be020
// `anonymous namespace'::UpdateEyeDownMaximumAngleConstants   eyetracking.cpp:134
namespace f4m_1409be030 {
extern "C" float sinf(float x);

extern "C" float DEG_TO_RAD;
extern "C" float DAT_143757e40;
extern "C" float DAT_142c48d60;
extern "C" float DAT_143757e4c;

extern "C" void UpdateEyeDownMaximumAngleConstants_f(void* self)
{
    float angle = DEG_TO_RAD * *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 8);
    float s = sinf(angle);
    DAT_143757e40 = s;
    if (s != 0.0f) {
        DAT_143757e4c = DAT_142c48d60 / s;
    } else {
        DAT_143757e4c = 0.0f;
    }
}
}   // namespace f4m_1409be030

// @f4 0x1409be080
// `anonymous namespace'::UpdateEyeLeftRightMaximumAngleConstants   eyetracking.cpp:139
namespace f4m_1409be090 {
extern "C" float sinf(float x);

extern "C" float DEG_TO_RAD;
extern "C" float DAT_143757e44;
extern "C" float DAT_142c48d60;
extern "C" float DAT_143757e50;

extern "C" void UpdateEyeLeftRightMaximumAngleConstants_f(void* self)
{
    float angle = DEG_TO_RAD * *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 8);
    float s = sinf(angle);
    DAT_143757e44 = s;
    if (s != 0.0f) {
        DAT_143757e50 = DAT_142c48d60 / s;
    } else {
        DAT_143757e50 = 0.0f;
    }
}
}   // namespace f4m_1409be090

// @f4 0x1409be120
// `anonymous namespace'::UpdateMinTimeOnTargetBeforeSaccade   eyetracking.cpp:154
namespace f4m_1409be130 {
extern SettingT<GameSettingCollection> fEyeMaxTimeOnTargetBeforeSaccade;
extern float DAT_145a5d220[32];    // times on the target before a saccade, from shortest to longest

// src: reasoned name (the handler installed for the setting fEyeMinTimeOnTargetBeforeSaccade, as UpdateEyeDownMaximumAngleConstants is for its own)
void UpdateEyeMinTimeOnTargetBeforeSaccadeConstants(const Setting& setting)
{
    const float first = setting.uValue.f;
    const float step = (fEyeMaxTimeOnTargetBeforeSaccade.uValue.f - first) / 31.0f;
    float value = first;
    float* entry = DAT_145a5d220;
    for (uint32_t index = 0; index < 32; ++index) {
        *entry++ = value;
        value += step;
    }
}
}   // namespace f4m_1409be130

// @f4 0x1409be170
// `anonymous namespace'::UpdateMaxTimeOnTargetBeforeSaccade   eyetracking.cpp:159
namespace f4m_1409be180 {
extern SettingT<GameSettingCollection> fEyeMinTimeOnTargetBeforeSaccade;
extern float DAT_145a5d220[32];    // times on the target before a saccade, from shortest to longest

// src: reasoned name (the handler installed for the setting fEyeMaxTimeOnTargetBeforeSaccade, as UpdateEyeDownMaximumAngleConstants is for its own)
void UpdateEyeMaxTimeOnTargetBeforeSaccadeConstants(const Setting& setting)
{
    const float first = fEyeMinTimeOnTargetBeforeSaccade.uValue.f;
    const float step = (setting.uValue.f - first) / 31.0f;
    float value = first;
    float* entry = DAT_145a5d220;
    for (uint32_t index = 0; index < 32; ++index) {
        *entry++ = value;
        value += step;
    }
}
}   // namespace f4m_1409be180

// @f4 0x1409be1c0
// `anonymous namespace'::UpdateMinTimeOnSaccadeBeforeTransition   eyetracking.cpp:164
namespace f4m_1409be1d0 {
extern SettingT<GameSettingCollection> fEyeMaxTimeOnSaccadeBeforeTransition;
extern float DAT_145a5d2a0[32];    // times on a saccade before the transition, from shortest to longest

// src: reasoned name (the handler installed for the setting fEyeMinTimeOnSaccadeBeforeTransition, as UpdateEyeDownMaximumAngleConstants is for its own)
void UpdateEyeMinTimeOnSaccadeBeforeTransitionConstants(const Setting& setting)
{
    const float first = setting.uValue.f;
    const float step = (fEyeMaxTimeOnSaccadeBeforeTransition.uValue.f - first) / 31.0f;
    float value = first;
    float* entry = DAT_145a5d2a0;
    for (uint32_t index = 0; index < 32; ++index) {
        *entry++ = value;
        value += step;
    }
}
}   // namespace f4m_1409be1d0

// @f4 0x1409be210
// `anonymous namespace'::UpdateMaxTimeOnSaccadeBeforeTransition   eyetracking.cpp:169
namespace f4m_1409be220 {
extern SettingT<GameSettingCollection> fEyeMinTimeOnSaccadeBeforeTransition;
extern float DAT_145a5d2a0[32];    // times on a saccade before the transition, from shortest to longest

// src: reasoned name (the handler installed for the setting fEyeMaxTimeOnSaccadeBeforeTransition, as UpdateEyeDownMaximumAngleConstants is for its own)
void UpdateEyeMaxTimeOnSaccadeBeforeTransitionConstants(const Setting& setting)
{
    const float first = fEyeMinTimeOnSaccadeBeforeTransition.uValue.f;
    const float step = (setting.uValue.f - first) / 31.0f;
    float value = first;
    float* entry = DAT_145a5d2a0;
    for (uint32_t index = 0; index < 32; ++index) {
        *entry++ = value;
        value += step;
    }
}
}   // namespace f4m_1409be220

// @f4 0x1409be260
// `anonymous namespace'::UpdateLeftRightEyeSaccadePositions   eyetracking.cpp:174
namespace f4m_1409be270 {
extern float DAT_145a5d360[16];    // sideways offsets of a saccade, from smallest to largest

// src: reasoned name (the handler installed for the setting fEyeLeftRightMaximumSaccadeCoordOffset, as UpdateEyeDownMaximumAngleConstants is for its own)
void UpdateEyeLeftRightMaximumSaccadeCoordOffsetConstants(const Setting& setting)
{
    const float first = setting.uValue.f / 15.0f;
    const float step = (setting.uValue.f - first) / 15.0f;
    float value = first;
    float* entry = DAT_145a5d360;
    for (uint32_t index = 0; index < 16; ++index) {
        *entry++ = value;
        value += step;
    }
}
}   // namespace f4m_1409be270

// @f4 0x1409be2b0
// `anonymous namespace'::UpdateUpDownEyeSaccadePositions   eyetracking.cpp:179
namespace f4m_1409be2c0 {
extern SettingT<GameSettingCollection> fEyeUpMaximumSaccadeCoordOffset;
extern SettingT<GameSettingCollection> fEyeDownMaximumSaccadeCoordOffset;
extern float DAT_145a5d320[16];    // vertical offsets of a saccade, from lowest to highest

// src: reasoned name (the handler installed for both fEyeUpMaximumSaccadeCoordOffset and fEyeDownMaximumSaccadeCoordOffset)
void UpdateEyeUpDownMaximumSaccadeCoordOffsetConstants(const Setting&)
{
    const float step = (fEyeUpMaximumSaccadeCoordOffset.uValue.f - fEyeDownMaximumSaccadeCoordOffset.uValue.f) / 15.0f;
    float value = fEyeDownMaximumSaccadeCoordOffset.uValue.f;
    float* entry = DAT_145a5d320;
    for (uint32_t index = 0; index < 16; ++index) {
        *entry++ = value;
        value += step;
    }
}
}   // namespace f4m_1409be2c0

// @f4 0x1409beca0
// `anonymous namespace'::UpdateCurrentToAllowed   eyetracking.cpp:266
namespace f4m_1409becb0 {
// src: PC_PDB_2019 0x1409becb0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes with no
// member names are gaps named by their offset)
// src: PDB 1.10.155 (the global)
extern SettingT<GameSettingCollection> fEyeUpDownOffsetAtNeutralTexCoords;

extern unsigned int DAT_146721cc4;   // BSShaderManager::St.uiTextureTransformCurrentBuffer (src: PDB 1.10.155)
extern float NiPoint2_ZERO;   // NiPoint2::ZERO.x (src: PDB 1.10.155)
extern float DAT_145c08fdc;   // NiPoint2::ZERO.y (src: PDB 1.10.155)
class BSShaderProperty;

// src: PDB 1.10.155 (the constructors, parameter names, members at their offsets, static members, the size, 0x8)
class NiPoint2
{
public:
    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2() {}


    static const NiPoint2 ZERO;
    static const NiPoint2 UNIT_X;
    static const NiPoint2 UNIT_Y;

    float x;
    float y;
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, members at their offsets, the size, 0x4)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted(const BSIntrusiveRefCounted&);
    BSIntrusiveRefCounted();
    ~BSIntrusiveRefCounted();
    BSIntrusiveRefCounted& operator=(const BSIntrusiveRefCounted&);

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 1 to 8 (overload groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x38)
class BSShaderMaterial : public BSIntrusiveRefCounted
{
public:
    BSShaderMaterial();

    virtual ~BSShaderMaterial();
    virtual BSShaderMaterial* Create() const;
    virtual void CopyMembers(const BSShaderMaterial* apSource);
    virtual unsigned int ComputeCRC32(unsigned int auiUnique, bool) const;
    virtual BSShaderMaterial* GetDefault() const;
    virtual unsigned int GetFeature() const;
    virtual unsigned int GetType() const;
    virtual void ReceiveValuesFromRootMaterial(BSShaderProperty* apProp);
    virtual bool DoIsCopy(const BSShaderMaterial*) const;

    static BSShaderMaterial* pDefault;

    NiPoint2 kTexCoordOffset[2];
    NiPoint2 kTexCoordScale[2];
    unsigned int uiHashKey;
    unsigned int uiUniqueCode;
};

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes with no
// member names are gaps named by their offset)
class BSDynamicTriShape;
class BSEffectShaderData;
class BSFadeNode;
class BSFixedString;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSRenderPass;
class BSSegmentedTriShape;
class BSShaderAccumulator;
class BSShaderMaterial;
class BSShaderProperty;
class BSSubIndexTriShape;
class BSTriShape;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiObjectNET;
class NiParticleSystem;
class NiParticles;
class NiProperty;
class NiRTTI;
class NiShadeProperty;
class NiStream;
class NiSwitchNode;
class NiTexture;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class bhkBlendCollisionObject;   // no PDB type record: the class key is not known
class bhkLimitedHingeConstraint;   // no PDB type record: the class key is not known
class bhkNPCollisionObject;
class bhkNiCollisionObject;   // no PDB type record: the class key is not known
class bhkRigidBody;   // no PDB type record: the class key is not known
template <class T0> class NiPointer;

// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, virtual slots 2 to 39 (overload groups in descending slot order), static members, the size, 0x10)
// src: PDB 1.10.155 (base, the destructor, the constructor, static members, the size, 0x28, gaps named by their offset)
class NiObjectNET : public NiObject
{
public:
    enum CopyType;

protected:
    NiObjectNET();

public:
    virtual ~NiObjectNET();

    static const NiRTTI ms_RTTI;
    static NiObjectNET::CopyType ms_eCopyType;
    static char ms_cAppendCharacter;

    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (base, the constructor, virtual slots 40 to 41 (overload groups in descending slot order), static members, the size, 0x28)
class NiProperty : public NiObjectNET
{
public:
    NiProperty();

    virtual int Type() const = 0;
    virtual void Update(NiUpdateData& UpdateData);

    static const NiRTTI ms_RTTI;
};

// src: PDB 1.10.155 (base, the constructor, virtual slot 42, the overrides declared, static members, the size, 0x28)
class NiShadeProperty : public NiProperty
{
public:
    NiShadeProperty();

    virtual bool SetupGeometry(BSGeometry*);
    virtual int Type() const;

    static const NiRTTI ms_RTTI;
    static NiPointer<NiShadeProperty> ms_spDefault;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 43 to 63 (overload groups in descending slot order), methods RenderPassArray, parameter names, members at their offsets, static members, the size, 0x70)
class BSShaderProperty : public NiShadeProperty
{
public:
    class ForEachVisitor;

    // src: PDB 1.10.155 (the destructor, the constructor, members at their offsets, the size, 0x8)
    class RenderPassArray
    {
    public:
        RenderPassArray();
        ~RenderPassArray();

        BSRenderPass* pPassList;
    };

    BSShaderProperty();
    void SetTexCoordOffset(const NiPoint2& aOffset);

    virtual ~BSShaderProperty();
    virtual BSShaderProperty::RenderPassArray* GetRenderPasses(BSGeometry*, unsigned int, BSShaderAccumulator*) = 0;
    virtual BSShaderProperty::RenderPassArray* GetRenderPasses_ShadowMapOrMask(BSGeometry*, unsigned int, BSShaderAccumulator*);
    virtual BSShaderProperty::RenderPassArray* GetRenderPasses_LocalMap(BSGeometry*, unsigned int, BSShaderAccumulator*);
    virtual BSRenderPass* CreateVatsMaskRenderPass(BSGeometry*);
    virtual unsigned short GetNumberofPasses(BSGeometry* apGeom);
    virtual BSRenderPass* GetRenderDepthPass(BSGeometry*);
    virtual bool CanMerge(const BSShaderProperty* apProp) const;
    virtual void SetMaterialAlpha(float);
    virtual float QMaterialAlpha() const;
    virtual const BSFixedString& GetRootName() const;
    virtual int ForEachTexture(BSShaderProperty::ForEachVisitor&);
    virtual int QShader() const;
    virtual void ClearUnusedMaterialValues();
    virtual BSShaderProperty* ClarifyShader(BSGeometry*, bool, bool);
    virtual NiTexture* GetBaseTexture() const;
    virtual BSShaderProperty::RenderPassArray* GetWaterFogPassList(BSGeometry*);
    virtual bool AcceptsEffectData() const;
    virtual void PrecacheTextures();
    virtual unsigned int DetermineUtilityShaderDecl() const;
    virtual unsigned int GetMaterialType() const;
    virtual void DoClearRenderPasses();

    static const NiRTTI ms_RTTI;
    static BSFadeNode* pIsolateFadeNode;
    static float fDepthBiasUnit;
    static const int CLEAR_RENDER_PASS_STATE;

    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    BSShaderProperty::RenderPassArray kRenderPassList;
    BSShaderProperty::RenderPassArray kDebugRenderPassList;
    BSFadeNode* pFadeNode;
    BSEffectShaderData* pEffectData;
    BSShaderMaterial* pMaterial;
    unsigned int uiLastAccumTime;
    float fLODFade;
    BSNonReentrantSpinLock ClearRenderPassesLock;
};

// src: PC_PDB_2019 0x1409c0fd0 (method and parameter name)
inline void BSShaderProperty::SetTexCoordOffset(const NiPoint2& aOffset)
{
    if (NiPoint2_ZERO == pMaterial->kTexCoordOffset[0].x &&
        DAT_145c08fdc == pMaterial->kTexCoordOffset[0].y &&
        NiPoint2_ZERO == pMaterial->kTexCoordOffset[1].x &&
        DAT_145c08fdc == pMaterial->kTexCoordOffset[1].y &&
        (aOffset.x != NiPoint2_ZERO || aOffset.y != DAT_145c08fdc))
    {
        iLastRenderPassState = 0x7fffffff;
    }
    pMaterial->kTexCoordOffset[0] = aOffset;
    pMaterial->kTexCoordOffset[1] = aOffset;
}

namespace
{
    void UpdateCurrentToAllowed(BSShaderProperty** apShaderPropertiesA, float* apYCoordsA, NiPoint2* apMaxDistancesA, const NiPoint2* apTargetTexCoordsA, bool* apHitTargetA, unsigned int auiNumToUpdate)
    {
        for (unsigned int uiIndex = 0; uiIndex < auiNumToUpdate; ++uiIndex)
        {
            NiPoint2 val = apShaderPropertiesA[uiIndex]->pMaterial->kTexCoordOffset[DAT_146721cc4];
            float fDeltaX = apTargetTexCoordsA[uiIndex].x - val.x;  // Q14: float delta x, kept for the bytes (the PDB lists no such local)
            float fDeltaY = fEyeUpDownOffsetAtNeutralTexCoords.uValue.f + apTargetTexCoordsA[uiIndex].y - val.y;  // Q14: float delta y, kept for the bytes (the PDB lists no such local)
            float fAbsDeltaX = fabsf(fDeltaX);
            float fAbsDeltaY = fabsf(fDeltaY);  // Q14: float fabs(delta y), kept for the bytes (the PDB lists no such local)
            if (fAbsDeltaX <= apMaxDistancesA[uiIndex].x && fAbsDeltaY <= apMaxDistancesA[uiIndex].y)
            {
                NiPoint2 offsetPoint(apTargetTexCoordsA[uiIndex].x, fEyeUpDownOffsetAtNeutralTexCoords.uValue.f + apTargetTexCoordsA[uiIndex].y);  // Q14: the inside point passed to SetTexCoordOffset, kept for the bytes (the PDB lists no such local)
                apShaderPropertiesA[uiIndex]->SetTexCoordOffset(offsetPoint);
                apYCoordsA[uiIndex] = offsetPoint.y;
                apHitTargetA[uiIndex] = true;
            }
            else
            {
                float fScaleX = apMaxDistancesA[uiIndex].x / fAbsDeltaX;
                float fScaleY = apMaxDistancesA[uiIndex].y / fAbsDeltaY;
                float fScale = fScaleX < fScaleY ? fScaleX : fScaleY;  // Q14: float clamp scale, kept for the bytes (the PDB lists no such local)
                NiPoint2 clamped;  // Q14: the clamped point, kept for the bytes (the PDB lists no such local)
                clamped.y = val.y + fScale * fDeltaY;
                clamped.x = val.x + fScale * fDeltaX;
                apShaderPropertiesA[uiIndex]->SetTexCoordOffset(clamped);
                apYCoordsA[uiIndex] = clamped.y;
                apHitTargetA[uiIndex] = false;
            }
        }
    }
}
}   // namespace f4m_1409becb0

// @f4 0x1409beed0
// `anonymous namespace'::GenerateSmallSaccade   eyetracking.cpp:299
namespace f4m_1409beee0 {
extern uint32_t BSRandom_UnsignedInt();
extern float DAT_145a5d360[16];
extern float DAT_145a5d320[16];
extern float DAT_1437331e8;
extern float DAT_1437331d0;
extern float DAT_1437331b8;

struct NiPoint2 {
    float x;
    float y;
};

// src: reasoned (computes next eye saccade coordinate using fEyeLeftRightMaximumSaccadeCoordOffset,
// fEyeDownMaximumSaccadeCoordOffset, and fEyeUpMaximumSaccadeCoordOffset)
void ComputeEyeSaccadeCoord(const NiPoint2& currentCoord, NiPoint2& outCoord) {
    NiPoint2 result;
    result.x = DAT_145a5d360[BSRandom_UnsignedInt() % 16];
    result.y = DAT_145a5d320[BSRandom_UnsignedInt() % 16];

    if (fabsf(currentCoord.x) > DAT_1437331e8) {
        if (currentCoord.x > 0.0f) {
            result.x = currentCoord.x - result.x;
        } else {
            result.x += currentCoord.x;
        }
    } else {
        if (BSRandom_UnsignedInt() >= 0x7FFFFFFFu) {
            result.x = -result.x;
        }
        result.x += currentCoord.x;
    }

    if (currentCoord.y < DAT_1437331d0) {
        if (result.y > 0.0f) {
            result.y += currentCoord.y;
        } else {
            result.y = currentCoord.y - result.y;
        }
    } else if (currentCoord.y > DAT_1437331b8) {
        if (result.y > 0.0f) {
            result.y = currentCoord.y - result.y;
        } else {
            result.y += currentCoord.y;
        }
    } else {
        result.y += currentCoord.y;
    }

    outCoord = result;
}
}   // namespace f4m_1409beee0

// @f4 0x1409befe0
// `anonymous namespace'::UpdateExtentsDiscomfort   eyetracking.cpp:329
namespace f4m_1409beff0 {
// Eye texture coordinate limits and the timers of the discomfort state.  src: PDB 1.10.155
extern float DAT_143733080;   // fEyeLeftRightMaximumTexCoordOffset
extern float DAT_143733068;   // fEyeDownMaximumTexCoordOffset
extern float DAT_143733050;   // fEyeUpMaximumTexCoordOffset
extern float DAT_1437330c8;   // fEyeUpDownOffsetAtNeutralTexCoords
extern float DAT_143733248;   // fEyeTrackTimeToDiscomfort
extern float DAT_143733260;   // fEyeTrackTimeToRestAfterDiscomfort

// Target texture coordinate pair in eye space.  src: PDB 1.10.155
struct NiPoint2
{
    float x;
    float y;
};

namespace
{
// Grows the time-at-extents timer of every tracked eye that reached the target
// extents, sets the discomfort bit once the eye stayed at the left/right/down/up
// limit for the discomfort time, and clears it again after the eye rested in the
// neutral position for the rest time.  src: PDB 1.10.155
void UpdateExtentsDiscomfort(const NiPoint2* apTargetTexCoordsA, const bool* apReachedTargetA, float afTime,
                             unsigned short* apEyeTrackingStateA, float* apTimeAtExtentsA,
                             unsigned int auicurrentNumberTracking)
{
    if (auicurrentNumberTracking == 0)
        return;

    float* pTimeAtExtents = apTimeAtExtentsA;
    const float* pEyeCoordY = &apTargetTexCoordsA->y;
    unsigned __int64 remaining = auicurrentNumberTracking;
    do
    {
        if (*apReachedTargetA)
        {
            if ((*apEyeTrackingStateA & 0x200) == 0)
            {
                if (fabsf(*(pEyeCoordY - 1)) == DAT_143733080 || *pEyeCoordY == DAT_143733068
                    || *pEyeCoordY == DAT_143733050)
                {
                    float timeAtExtents = afTime + *pTimeAtExtents;
                    if (timeAtExtents >= DAT_143733248)
                    {
                        *apEyeTrackingStateA |= 0x200;
                        *pTimeAtExtents = 0.0f;
                    }
                    else
                    {
                        *pTimeAtExtents = timeAtExtents;
                    }
                }
                else
                {
                    *pTimeAtExtents = 0.0f;
                }
            }
            else if (*(pEyeCoordY - 1) == 0.0f && DAT_1437330c8 == *pEyeCoordY)
            {
                float timeAtExtents = afTime + *pTimeAtExtents;
                if (timeAtExtents >= DAT_143733260)
                {
                    *pTimeAtExtents = 0.0f;
                    *apEyeTrackingStateA &= ~0x200;
                }
                else
                {
                    *pTimeAtExtents = timeAtExtents;
                }
            }
        }
        else
        {
            *pTimeAtExtents = 0.0f;
        }

        ++apReachedTargetA;
        pEyeCoordY += 2;
        ++apEyeTrackingStateA;
        ++pTimeAtExtents;
    } while (--remaining != 0);
}
} // namespace
}   // namespace f4m_1409beff0

// @f4 0x1409bf0d0
// `anonymous namespace'::UpdateState   eyetracking.cpp:381
namespace f4m_1409bf0e0 {
struct NiPoint2 {
    float x;
    float y;
};

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    NiPoint3 operator+(const NiPoint3& arPoint) const { return NiPoint3(x + arPoint.x, y + arPoint.y, z + arPoint.z); }
    NiPoint3& operator=(const NiPoint3& arPoint) {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class NiMatrix3 {
public:
    float m_pEntry[3][4];
};

// Multiplies a row vector by the matrix.
inline NiPoint3 operator*(const NiPoint3& arPoint, const NiMatrix3& arMatrix) {
    return NiPoint3(arPoint.x * arMatrix.m_pEntry[0][0] + arPoint.y * arMatrix.m_pEntry[1][0] +
                        arPoint.z * arMatrix.m_pEntry[2][0],
                    arPoint.x * arMatrix.m_pEntry[0][1] + arPoint.y * arMatrix.m_pEntry[1][1] +
                        arPoint.z * arMatrix.m_pEntry[2][1],
                    arPoint.x * arMatrix.m_pEntry[0][2] + arPoint.y * arMatrix.m_pEntry[1][2] +
                        arPoint.z * arMatrix.m_pEntry[2][2]);
}

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// The per-face UV data of a head part.
class EyeUVData {
public:
    uint8_t pad00[0xC];
    NiPoint2 kUVA[1];
};

class EyeGeometry {
public:
    uint8_t pad00[0x58];
    EyeUVData* pUVData;
};

class NiAVObject {
public:
    uint8_t pad00[0x70];
    NiTransform m_kWorld;
    uint8_t padB0[0x88];
    EyeGeometry* pGeometry;
};

// The eye controller of one tracked actor.
class EyeTrackingTarget {
public:
    uint8_t pad000[0x2A8];
    int32_t iLockCount;
    float fLockTime;
};

namespace BSRandom {
uint32_t UnsignedInt();
}

void ComputeEyeSaccadeCoord(const NiPoint2& arTarget, NiPoint2& arSaccade);

// The saccade targets in eye space and in world space.
extern NiPoint2 DAT_145a5d840[];
extern NiPoint3 DAT_145a5d930[];
// The eye and head nodes of the tracked actors.
extern NiAVObject* DAT_145a5d750[];
extern NiAVObject* DAT_145a5d660[];
extern EyeTrackingTarget* DAT_145a5daa0[];
// The current UV set.
extern uint32_t DAT_146721cc4;
// Random state durations.
extern float DAT_145a5d2a0[32];
extern float DAT_145a5d220[32];
// NiPoint3::ZERO
extern const NiPoint3 NiPoint3_ZERO;
// Eye-tracking tuning constants.
extern const float DAT_143733320;
extern const float DAT_1437332f0;
extern const float DAT_143733308;
extern const float DAT_1437330c8;

// src: PC_PDB_2019 0x1409bf0e0
// Steps the eye-saccade state machine of every tracked actor.
void UpdateState_f(float afTime, const bool* apHitTargetA, const NiPoint2* apCurrentTargetsA, uint16_t* apCurrentStateA,
                   float* apTransitionTimesA, NiPoint2* apSaccadeTargetsA, NiPoint3* apWorldSaccadeTargetsA,
                   uint32_t auiNumToUpdate) {
    uint8_t transitionsFromReachedSaccade[4] = {0x80, 0x20, 0x80, 0x80};
    uint16_t pnewStatesA[30];
    memcpy_s(pnewStatesA, sizeof(pnewStatesA), apCurrentStateA, sizeof(pnewStatesA));
    for (uint32_t i = 0; i < auiNumToUpdate; ++i) {
        if (apCurrentStateA[i] & 0x400) {
            continue;
        }
        switch (apCurrentStateA[i] & 0xF0) {
        case 0x10: {
            DAT_145a5d930[i] = NiPoint3_ZERO;
            EyeTrackingTarget* pTarget = DAT_145a5daa0[i];
            if (pTarget->iLockCount == 0 && pTarget->fLockTime <= DAT_1437332f0) {
                NiPoint2 uvPos = DAT_145a5d660[i]->pGeometry->pUVData->kUVA[DAT_146721cc4];
                if (fabsf(apCurrentTargetsA[i].x - uvPos.x) >= DAT_143733308 ||
                    fabsf(DAT_1437330c8 + apCurrentTargetsA[i].y - uvPos.y) >= DAT_143733308) {
                    pTarget->fLockTime = 0.0f;
                }
            }
            if (apHitTargetA[i]) {
                if (!(apTransitionTimesA[i] >= 0.0f)) {
                    pnewStatesA[i] = (apCurrentStateA[i] & 0xFF00) | 0x20;
                    apTransitionTimesA[i] = DAT_145a5d220[BSRandom::UnsignedInt() & 0x1F];
                } else {
                    apTransitionTimesA[i] -= afTime;
                }
            }
            break;
        }
        case 0x20:
            if (!(apTransitionTimesA[i] >= afTime)) {
                uint16_t usSub = apCurrentStateA[i] & 0xF;
                if (usSub <= 1) {
                    usSub = 2;
                }
                pnewStatesA[i] = (apCurrentStateA[i] & 0xFF00) | usSub | 0x40;
                ComputeEyeSaccadeCoord(apCurrentTargetsA[i], apSaccadeTargetsA[i]);
                NiPoint3 kLocal(DAT_143733320 * DAT_145a5d840[i].x, DAT_143733320, DAT_143733320 * DAT_145a5d840[i].y);
                apWorldSaccadeTargetsA[i] =
                    kLocal * DAT_145a5d750[i]->m_kWorld.m_Rotate + DAT_145a5d660[i]->m_kWorld.m_Translate;
            } else {
                apTransitionTimesA[i] -= afTime;
            }
            break;
        case 0x40:
            if (apHitTargetA[i]) {
                apTransitionTimesA[i] = DAT_145a5d2a0[BSRandom::UnsignedInt() & 0x1F];
                uint8_t ucSub = apCurrentStateA[i] & 0xF;
                if (ucSub <= 4) {
                    uint32_t uiTransition = BSRandom::UnsignedInt() & (ucSub - 1);
                    pnewStatesA[i] =
                        transitionsFromReachedSaccade[uiTransition] | (ucSub << 1) | (apCurrentStateA[i] & 0xFF00);
                } else {
                    pnewStatesA[i] = (apCurrentStateA[i] & 0xFF00) | 0x80;
                }
            }
            break;
        case 0x80:
            if (!(apTransitionTimesA[i] >= afTime)) {
                pnewStatesA[i] = (apCurrentStateA[i] & 0xFF00) | 0x10;
                apTransitionTimesA[i] = -1.0f;
            } else {
                apTransitionTimesA[i] -= afTime;
            }
            break;
        }
    }
    memcpy_s(apCurrentStateA, 30, pnewStatesA, 30);
}
}   // namespace f4m_1409bf0e0

// @f4 0x1409c0fc0
// BSShaderProperty::SetTexCoordOffset   bsshaderproperty.h:514
namespace f4m_1409c0fd0 {
struct FloatPair
{
    float x;
    float y;
};

struct StoredData
{
    uint8_t unknown000[0xc];
    FloatPair field00c;
    FloatPair field014;
};

struct Target
{
    uint8_t unknown000[0x2c];
    int field02c;
    uint8_t unknown030[0x28];
    StoredData* field058;
};

extern float NiPoint2_ZERO;
extern float DAT_145c08fdc;

void BSShaderProperty_SetTexCoordOffset(Target* object, const FloatPair& value)
{
    if (NiPoint2_ZERO == object->field058->field00c.x &&
        DAT_145c08fdc == object->field058->field00c.y &&
        NiPoint2_ZERO == object->field058->field014.x &&
        DAT_145c08fdc == object->field058->field014.y &&
        !(NiPoint2_ZERO == value.x && DAT_145c08fdc == value.y))
    {
        object->field02c = 0x7fffffff;
    }
    object->field058->field00c = value;
    object->field058->field014 = value;
}
}   // namespace f4m_1409c0fd0
