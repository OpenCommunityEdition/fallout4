#pragma once

class BSTasklet;
class BSTaskletGroup;
class BSTaskletGroupData;

class BSTaskletGroup {
public:
    BSTaskletGroup(const BSTaskletGroup &apGroupData);
    BSTaskletGroup(BSTaskletGroupData *apGroupData) : pData(apGroupData) {}
    BSTaskletGroup();
    ~BSTaskletGroup() {}
    BSTaskletGroupData *QGroupData() { return pData; }
    const BSTaskletGroupData *QGroupData() const;
    void SetGroupData(BSTaskletGroupData *apData) { pData = apData; }
    const BSTaskletGroup &operator=(BSTaskletGroup &);
    bool Open();
    void SetMaxConcurrent(unsigned int);
    bool AttachTask(BSTasklet &, bool);
    bool Close();
    bool QComplete() const;
    void WaitForCompletion(bool abPoll);
    void ForceProcess(float);
    void Cancel();
private:
    BSTaskletGroupData *pData;
};
