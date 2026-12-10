#include "Camera.h"
#include "Ray.h"

Ray Camera::GetRay(const glm::vec2& uv) const
{
    Ray ray;

	ray.m_origin = m_eye;

	glm::vec3 viewportPoint = m_lowerLeft + (uv.x * m_horizontal) + (uv.y * m_vertical);

	ray.m_direction = viewportPoint - ray.m_origin;

    return ray;
}

void Camera::CalculateViewport()
{
	float viewportHeight = 2.0f;
	float viewportWidth = m_aspectRatio * viewportHeight;
    
	m_horizontal = viewportWidth * m_right;
	m_vertical = viewportHeight * m_up;

	m_lowerLeft = m_eye + m_forward - (m_horizontal * 0.5f) - (m_vertical * 0.5f);
}