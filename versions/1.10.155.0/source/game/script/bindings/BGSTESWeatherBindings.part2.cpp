#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <utility>
#include <stdint.h>
#include "BSFixedString.h"
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x1414500b0
// `GameScript::BindTESWeatherToScript'::`6'::st_Weather_GetOutgoingWeather::Weather_GetOutgoingWeather   bgstesweatherbindings.cpp:81
namespace f4m_1414500c0 {
struct Record_1414500c0
{
    char pad00[0x50];
    void* value;                // 0x50
};

Record_1414500c0* Sky_GetInstance(void* object);

// Returns the value held by the record Sky_GetInstance finds for the object.
void* f_6_st_Weather_GetOutgoingWeather_Weather_GetOutgoingWeather(void* object)
{
    return Sky_GetInstance(object)->value;
}
}   // namespace f4m_1414500c0

// @f4 0x1414500d0
// `GameScript::BindTESWeatherToScript'::`7'::st_Weather_GetSkyMode::Weather_GetSkyMode   bgstesweatherbindings.cpp:82
namespace f4m_1414500e0 {
// src: reasoned layout: a 32-bit value at +0x36c of the resolved object
struct Resolved_1414500e0 {
    char unk000[0x36c];
    unsigned int value;  // 36c
};

void* Sky_GetInstance(void* object);

// src: reasoned; returns the value at +0x36c of what Sky_GetInstance resolves. Name unknown.
unsigned int f_7_st_Weather_GetSkyMode_Weather_GetSkyMode(void* object)
{
    return static_cast<Resolved_1414500e0*>(Sky_GetInstance(object))->value;
}
}   // namespace f4m_1414500e0

// @f4 0x1414500f0
// `GameScript::BindTESWeatherToScript'::`8'::st_Weather_ReleaseOverride::Weather_ReleaseOverride   bgstesweatherbindings.cpp:83
namespace f4m_141450100 {
struct Arg;
struct Result;
Result* Sky_GetInstance(Arg* arg);
void Sky_ReleaseWeatherOverride(Result* result);

// Passes what the first helper finds for the argument to the second.
void f_8_st_Weather_ReleaseOverride_Weather_ReleaseOverride(Arg* arg)
{
    Sky_ReleaseWeatherOverride(Sky_GetInstance(arg));
}
}   // namespace f4m_141450100
