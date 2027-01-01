#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bsanimationgraphvisitation.h"
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bstexturearray.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/idebugtext.h"
#include "bsmenu/idebugtextdefs.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/wildcard.h"
#include "game/ai/actor.h"
#include "game/debug/debugtextpages/debugtextanimation.h"
#include "game/debug/debugtextpages/debugtextanimation.local.h"
#include "game/debug/debugtextpages/idebugtextpage.h"
#include "gamebryo/corelibs/nianimation/nicontrollermanager.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphstringdata.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "Debug\\DebugTextPages\\DebugTextAnimation.cpp"
namespace {

enum SUB_PAGES_ANIM {
    SUB_PAGE_ANIM_POPPINGDEBUG,
    SUB_PAGE_ANIM_GRAPH_NODE,
    SUB_PAGE_ANIM_GRAPH_VAR,
    SUB_PAGE_ANIM_GRAPH_EVT,
    SUB_PAGE_ANIM_SUBGRAPH_DEBUG,
    SUB_PAGE_ANIM_SYNC,
    SUB_PAGE_ANIM_MOVEMENT_SPEEDS,
    SUB_PAGE_ANIM_DEPENDENTMANAGER,
    SUB_PAGE_ANIM_GRAPH_HORSE,
    SUB_PAGE_ANIM_OBJECTS,
    SUB_PAGE_ANIM_FACE,
    SUB_PAGE_ANIM_COUNT,
};

}
namespace {

SUB_PAGES_ANIM eSubPage = SUB_PAGE_ANIM_GRAPH_NODE;

}
bool DebugTextAnimation::bDefaultFilter = true;

SettingT<INISettingCollection> bShowOnlyChannels("bShowOnlyChannels:General", false);

SettingT<INISettingCollection> sDebugHorseVar1("sDebugHorseVar1:Debug", "Speed");

SettingT<INISettingCollection> sDebugHorseVar2("sDebugHorseVar2:Debug", "SpeedSampled");

SettingT<INISettingCollection> sDebugHorseVar3("sDebugHorseVar3:Debug", "Direction");

SettingT<INISettingCollection> sDebugHorseVar4("sDebugHorseVar4:Debug", "TurnDelta");

SettingT<INISettingCollection> sDebugHorseVar5("sDebugHorseVar5:Debug", "fTwistDirection");

SettingT<INISettingCollection> sDebugHorseVar6("sDebugHorseVar6:Debug", "");

SettingT<INISettingCollection> sDebugHorseVar7("sDebugHorseVar7:Debug", "");

SettingT<INISettingCollection> sDebugHorseVar8("sDebugHorseVar8:Debug", "");

SettingT<INISettingCollection> sDebugHorseVar9("sDebugHorseVar9:Debug", "");

SettingT<INISettingCollection> sDebugHorseVar10("sDebugHorseVar10:Debug", "");

IDebugTextPage *DebugTextAnimation::_DTPFactory::_FactoryNew(TESObjectREFR *apRefr) {
    return new DebugTextAnimation(apRefr);
}

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextAnimation, "Animation")

DebugTextAnimation::AnimEventSink DebugTextAnimation::EventSinkS;

DebugTextAnimation::AnimEventSink DebugTextAnimation::EventSinkHorseS;

BSTArray<BSFixedString> DebugTextAnimation::VariableFilterAS;

BSTArray<BSFixedString> DebugTextAnimation::VariableFilterHorseAS;

namespace {

SettingT<INISettingCollection> fAnimEventFadeTimeG("fanimEventFadeTime:Animation", 1.0f);

SettingT<INISettingCollection> bShowAnimEventOrderG("bShowAnimEventOrder:Animation", false);

NodeNamesVisitor::NodeNamesVisitor(IDebugText &arDebugText, int anFlags)
    : BSAnimGraphVisit::BShkbVisitor(anFlags), rDebugText(arDebugText), iLineLeft(-1), iLineRight(-1), iDepth(0), iDisplayEnterEvents(0), iDisplayExitEvents(0),
      fWeight(1.0f), fColorScale(1.0f) {
    cEnterList[0] = '\0';
    cExitList[0] = '\0';
}

// The deeper a node is, the more spaces are before its name.
void NodeNamesVisitor::IncrementDepth() {
    if (iDepth < 24)
        ++iDepth;
    memset(cDepthStr, ' ', iDepth);
    cDepthStr[iDepth] = '\0';
}

VariableVisitor::VariableVisitor(int anFlags) : BSAnimGraphVisit::BShkbVisitor(anFlags) {
}

const BSTArray<VariableVisitor::Info> &VariableVisitor::QVarInfoA() const {
    return VarInfoA;
}

VariableVisitor::Info::Info(const char *apVarName, hkbVariableInfo::VariableType aeTypeInfo, int aiVal) : pVarName(apVarName), TypeInfo(aeTypeInfo), iVal(aiVal) {
}

}  // namespace

DebugTextAnimation::AnimEventSink::AnimEventSink() {
}

void DebugTextAnimation::AnimEventSink::Clean() {
    RemoveExpiredEvents(GraphEventA);
}

void DebugTextAnimation::AnimEventSink::Update(float afTimeDelta) {
    UpdateEventTime(afTimeDelta, GraphEventA);
}

void DebugTextAnimation::AnimEventSink::UpdateEventTime(float afTimeDelta, BSTArray<EventData> &arEventA) {
    for (EventData &revent : arEventA)
        revent.fLifeTime += afTimeDelta;
}

void DebugTextAnimation::CatMoveModeString(char *apString, const int aiSize, unsigned short aiMoveMode) {
    if (aiMoveMode & 0x40)
        strcat_s(apString, aiSize, "Walk ");
    if (aiMoveMode & 0x80)
        strcat_s(apString, aiSize, "Run ");
    if (aiMoveMode & 0x100)
        strcat_s(apString, aiSize, "Sprint ");
    if (aiMoveMode & 0x400)
        strcat_s(apString, aiSize, "Swim ");
    if (aiMoveMode & 0x10)
        strcat_s(apString, aiSize, "TurnLeft ");
    if (aiMoveMode & 0x20)
        strcat_s(apString, aiSize, "TurnRight ");
    if (aiMoveMode & 0x1)
        strcat_s(apString, aiSize, "Forward ");
    if (aiMoveMode & 0x2)
        strcat_s(apString, aiSize, "Backward ");
    if (aiMoveMode & 0x4)
        strcat_s(apString, aiSize, "Left ");
    if (aiMoveMode & 0x8)
        strcat_s(apString, aiSize, "Right ");
}

namespace {

RenderNodeInfoFunctor::RenderNodeInfoFunctor(IDebugText &arDebugText, const TESRace *apRace, bool abPrintNames)
    : rDebugText(arDebugText), pRace(apRace), bPrintNames(abPrintNames), bSuccessful(false) {
}

}  // namespace

int DebugTextAnimation::GetNumSubPages() {
    return 11;
}

namespace {

RenderBehaviorVariableInfoFunctor::RenderBehaviorVariableInfoFunctor(IDebugText &arDebugText, BSAnimationGraphManager &arManager, bool abPrintNames)
    : rDebugText(arDebugText), rManager(arManager), uiCount(0), bHasGraphs(false), bPrintNames(abPrintNames) {
}

const BSFixedString DefaultFilterSC("*");

}  // namespace

void DebugTextAnimation::ClearVariableFilters() {
    VariableFilterAS.Clear(true);
    bDefaultFilter = false;
}

bool DebugTextAnimation::FilteredVar(const BSFixedString &arVariableName) {
    bool bmatched = false;
    if (eSubPage == SUB_PAGE_ANIM_GRAPH_HORSE) {
        for (unsigned int ui = 0; ui < VariableFilterHorseAS.QSize() && !bmatched; ++ui)
            bmatched = WildCard::Match(arVariableName, VariableFilterHorseAS[ui], 0);
    } else {
        for (unsigned int ui = 0; ui < VariableFilterAS.QSize() && !bmatched; ++ui)
            bmatched = WildCard::Match(arVariableName, VariableFilterAS[ui], 0);
    }
    return bmatched;
}

void DebugTextAnimation::RenderVariableFilterString(IDebugText &arDebugText) const {
    char filterStr[260] = {0};
    if (VariableFilterAS.QEmpty()) {
        BSstrcpy(filterStr, sizeof(filterStr), "Empty");
    } else {
        for (unsigned int ui = 0; ui < VariableFilterAS.QSize(); ++ui) {
            if (ui > 0)
                BSstrcat(filterStr, sizeof(filterStr), " OR ");
            BSstrcat(filterStr, sizeof(filterStr), VariableFilterAS[ui]);
        }
    }
    arDebugText.PrintLine(DTL_LEFT, DTJ_LEFT, "Current variable filter: %s", filterStr);
}

// All three columns go on in the same line.
void DebugTextAnimation::LevelColumnLines(IDebugText &arDebugText) {
    unsigned int uihighestLine = 0;
    for (unsigned int ui = 0; ui < DTL_COUNT; ++ui)
        uihighestLine = BSMAX(uihighestLine, static_cast<unsigned int>(arDebugText.GetCurrentLine(static_cast<DEBUGTEXT_LOCATION>(ui))));
    for (unsigned int ui = 0; ui < DTL_COUNT; ++ui) {
        while (arDebugText.GetCurrentLine(static_cast<DEBUGTEXT_LOCATION>(ui)) < uihighestLine)
            arDebugText.PrintLine(static_cast<DEBUGTEXT_LOCATION>(ui), DTJ_LEFT, "");
    }
}

namespace {

RenderClipVariableInfo::RenderClipVariableInfo(IDebugText &arDebugText, const BSAnimationGraphManager &arManager) : rDebugText(arDebugText), rManager(arManager) {
}

RenderPoppingDebugInfoFunctor::RenderPoppingDebugInfoFunctor(IDebugText &arDebugText, BSAnimationGraphManager &arAnimGraphManager,
                                                             const BSTArray<DebugTextAnimation::AnimEventSink::EventData> &arEventA, const Actor *apActor)
    : rDebugText(arDebugText), rAnimGraphManager(arAnimGraphManager), rEventA(arEventA), pActor(apActor), pRace(apActor ? apActor->GetVisualsRace() : nullptr) {
}

}  // namespace
