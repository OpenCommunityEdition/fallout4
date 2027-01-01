#include "f4_common.h"
#include "NiObject.h"
#include <stdint.h>

// @f4 0x141c36700
// NiBSplineColorInterpolator::Update   nibsplinecolorinterpolator.cpp:49
namespace f4m_141c36710 {
struct Color {float r,g,b,a;};
struct Spline {
    void NiBSplineData_GetValueDegree3(float time,Color* output,int dimension,void* data,unsigned int start);
};
struct Interpolator {
    virtual void slot0();
    void* field08;
    float lastTime;
    int field14;
    float startTime,endTime;
    Spline* spline;
    void* controlData;
    Color cached;
    unsigned int startIndex;
    
    
    bool NiBSplineColorInterpolator_Update(float time,void* object,Color* output);
};
bool Interpolator::NiBSplineColorInterpolator_Update(float time,void*,Color* output)
{
    if(lastTime==time){*output=cached;return true;}
    if(startIndex!=0xffff) {
        Color values;
        Color sampled;
        spline->NiBSplineData_GetValueDegree3((time-startTime)/(endTime-startTime),&values,4,controlData,startIndex);
        sampled.r=values.r;
        sampled.g=values.g;
        sampled.b=values.b;
        sampled.a=values.a;
        cached=sampled;
    }
    *output=cached;
    lastTime=time;
    return true;
}
}   // namespace f4m_141c36710
