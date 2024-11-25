#include <math.h>

#include "vector.h"

Vector vector_add(Vector a, Vector b) {
    return (Vector){a.x + b.x, a.y + b.y};
}

Vector vector_sub(Vector a, Vector b) {
    return (Vector){a.x - b.x, a.y - b.y};
}

Vector vector_scale(Vector v, float scalar) {
    return (Vector){v.x * scalar, v.y * scalar};
}

float vector_magnitude(Vector v) {
    return sqrt(v.x * v.x + v.y * v.y);
}

Vector vector_normalize(Vector v) {
    float mag = vector_magnitude(v);
    return mag > 0 ? vector_scale(v, 1.0f / mag) : (Vector){0, 0};
}
