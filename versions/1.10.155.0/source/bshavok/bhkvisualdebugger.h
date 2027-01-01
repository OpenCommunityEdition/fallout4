#pragma once

class BSGeometry;
class NiColor;
class hkVector4f;
class hknpBody;
struct hkGeometry;

namespace bhkVisualDebugger {

class ColorQueryI {
public:
    virtual void GetColorFromBody(const hknpBody &, NiColor &) = 0;
    virtual bool DisplayFilter(const hknpBody *) = 0;
    virtual unsigned int SetVertexColor(const hkGeometry &, const hknpBody *) = 0;
    virtual NiColor GetVertexColor(const hkVector4f &) = 0;
    virtual void PrepareDisplayGeom(BSGeometry *, const NiColor &) = 0;
};

}  // namespace bhkVisualDebugger
