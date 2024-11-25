#pragma once

typedef struct Vector {
    float x;
    float y;
} Vector;

Vector vector_add(Vector a, Vector b);
Vector vector_sub(Vector a, Vector b);
Vector vector_scale(Vector v, float scalar); 
float vector_magnitude(Vector v);
Vector vector_normalize(Vector v);