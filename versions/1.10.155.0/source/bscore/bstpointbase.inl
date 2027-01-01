#pragma once
#include "bscore/bstpointbase.h"

template <class T>
BSTPoint2Base<T>::BSTPoint2Base(const BSTPoint2Base<T> &arPointBase) : x(arPointBase.x), y(arPointBase.y) {}

template <class T>
BSTPoint2Base<T> &BSTPoint2Base<T>::operator=(const BSTPoint2Base<T> &arPointBase) {
    x = arPointBase.x;
    y = arPointBase.y;
    return *this;
}

template <class T>
BSTPoint3Base<T>::BSTPoint3Base(const BSTPoint3Base<T> &arPointBase) : x(arPointBase.x), y(arPointBase.y), z(arPointBase.z) {}

template <class T>
BSTPoint3Base<T> &BSTPoint3Base<T>::operator=(const BSTPoint3Base<T> &arPointBase) {
    x = arPointBase.x;
    y = arPointBase.y;
    z = arPointBase.z;
    return *this;
}

template <class T>
float BSTPointDefaultOps<T>::SquareRoot(T aValue) {
    return BSSqrt(static_cast<float>(aValue));
}

template <class T>
float BSTPointDefaultOps<T>::ReciprocalSquareRoot(T aValue) {
    return 1.0f / SquareRoot(aValue);
}

template <class T>
void BSTPointDefaultOps<T>::ComponentAdd(Point3Type &arResult, const Point3Type &arPoint1, const Point3Type &arPoint2) {
    arResult.x = arPoint1.x + arPoint2.x;
    arResult.y = arPoint1.y + arPoint2.y;
    arResult.z = arPoint1.z + arPoint2.z;
}

template <class T>
void BSTPointDefaultOps<T>::ComponentAdd(Point2Type &arResult, const Point2Type &arPoint1, const Point2Type &arPoint2) {
    arResult.x = arPoint1.x + arPoint2.x;
    arResult.y = arPoint1.y + arPoint2.y;
}

template <class T>
void BSTPointDefaultOps<T>::ComponentSub(Point3Type &arResult, const Point3Type &arPoint1, const Point3Type &arPoint2) {
    arResult.x = arPoint1.x - arPoint2.x;
    arResult.y = arPoint1.y - arPoint2.y;
    arResult.z = arPoint1.z - arPoint2.z;
}

template <class T>
void BSTPointDefaultOps<T>::ComponentSub(Point2Type &arResult, const Point2Type &arPoint1, const Point2Type &arPoint2) {
    arResult.x = arPoint1.x - arPoint2.x;
    arResult.y = arPoint1.y - arPoint2.y;
}

template <class T>
void BSTPointDefaultOps<T>::ComponentMultiply(Point3Type &arResult, const Point3Type &arPoint, T aValue) {
    arResult.x = arPoint.x * aValue;
    arResult.y = arPoint.y * aValue;
    arResult.z = arPoint.z * aValue;
}

template <class T>
void BSTPointDefaultOps<T>::ComponentMultiply(Point3Type &arResult, const Point3Type &arPoint, const Point3Type &aValue) {
    arResult.x = arPoint.x * aValue.x;
    arResult.y = arPoint.y * aValue.y;
    arResult.z = arPoint.z * aValue.z;
}

template <class T>
void BSTPointDefaultOps<T>::ComponentMultiply(Point2Type &arResult, const Point2Type &arPoint, T aValue) {
    arResult.x = arPoint.x * aValue;
    arResult.y = arPoint.y * aValue;
}

template <class T>
void BSTPointDefaultOps<T>::ComponentMultiply(Point2Type &arResult, const Point2Type &arPoint, const Point2Type &aValue) {
    arResult.x = arPoint.x * aValue.x;
    arResult.y = arPoint.y * aValue.y;
}

template <class T>
void BSTPointDefaultOps<T>::ComponentDiv(Point3Type &arResult, const Point3Type &arPoint, T aValue) {
    ComponentMultiply(arResult, arPoint, static_cast<T>(1) / aValue);
}

template <class T>
void BSTPointDefaultOps<T>::ComponentDiv(Point2Type &arResult, const Point2Type &arPoint, T aValue) {
    ComponentMultiply(arResult, arPoint, static_cast<T>(1) / aValue);
}

template <class T>
T BSTPointDefaultOps<T>::Dot(const Point3Type &arPoint1, const Point3Type &arPoint2) {
    return arPoint1.x * arPoint2.x + arPoint1.y * arPoint2.y + arPoint1.z * arPoint2.z;
}

template <class T>
T BSTPointDefaultOps<T>::Dot(const Point2Type &arPoint1, const Point2Type &arPoint2) {
    return arPoint1.x * arPoint2.x + arPoint1.y * arPoint2.y;
}

template <class T>
void BSTPointDefaultOps<T>::Cross(Point3Type &arResult, const Point3Type &arPoint1, const Point3Type &arPoint2) {
    arResult.x = arPoint1.y * arPoint2.z - arPoint1.z * arPoint2.y;
    arResult.y = arPoint1.z * arPoint2.x - arPoint1.x * arPoint2.z;
    arResult.z = arPoint1.x * arPoint2.y - arPoint1.y * arPoint2.x;
}

template <class T>
void BSTPointDefaultOps<T>::UnitCross(Point3Type &arResult, const Point3Type &arPoint1, const Point3Type &arPoint2) {
    Cross(arResult, arPoint1, arPoint2);
    ComponentMultiply(arResult, arResult, static_cast<T>(ReciprocalSquareRoot(Dot(arResult, arResult))));
}
