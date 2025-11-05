#pragma once

#include "components/simple_scene.h"
#include "lab_m1/Tema2/lab_camera_t2.h"


namespace t2
{

    enum class GateInteraction {
        NO_INTERACTION,
        COLLISION,
        VALID_PASS
    };

    struct Tree {
        glm::vec3 position;
        float trunkHeight;
    };


    class Tema2 : public gfxc::SimpleScene
    {

        struct Gate {
            glm::vec3 position;
            float rotation;
            bool isPassed;
            glm::vec3 color;

            // Pentru coliziuni
            float width = 4.0f;
            float height = 3.0f;
            int orderIndex;
        };

    public:
        Tema2();
        ~Tema2();

        void Init() override;

    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        void RenderMesh(Mesh *mesh, Shader *shader, const glm::mat4 &modelMatrix) override;
        float GetTerrainHeight(float x, float z);

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;


        float propellerAngle = 0;
        glm::vec3 dronePosition = glm::vec3(0, 1, 0);
        float droneRotationY = 0;
        bool isFirstFrame = true;


        std::vector<glm::vec3> treePositions;
        std::vector<float> treeHeights;
        std::vector<Tree> trees;

        std::vector<Gate> gates;
        int currentGateIndex = 0;
        bool CheckTreeCollision(const glm::vec3& dronePos, const Tree& tree);


        void GenerateGates(int numGates);
        glm::vec3 GetNextValidGatePosition();
        bool CheckGateOverlap(const glm::vec3& pos, float rotation);
        GateInteraction CheckGateInteraction(const Gate& gate, const glm::vec3& position);




    protected:
        implemented::Camera2 *camera;
        glm::mat4 projectionMatrix;
        bool renderCameraTarget;

        // TODO(student): If you need any other class variables, define them here.
        float fovValue = 60;
        bool perspective = 1;
        float left = -5;
        float right = 5;
        float bottom = -5;
        float top = 5;
        // Din codul tău:
        const float barWidth = 0.2f;      // Grosimea porții
        const float droneRadius = 0.7f;   // Raza dronei
        float height = 3.0f;              // Înălțimea porții
        float width = 4.0f;              // Lățimea porții


    };
}   // name
