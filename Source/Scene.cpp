#include "Scene.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Ray.h"

void Scene::Render(Framebuffer& framebuffer, Camera& camera)
{
	for (int y = 0; y < framebuffer.GetHeight(); ++y)
	{
		for (int x = 0; x < framebuffer.GetWidth(); ++x)
		{
			// convert pixels to normalized uv coordinates
			float u = static_cast<float>(x + 0.5f) / static_cast<float>(framebuffer.GetWidth());
			float v = 1 - (static_cast<float>(y + 0.5f) / static_cast<float>(framebuffer.GetHeight()));
			glm::vec2 uv{ u, v };

			// generate ray from camera through viewport
			Ray ray = camera.GetRay(uv);

			// get color from ray
			glm::vec3 color = GetSkyColor(ray);

			// set the framebuffer pixel
			framebuffer.SetPixel(x, y, color);
		}
	}
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
	glm::vec3 normDir = glm::normalize(ray.m_direction);

	float t = (normDir.y + 1.0f) * 0.5f;

	glm::vec3 color = glm::mix(m_skyBottom, m_skyTop, t);

	return color;
}
