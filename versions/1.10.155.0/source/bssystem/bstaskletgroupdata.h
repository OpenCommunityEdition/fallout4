#pragma once

class BSTaskletGroupData {
public:
    virtual ~BSTaskletGroupData();
private:
    virtual void WaitForCompletion(bool) = 0;
    virtual void Cancel() = 0;
    virtual void ForceProcess(float) = 0;
    virtual void SetMaxConcurrent(unsigned int);
public:
    BSTaskletGroupData();
protected:
    bool QComplete() const;
    bool bComplete;  // 0x8
};
