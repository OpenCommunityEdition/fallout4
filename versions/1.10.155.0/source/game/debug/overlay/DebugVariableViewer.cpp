#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bscore/bsttuple.h"
#include "bsdiag/idebugvariablecollection.h"
#include "bsmenu/ibsgraphwidget.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/debugvariableviewer.h"
#include "game/debug/overlay/debugvariableviewer.local.h"
#include "game/debug/overlay/debugvariableviewert.h"
#include "game/debug/overlay/idebugoverlay.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

static float RAD_TO_DEG = 57.295776f;

namespace DebugViewers {

const BSFixedString TextType("Text");

const BSFixedString FloatDistanceType("FloatDistance");

const BSFixedString FloatSpeedType("FloatSpeed");

const BSFixedString FloatAngleType("FloatAngle");

const BSFixedString FloatAngleSpeedType("FloatAngleSpeed");

const BSFixedString NiPoint3SpeedType("NiPoint3Speed");

const BSFixedString NiPoint3EulerType("NiPoint3Euler");

const BSFixedString NiPoint3EulerSpeedType("NiPoint3EulerSpeed");

const BSFixedString FloatDistanceGraphType("FloatDistanceGraph");

const BSFixedString FloatSpeedGraphType("FloatSpeedGraph");

const BSFixedString FloatAngleGraphType("FloatAngleGraph");

const BSFixedString FloatAngleSpeedGraphType("FloatAngleSpeedGraph");

const BSFixedString FloatSpeedStaticGraphType("FloatSpeedStaticGraph");

const BSFixedString FloatAngleStaticGraphType("FloatAngleStaticGraph");

}  // namespace DebugViewers

DebugVariableViewerText::DebugVariableViewerText(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : DebugVariableViewerTyped<const char *>(arOverlay, arName) {
    BSTPoint2<unsigned int> position = BSTPoint2<unsigned int>::ZERO;
    BSTPoint2<unsigned int> dimensions;
    arOverlay.GetDefaultWidgetDimensions(dimensions);
    pTextBox = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), position, dimensions));

    char buffer[260];
    BSsprintf(buffer, sizeof(buffer), "%s: ", VariableName.QString());
    pTextBox->SetText(buffer, false);
}

bool DebugVariableViewerText::Update(const char *const &apText) {
    char buffer[260];
    const char *pname = VariableName.QString();
    BSsprintf(buffer, sizeof(buffer), "%s: %s", pname, apText);
    pTextBox->SetText(buffer, false);
    return true;
}

void DebugVariableViewerText::DoSetEnabled(bool abEnabled) {
    pTextBox->SetColor(abEnabled ? 0xFFFFFFFF : 0xFF808080);
}

DebugVariableViewerText::~DebugVariableViewerText() {
    rOverlay.RemoveWidget(pTextBox);
}

FloatViewer::FloatViewer(IDebugOverlay &arOverlay, const BSFixedString &arName, const BSFixedString &arGraphType)
    : DebugVariableViewerExpandAsGraph<float>(arOverlay, arName, arGraphType) {
}

// The graph is a collection of its own.
void FloatViewer::OnButtonBarClick(unsigned int) {
    if (!spCollection && QGraphType().QLength() > 0) {
        IDebugVariableCollectionManager::QInstance().AddCollection(spCollection);
        spCollection->SetName(VariableName);
        spCollection->AddVariable(VariableName, QGraphType());
    } else {
        IDebugVariableCollectionManager::QInstance().RemoveCollection(spCollection);
        spCollection = nullptr;
    }
}

bool FloatViewer::Update(const float &arValue) {
    bool bres = DebugVariableViewerFormattedString<float>::Update(arValue);
    if (spCollection)
        spCollection->UpdateVariable(VariableName, arValue);
    return bres;
}

void FloatViewer::DoSetEnabled(bool abEnabled) {
    DebugVariableViewerFormattedString<float>::DoSetEnabled(abEnabled);
    if (spCollection)
        spCollection->SetEnable(VariableName, abEnabled);
}

FloatViewer::~FloatViewer() {
}

NiPoint3Viewer::NiPoint3Viewer(IDebugOverlay &arOverlay, const BSFixedString &arName, const BSFixedString &arGraphType, const BSFixedString &arFloatType,
                               bool abShowXY)
    : DebugVariableViewerExpandAsGraph<NiPoint3>(arOverlay, arName, arGraphType), FloatType(arFloatType), bShowXY(abShowXY) {
}

// X and Y as graphs are only useful when they are no angles.
void NiPoint3Viewer::OnButtonBarClick(unsigned int) {
    if (!spCollection && QGraphType().QLength() > 0) {
        IDebugVariableCollectionManager::QInstance().AddCollection(spCollection);
        spCollection->SetName(VariableName);
        if (bShowXY) {
            spCollection->AddVariable(BSFixedString("X"), QGraphType());
            spCollection->AddVariable(BSFixedString("Y"), QGraphType());
        } else {
            spCollection->AddVariable(BSFixedString("X"), FloatType);
            spCollection->AddVariable(BSFixedString("Y"), FloatType);
        }
        spCollection->AddVariable(BSFixedString("Z"), QGraphType());
    } else {
        IDebugVariableCollectionManager::QInstance().RemoveCollection(spCollection);
        spCollection = nullptr;
    }
}

bool NiPoint3Viewer::Update(const NiPoint3 &arValue) {
    bool bres = DebugVariableViewerFormattedString<NiPoint3>::Update(arValue);
    if (spCollection) {
        spCollection->UpdateVariable(BSFixedString("X"), arValue.x);
        spCollection->UpdateVariable(BSFixedString("Y"), arValue.y);
        spCollection->UpdateVariable(BSFixedString("Z"), arValue.z);
    }
    return bres;
}

void NiPoint3Viewer::DoSetEnabled(bool abEnabled) {
    DebugVariableViewerFormattedString<NiPoint3>::DoSetEnabled(abEnabled);
    if (spCollection) {
        spCollection->SetEnable(BSFixedString("X"), abEnabled);
        spCollection->SetEnable(BSFixedString("Y"), abEnabled);
        spCollection->SetEnable(BSFixedString("Z"), abEnabled);
    }
}

FloatDistanceViewer::FloatDistanceViewer(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : FloatViewer(arOverlay, arName, BSFixedString("FloatDistanceGraph")) {
}

void FloatDistanceViewer::PrintText(char *apBuffer, unsigned int aiMaxSize, const float &arValue) {
    BSsprintf(apBuffer, aiMaxSize, "%.2f units", arValue);
}

FloatSpeedViewer::FloatSpeedViewer(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : FloatViewer(arOverlay, arName, BSFixedString("FloatSpeedGraph")) {
}

void FloatSpeedViewer::PrintText(char *apBuffer, unsigned int aiMaxSize, const float &arValue) {
    BSsprintf(apBuffer, aiMaxSize, "%.2f unit/s", arValue);
}

FloatAngleViewer::FloatAngleViewer(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : FloatViewer(arOverlay, arName, BSFixedString("FloatAngleGraph")) {
}

void FloatAngleViewer::PrintText(char *apBuffer, unsigned int aiMaxSize, const float &arValue) {
    BSsprintf(apBuffer, aiMaxSize, "%.2f degrees", arValue * RAD_TO_DEG);
}

FloatAngleSpeedViewer::FloatAngleSpeedViewer(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : FloatViewer(arOverlay, arName, BSFixedString("FloatAngleSpeedGraph")) {
}

void FloatAngleSpeedViewer::PrintText(char *apBuffer, unsigned int aiMaxSize, const float &arValue) {
    BSsprintf(apBuffer, aiMaxSize, "%.2f deg/s", arValue * RAD_TO_DEG);
}

NiPoint3SpeedViewer::NiPoint3SpeedViewer(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : NiPoint3Viewer(arOverlay, arName, BSFixedString("FloatSpeedGraph"), BSFixedString("FloatSpeed"), true) {
}

void NiPoint3SpeedViewer::PrintText(char *apBuffer, unsigned int aiMaxSize, const NiPoint3 &arValue) {
    BSsprintf(apBuffer, aiMaxSize, "(%.2f, %.2f, %.2f) unit/s", arValue.x, arValue.y, arValue.z);
}

NiPoint3EulerViewer::NiPoint3EulerViewer(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : NiPoint3Viewer(arOverlay, arName, BSFixedString("FloatAngleGraph"), BSFixedString("FloatAngle"), false) {
}

void NiPoint3EulerViewer::PrintText(char *apBuffer, unsigned int aiMaxSize, const NiPoint3 &arValue) {
    BSsprintf(apBuffer, aiMaxSize, "(%.2f, %.2f, %.2f) degrees", arValue.x * RAD_TO_DEG, arValue.y * RAD_TO_DEG, arValue.z * RAD_TO_DEG);
}

NiPoint3EulerSpeedViewer::NiPoint3EulerSpeedViewer(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : NiPoint3Viewer(arOverlay, arName, BSFixedString("FloatAngleSpeedGraph"), BSFixedString("FloatAngleSpeed"), false) {
}

void NiPoint3EulerSpeedViewer::PrintText(char *apBuffer, unsigned int aiMaxSize, const NiPoint3 &arValue) {
    BSsprintf(apBuffer, aiMaxSize, "(%.2f, %.2f, %.2f) deg/s", arValue.x * RAD_TO_DEG, arValue.y * RAD_TO_DEG, arValue.z * RAD_TO_DEG);
}

RescalingGraphWidgetHelper::RescalingGraphWidgetHelper(float afMinX, float afStepX, float afMinY, float afStepY, bool abSymetric)
    : fMinX(afMinX), fStepX(afStepX), fMinY(afMinY), fStepY(afStepY), bSymetric(abSymetric), bEnabled(true) {
}

void RescalingGraphWidgetHelper::Setup(IBSGraphWidget &arGraphWidget) {
    pGraph = &arGraphWidget;
    pGraph->SetExtents(fMinX, 0.0f, fStepX, fMinY, bSymetric ? -fMinY : 0.0f, fStepY);
    pGraph->SetDrawBackground(false, true, true);
}

// The scale grows with the values, in whole steps.
void RescalingGraphWidgetHelper::Update(const BSTArray<BSTTuple<float, unsigned int> > &arDataPoints) {
    if (!pGraph)
        return;

    pGraph->Clear();
    if (arDataPoints.QSize() > 1) {
        float fgraphMaxY = 0.0f;
        BSTArray<BSTPoint2<float> > dataForGraph;
        for (unsigned int i = 0; i < arDataPoints.QSize(); ++i) {
            dataForGraph.Add(BSTPoint2<float>(static_cast<float>(i), arDataPoints[i].First));
            if (fabs(arDataPoints[i].First) > fgraphMaxY)
                fgraphMaxY = fabs(arDataPoints[i].First);
        }

        fgraphMaxY = ceilf(fgraphMaxY / fStepY) * fStepY;
        if (fgraphMaxY <= fMinY)
            fgraphMaxY = fMinY;
        pGraph->SetExtents(BSMAX(fMinX, static_cast<float>(arDataPoints.QSize())), 0.0f, fStepX, fgraphMaxY, bSymetric ? -fgraphMaxY : 0.0f, fStepY);
        pGraph->SetLineColor(bEnabled ? 0xFFFFFFFF : 0xFF808080);
        pGraph->PlotLine(dataForGraph);

        // A point with a color is a vertical line.
        BSTArray<BSTPoint2<float> > line(2, 2);
        for (unsigned int i = 0; i < arDataPoints.QSize(); ++i) {
            if (arDataPoints[i].Second != 0) {
                line[0].x = static_cast<float>(i);
                line[1].x = static_cast<float>(i);
                line[0].y = fgraphMaxY;
                line[1].y = bSymetric ? -fgraphMaxY : 0.0f;
                pGraph->SetLineColor(bEnabled ? arDataPoints[i].Second : 0xFF808080);
                pGraph->PlotLine(line);
            }
        }
    }
}

void RescalingGraphWidgetHelper::SetEnabled(bool abEnabled) {
    if (pGraph)
        pGraph->SetLineColor(abEnabled ? 0xFFFFFFFF : 0xFF808080);
    bEnabled = abEnabled;
}

bool RescalingGraphWidgetHelper::QEnabled() const {
    return bEnabled;
}

FloatGraphViewer::FloatGraphViewer(IDebugOverlay &arOverlay, const BSFixedString &arName, float afMinY, float afStepY, bool abSymetric)
    : DebugVariableViewerTyped<float>(arOverlay, arName), GraphHelper(100.0f, 10.0f, afMinY, afStepY, abSymetric) {
    BSTPoint2<unsigned int> position = BSTPoint2<unsigned int>::ZERO;
    BSTPoint2<unsigned int> defaultDimensions;
    arOverlay.GetDefaultWidgetDimensions(defaultDimensions);
    BSTPoint2<unsigned int> dimensions = defaultDimensions;
    pText = static_cast<IBSTextWidget *>(
        arOverlay.AddWidget(InterfaceStrings::QTextWidget(), position, BSTPoint2<unsigned int>(defaultDimensions.x - 25, defaultDimensions.y)));
    pText->SetText(arName, false);

    dimensions.x = defaultDimensions.x - 20;
    dimensions.y = 50;
    position.x += 20;
    position.y += defaultDimensions.y + 10;
    pGraph = static_cast<IBSGraphWidget *>(arOverlay.AddWidget(InterfaceStrings::QGraphWidget(), position, dimensions));
    GraphHelper.Setup(*pGraph);
}

// The name and the value are above the graph of the last 100 values.
bool FloatGraphViewer::Update(const float &arValue) {
    char buffer[260];
    BSsprintf(buffer, sizeof(buffer), "%s: ", VariableName.QString());
    unsigned int uilength = BSstrlen(buffer);
    PrintText(buffer + uilength, sizeof(buffer) - uilength, arValue);
    pText->SetText(buffer, false);

    DataPointsA.Add(BSTTuple<float, unsigned int>(ConvertValue(arValue), 0));
    if (DataPointsA.QSize() > 100)
        DataPointsA.Remove(0, 1);

    GraphHelper.Update(DataPointsA);
    return true;
}

FloatGraphViewer::~FloatGraphViewer() {
    rOverlay.RemoveWidget(pText);
    rOverlay.RemoveWidget(pGraph);
}

void FloatGraphViewer::DoSetEnabled(bool abEnabled) {
    pText->SetColor(abEnabled ? 0xFFFFFFFF : 0xFF808080);
    GraphHelper.SetEnabled(abEnabled);
}

void FloatGraphViewer::Notify(unsigned int aiNotifyEvent) {
    if (!DataPointsA.QEmpty())
        DataPointsA[DataPointsA.QSize() - 1].Second = aiNotifyEvent;
}

float FloatGraphViewer::ConvertValue(float afValue) {
    return afValue;
}

FloatDistanceGraphViewer::FloatDistanceGraphViewer(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : FloatGraphViewer(arOverlay, arName, 10.0f, 5.0f, false) {
}

void FloatDistanceGraphViewer::PrintText(char *apBuffer, unsigned int aiMaxSize, float afValue) {
    BSsprintf(apBuffer, aiMaxSize, "%.2f unit/s", afValue);
}

FloatSpeedGraphViewer::FloatSpeedGraphViewer(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : FloatGraphViewer(arOverlay, arName, 100.0f, 50.0f, false) {
}

void FloatSpeedGraphViewer::PrintText(char *apBuffer, unsigned int aiMaxSize, float afValue) {
    BSsprintf(apBuffer, aiMaxSize, "%.2f unit/s", afValue);
}

FloatAngleSpeedGraphViewer::FloatAngleSpeedGraphViewer(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : FloatGraphViewer(arOverlay, arName, 180.0f, 90.0f, true) {
}

void FloatAngleSpeedGraphViewer::PrintText(char *apBuffer, unsigned int aiMaxSize, float afValue) {
    BSsprintf(apBuffer, aiMaxSize, "%.2f degrees/s", afValue * RAD_TO_DEG);
}

float FloatAngleSpeedGraphViewer::ConvertValue(float afValue) {
    return afValue * RAD_TO_DEG;
}

FloatAngleGraphViewer::FloatAngleGraphViewer(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : FloatGraphViewer(arOverlay, arName, 180.0f, 90.0f, true) {
}

void FloatAngleGraphViewer::PrintText(char *apBuffer, unsigned int aiMaxSize, float afValue) {
    float fangle = afValue;
    BSWrap(fangle, -NI_PI, NI_PI);
    BSsprintf(apBuffer, aiMaxSize, "%.2f degrees", fangle * RAD_TO_DEG);
}

float FloatAngleGraphViewer::ConvertValue(float afValue) {
    float fret = afValue * RAD_TO_DEG;
    BSWrap(fret, -180.0f, 180.0f);
    return fret;
}

StaticGraphViewer::StaticGraphViewer(IDebugOverlay &arOverlay, const BSFixedString &arName, float afMinY, float afStepY, bool abSymetric)
    : DebugVariableViewerTyped<BSTArray<BSTTuple<float, unsigned int> > >(arOverlay, arName), GraphHelper(1.0f, 1.0f, afMinY, afStepY, abSymetric) {
    BSTPoint2<unsigned int> defaultDimensions;
    arOverlay.GetDefaultWidgetDimensions(defaultDimensions);
    BSTPoint2<unsigned int> dimensions(defaultDimensions.x - 20, 50);
    BSTPoint2<unsigned int> position(20, defaultDimensions.y + 10);
    pGraph = static_cast<IBSGraphWidget *>(arOverlay.AddWidget(InterfaceStrings::QGraphWidget(), position, dimensions));
    GraphHelper.Setup(*pGraph);
}

bool StaticGraphViewer::Update(const BSTArray<BSTTuple<float, unsigned int> > &arValue) {
    BSTArray<BSTTuple<float, unsigned int> > dataCopy(arValue.QSize());
    for (unsigned int i = 0; i < arValue.QSize(); ++i)
        dataCopy.Add(ConvertValue(arValue[i].First), arValue[i].Second);
    GraphHelper.Update(dataCopy);
    return true;
}

StaticGraphViewer::~StaticGraphViewer() {
    rOverlay.RemoveWidget(pGraph);
}

void StaticGraphViewer::DoSetEnabled(bool abEnabled) {
    pGraph->SetLineColor(abEnabled ? 0xFFFFFFFF : 0xFF808080);
}

FloatAngleStaticGraphViewer::FloatAngleStaticGraphViewer(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : StaticGraphViewer(arOverlay, arName, 180.0f, 90.0f, true) {
}

float FloatAngleStaticGraphViewer::ConvertValue(float afValue) {
    float fret = afValue * RAD_TO_DEG;
    BSWrap(fret, -180.0f, 180.0f);
    return fret;
}

FloatSpeedStaticGraphViewer::FloatSpeedStaticGraphViewer(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : StaticGraphViewer(arOverlay, arName, 100.0f, 50.0f, false) {
}

float FloatSpeedStaticGraphViewer::ConvertValue(float afValue) {
    return afValue;
}

namespace {

AutoRegisterViewer<const char *, DebugVariableViewerText> autoRegisterText(DebugViewers::TextType);

AutoRegisterViewer<float, FloatDistanceViewer> autoRegisterFloatDistance(DebugViewers::FloatDistanceType);

AutoRegisterViewer<float, FloatSpeedViewer> autoRegisterFloatSpeed(DebugViewers::FloatSpeedType);

AutoRegisterViewer<float, FloatAngleViewer> autoRegisterFloatAngle(DebugViewers::FloatAngleType);

AutoRegisterViewer<float, FloatAngleSpeedViewer> autoRegisterFloatAngleSpeed(DebugViewers::FloatAngleSpeedType);

AutoRegisterViewer<NiPoint3, NiPoint3SpeedViewer> autoRegisterNiPoint3Speed(DebugViewers::NiPoint3SpeedType);

AutoRegisterViewer<NiPoint3, NiPoint3EulerViewer> autoRegisterNiPoint3Angle(DebugViewers::NiPoint3EulerType);

AutoRegisterViewer<NiPoint3, NiPoint3EulerSpeedViewer> autoRegisterNiPoint3AngleSpeed(DebugViewers::NiPoint3EulerSpeedType);

AutoRegisterViewer<float, FloatDistanceGraphViewer> autoRegisterFloatDistanceGraph(DebugViewers::FloatDistanceGraphType);

AutoRegisterViewer<float, FloatSpeedGraphViewer> autoRegisterFloatSpeedGraph(DebugViewers::FloatSpeedGraphType);

AutoRegisterViewer<float, FloatAngleGraphViewer> autoRegisterFloatAngleGraph(DebugViewers::FloatAngleGraphType);

AutoRegisterViewer<float, FloatAngleSpeedGraphViewer> autoRegisterFloatAngleSpeedGraph(DebugViewers::FloatAngleSpeedGraphType);

AutoRegisterViewer<BSTArray<BSTTuple<float, unsigned int> >, FloatSpeedStaticGraphViewer> autoRegisterFloatSpeedStaticGraph(DebugViewers::FloatSpeedStaticGraphType);

AutoRegisterViewer<BSTArray<BSTTuple<float, unsigned int> >, FloatAngleStaticGraphViewer> autoRegisterFloatAngleStaticGraph(DebugViewers::FloatAngleStaticGraphType);

}  // namespace
