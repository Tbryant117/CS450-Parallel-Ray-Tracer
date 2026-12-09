#include "../include/v3math.h"


void v3_from_points(float *dst, float *a, float *b) {
    v3_subtract(dst, b, a);
} // form v3 from a to b

void v3_add(float *dst, float *a, float *b) {
    dst[0] = a[0] + b[0];
    dst[1] = a[1] + b[1];
    dst[2] = a[2] + b[2];
}

void v3_subtract(float *dst, float *a, float *b) {
    dst[0] = a[0] - b[0];
    dst[1] = a[1] - b[1];
    dst[2] = a[2] - b[2];
}

float v3_dot_product(float *a, float *b) {
    // a dot b = ax * bx + ay * by + az * bz
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

void v3_cross_product(float *dst, float *a, float *b) {
    float wkgVec[3];
    // a x b = [(ay * bz - az * by) (az * bx - ax * bz) (ax * by - ay * bx)]T
    wkgVec[0] = a[1] * b[2] - a[2] * b[1];
    wkgVec[1] = a[2] * b[0] - a[0] * b[2];
    wkgVec[2] = a[0] * b[1] - a[1] * b[0];

    v3_copy(dst, wkgVec);
}

void v3_scale(float *dst, float s) {
    dst[0] = dst[0] * s;
    dst[1] = dst[1] * s;
    dst[2] = dst[2] * s;
}

float v3_angle(float *a, float *b) {
    // angle a, b = arccos((a dot b) / (||a||*||b||))
    float ua[3];
    float ub[3];
    
    // normalize a, b
    v3_normalize(ua, a);
    v3_normalize(ub, b);

    float dot_prod = v3_dot_product(ua, ub);

    // clamp (should be between 1, -1)
    if (dot_prod > 1.0f) {
        dot_prod = 1.0f;
    }

    if (dot_prod < -1.0f) {
        dot_prod = -1.0f;
    }

    return acos(dot_prod);
} // angle between a and b

float v3_angle_quick(float *a, float *b) {
    float ua[3];
    float ub[3];
    
    // normalize a, b
    v3_normalize(ua, a);
    v3_normalize(ub, b);

    return v3_dot_product(ua, ub);
} // angle between a and b; no cos-1

void v3_reflect(float *dst, float *v, float *n) {
    // w = v - 2 * (v dot n) * n 
    float wkgVec[3];

    v3_copy(wkgVec, n);

    v3_normalize(wkgVec, wkgVec);

    v3_scale(wkgVec, (2 * v3_dot_product(v, wkgVec)));

    v3_subtract(dst, v, wkgVec);
}

float v3_length(float *a) {

    return sqrtf(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]);
}

void v3_normalize(float *dst, float *a) {
    // divide each component by its magnitude
    float a_len = v3_length(a);

    dst[0] = a[0] / a_len;
    dst[1] = a[1] / a_len;
    dst[2] = a[2] / a_len;
}

bool v3_equals(float *a, float *b, float tolerance) {
    // find difference
    float result[3];
    v3_subtract(result, a, b);

    // return true if all components within tolerance
    return (fabs(result[0]) <= tolerance) 
        && (fabs(result[1]) <= tolerance) 
        && (fabs(result[2]) <= tolerance);
}

void v3_copy(float *dst, float *v) {
    dst[0] = v[0];
    dst[1] = v[1];
    dst[2] = v[2];
}

bool float_eq(float a, float b, float tolerance) {
    return (fabs(a - b) <= tolerance);
}

void v3_max(float *dst, float *a, float *b) {
    dst[0] = std::fmax(a[0], b[0]);
    dst[1] = std::fmax(a[1], b[1]);
    dst[2] = std::fmax(a[2], b[2]);
}

void v3_min(float *dst, float *a, float *b) {
    dst[0] = std::fmin(a[0], b[0]);
    dst[1] = std::fmin(a[1], b[1]);
    dst[2] = std::fmin(a[2], b[2]);
}