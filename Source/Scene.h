#pragma once
#include <glm/glm.hpp>
#include <vector>
#include <memory>

class Scene
{
public:
	Scene() = default;

	void Render(class Framebuffer& framebuffer, class Camera& camera);

private:
	glm::vec3 GetSkyColor(const struct Ray& ray) const;

	//std::vector<std::unique_ptr<class Object>> m_objects;
	glm::vec3 m_skyTop{ 0.5f, 0.7f, 1.0f };
	glm::vec3 m_skyBottom{ 1.0f, 1.0f, 1.0f };
};