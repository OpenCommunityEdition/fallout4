#pragma once
#include "bscore/bscoremessage.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstfactory.h"
#include "game/debug/overlay/idebugoverlay.h"

class IDebugOverlay;

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\debug\\overlay\\DebugVariableViewer.h"

// Shows one variable of a debug overlay.
class DebugVariableViewer {
protected:
    DebugVariableViewer(IDebugOverlay &arOverlay, const BSFixedString &arName) : rOverlay(arOverlay), VariableName(arName),
                        bEnabled(true) {}
private:
    DebugVariableViewer(const DebugVariableViewer &);
    const DebugVariableViewer &operator=(const DebugVariableViewer &);
protected:
    virtual void DoSetEnabled(bool) {}
public:
    virtual ~DebugVariableViewer() {}

    void SetEnabled(bool abEnabled) {
        DoSetEnabled(abEnabled);
        bEnabled = abEnabled;
    }

    virtual void Notify(unsigned int) {}
    const BSFixedString &QName() const { return VariableName; }
    bool QEnabled() const { return bEnabled; }
protected:
    IDebugOverlay &rOverlay;
    BSFixedString VariableName;
private:
    bool bEnabled;
};

struct DebugVariableViewerFactory {
    virtual ~DebugVariableViewerFactory() {}
    virtual DebugVariableViewer *Create(IDebugOverlay &, const BSFixedString &) const = 0;
    virtual bool UpdateVariable(DebugVariableViewer &, const void *, unsigned int) const = 0;
};

typedef BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, BSTSingletonImplicit> DebugVariableViewerFactoryManager;

template <class T>
class DebugVariableViewerTyped : public DebugVariableViewer {
public:
    virtual bool Update(const T &) = 0;
    DebugVariableViewerTyped(IDebugOverlay &arOverlay, const BSFixedString &arName) : DebugVariableViewer(arOverlay, arName) {}
};

template <class T, class Viewer>
struct DebugVariableViewerTypedFactory : public DebugVariableViewerFactory {
    virtual DebugVariableViewer *Create(IDebugOverlay &arOverlay, const BSFixedString &arName) const {
        return new Viewer(arOverlay, arName);
    }

    virtual bool UpdateVariable(DebugVariableViewer &arViewer, const void *apRawValue, unsigned int aiRawValueSize) const {
        bool bresult = false;
        BSASSERT(160, apRawValue, "nullptr value ptr");
        if (aiRawValueSize == sizeof(T))
            bresult = static_cast<DebugVariableViewerTyped<T> &>(arViewer).Update(*static_cast<const T *>(apRawValue));
        return bresult;
    }
};

// A global object of this type makes the viewer known under the name of the type that it shows.
template <class T, class Viewer>
struct AutoRegisterViewer : public AutoRegisterFactory<DebugVariableViewerTypedFactory<T, Viewer>, DebugVariableViewerFactoryManager> {
    AutoRegisterViewer(const BSFixedString &arType)
        : AutoRegisterFactory<DebugVariableViewerTypedFactory<T, Viewer>, DebugVariableViewerFactoryManager>(arType) {}
};

// The names of the viewers that are always there.
namespace DebugViewers {

extern const BSFixedString TextType;
extern const BSFixedString FloatDistanceType;
extern const BSFixedString FloatSpeedType;
extern const BSFixedString FloatAngleType;
extern const BSFixedString FloatAngleSpeedType;
extern const BSFixedString NiPoint3SpeedType;
extern const BSFixedString NiPoint3EulerType;
extern const BSFixedString NiPoint3EulerSpeedType;
extern const BSFixedString FloatDistanceGraphType;
extern const BSFixedString FloatSpeedGraphType;
extern const BSFixedString FloatAngleGraphType;
extern const BSFixedString FloatAngleSpeedGraphType;
extern const BSFixedString FloatSpeedStaticGraphType;
extern const BSFixedString FloatAngleStaticGraphType;

}  // namespace DebugViewers
