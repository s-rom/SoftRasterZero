
#include <iostream>
#include <vector>
#include <array>
#include <string>
#include <fstream>
#include <sstream>
#include <charconv>

#include "SDL3/SDL.h"
#include "SDL3/SDL_main.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"

#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"



#include "srz/Common.h"
#include "srz/Renderer.h"
#include "srz/Math.h"
#include "srz/Camera.h"

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#define GLM_ENABLE_EXPERIMENTAL
#include "glm/gtx/euler_angles.hpp"


constexpr int SCREEN_W = 1000;
constexpr int SCREEN_H = 1000;
constexpr int RENDERER_W = 400;
constexpr int RENDERER_H = 400;

using Vertex = glm::vec3;
//using Triangle = std::array<Vertex, 3>;
using VertexBuffer = std::vector<Vertex>;
using IndexBuffer = std::vector<srz::u32>;

struct Mesh
{
	VertexBuffer vertices;
	IndexBuffer indices;
};

int faces_culled = 0;
int faces_clipped = 0;



static Mesh ParseMiniObj(const std::string& file_path)
{
	Mesh m;
	std::ifstream input_file;
	input_file.open(file_path);

	std::string line;
	while (std::getline(input_file, line))
	{

		std::stringstream ss(line);
		std::string token;

		// Vertex
		if (line.starts_with("v"))
		{
			ss >> token; // discard v

			Vertex v;
			
			ss >> v.x;
			ss >> v.y;
			ss >> v.z;

			m.vertices.push_back(v);

			//std::cout << "Vertex: " << v.x << ", " << v.y << ", " << v.z << std::endl;
		}

		// Face
		if (line.starts_with("f"))
		{
			ss >> token; // discard f

			//std::cout << "Tri: ";

			while (ss >> token)
			{
				auto idx = token.find('/');
				auto first = token.substr(0, idx);
				int val = std::stoi(first);
				m.indices.push_back(val);

				//std::cout << val << " , ";
			}
			//std::cout << std::endl;

		}

	}
	input_file.close();


	return m;
}


static void TestRenderTri(srz::Renderer& renderer, float rot_deg)
{
	glm::vec2 a { 100, 100 };
	glm::vec2 b { 200, 200 };
	glm::vec2 c { 300, 80 };

	glm::vec2 pivot = (a + b + c) / 3.0f;

	float angle = glm::radians(rot_deg);
	glm::mat2 rot_mat = glm::mat2(
		glm::vec2(cos(angle), sin(angle)),
		glm::vec2(-sin(angle), cos(angle))
	);

	// mote to 0,0, rotate and then translate to position
	glm::vec2 ra = pivot + rot_mat * (a - pivot);
	glm::vec2 rb = pivot + rot_mat * (b - pivot);
	glm::vec2 rc = pivot + rot_mat * (c - pivot);

	srz::IPoint ia{ static_cast<srz::i32>(ra.x), static_cast<srz::i32>(ra.y) };
	srz::IPoint ib{ static_cast<srz::i32>(rb.x), static_cast<srz::i32>(rb.y) };
	srz::IPoint ic{ static_cast<srz::i32>(rc.x), static_cast<srz::i32>(rc.y) };

	renderer.FillTriangle(ia, ib, ic, srz::BLACK);
	renderer.DrawTriangle(ia, ib, ic, srz::BLACK);
}

static glm::ivec2 WorldToViewport(glm::vec3 point, float * z_ndc)
{

	glm::mat4 camera_matrix = glm::lookAt
	(
		glm::vec3(0, 0, -10),
		glm::vec3(0, 0, 1),
		glm::vec3(0, 1, 0)
	);

	glm::mat4 projection_matrix = glm::perspectiveFov
	(
		glm::radians(75.0f),
		static_cast<float>(RENDERER_W),
		static_cast<float>(RENDERER_H),
		2.f,
		20.f
	);

	glm::mat4 viewport_matrix = glm::mat4(1.0f);
	viewport_matrix[0][0] = RENDERER_W / 2.f;
	viewport_matrix[1][1] = -RENDERER_H / 2.f;
	viewport_matrix[3][0] = (RENDERER_W - 1) / 2.f;
	viewport_matrix[3][1] = (RENDERER_H - 1) / 2.f;

	glm::vec4 tmp(point.x, point.y, point.z, 1.0f);

	tmp = projection_matrix * camera_matrix * tmp;

	tmp /= tmp.w;
	*z_ndc = tmp.z;
	tmp = viewport_matrix * tmp;


	return glm::ivec2(glm::floor(tmp.x), glm::floor(tmp.y));

}

static bool TestVertexClip(glm::vec4 clip_vert)
{
	auto clip_x = clip_vert.x > clip_vert.w || clip_vert.x < -clip_vert.w;
	auto clip_y = clip_vert.y > clip_vert.w || clip_vert.y < -clip_vert.w;
	auto clip_z = clip_vert.z > clip_vert.w || clip_vert.z < -clip_vert.w;

	return clip_x || clip_y || clip_z;
}

static void TestRenderMesh(srz::Renderer& renderer, const Mesh& m, glm::vec3 translation, glm::vec3 rotation, glm::vec3 scale)
{
	faces_culled = 0;
	faces_clipped = 0;
	glm::vec3 camera_pos = glm::vec3(0, 0, -10);
	glm::vec3 camera_view = glm::vec3(0, 0, 1);
	glm::vec3 camera_up = glm::vec3(0, 1, 0);

	glm::mat4 camera_matrix = glm::lookAt
	(
		camera_pos,
		camera_view,
		camera_up
	);

	glm::mat4 projection_matrix = glm::perspectiveFov
	(
		glm::radians(60.f),
		static_cast<float>(RENDERER_W),
		static_cast<float>(RENDERER_H),
		2.f,
		20.f
	);

	glm::mat4 viewport_matrix = glm::mat4(1.0f);
	viewport_matrix[0][0] = RENDERER_W / 2.f;
	viewport_matrix[1][1] = -RENDERER_H / 2.f;
	viewport_matrix[3][0] = (RENDERER_W - 1) / 2.f;
	viewport_matrix[3][1] = (RENDERER_H - 1) / 2.f;

	glm::mat4 T = glm::translate(glm::mat4(1.0f), translation);
	glm::mat4 R = glm::eulerAngleXYZ(glm::radians(rotation.x), glm::radians(rotation.y), glm::radians(rotation.z));
	glm::mat4 S = glm::scale(glm::mat4(1.0f), scale);
	glm::mat4 model = T * R * S;


	for (std::size_t i = 0; i < m.indices.size(); i += 3)
	{

		auto idx1 = static_cast<srz::i32>(m.indices[i]) - 1;
		auto idx2 = static_cast<srz::i32>(m.indices[i + 1]) - 1;
		auto idx3 = static_cast<srz::i32>(m.indices[i + 2]) - 1;

		glm::vec4 a{ m.vertices[idx1], 1.0f };
		glm::vec4 b{ m.vertices[idx2], 1.0f };
		glm::vec4 c{ m.vertices[idx3], 1.0f };

		// World space
		a = model * a;
		b = model * b;
		c = model * c;

		// Camera space
		a = camera_matrix * a;
		b = camera_matrix * b;
		c = camera_matrix * c;

		//glm::vec3 normal = glm::cross(b - a, c - a);
		auto a3 = glm::vec3(a);
		auto b3 = glm::vec3(b);
		auto c3 = glm::vec3(c);

		glm::vec3 normal = glm::normalize(glm::cross(b3 - a3, c3 - a3));

		//// Backface culling
		// In camera/view space, the camera is at (0,0,0)
		// The vector to camera is (0,0,0) - x = -x = v_to_cam
		if (glm::dot(-a3, normal) < 0)
		{
			faces_culled++;
			continue;
		}

		// Clip space (projection)
		a = projection_matrix * a;
		b = projection_matrix * b;
		c = projection_matrix * c;

		if (TestVertexClip(a) || TestVertexClip(b) || TestVertexClip(c))
		{
			faces_clipped++;
			continue;
		}
		

		// ndc (perspective divide)
		a /= a.w;
		b /= b.w;
		c /= c.w;

		float z_a = a.z;
		float z_b = b.z;
		float z_c = c.z;


		//tmp /= tmp.w;
		//*z_ndc = tmp.z;
		//tmp = viewport_matrix * tmp;

		// Viewport
		a = viewport_matrix * a;
		b = viewport_matrix * b;
		c = viewport_matrix * c;

		//return glm::ivec2(glm::floor(tmp.x), glm::floor(tmp.y));

		srz::IPoint screen_a = srz::FromGlm(glm::ivec2(glm::floor(a.x), glm::floor(a.y))); 
		srz::IPoint screen_b = srz::FromGlm(glm::ivec2(glm::floor(b.x), glm::floor(b.y)));
		srz::IPoint screen_c = srz::FromGlm(glm::ivec2(glm::floor(c.x), glm::floor(c.y)));

		//srz::FromGlm(WorldToViewport(a, &a_z));
		//srz::IPoint screen_b = //srz::FromGlm(WorldToViewport(b, &b_z));
		//srz::IPoint screen_c = //srz::FromGlm(WorldToViewport(c, &c_z));
		renderer.ShadeTriangle(screen_a, screen_b, screen_c, z_a, z_b, z_c);
	}
}

int main(int argc, char** argv)
{

	if (SDL_Init(SDL_INIT_VIDEO) == false)
	{
		SDL_Log("Could not init video: %s\n", SDL_GetError());
		return -1;
	}

	//Mesh m = ParseMiniObj("C:\\Users\\Sergi\\cube.obj");
	Mesh m = ParseMiniObj("C:\\Users\\Sergi\\bunny.obj");

	//Mesh m;

	//m.vertices.push_back({ -1.0f, 1.f, 0.f });
	//m.vertices.push_back({ 1.0f, -1.0f, 0.f });
	//m.vertices.push_back({ -1.0f, -1.0f, 0.0f });

	//m.indices.push_back(1);
	//m.indices.push_back(2);
	//m.indices.push_back(3);





	SDL_Window *window = SDL_CreateWindow
	(
		"SoftRasterZero",
		SCREEN_W,
		SCREEN_H,
		SDL_WINDOW_RESIZABLE
	);



	srz::Renderer renderer(RENDERER_W, RENDERER_H);

	SDL_Surface* buffer_surface = SDL_CreateSurfaceFrom
	(
		RENDERER_W, 
		RENDERER_H, 
		SDL_PIXELFORMAT_RGBA8888, 
		renderer.GetVoidBufferData(),
		4 * RENDERER_W
	);

	SDL_Surface* window_surface = SDL_GetWindowSurface(window);
	SDL_Rect src_rect = { 0, 0, RENDERER_W, RENDERER_H };
	SDL_Rect dst_rect = { 0, 0, SCREEN_W, SCREEN_H};
	
	bool running = true;
	SDL_Event event;

	bool do_once = true;
	bool must_update = true;


	float frame_rate = 60.0f;
	Uint64 frame_time_ms = 16; //(1.0f / 60.0f) * 1000.0f;

	Uint64 delta_time = 0;
	Uint64 last_time = SDL_GetTicks();
	Uint64 acc = 0;

	glm::vec3 rotation_degrees(0.0f);
	glm::vec3 translation(0.0f);
	glm::vec3 scale(15.f);


	while (running)
	{
		auto current_time = SDL_GetTicks();
		delta_time = current_time - last_time;
		last_time = current_time;

		//std::cout << "dt: " << delta_time << std::endl;
		acc += delta_time;

		while (SDL_PollEvent(&event))
		{
			if (event.type == SDL_EVENT_QUIT)
			{
				running = false;
				break;
			}
		}

		const bool* key_states = SDL_GetKeyboardState(nullptr);

		glm::vec3 rot_input(0.0f);
		glm::vec3 transl_input(0.0f);

		if (key_states[SDL_SCANCODE_X])
		{
			rot_input.x = .1f * delta_time;
			must_update = true;
		}

		if (key_states[SDL_SCANCODE_Y])
		{
			rot_input.y = .1f * delta_time;
			must_update = true;
		}

		if (key_states[SDL_SCANCODE_Z])
		{
			rot_input.z = .1f * delta_time;
			must_update = true;
		}


		if (key_states[SDL_SCANCODE_W])
		{
			transl_input.z = 0.1f * delta_time;
			must_update = true;
		}

		if (key_states[SDL_SCANCODE_S])
		{
			transl_input.z -= 0.1f * delta_time;
			must_update = true;
		}


		if (key_states[SDL_SCANCODE_UP])
		{
			transl_input.y += 0.1f * delta_time;
			must_update = true;
		}

		if (key_states[SDL_SCANCODE_DOWN])
		{
			transl_input.y -= 0.1f * delta_time;
			must_update = true;
		}
		
		//if (must_update)
		//{
		
		if (must_update)
		{
			translation += transl_input;
			//translation = glm::max(glm::vec3(0, 0, -5), transl_input + translation);
			rotation_degrees += rot_input;


		Uint64 start_frame = SDL_GetTicks();
		///////////////////// RENDER SRZ /////////////////////
			renderer.NewFrame(srz::WHITE);
			TestRenderMesh(renderer, m, translation, rotation_degrees, scale);
			acc -= frame_time_ms;
		//////////////////////////////////////////////////////
		//std::cout << SDL_GetTicks() - start_frame << std::endl;

		}
		

		char title[256];
		std::snprintf(title, 256, "SRZ dt: %d ms  back-face culled: %d clipped: %d", delta_time, faces_culled, faces_clipped);
		SDL_SetWindowTitle(window, title);
		SDL_BlitSurfaceScaled(buffer_surface, &src_rect, window_surface, &dst_rect, SDL_SCALEMODE_LINEAR);
		SDL_UpdateWindowSurface(window);
		do_once = false;
		must_update = false;
	}

	SDL_DestroySurface(buffer_surface);
	SDL_DestroyWindow(window);

	return 0;
}