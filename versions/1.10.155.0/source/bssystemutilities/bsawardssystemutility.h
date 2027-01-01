#pragma once

class BSAwardsSystemUtility;

class BSAwardsSystemUtility {
public:
    virtual ~BSAwardsSystemUtility();
private:
    virtual void DoInitialize();
    virtual void DoClearAward(int aiID);
    virtual void DoDestroy();
    virtual void DoRegister();
    virtual void DoUnlockAward(int aiID);
    virtual bool DoGetUltimateAwardEarned() const;
public:
    static BSAwardsSystemUtility & QInstance();
    void Initialize();
    void Destroy();
    void ClearAward(int aiID);
    void Register();
    void UnlockAward(int aiID);
    bool GetUltimateAwardEarned() const;
protected:
    BSAwardsSystemUtility();
};
