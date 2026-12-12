#include "world/Moon.h"

#include "scene/Scene.h"
#include "mesh/GeometryLibrary.h"
#include "world/EnvironmentBuilder.h"

void Moon::spawn(Scene& scene, const GeometryLibrary& geometries) {

	this->sceneObject_ = EnvironmentBuilder::createMoon(
		scene, geometries.sphere
	);
	
	const std::size_t discPart = scene.addPart(sceneObject_, geometries.sphere, "Disc");
	Instance& disc = scene.object(sceneObject_).instances[0];   // created by createMoon

	disc.useUniformColor = true;

	disc.color = glm::vec3(0.85f, 0.90f, 1.0f);  
	disc.material.lighting = false;               // it emits light, it is not lit

	Object& object = scene.object(sceneObject_);
	object.selectable = false;
	object.excludeFromAutoFit = true;
}

void Moon::followCamera(Scene& scene, const glm::vec3& cameraPosition) const {
	if (!hasSceneObject()) return;

	const glm::vec3 toMoon = -glm::normalize(direction);

	scene.object(sceneObject_).setTRS(
		cameraPosition + toMoon * distance,
		glm::vec3(0.0f), 
		glm::vec3(radius)
	);
}