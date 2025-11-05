#pragma once
#include <string>
#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"

namespace objects3D {
    Mesh* CreateTerrain(const std::string &name, int gridWidth, int gridLength, glm::vec3 grassColor = glm::vec3(0.4f, 0.8f, 0.2f));
    Mesh* CreateBox(const std::string &name, glm::vec3 center, float width, float height, float depth, glm::vec3 color);
    Mesh* CreateDroneBody(const std::string& name, glm::vec3 color);
    Mesh* CreateCompleteDrone(const std::string& name);
    Mesh* CreateDronePropeller(const std::string& name, glm::vec3 center, glm::vec3 color);
    Mesh* CreateDroneDriveBox(const std::string& name, glm::vec3 center, glm::vec3 color);
    Mesh* CreateTree(const std::string& name, glm::vec3 position, float trunkHeight);
    Mesh* CreateTreeCrown(const std::string& name, float height, float baseRadius, glm::vec3 color);
    Mesh* CreateTreeTrunk(const std::string& name, float height, float radius, glm::vec3 color);
    Mesh* CreateGateFrame(const std::string& name, glm::vec3 color);


}