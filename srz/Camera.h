#pragma once

#ifndef  SRZ_CAMERA_H
#define SRZ_CAMERA_H

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

namespace srz
{
	class Camera
	{
	public:
		
		virtual glm::mat4 GetViewMatrix() = 0;

	};


	class PerspectiveCamera: public Camera
	{
	public:
		PerspectiveCamera(float fov) :
			fov_(fov),
			position_(glm::vec3(0.f)),
			view_direction_(glm::vec3(0.f, 0.f, 1.0f))
		{
		}

		PerspectiveCamera(float fov, glm::vec3 position, glm::vec3 view_direction_) :
			fov_(fov),
			position_(position),
			view_direction_(view_direction_)
		{
		}

		glm::mat4 GetViewMatrix() override;

		
	private:
		float fov_;
		glm::vec3 position_;
		glm::vec3 view_direction_;

	};
}


#endif // ! SRZ_CAMERA_H
