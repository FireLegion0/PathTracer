#pragma once
#include <glm/glm.hpp>

class Camera
{
public:
	Camera(float aspectRatio = 1.0f) :
		m_aspectRatio{ aspectRatio }
	{
		CalculateViewport();
	}

	struct Ray GetRay(const glm::vec2& uv) const;

private:
	void CalculateViewport();

private:
	glm::vec3 m_eye{ 0, 0, 0 };

	float m_aspectRatio{ 1.0f };

	glm::vec3 m_forward = glm::vec3(0, 0, -1);
	glm::vec3 m_up = glm::vec3(0, 1, 0);
	glm::vec3 m_right = glm::vec3(1, 0, 0);

	glm::vec3 m_lowerLeft{ 0 };
	glm::vec3 m_horizontal{ 0 };
	glm::vec3 m_vertical{ 0 };
};