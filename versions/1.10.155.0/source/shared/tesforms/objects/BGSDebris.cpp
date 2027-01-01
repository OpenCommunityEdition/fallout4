#include "bscore/bssimplelist.h"
#include "bscore/bsstring.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/bgsdebris.h"

BGSDebris::BGSDebris() {
    SetFormType(DEBR_ID);
}

BGSDebris::~BGSDebris() {
    BGSDebris::ClearData();
}

void BGSDebris::InitializeData() {}

int DebrisSortFunction(BGSDebrisData *apData1, BGSDebrisData *apData2) {
    int iresult = 0;
    if (apData1->cPercentage > apData2->cPercentage)
        iresult = -1;
    else if (apData1->cPercentage < apData2->cPercentage)
        iresult = 1;
    else
        iresult = BSstrcmp(apData1->pFileName, apData2->pFileName);
    return iresult;
}

BGSDebrisData *BGSDebris::AddDebrisData(char acPercentage, const char *apFileName, char acFlags) {
    if (apFileName && acPercentage) {
        unsigned __int64 ilength = BSstrlen(apFileName);
        if (ilength) {
            BGSDebrisData *pdata = new BGSDebrisData;
            pdata->cPercentage = acPercentage;
            pdata->SetFileName(apFileName);
            pdata->cFlags = acFlags;
            AddDebrisData(pdata);
            return pdata;
        }
    }
    return nullptr;
}

void BGSDebrisData::Copy(BGSDebrisData *apCopy) {
    if (apCopy) {
        cPercentage = apCopy->cPercentage;
        SetFileName(apCopy->pFileName);
        cFlags = apCopy->cFlags;
    }
}
