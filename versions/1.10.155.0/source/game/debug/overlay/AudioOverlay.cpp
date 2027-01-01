#include <float.h>
#include <functional>
#include "bsaudio/bsaudiodebugdata.h"
#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bsisoundcategory.h"
#include "bsaudio/bsisoundoutputmodel.h"
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstpoint2.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bstexturearray.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/bstinterpolator.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bsmusic/bsimusictype.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/wildcard.h"
#include "game/debug/overlay/audiooverlay.local.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/widgettabgroup.h"
#include "game/misc/bgsimpactmanager.h"
#include "havok/animation/animation/mapper/hkaskeletonmapperutils.local.h"
#include "shared/tesforms/gameplay/bgsacousticspace.h"
#include "shared/tesforms/gameplay/bgsreverbparameters.h"
#include "shared/tesforms/gameplay/bgssoundcategorysnapshot.h"

namespace BSAudioUtil { float MillibelsToDecibels(const unsigned short &ausrMillibels); }
namespace BSMusicManager { const BSIMusicType *QCurrentMusic(); }
namespace FilePathUtilities { bool SplitExt(const char *, BSStaticStringT<260> &, BSStaticStringT<260> &); }
namespace FilePathUtilities { bool SplitPath(const char *apFilePath, BSStaticStringT<260> &arsDirName, BSStaticStringT<260> &arsFileName); }
namespace TESAudio { BSString GetActiveDuckingTypes(); }
namespace TESAudio { const BGSSoundCategorySnapshot *QActiveCategorySnapshot(); }
namespace TESAudio { BGSAcousticSpace *QCurrentAcousticSpace(); }
namespace TESAudio { BSFixedString QTAOFilterText(); }
#undef BS_FILE
#define BS_FILE "Debug\\Overlay\\AudioOverlay.cpp"
namespace WildCard { bool Match(const char *apString, const char *apPattern, unsigned int auiFlags); }

namespace {

const BSFixedString AudioOverlay::NameS("AudioOverlay");

AutoRegisterCreator<AudioOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerAudioOverlay(AudioOverlay::NameS);

const char *pTabNamesAC[] = {"Active Sounds", "Audio Cache", "Impact History"};

const char *pSysDataLabels[] = {"Acoustic Space:", "Reverb Type:", "Music Type:", "Category Snap:", "Active Ducking Schemes:", "Name Filter:"};

const unsigned int uiAOT_NUM_ROWS = 20;
const unsigned int uiAO_TOP_WIDGET_WIDTH = 216;
const unsigned int uiAO_TOP_VALUE_LINES = 4;
const unsigned int uiAO_FADE_TIME_MS = 3000;

const unsigned int uiAOT_COLUMN_HEADER_HT = BasicOverlay::uiBUTTONH;

const unsigned int uiAOT_ROW_HT = BasicOverlay::uiBUTTONH;

const unsigned int uiAO_BASIC_OVERLAY_HEADER_HT = BasicOverlay::uiBUTTONH * 5;

const unsigned int uiAO_FILTER_BUTTON_BAR_HT = BasicOverlay::uiBUTTONH;

const unsigned int uiAO_LOG_LEVEL_BUTTON_BAR_HT = BasicOverlay::uiBUTTONH;

const unsigned int uiAO_CACHE_PAGE_BUTTON_BAR_HT = BasicOverlay::uiBUTTONH;

const unsigned int uiAO_TAB_CONTROL_HT = BasicOverlay::uiBUTTONH;

const unsigned int uiAO_TOTAL_HT =
    uiAO_BASIC_OVERLAY_HEADER_HT + uiAO_TAB_CONTROL_HT + uiAO_FILTER_BUTTON_BAR_HT + uiAOT_COLUMN_HEADER_HT + uiAOT_NUM_ROWS * uiAOT_ROW_HT;

const AudioOverlayColumnInfo ColInfoNameC(350, "Name", IBSTextWidget::ALIGNMENT_LEFT);
const AudioOverlayColumnInfo ColInfoVolumeC(50, "Vol.Mult", IBSTextWidget::ALIGNMENT_RIGHT);
const AudioOverlayColumnInfo ColInfoStaticAttenC(50, "St.Atten", IBSTextWidget::ALIGNMENT_RIGHT);
const AudioOverlayColumnInfo ColInfoSystemAttenC(50, "Sys.Atten", IBSTextWidget::ALIGNMENT_RIGHT);
const AudioOverlayColumnInfo ColInfoDistanceAttenC(50, "Dist.Atten", IBSTextWidget::ALIGNMENT_RIGHT);
const AudioOverlayColumnInfo ColInfoCatAttenC(50, "Cat.Atten", IBSTextWidget::ALIGNMENT_RIGHT);
const AudioOverlayColumnInfo ColInfoCurrentDistC(50, "Dist", IBSTextWidget::ALIGNMENT_RIGHT);
const AudioOverlayColumnInfo ColInfoAttenRangeC(90, "Atten Range", IBSTextWidget::ALIGNMENT_RIGHT);
const AudioOverlayColumnInfo ColInfoLoopTypeC(30, "Lp", IBSTextWidget::ALIGNMENT_RIGHT);
const AudioOverlayColumnInfo ColInfoDimTypeC(30, "Dim", IBSTextWidget::ALIGNMENT_RIGHT);
const AudioOverlayColumnInfo ColInfoPctTypeC(50, "Pct", IBSTextWidget::ALIGNMENT_RIGHT);
const AudioOverlayColumnInfo ColInfoIDTypeC(50, "ID", IBSTextWidget::ALIGNMENT_RIGHT);
const AudioOverlayColumnInfo ColInfoOutputModelC(200, "Output Model", IBSTextWidget::ALIGNMENT_LEFT);
const AudioOverlayColumnInfo ColInfoCategoryC(200, "Category", IBSTextWidget::ALIGNMENT_LEFT);
const AudioOverlayColumnInfo ColCacheNameC(300, "Name", IBSTextWidget::ALIGNMENT_LEFT);
const AudioOverlayColumnInfo ColCacheSizeC(50, "Size", IBSTextWidget::ALIGNMENT_LEFT);
const AudioOverlayColumnInfo ColInfoMat1C(167, "Mat 1", IBSTextWidget::ALIGNMENT_LEFT);
const AudioOverlayColumnInfo ColInfoMat2C(99, "Mat 2", IBSTextWidget::ALIGNMENT_LEFT);
const AudioOverlayColumnInfo ColInfoIDataSetC(167, "IDataSet", IBSTextWidget::ALIGNMENT_LEFT);
const AudioOverlayColumnInfo ColInfoIDataC(167, "IData", IBSTextWidget::ALIGNMENT_LEFT);

const BSTPoint2<unsigned int> OverlayPositionC(50, 50);

const BSTPoint2<unsigned int> OverlayDimensionC(1300, uiAO_TOTAL_HT);

const BSTPoint2<unsigned int> TabControlPositionC(0, uiAO_BASIC_OVERLAY_HEADER_HT);

const BSTPoint2<unsigned int> TabControlDimensionC(1300, uiAO_TOTAL_HT - uiAO_BASIC_OVERLAY_HEADER_HT);

const BSTPoint2<unsigned int> FilterBarDimensionC(200, uiAO_FILTER_BUTTON_BAR_HT);

const BSTPoint2<unsigned int> LogLevelTextDimensionC(100, uiAO_LOG_LEVEL_BUTTON_BAR_HT);

const BSTPoint2<unsigned int> LogLevelBarDimensionC(150, uiAO_LOG_LEVEL_BUTTON_BAR_HT);

const BSTPoint2<unsigned int> CachePageTextDimensionC(100, uiAO_LOG_LEVEL_BUTTON_BAR_HT);

const BSTPoint2<unsigned int> CachePageBarDimensionC(150, uiAO_LOG_LEVEL_BUTTON_BAR_HT);

const BasicOverlay::CInfo AudioOverlayCInfoC(AudioOverlay::NameS, OverlayPositionC, OverlayDimensionC);

const char *pFootPrefix = "FST";
const char *pVoiceString1 = "sound/voice";
const char *pVoiceString2 = "sound\\voice";

const size_t uiFootPrefixLen = BSstrlen(pFootPrefix);

bool IsLoop(const BSAudioDebugDataEntry &aData) {
    return (aData.uiSoundTypeFlags & 0x3800) != 0;
}

bool IsFoot(const BSAudioDebugDataEntry &aData) {
    return BSstrnicmp(aData.sDebugID, pFootPrefix, uiFootPrefixLen) == 0;
}

bool IsVoice(const BSFixedString &arDebugID) {
    return BSstristr(arDebugID, pVoiceString1) || BSstristr(arDebugID, pVoiceString2);
}

bool PassesCategoryFilter(const BSAudioDebugDataEntry &arData, ActiveSoundTab::AST_FILTER_ID aeFilter) {
    bool bretval = false;
    unsigned int uisoundFlags = arData.uiSoundTypeFlags;
    switch (aeFilter) {
    case ActiveSoundTab::AST_FILTER_ALL:
        bretval = true;
        break;
    case ActiveSoundTab::AST_FILTER_2D:
        bretval = (uisoundFlags & 2) ? true : false;
        break;
    case ActiveSoundTab::AST_FILTER_3D:
        bretval = (uisoundFlags & 1) ? true : false;
        break;
    case ActiveSoundTab::AST_FILTER_LOOP:
        bretval = IsLoop(arData);
        break;
    case ActiveSoundTab::AST_FILTER_FOOTSTEP:
        bretval = IsFoot(arData);
        break;
    case ActiveSoundTab::AST_FILTER_VOICE:
        bretval = IsVoice(arData.sDebugID);
        break;
    case ActiveSoundTab::AST_FILTER_OTHER:
        bretval = !IsLoop(arData) && !IsFoot(arData) && !IsVoice(arData.sDebugID);
        break;
    }
    return bretval;
}

bool PassesNameFilter(const BSFixedString &arsDisplayName) {
    const char *ptoParse = TESAudio::QTAOFilterText().QString();
    if (ptoParse) {
        const size_t bufSize = BSstrlen(ptoParse) + 1;
        if (bufSize > 1) {
            bool passes = false;
            MemoryManager::AutoScrapBuffer buf(bufSize, 8);
            char *ptokenizedLine = static_cast<char *>(buf.QPtr());
            BSstrcpy(ptokenizedLine, bufSize, ptoParse);

            char *ptokContext = nullptr;
            char *pcurToken = BSstrtok(ptokenizedLine, ", ", &ptokContext);
            while (!passes && pcurToken) {
                passes = WildCard::Match(arsDisplayName, pcurToken, 0);
                pcurToken = BSstrtok(nullptr, ", ", &ptokContext);
            }
            return passes;
        }
    }
    return true;
}

// A name that is short enough for the table: that of the file, and for voices also its folder.
BSFixedString CreateDisplayName(const BSFixedString &arsDebugID) {
    BSFixedString displayName(arsDebugID);
    if (IsVoice(arsDebugID)) {
        char buf[260];
        const char *pstring = arsDebugID.QString();
        const char *pstart = nullptr;
        const char *pdot = nullptr;
        int islashesFound = 0;
        for (int i = arsDebugID.QLength() - 1; i >= 0 && !pstart; --i) {
            switch (pstring[i]) {
            case '.':
                if (!pdot)
                    pdot = pstring + i;
                break;
            case '/':
            case '\\':
                ++islashesFound;
                if (islashesFound == 2)
                    pstart = pstring + i + 1;
                break;
            }
        }

        if (pstart) {
            if (!pdot)
                pdot = pstring + arsDebugID.QLength();
            BSstrncpy(buf, pstart, pdot - pstart);
            displayName = buf;
        }
    } else {
        BSStaticStringT<260> dummy;
        BSStaticStringT<260> filenamePlusExt;
        BSStaticStringT<260> filename;
        FilePathUtilities::SplitPath(arsDebugID, dummy, filenamePlusExt);
        FilePathUtilities::SplitExt(filenamePlusExt, filename, dummy);
        if (filename.QLength() > 0)
            displayName = filename.QString();
    }
    return displayName;
}

void AttenToWidget(IBSTextWidget &arWidget, const unsigned short ausAtten) {
    char buf[20];
    BSsprintf(buf, sizeof(buf), "-%.1f", BSAudioUtil::MillibelsToDecibels(ausAtten));
    arWidget.SetText(buf, false);
}

void DistAttenToWidget(IBSTextWidget &arWidget, const unsigned short ausAtten, bool abHasDistance) {
    if (abHasDistance)
        AttenToWidget(arWidget, ausAtten);
    else
        arWidget.SetText("N/A", false);
}

void FloatToWidget(IBSTextWidget &arWidget, const float afValue, const unsigned int uiPlaces) {
    if (afValue < FLT_MAX) {
        char fmt[8];
        char buf[32];
        BSsprintf(fmt, sizeof(fmt), "%%.%uf", BSMIN(uiPlaces, 5u));
        BSsprintf(buf, sizeof(buf), fmt, afValue);
        arWidget.SetText(buf, false);
    } else {
        arWidget.SetText("INF", false);
    }
}

void AttenDistancesToWidget(IBSTextWidget &arWidget, const float afMinDist, const float afMaxDist) {
    char minbuf[40];
    char maxbuf[40];
    char outBuf[256];

    if (afMinDist < FLT_MAX)
        BSsprintf(minbuf, sizeof(minbuf), "%.0f", afMinDist);
    else
        BSstrcpy(minbuf, sizeof(minbuf), "INF");

    if (afMaxDist < FLT_MAX)
        BSsprintf(maxbuf, sizeof(maxbuf), "%.0f", afMaxDist);
    else
        BSstrcpy(maxbuf, sizeof(maxbuf), "INF");

    BSsprintf(outBuf, sizeof(outBuf), "%s / %s", minbuf, maxbuf);
    arWidget.SetText(outBuf, false);
}

void LoopTypeToWidget(IBSTextWidget &arWidget, const unsigned int auiTypeFlags) {
    if (auiTypeFlags & 0x3800) {
        if (auiTypeFlags & 0x1000)
            arWidget.SetText("LF", false);
        else if (auiTypeFlags & 0x2000)
            arWidget.SetText("LS", false);
        else
            arWidget.SetText("L", false);
    } else {
        arWidget.SetText("", false);
    }
}

void DimTypeToWidget(IBSTextWidget &arWidget, const unsigned int auiTypeFlags) {
    if (auiTypeFlags & 1)
        arWidget.SetText("3D", false);
    else if (auiTypeFlags & 4)
        arWidget.SetText("2DR", false);
    else
        arWidget.SetText("2D", false);
}

void CharStarToWidget(IBSTextWidget &arWidget, const char *apText) {
    if (!apText)
        arWidget.SetText("", false);
    else
        arWidget.SetText(apText, false);
}

void ByteSizeToKbWidget(IBSTextWidget &arWidget, const unsigned int auiSize) {
    char buf[40];
    BSsprintf(buf, sizeof(buf), "%ukb", auiSize / 1024);
    arWidget.SetText(buf, false);
}

void UIntToWidget(IBSTextWidget &arWidget, const unsigned int auiVal) {
    char buf[40];
    BSsprintf(buf, sizeof(buf), "%u", auiVal);
    arWidget.SetText(buf, false);
}

AudioOverlayImpactHarvester::AudioOverlayImpactHarvester(AudioOverlayTable &arTable) : rTable(arTable), uiCurrentRow(0) {
}

AudioOverlayDataRow::AudioOverlayDataRow(const BSScrapArray<AudioOverlayColumnInfo> &arColumnInfosA, BSGUIOverlay &arParent,
                                         BSGUIWidget::Info aInfo, unsigned int auiRowFontSize, WidgetTabGroup::Tab *apTabGroupTab) {
    unsigned int uicolumnCount = arColumnInfosA.QSize();
    RowCells.SetAllocSize(uicolumnCount);
    for (unsigned int ui = 0; ui < uicolumnCount; ++ui) {
        aInfo.Dimensions.x = arColumnInfosA[ui].uiWidth;
        IBSTextWidget *pwidget = static_cast<IBSTextWidget *>(arParent.AddWidget(InterfaceStrings::QTextWidget(), aInfo));
        pwidget->SetAlignment(arColumnInfosA[ui].eAlignment);
        pwidget->SetFontSize(auiRowFontSize);
        RowCells.Add(pwidget);
        if (apTabGroupTab)
            apTabGroupTab->Add(pwidget);
        aInfo.Position.x += arColumnInfosA[ui].uiWidth;
    }
}

void ActiveSoundTab::Update(bool abCurrent) {
    if (abCurrent && BSAudioManager::QInstance().QDebugDataReady()) {
        BSAudioDebugData &pdata = BSAudioManager::QInstance().QDebugData();
        if (pdata.QDataType() == BSAudioDebug::PLAYING) {
            unsigned __int64 uiupdateTime = appTimer.QTimeMS();
            pdata.QSoundArray().ForEach([this, &uiupdateTime](const BSAudioDebugDataEntry &arData) -> BSContainer::ForEachResult {
                BSFixedString sdisplayName = CreateDisplayName(arData.sDebugID);
                if (PassesCategoryFilter(arData, eActiveFilter) && PassesNameFilter(sdisplayName))
                    UpdateActiveSound(arData, sdisplayName, uiupdateTime);
                return BSContainer::Continue;
            });

            // Sounds that have ended turn red, and go after a while.
            unsigned int uicurrentIndex = 0;
            RowMetadata.ForEach([&uiupdateTime, this, &uicurrentIndex](ActiveSoundRowMetadata &arData) -> BSContainer::ForEachResult {
                unsigned __int64 uiage = uiupdateTime - arData.uiTimestamp;
                if (uiage > 0) {
                    if (uiage > uiAO_FADE_TIME_MS) {
                        Table.ClearRow(uicurrentIndex);
                        arData.uiSoundID = 0xFFFFFFFF;
                    } else if (!arData.bIsRed) {
                        Table.UpdateRow(uicurrentIndex, [](IBSTextWidget &arCellText, const unsigned int) { arCellText.SetColor(0xFF0000); });
                        arData.bIsRed = true;
                    }
                }
                ++uicurrentIndex;
                return BSContainer::Continue;
            });
        }
        BSAudioManager::QInstance().ResetDebugData();
        BSAudioManager::QInstance().CollectDebugData(BSAudioDebug::PLAYING);
    }
}

void ActiveSoundTab::UpdateActiveSound(const BSAudioDebugDataEntry &arData, const BSFixedString &arsDisplayName,
                                       const unsigned __int64 auiUpdateTime) {
    unsigned int uirowIndex = GetRowIndex(arData.uiSoundID);
    if (uirowIndex != 0xFFFFFFFF) {
        Table.UpdateRow(uirowIndex, [&arData, &arsDisplayName](IBSTextWidget &arCellText, const unsigned int auiColumn) {
            UpdateTableCell(arData, arsDisplayName, arCellText, auiColumn);
        });
        RowMetadata[uirowIndex].uiSoundID = arData.uiSoundID;
        RowMetadata[uirowIndex].uiTimestamp = auiUpdateTime;
        RowMetadata[uirowIndex].bIsRed = false;
    }
}

void ActiveSoundTab::SetFilter(const AST_FILTER_ID aeFilter) {
    BSASSERT(931, aeFilter < AST_FILTER_COUNT, "AudioOverlay: Invalid sound filter specified.");
    eActiveFilter = aeFilter;
    Table.Clear();
    for (unsigned int ur = 0; ur < RowMetadata.QSize(); ++ur)
        RowMetadata[ur].uiSoundID = 0xFFFFFFFF;
}

void ActiveSoundTab::FilterButtonCallback(const IBSButtonBar::PressResult &arResult) {
    static_cast<AudioOverlay *>(arResult.pOverlay)->SetFilter(static_cast<AST_FILTER_ID>(arResult.uiCallbackValue));
}

void AudioCacheTab::ChangePage(bool abNext) {
    if (abNext)
        ++uiPage;
    else if (uiPage > 0)
        --uiPage;
    UpdatePageDisplay();
}

void AudioCacheTab::UpdatePageDisplay() {
    char buf[5];
    BSsprintf(buf, sizeof(buf), "%u", uiPage + 1);
    pPageTextWidget->SetText(buf, false);
}

void AudioCacheTab::PageButtonCallback(const IBSButtonBar::PressResult &arResult) {
    static_cast<AudioOverlay *>(arResult.pOverlay)->ChangeCachePage(arResult.uiCallbackValue == ACT_PAGEBTN_DOWN);
}

void ImpactHistoryTab::Update(bool abCurrent) {
    if (abCurrent) {
        AudioOverlayImpactHarvester harvester(Table);
        BGSImpactManager::QInstance().HarvestDebugData(harvester);
    }
}

void ImpactHistoryTab::ChangeLogLevel(bool abIncrease) {
    BGSImpactManager::QInstance().ChangeDebugLogLevel(abIncrease);
    SetLogLevelTextWidget();
}

void ImpactHistoryTab::SetLogLevelTextWidget() {
    BGSImpactManager::ISDD_LOG_LEVEL elogLevel = BGSImpactManager::QInstance().GetDebugLogLevel();
    switch (elogLevel) {
    case 0:
        pLogLevelTextWidget->SetText("LogLvl: Quiet", false);
        break;
    case 1:
        pLogLevelTextWidget->SetText("LogLvl: Medium", false);
        break;
    case 2:
        pLogLevelTextWidget->SetText("LogLvl: Verbose", false);
        break;
    default:
        pLogLevelTextWidget->SetText("LogLvl: Unknown?", false);
        break;
    }
}

void ImpactHistoryTab::LogLevelButtonCallback(const IBSButtonBar::PressResult &arResult) {
    bool bchangeIsIncrease = arResult.uiCallbackValue == IHT_LOGBTN_INCREASE;
    static_cast<AudioOverlay *>(arResult.pOverlay)->ChangeLogLevel(bchangeIsIncrease);
}

AudioOverlay::~AudioOverlay() {
    delete pTabGroup;
    pTabGroup = nullptr;

    BSAudioManager::QInstance().DisableDebugOutput();
    BGSImpactManager::QInstance().DisableDebugDataCollection();
}

void AudioOverlay::Update() {
    BasicOverlay::Update();
    UpdateSystemData();
    if (QShown() && pTabGroup)
        pTabGroup->QCurrentTab()->Update(true);
}

void AudioOverlay::SetFilter(const ActiveSoundTab::AST_FILTER_ID aeFilter) {
    pActiveSoundTab->SetFilter(aeFilter);
}

void AudioOverlay::ChangeLogLevel(bool abIncrease) {
    pImpactHistoryTab->ChangeLogLevel(abIncrease);
}

void AudioOverlay::ChangeCachePage(bool abNext) {
    pCacheTab->ChangePage(abNext);
}

void AudioOverlay::ShowHide() {
    pTabGroup->ShowHide(!QMinimized());
}

void AudioOverlay::CalcDimensions(BSTPoint2<unsigned int> &arSize) {
    arSize = QSize();
    if (QMinimized())
        arSize[1] = uiAO_BASIC_OVERLAY_HEADER_HT;
}

void AudioOverlay::UpdateSystemData() {
    const BGSAcousticSpace *pcurrentSpace = TESAudio::QCurrentAcousticSpace();
    pTopValues[AOTD_ACOUSTIC_SPACE]->SetText(pcurrentSpace ? pcurrentSpace->GetFormEditorID() : "None", false);

    const BGSReverbParameters *preverb = pcurrentSpace ? pcurrentSpace->GetReverbType() : nullptr;
    pTopValues[AOTD_REVERB_TYPE]->SetText(preverb ? preverb->GetFormEditorID() : "Default", false);

    char buf[512];
    const BSIMusicType *pmusicType = BSMusicManager::QCurrentMusic();
    if (pmusicType) {
        BSsprintf(buf, sizeof(buf), "%s [P:%u]", pmusicType->GetDebugName(), pmusicType->QPriority());
        pTopValues[AOTD_MUS]->SetText(buf, false);
    } else {
        pTopValues[AOTD_MUS]->SetText("None", false);
    }

    const BGSSoundCategorySnapshot *psnapshot = TESAudio::QActiveCategorySnapshot();
    if (psnapshot) {
        BSsprintf(buf, sizeof(buf), "%s [P:%u]", psnapshot->GetFormEditorID(), psnapshot->QPriority());
        pTopValues[AOTD_SNAPSHOT]->SetText(buf, false);
    } else {
        pTopValues[AOTD_SNAPSHOT]->SetText("None", false);
    }

    BSString duckingStr = TESAudio::GetActiveDuckingTypes();
    pTopValues[AOTD_DUCKING]->SetText(duckingStr.QLength() > 0 ? duckingStr.QString() : "None", false);

    BSFixedString sfilterText = TESAudio::QTAOFilterText();
    if (sfilterText.QLength() > 0)
        pTopValues[AOTD_NAME_FILTER]->SetText(sfilterText, false);
    else
        pTopValues[AOTD_NAME_FILTER]->SetText("*", false);
}

void AudioOverlayTable::UpdateRow(const unsigned int auiRowIndex, const std::function<void(IBSTextWidget &, unsigned int)> &arUpdator) {
    TableRows[auiRowIndex].Update(arUpdator);
}

void AudioOverlayTable::ShowHide(bool abShow) {
    for (unsigned int uc = 0; uc < ColumnHeaders.QSize(); ++uc)
        ColumnHeaders[uc].ShowHide(abShow);
    for (unsigned int ur = 0; ur < TableRows.QSize(); ++ur)
        TableRows[ur].ShowHide(abShow);
}

void AudioOverlayTable::Clear() {
    for (unsigned int ur = 0; ur < TableRows.QSize(); ++ur)
        ClearRow(ur);
}

void AudioOverlayDataRow::ShowHide(bool abShow) {
    for (unsigned int uc = 0; uc < RowCells.QSize(); ++uc)
        RowCells[uc]->SetVisible(abShow);
}

void AudioOverlayDataRow::Clear() {
    for (unsigned int uc = 0; uc < RowCells.QSize(); ++uc)
        RowCells[uc]->SetText("", false);
}

}  // namespace
