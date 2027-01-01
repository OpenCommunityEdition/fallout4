#pragma once
#include "bscore/bsnonreentrantspinlock.h"
#include "bssystem/bstaskletdata.h"

class BSWin32TaskletData;
class BSWin32TaskletGroupData;

class BSWin32TaskletData : public BSTaskletData {
public:
    BSWin32TaskletData();
    virtual ~BSWin32TaskletData();
protected:
    BSWin32TaskletGroupData *QGroupData() { return pGroupData; }
private:
    BSWin32TaskletGroupData *pGroupData;
    bool bRunOnStartup;
    BSNonReentrantSpinLock TaskDataLock;
    BSWin32TaskletData *pLink;
};
