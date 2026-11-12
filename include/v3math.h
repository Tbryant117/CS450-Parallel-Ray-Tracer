#ifndef V3_MATH_H
#define _USE_MATH_DEFINES
#include <stdio.h>
#include <stdint.h>
#include <assert.h>
#include <errno.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

#define TOLERANCE 0.0001

void v3_from_points(float *dst, float *a, float *b); // form v3 from a to b

void v3_add(float *dst, float *a, float *b);

void v3_subtract(float *dst, float *a, float *b);

float v3_dot_product(float *a, float *b);

void v3_cross_product(float *dst, float *a, float *b);

void v3_scale(float *dst, float s);

float v3_angle(float *a, float *b); // angle between a and b

float v3_angle_quick(float *a, float *b); // angle between a and b; no cos-1

void v3_reflect(float *dst, float *v, float *n);

float v3_length(float *a);

void v3_normalize(float *dst, float *a);

bool v3_equals(float *a, float *b, float tolerance);

void v3_copy(float *dst, float *v);

bool float_eq(float a, float b, float tolerance);

void v3_max(float *dst, float *a, float *b);

void v3_min(float *dst, float *a, float *b);

#endif