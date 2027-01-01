#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x141c38f90
// NiBSplinePoint3Interpolator::Update   nibsplinepoint3interpolator.cpp:49
namespace f4m_141c38fa0 {
struct Point {float x,y,z;Point& operator=(const Point& p){x=p.x;y=p.y;z=p.z;return *this;}};
struct Spline {
    void NiBSplineData_GetValueDegree3(float time,Point* output,int dimension,void* data,unsigned int start);
};
struct Interpolator {
    virtual void slot0();
    void* field08;
    float lastTime;
    int field14;
    float startTime,endTime;
    Spline* spline;
    void* controlData;
    Point cached;
    unsigned int startIndex;
    
    
    bool NiBSplinePoint3Interpolator_Update(float time,void* object,Point* output);
};
bool Interpolator::NiBSplinePoint3Interpolator_Update(float time,void*,Point* output)
{
    if(lastTime==time){*output=cached;return true;}
    if(startIndex!=0xffff) {
        Point values;
        Point sampled;
        spline->NiBSplineData_GetValueDegree3((time-startTime)/(endTime-startTime),&values,3,controlData,startIndex);
        sampled.x=values.x;
        sampled.y=values.y;
        sampled.z=values.z;
        cached=sampled;
    }
    *output=cached;
    lastTime=time;
    return true;
}
}   // namespace f4m_141c38fa0
