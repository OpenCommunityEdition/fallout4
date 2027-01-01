#pragma once
#include "bssystemutilities/bsawardssystemutility.h"

class BSSteamAwardsSystemUtility : public BSAwardsSystemUtility {
public:
    BSSteamAwardsSystemUtility();
private:
    virtual void DoInitialize();
    virtual void DoClearAward(int aiID);
    virtual void DoDestroy();
    virtual void DoUnlockAward(int aiID);
    virtual bool DoGetUltimateAwardEarned() const;
};
