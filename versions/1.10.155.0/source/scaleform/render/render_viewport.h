#pragma once

namespace Scaleform { namespace Render { class Viewport; template <class T> class Rect; template <class T> class Size; }}

namespace Scaleform {

namespace Render {

class Viewport {
public:
    Viewport(const Scaleform::Render::Viewport &);
    Viewport(Scaleform::Render::Size<int>, Scaleform::Render::Rect<int>, unsigned int);
    Viewport(int bw, int bh, int left, int top, int w, int h, unsigned int flags);
    Viewport(int, int, int, int, int, int, int, int, int, int, unsigned int);
    Viewport();
    void SetScissorRect(int, int, int, int);
    bool IsValid() const { return BufferWidth != 0 && BufferHeight != 0; }
    bool GetCullRectF(Scaleform::Render::Rect<float> *, bool) const;
    static float scaleX(int, int, float);
    static float scaleY(int, int, float);
    bool operator==(const Scaleform::Render::Viewport &) const;
    bool operator!=(const Scaleform::Render::Viewport &) const;
    void SetStereoViewport(unsigned int);
    int BufferWidth;  // 0x0
    int BufferHeight;  // 0x4
    int Left;  // 0x8
    int Top;  // 0xc
    int Width;  // 0x10
    int Height;  // 0x14
    int ScissorLeft;  // 0x18
    int ScissorTop;  // 0x1c
    int ScissorWidth;  // 0x20
    int ScissorHeight;  // 0x24
    unsigned int Flags;  // 0x28
};

}  // namespace Render

}  // namespace Scaleform
