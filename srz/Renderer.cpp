#include "Renderer.h"
#include <algorithm>


void srz::Renderer::UpdateViewportSize(u32 width, u32 height)
{
		this->width_ = width;
		this->height_ = height;

		i32 w = static_cast<i32>(width);
		i32 h = static_cast<i32>(width);

		viewport_matrix_ = glm::mat4(1.0f);
		viewport_matrix_[0][0] = w / 2.f;
		viewport_matrix_[1][1] = -h / 2.f;
		viewport_matrix_[3][0] = (w - 1) / 2.f;
		viewport_matrix_[3][1] = (h - 1) / 2.f;
}

void* srz::Renderer::GetVoidBufferData()
{
	return static_cast<void*>(frame_buffer_.data());
}

void srz::Renderer::Fill(srz::Color color)
{
	std::fill(frame_buffer_.begin(), frame_buffer_.end(), srz::PackColorRGBA(color));
}

void srz::Renderer::FillRectangle(i32 x, i32 y, i32 w, i32 h, srz::Color color)
{
	for (i32 col= x; col < x + w; col++)
	{
		for (i32 row = y; row < y + h; row++)
		{
			DrawPixel(col, row, color);
		}
	}
}

void srz::Renderer::DrawLine(srz::IPoint a, srz::IPoint b, srz::Color color)
{
	DrawLineBresenham(a, b, color);
}

void srz::Renderer::DrawTriangle(srz::IPoint a, srz::IPoint b, srz::IPoint c, srz::Color color)
{
	DrawLine(a, b, color);
	DrawLine(b, c, color);
	DrawLine(c, a, color);
}

void srz::Renderer::FillTriangle(srz::IPoint a, srz::IPoint b, srz::IPoint c, srz::Color color)
{
	// Bounding box
	i32 min_x = glm::min(glm::min(a.x, b.x), c.x);
	i32 max_x = glm::max(glm::max(a.x, b.x), c.x);

	i32 min_y = glm::min(glm::min(a.y, b.y), c.y);
	i32 max_y = glm::max(glm::max(a.y, b.y), c.y);


	float total_area = SignedTriangleArea(a, b, c);

	for (auto x = min_x; x <= max_x; x++)
	{
		for (auto y = min_y; y <= max_y; y++)
		{

			srz::IPoint current{ x, y };

			float alpha = SignedTriangleArea(current, b, c) / total_area;
			float beta = SignedTriangleArea(current, c, a) / total_area;
			float gamma = SignedTriangleArea(current, a, b) / total_area;

			if (!(alpha >= 0 && beta >= 0 && gamma >= 0))
			{
				// current position outside triangle --> skip fragment
				continue;
			}


			// current position inside triangle
			u8 r = static_cast<srz::u8>(alpha * 255);
			u8 g = static_cast<srz::u8>(beta * 255);
			u8 b = static_cast<srz::u8>(gamma * 255);

			srz::Color color = {
				r, g, b, 255
			};

			DrawPixel(current.x, current.y, color);

		}
	}
}



inline void srz::Renderer::DrawPixel(i32 x, i32 y, srz::Color color)
{
	
	if (!IsValidPixelPosition(x, y)) return;

	u32 packed_color = PackColorRGBA(color);
	i32 idx = y * width_ + x;

	if (idx < 0 || idx >= frame_buffer_.size())
	{
		return;
	}

	frame_buffer_[idx] = packed_color;

}



void srz::Renderer::DrawLineBresenham(srz::IPoint a, srz::IPoint b, srz::Color color)
{
	if (a.x == b.x)
	{
		DrawLineVertical(a.y, b.y, a.x, color);
		return;
	}


	if (a.y == b.y)
	{
		DrawLineHorizontal(a.x, b.x, a.y, color);
		return;
	}

	auto diff_y = glm::abs(b.y - a.y);
	auto diff_x = glm::abs(b.x - a.x);

	// More vertical than horizontal
	if ( diff_y > diff_x)
	{
		if (a.y > b.y)
		{
			DrawLineBresenhamVertical(b, a, color);
		}
		else
		{
			DrawLineBresenhamVertical(a, b, color);
		}
	}
	else
	{
		if (a.x > b.x)
		{
			DrawLineBresenhamHorizontal(b, a, color);
		}
		else
		{
			DrawLineBresenhamHorizontal(a, b, color);
		}

	}
}

void srz::Renderer::DrawLineBresenhamHorizontal(srz::IPoint a, srz::IPoint b, srz::Color color)
{
	auto dy = (b.y - a.y);
	auto dx = (b.x - a.x);

	auto y_step = 1;
	if (dy < 0)
	{
		y_step = -1;
		dy = -dy;
	}


	auto D = (2 * dy) - dx;
	int y = a.y;
	for (int x = a.x; x <= b.x; x++)
	{
		DrawPixel(x, y, color);
		if (D > 0)
		{
			y += y_step;
			D = D + (2 * (dy - dx));
		}
		else
		{
			D = D + 2 * dy;

		}

	}
}

void srz::Renderer::DrawLineBresenhamVertical(srz::IPoint a, srz::IPoint b, srz::Color color)
{
	auto dx = (b.x - a.x);
	auto dy = (b.y - a.y);

	auto x_step = 1;
	if (dx < 0)
	{
		x_step = -1;
		dx = -dx;
		
	}

	auto D = (2 * dx) - dy;
	auto x = a.x;

	for (auto y = a.y; y <= b.y; y++)
	{
		DrawPixel(x, y, color);
		if (D > 0)
		{
			x += x_step;
			D = D + ( 2 * (dx - dy));
		}
		else
		{
			D = D + 2 * dx;
		}
	}

}

void srz::Renderer::DrawLineVertical(i32 y1, i32 y2, i32 x, srz::Color color)
{

	auto start = glm::min(y1, y2);
	auto end = glm::max(y1, y2);

	for (auto y = start; y <= end; y++)
	{
		DrawPixel(x, y, color);
	}
}

void srz::Renderer::DrawLineHorizontal(i32 x1, i32 x2, i32 y, srz::Color color)
{
	auto start = glm::min(x1, x2);
	auto end = glm::max(x1, x2);

	for (auto x = start; x <= end; x++)
	{
		DrawPixel(x, y, color);
	}
}

bool srz::Renderer::IsValidPixelPosition(i32 x, i32 y) const
{
	return x >= 0 && y >= 0 && x <= width_ && y <= height_;
}

bool srz::Renderer::IsValidPixelPosition(srz::IPoint a) const
{
	return  a.x >= 0 && a.y >= 0 && a.x <= width_ && a.y <= height_;
}

void srz::Renderer::NewFrame(srz::Color background_color)
{
	ClearDepthBuffer();
	Fill(background_color);
}

float srz::Renderer::SignedTriangleArea(srz::IPoint a, srz::IPoint b, srz::IPoint c)
{
	glm::ivec2 u
	{
		b.x - a.x,
		b.y - a.y
	};

	glm::ivec2 v
	{
		c.x - a.x,
		c.y - a.y
	};

	return 0.5f * (u.x * v.y - v.x * u.y);
}



void srz::Renderer::ShadeTriangle(srz::IPoint a, srz::IPoint b, srz::IPoint c, float az, float bz, float cz)
{
	// Bounding box
	i32 min_x = glm::min(glm::min(a.x, b.x), c.x);
	i32 max_x = glm::max(glm::max(a.x, b.x), c.x);

	i32 min_y = glm::min(glm::min(a.y, b.y), c.y);
	i32 max_y = glm::max(glm::max(a.y, b.y), c.y);


	float total_area = SignedTriangleArea(a, b, c);

	for (auto x = min_x; x <= max_x; x++)
	{
		for (auto y = min_y; y <= max_y; y++)
		{
		
			srz::IPoint current{ x, y };

			float alpha = SignedTriangleArea(current, b, c) / total_area;
			float beta = SignedTriangleArea(current, c, a) / total_area;
			float gamma = SignedTriangleArea(current, a, b) / total_area;

			if (!(alpha >= 0 && beta >= 0 && gamma >= 0))
			{
				// current position outside triangle --> skip fragment
				continue;
			}
			
			float z_fragment = alpha * az + beta * bz + gamma * cz;
			float z_depth = (z_fragment + 1) / 2.f;

			if (z_depth >= GetDepth(current))
			{
				// This fragment z_depth being greater means that a previous triangle is
				// in occluding this one.
				continue;
			}

			WriteDepth(current, z_depth);
			

			// current position inside triangle
			u8 r = static_cast<srz::u8>(z_depth * 255); // alpha * 255
			u8 g = static_cast<srz::u8>(z_depth * 255 * 0.5f);
			u8 b = static_cast<srz::u8>(z_depth * 255 * 0.5f);

			srz::Color color = {
				r, g, b, 255
			};

			DrawPixel(current.x, current.y, color);
			
		}
	}

}

void srz::Renderer::ClearDepthBuffer()
{
	std::fill(depth_buffer_.begin(), depth_buffer_.end(), 1.0f);
}


void srz::Renderer::WriteDepth(srz::IPoint screen_position, float depth)
{
	if (!IsValidPixelPosition(screen_position.x, screen_position.y)) return;

	i32 idx = screen_position.y * width_ + screen_position.x;

	if (idx < 0 || idx >= depth_buffer_.size())
	{
		return;
	}

	depth_buffer_[idx] = depth;
}

float srz::Renderer::GetDepth(srz::IPoint screen_position)
{
	if (!IsValidPixelPosition(screen_position)) return -1.0f;

	i32 idx = screen_position.y * width_ + screen_position.x;

	if (idx < 0 || idx >= depth_buffer_.size())
	{
		return -1.0f;
	}

	return depth_buffer_[idx];
}
