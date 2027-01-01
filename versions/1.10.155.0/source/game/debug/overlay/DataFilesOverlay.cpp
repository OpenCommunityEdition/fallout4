#include "bscore/bscoretypes.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bsdevices/usereventdefines.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsoverlaymanager.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/menucursor.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/datafilesoverlay.local.h"
#include "game/debug/overlay/listbox.h"
#include "game/debug/overlay/xdpagesetting.h"
#include "game/misc/main.h"
#include "shared/fileio/tesfile.h"

namespace PluginsFile { bool WriteOut(const BSTArray<TESFile *> &); }
namespace UserEvents { const BSFixedString &QClick(); }
namespace PluginsFile { bool WriteOut(const BSTArray<TESFile *> &); }
extern SettingT<DPageSettingCollection> iStartPosX;
extern SettingT<DPageSettingCollection> iStartPosY;
namespace PluginsFile { bool WriteOut(const BSTArray<TESFile *> &); }
#undef BS_FILE
#define BS_FILE "Debug\\Overlay\\DataFilesOverlay.cpp"
static unsigned int uiColWidthA[3] = {60, 250, 60};
static const char *pNameA[3] = {"Checked", "File Name", "Loaded"};
const unsigned int DataFilesOverlay::uiREGWIDTH = 370;
const unsigned int DataFilesOverlay::uiREGHEIGHT = 600;
const unsigned int DataFilesOverlay::uiLEFTX = 2;
DataFilesOverlay *DataFilesOverlay::pInstance = nullptr;

const BSFixedString DataFilesOverlay::NameS("DataFiles");

SettingT<DPageSettingCollection> DataFilesOverlay::iStartPosX("iX:DataFiles", 30);

SettingT<DPageSettingCollection> DataFilesOverlay::iStartPosY("iY:DataFiles", 30);

BasicOverlay::CInfo DataFilesOverlay::CreateInfo(NameS, BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(uiREGWIDTH, uiREGHEIGHT));

AutoRegisterCreator<DataFilesOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerDataFilesOverlay(DataFilesOverlay::NameS);

DataFilesOverlay::~DataFilesOverlay() {
    if (pInstance == this)
        pInstance = nullptr;
    delete pFileList;
}

// One column each for the mark, the name, and whether the file is in use.
void DataFilesOverlay::UpdateFileText() {
    BSStringT<char, -1, DynamicMemoryManagementPol> listtextA[3];
    bool bfirst = true;
    FilesA.ForEach([&bfirst, &listtextA](TESFile *apFile) {
        for (unsigned int i = 0; i < 3; ++i) {
            if (!bfirst)
                listtextA[i] += "\n";

            switch (i) {
            case 0:
                listtextA[i] += apFile->GetChecked() ? "[ X ]" : "[    ]";
                break;
            case 1:
                listtextA[i] += apFile->GetFilename();
                break;
            case 2:
                listtextA[i] += apFile->IsCompiledFile() ? "Loaded" : " ";
                break;
            }
        }
        bfirst = false;
        return BSContainer::Continue;
    });

    for (unsigned int i = 0; i < 3; ++i)
        pFileList->SetText(i, listtextA[i]);
}

void DataFilesOverlay::DoSetPosition() {
    iStartPosX.IntR() = QInfo().Position.x;
    iStartPosY.IntR() = QInfo().Position.y;
}

void DataFilesOverlay::Update() {
    UpdateFileText();
}
