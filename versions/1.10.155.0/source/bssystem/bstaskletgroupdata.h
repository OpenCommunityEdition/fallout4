#pragma once

class BSTaskletGroupData {
    friend class BSTaskletGroup;
public:
    virtual ~BSTaskletGroupData();
private:
    virtual void WaitForCompletion(bool) = 0;
    virtual void Cancel() = 0;
    virtual void ForceProcess(float) = 0;
    virtual void SetMaxConcurrent(unsigned int);
public:
    BSTaskletGroupData() : bComplete(true) {}
protected:
    bool QComplete() const { return bComplete; }
    bool bComplete;
};
