#include "quantiva/altitude_pressure_hint_q.h"
#include <stddef.h>

#define ALTITUDE_MAX_MM UINT32_C(11000000)
#define ALTITUDE_STEP_MM UINT32_C(50000)
#define REGULAR_INTERVALS 220u

static const uint32_t pressure_pa_table[] = {
    101325, 100726, 100129, 99536, 98945, 98358, 97773, 97190, 96611, 96035,
    95461, 94890, 94322, 93756, 93194, 92634, 92076, 91522, 90970, 90421,
    89875, 89331, 88790, 88251, 87716, 87182, 86652, 86124, 85599, 85076,
    84556, 84038, 83524, 83011, 82501, 81994, 81489, 80987, 80487, 79990,
    79495, 79003, 78513, 78026, 77541, 77058, 76578, 76101, 75626, 75153,
    74683, 74215, 73749, 73286, 72825, 72366, 71910, 71456, 71005, 70555,
    70109, 69664, 69222, 68781, 68344, 67908, 67475, 67044, 66615, 66188,
    65764, 65342, 64922, 64504, 64089, 63675, 63264, 62855, 62448, 62043,
    61640, 61240, 60841, 60445, 60050, 59658, 59268, 58880, 58494, 58110,
    57728, 57348, 56971, 56595, 56221, 55849, 55479, 55112, 54746, 54382,
    54020, 53660, 53302, 52946, 52592, 52239, 51889, 51541, 51194, 50850,
    50507, 50166, 49827, 49490, 49154, 48821, 48489, 48160, 47832, 47505,
    47181, 46858, 46538, 46219, 45901, 45586, 45272, 44960, 44650, 44342,
    44035, 43730, 43426, 43125, 42825, 42527, 42230, 41935, 41642, 41351,
    41061, 40772, 40486, 40201, 39918, 39636, 39356, 39077, 38800, 38525,
    38251, 37979, 37709, 37440, 37172, 36906, 36642, 36379, 36118, 35858,
    35600, 35343, 35088, 34834, 34582, 34331, 34082, 33834, 33587, 33342,
    33099, 32857, 32616, 32377, 32139, 31903, 31668, 31435, 31203, 30972,
    30742, 30514, 30288, 30063, 29839, 29616, 29395, 29175, 28957, 28739,
    28524, 28309, 28096, 27884, 27673, 27464, 27256, 27049, 26843, 26639,
    26436, 26235, 26034, 25835, 25637, 25440, 25244, 25050, 24857, 24665,
    24474, 24285, 24096, 23909, 23723, 23539, 23355, 23173, 22991, 22811,
    22632
};

static int64_t divide_round_even(int64_t numerator, uint32_t denominator)
{
    uint64_t magnitude = numerator < 0 ? (uint64_t)(-numerator)
                                       : (uint64_t)numerator;
    uint64_t divisor = (uint64_t)denominator;
    uint64_t quotient = magnitude / divisor;
    uint64_t remainder = magnitude % divisor;
    if (remainder > divisor - remainder ||
        (remainder == divisor - remainder && (quotient & UINT64_C(1)) != 0u)) {
        ++quotient;
    }
    return numerator < 0 ? -(int64_t)quotient : (int64_t)quotient;
}

bool quantiva_altitude_pressure_hint_q(uint32_t altitude_mm, uint32_t *output)
{
    uint32_t index, offset, span = ALTITUDE_STEP_MM;
    int64_t delta, correction, result;
    if (output == NULL || altitude_mm > ALTITUDE_MAX_MM) return false;
    if (altitude_mm == ALTITUDE_MAX_MM) {
        *output = pressure_pa_table[REGULAR_INTERVALS];
        return true;
    }
    index = altitude_mm / ALTITUDE_STEP_MM;
    offset = altitude_mm % ALTITUDE_STEP_MM;
    delta = (int64_t)pressure_pa_table[index + 1u] -
            (int64_t)pressure_pa_table[index];
    correction = divide_round_even(delta * (int64_t)offset, span);
    result = (int64_t)pressure_pa_table[index] + correction;
    *output = (uint32_t)result;
    return true;
}
