#pragma once

namespace Scaleform { namespace Render { class Color; class Cxform; }}

namespace Scaleform {

namespace Render {

class Cxform {
public:
    enum NoInitType {
        NoInit,
    };
    Cxform(Scaleform::Render::Color);
    Cxform(Scaleform::Render::Cxform::NoInitType) {}
    Cxform();
    void Append(const Scaleform::Render::Cxform &);
    void Append_NonOpt(const Scaleform::Render::Cxform &);
    void Prepend(const Scaleform::Render::Cxform &);
    void Prepend_NonOpt(const Scaleform::Render::Cxform &);
    Scaleform::Render::Color Transform(const Scaleform::Render::Color) const;
    void SetToAppend(const Scaleform::Render::Cxform &, const Scaleform::Render::Cxform &);
    void SetToAppend_NonOpt(const Scaleform::Render::Cxform &, const Scaleform::Render::Cxform &);
    void Normalize();
    void Normalize_NonOpt();
    void GetAsFloat2x4(float (*)[4]) const;
    void GetAsFloat2x4Aligned(float (*)[4]) const;
    void GetAsFloat2x4Aligned_NonOpt(float (*)[4]) const;
    void SetIdentity();
    bool IsIdentity() const;
    bool operator==(const Scaleform::Render::Cxform &) const;
    bool operator!=(const Scaleform::Render::Cxform &) const;
    bool RequiresBlend() const { return 1.0f > M[0][3]; }
    static Scaleform::Render::Cxform Identity;
    __declspec(align(16)) float M[2][4];
};

}  // namespace Render

}  // namespace Scaleform
