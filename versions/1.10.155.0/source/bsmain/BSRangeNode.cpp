#include <stdlib.h>
#include <string.h>
#include "bscore/bscoremath.h"
#include "bscore/bsstring.h"
#include "bsmain/bsninode.h"
#include "bsmain/bsrangenode.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

BSRangeNode::BSRangeNode() : bEnabled(true), cCurrent(0), cMin(0), cMax(255) {}

BSRangeNode::BSRangeNode(NiNode *apNode) : BSNiNode(apNode, true), bEnabled(true), cCurrent(0), cMin(0), cMax(255) {}

NiObject *BSRangeNode::CreateClone(NiCloningProcess &arCloneData) {
    BSRangeNode *pobj = new BSRangeNode;
    BSNiNode::CopyMembers(pobj, arCloneData);
    pobj->SetMin(cMin);
    pobj->SetMax(cMax);
    pobj->SetCurrent(cCurrent);
    return pobj;
}

void BSRangeNode::CopyMembers(BSRangeNode *pDest, NiCloningProcess &arCloneData) {
    BSNiNode::CopyMembers(pDest, arCloneData);
    pDest->cMin = cMin;
    pDest->cMax = cMax;
    pDest->SetCurrent(cCurrent);
}

void BSRangeNode::LoadBinary(NiStream &arStream) {
    unsigned char cval;
    NiNode::LoadBinary(arStream);
    NiStreamLoadBinary(arStream, cval);
    SetMin(cval);
    NiStreamLoadBinary(arStream, cval);
    SetMax(cval);
    NiStreamLoadBinary(arStream, cval);
    unsigned __int64 read = SetCurrent(cval);
}

void BSRangeNode::LinkObject(NiStream &arStream) {
    NiNode::LinkObject(arStream);
}

void BSRangeNode::SaveBinary(NiStream &arStream) {
    NiNode::SaveBinary(arStream);
    unsigned char ucMin = cMin;
    NiStreamSaveBinary(arStream, ucMin);
    ucMin = cMax;
    NiStreamSaveBinary(arStream, ucMin);
    ucMin = cCurrent;
    NiStreamSaveBinary(arStream, ucMin);
}

bool BSRangeNode::IsEqual(NiObject *apObject) {
    bool bres = NiNode::IsEqual(apObject);
    if (bres)
        bres = cMin == static_cast<BSRangeNode *>(apObject)->cMin && cMax == static_cast<BSRangeNode *>(apObject)->cMax
            && cCurrent == static_cast<BSRangeNode *>(apObject)->cCurrent;
    return bres;
}

bool BSRangeNode::SetCurrent(unsigned char acVal) {
    bool boldEnabled = !(m_uFlags & 1);
    bool bEnabled = acVal >= cMin && acVal <= cMax;
    if (boldEnabled != bEnabled) {
        SetAppCulled(!bEnabled);
        if (pVisibilityChangedCB) {
            pVisibilityChangedCB(this, bEnabled);
        } else if (bEnabled) {
            NiUpdateData kupdatedata;
            Update(kupdatedata);
        }
    }
    return bEnabled;
}

void BSRangeNode::ParseNameForRanges() {
    const char *pRangeDash = GetName().QString();
    unsigned int icurrPos = BSstrlen(pRangeDash);
    unsigned int i = 1;
    for (;;) {
        unsigned char c = pRangeDash[icurrPos - i];
        if (!(static_cast<unsigned char>(c - 48) <= 9 || c == 45))
            break;
        if (i > icurrPos)
            break;
        ++i;
    }
    pRangeDash += icurrPos - i + 1;
    int iminValue = 0;
    int imaxValue = 255;
    const char *pRange = static_cast<const char *>(strstr(pRangeDash, "-"));
    if (pRange) {
        if (pRange != pRangeDash)
            iminValue = atoi(pRangeDash);
        if (pRange[1])
            imaxValue = atoi(&pRange[1]);
    } else if (*pRangeDash) {
        iminValue = atoi(pRangeDash);
        imaxValue = iminValue;
    }
    SetMin(BSMIN(iminValue, imaxValue));
    SetMax(BSMAX(iminValue, imaxValue));
}
