#include "GameLogic.h"
#include <glm/gtc/matrix_transform.hpp>

bool checkClawToyCollision(glm::vec3 clawPos, glm::vec3 toyPos, float threshold) {
    float distance = glm::length(clawPos - toyPos);
    return distance < threshold;
}

bool checkToyInHole(glm::vec3 toyPos) {
    // RUPA x = 0.4-0.7; z = 0.0-0.8
    return (toyPos.x >= 0.4f && toyPos.x <= 0.7f &&
        toyPos.z >= 0.2f && toyPos.z <= 2.0f &&
        toyPos.y < -0.19f);
}

bool raycastToToy(glm::vec3 camPos, glm::vec3 camFront, glm::vec3 toyPos, float threshold) {
    // Pravac od kamere prema igracci
    glm::vec3 toToy = toyPos - camPos;
    float distance = glm::length(toToy);
    glm::vec3 toToyDir = glm::normalize(toToy);

    // Projekcija pravca kamere na pravac ka igracci
    float alignment = glm::dot(camFront, toToyDir);

    // Rastojanje od kamere do igraèke
    float minDistance = 0.5f;  // Minimalna udaljenost
    float maxDistance = 3.0f;  // Maksimalna udaljenost

    // Provera koliko je nišan blizu igraèke
    glm::vec3 pointOnRay = camPos + camFront * distance;
    float distanceToToy = glm::length(pointOnRay - toyPos);

    return (alignment > 0.98f && distance > minDistance &&
        distance < maxDistance && distanceToToy < threshold);
}

bool isCameraInFrontOfMachine(glm::vec3 camPos) {
    return (camPos.z > 1.5f && camPos.x > -1.2f && camPos.x < 1.2f);
}

bool isLookingAtMachine(glm::vec3 camFront) {
    return (camFront.z < -0.3f);
}

bool checkClickOnWonToy(glm::vec3 camPos, glm::vec3 camFront, glm::vec3 toyPos) {
    glm::vec3 dirToToy = glm::normalize(toyPos - camPos);
    float alignment = glm::dot(camFront, dirToToy);
    float distance = glm::length(toyPos - camPos);
    return (alignment > 0.95f && distance < 2.0f);
}

bool isTokenOnSlot(glm::vec3 camPos, glm::vec3 camFront) {
    // Pozicija slota
    glm::vec3 slotPos = glm::vec3(-0.4f, -0.5f, 0.81f);

    // Pozicija žetona u ruci
    glm::vec3 tokenPos = camPos + camFront * 0.4f + glm::vec3(0.12f, -0.05f, 0.0f);

    // Proveri da li je žeton dovoljno blizu slota
    float distance = glm::length(tokenPos - slotPos);

    return distance < 0.3f; // Ako je žeton bliži od 0.3 jedinica
}