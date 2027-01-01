#pragma once

class BSTasklet;
class BSTaskletData;

class BSTasklet {
public:
    virtual ~BSTasklet();
    BSTasklet(const BSTasklet &);
    BSTasklet(BSTaskletData *);
    BSTasklet(BSTaskletData &);
    BSTasklet();
    const BSTaskletData *QTaskData() const;
    BSTaskletData *QTaskData() { return pData; }
    void SetTaskData(BSTaskletData *);
private:
    BSTaskletData *pData;
};
