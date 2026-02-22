#ifndef QUATERNION_HPP
#define QUATERNION_HPP

#include "Vec3.hpp"

class Mat4;

struct Quaternion {
	float w, x, y, z;

	Quaternion();
	Quaternion(float w, float x, float y, float z);

	static Quaternion fromAxisAngle(const Vec3& axis, float angle);
	static Quaternion fromSpherical(float theta, float phi, float angle);
	static Quaternion fromEuler(float pitch, float yaw, float roll);
	static Quaternion fromEulerDegrees(const Vec3& degrees);
	static Quaternion slerp(const Quaternion& a, const Quaternion& b, float t);

	Quaternion operator*(const Quaternion& other) const;
	[[nodiscard]] float length() const;
	[[nodiscard]] Quaternion normalized() const;
	[[nodiscard]] Quaternion conjugate() const;
	[[nodiscard]] Vec3 toEuler() const;
	[[nodiscard]] Vec3 toEulerDegrees() const;
	[[nodiscard]] Mat4 toMatrix() const;
};

#endif
