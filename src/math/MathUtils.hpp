#ifndef MATH_UTILS_HPP
#define MATH_UTILS_HPP

#include <numbers>

inline float radians(float degrees) {
	return degrees * std::numbers::pi_v<float> / 180.0F;
}

inline float degrees(float radians) {
	return radians * 180.0F / std::numbers::pi_v<float>;
}

#endif
