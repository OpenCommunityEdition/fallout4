#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x140b427f0
// LooksMenu::MoveAroundBody   looksmenu.cpp:2500
namespace f4m_140b42800 {
extern BSFixedString BodyCameraRotationSC_f;     // BodyCameraRotationSC
extern const float DAT_142c48d60;       // 1.0f

class IAnimationGraphManagerHolder
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual bool GetGraphVariableFloat(const BSFixedString& asVariable, float& afOut) const;
    bool SetGraphVariable(const BSFixedString& asVariable, float afValue);
};

class PlayerCharacter
{
public:
    char pad00[0x1a];
    unsigned char formType;                 // 0x1a
    char pad1b[0x48 - 0x1b];
    IAnimationGraphManagerHolder animGraphHolder;   // 0x48
};

extern PlayerCharacter* LooksMenuUtils_pTarget1;

class LooksMenu
{
protected:
    void MoveAroundBody(float aDelta);
};

// src: PC_PDB_2019 0x140b42800
void LooksMenu::MoveAroundBody(float aDelta)
{
    PlayerCharacter* player = LooksMenuUtils_pTarget1->formType == 0x41 ? LooksMenuUtils_pTarget1 : 0;
    float frotation;
    player->animGraphHolder.GetGraphVariableFloat(BodyCameraRotationSC_f, frotation);
    frotation += aDelta;
    if (frotation > DAT_142c48d60)
        frotation = DAT_142c48d60;
    else if (frotation < 0.0f)
        frotation = 0.0f;
    player->animGraphHolder.SetGraphVariable(BodyCameraRotationSC_f, frotation);
}
}   // namespace f4m_140b42800
