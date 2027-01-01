#include "bscore/bssimplelist.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/niformarray.h"
#include "shared/tesforms/gameplay/bgscamerapath.h"
#include "shared/tesforms/gameplay/bgscamerapathmanager.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"

extern BGSCameraPathManager *pCameraPathManager;
extern __declspec(thread) MEM_CONTEXT etMemContextS;

SettingT<INISettingCollection> bDebugCameraPathSelection("bDebugCameraPathSelection:Camera", false);

BGSCameraPath::~BGSCameraPath() {
    BGSCameraPath::ClearData();
    if (!TESDataHandler::QInstance().GetClearingData()) {
        BGSCameraPath *pnextpath = GetParentPath();
        if (pnextpath) {
            if (pnextpath->pChildPaths)
                pnextpath->RemoveChildAtIndex(pnextpath->pChildPaths->GetIndexForForm(this));
        } else {
            NiFormArray *parray = pCameraPathManager->GetRootPathArray();
            if (parray) {
                unsigned int iindex = parray->GetIndexForForm(this);
                if (iindex != 0xFFFFFFFF) {
                    BGSCameraPath *pretpath = static_cast<BGSCameraPath *>(parray->GetFormAt(iindex + 1));
                    if (pretpath)
                        pretpath->SetPrevPath(GetPrevPath());
                    parray->RemoveAt(iindex);
                    parray->Compact();
                }
            }
        }
    }
    if (pChildPaths) {
        unsigned int i = pChildPaths->GetSize();
        if (i) {
            for (unsigned int iretval = 0; iretval < i; ++iretval) {
                BGSCameraPath *child;
                if (pChildPaths)
                    child = dynamic_cast<BGSCameraPath *>(pChildPaths->GetFormAt(iretval));
                else
                    child = 0;
                if (child) {
                    child->SetParentPath(0);
                    delete child;
                }
            }
        }
        delete pChildPaths;
    }
}

void BGSCameraPath::InitializeData() {
    data.cFlags = 0;
    pParentPath = 0;
    pPrevPath = 0;
}

NiFormArray *BGSCameraPath::CreateChildArray() {
    AutoMemContext memContext(MC_DEBUG_SYSTEM, true, __FILE__, __LINE__);
    NiFormArray *pChildPaths2 = pChildPaths;
    if (!pChildPaths) {
        pChildPaths2 = new NiFormArray;
        pChildPaths = pChildPaths2;
    }
    return pChildPaths2;
}

bool BGSCameraPath::GetAllowNoShots() {
    return ((data.cFlags >> 7)) ? true : false;
}

void BGSCameraPath::SetAllowNoShots(bool abVal) {
    if (abVal)
        data.cFlags |= 0x80;
    else
        data.cFlags &= ~0x80;
}

bool BGSCameraPath::GetRandomPaths() {
    return (data.cFlags & 0x40) ? true : false;
}

void BGSCameraPath::SetRandomPaths(bool abVal) {
    if (abVal)
        data.cFlags |= 0x40;
    else
        data.cFlags &= ~0x40;
}

bool BGSCameraPath::GetZoomDefault() {
    return (data.cFlags & 1) == 0 && (data.cFlags & 2) == 0;
}

void BGSCameraPath::SetZoomDefault() {
    data.cFlags &= ~0x3;
}

bool BGSCameraPath::GetZoomDisable() {
    return ((data.cFlags & 1)) ? true : false;
}

bool BGSCameraPath::GetZoomShotList() {
    return (data.cFlags & 2) ? true : false;
}

void BGSCameraPath::SetZoomShotList() {
    data.cFlags &= ~0x1;
    data.cFlags |= 2;
}

void BGSCameraPath::MoveShot(BGSCameraShot *apShot, bool abUp) {
    if (apShot) {
        bool bdone = false;
        BSSimpleList<BGSCameraShot *> *pprev = nullptr;
        for (BSSimpleList<BGSCameraShot *> *pnode = &ShotList; pnode && !pnode->IsEmpty() && !bdone; pnode = pnode->GetNext()) {
            if (pnode->GetItem() == apShot) {
                if (abUp) {
                    if (pprev) {
                        pnode->SetItem(pprev->GetItem());
                        pprev->SetItem(apShot);
                    }
                } else {
                    BSSimpleList<BGSCameraShot *> *pnext = pnode->GetNext();
                    if (pnext) {
                        pnode->SetItem(pnext->GetItem());
                        pnext->SetItem(apShot);
                    }
                }
                bdone = true;
            }
            pprev = pnode;
        }
    }
}

unsigned int BGSCameraPath::GetChildCount() {
    return pChildPaths ? pChildPaths->GetSize() : 0;
}

BGSCameraPath *BGSCameraPath::GetChildByIndex(unsigned int aiIndex) {
    if (pChildPaths)
        return dynamic_cast<BGSCameraPath *>(pChildPaths->GetFormAt(aiIndex));
    return 0;
}

unsigned int BGSCameraPath::GetIndexForChild(BGSCameraPath *apChild) {
    return pChildPaths ? pChildPaths->GetIndexForForm(apChild) : 0xFFFFFFFF;
}

void BGSCameraPath::InsertChildAtIndex(unsigned int aiIndex, BGSCameraPath *apNewChild) {
    if (!apNewChild)
        return;
    if (!pChildPaths)
        pChildPaths = new NiFormArray;
    if (aiIndex == 0xFFFFFFFF)
        aiIndex = pChildPaths->GetSize() + 1;
    apNewChild->SetParentPath(this);
    if (aiIndex) {
        BGSCameraPath *pretpath = 0;
        if (pChildPaths)
            pretpath = dynamic_cast<BGSCameraPath *>(pChildPaths->GetFormAt(aiIndex - 1));
        apNewChild->SetPrevPath(pretpath);
    } else {
        apNewChild->SetPrevPath(0);
    }
    BGSCameraPath *pChild = 0;
    if (pChildPaths)
        pChild = dynamic_cast<BGSCameraPath *>(pChildPaths->GetFormAt(aiIndex));
    BGSCameraPath *pNext = pChild;
    if (pNext)
        pNext->SetPrevPath(apNewChild);
    pChildPaths->InsertFormAt(aiIndex, apNewChild);
}

void BGSCameraPath::RemoveChild(BGSCameraPath *apChild) {
    if (apChild && pChildPaths)
        RemoveChildAtIndex(pChildPaths->GetIndexForForm(apChild));
}

bool BGSCameraPath::ContainsChild(BGSCameraPath *apChild) {
    if (apChild) {
        if (apChild == this)
            return true;
        unsigned int i = 0;
        if (pChildPaths)
            i = pChildPaths->GetSize();
        for (unsigned int iretval = 0; iretval < i; ++iretval) {
            BGSCameraPath *pretpath = pChildPaths ? dynamic_cast<BGSCameraPath *>(pChildPaths->GetFormAt(iretval)) : 0;
            if (pretpath && pretpath->ContainsChild(apChild))
                return true;
        }
        return false;
    }
    return false;
}
