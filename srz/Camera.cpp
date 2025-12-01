#include "Camera.h"

glm::mat4 srz::PerspectiveCamera::GetViewMatrix()
{
	return glm::lookAt(this->position_, this->view_direction_, glm::vec3(0.0f, 1.0f, 0.0f));
}
