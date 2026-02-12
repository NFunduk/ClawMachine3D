#include "ClawMachine.h"
#include <GL/glew.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>


void drawPart(unsigned int shader, unsigned int VAO, unsigned int modelLoc, glm::vec3 pos, glm::vec3 scale, glm::vec4 color) {

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, pos);
    model = glm::scale(model, scale);
    glUniformMatrix4fv(modelLoc, 1, GLU_FALSE, glm::value_ptr(model));
    glUniform4fv(glGetUniformLocation(shader, "uColor"), 1, glm::value_ptr(color));

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLE_FAN, 0, 4); //PREDNJA
    glDrawArrays(GL_TRIANGLE_FAN, 4, 4); //LEVA
    glDrawArrays(GL_TRIANGLE_FAN, 8, 4); //... za svih 6 strana
    glDrawArrays(GL_TRIANGLE_FAN, 12, 4);
    glDrawArrays(GL_TRIANGLE_FAN, 16, 4);
    glDrawArrays(GL_TRIANGLE_FAN, 20, 4);
}

void drawSphere(unsigned int shader, unsigned int sphereVAO, int indexCount, unsigned int modelLoc, glm::vec3 position, float scale) {
    
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, position);
    model = glm::scale(model, glm::vec3(scale));

    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

    glm::vec4 red = glm::vec4(1.0f, 0.0f, 0.0f, 1.0f);
    glUniform4fv(glGetUniformLocation(shader, "uColor"), 1, glm::value_ptr(red));

    glBindVertexArray(sphereVAO);
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
}

void drawAssimpModel(unsigned int shader, Model& model, unsigned int modelLoc,
    glm::vec3 position, glm::vec3 scale, glm::vec3 rotation = glm::vec3(0.0f)) {

    glm::mat4 modelMat = glm::mat4(1.0f);

    modelMat = glm::translate(modelMat, position);
    if (rotation.x != 0.0f)
        modelMat = glm::rotate(modelMat, glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    if (rotation.y != 0.0f)
        modelMat = glm::rotate(modelMat, glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    if (rotation.z != 0.0f)
        modelMat = glm::rotate(modelMat, glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
    
    modelMat = glm::scale(modelMat, scale);
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelMat));

    model.Draw(shader);
}

void drawClaw(unsigned int shader, unsigned int VAO, unsigned int modelLoc, glm::vec3 position, float openAmount) {
    glm::vec4 metal = glm::vec4(0.7f, 0.7f, 0.7f, 1.0f);
    glm::vec4 darkMetal = glm::vec4(0.3f, 0.3f, 0.3f, 1.0f);

    // 1. KABL 
    float cableHeight = 1.5f - position.y;
    drawPart(shader, VAO, modelLoc,
        glm::vec3(position.x, position.y + cableHeight / 2.0f, position.z),
        glm::vec3(0.1, cableHeight * 5.0f, 0.1),
        darkMetal);

    // 2. BAZA KANDZE
    float baseSize = 0.4f;
    drawPart(shader, VAO, modelLoc, position, glm::vec3(baseSize, 0.3, baseSize), metal);

    // OpenAmount = 0.0 Zatvorena; = 1.0 Otvorena
    float spread = openAmount * 0.1f;

    // Prst 1 (Napred)
    drawPart(shader, VAO, modelLoc, position + glm::vec3(0.0, -0.1, 0.04 + spread), glm::vec3(0.15, 0.8, 0.1), metal);
    // Prst 2 (Nazad) 
    drawPart(shader, VAO, modelLoc, position + glm::vec3(0.0, -0.1, -0.04 - spread), glm::vec3(0.15, 0.8, 0.1), metal);
    // Prst 3 (Levo)
    drawPart(shader, VAO, modelLoc, position + glm::vec3(-0.04 - spread, -0.1, 0.0), glm::vec3(0.1, 0.8, 0.15), metal);
    // Prst 4 (Desno)
    drawPart(shader, VAO, modelLoc, position + glm::vec3(0.04 + spread, -0.1, 0.0), glm::vec3(0.1, 0.8, 0.15), metal);

    //otvorena kandza spajanje
    //desno
    drawPart(shader, VAO, modelLoc, position + glm::vec3(0.04 + spread * 0.5f, -0.03, 0.0), glm::vec3(0.5 * openAmount, 0.1 * openAmount, 0.1 * openAmount), metal);

    // leno
    drawPart(shader, VAO, modelLoc, position + glm::vec3(-0.04 - spread * 0.5f, -0.03, 0.0),  glm::vec3(0.5 * openAmount, 0.1 * openAmount, 0.1 * openAmount), metal);

    // napred
    drawPart(shader, VAO, modelLoc, position + glm::vec3(0.0, -0.03, 0.04 + spread * 0.5f), glm::vec3(0.1 * openAmount, 0.1 * openAmount, 0.5 * openAmount), metal);

    // nazad
    drawPart(shader, VAO, modelLoc, position + glm::vec3(0.0, -0.03, -0.04 - spread * 0.5f), glm::vec3(0.1 * openAmount, 0.1 * openAmount, 0.5 * openAmount), metal);
}


//POLUGAA
void drawLever(unsigned int shader, unsigned int VAO, unsigned int sphereVAO, int sphereIndicesCount,
    unsigned int modelLoc, glm::vec3 basePosition, unsigned int cylinderVAO, int cylinderVertexCount) {

    glm::vec4 silver = glm::vec4(0.6f, 0.6f, 0.6f, 1.0f); 
    glm::vec4 red = glm::vec4(1.0f, 0.0f, 0.0f, 1.0f);   


    float leverLength = 0.3f; 
    float thickness = 0.3; 


    // SIPKAA
    glm::mat4 stickModel = glm::mat4(1.0f);
    stickModel = glm::translate(stickModel, basePosition + glm::vec3(-0.1f, 0.0f, leverLength / 1.5f));
    stickModel = glm::rotate(stickModel, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f)); 
    stickModel = glm::scale(stickModel, glm::vec3(leverLength, thickness, thickness));

    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(stickModel));
    glUniform4fv(glGetUniformLocation(shader, "uColor"), 1, glm::value_ptr(silver));
    glBindVertexArray(cylinderVAO);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, cylinderVertexCount);

}

void draw2DCursor(unsigned int shader, unsigned int VAO, unsigned int modelLoc, unsigned int viewLoc, unsigned int projectionLoc) {
    glm::mat4 savedView, savedProjection;
    glGetUniformfv(shader, viewLoc, glm::value_ptr(savedView));
    glGetUniformfv(shader, projectionLoc, glm::value_ptr(savedProjection));

    glm::mat4 ortho = glm::ortho(-1.0f, 1.0f, -1.0f, 1.0f, -1.0f, 1.0f);
    glm::mat4 identity = glm::mat4(1.0f);

    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(identity));
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(ortho));

    glDisable(GL_DEPTH_TEST);

    glm::vec4 yellow = glm::vec4(1.0f, 1.0f, 0.0f, 1.0f);
    float size = 0.15f;
    float thickness = 0.01f;

    // \

    glm::mat4 line1 = glm::mat4(1.0f);
    line1 = glm::rotate(line1, glm::radians(45.0f), glm::vec3(0.0f, 0.0f, 1.0f));
    line1 = glm::scale(line1, glm::vec3(thickness, size, thickness));
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(line1));
    glUniform4fv(glGetUniformLocation(shader, "uColor"), 1, glm::value_ptr(yellow));
    glBindVertexArray(VAO);
    for (int i = 0; i < 6; i++) {
        glDrawArrays(GL_TRIANGLE_FAN, i * 4, 4);
    }

    // /

    glm::mat4 line2 = glm::mat4(1.0f);
    line2 = glm::rotate(line2, glm::radians(-45.0f), glm::vec3(0.0f, 0.0f, 1.0f));
    line2 = glm::scale(line2, glm::vec3(thickness, size, thickness));
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(line2));
    glBindVertexArray(VAO);
    for (int i = 0; i < 6; i++) {
        glDrawArrays(GL_TRIANGLE_FAN, i * 4, 4);
    }

    glEnable(GL_DEPTH_TEST);

    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(savedView));
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(savedProjection));
}

void drawMachineShell(unsigned int shader, unsigned int VAO, unsigned int modelLoc, glm::vec4 color) {
    glm::vec4 slightlyDarker = color * 0.95f; 
    glm::vec4 slightlyBrighter = color * 1.05f; 
    // Bocni i zadnji zodovi
    drawPart(shader, VAO, modelLoc, glm::vec3(0.0, -0.6, -0.8), glm::vec3(8.0, 4.0, 0.1), color);
    drawPart(shader, VAO, modelLoc, glm::vec3(-0.8, -0.6, 0.0), glm::vec3(0.1, 4.0, 8.0), color);
    drawPart(shader, VAO, modelLoc, glm::vec3(0.8, -0.6, 0.0), glm::vec3(0.1, 4.0, 8.0), color);

    // Levo od rupe
    drawPart(shader, VAO, modelLoc, glm::vec3(-0.2, -0.6, 0.8), glm::vec3(6.0, 4.0, 0.1), slightlyBrighter);

    // Desno od rupe
    drawPart(shader, VAO, modelLoc, glm::vec3(0.75, -0.6, 0.8), glm::vec3(0.5, 4.0, 0.1), slightlyDarker);

    // Ispod rupe
    drawPart(shader, VAO, modelLoc, glm::vec3(0.55, -0.85, 0.8), glm::vec3(1.5, 1.5, 0.1), slightlyDarker);

    // Iznad rupe
    drawPart(shader, VAO, modelLoc, glm::vec3(0.55, -0.3, 0.8), glm::vec3(1.5, 1.0, 0.1), slightlyDarker);

    // Krov
    drawPart(shader, VAO, modelLoc, glm::vec3(0.0, 1.5, 0.0), glm::vec3(8.0, 1.0, 8.0), color);
}

void drawMachineFloor(unsigned int shader, unsigned int VAO, unsigned int modelLoc, glm::vec4 color) {
    //  levi pod
    drawPart(shader, VAO, modelLoc, glm::vec3(-0.2, -0.2, 0.0), glm::vec3(6.0, 0.1, 8.0), color);

    //desni pod
    drawPart(shader, VAO, modelLoc, glm::vec3(0.55, -0.2, -0.4), glm::vec3(2.0, 0.1, 4.0), color);
    //ispred rupe
    drawPart(shader, VAO, modelLoc, glm::vec3(0.55, -0.2, 0.7), glm::vec3(2.0, 0.1, 1.0), color);
    //Desno uz staklo
    drawPart(shader, VAO, modelLoc, glm::vec3(0.75, -0.2, -0.0), glm::vec3(0.5, 0.1, 8.0), color);
}

void drawInternalHole(unsigned int shader, unsigned int VAO, unsigned int modelLoc, glm::vec4 grey, glm::vec4 darkGrey) {
    float wallTop = -0.21f;
    float wallBottom = -0.7f;
    float h = 2.5f;
    float midY = -0.45f;

    // LEVI ZID RUPE 
    drawPart(shader, VAO, modelLoc, glm::vec3(0.4, midY, 0.4), glm::vec3(0.01, h, 4.0), grey);
    // DESNI ZID RUPE 
    drawPart(shader, VAO, modelLoc, glm::vec3(0.7, midY, 0.4), glm::vec3(0.01, h, 4.0), grey);
    // ZADNJI ZID RUPE 
    drawPart(shader, VAO, modelLoc, glm::vec3(0.55, midY, 0.0), glm::vec3(1.5, h, 0.01), grey);

    // DNO RUPE 
    drawPart(shader, VAO, modelLoc, glm::vec3(0.55, -0.7, 0.4), glm::vec3(1.5, 0.1, 4.0), darkGrey);
}

void drawGlass(unsigned int shader, unsigned int VAO, unsigned int modelLoc, glm::vec4 glassColor) {
    drawPart(shader, VAO, modelLoc, glm::vec3(0.0, 0.6, 0.8), glm::vec3(7.9, 8.0, 0.1), glassColor);  // Prednje
    drawPart(shader, VAO, modelLoc, glm::vec3(0.0, 0.6, -0.8), glm::vec3(7.9, 8.0, 0.1), glassColor); // Zadnje
    drawPart(shader, VAO, modelLoc, glm::vec3(-0.8, 0.6, 0.0), glm::vec3(0.1, 8.0, 7.9), glassColor); // Levo
    drawPart(shader, VAO, modelLoc, glm::vec3(0.8, 0.6, 0.0), glm::vec3(0.1, 8.0, 7.9), glassColor);  // Desno
}

void drawUIElements(unsigned int shader, unsigned int VAO, unsigned int sphereVAO, int count, unsigned int modelLoc, bool gameActive, glm::vec3 camPos, glm::vec3 camFront, unsigned int slotTexture) {
    glm::vec4 grey = glm::vec4(0.5f, 0.5f, 0.5f, 1.0f);
    glm::vec4 darkGrey = glm::vec4(0.2f, 0.2f, 0.2f, 1.0f);
    glm::vec4 red = glm::vec4(1.0f, 0.0f, 0.0f, 1.0f);

    // 1. Slot za zeton

    glUniform1i(glGetUniformLocation(shader, "useTex"), true);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, slotTexture);


    glm::mat4 slotModel = glm::mat4(1.0f);
    slotModel = glm::translate(slotModel, glm::vec3(-0.4, -0.5, 0.81));
    slotModel = glm::scale(slotModel, glm::vec3(0.5, 0.7, 0.01));
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(slotModel));
    glUniform4fv(glGetUniformLocation(shader, "uColor"), 1, glm::value_ptr(glm::vec4(1.0)));

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);

    glBindTexture(GL_TEXTURE_2D, 0);
    glUniform1i(glGetUniformLocation(shader, "useTex"), false);

    // 2. Zeton u ruci
    if (!gameActive) {
        glm::mat4 tokenModel = glm::mat4(1.0f);
        glm::vec3 tokenPos = camPos + camFront * 0.4f + glm::vec3(0.12f, -0.05f, 0.0f);
        tokenModel = glm::translate(tokenModel, tokenPos);
        tokenModel = glm::scale(tokenModel, glm::vec3(0.12, 0.12, 0.02));
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(tokenModel));
        glUniform4f(glGetUniformLocation(shader, "uColor"), 0.85f, 0.7f, 0.0f, 1.0f);
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
    }
}

void drawLamp(unsigned int shader, unsigned int sphereVAO, int sphereIndexCount, unsigned int modelLoc, glm::vec3 position, glm::vec4 color, bool isActive) {

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, position);
    model = glm::scale(model, glm::vec3(0.05f)); // Velicina 

    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

    // Ako je aktivna, koristi punu boju, inace tamnu verziju
    glm::vec4 lampColor = isActive ? color : glm::vec4(0.1f, 0.1f, 0.1f, 1.0f);
    glUniform4fv(glGetUniformLocation(shader, "uColor"), 1, glm::value_ptr(lampColor));

    // Ako je lampica aktivna, postavi je kao izvor svetlosti
    if (isActive) {
        glm::vec4 brightColor = color * 2.0f; 
        brightColor.a = 1.0f;
        glUniform4fv(glGetUniformLocation(shader, "uColor"), 1, glm::value_ptr(brightColor));
    }
    else {
        // Ugasena lampica
        glm::vec4 darkColor = glm::vec4(0.1f, 0.1f, 0.1f, 1.0f);
        glUniform4fv(glGetUniformLocation(shader, "uColor"), 1, glm::value_ptr(darkColor));
    }

    glBindVertexArray(sphereVAO);
    glDrawElements(GL_TRIANGLES, sphereIndexCount, GL_UNSIGNED_INT, 0);
}

void drawLamps(unsigned int shader, unsigned int sphereVAO, int sphereIndexCount,
    unsigned int modelLoc, MachineState state, float time, float lampBlinkTimer) {

    // Pozicije lampica na vrhu automata
    glm::vec3 lamp1Pos = glm::vec3(-0.3f, 1.5f, 0.84f);
    glm::vec3 lamp2Pos = glm::vec3(-0.1f, 1.5f, 0.84f);
    glm::vec3 lamp3Pos = glm::vec3(0.1f, 1.5f, 0.84f);
    glm::vec3 lamp4Pos = glm::vec3(0.3f, 1.5f, 0.84f);

    // Uniform lokacije za svetlo
    unsigned int lightPosLoc = glGetUniformLocation(shader, "lightPos");
    unsigned int lightColorLoc = glGetUniformLocation(shader, "lightColor");
    unsigned int intensityLoc = glGetUniformLocation(shader, "lightIntensity");

    // Boje
    glm::vec4 black = glm::vec4(0.1f, 0.1f, 0.1f, 1.0f);
    glm::vec4 green = glm::vec4(0.0f, 1.0f, 0.0f, 1.0f);
    glm::vec4 blue = glm::vec4(0.0f, 0.5f, 1.0f, 1.0f);
    glm::vec4 yellow = glm::vec4(1.0f, 1.0f, 0.0f, 1.0f);
    glm::vec4 red = glm::vec4(1.0f, 0.0f, 0.0f, 1.0f);

    bool active = false;
    glm::vec4 activeColor = black;

    switch (state) {
    case MachineState::IDLE:
        active = false;
        activeColor = black;
        break;

    case MachineState::PLAYING:
    case MachineState::CLAW_DESCENDING:
    case MachineState::CLAW_ASCENDING:
    case MachineState::TOY_GRABBED:
    case MachineState::TOY_FALLING:
        active = true;
        activeColor = blue;
        break;

    case MachineState::TOY_WON:
        // Trepcuca crveno zelena lampica
        {
        float elapsed = time - lampBlinkTimer;
        int blinkCycle = (int)(elapsed / 0.5f);
        if (blinkCycle % 2 == 0) {
            activeColor = red;
        }
        else {
            activeColor = green;
        }
        active = true;
        }
        break;
    }
    
    glm::vec3 originalLightPos = glm::vec3(2.0f, 3.0f, 2.0f);
    glm::vec3 originalLightColor = glm::vec3(1.0f, 1.0f, 1.0f);
    float originalIntensity = 2.0f;

    if (active) {
        glm::vec3 lampColor = glm::vec3(activeColor);
        glm::vec3 mixedColor = glm::mix(originalLightColor, lampColor, 0.15f); 

        // Postavi blago obojeno svetlo
        glUniform3fv(glGetUniformLocation(shader, "lightPos"), 1, glm::value_ptr(originalLightPos));
        glUniform3fv(glGetUniformLocation(shader, "lightColor"), 1, glm::value_ptr(mixedColor));
        glUniform1f(glGetUniformLocation(shader, "lightIntensity"), originalIntensity);
    }
    else {
        // Normalno belo svetlo
        glUniform3fv(glGetUniformLocation(shader, "lightPos"), 1, glm::value_ptr(originalLightPos));
        glUniform3fv(glGetUniformLocation(shader, "lightColor"), 1, glm::value_ptr(originalLightColor));
        glUniform1f(glGetUniformLocation(shader, "lightIntensity"), originalIntensity);
    }

    // Privremeno ugasi svetlo samo za lampice
    float savedIntensity = active ? originalIntensity : originalIntensity;
    glUniform1f(glGetUniformLocation(shader, "lightIntensity"), 0.0f);

    // Crtaj lampice
    drawLamp(shader, sphereVAO, sphereIndexCount, modelLoc, lamp1Pos, activeColor, active);
    drawLamp(shader, sphereVAO, sphereIndexCount, modelLoc, lamp2Pos, activeColor, active && state != MachineState::IDLE);
    drawLamp(shader, sphereVAO, sphereIndexCount, modelLoc, lamp3Pos, activeColor, active && state != MachineState::IDLE);
    drawLamp(shader, sphereVAO, sphereIndexCount, modelLoc, lamp4Pos, activeColor, active);

    // Vrati svetlo nazad
    if (active) {
        glm::vec3 lampColor = glm::vec3(activeColor);
        glm::vec3 mixedColor = glm::mix(originalLightColor, lampColor, 0.25f);
        glUniform3fv(glGetUniformLocation(shader, "lightColor"), 1, glm::value_ptr(mixedColor));
    }
    else {
        glUniform3fv(glGetUniformLocation(shader, "lightColor"), 1, glm::value_ptr(originalLightColor));
    }
    glUniform1f(glGetUniformLocation(shader, "lightIntensity"), originalIntensity);
}

void drawClawMachine(unsigned int shader, unsigned int VAO, unsigned int sphereVAO, int sphereVerticesCount, unsigned int cylinderVAO, int cylinderVertexCount, unsigned int modelLoc, glm::vec3 clawPos, bool gameActive, glm::vec3 camPos, glm::vec3 camFront, Model& toyModel, Model& toyModel2, unsigned int slotTexture, MachineState state, float time, float clawOpenAmount, glm::vec3 toy1Pos, glm::vec3 toy2Pos, bool toy1Visible, bool toy2Visible, float lampBlinkTimer) {

    // Boje
    glm::vec4 orange = glm::vec4(0.9f, 0.5f, 0.1f, 1.0f);
    glm::vec4 glass = glm::vec4(0.7f, 0.9f, 1.0f, 0.25f);
    glm::vec4 grey = glm::vec4(0.5f, 0.5f, 0.5f, 1.0f);
    glm::vec4 darkGrey = glm::vec4(0.3f, 0.3f, 0.3f, 1.0f);

    glUniform1i(glGetUniformLocation(shader, "useTex"), false);

    // 1. Struktura masine
    drawInternalHole(shader, VAO, modelLoc, grey, darkGrey);
    drawMachineShell(shader, VAO, modelLoc, orange);
    drawMachineFloor(shader, VAO, modelLoc, orange);
   

    // 2.Igraèke i Kandza

    glUniform1i(glGetUniformLocation(shader, "useTex"), false);
    glUniform4f(glGetUniformLocation(shader, "uColor"), 1.0f, 1.0f, 0.0f, 1.0f);
    if (toy1Visible) {
        drawAssimpModel(shader, toyModel, modelLoc, toy1Pos, glm::vec3(0.002f), glm::vec3(-90.0f, 0.0f, 0.0f));
    }
    if (toy2Visible) {
        drawAssimpModel(shader, toyModel2, modelLoc, toy2Pos, glm::vec3(0.2f), glm::vec3(0.0f, 0.0f, 0.0f));
    }
    
    drawClaw(shader, VAO, modelLoc, clawPos, clawOpenAmount);

    // 3.  Slot, zeton 
    drawUIElements(shader, VAO, sphereVAO, sphereVerticesCount, modelLoc, gameActive, camPos, camFront, slotTexture);

    // 5. POLUGA!
    drawSphere(shader, sphereVAO, sphereVerticesCount, modelLoc, glm::vec3(0.0f, -0.4f, 0.9f), 0.025f);

    drawLever(shader, VAO, sphereVAO, sphereVerticesCount, modelLoc, glm::vec3(0.1, -0.4, 0.6), cylinderVAO, sphereVerticesCount);
    
    //7. Lampicee
    drawLamps(shader, sphereVAO, sphereVerticesCount, modelLoc, state, time, lampBlinkTimer);

    // 6. Stakla 
    drawGlass(shader, VAO, modelLoc, glass);

}