#pragma once

#ifndef SRZ_RENDERER_H
#define SRZ_RENDERER_H

#include <vector>
#include "glm/glm.hpp"
#include "Common.h"
#include "Math.h"
#include "Camera.h"

namespace srz
{

	class Renderer
	{
	public:
		Renderer():
			frame_buffer_(0),
			depth_buffer_(0.0f),
			width_(0),
			height_(0),
			viewport_matrix_(glm::mat4(1.0f))
		{
		}

		Renderer(std::size_t width, std::size_t height) :
			frame_buffer_(width * height, 0),
			depth_buffer_(width * height, 1.0f),
			width_(width),
			height_(height),
			viewport_matrix_(glm::mat4(1.0f))
		{
		}

		~Renderer()
		{
		}

		
		void RenderMesh();


#pragma region Matrices
		void UpdateViewportSize(u32 width, u32 height);
		
#pragma endregion

#pragma region Buffers
		/// <summary>
		/// Only for SDL3 visualization. 
		/// Do not modify this buffer's data
		/// </summary>
		/// <returns></returns>
		void* GetVoidBufferData();
		
		/// <summary>
		/// Fill the entire buffer with a color
		/// </summary>
		/// <param name="color"></param>
		void Fill(srz::Color color);

		/// <summary>
		/// Draws a pixel at the given position
		/// </summary>
		/// <param name="x"></param>
		/// <param name="y"></param>
		/// <param name="color"></param>
		inline void DrawPixel(i32 x, i32 y, srz::Color color);


		bool IsValidPixelPosition(srz::IPoint a) const;


		/// <summary>
		/// Resets the renderer's buffers (depth and frame buffer)
		/// </summary>
		/// <param name="background_color">Frame buffer background color</param>
		void NewFrame(srz::Color background_color);

#pragma endregion


#pragma region Primitives


		/// <summary>
		/// Fill a rectangle 
		/// </summary>
		/// <param name="x">left x coordinate</param>
		/// <param name="y">upper y coordinate </param>
		/// <param name="w">total width</param>
		/// <param name="h">total height</param>
		/// <param name="color"></param>
		void FillRectangle(i32 x, i32 y, i32 w, i32 h, srz::Color color);
	

		/// <summary>
		/// Draws a line from a to b using Bresenham's algorithm
		/// </summary>
		/// <param name="a"></param>
		/// <param name="b"></param>
		/// <param name="color"></param>
		void DrawLine(srz::IPoint a, srz::IPoint b, srz::Color color);


		/// <summary>
		/// Draws a triangle wireframe given three points
		/// </summary>
		/// <param name="a"></param>
		/// <param name="b"></param>
		/// <param name="c"></param>
		/// <param name="color"></param>
		void DrawTriangle(srz::IPoint a, srz::IPoint b, srz::IPoint c, srz::Color color);



		/// <summary>
		/// Draws a triangle wireframe given three points
		/// </summary>
		/// <param name="a"></param>
		/// <param name="b"></param>
		/// <param name="c"></param>
		/// <param name="color"></param>
		void FillTriangle(srz::IPoint a, srz::IPoint b, srz::IPoint c, srz::Color color);


		void ShadeTriangle(srz::IPoint a, srz::IPoint b, srz::IPoint c, float az, float bz, float cz);



#pragma endregion

	private:
		std::vector<srz::u32> frame_buffer_;
		std::vector<float> depth_buffer_;
		u32 width_;
		u32 height_;
		
		glm::mat4 viewport_matrix_;
		


#pragma region LineDrawing
		// Bresenham's line algorithm (wikipedia)	
		////////////////////////////////////////////////////////////////////////////////////////	
		void DrawLineBresenham(srz::IPoint a, srz::IPoint b, srz::Color color);
		void DrawLineBresenhamHorizontal(srz::IPoint a, srz::IPoint b, srz::Color color);
		void DrawLineBresenhamVertical(srz::IPoint a, srz::IPoint b, srz::Color color);
		void DrawLineVertical(i32 y1, i32 y2, i32 x, srz::Color color);
		void DrawLineHorizontal(i32 x1, i32 x2, i32 y, srz::Color color);
		////////////////////////////////////////////////////////////////////////////////////////
#pragma endregion


		bool IsValidPixelPosition(i32 x, i32 y) const; 

		/// <summary>
		/// Returns the signed area of a triangle defined by points a, b and c
		/// </summary>
		/// <param name="a"></param>
		/// <param name="b"></param>
		/// <param name="c"></param>
		/// <returns></returns>
		float SignedTriangleArea(srz::IPoint a, srz::IPoint b, srz::IPoint c);
	


		void ClearDepthBuffer();
		void WriteDepth(srz::IPoint screen_position, float depth);
		float GetDepth(srz::IPoint screen_position);

	};
}


#endif // SRZ_RENDERER_H