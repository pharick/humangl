#include "MatrixStack.hpp"

#include <cassert>

// MatrixStack::Frame implementation

MatrixStack::Frame::Frame(MatrixStack& stack) : stack_(stack), depth_(stack.size() + 1) {
	stack_.pushInternal_();
}

MatrixStack::Frame::~Frame() {
	assert(stack_.size() == depth_ && "Frame destroyed while an inner frame is still alive");
	stack_.popInternal_();
}

MatrixStack::Frame& MatrixStack::Frame::operator*=(const Mat4& m) {
	Mat4& matrix = top();
	matrix = matrix * m;
	return *this;
}

Mat4& MatrixStack::Frame::top() {
	assert(stack_.size() == depth_ && "Frame is not the innermost live frame");
	return stack_.top();
}

const Mat4& MatrixStack::Frame::top() const {
	assert(stack_.size() == depth_ && "Frame is not the innermost live frame");
	return stack_.top();
}

MatrixStack::Frame MatrixStack::Frame::push() {
	return Frame{stack_};
}

// MatrixStack implementation

MatrixStack::MatrixStack() {
	matrices_.push(Mat4::identity());
}

MatrixStack::Frame MatrixStack::push() {
	return Frame{*this};
}

Mat4& MatrixStack::top() {
	return matrices_.top();
}

const Mat4& MatrixStack::top() const {
	return matrices_.top();
}

std::size_t MatrixStack::size() const {
	return matrices_.size();
}

void MatrixStack::pushInternal_() {
	matrices_.push(matrices_.top());
}

void MatrixStack::popInternal_() {
	assert(matrices_.size() > 1 && "MatrixStack push/pop imbalance");
	matrices_.pop();
}
