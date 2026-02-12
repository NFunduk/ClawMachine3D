// Autori: Nađa Funduk i Nedeljko Tesanovic i Vasilije Markovic
// Opis: Kandza

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cmath>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

//GLM biblioteke
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "Util.h"

#include "ClawMachine.h"
#include "Model.h"
#include "Name.h"
#include "GameLogic.h"

bool useTex = false;
bool transparent = false;
bool gameActive = false;

MachineState currentState = MachineState::IDLE;
float lampTimer = 0.0f;

ClawState clawState = ClawState::CLOSED;
float clawOpenAmount = 0.0f; //0.0 zatvorena; 1.0 otvorena

glm::vec3 clawStartPos = glm::vec3(0.0f, 0.8f, 0.0f);
float clawDescendSpeed = 0.01f;
float minClawY = 0.0f;

int grabbedToyIndex = -1;
glm::vec3 toy1Pos = glm::vec3(-0.4f, -0.18f, 0.0f);
glm::vec3 toy2Pos = glm::vec3(0.0f, -0.18f, 0.0f);
bool toy1Visible = true;
bool toy2Visible = true;
bool toy1InHole = false;
bool toy2InHole = false;
float toyFallSpeed = 0.0f;
float lampBlinkTimer = 0.0f;
float cameraAngle = 0.0f;
bool canInteract = true;

bool wonToyVisible = false;
glm::vec3 wonToyPos = glm::vec3(0.0f, 0.0f, 0.0f);
bool canPressSpace = true;


void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_G && action == GLFW_PRESS) {
        useTex = !useTex;
    }
    if (key == GLFW_KEY_T && action == GLFW_PRESS) {
        transparent = !transparent;
    }
}

unsigned int preprocessTexture(const char* filepath) {
    unsigned int texture = loadImageToTexture(filepath); // Učitavanje teksture
    glBindTexture(GL_TEXTURE_2D, texture); // Vezujemo se za teksturu kako bismo je podesili

    // Generisanje mipmapa - predefinisani različiti formati za lakše skaliranje po potrebi (npr. da postoji 32 x 32 verzija slike, ali i 16 x 16, 256 x 256...)
    glGenerateMipmap(GL_TEXTURE_2D);

    // Podešavanje strategija za wrap-ovanje - šta da radi kada se dimenzije teksture i poligona ne poklapaju
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); // S - tekseli po x-osi
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT); // T - tekseli po y-osi

    // Podešavanje algoritma za smanjivanje i povećavanje rezolucije: nearest - bira najbliži piksel, linear - usrednjava okolne piksele
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    return texture;
}

bool firstMouse = true;
float lastX, lastY = 500.0f; // Ekran nam je 1000 x 1000 piksela, kursor je inicijalno na sredini
float yaw = -90.0f, pitch = 0.0f; // yaw -90: kamera gleda u pravcu z ose; pitch = 0: kamera gleda vodoravno
glm::vec3 cameraFront = glm::vec3(0.0, 0.0, -1.0); // at-vektor je inicijalno u pravcu z ose

//Pozicija kandze
glm::vec3 clawPos = glm::vec3(0.0f, 0.8f, 0.0f);
float clawSpeed = 0.01f;

void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;
    lastX = xpos;
    lastY = ypos;

    float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    if (pitch > 90.0f)
        pitch = 90.0f;
    if (pitch < -90.0f)
        pitch = -90.0f;

    glm::vec3 direction;
    direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    direction.y = sin(glm::radians(pitch));
    direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront = glm::normalize(direction);
}
float fov = 45.0f;

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    fov -= (float)yoffset;
    if (fov < 1.0f)
        fov = 1.0f;
    if (fov > 45.0f)
        fov = 45.0f;
}

void createSphereIndexed(std::vector<float>& vertices, std::vector<unsigned int>& indices, float radius, int sectors, int stacks) {
    for (int i = 0; i <= stacks; ++i) {
        float stackAngle = 3.14 / 2 - i * 3.14 / stacks;
        float xy = radius * cosf(stackAngle);
        float z = radius * sinf(stackAngle);

        for (int j = 0; j <= sectors; ++j) {
            float sectorAngle = j * 2 * 3.14 / sectors;
            float x = xy * cosf(sectorAngle);
            float y = xy * sinf(sectorAngle);

            vertices.push_back(x);
            vertices.push_back(y);
            vertices.push_back(z);

            glm::vec3 n = glm::normalize(glm::vec3(x, y, z));
            vertices.push_back(n.x);
            vertices.push_back(n.y);
            vertices.push_back(n.z);
        }
    }

    for (int i = 0; i < stacks; ++i) {
        for (int j = 0; j < sectors; ++j) {
            int first = i * (sectors + 1) + j;
            int second = first + sectors + 1;

            indices.push_back(first);
            indices.push_back(second);
            indices.push_back(first + 1);

            indices.push_back(second);
            indices.push_back(second + 1);
            indices.push_back(first + 1);
        }
    }
}


void createCylinder(std::vector<float>& vertices, float radius, float height, int sectors) {
    float sectorStep = 2 * 3.1415926f / sectors;
    float halfHeight = height / 2.0f;

    for (int i = 0; i <= sectors; ++i) {
        float sectorAngle = i * sectorStep;
        float x = radius * cosf(sectorAngle);
        float z = radius * sinf(sectorAngle);

        // Donja ivica
        vertices.push_back(x);
        vertices.push_back(-halfHeight);
        vertices.push_back(z);
        vertices.push_back(x); vertices.push_back(0.0f); vertices.push_back(z); 

        // Gornja ivica
        vertices.push_back(x);
        vertices.push_back(halfHeight);
        vertices.push_back(z);
        vertices.push_back(x); vertices.push_back(0.0f); vertices.push_back(z);
    }
}

int main(void)
{
    if (!glfwInit())
    {
        std::cout << "GLFW Biblioteka se nije ucitala! :(\n";
        return 1;
    }

    double startTime = glfwGetTime();
    lampTimer = (float)glfwGetTime();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window;
    //unsigned int wWidth = 1000;
    //unsigned int wHeight = 1000;
    const char wTitle[] = "CLawMachine";
    //window = glfwCreateWindow(wWidth, wHeight, wTitle, NULL, NULL);

    //FULL SCREEN
    GLFWmonitor* primaryMonitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(primaryMonitor);

    unsigned int wWidth = mode->width;   
    unsigned int wHeight = mode->height;
    window = glfwCreateWindow(wWidth, wHeight, wTitle, primaryMonitor, NULL);

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetKeyCallback(window, keyCallback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    if (window == NULL)
    {
        std::cout << "Prozor nije napravljen! :(\n";
        glfwTerminate();
        return 2;
    }

    glfwMakeContextCurrent(window);


    if (glewInit() != GLEW_OK)
    {
        std::cout << "GLEW nije mogao da se ucita! :'(\n";
        return 3;
    }

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // ++++++++++++++++++++++++++++++++++++++++++++++++++++++ PROMJENLJIVE I BAFERI +++++++++++++++++++++++++++++++++++++++++++++++++

    unsigned int unifiedShader = createShader("basic.vert", "basic.frag");
    glUseProgram(unifiedShader);
    glm::vec3 lightPos = glm::vec3(2.0f, 5.0f, 2.0f);
    glm::vec3 lightColor = glm::vec3(1.0f, 1.0f, 1.0f);
    float intensity = 1.5f;

    glUniform3fv(glGetUniformLocation(unifiedShader, "lightPos"), 1, glm::value_ptr(lightPos));
    glUniform3fv(glGetUniformLocation(unifiedShader, "lightColor"), 1, glm::value_ptr(lightColor));
    glUniform1f(glGetUniformLocation(unifiedShader, "lightIntensity"), intensity);

    float vertices[] =
    {
        //X    Y    Z      R    G    B    A         S   T
          // Prednja strana (1)
          0.1, 0.1, 0.1,   1.0, 0.0, 0.0, 1.0,      0,  0,    0, 0, 1,
         -0.1, 0.1, 0.1,   1.0, 0.0, 0.0, 1.0,      1,  0,    0, 0, 1,
         -0.1,-0.1, 0.1,   1.0, 0.0, 0.0, 1.0,      1,  1,    0, 0, 1,
          0.1,-0.1, 0.1,   1.0, 0.0, 0.0, 1.0,      0,  1,    0, 0, 1,

          // Leva strana (2)
         -0.1, 0.1, 0.1,   0.0, 0.0, 1.0, 1.0,      0,  0,    -1, 0, 0,
         -0.1, 0.1,-0.1,   0.0, 0.0, 1.0, 1.0,      1,  0,    -1, 0, 0,
         -0.1,-0.1,-0.1,   0.0, 0.0, 1.0, 1.0,      1,  1,    -1, 0, 0,
         -0.1,-0.1, 0.1,   0.0, 0.0, 1.0, 1.0,      0,  1,    -1, 0, 0,

         // Donja strana (3)
         0.1,-0.1, 0.1,   1.0, 1.0, 1.0, 1.0,      0,  0,    0, -1, 0,
        -0.1,-0.1, 0.1,   1.0, 1.0, 1.0, 1.0,      1,  0,    0, -1, 0,
        -0.1,-0.1,-0.1,   1.0, 1.0, 1.0, 1.0,      1,  1,    0, -1, 0,
         0.1,-0.1,-0.1,   1.0, 1.0, 1.0, 1.0,      0,  1,    0, -1, 0,

         // Gornja strana (4)
         0.1, 0.1, 0.1,   1.0, 1.0, 0.0, 1.0,      0,  0,    0, 1, 0,
         0.1, 0.1,-0.1,   1.0, 1.0, 0.0, 1.0,      1,  0,    0, 1, 0,
        -0.1, 0.1,-0.1,   1.0, 1.0, 0.0, 1.0,      1,  1,    0, 1, 0,
        -0.1, 0.1, 0.1,   1.0, 1.0, 0.0, 1.0,      0,  1,    0, 1, 0,

        // Desna strana (5)
        0.1, 0.1, 0.1,   0.0, 1.0, 0.0, 1.0,      0,  0,    1, 0, 0,
        0.1,-0.1, 0.1,   0.0, 1.0, 0.0, 1.0,      1,  0,    1, 0, 0,
        0.1,-0.1,-0.1,   0.0, 1.0, 0.0, 1.0,      1,  1,    1, 0, 0,
        0.1, 0.1,-0.1,   0.0, 1.0, 0.0, 1.0,      0,  1,    1, 0, 0,

        // Zadnja strana (6)
        0.1, 0.1,-0.1,   1.0, 0.5, 0.0, 1.0,      0,  0,    0, 0, -1,
        0.1,-0.1,-0.1,   1.0, 0.5, 0.0, 1.0,      1,  0,    0, 0, -1,
       -0.1,-0.1,-0.1,   1.0, 0.5, 0.0, 1.0,      1,  1,    0, 0, -1,
       -0.1, 0.1,-0.1,   1.0, 0.5, 0.0, 1.0,      0,  1,    0, 0, -1,
    };
    unsigned int stride = (3 + 4 + 2 + 3) * sizeof(float);

    unsigned int VAO;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    unsigned int VBO;
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)(7 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, stride, (void*)(10 * sizeof(float)));
    glEnableVertexAttribArray(3); 

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    //Sfera

    std::vector<float> sphereVertices;
    std::vector<unsigned int> sphereIndices;
    createSphereIndexed(sphereVertices, sphereIndices, 1.0f, 30, 30);
    int sphereIndexCount = sphereIndices.size();


    unsigned int sphereVAO, sphereVBO, sphereEBO;
    glGenVertexArrays(1, &sphereVAO);
    glGenBuffers(1, &sphereVBO);
    glGenBuffers(1, &sphereEBO);

    glBindVertexArray(sphereVAO);

    glBindBuffer(GL_ARRAY_BUFFER, sphereVBO);
    glBufferData(GL_ARRAY_BUFFER, sphereVertices.size() * sizeof(float), sphereVertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, sphereEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sphereIndices.size() * sizeof(unsigned int), sphereIndices.data(), GL_STATIC_DRAW);

    // Pozicije 
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // Normale
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);


    //Cilindar
    std::vector<float> cylinderVertices;
    int cylinderSectors = 20;
    float cylinderRadius = 0.03f;  
    float cylinderHeight = 0.5f;    
    createCylinder(cylinderVertices, cylinderRadius, cylinderHeight, cylinderSectors);

    unsigned int cylinderVAO, cylinderVBO;
    glGenVertexArrays(1, &cylinderVAO);
    glGenBuffers(1, &cylinderVBO);

    glBindVertexArray(cylinderVAO);
    glBindBuffer(GL_ARRAY_BUFFER, cylinderVBO);
    glBufferData(GL_ARRAY_BUFFER, cylinderVertices.size() * sizeof(float), cylinderVertices.data(), GL_STATIC_DRAW);

    // Pozicija
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // Normale
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // ++++++++++++++++++++++++++++++++++++++++++++++++++++++            UNIFORME            +++++++++++++++++++++++++++++++++++++++++++++++++

    glm::mat4 model = glm::mat4(1.0f); //Matrica transformacija - mat4(1.0f) generise jedinicnu matricu
    unsigned int modelLoc = glGetUniformLocation(unifiedShader, "uM");

    glm::mat4 view; //Matrica pogleda (kamere)
    glm::vec3 cameraPos = glm::vec3(0.0, 0.0, 2.0);
    glm::vec3 cameraUp = glm::vec3(0.0, 1.0, 0.0);

    view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp); // lookAt(Gdje je kamera, u sta kamera gleda, jedinicni vektor pozitivne Y ose svijeta  - ovo rotira kameru)
    unsigned int viewLoc = glGetUniformLocation(unifiedShader, "uV");


    glm::mat4 projectionP = glm::perspective(glm::radians(fov), (float)wWidth / (float)wHeight, 0.1f, 100.0f); //Matrica perspektivne projekcije (FOV, Aspect Ratio, prednja ravan, zadnja ravan)
    //glm::mat4 projectionO = glm::ortho(-1.0f, 1.0f, -1.0f, 1.0f, 0.1f, 100.0f); //Matrica ortogonalne projekcije (Lijeva, desna, donja, gornja, prednja i zadnja ravan)
    unsigned int projectionLoc = glGetUniformLocation(unifiedShader, "uP");

    // ++++++++++++++++++++++++++++++++++++++++++++++++++++++ RENDER LOOP - PETLJA ZA CRTANJE +++++++++++++++++++++++++++++++++++++++++++++++++
    glUseProgram(unifiedShader); //Slanje default vrijednosti uniformi
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model)); //(Adresa matrice, broj matrica koje saljemo, da li treba da se transponuju, pokazivac do matrica)
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projectionP)); //PROMENILA DA SE KORISTI PROJECTIONP umesto projectionO
    glBindVertexArray(VAO);

    glClearColor(0.75f, 0.65f, 0.85f, 1.0f);
    glCullFace(GL_BACK);//Biranje lica koje ce se eliminisati (tek nakon sto ukljucimo Face Culling)

    //SLIKA ZA SLOT
    unsigned int tokenSlotTex = preprocessTexture("res/slot.png");

    //IGRACKEE
    Model toyModel("res/model2/Elephant Toy.obj");
    Model toyModel2("res/model1/bear 3d scan.obj");

    //IMEE
    Name nameOverlay("res/nadja2.png");

    while (!glfwWindowShouldClose(window))
    {
        double startTime = glfwGetTime();
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(window, GL_TRUE);
        }

        //Testiranje dubine
        if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)
        {
            glEnable(GL_DEPTH_TEST); //Ukljucivanje testiranja Z bafera
        }
        if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)
        {
            glDisable(GL_DEPTH_TEST);
        }

        //Odstranjivanje lica (Prethodno smo podesili koje lice uklanjamo sa glCullFace)
        if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS)
        {
            glEnable(GL_CULL_FACE);
        }
        if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS)
        {
            glDisable(GL_CULL_FACE);
        }

        if ((currentState == MachineState::PLAYING || currentState == MachineState::TOY_GRABBED) && canInteract && isLookingAtMachine(cameraFront)) {
            //POMERANJE KADZE
            if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
            {
                clawPos.x -= clawSpeed;
            }
            if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
            {
                clawPos.x += clawSpeed;
            }
            if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
            {
                clawPos.z -= clawSpeed;
            }
            if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
            {
                clawPos.z += clawSpeed;
            }

            //Da kandza ne izadje iz automata
            if (clawPos.x < -0.7f) clawPos.x = -0.7f;
            if (clawPos.x > 0.7f) clawPos.x = 0.7f;
            if (clawPos.z < -0.7f) clawPos.z = -0.7f;
            if (clawPos.z > 0.7f) clawPos.z = 0.7f;
            if (clawPos.y < 0.2f) clawPos.y = 0.2f;
            if (clawPos.y > 1.2f) clawPos.y = 1.2f;

        }

        //Spustanje KANDZEEE
        
        static bool spaceWasPressed = false;
        bool spacePressed = glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS;

        if (spacePressed && !spaceWasPressed && isLookingAtMachine(cameraFront) && canPressSpace) {
            if (currentState == MachineState::PLAYING) {
                currentState = MachineState::CLAW_DESCENDING;
                canPressSpace = false;
            }
        }
        spaceWasPressed = spacePressed;

        if (currentState == MachineState::CLAW_DESCENDING) {
            clawPos.y -= clawDescendSpeed; 

            // Zatvara se +
            clawOpenAmount -= 0.02f;
            if (clawOpenAmount < 0.0f) clawOpenAmount = 0.0f;

            //Sudar 
            bool hitToy = false;
            if (toy1Visible && checkClawToyCollision(clawPos, toy1Pos)) {
                grabbedToyIndex = 0;
                hitToy = true;
            }
            else if (toy2Visible && checkClawToyCollision(clawPos, toy2Pos)) {
                grabbedToyIndex = 1;
                hitToy = true;
            }


            //Uhvatila igracku
            if (hitToy) {
                currentState = MachineState::TOY_GRABBED;
                clawState = ClawState::CLOSED;
                clawOpenAmount = 0.0f;
            }
            // Provera da li je stigla do dna
            else if (clawPos.y <= minClawY) {
                clawPos.y = minClawY;
                currentState = MachineState::CLAW_ASCENDING;
            }
        }

        //Vracanje kandze sa igrackom
        if (currentState == MachineState::TOY_GRABBED) {
            clawPos.y += clawDescendSpeed;

            if (grabbedToyIndex == 0) {
                toy1Pos = clawPos + glm::vec3(0.0f, -0.3f, 0.0f);
            }
            else if (grabbedToyIndex == 1) {
                toy2Pos = clawPos + glm::vec3(0.0f, -0.3f, 0.0f);
            }

            if (clawPos.y >= clawStartPos.y) {
                clawPos.y = clawStartPos.y;
                canPressSpace = true;
            }
        }

        if (currentState == MachineState::CLAW_ASCENDING) {
            clawPos.y += clawDescendSpeed; // Vraca se gore

            // Provera da li se vratila na pocetnu visinu
            if (clawPos.y >= clawStartPos.y) {
                clawPos.y = clawStartPos.y;
                currentState = MachineState::PLAYING;

                // Otvori kandzu ponovo
                clawOpenAmount = 1.0f;
                canPressSpace = true;
            }
        }

        //Otpustanje igracke
        static bool spaceWasPressed2 = false;
        bool spacePressed2 = glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS;

        if (spacePressed2 && !spaceWasPressed2 && isLookingAtMachine(cameraFront) && canPressSpace) {
            if (currentState == MachineState::TOY_GRABBED && grabbedToyIndex != -1) {
                currentState = MachineState::TOY_FALLING;
                clawOpenAmount = 1.0f;
                toyFallSpeed = 0.0f;
                canPressSpace = false;
            }
        }
        spaceWasPressed2 = spacePressed2;

        //Igracka pada
        if (currentState == MachineState::TOY_FALLING) {
            toyFallSpeed += 0.001f;

            glm::vec3* fallingToyPos = nullptr;
            if (grabbedToyIndex == 0) {
                fallingToyPos = &toy1Pos;
            }
            else if (grabbedToyIndex == 1) {
                fallingToyPos = &toy2Pos;
            }

            if (fallingToyPos) {
                fallingToyPos->y -= toyFallSpeed;

                //Da li je u rupi
                if (checkToyInHole(*fallingToyPos)) {
                    currentState = MachineState::TOY_WON;
                    wonToyVisible = true;
                    lampBlinkTimer = (float)glfwGetTime();

                    if (grabbedToyIndex == 0) {
                        toy1InHole = true;
                    }
                    else if (grabbedToyIndex == 1) {
                        toy2InHole = true;
                    }

                    clawState = ClawState::CLOSED;
                    clawOpenAmount = 0.0f;
                    canPressSpace = true;
                }
                else if (fallingToyPos->y <= minClawY - 0.19f) {
                    fallingToyPos->y = minClawY-0.19f;
                    currentState = MachineState::PLAYING;
                    toyFallSpeed = 0.0f;
                    grabbedToyIndex = -1;
                    clawOpenAmount = 1.0f;
                    canPressSpace = true;
                }
            }
        }

        //Osvojena igracka
        if (currentState == MachineState::TOY_WON) {
            glm::vec3* fallingToyPos = nullptr;
            if (grabbedToyIndex == 0 && toy1InHole) {
                fallingToyPos = &toy1Pos;
            }
            else if (grabbedToyIndex == 1 && toy2InHole) {
                fallingToyPos = &toy2Pos;
            }

            if (fallingToyPos) {
                if (fallingToyPos->y > -0.7f) {
                    toyFallSpeed += 0.0005f;
                    fallingToyPos->y -= toyFallSpeed;
                }
                else {
                    fallingToyPos->y = -0.7f;
                    wonToyPos = *fallingToyPos;
                    toyFallSpeed = 0.0f;
                }
            }
        }

        // ZETOOON
        static bool mouseWasPressed = false;
        bool mousePressed = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;

        if (mousePressed && !mouseWasPressed && canInteract && isLookingAtMachine(cameraFront)) {
            if (currentState == MachineState::IDLE) {
                // Pozicija slota
                glm::vec3 slotPos = glm::vec3(-0.9f, -0.5f, 0.81f);

                // Pravac od kamere ka slotu
                glm::vec3 toSlot = slotPos - cameraPos;
                float distanceToSlot = glm::length(toSlot);
                glm::vec3 toSlotDir = glm::normalize(toSlot);

                // Koliko se kamera poklapa sa pravcem ka slotu
                float alignment = glm::dot(cameraFront, toSlotDir);

                // Proveri koliko je ray od kamere blizu slota
                glm::vec3 pointOnRay = cameraPos + cameraFront * distanceToSlot;
                float distanceFromRayToSlot = glm::length(pointOnRay - slotPos);

                // Igra pocinje ako se gleda u slot
                if (alignment > 0.95f && distanceFromRayToSlot < 0.2f && distanceToSlot < 20.0f) {
                    gameActive = true;
                    currentState = MachineState::PLAYING;
                    clawState = ClawState::OPEN;
                    clawOpenAmount = 1.0f;
                    canPressSpace = true;
                }
            }
        }
        mouseWasPressed = mousePressed;

        //Preuzimanjee zivotinjee
        static bool mouseWasPressed3 = false;
        bool mousePressed3 = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
        if (mousePressed3 && !mouseWasPressed3 && canInteract) {
            if (currentState == MachineState::TOY_WON && wonToyVisible) {
                
                bool clickedToy1 = toy1Visible && toy1InHole && raycastToToy(cameraPos, cameraFront, toy1Pos);
                bool clickedToy2 = toy2Visible && toy2InHole && raycastToToy(cameraPos, cameraFront, toy2Pos);

                if (clickedToy1 || clickedToy2) {
                    wonToyVisible = false;
                    if (toy1InHole) {
                        toy1Visible = false;
                        toy1InHole = false;
                    }
                    if (toy2InHole) {
                        toy2Visible = false;
                        toy2InHole = false;
                    }

                    currentState = MachineState::IDLE;
                    gameActive = false;
                    grabbedToyIndex = -1;
                    clawPos = clawStartPos;
                    clawState = ClawState::CLOSED;
                    clawOpenAmount = 0.0f;
                }
            }
        }
        mouseWasPressed3 = mousePressed3;

        //KAMERAAA
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        {
            cameraAngle -= 0.02f; 
            float currentRadius = sqrt(cameraPos.x * cameraPos.x + cameraPos.z * cameraPos.z);
            cameraPos.x = currentRadius * sin(cameraAngle);
            cameraPos.z = currentRadius * cos(cameraAngle);
        }
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        {
            cameraAngle += 0.02f;
            float currentRadius = sqrt(cameraPos.x * cameraPos.x + cameraPos.z * cameraPos.z);
            cameraPos.x = currentRadius * sin(cameraAngle);
            cameraPos.z = currentRadius * cos(cameraAngle);
        }
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        {
            cameraPos += 0.01f * glm::normalize(glm::vec3(cameraFront.x, 0, cameraFront.z));
        }
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        {
            cameraPos -= 0.01f * glm::normalize(glm::vec3(cameraFront.x, 0, cameraFront.z));
        }

        // Proveri da li kamera moze da interaguje
        canInteract = isCameraInFrontOfMachine(cameraPos);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); //Osvjezavamo i Z bafer i bafer boje

        glUseProgram(unifiedShader);
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

        view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

        glUniform3fv(glGetUniformLocation(unifiedShader, "viewPos"), 1, glm::value_ptr(cameraPos));

        projectionP = glm::perspective(glm::radians(fov), (float)wWidth / (float)wHeight, 0.1f, 100.0f);
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projectionP));

        glActiveTexture(GL_TEXTURE0);
        drawClawMachine(unifiedShader, VAO, sphereVAO, sphereIndexCount, cylinderVAO, cylinderVertices.size(), modelLoc, clawPos, gameActive, cameraPos, cameraFront, toyModel, toyModel2, tokenSlotTex, currentState, (float)glfwGetTime(), clawOpenAmount, toy1Pos, toy2Pos, toy1Visible, toy2Visible, lampBlinkTimer);
        
        if (currentState == MachineState::TOY_WON) {
            draw2DCursor(unifiedShader, VAO, modelLoc, viewLoc, projectionLoc);
        }
        
        nameOverlay.draw(0.5f);

        glUniform1i(glGetUniformLocation(unifiedShader, "useTex"), useTex);
        glUniform1i(glGetUniformLocation(unifiedShader, "transparent"), transparent);
        glActiveTexture(GL_TEXTURE0);

        while (glfwGetTime() - startTime < 1.0 / 75) {}
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // ++++++++++++++++++++++++++++++++++++++++++++++++++++++ POSPREMANJE +++++++++++++++++++++++++++++++++++++++++++++++++
    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);
    glDeleteProgram(unifiedShader);

    glfwTerminate();
    return 0;
}