#ifndef MATRIXSTACK_HPP
#define MATRIXSTACK_HPP

#include <stack>

#include "math/Mat4.hpp"

class MatrixStack {
public:
	class Frame {
	public:
		~Frame();

		Frame(const Frame&) = delete;
		Frame& operator=(const Frame&) = delete;

		Frame& operator*=(const Mat4& m);

		Mat4& top();
		const Mat4& top() const;

		[[nodiscard]] Frame push();

	private:
		friend class MatrixStack;
		Frame(MatrixStack& stack);

		MatrixStack& stack_;
	};

	MatrixStack();

	[[nodiscard]] Frame push();

	Mat4& top();
	const Mat4& top() const;

	size_t size() const;

private:
	friend class Frame;

	void pushInternal();
	void popInternal();

	std::stack<Mat4> matrices_;
};

#endif
