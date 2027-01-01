#pragma once
#include "bssystemutilities/bsgamedatasystemutility.h"

class BSWin32GameDataSystemUtility : public BSGameDataSystemUtility {
public:
    BSWin32GameDataSystemUtility();
    virtual ~BSWin32GameDataSystemUtility();
    virtual void FindAndRegisterDLC(bool AllowRegisteringDLC);
    virtual void EnumerateDLCPackages(bool aWarnAboutNewDLC);
};
