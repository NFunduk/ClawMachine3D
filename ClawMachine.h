#ifndef CLAW_MACHINE_H
#define CLAW_MACHINE_H
	
#include <glm/glm.hpp>
#include "Model.h" 

enum class MachineState {
    IDLE,           // Lampica ugasena, ceka se zeton, kandza zatvorena
    PLAYING,        // Igra aktivna, lampica plava, otvorena kandza
    CLAW_DESCENDING, // Kandza se spusta, space
    CLAW_ASCENDING,  // Kandza se vraca gore
    TOY_GRABBED,     // Igracka uhvacena, kanza zatvorena
    TOY_FALLING,     // Igracka pada, kandza otvorena
    TOY_WON,         // Igracka u rupi, lampica trepce, kandza zatvorena
    GAME_OVER        // Ceka se preuzimanje igracke, kandza zatvorena
};

enum class ClawState {
    OPEN, 
    CLOSED
};

void  drawClawMachine(unsigned int shader, unsigned int VAO,
                    unsigned int sphereVAO, int sphereVerticesCount,
                    unsigned int cylinderVAO, int cylinderVertexCount,
                    unsigned int modelLoc, glm::vec3 clawPos, bool gameActive,
                    glm::vec3 camPos, glm::vec3 camFront,
                    Model& toyModel, Model& toyModel2,
                    unsigned int slotTexture,
                    MachineState state, float time,
                    float clawOpenAmount,
                    glm::vec3 toy1Pos, glm::vec3 toy2Pos,
                    bool toy1Visible, bool toy2Visible,
                    float lampBlinkTimer);
void drawToy(unsigned int shader, unsigned int VAO, unsigned int modelLoc, glm::vec3 pos, glm::vec4 color);
void drawSphere(unsigned int shader, unsigned int sphereVAO, unsigned int modelLoc, glm::vec3 position, float scale);
void drawAssimpModel(unsigned int shader, Model& model, unsigned int modelLoc, glm::vec3 position, glm::vec3 scale);
void draw2DCursor(unsigned int shader, unsigned int VAO, unsigned int modelLoc, unsigned int viewLoc, unsigned int projectionLoc);

#endif