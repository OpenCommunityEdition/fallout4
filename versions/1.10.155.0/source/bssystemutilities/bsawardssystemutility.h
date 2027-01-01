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
    void Initialize() {
        DoDestroy();
        DoInitialize();
    }
    void Destroy() { DoDestroy(); }
    void ClearAward(int aiID) { DoClearAward(aiID); }
    void Register() { DoRegister(); }
    void UnlockAward(int aiID) { DoUnlockAward(aiID); }
    bool GetUltimateAwardEarned() const;
protected:
    BSAwardsSystemUtility();
};
