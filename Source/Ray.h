#pragma once
#include <glm/glm.hpp>
#include <iostream>

struct Ray {
	glm::vec3 m_origin;
	glm::vec3 m_direction;

	Ray() = default;
	Ray(const glm::vec3& origin, const glm::vec3& direction)
		: m_origin(origin), m_direction(glm::normalize(direction)) {
	}

	glm::vec3 at(float t) const {
		return m_origin + m_direction * t;
	}
	glm::vec3 operator*(float t) const {
		return at(t);
	}
};

struct HitRecord
{
	glm::vec3 m_point;
	glm::vec3 m_normal;
	float t;

	std::shared_ptr<class Material> m_material;
};