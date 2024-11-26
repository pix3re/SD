#include <math.h>

#include "vector.h"

Vector2 vector_add(Vector2 a, Vector2 b) {
    return (Vector2){a.x + b.x, a.y + b.y};
}

Vector2 vector_sub(Vector2 a, Vector2 b) {
    return (Vector2){a.x - b.x, a.y - b.y};
}

Vector2 vector_scale(Vector2 v, float scalar) {
    return (Vector2){v.x * scalar, v.y * scalar};
}

float vector_magnitude(Vector2 v) {
    return sqrt(v.x * v.x + v.y * v.y);
}

Vector2 vector_normalize(Vector2 v) {
    float mag = vector_magnitude(v);
    return mag > 0 ? vector_scale(v, 1.0f / mag) : (Vector2){0, 0};
}
