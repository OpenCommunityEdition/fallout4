#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/debugvariableviewer.h"
#include "game/debug/overlay/debugvariableviewert.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class IBSGraphWidget;
class IBSTextWidget;
class IDebugOverlay;

class DebugVariableViewerText : public DebugVariableViewerTyped<const char *> {
public:
    DebugVariableViewerText(IDebugOverlay &, const BSFixedString &);
    virtual bool Update(const char *const &apText);
    virtual void DoSetEnabled(bool abEnabled);
    virtual ~DebugVariableViewerText();
private:
    IBSTextWidget *pTextBox;
};

class FloatViewer : public DebugVariableViewerExpandAsGraph<float> {
public:
    FloatViewer(IDebugOverlay &arOverlay, const BSFixedString &arName, const BSFixedString &arGraphType);
    virtual void OnButtonBarClick(unsigned int);
    virtual bool Update(const float &arValue);
    virtual void DoSetEnabled(bool abEnabled);
    virtual ~FloatViewer();
};

class NiPoint3Viewer : public DebugVariableViewerExpandAsGraph<NiPoint3> {
public:
    NiPoint3Viewer(IDebugOverlay &arOverlay, const BSFixedString &arName, const BSFixedString &arGraphType,
                   const BSFixedString &arFloatType, bool abShowXY);
    virtual void OnButtonBarClick(unsigned int);
    virtual bool Update(const NiPoint3 &arValue);
    virtual void DoSetEnabled(bool abEnabled);
private:
    BSFixedString FloatType;
    bool bShowXY;
};

class FloatDistanceViewer : public FloatViewer {
public:
    FloatDistanceViewer(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual void PrintText(char *apBuffer, unsigned int aiMaxSize, const float &arValue);
};

class FloatSpeedViewer : public FloatViewer {
public:
    FloatSpeedViewer(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual void PrintText(char *apBuffer, unsigned int aiMaxSize, const float &arValue);
};

class FloatAngleViewer : public FloatViewer {
public:
    FloatAngleViewer(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual void PrintText(char *apBuffer, unsigned int aiMaxSize, const float &arValue);
};

class FloatAngleSpeedViewer : public FloatViewer {
public:
    FloatAngleSpeedViewer(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual void PrintText(char *apBuffer, unsigned int aiMaxSize, const float &arValue);
};

class NiPoint3SpeedViewer : public NiPoint3Viewer {
public:
    NiPoint3SpeedViewer(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual void PrintText(char *apBuffer, unsigned int aiMaxSize, const NiPoint3 &arValue);
};

class NiPoint3EulerViewer : public NiPoint3Viewer {
public:
    NiPoint3EulerViewer(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual void PrintText(char *apBuffer, unsigned int aiMaxSize, const NiPoint3 &arValue);
};

class NiPoint3EulerSpeedViewer : public NiPoint3Viewer {
public:
    NiPoint3EulerSpeedViewer(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual void PrintText(char *apBuffer, unsigned int aiMaxSize, const NiPoint3 &arValue);
};

class RescalingGraphWidgetHelper {
public:
    RescalingGraphWidgetHelper(float afMinX, float afStepX, float afMinY, float afStepY, bool abSymetric);
    void Setup(IBSGraphWidget &arGraphWidget);
    void Update(const BSTArray<BSTTuple<float, unsigned int> > &);
    void SetEnabled(bool abEnabled);
    bool QEnabled() const;
private:
    IBSGraphWidget *pGraph;
    float fMinX;
    float fStepX;
    float fMinY;
    float fStepY;
    bool bSymetric;
    bool bEnabled;
};

class FloatGraphViewer : public DebugVariableViewerTyped<float> {
public:
    FloatGraphViewer(IDebugOverlay &, const BSFixedString &, float, float, bool);
    virtual bool Update(const float &);
    virtual ~FloatGraphViewer();
    virtual void DoSetEnabled(bool abEnabled);
    virtual void Notify(unsigned int aiNotifyEvent);
    virtual void PrintText(char *, unsigned int, float) = 0;
    virtual float ConvertValue(float afValue);
private:
    IBSTextWidget *pText;
    IBSGraphWidget *pGraph;
    RescalingGraphWidgetHelper GraphHelper;
    BSTArray<BSTTuple<float, unsigned int> > DataPointsA;
};

class FloatDistanceGraphViewer : public FloatGraphViewer {
public:
    FloatDistanceGraphViewer(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual void PrintText(char *apBuffer, unsigned int aiMaxSize, float afValue);
};

class FloatSpeedGraphViewer : public FloatGraphViewer {
public:
    FloatSpeedGraphViewer(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual void PrintText(char *apBuffer, unsigned int aiMaxSize, float afValue);
};

class FloatAngleSpeedGraphViewer : public FloatGraphViewer {
public:
    FloatAngleSpeedGraphViewer(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual void PrintText(char *apBuffer, unsigned int aiMaxSize, float afValue);
    virtual float ConvertValue(float afValue);
};

class FloatAngleGraphViewer : public FloatGraphViewer {
public:
    FloatAngleGraphViewer(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual void PrintText(char *apBuffer, unsigned int aiMaxSize, float afValue);
    virtual float ConvertValue(float afValue);
};

class StaticGraphViewer : public DebugVariableViewerTyped<BSTArray<BSTTuple<float, unsigned int> > > {
public:
    StaticGraphViewer(IDebugOverlay &, const BSFixedString &, float, float, bool);
    virtual bool Update(const BSTArray<BSTTuple<float, unsigned int> > &);
    virtual ~StaticGraphViewer();
    virtual void DoSetEnabled(bool abEnabled);
    virtual float ConvertValue(float) = 0;
private:
    IBSGraphWidget *pGraph;
    RescalingGraphWidgetHelper GraphHelper;
};

class FloatAngleStaticGraphViewer : public StaticGraphViewer {
public:
    FloatAngleStaticGraphViewer(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual float ConvertValue(float afValue);
};

class FloatSpeedStaticGraphViewer : public StaticGraphViewer {
public:
    FloatSpeedStaticGraphViewer(IDebugOverlay &arOverlay, const BSFixedString &arName);
    virtual float ConvertValue(float afValue);
};
