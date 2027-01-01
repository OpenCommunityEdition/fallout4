#pragma once

class BSTaskletData {
public:
    virtual ~BSTaskletData();
protected:
    virtual bool OnStartup();
    virtual void Process();
    virtual void OnComplete();
public:
    BSTaskletData();
    bool QTaskYield() const;
    void TaskYield();
protected:
    bool bYielding;  // 0x8
};
