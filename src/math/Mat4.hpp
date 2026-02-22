#ifndef MAT4_HPP
#define MAT4_HPP

#include <array>

#include "Quaternion.hpp"
#include "Vec3.hpp"

class Mat4 {
public:
	Mat4();

	static Mat4 identity();

	Mat4 operator*(const Mat4& other) const;

	[[nodiscard]] const float* data() const;

	std::array<float, 4>& operator[](std::size_t col);
	[[nodiscard]] const std::array<float, 4>& operator[](std::size_t col) const;

	std::array<float, 4>& at(std::size_t col);
	[[nodiscard]] const std::array<float, 4>& at(std::size_t col) const;

	static Mat4 translate(const Vec3& v);
	static Mat4 scale(const Vec3& v);

	static Mat4 perspective(float fovRadians, float aspect, float near, float far);
	static Mat4 lookAt(const Vec3& eye, const Vec3& target, const Vec3& up);

	static float radians(float degrees);
	static float degrees(float radians);

private:
	// Column-major order (OpenGL convention)
	// m[col][row]
	std::array<std::array<float, 4>, 4> m_;
};

#endif
