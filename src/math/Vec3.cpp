#include "Vec3.hpp"

#include <cmath>

namespace {
// Shared tolerance: isZero() must agree with normalized() on what "too short" means
constexpr float kEpsilon = 1e-6F;
} // anonymous namespace

Vec3::Vec3() : x(0), y(0), z(0) {}

Vec3::Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

Vec3 Vec3::operator+(const Vec3& other) const {
	return {x + other.x, y + other.y, z + other.z};
}

Vec3 Vec3::operator-(const Vec3& other) const {
	return {x - other.x, y - other.y, z - other.z};
}

Vec3 Vec3::operator*(float scalar) const {
	return {x * scalar, y * scalar, z * scalar};
}

Vec3 Vec3::operator*(const Vec3& other) const {
	return {x * other.x, y * other.y, z * other.z};
}

Vec3 Vec3::operator-() const {
	return {-x, -y, -z};
}

Vec3& Vec3::operator+=(const Vec3& other) {
	x += other.x;
	y += other.y;
	z += other.z;
	return *this;
}

Vec3& Vec3::operator-=(const Vec3& other) {
	x -= other.x;
	y -= other.y;
	z -= other.z;
	return *this;
}

bool Vec3::isZero() const {
	return length() < kEpsilon;
}

float Vec3::length() const {
	return std::sqrt((x * x) + (y * y) + (z * z));
}

Vec3 Vec3::normalized() const {
	float len = length();
	if (len < kEpsilon) {
		return {};
	}
	return {x / len, y / len, z / len};
}

float Vec3::dot(const Vec3& a, const Vec3& b) {
	return (a.x * b.x) + (a.y * b.y) + (a.z * b.z);
}

Vec3 Vec3::cross(const Vec3& a, const Vec3& b) {
	return {(a.y * b.z) - (a.z * b.y), (a.z * b.x) - (a.x * b.z), (a.x * b.y) - (a.y * b.x)};
}
