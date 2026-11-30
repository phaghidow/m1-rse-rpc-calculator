#if defined(__has_include) && __has_include(<rpc/rpc.h>)
#include "calculator.h"
#else
typedef struct floatpair {
    float a;
    float b;
} floatpair;
struct svc_req;
#endif
#include <stdio.h>
#include <math.h>

float *add_1_svc(floatpair *args, struct svc_req *req) {
    static float result;
    (void)req;
    result = args->a + args->b;
    if (!isfinite(result)) result = NAN;
    return &result;
}

float *sub_1_svc(floatpair *args, struct svc_req *req) {
    static float result;
    (void)req;
    result = args->a - args->b;
    if (!isfinite(result)) result = NAN;
    return &result;
}

float *mul_1_svc(floatpair *args, struct svc_req *req) {
    static float result;
    (void)req;
    result = args->a * args->b;
    if (!isfinite(result)) result = NAN;
    return &result;
}

float *div_1_svc(floatpair *args, struct svc_req *req) {
    static float result;
    (void)req;
    if (!isfinite(args->a) || !isfinite(args->b) || args->b == 0.0f) {
        result = NAN;
    } else {
        result = args->a / args->b;
        if (!isfinite(result)) result = NAN;
    }
    return &result;
}

float *pow_1_svc(floatpair *args, struct svc_req *req) {
    static float result;
    (void)req;
    if (!isfinite(args->a) || !isfinite(args->b)) {
        result = NAN;
    } else {
        result = powf(args->a, args->b);
        if (!isfinite(result)) result = NAN;
    }
    return &result;
}

float *mod_1_svc(floatpair *args, struct svc_req *req) {
    static float result;
    (void)req;
    if (!isfinite(args->a) || !isfinite(args->b) || args->b == 0.0f) {
        result = NAN;
    } else {
        result = fmodf(args->a, args->b);
        if (!isfinite(result)) result = NAN;
    }
    return &result;
}

float *sqrt_1_svc(floatpair *args, struct svc_req *req) {
    static float result;
    (void)req;
    if (!isfinite(args->a) || args->a < 0.0f) {
        result = NAN;
    } else {
        result = sqrtf(args->a);
    }
    return &result;
}
