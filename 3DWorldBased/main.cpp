// =====================================================================
//  INCLUDES: bring in the libraries
// =====================================================================
#include <glad/glad.h>                  // loads OpenGL's functions (glClear, glViewport...). MUST be first
#include <GLFW/glfw3.h>                 // window + keyboard + clock (glfwGetTime)
#include <glm/glm.hpp>                  // GLM math types: vec3, mat4, normalize, cross, radians
#include <glm/gtc/matrix_transform.hpp> // GLM camera/transform functions: lookAt, perspective, translate
#include <iostream>                     // std::cout, for printing to the console

// =====================================================================
//  B1: PLAYER DATA (globals = live for the whole program, outside the loop)
// =====================================================================
glm::vec3 playerWa2ef = glm::vec3(0.0f, 0.0f, 3.0f); // where the player's FEET are: x=0 (middle), y=0 (floor), z=3 (a bit back)
float     elBodyDirection = -90.0f; // yaw: which way the BODY faces. -90 = into the screen (-z)
float     elEyesVertically = 0.0f;   // pitch: where the EYES look up/down. 0 = straight ahead
float     sor3etElWalking = 2.5f;   // walking speed, units PER SECOND
float     sor3etElLafa = 90.0f;  // turning speed, degrees PER SECOND
float     toolEl3en = 1.6f;   // eye height above the feet (first-person camera height)

// =====================================================================
//  B2: TIMING
// =====================================================================
float elDistance = 0.0f; // dt: seconds the last frame took (recomputed every frame)
float a5erFrameTime = 0.0f; // clock time when the previous frame started (needed to compute dt)

// =====================================================================
//  B3: DIRECTIONS
// =====================================================================
glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f); // "up" in the world = +y. Never changes
glm::vec3 odamWara;      // arrow pointing where the body faces (W walks along it, S against it)
glm::vec3 yemenShemal;   // arrow pointing to the body's right (D walks along it, A against it)

// =====================================================================
//  C: ROOM BOUNDARIES
// =====================================================================
float leftWall = -5.0f; // smallest x the room has
float rightWall = 5.0f; // biggest x
float frontWall = -4.0f; // smallest z (far wall, because forward is -z)
float backWall = 4.0f; // biggest z (near wall)
float howClose = 0.3f; // the player's center stops this far from any wall (body radius)

// =====================================================================
//  D: THIRD PERSON
// =====================================================================
bool  thirdPerson = false; // false = first-person camera (game starts this way), true = third-person
bool  key4WasDown = false; // was key 4 held LAST frame? (so one press = one toggle)
float cameraBack = 3.0f;  // third-person camera: how far BEHIND the player
float cameraUp = 2.0f;  // third-person camera: how high above the feet
float lookHeight = 1.4f;  // third-person camera looks at the upper body, this high above the feet

int main()
{
    // =================================================================
    //  WINDOW SETUP (runs once)
    // =================================================================
    if (!glfwInit()) {                         // start GLFW; returns false if it fails
        std::cout << "Failed to init GLFW\n";  // tell us why
        return -1;                             // stop the program
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);                 // ask for OpenGL 3.x...
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);                 // ...exactly 3.3
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); // modern OpenGL only (no old functions)

    GLFWwindow* window = glfwCreateWindow(1280, 720, "3D World", NULL, NULL); // make a 1280x720 window
    if (window == NULL) {                      // window failed?
        std::cout << "Failed to create window\n";
        glfwTerminate();                       // clean up GLFW
        return -1;
    }
    glfwMakeContextCurrent(window);            // all OpenGL drawing now goes into THIS window

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) { // load every OpenGL function (must be after the line above)
        std::cout << "Failed to init GLAD\n";
        return -1;
    }
    glViewport(0, 0, 1280, 720);   // draw on the whole window: from pixel (0,0) to (1280,720)
    glEnable(GL_DEPTH_TEST);       // near objects hide far ones (needed in 3D)

    // =================================================================
    //  RENDER LOOP: everything below runs once per frame, until the window closes
    // =================================================================
    while (!glfwWindowShouldClose(window))
    {
        // ===== B2: dt =====
        float now = (float)glfwGetTime(); // seconds since program start (cast double -> float)
        elDistance = now - a5erFrameTime;  // how long the last frame took
        a5erFrameTime = now;                  // save "now" so next frame can do the same

        // ===== Esc closes the game =====
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) // is Esc held?
            glfwSetWindowShouldClose(window, true);            // makes the while condition false -> loop ends

        // ===== D3: key 4 toggles first/third person (once per press) =====
        bool key4Down = (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS); // is 4 held NOW?
        if (key4Down && !key4WasDown)    // held now AND not held last frame = the moment it was pressed
            thirdPerson = !thirdPerson;  // flip: false->true or true->false
        key4WasDown = key4Down;          // remember for next frame

        // ===== B5: arrows (turn body / move eyes) =====
        float elLafa = sor3etElLafa * elDistance;  // degrees to turn THIS frame (per-second speed x seconds)

        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) // -> held?
            elBodyDirection += elLafa;                        // turn body right (yaw goes up)
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)  // <- held?
            elBodyDirection -= elLafa;                        // turn body left (yaw goes down)
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)    // up arrow held?
            elEyesVertically += elLafa;                       // eyes look up (pitch goes up)
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)  // down arrow held?
            elEyesVertically -= elLafa;                       // eyes look down (pitch goes down)

        if (elEyesVertically > 89.0f) elEyesVertically = 89.0f; // can't look past straight up (view would flip)
        if (elEyesVertically < -89.0f) elEyesVertically = -89.0f; // can't look past straight down

        // ===== B3: directions from the body direction (redone every frame because the body may have turned) =====
        odamWara.x = cos(glm::radians(elBodyDirection)); // x part of "front" (degrees -> radians first)
        odamWara.y = 0.0f;                               // no y: walking stays on the floor even when looking up
        odamWara.z = sin(glm::radians(elBodyDirection)); // z part of "front"
        odamWara = glm::normalize(odamWara);           // length 1, so speed only comes from sor3etElWalking
        yemenShemal = glm::normalize(glm::cross(odamWara, worldUp)); // perpendicular to front and up = the body's right

        // ===== B4: WASD =====
        float el5atwa = sor3etElWalking * elDistance; // distance to walk THIS frame

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) // W held?
            playerWa2ef += odamWara * el5atwa;            // step forward
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) // S held?
            playerWa2ef -= odamWara * el5atwa;            // step backward
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) // D held?
            playerWa2ef += yemenShemal * el5atwa;         // step right (body keeps facing the same way)
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) // A held?
            playerWa2ef -= yemenShemal * el5atwa;         // step left

        // ===== C: keep the player inside the room (AFTER moving, BEFORE the camera) =====
        if (playerWa2ef.x < leftWall + howClose) playerWa2ef.x = leftWall + howClose; // past left wall?  put back
        if (playerWa2ef.x > rightWall - howClose) playerWa2ef.x = rightWall - howClose; // past right wall? put back
        if (playerWa2ef.z < frontWall + howClose) playerWa2ef.z = frontWall + howClose; // past front wall? put back
        if (playerWa2ef.z > backWall - howClose) playerWa2ef.z = backWall - howClose; // past back wall?  put back

        // ===== B6: first-person eye position + look direction =====
        glm::vec3 makanEl3en = playerWa2ef + glm::vec3(0.0f, toolEl3en, 0.0f); // eyes = feet + 1.6 up

        glm::vec3 ettegahEl3en;                                                                      // where the eyes look
        ettegahEl3en.x = cos(glm::radians(elBodyDirection)) * cos(glm::radians(elEyesVertically)); // body direction, shrunk when looking up/down
        ettegahEl3en.y = sin(glm::radians(elEyesVertically));                                      // up/down part (THIS is what odamWara doesn't have)
        ettegahEl3en.z = sin(glm::radians(elBodyDirection)) * cos(glm::radians(elEyesVertically)); // body direction, shrunk when looking up/down
        ettegahEl3en = glm::normalize(ettegahEl3en);                                             // length 1

        // ===== B6 + D: pick the camera =====
        glm::mat4 elView;                 // the view matrix: "where the camera is and what it looks at"
        if (!thirdPerson)                 // FIRST PERSON
        {
            elView = glm::lookAt(makanEl3en,                // camera at the eyes
                makanEl3en + ettegahEl3en, // looking at a point 1 step ahead of the eyes
                worldUp);                  // top of the screen = sky
        }
        else                              // THIRD PERSON
        {
            glm::vec3 cameraPos = playerWa2ef                // start at the feet
                - odamWara * cameraBack      // go 3 behind (minus = opposite of front)
                + worldUp * cameraUp;       // go 2 up
            glm::vec3 cameraTarget = playerWa2ef + glm::vec3(0.0f, lookHeight, 0.0f); // aim at the upper body
            elView = glm::lookAt(cameraPos, cameraTarget, worldUp);
        }

        // the lens: 45° field of view, window shape 1280/720, draw things from 0.1 to 100 units away
        glm::mat4 elProjection = glm::perspective(glm::radians(45.0f), 1280.0f / 720.0f, 0.1f, 100.0f);

        // ===== TEMP test: print the player (delete later) =====
        std::cout << "pos(" << playerWa2ef.x << ", " << playerWa2ef.z  // feet x and z
            << ")  body " << elBodyDirection                     // yaw
            << "  eyes " << elEyesVertically                    // pitch
            << "  3rd " << thirdPerson << "\n";                // 0 = first person, 1 = third person

        // ===== draw =====
        glClearColor(0.05f, 0.05f, 0.12f, 1.0f);            // background color (dark night blue)
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // wipe last frame's colors AND depth
        // (later) every shader gets: setMat4("view", elView) and setMat4("projection", elProjection)

        glfwSwapBuffers(window); // show the frame we just drew (back buffer -> screen)
        glfwPollEvents();        // process keyboard/close events; without this the window freezes
    }

    glfwTerminate(); // window closed: clean up GLFW
    return 0;        // program ended normally
}