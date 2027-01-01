#pragma once

namespace CombatMathUtilities { class Shape; }

namespace CombatMathUtilities {

template <class T, class U>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const T & arShape1, const U & arShape2);
};

template <class T, class U>
struct CheckIntersectionDispatcher2 {
    static bool CheckIntersection(const T & arShape1, const U & arShape2);
};

template <class T, class U>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const CombatMathUtilities::Shape & arShape1, const CombatMathUtilities::Shape & arShape2);
};

template <class T, class U>
struct CalculateDistanceDispatcher3 {
    static float CalculateDistance(const T & arShape1, const U & arShape2);
};

template <class T, class U>
struct CalculateDistanceDispatcher2 {
    static float CalculateDistance(const T & arShape1, const U & arShape2);
};

template <class T, class U>
struct CalculateDistanceDispatcher {
    static float CalculateDistance(const CombatMathUtilities::Shape & arShape1, const CombatMathUtilities::Shape & arShape2);
};

}  // namespace CombatMathUtilities
