#pragma once

namespace Scaleform { namespace Render { class Viewport; template <class T> class Rect; template <class T> class Size; }}

namespace Scaleform {

namespace Render {

class Viewport {
public:
    Viewport(const Scaleform::Render::Viewport &arViewport) {
        BufferWidth = arViewport.BufferWidth;
        BufferHeight = arViewport.BufferHeight;
        Left = arViewport.Left;
        Top = arViewport.Top;
        Width = arViewport.Width;
        Height = arViewport.Height;
        Flags = arViewport.Flags;
        ScissorLeft = arViewport.ScissorLeft;
        ScissorTop = arViewport.ScissorTop;
        ScissorWidth = arViewport.ScissorWidth;
        ScissorHeight = arViewport.ScissorHeight;
    }
    Viewport(Scaleform::Render::Size<int>, Scaleform::Render::Rect<int>, unsigned int);
    Viewport(int bw, int bh, int left, int top, int w, int h, unsigned int flags) {
        BufferWidth = bw;
        BufferHeight = bh;
        Top = top;
        Left = left;
        Width = w;
        Height = h;
        Flags = flags;
        ScissorWidth = 0;
        ScissorHeight = 0;
        ScissorLeft = 0;
        ScissorTop = 0;
    }
    Viewport(int, int, int, int, int, int, int, int, int, int, unsigned int);
    Viewport() {
        Height = 1;
        Width = 1;
        BufferWidth = 0;
        BufferHeight = 0;
        Left = 0;
        Top = 0;
        ScissorWidth = 0;
        ScissorHeight = 0;
        ScissorLeft = 0;
        ScissorTop = 0;
        Flags = 0;
    }
    void SetScissorRect(int, int, int, int);
    bool IsValid() const { return BufferWidth != 0 && BufferHeight != 0; }
    bool GetCullRectF(Scaleform::Render::Rect<float> *, bool) const;
    static float scaleX(int aiValue, int aiValue2, float afValue) { return (afValue + 1.0f) * static_cast<float>(aiValue2) * 0.5f; }
    static float scaleY(int aiValue, int aiValue2, float afValue) { return (1.0f - afValue) * static_cast<float>(aiValue2) * 0.5f; }
    bool operator==(const Scaleform::Render::Viewport &arViewport) const {
        return BufferWidth == arViewport.BufferWidth && BufferHeight == arViewport.BufferHeight && Left == arViewport.Left &&
            Top == arViewport.Top && Width == arViewport.Width && Height == arViewport.Height &&
                ScissorLeft == arViewport.ScissorLeft && ScissorTop == arViewport.ScissorTop &&
                    ScissorWidth == arViewport.ScissorWidth && ScissorHeight == arViewport.ScissorHeight && Flags == arViewport.Flags;
    }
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
