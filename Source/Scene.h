#pragma once
#include <glm/glm.hpp>
#include <vector>
#include <memory>

class Scene
{
public:
	Scene() = default;

	void Render(class Framebuffer& framebuffer, class Camera& camera, size_t numSamples = 1);

	void AddObject(std::unique_ptr<class Object> object);

private:
	glm::vec3 Trace(const struct Ray& ray, int depth);

	glm::vec3 GetSkyColor(const struct Ray& ray) const;

	std::vector<std::unique_ptr<class Object>> m_objects;
	glm::vec3 m_skyTop{ 0.5f, 0.7f, 1.0f };
	glm::vec3 m_skyBottom{ 1.0f, 1.0f, 1.0f };
};