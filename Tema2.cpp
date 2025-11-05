
#include "lab_m1/Tema2/Tema2.h"
#include "object3DTema2.h"


#include <vector>
#include <string>
#include <iostream>

using namespace std;
using namespace t2;

Tema2::Tema2()
{
}

Tema2::~Tema2()
{
}

void Tema2::Init()
{
    renderCameraTarget = false;

    camera = new implemented::Camera2();
    camera->Set(glm::vec3(0, 2, 3.5f), glm::vec3(0, 1, 0), glm::vec3(0, 1, 0));

    // Creare teren și încărcare shadere
    Mesh* terrain = objects3D::CreateTerrain("terrain", 50, 50, glm::vec3(0.2f, 0.6f, 0.1f));
    AddMeshToList(terrain);

    Mesh* body = objects3D::CreateDroneBody("droneBody", glm::vec3(0.9, 0.9, 0.9));
    AddMeshToList(body);

    // Cream drona fara elice
    Mesh* drone = objects3D::CreateCompleteDrone("drone");
    AddMeshToList(drone);

    // Cream cele 4 elice separat
    glm::vec3 propColor(0.1f, 0.1f, 0.1f);

    for(int i = 0; i < 4; i++) {
        std::string propName = "propeller" + std::to_string(i);
        Mesh* propeller = objects3D::CreateDronePropeller(propName, glm::vec3(0), propColor);
        AddMeshToList(propeller);
    }


    camera = new implemented::Camera2();
    // Modificăm setarea inițială a camerei pentru vedere diagonală
    camera->Set(
     glm::vec3(0, 4, 6),     // poziția camerei mai centrată
     glm::vec3(0, 0, 0),     // privește spre centru
     glm::vec3(0, 1, 0)      // up vector
 );



    srand(time(0));
    float safeRadius = 5.0f;  // Raza zonei sigure în jurul punctului de start

    for(int i = 0; i < 30; i++) {
        float x, z;
        bool validPosition = false;

        while (!validPosition) {
            x = (rand() % 40) - 20;
            z = (rand() % 40) - 20;
            float distanceFromStart = sqrt(x*x + z*z);

            if (distanceFromStart > safeRadius) {
                validPosition = true;
            }
        }

        float variation = (rand() % 100) / 100.0f;
        float trunkHeight = 2.0f - variation;

        Tree tree;
        tree.position = glm::vec3(x, 0, z);
        tree.trunkHeight = trunkHeight;
        trees.push_back(tree);

        std::string treeName = "tree" + std::to_string(i);
        Mesh* treeMesh = objects3D::CreateTree(treeName, tree.position, trunkHeight);
        AddMeshToList(treeMesh);
    }


    Mesh* gateMesh = objects3D::CreateGateFrame("gate", glm::vec3(0.7f));
    AddMeshToList(gateMesh);
    gates.clear();
    std::vector<int> gateOrder;
    int numGates = 5;  // Numărul de porți

    // Cream ordinea porților
    for (int i = 0; i < numGates; i++) {
        gateOrder.push_back(i);
    }

    // Amestecam ordinea aleator
    std::random_shuffle(gateOrder.begin(), gateOrder.end());

    // Generam porțile în ordinea amestecată
    for (int i = 0; i < numGates; i++) {
        Gate gate;
        gate.position = GetNextValidGatePosition();
        gate.rotation = static_cast<float>(rand()) / RAND_MAX * 2 * M_PI;
        gate.isPassed = false;
        gate.orderIndex = gateOrder[i];

        // Prima poarta din ordine (orderIndex == 0) va fi verde
        gate.color = (gate.orderIndex == 0) ? glm::vec3(0, 1, 0) : glm::vec3(0.7f, 0.7f, 0.7f);
        gates.push_back(gate);
    }

    // Sortam porțile dupa orderIndex pentru a ușura gasirea urmatoarei porți
    std::sort(gates.begin(), gates.end(),
        [](const Gate& a, const Gate& b) { return a.orderIndex < b.orderIndex; });

    currentGateIndex = 0;


    {
        Shader* shader = new Shader("TerrainShader");
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema2", "shaders", "VertexShader.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema2", "shaders", "FragmentShader.glsl"), GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }

    {
        Shader* shader = new Shader("ColorShader");
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema2", "shaders", "ColorVertexShader.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema2", "shaders", "ColorFragmentShader.glsl"), GL_FRAGMENT_SHADER);
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }

}

void Tema2::FrameStart()
{
    // Clears the color buffer (using the previously set color) and depth buffer
    // Setam culoarea pt cer
    glClearColor(0.392, 0.584, 0.929, 1.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::ivec2 resolution = window->GetResolution();
    // Sets the screen area where to draw
    glViewport(0, 0, resolution.x, resolution.y);
}


void Tema2::Update(float deltaTimeSeconds)
{
    // Render terrain
    shaders["TerrainShader"]->Use();
    glUniform1f(glGetUniformLocation(shaders["TerrainShader"]->program, "Time"), Engine::GetElapsedTime());

    {
        glm::mat4 modelMatrix = glm::mat4(1);
        RenderMesh(meshes["terrain"], shaders["TerrainShader"], modelMatrix);
    }

    propellerAngle += deltaTimeSeconds * 10.0f;

    // Randam drona
    glm::mat4 modelMatrix = glm::mat4(1);
    modelMatrix = glm::translate(modelMatrix, dronePosition);
    modelMatrix = glm::rotate(modelMatrix, droneRotationY, glm::vec3(0, 1, 0));
    RenderMesh(meshes["drone"], shaders["VertexColor"], modelMatrix);


    // Randam elicele
    glm::vec3 motorPositions[4] = {
        glm::vec3(0.7f, 0.05f, 0),
        glm::vec3(-0.7f, 0.05f, 0),
        glm::vec3(0, 0.05f, 0.7f),
        glm::vec3(0, 0.05f, -0.7f)
    };

    for(int i = 0; i < 4; i++) {
        std::string propName = "propeller" + std::to_string(i);

        glm::mat4 propMatrix = modelMatrix;
        propMatrix = glm::translate(propMatrix, motorPositions[i]);
        propMatrix = glm::translate(propMatrix, glm::vec3(0, 0.11f, 0));
        float rotationAngle = (i % 2 == 0) ? propellerAngle : -propellerAngle;
        propMatrix = glm::rotate(propMatrix, rotationAngle, glm::vec3(0, 1, 0));

        RenderMesh(meshes[propName], shaders["VertexColor"], propMatrix);
    }


     // Render the camera target.
     if (renderCameraTarget)
     {
         glm::mat4 modelMatrix = glm::mat4(1);
         modelMatrix = glm::translate(modelMatrix, camera->GetTargetPosition());
         modelMatrix = glm::scale(modelMatrix, glm::vec3(0.1f));
         RenderMesh(meshes["sphere"], shaders["VertexNormal"], modelMatrix);
     }

    for(int i = 0; i < 30; i++) {
        std::string treeName = "tree" + std::to_string(i);
        glm::mat4 modelMatrix = glm::mat4(1);
        RenderMesh(meshes[treeName], shaders["VertexColor"], modelMatrix);
    }


    // La randarea porților în Update()
    for (const auto& gate : gates) {
        glm::mat4 modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, gate.position);
        modelMatrix = glm::rotate(modelMatrix, gate.rotation, glm::vec3(0, 1, 0));

        shaders["ColorShader"]->Use();
        glUniform3fv(glGetUniformLocation(shaders["ColorShader"]->program, "color"), 1, glm::value_ptr(gate.color));

        RenderMesh(meshes["gate"], shaders["ColorShader"], modelMatrix);
    }


    if(perspective == 1)
        projectionMatrix = glm::perspective(RADIANS(fovValue), window->props.aspectRatio, 0.01f, 200.0f);
    else
        projectionMatrix = glm::ortho(left, right, bottom, top, 0.01f, 200.0f);


}


void Tema2::FrameEnd()
{
    DrawCoordinateSystem(camera->GetViewMatrix(), projectionMatrix);

}


void Tema2::OnInputUpdate(float deltaTime, int mods)
{
    float droneSpeed = 6.0f;
    float cameraSpeed = 2.0f;

    // Daca ținem SHIFT, controlam doar camera
    if (window->KeyHold(GLFW_KEY_LEFT_SHIFT) || window->KeyHold(GLFW_KEY_RIGHT_SHIFT))
    {
        if (window->KeyHold(GLFW_KEY_W)) {
            camera->TranslateForward(deltaTime * cameraSpeed);
        }

        if (window->KeyHold(GLFW_KEY_A)) {
            camera->TranslateRight(-deltaTime * cameraSpeed);
        }

        if (window->KeyHold(GLFW_KEY_S)) {
            camera->TranslateForward(-deltaTime * cameraSpeed);
        }

        if (window->KeyHold(GLFW_KEY_D)) {
            camera->TranslateRight(deltaTime * cameraSpeed);
        }

        if (window->KeyHold(GLFW_KEY_Q)) {
            camera->TranslateUpward(deltaTime * cameraSpeed);
        }

        if (window->KeyHold(GLFW_KEY_E)) {
            camera->TranslateUpward(-deltaTime * cameraSpeed);
        }

        // Adăugăm rotația camerei
        if (window->KeyHold(GLFW_KEY_R)) {
            camera->RotateThirdPerson_OY(-deltaTime * 2.0f);
        }
        if (window->KeyHold(GLFW_KEY_T)) {
            camera->RotateThirdPerson_OY(deltaTime * 2.0f);
        }



    } else {
        // Salvam poziția curenta pentru a verifica coliziunile
        glm::vec3 newPosition = dronePosition;

        // Calculam direcțiile de mișcare în funcție de rotația dronei
        glm::vec3 forward(sin(droneRotationY), 0, cos(droneRotationY));
        glm::vec3 right(cos(droneRotationY), 0, -sin(droneRotationY));

        // Normalizam vectorii pentru a menține viteza constantă
        forward = glm::normalize(forward);
        right = glm::normalize(right);

        // Controlul dronei
        if (window->KeyHold(GLFW_KEY_W)) {
            newPosition += forward * droneSpeed * deltaTime;
        }
        if (window->KeyHold(GLFW_KEY_S)) {
            newPosition -= forward * droneSpeed * deltaTime;
        }
        if (window->KeyHold(GLFW_KEY_A)) {
            newPosition -= right * droneSpeed * deltaTime;
        }
        if (window->KeyHold(GLFW_KEY_D)) {
            newPosition += right * droneSpeed * deltaTime;
        }
        if (window->KeyHold(GLFW_KEY_Q)) {
            newPosition.y += droneSpeed * deltaTime;
        }
        if (window->KeyHold(GLFW_KEY_E)) {
            newPosition.y -= droneSpeed * deltaTime;
        }

        // Verificam coliziunile cu copacii
        bool collision = false;

        for(const auto& tree : trees) {
            if (CheckTreeCollision(newPosition, tree)) {
                collision = true;
                break;
            }
        }

        if (!collision) {  // dacă nu exista coliziune cu copacii
            bool canMove = true;
            glm::vec3 oldPos = dronePosition;

            // Verifica inalțimea terenului la noua poziție
            float terrainHeight = GetTerrainHeight(newPosition.x, newPosition.z);
            if (newPosition.y < terrainHeight + 0.4f) { // adăugăm un offset mic pentru siguranță
                newPosition.y = terrainHeight + 0.5f;
            }


            // Verificam interacțiunea cu toate porțile
            for (Gate& gate : gates) {
                GateInteraction interaction = CheckGateInteraction(gate, newPosition);

                if (interaction == GateInteraction::COLLISION) {
                    canMove = false;
                    break;
                } else if (interaction == GateInteraction::VALID_PASS) {
                    // Procesam trecerea valida prin poarta curenta
                    if (gate.orderIndex == currentGateIndex && !gate.isPassed) {
                        gate.isPassed = true;
                        gate.color = glm::vec3(0.3f);  // Schimbam culoarea porții trecute

                        if (currentGateIndex < gates.size() - 1) {
                            currentGateIndex++;
                            gates[currentGateIndex].color = glm::vec3(0, 1, 0);  // Urmatoarea poarta devine verde
                        } else {
                            std::cout << "Course completed!" << std::endl;
                        }
                    }
                }
            }

            if (canMove) {
                dronePosition = newPosition;
            }
        }

        if (window->KeyHold(GLFW_KEY_R)) {
            droneRotationY += deltaTime * 2.0f;
        }
        if (window->KeyHold(GLFW_KEY_T)) {
            droneRotationY -= deltaTime * 2.0f;
        }

        // Restul codului pentru cameră rămâne neschimbat
        float cameraDistance = 20.0f;
        float cameraHeight = 4.0f;
        float rightOffset = 5.0f;

        glm::vec3 cameraOffset = glm::vec3(
            sin(droneRotationY) * cameraDistance + rightOffset * cos(droneRotationY),
            cameraHeight,
            cos(droneRotationY) * cameraDistance - rightOffset * sin(droneRotationY)
        );

        glm::vec3 targetOffset = glm::vec3(
            sin(droneRotationY) * 10.0f + rightOffset * cos(droneRotationY),
            4.0f,
            cos(droneRotationY) * 10.0f - rightOffset * sin(droneRotationY)
        );

        glm::vec3 cameraPosition = dronePosition + cameraOffset;
        glm::vec3 targetPoint = dronePosition + targetOffset;

        camera->Set(
            cameraPosition,
            targetPoint,
            glm::vec3(0, 1, 0)
        );
    }
}


void Tema2::OnKeyPress(int key, int mods)
{
    if (key == GLFW_KEY_T)
    {
        renderCameraTarget = !renderCameraTarget;
    }

    if (key == GLFW_KEY_P)
    {
        perspective = 1;
    }

    if (key == GLFW_KEY_O)
    {
        perspective = 0;
    }

}


void Tema2::OnKeyRelease(int key, int mods)
{
}


void Tema2::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{

    if (window->MouseHold(GLFW_MOUSE_BUTTON_RIGHT))
    {
        float sensivityOX = 0.001f;
        float sensivityOY = 0.001f;

        if (window->GetSpecialKeyState() == 0) {
             renderCameraTarget = false;
             camera->RotateFirstPerson_OX(sensivityOX * -deltaY);
             camera->RotateFirstPerson_OY(sensivityOY * -deltaX);

        }

        if (window->GetSpecialKeyState() & GLFW_MOD_CONTROL) {
            renderCameraTarget = true;
            camera->RotateThirdPerson_OX(sensivityOX * -deltaY);
            camera->RotateThirdPerson_OY(sensivityOY * -deltaX);

        }
    }
}


glm::vec3 Tema2::GetNextValidGatePosition() {
    const int MAX_ATTEMPTS = 100;
    for (int attempt = 0; attempt < MAX_ATTEMPTS; attempt++) {
        float x = (rand() % 40) - 20;
        float z = (rand() % 40) - 20;
        float rotation = static_cast<float>(rand()) / RAND_MAX * 2 * M_PI;

        glm::vec3 position(x, 0, z);

        // Check overlap with trees
        bool overlap = false;
        for (const auto& tree : trees) {
            // Use larger distance for gates to ensure proper spacing
            float minDistance = 4.0f; // Increased from 3.0f for gates
            if (glm::distance(glm::vec2(tree.position.x, tree.position.z),
                            glm::vec2(x, z)) < minDistance) {
                overlap = true;
                break;
                            }
        }

        if (!overlap && !CheckGateOverlap(position, rotation)) {
            return position;
        }
    }

    return glm::vec3(0, 0, 0);
}

bool Tema2::CheckGateOverlap(const glm::vec3& pos, float rotation) {
    for (const auto& gate : gates) {
        if (glm::distance(glm::vec2(gate.position.x, gate.position.z),
                         glm::vec2(pos.x, pos.z)) < 5.0f) {
            return true;
                         }
    }
    return false;
}


GateInteraction Tema2::CheckGateInteraction(const Gate& gate, const glm::vec3& position) {
    const float barWidth = 0.2f;
    const float droneRadius = 0.7f;
    const float SAFETY_MARGIN = 0.05f;
    const float INTERACTION_RANGE = 0.7f;

    // Calculăm vectorul de la poartă la dronă
    glm::vec3 toPosition = position - gate.position;

    // Calculăm proiecția pe planul porții folosind produsul scalar
    float normalX = sin(gate.rotation);
    float normalZ = cos(gate.rotation);
    float distanceToPlane = abs(toPosition.x * normalX + toPosition.z * normalZ);

    // Verificare distanță
    if (distanceToPlane > INTERACTION_RANGE) {
        return GateInteraction::NO_INTERACTION;
    }

    // Calculăm coordonatele în spațiul local al porții cu mai multă precizie
    float localX = toPosition.x * cos(gate.rotation) - toPosition.z * sin(gate.rotation);
    float localY = toPosition.y;

    // Definim zonele de coliziune cu mai multă precizie
    const float halfWidth = gate.width / 2;
    const float poleZone = barWidth / 2 + droneRadius + SAFETY_MARGIN;

    // Verificare pentru trecere validă cu mai multă precizie
    if (gate.orderIndex == currentGateIndex && !gate.isPassed) {
        bool validX = abs(localX) < (halfWidth - poleZone);
        bool validY = localY > (droneRadius + SAFETY_MARGIN) &&
                     localY < (gate.height - barWidth - droneRadius - SAFETY_MARGIN);
        bool validZ = distanceToPlane < (INTERACTION_RANGE / 2);  // Mai strictă pe Z

        if (validX && validY && validZ) {
            return GateInteraction::VALID_PASS;
        }
    }

    // Verificare coliziuni cu mai multă precizie
    // Stâlpi
    bool collidesWithLeftPole =
        abs(localX + halfWidth) < poleZone &&
        localY < (gate.height + SAFETY_MARGIN);

    bool collidesWithRightPole =
        abs(localX - halfWidth) < poleZone &&
        localY < (gate.height + SAFETY_MARGIN);

    // Bara de sus
    bool collidesWithTop =
        localY > (gate.height - barWidth - droneRadius - SAFETY_MARGIN) &&
        localY < (gate.height + droneRadius + SAFETY_MARGIN) &&
        abs(localX) < (halfWidth + droneRadius + SAFETY_MARGIN);

    // Verificare finală cu distanța față de plan
    if ((collidesWithLeftPole || collidesWithRightPole || collidesWithTop) &&
        distanceToPlane < INTERACTION_RANGE) {
        return GateInteraction::COLLISION;
    }

    return GateInteraction::NO_INTERACTION;
}


void Tema2::RenderMesh(Mesh * mesh, Shader * shader, const glm::mat4 & modelMatrix)
{
    if (!mesh || !shader || !shader->program)
        return;

    // Render an object using the specified shader and the specified position
    shader->Use();
    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(camera->GetViewMatrix()));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    mesh->Render();
}

float Tema2::GetTerrainHeight(float x, float z) {
    // Replicăm funcțiile din shader
    auto rand = [](glm::vec2 co) {
        return glm::fract(sin(glm::dot(co, glm::vec2(12.9898f, 78.233f))) * 43758.5453f);
    };

    auto noise = [&rand](glm::vec2 p) {
        glm::vec2 ip = glm::floor(p);
        glm::vec2 u = glm::fract(p);
        u = u * u * (glm::vec2(3.0f) - 2.0f * u);

        float res = glm::mix(
            glm::mix(rand(ip), rand(ip + glm::vec2(1.0f, 0.0f)), u.x),
            glm::mix(rand(ip + glm::vec2(0.0f, 1.0f)), rand(ip + glm::vec2(1.0f, 1.0f)), u.x),
            u.y);
        return res;
    };

    auto octaveNoise = [&noise](glm::vec2 p) {
        float total = 0.0f;
        float frequency = 0.3f;
        float amplitude = 0.5f;
        float maxValue = 0.0f;

        for(int i = 0; i < 4; i++) {
            total += noise(p * frequency) * amplitude;
            maxValue += amplitude;
            frequency *= 2.0f;
            amplitude *= 0.5f;
        }

        return total / maxValue;
    };

    return octaveNoise(glm::vec2(x, z));
}

bool Tema2::CheckTreeCollision(const glm::vec3& dronePos, const Tree& tree) {
    float droneRadius = 0.7f;
    float trunkRadius = 0.2f;

    glm::vec2 treeXZ(tree.position.x, tree.position.z);
    glm::vec2 droneXZ(dronePos.x, dronePos.z);
    float horizontalDistance = glm::length(treeXZ - droneXZ);

    // Trunk collision
    if (dronePos.y < tree.trunkHeight && horizontalDistance < (droneRadius + trunkRadius)) {
        return true;
    }

    // Crown collisions
    float coneSpacing = 0.8f;
    float baseRadius = 1.0f;
    float radiusDecrease = 0.2f;
    float CROWN_SAFETY_MARGIN = 0.05f;  // Extra safety margin

    for (int i = 0; i < 3; i++) {
        float coneBaseY = tree.trunkHeight + i * coneSpacing;
        float coneTopY = coneBaseY + 1.5f;
        float currentRadius = baseRadius - i * radiusDecrease;

        if (dronePos.y >= coneBaseY && dronePos.y <= coneTopY) {
            float heightRatio = (dronePos.y - coneBaseY) / (coneTopY - coneBaseY);
            float radiusAtHeight = currentRadius * (1.0f - heightRatio);

            if (horizontalDistance < (droneRadius + radiusAtHeight + CROWN_SAFETY_MARGIN)) {
                return true;
            }
        }
    }

    return false;
}

void Tema2::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
}


void Tema2::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
}


void Tema2::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}


void Tema2::OnWindowResize(int width, int height)
{
}