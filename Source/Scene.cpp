#include "Scene.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Ray.h"
#include "Object.h"

#include <iostream>

void Scene::Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples)
{
	numSamples = glm::max<size_t>(1, numSamples);

	for (int y = 0; y < framebuffer.GetHeight(); ++y)
	{
		for (int x = 0; x < framebuffer.GetWidth(); ++x)
		{
			// convert pixels to normalized uv coordinates
			glm::vec3 color{ 0.0f, 0.0f, 0.0f };

			
			float u = static_cast<float>(x + 0.5f) / static_cast<float>(framebuffer.GetWidth());
			float v = 1 - (static_cast<float>(y + 0.5f) / static_cast<float>(framebuffer.GetHeight()));
			glm::vec2 uv{ u, v };

			// generate ray from camera through viewport
			Ray ray = camera.GetRay(uv);

			//Initialize the hit record
			HitRecord record;
			bool hit = false;
			float closetT = std::numeric_limits<float>::infinity();

			//Test the ray against each object
			for (auto& obj : m_objects)
			{
				if (obj->Hit(ray, 0.01f, closetT, record))
				{
					closetT = record.t;
					hit = true;
				}
			}

			// get color from ray
			color += (hit) ? record.m_color : GetSkyColor(ray);

			// set the framebuffer pixel
			framebuffer.SetPixel(x, y, color);
		}
	}
}

void Scene::AddObject(std::unique_ptr<class Object> object)
{
	m_objects.push_back(std::move(object));
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
	glm::vec3 normDir = glm::normalize(ray.m_direction);

	float t = (normDir.y + 1.0f) * 0.5f;

	glm::vec3 color = glm::mix(m_skyBottom, m_skyTop, t);

	return color;
}
