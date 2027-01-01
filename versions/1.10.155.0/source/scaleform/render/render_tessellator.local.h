#pragma once

namespace Scaleform { namespace Render { template <class T> struct TessBaseLineIterator; }}

namespace Scaleform {

namespace Render {

template <class T>
struct TessBaseLineIterator {
    typedef typename T::ValueType ScanChainType;
    bool IsFirst() const;
    bool IsLast() const;
private:
    void operator=(const Scaleform::Render::TessBaseLineIterator<T> &);
public:
    T & Elements;
    unsigned int Index;
    unsigned int Num;
    unsigned int VertexRightmost;
    typename T::ValueType * Chain;
    unsigned int VertexLeft;
    unsigned int VertexRight;
    unsigned int Style;
    bool FlagFirst;
};

}  // namespace Render

}  // namespace Scaleform
