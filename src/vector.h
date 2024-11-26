#pragma once

typedef struct Vector2 {
    float x;
    float y;
} Vector2;

Vector2 vector_add(Vector2 a, Vector2 b);
Vector2 vector_sub(Vector2 a, Vector2 b);
Vector2 vector_scale(Vector2 v, float scalar); 
float vector_magnitude(Vector2 v);
Vector2 vector_normalize(Vector2 v);