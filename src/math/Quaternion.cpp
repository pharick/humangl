#include "Quaternion.hpp"

#include <cmath>
#include <numbers>

#include "Mat4.hpp"
#include "MathUtils.hpp"

Quaternion::Quaternion() : w(1), x(0), y(0), z(0) {}

Quaternion::Quaternion(float w, float x, float y, float z) : w(w), x(x), y(y), z(z) {}

Quaternion Quaternion::fromAxisAngle(const Vec3& axis, float angle) {
	Vec3 n = axis.normalized();
	if (n.isZero()) {
		// Degenerate axis: no rotation is representable, return identity
		return {};
	}
	float halfAngle = angle / 2.0F;
	float s = std::sin(halfAngle);
	return {std::cos(halfAngle), n.x * s, n.y * s, n.z * s};
}

Quaternion Quaternion::fromSpherical(float theta, float phi, float angle) {
	Vec3 axis;
	axis.x = std::cos(phi) * std::sin(theta);
	axis.y = std::sin(phi);
	axis.z = std::cos(phi) * std::cos(theta);
	return fromAxisAngle(axis, angle);
}

Quaternion Quaternion::fromEuler(float pitch, float yaw, float roll) {
	float cp = std::cos(pitch * 0.5F);
	float sp = std::sin(pitch * 0.5F);
	float cy = std::cos(yaw * 0.5F);
	float sy = std::sin(yaw * 0.5F);
	float cr = std::cos(roll * 0.5F);
	float sr = std::sin(roll * 0.5F);

	Quaternion q;
	q.w = (cp * cy * cr) + (sp * sy * sr);
	q.x = (sp * cy * cr) - (cp * sy * sr);
	q.y = (cp * sy * cr) + (sp * cy * sr);
	q.z = (cp * cy * sr) - (sp * sy * cr);
	return q;
}

Quaternion Quaternion::fromEulerDegrees(const Vec3& degrees) {
	return fromEuler(radians(degrees.x), radians(degrees.y), radians(degrees.z));
}

Quaternion Quaternion::slerp(const Quaternion& a, const Quaternion& b, float t) {
	float dot = (a.w * b.w) + (a.x * b.x) + (a.y * b.y) + (a.z * b.z);

	Quaternion b2 = b;
	if (dot < 0) {
		dot = -dot;
		b2 = Quaternion(-b.w, -b.x, -b.y, -b.z);
	}

	if (dot > 0.9995F) {
		return Quaternion(a.w + (t * (b2.w - a.w)), a.x + (t * (b2.x - a.x)),
						  a.y + (t * (b2.y - a.y)), a.z + (t * (b2.z - a.z)))
			.normalized();
	}

	float theta0 = std::acos(dot);
	float theta = theta0 * t;
	float sinTheta = std::sin(theta);
	float sinTheta0 = std::sin(theta0);

	float s0 = std::cos(theta) - (dot * sinTheta / sinTheta0);
	float s1 = sinTheta / sinTheta0;

	return {(s0 * a.w) + (s1 * b2.w), (s0 * a.x) + (s1 * b2.x), (s0 * a.y) + (s1 * b2.y),
			(s0 * a.z) + (s1 * b2.z)};
}

Quaternion Quaternion::operator*(const Quaternion& other) const {
	return {(w * other.w) - (x * other.x) - (y * other.y) - (z * other.z),
			(w * other.x) + (x * other.w) + (y * other.z) - (z * other.y),
			(w * other.y) - (x * other.z) + (y * other.w) + (z * other.x),
			(w * other.z) + (x * other.y) - (y * other.x) + (z * other.w)};
}

float Quaternion::length() const {
	return std::sqrt((w * w) + (x * x) + (y * y) + (z * z));
}

Quaternion Quaternion::normalized() const {
	float len = length();
	if (len < 1e-6F) {
		return {};
	}
	return {w / len, x / len, y / len, z / len};
}

Quaternion Quaternion::conjugate() const {
	return {w, -x, -y, -z};
}

Vec3 Quaternion::toEulerDegrees() const {
	Vec3 euler = toEuler();
	return {degrees(euler.x), degrees(euler.y), degrees(euler.z)};
}

Vec3 Quaternion::toEuler() const {
	// ZYX intrinsic: pitch=X, yaw=Y, roll=Z (matches fromEuler)
	float siny = 2.0F * (w * y - z * x);
	if (std::abs(siny) > 0.9999F) {
		// Gimbal lock: pitch and roll axes coincide, only their combination is
		// recoverable — put the whole twist on pitch
		float yaw = std::copysign(std::numbers::pi_v<float> / 2.0F, siny);
		return {2.0F * std::atan2(x, w), yaw, 0.0F};
	}
	float yaw = std::asin(siny);

	float sinp = 2.0F * (w * x + y * z);
	float cosp = 1.0F - (2.0F * (x * x + y * y));
	float pitch = std::atan2(sinp, cosp);

	float sinr = 2.0F * (w * z + x * y);
	float cosr = 1.0F - (2.0F * (y * y + z * z));
	float roll = std::atan2(sinr, cosr);

	return {pitch, yaw, roll};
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
	result[0][0] = 1 - (2 * (yy + zz));
	result[0][1] = 2 * (xy + zw);
	result[0][2] = 2 * (xz - yw);
	result[0][3] = 0;

	// Column 1
	result[1][0] = 2 * (xy - zw);
	result[1][1] = 1 - (2 * (xx + zz));
	result[1][2] = 2 * (yz + xw);
	result[1][3] = 0;

	// Column 2
	result[2][0] = 2 * (xz + yw);
	result[2][1] = 2 * (yz - xw);
	result[2][2] = 1 - (2 * (xx + yy));
	result[2][3] = 0;

	// Column 3
	result[3][0] = 0;
	result[3][1] = 0;
	result[3][2] = 0;
	result[3][3] = 1;

	return result;
}
