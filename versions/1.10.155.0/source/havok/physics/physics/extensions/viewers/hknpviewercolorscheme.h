#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hknpViewer;
class hknpWorld;
struct hknpBodyId;

class hknpViewerColorScheme {
public:
    virtual ~hknpViewerColorScheme() {}
    virtual unsigned int getBodyColor(const hknpWorld *, hknpBodyId, hknpViewer *) const = 0;
    virtual bool isBodyVisible(const hknpWorld *, hknpBodyId, hknpViewer *) const = 0;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpViewerColorScheme);
};

class hknpDefaultViewerColorScheme : public hknpViewerColorScheme {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpDefaultViewerColorScheme);
    hknpDefaultViewerColorScheme();
    virtual unsigned int getBodyColor(const hknpWorld *, hknpBodyId, hknpViewer *) const;
    virtual bool isBodyVisible(const hknpWorld *, hknpBodyId, hknpViewer *) const;
    static const unsigned int STATIC_BODY_COLOR;
    static const unsigned int DYNAMIC_BODY_COLOR;
    static const unsigned int KEYFRAMED_BODY_COLOR;
    static const unsigned int TRIGGER_COLOR;
    static const unsigned int DONT_COLLIDE_COLOR;
    unsigned int m_staticBodyColor;
    unsigned int m_dynamicBodyColor;
    unsigned int m_keyframedBodyColor;
    unsigned int m_triggerColor;
    unsigned int m_dontCollideColor;
};
