#pragma once

#include "Scene/Hittable.h"

class Scene
{
    public:
        void Add(std::shared_ptr<Hittable> object) { m_World.Add(std::move(object)); }
		const HittableList& World() const { return m_World; }

    private:
		HittableList m_World;
};