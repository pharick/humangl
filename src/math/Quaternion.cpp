#include "Quaternion.hpp"

#include <cmath>

#include "Mat4.hpp"

Quaternion::Quaternion() : w(1), x(0), y(0), z(0) {}

Quaternion::Quaternion(float w, float x, float y, float z) : w(w), x(x), y(y), z(z) {}

Quaternion Quaternion::fromAxisAngle(const Vec3& axis, float angle) {
	float halfAngle = angle / 2.0f;
	float s = std::sin(halfAngle);
	return Quaternion(std::cos(halfAngle), axis.x * s, axis.y * s, axis.z * s);
}

Quaternion Quaternion::fromSpherical(float theta, float phi, float angle) {
	Vec3 axis;
	axis.x = std::cos(phi) * std::sin(theta);
	axis.y = std::sin(phi);
	axis.z = std::cos(phi) * std::cos(theta);
	return fromAxisAngle(axis, angle);
}

Quaternion Quaternion::fromEuler(float pitch, float yaw, float roll) {
	float cp = std::cos(pitch * 0.5f);
	float sp = std::sin(pitch * 0.5f);
	float cy = std::cos(yaw * 0.5f);
	float sy = std::sin(yaw * 0.5f);
	float cr = std::cos(roll * 0.5f);
	float sr = std::sin(roll * 0.5f);

	Quaternion q;
	q.w = cr * cp * cy + sr * sp * sy;
	q.x = sr * cp * cy - cr * sp * sy;
	q.y = cr * sp * cy + sr * cp * sy;
	q.z = cr * cp * sy - sr * sp * cy;
	return q;
}

Quaternion Quaternion::slerp(const Quaternion& a, const Quaternion& b, float t) {
	float dot = a.w * b.w + a.x * b.x + a.y * b.y + a.z * b.z;

	Quaternion b2 = b;
	if (dot < 0) {
		dot = -dot;
		b2 = Quaternion(-b.w, -b.x, -b.y, -b.z);
	}

	if (dot > 0.9995f) {
		return Quaternion(a.w + t * (b2.w - a.w), a.x + t * (b2.x - a.x), a.y + t * (b2.y - a.y),
						  a.z + t * (b2.z - a.z))
			.normalized();
	}

	float theta0 = std::acos(dot);
	float theta = theta0 * t;
	float sinTheta = std::sin(theta);
	float sinTheta0 = std::sin(theta0);

	float s0 = std::cos(theta) - dot * sinTheta / sinTheta0;
	float s1 = sinTheta / sinTheta0;

	return Quaternion(s0 * a.w + s1 * b2.w, s0 * a.x + s1 * b2.x, s0 * a.y + s1 * b2.y,
					  s0 * a.z + s1 * b2.z);
}

Quaternion Quaternion::operator*(const Quaternion& other) const {
	return Quaternion(w * other.w - x * other.x - y * other.y - z * other.z,
					  w * other.x + x * other.w + y * other.z - z * other.y,
					  w * other.y - x * other.z + y * other.w + z * other.x,
					  w * other.z + x * other.y - y * other.x + z * other.w);
}

float Quaternion::length() const {
	return std::sqrt(w * w + x * x + y * y + z * z);
}

Quaternion Quaternion::normalized() const {
	float len = length();
	if (len == 0)
		return Quaternion();
	return Quaternion(w / len, x / len, y / len, z / len);
}

Quaternion Quaternion::conjugate() const {
	return Quaternion(w, -x, -y, -z);
}

Mat4 Quaternion::toMatrix() const {
	float xx = x * x;
	float xy = x * y;
	float xz = x * z;
	float xw = x * w;
	float yy = y * y;
	float yz = y * z;
	float yw = y * w;
	float zz = z * z;
	float zw = z * w;

	Mat4 result;

	// Column 0
	result.m[0][0] = 1 - 2 * (yy + zz);
	result.m[0][1] = 2 * (xy + zw);
	result.m[0][2] = 2 * (xz - yw);
	result.m[0][3] = 0;

	// Column 1
	result.m[1][0] = 2 * (xy - zw);
	result.m[1][1] = 1 - 2 * (xx + zz);
	result.m[1][2] = 2 * (yz + xw);
	result.m[1][3] = 0;

	// Column 2
	result.m[2][0] = 2 * (xz + yw);
	result.m[2][1] = 2 * (yz - xw);
	result.m[2][2] = 1 - 2 * (xx + yy);
	result.m[2][3] = 0;

	// Column 3
	result.m[3][0] = 0;
	result.m[3][1] = 0;
	result.m[3][2] = 0;
	result.m[3][3] = 1;

	return result;
}
