#ifndef GAMELOGIC_H
#define GAMELOGIC_H

#include <glm/glm.hpp>

bool checkClawToyCollision(glm::vec3 clawPos, glm::vec3 toyPos, float threshold = 0.2f);

bool checkToyInHole(glm::vec3 toyPos);

bool raycastToToy(glm::vec3 camPos, glm::vec3 camFront, glm::vec3 toyPos, float threshold = 0.3f);

bool isCameraInFrontOfMachine(glm::vec3 camPos);

bool isLookingAtMachine(glm::vec3 camFront);

bool checkClickOnWonToy(glm::vec3 camPos, glm::vec3 camFront, glm::vec3 toyPos);

bool isTokenOnSlot(glm::vec3 camPos, glm::vec3 camFront);

#endif