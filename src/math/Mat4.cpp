#include "Mat4.hpp"

#include <cmath>
#include <numbers>

Mat4::Mat4() : m_{} {}

Mat4 Mat4::identity() {
	Mat4 result;
	result[0][0] = 1;
	result[1][1] = 1;
	result[2][2] = 1;
	result[3][3] = 1;
	return result;
}

Mat4 Mat4::operator*(const Mat4& other) const {
	Mat4 result;
	for (std::size_t col = 0; col < 4; col++) {
		for (std::size_t row = 0; row < 4; row++) {
			result.at(col).at(row) =
				at(0).at(row) * other.at(col).at(0) + at(1).at(row) * other.at(col).at(1) +
				at(2).at(row) * other.at(col).at(2) + at(3).at(row) * other.at(col).at(3);
		}
	}
	return result;
}

const float* Mat4::data() const {
	return m_.at(0).data();
}

std::array<float, 4>& Mat4::operator[](std::size_t col) {
	return m_.at(col);
}

const std::array<float, 4>& Mat4::operator[](std::size_t col) const {
	return m_.at(col);
}

std::array<float, 4>& Mat4::at(std::size_t col) {
	return m_.at(col);
}

const std::array<float, 4>& Mat4::at(std::size_t col) const {
	return m_.at(col);
}

Mat4 Mat4::translate(const Vec3& v) {
	Mat4 result = identity();
	result[3][0] = v.x;
	result[3][1] = v.y;
	result[3][2] = v.z;
	return result;
}

Mat4 Mat4::scale(const Vec3& v) {
	Mat4 result = identity();
	result[0][0] = v.x;
	result[1][1] = v.y;
	result[2][2] = v.z;
	return result;
}

Mat4 Mat4::perspective(float fovRadians, float aspect, float near, float far) {
	Mat4 result;
	float tanHalfFov = std::tan(fovRadians / 2.0F);

	result[0][0] = 1.0F / (aspect * tanHalfFov);
	result[1][1] = 1.0F / tanHalfFov;
	result[2][2] = -(far + near) / (far - near);
	result[2][3] = -1.0F;
	result[3][2] = -(2.0F * far * near) / (far - near);

	return result;
}

Mat4 Mat4::lookAt(const Vec3& eye, const Vec3& target, const Vec3& up) {
	Vec3 f = (target - eye).normalized();
	Vec3 r = Vec3::cross(f, up).normalized();
	Vec3 u = Vec3::cross(r, f);

	Mat4 result = identity();

	result[0][0] = r.x;
	result[1][0] = r.y;
	result[2][0] = r.z;

	result[0][1] = u.x;
	result[1][1] = u.y;
	result[2][1] = u.z;

	result[0][2] = -f.x;
	result[1][2] = -f.y;
	result[2][2] = -f.z;

	result[3][0] = -Vec3::dot(r, eye);
	result[3][1] = -Vec3::dot(u, eye);
	result[3][2] = Vec3::dot(f, eye);

	return result;
}

float Mat4::radians(float degrees) {
	return degrees * std::numbers::pi_v<float> / 180.0F;
}

float Mat4::degrees(float radians) {
	return radians * 180.0F / std::numbers::pi_v<float>;
}
