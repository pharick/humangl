#ifndef MAT4_HPP
#define MAT4_HPP

#include "Vec3.hpp"
#include "Quaternion.hpp"

class Mat4 {
public:
	// Column-major order (OpenGL convention)
	// m[col][row]
	float m[4][4];

	Mat4();

	static Mat4 identity();

	Mat4 operator*(const Mat4& other) const;

	const float* data() const;

	static Mat4 translate(const Vec3& v);
	static Mat4 scale(const Vec3& v);

	static Mat4 perspective(float fovRadians, float aspect, float near, float far);
	static Mat4 lookAt(const Vec3& eye, const Vec3& target, const Vec3& up);

	static float radians(float degrees);
	static float degrees(float radians);
};

#endif
