#include "Sphere.h"
#include "Intersection.h"

bool Sphere::Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
	float t;
	if (!Intersection::RaySphere(ray, m_position, m_radius, tMin, tMax, t))
	{
		return false;
	}

	hit.t = t;
	hit.m_point = ray.at(t);
	hit.m_normal = (hit.m_point - m_position) / m_radius;
	hit.m_material = this->m_material;

	return true;
}
