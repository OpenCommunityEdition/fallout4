#include "shared/misc/bgsdirectionalambientlightingcolors.h"
#include "shared/tesforms/world/bgslightingtemplate.h"
#include "shared/tesforms/world/tesobjectcell.h"

BGSLightingTemplate::~BGSLightingTemplate() {}

void BGSLightingTemplate::InitializeData() {
    pGodRays = 0;
}

unsigned int BGSLightingTemplate::GetDataAmbient() {
    return Data.iAmbient;
}

void BGSLightingTemplate::SetDataAmbient(unsigned int aiVal) {
    Data.iAmbient = aiVal;
}

unsigned int BGSLightingTemplate::GetDataDirectional() {
    return Data.iDirectional;
}

void BGSLightingTemplate::SetDataDirectional(unsigned int aiVal) {
    Data.iDirectional = aiVal;
}

unsigned int BGSLightingTemplate::GetDataDirectionalXY() {
    return Data.iDirectionalXY;
}

void BGSLightingTemplate::SetDataDirectionalXY(unsigned int aiVal) {
    Data.iDirectionalXY = aiVal > 360 ? 360 : aiVal;
}

unsigned int BGSLightingTemplate::GetDataDirectionalZ() {
    return Data.iDirectionalZ;
}

void BGSLightingTemplate::SetDataDirectionalZ(unsigned int aiVal) {
    Data.iDirectionalZ = aiVal > 360 ? 360 : aiVal;
}

float BGSLightingTemplate::GetDataDirectionalFade() {
    return Data.fDirectionalFade;
}

void BGSLightingTemplate::SetDataDirectionalFade(float afVal) {
    Data.fDirectionalFade = afVal;
}

unsigned int BGSLightingTemplate::GetDataFogNear() {
    return Data.iFogColorNear;
}

unsigned int BGSLightingTemplate::GetDataFogFar() {
    return Data.iFogColorFar;
}

unsigned int BGSLightingTemplate::GetDataFogHighNear() {
    return Data.iFogColorHighNear;
}

unsigned int BGSLightingTemplate::GetDataFogHighFar() {
    return Data.iFogColorHighFar;
}

void BGSLightingTemplate::SetDataFogNear(unsigned int aiVal) {
    Data.iFogColorNear = aiVal;
}

void BGSLightingTemplate::SetDataFogFar(unsigned int aiVal) {
    Data.iFogColorFar = aiVal;
}

void BGSLightingTemplate::SetDataFogHighNear(unsigned int aiVal) {
    Data.iFogColorHighNear = aiVal;
}

void BGSLightingTemplate::SetDataFogHighFar(unsigned int aiVal) {
    Data.iFogColorHighFar = aiVal;
}

float BGSLightingTemplate::GetDataFogNearColorScale() {
    return Data.fFogNearColorScale;
}

float BGSLightingTemplate::GetDataFogFarColorScale() {
    return Data.fFogFarColorScale;
}

float BGSLightingTemplate::GetDataFogHighNearColorScale() {
    return Data.fFogHighNearColorScale;
}

float BGSLightingTemplate::GetDataFogHighFarColorScale() {
    return Data.fFogHighFarColorScale;
}

void BGSLightingTemplate::SetDataFogNearColorScale(float afValue) {
    Data.fFogNearColorScale = afValue;
}

void BGSLightingTemplate::SetDataFogFarColorScale(float afValue) {
    Data.fFogFarColorScale = afValue;
}

void BGSLightingTemplate::SetDataFogHighNearColorScale(float afValue) {
    Data.fFogHighNearColorScale = afValue;
}

void BGSLightingTemplate::SetDataFogHighFarColorScale(float afValue) {
    Data.fFogHighFarColorScale = afValue;
}

float BGSLightingTemplate::GetDataFogNearPlane() {
    return Data.fFogNear;
}

void BGSLightingTemplate::SetDataFogNearPlane(float afVal) {
    Data.fFogNear = afVal;
}

float BGSLightingTemplate::GetDataFogFarPlane() {
    return Data.fFogFar;
}

void BGSLightingTemplate::SetDataFogFarPlane(float afVal) {
    Data.fFogFar = afVal;
}

float BGSLightingTemplate::GetDataFogHeightMid() {
    return Data.fFogHeightMid;
}

void BGSLightingTemplate::SetDataFogHeightMid(float afVal) {
    Data.fFogHeightMid = afVal;
}

float BGSLightingTemplate::GetDataFogHeightRange() {
    return Data.fFogHeightRange;
}

void BGSLightingTemplate::SetDataFogHeightRange(float afVal) {
    Data.fFogHeightRange = afVal;
}

float BGSLightingTemplate::GetDataFogFarHeightMid() {
    return Data.fFogFarHeightMid;
}

void BGSLightingTemplate::SetDataFogFarHeightMid(float afVal) {
    Data.fFogFarHeightMid = afVal;
}

float BGSLightingTemplate::GetDataFogFarHeightRange() {
    return Data.fFogFarHeightRange;
}

void BGSLightingTemplate::SetDataFogFarHeightRange(float afVal) {
    Data.fFogFarHeightRange = afVal;
}

float BGSLightingTemplate::GetDataFogPower() {
    return Data.fFogPower;
}

void BGSLightingTemplate::SetDataFogPower(float afVal) {
    Data.fFogPower = afVal;
}

float BGSLightingTemplate::GetDataFogClamp() {
    return Data.fFogClamp;
}

void BGSLightingTemplate::SetDataFogClamp(float afVal) {
    Data.fFogClamp = afVal;
}

float BGSLightingTemplate::GetDataFogHighDensityScale() {
    return Data.fFogHighDensityScale;
}

void BGSLightingTemplate::SetDataFogHighDensityScale(float afVal) {
    Data.fFogHighDensityScale = afVal;
}

float BGSLightingTemplate::GetDataClipDist() {
    return Data.fClipDist;
}

void BGSLightingTemplate::SetDataClipDist(float afVal) {
    Data.fClipDist = afVal;
}

unsigned int BGSLightingTemplate::GetDataDirectionalAmbientColor(BGSDirectionalAmbientLightingColors::ColorIndex aeAxis) const {
    return DirectionalAmbientLightingColors.QColor(aeAxis);
}

float BGSLightingTemplate::GetDataAmbientFresnel() const {
    return DirectionalAmbientLightingColors.QFresnel();
}

float BGSLightingTemplate::GetDataLightFadeStart() {
    return Data.fLightFadeStart;
}

void BGSLightingTemplate::SetDataLightFadeStart(float afVal) {
    Data.fLightFadeStart = afVal;
}

float BGSLightingTemplate::GetDataLightFadeEnd() {
    return Data.fLightFadeEnd;
}

void BGSLightingTemplate::SetDataLightFadeEnd(float afVal) {
    Data.fLightFadeEnd = afVal;
}
