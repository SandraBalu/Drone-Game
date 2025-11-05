#include "object3DTema2.h"

namespace objects3D {
    // Creeaza un teren 3D sub forma de grid
    Mesh* CreateTerrain(const std::string& name, int gridWidth, int gridLength, glm::vec3 grassColor)
    {
        std::vector<VertexFormat> vertices;
        std::vector<unsigned int> indices;

        float cellWidth = 1.0f;
        for (int z = 0; z <= gridLength; z++) {
            for (int x = 0; x <= gridWidth; x++) {
                // Calculeaza pozitia si coordonatele UV
                float xPos = (x - gridWidth/2) * cellWidth;
                float zPos = (z - gridLength/2) * cellWidth;
                float u = (float)x / gridWidth;
                float v = (float)z / gridLength;

                glm::vec3 position(xPos, 0, zPos);
                glm::vec3 normal(0, 1, 0);
                glm::vec2 texCoord(u, v);

                vertices.push_back(VertexFormat(position, normal, grassColor, texCoord));
            }
        }

        // Genereaza triunghiurile pentru fiecare celula
        for (int z = 0; z < gridLength; z++) {
            for (int x = 0; x < gridWidth; x++) {
                unsigned int topLeft = z * (gridWidth + 1) + x;
                unsigned int topRight = topLeft + 1;
                unsigned int bottomLeft = (z + 1) * (gridWidth + 1) + x;
                unsigned int bottomRight = bottomLeft + 1;

                indices.push_back(topLeft);
                indices.push_back(bottomLeft);
                indices.push_back(topRight);

                indices.push_back(topRight);
                indices.push_back(bottomLeft);
                indices.push_back(bottomRight);
            }
        }

        Mesh* terrain = new Mesh(name);
        terrain->InitFromData(vertices, indices);
        return terrain;
    }

    // Creeaza un cub 3D cu dimensiunile si culoarea specificate
    Mesh* CreateBox(const std::string& name, glm::vec3 center, float width, float height, float depth, glm::vec3 color)
    {
        std::vector<VertexFormat> vertices;
        std::vector<unsigned int> indices;

        float w2 = width / 2.0f;
        float h2 = height / 2.0f;
        float d2 = depth / 2.0f;

        // Defineste cele 8 varfuri ale cubului
        vertices = {
            VertexFormat(center + glm::vec3(-w2, -h2, -d2), color),
            VertexFormat(center + glm::vec3(w2, -h2, -d2), color),
            VertexFormat(center + glm::vec3(w2, h2, -d2), color),
            VertexFormat(center + glm::vec3(-w2, h2, -d2), color),
            VertexFormat(center + glm::vec3(-w2, -h2, d2), color),
            VertexFormat(center + glm::vec3(w2, -h2, d2), color),
            VertexFormat(center + glm::vec3(w2, h2, d2), color),
            VertexFormat(center + glm::vec3(-w2, h2, d2), color)
        };

        // Defineste fetele cubului folosind triunghiuri
        indices = {
            0, 1, 2,    0, 2, 3,    // fata
            1, 5, 6,    1, 6, 2,    // dreapta
            5, 4, 7,    5, 7, 6,    // spate
            4, 0, 3,    4, 3, 7,    // stanga
            3, 2, 6,    3, 6, 7,    // sus
            4, 5, 1,    4, 1, 0     // jos
        };

        Mesh* box = new Mesh(name);
        box->InitFromData(vertices, indices);
        return box;
    }

    // Creeaza corpul dronei in forma de X
    Mesh* CreateDroneBody(const std::string& name, glm::vec3 color) {
        float length = 1.4f;
        float width = 0.1f;
        float height = 0.1f;

        std::vector<VertexFormat> vertices;
        std::vector<unsigned int> indices;

        // Creeaza primul brat (orizontal)
        auto arm1Vertices = CreateBox("", glm::vec3(0), length, height, width, color)->vertices;
        auto arm1Indices = CreateBox("", glm::vec3(0), length, height, width, color)->indices;

        vertices.insert(vertices.end(), arm1Vertices.begin(), arm1Vertices.end());
        indices.insert(indices.end(), arm1Indices.begin(), arm1Indices.end());

        // Creeaza al doilea brat (vertical)
        auto arm2Vertices = CreateBox("", glm::vec3(0), width, height, length, color)->vertices;
        auto arm2Indices = CreateBox("", glm::vec3(0), width, height, length, color)->indices;

        for(auto& index : arm2Indices) {
            index += arm1Vertices.size();
        }

        vertices.insert(vertices.end(), arm2Vertices.begin(), arm2Vertices.end());
        indices.insert(indices.end(), arm2Indices.begin(), arm2Indices.end());

        Mesh* droneBody = new Mesh(name);
        droneBody->InitFromData(vertices, indices);
        return droneBody;
    }

    // Creeaza cutia pentru motorul dronei
    Mesh* CreateDroneDriveBox(const std::string& name, glm::vec3 center, glm::vec3 color) {
        return CreateBox(name, center, 0.1, 0.2, 0.1, color);
    }

    // Creeaza elicea dronei
    Mesh* CreateDronePropeller(const std::string& name, glm::vec3 center, glm::vec3 color) {
        float length = 0.4f;
        float width = 0.05f;
        float height = 0.02f;
        return CreateBox(name, center, length, height, width, color);
    }

    // Asambleaza toate componentele dronei
    Mesh* CreateCompleteDrone(const std::string& name) {
        std::vector<VertexFormat> vertices;
        std::vector<unsigned int> indices;

        // Defineste culorile componentelor
        glm::vec3 bodyColor(0.9f, 0.9f, 0.9f);
        glm::vec3 motorColor(0.3f, 0.3f, 0.3f);

        auto bodyMesh = CreateDroneBody("", bodyColor);
        vertices.insert(vertices.end(), bodyMesh->vertices.begin(), bodyMesh->vertices.end());
        indices.insert(indices.end(), bodyMesh->indices.begin(), bodyMesh->indices.end());

        // Pozitioneaza motoarele
        glm::vec3 motorPositions[4] = {
            glm::vec3(0.7f, 0.05, 0),
            glm::vec3(-0.7f, 0.05, 0),
            glm::vec3(0, 0.05, 0.7f),
            glm::vec3(0, 0.05, -0.7f)
        };

        for(int i = 0; i < 4; i++) {
            auto motorMesh = CreateDroneDriveBox("", motorPositions[i], bodyColor);

            for(auto& index : motorMesh->indices) {
                index += vertices.size();
            }

            vertices.insert(vertices.end(), motorMesh->vertices.begin(), motorMesh->vertices.end());
            indices.insert(indices.end(), motorMesh->indices.begin(), motorMesh->indices.end());
        }

        Mesh* drone = new Mesh(name);
        drone->InitFromData(vertices, indices);
        return drone;
    }

    // Creeaza trunchiul cilindric al copacului
    Mesh* CreateTreeTrunk(const std::string& name, float height, float radius, glm::vec3 color) {
        std::vector<VertexFormat> vertices;
        std::vector<unsigned int> indices;
        int segments = 16;

        for(int i = 0; i <= segments; i++) {
            float angle = (2.0f * M_PI * i) / segments;
            float x = cos(angle) * radius;
            float z = sin(angle) * radius;

            vertices.push_back(VertexFormat(glm::vec3(x, 0, z), color));
            vertices.push_back(VertexFormat(glm::vec3(x, height, z), color));
        }

        for(int i = 0; i < segments; i++) {
            int base = i * 2;
            indices.push_back(base);
            indices.push_back(base + 1);
            indices.push_back(base + 2);

            indices.push_back(base + 1);
            indices.push_back(base + 3);
            indices.push_back(base + 2);
        }

        Mesh* trunk = new Mesh(name);
        trunk->InitFromData(vertices, indices);
        return trunk;
    }

    // Creeaza coroana conica a copacului
    Mesh* CreateTreeCrown(const std::string& name, float height, float baseRadius, glm::vec3 color) {
        std::vector<VertexFormat> vertices;
        std::vector<unsigned int> indices;
        int segments = 16;

        vertices.push_back(VertexFormat(glm::vec3(0, height, 0), color));

        for(int i = 0; i <= segments; i++) {
            float angle = (2.0f * M_PI * i) / segments;
            float x = cos(angle) * baseRadius;
            float z = sin(angle) * baseRadius;
            vertices.push_back(VertexFormat(glm::vec3(x, 0, z), color));

            if (i < segments) {
                indices.push_back(0);
                indices.push_back(i + 1);
                indices.push_back(i + 2);

                indices.push_back(1);
                indices.push_back(i + 2);
                indices.push_back(i + 1);
            }
        }

        Mesh* crown = new Mesh(name);
        crown->InitFromData(vertices, indices);
        return crown;
    }

    // Creeaza un copac complet cu trunchi si coroana
    Mesh* CreateTree(const std::string& name, glm::vec3 position, float trunkHeight) {
        std::vector<VertexFormat> vertices;
        std::vector<unsigned int> indices;

        glm::vec3 trunkColor(0.25f, 0.12f, 0.07f);
        glm::vec3 crownColor(0.1f, 0.4f, 0.1f);

        auto trunkMesh = CreateTreeTrunk("", trunkHeight, 0.2f, trunkColor);
        vertices = trunkMesh->vertices;
        indices = trunkMesh->indices;

        float crownSpacing = 0.8f;

        // Adauga trei niveluri de coroana
        for (int i = 0; i < 3; i++) {
            float currentHeight = trunkHeight + i * crownSpacing;
            float radius = 1.0f - i * 0.2f;
            auto crownMesh = CreateTreeCrown("", 1.5f, radius, crownColor);

            for(auto& vertex : crownMesh->vertices) {
                vertex.position.y += currentHeight;
            }

            for(auto& index : crownMesh->indices) {
                index += vertices.size();
            }

            vertices.insert(vertices.end(), crownMesh->vertices.begin(), crownMesh->vertices.end());
            indices.insert(indices.end(), crownMesh->indices.begin(), crownMesh->indices.end());
        }

        for(auto& vertex : vertices) {
            vertex.position += position;
        }

        Mesh* tree = new Mesh(name);
        tree->InitFromData(vertices, indices);
        return tree;
    }

    // Creeaza cadrul portii cu stalpi si grinda superioara
    Mesh* CreateGateFrame(const std::string& name, glm::vec3 color) {
        std::vector<VertexFormat> vertices;
        std::vector<unsigned int> indices;

        float height = 3.0f;
        float width = 4.0f;
        float thickness = 0.2f;
        float depth = 0.2f;

        auto addBox = [&vertices, &indices](glm::vec3 center, float w, float h, float d, glm::vec3 color) {
            unsigned int baseIndex = static_cast<unsigned int>(vertices.size());

            vertices.push_back(VertexFormat(center + glm::vec3(-w/2, -h/2, -d/2), color));
            vertices.push_back(VertexFormat(center + glm::vec3(w/2, -h/2, -d/2), color));
            vertices.push_back(VertexFormat(center + glm::vec3(w/2, h/2, -d/2), color));
            vertices.push_back(VertexFormat(center + glm::vec3(-w/2, h/2, -d/2), color));
            vertices.push_back(VertexFormat(center + glm::vec3(-w/2, -h/2, d/2), color));
            vertices.push_back(VertexFormat(center + glm::vec3(w/2, -h/2, d/2), color));
            vertices.push_back(VertexFormat(center + glm::vec3(w/2, h/2, d/2), color));
            vertices.push_back(VertexFormat(center + glm::vec3(-w/2, h/2, d/2), color));

            std::vector<unsigned int> boxIndices = {
                baseIndex + 0, baseIndex + 1, baseIndex + 2,
                baseIndex + 0, baseIndex + 2, baseIndex + 3,
                baseIndex + 1, baseIndex + 5, baseIndex + 6,
                baseIndex + 1, baseIndex + 6, baseIndex + 2,
                baseIndex + 5, baseIndex + 4, baseIndex + 7,
                baseIndex + 5, baseIndex + 7, baseIndex + 6,
                baseIndex + 4, baseIndex + 0, baseIndex + 3,
                baseIndex + 4, baseIndex + 3, baseIndex + 7,
                baseIndex + 3, baseIndex + 2, baseIndex + 6,
                baseIndex + 3, baseIndex + 6, baseIndex + 7,
                baseIndex + 4, baseIndex + 5, baseIndex + 1,
                baseIndex + 4, baseIndex + 1, baseIndex + 0
            };

            indices.insert(indices.end(), boxIndices.begin(), boxIndices.end());
        };

        // Adauga stalpul stang
        addBox(glm::vec3(-width/2, height/2, 0),
               thickness, height, depth, color);

        // Adauga stalpul drept
        addBox(glm::vec3(width/2, height/2, 0),
               thickness, height, depth, color);

        // Adauga grinda superioara
        addBox(glm::vec3(0, height - thickness/2, 0),
               width + thickness, thickness, depth, color);

        Mesh* gate = new Mesh(name);
        gate->InitFromData(vertices, indices);
        return gate;
    }

}