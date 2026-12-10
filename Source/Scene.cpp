#include "Scene.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Ray.h"
#include "Object.h"
#include "Random.h"

#include <iostream>

void Scene::Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples)
{
	// Make sure there is at least one sample.
	numSamples = glm::max<size_t>(1, numSamples);

	for (int y = 0; y < framebuffer.GetHeight(); y++)
	{
		for (int x = 0; x < framebuffer.GetWidth(); x++)
		{
			// Accumulate the color contributions for this pixel.
			glm::vec3 color{ 0.0f, 0.0f, 0.0f };

			for (size_t i = 0; i < numSamples; i++)
			{
				// Get a random location within the pixel for this sample.
				glm::vec2 offset{ Random::GetFloat(), Random::GetFloat() };

				// Convert pixel coordinates to normalized UV coordinates.
				float u = (x + offset.x) / framebuffer.GetWidth();
				float v = 1.0f - ((y + offset.y) / framebuffer.GetHeight());
				glm::vec2 uv{ u, v };

				// Generate a ray from the camera through the viewport.
				Ray ray = camera.GetRay(uv);

				// Trace the ray and add its color to the pixel's accumulated color.
				color += Trace(ray, 5);

				//std::cout << "Sample: " << i << std::endl;
			}

			// Average the accumulated sample colors.
			color /= (float)numSamples;

			glm::vec3 pixelColor = color;

			// Set the framebuffer pixel.
			framebuffer.SetPixel(x, y, pixelColor);
			//std::cout << "x val: " << x << std::endl;
		}
		std::cout << "y val: " << y << std::endl;
	}
}

void Scene::AddObject(std::unique_ptr<class Object> object)
{
	m_objects.push_back(std::move(object));
}

glm::vec3 Scene::Trace(const Ray& ray, int depth)
{
	if (depth == 0) return { 0.0f, 0.0f, 0.0f };

	// find the closest object intersected by this ray
	HitRecord record;
	bool hit = false;
	float closest = std::numeric_limits<float>::infinity();
	for (auto& object : m_objects)
	{
		if (object->Hit(ray, 0.01f, closest, record))
		{
			closest = record.t;
			hit = true;
		}
	}

	// get color from ray
	if (hit)
	{
		glm::vec3 attenuation;
		Ray scatter;
		if (record.m_material->Scatter(ray, record, attenuation, scatter))
			return attenuation * Trace(scatter, depth - 1);

		return record.m_material->GetEmission();
	}

	return GetSkyColor(ray);
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
	glm::vec3 normDir = glm::normalize(ray.m_direction);

	float t = (normDir.y + 1.0f) * 0.5f;

	glm::vec3 color = glm::mix(m_skyBottom, m_skyTop, t);

	return color;
}
