#include "MatrixStack.hpp"

// MatrixStack::Frame implementation

MatrixStack::Frame::Frame(MatrixStack& stack) : stack_(stack) {
	stack_.pushInternal();
}

MatrixStack::Frame::~Frame() {
	stack_.popInternal();
}

MatrixStack::Frame& MatrixStack::Frame::operator*=(const Mat4& m) {
	stack_.matrices_.top() = stack_.matrices_.top() * m;
	return *this;
}

Mat4& MatrixStack::Frame::top() {
	return stack_.top();
}

const Mat4& MatrixStack::Frame::top() const {
	return stack_.top();
}

MatrixStack::Frame MatrixStack::Frame::push() {
	return Frame(stack_);
}

// MatrixStack implementation

MatrixStack::MatrixStack() {
	matrices_.push(Mat4::identity());
}

MatrixStack::Frame MatrixStack::push() {
	return Frame(*this);
}

Mat4& MatrixStack::top() {
	return matrices_.top();
}

const Mat4& MatrixStack::top() const {
	return matrices_.top();
}

size_t MatrixStack::size() const {
	return matrices_.size();
}

void MatrixStack::pushInternal() {
	matrices_.push(matrices_.top());
}

void MatrixStack::popInternal() {
	if (matrices_.size() > 1) {
		matrices_.pop();
	}
}
