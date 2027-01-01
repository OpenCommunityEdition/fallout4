#pragma once

class hknpViewer;
class hknpWorld;
struct hknpBodyId;

class hknpViewerColorScheme {
public:
    virtual ~hknpViewerColorScheme();
    virtual unsigned int getBodyColor(const hknpWorld *, hknpBodyId, hknpViewer *) const = 0;
    virtual bool isBodyVisible(const hknpWorld *, hknpBodyId, hknpViewer *) const = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};

class hknpDefaultViewerColorScheme : public hknpViewerColorScheme {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpDefaultViewerColorScheme();
    virtual unsigned int getBodyColor(const hknpWorld *, hknpBodyId, hknpViewer *) const;
    virtual bool isBodyVisible(const hknpWorld *, hknpBodyId, hknpViewer *) const;
    static const unsigned int STATIC_BODY_COLOR;
    static const unsigned int DYNAMIC_BODY_COLOR;
    static const unsigned int KEYFRAMED_BODY_COLOR;
    static const unsigned int TRIGGER_COLOR;
    static const unsigned int DONT_COLLIDE_COLOR;
    unsigned int m_staticBodyColor;  // 0x8
    unsigned int m_dynamicBodyColor;  // 0xc
    unsigned int m_keyframedBodyColor;  // 0x10
    unsigned int m_triggerColor;  // 0x14
    unsigned int m_dontCollideColor;  // 0x18
};
