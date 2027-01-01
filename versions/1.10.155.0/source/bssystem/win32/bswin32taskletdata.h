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
    BSWin32TaskletGroupData * QGroupData();
private:
    BSWin32TaskletGroupData * pGroupData;  // 0x10
    bool bRunOnStartup;  // 0x18
    BSNonReentrantSpinLock TaskDataLock;  // 0x1c
    BSWin32TaskletData * pLink;  // 0x20
};
