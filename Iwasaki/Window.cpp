#include "Window.h"

Vector2 Window::size_;
int Window::colorBitDepth_ = 32;

void Window::Init(Vector2 size) {
	size_ = size;
}

Vector2 Window::GetSize() {
	return size_;
}

int Window::GetColorBitDepth() {
	return colorBitDepth_;
}