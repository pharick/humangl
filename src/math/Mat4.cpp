#include "Mat4.hpp"

#include <cmath>

constexpr float PI = 3.14159265358979323846f;

Mat4::Mat4() {
	for (int i = 0; i < 4; i++)
		for (int j = 0; j < 4; j++)
			m[i][j] = 0;
}

Mat4 Mat4::identity() {
	Mat4 result;
	result.m[0][0] = 1;
	result.m[1][1] = 1;
	result.m[2][2] = 1;
	result.m[3][3] = 1;
	return result;
}

Mat4 Mat4::operator*(const Mat4& other) const {
	Mat4 result;
	for (int col = 0; col < 4; col++) {
		for (int row = 0; row < 4; row++) {
			result.m[col][row] = m[0][row] * other.m[col][0] + m[1][row] * other.m[col][1] +
								 m[2][row] * other.m[col][2] + m[3][row] * other.m[col][3];
		}
	}
	return result;
}

const float* Mat4::data() const {
	return &m[0][0];
}

Mat4 Mat4::translate(const Vec3& v) {
	Mat4 result = identity();
	result.m[3][0] = v.x;
	result.m[3][1] = v.y;
	result.m[3][2] = v.z;
	return result;
}

Mat4 Mat4::scale(const Vec3& v) {
	Mat4 result = identity();
	result.m[0][0] = v.x;
	result.m[1][1] = v.y;
	result.m[2][2] = v.z;
	return result;
}

Mat4 Mat4::perspective(float fovRadians, float aspect, float near, float far) {
	Mat4 result;
	float tanHalfFov = std::tan(fovRadians / 2.0f);

	result.m[0][0] = 1.0f / (aspect * tanHalfFov);
	result.m[1][1] = 1.0f / tanHalfFov;
	result.m[2][2] = -(far + near) / (far - near);
	result.m[2][3] = -1.0f;
	result.m[3][2] = -(2.0f * far * near) / (far - near);

	return result;
}

Mat4 Mat4::lookAt(const Vec3& eye, const Vec3& target, const Vec3& up) {
	Vec3 f = (target - eye).normalized();
	Vec3 r = Vec3::cross(f, up).normalized();
	Vec3 u = Vec3::cross(r, f);

	Mat4 result = identity();

	result.m[0][0] = r.x;
	result.m[1][0] = r.y;
	result.m[2][0] = r.z;

	result.m[0][1] = u.x;
	result.m[1][1] = u.y;
	result.m[2][1] = u.z;

	result.m[0][2] = -f.x;
	result.m[1][2] = -f.y;
	result.m[2][2] = -f.z;

	result.m[3][0] = -Vec3::dot(r, eye);
	result.m[3][1] = -Vec3::dot(u, eye);
	result.m[3][2] = Vec3::dot(f, eye);

	return result;
}

float Mat4::radians(float degrees) {
	return degrees * PI / 180.0f;
}

float Mat4::degrees(float radians) {
	return radians * 180.0f / PI;
}
