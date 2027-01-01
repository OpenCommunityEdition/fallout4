
namespace {

float s_curve(float afT) {
    return 10.0f * (afT * (afT * afT)) + (6.0f * (afT * (afT * (afT * (afT * afT)))) - 15.0f * (afT * (afT * (afT * afT))));
}

float lerp(float t, float a, float b) {
    return a + t * (b - a);
}

}  // namespace
