#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <string>
#include <iostream>
#include "Shader.h"
#include "Sphere.h"
#include "Camera.h"
#include "Orbit.h"
#include "SaturnRing.h"
#include "Skybox.h"

void framebufferSizeCallback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}


#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

unsigned int loadTexture(const char* path)
{
    stbi_set_flip_vertically_on_load(true);
    int width, height, channels;
    unsigned char* data = stbi_load(path, &width, &height, &channels, 3);

    if (!data)
    {
        std::cerr << "Cannot load texture: " << path << std::endl;
        return 0;
    }

    unsigned int texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(data);
    return texture;
}


unsigned int loadRingTexture(const char* path)
{
    stbi_set_flip_vertically_on_load(false);
    int width, height, channels;
    unsigned char* data = stbi_load(path, &width, &height, &channels, 4);

    if (!data)
    {
        std::cerr << "Cannot load ring texture: "<< path << std::endl;
        return 0;
    }
    if (channels != 4)
    {
        std::cerr << "Warning: ring image has no alpha channel."<< std::endl;
    }

    unsigned int texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,width,height,0,GL_RGBA,GL_UNSIGNED_BYTE,data);

    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    stbi_image_free(data);
    return texture;
}

struct GLFWCleanup
{
    GLFWwindow* window;
    explicit GLFWCleanup(GLFWwindow* glfwWindow)
        : window(glfwWindow)
    {}

    ~GLFWCleanup()
    {
        glfwDestroyWindow(window);
        glfwTerminate();
    }

    GLFWCleanup(const GLFWCleanup&) = delete;
    GLFWCleanup& operator=(const GLFWCleanup&) = delete;
};

int main()
{
    if (!glfwInit())
        return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow* window = glfwCreateWindow(1200, 700, "Solar System", nullptr, nullptr);

    if (!window)
    {
        glfwTerminate();
        return -1;
    }
    GLFWCleanup cleanup(window);
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        return -1;
    }

    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);
    glEnable(GL_DEPTH_TEST);
    {
        Shader shader("shaders/basic.vert", "shaders/basic.frag");

        if (!shader.ID)
        {
            std::cerr << "Basic shader error" << std::endl;
            return -1;
        }
        
        Shader orbitShader("shaders/basic.vert", "shaders/orbit.frag");
        if (!orbitShader.ID)
        {
            std::cerr << "Orbit shader error" << std::endl;
            return -1;
        }

        Shader ringShader("shaders/basic.vert", "shaders/ring.frag");
        if (!ringShader.ID)
        {
            std::cerr << "Ring shader error" << std::endl;
            return -1;
        }

        Shader skyboxShader("shaders/skybox.vert","shaders/skybox.frag");
        if (!skyboxShader.ID)
        {
            std::cerr << "Skybox shader error" << std::endl;
        }

        Camera camera;
        camera.Position = glm::vec3(0.0f, 32.0f, 65.0f);
        glm::vec3 target(0.0f, 0.0f, 0.0f);
        camera.Front = glm::normalize(target - camera.Position);

        camera.Yaw = glm::degrees(atan2(camera.Front.z, camera.Front.x));
        camera.Pitch = glm::degrees(asin(camera.Front.y));
        camera.firstMouse = true;

        glfwSetWindowUserPointer(window, &camera);
        glfwSetCursorPosCallback(
            window,
            [](GLFWwindow* window, double xpos, double ypos)
            {
                Camera* camera = static_cast<Camera*>(glfwGetWindowUserPointer(window));

                if (camera && glfwGetInputMode(window, GLFW_CURSOR) == GLFW_CURSOR_DISABLED)
                {
                    camera->processMouseMovement(xpos, ypos);
                }
            }
        );

        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

        bool cursorCaptured = true;
        bool tabWasPressed = false;

        Sphere sphere(1.0f);
        
        SaturnRing saturnRing;
        Skybox skybox({
            "resources/skybox/right.png",
            "resources/skybox/left.png",
            "resources/skybox/top.png",
            "resources/skybox/bottom.png",
            "resources/skybox/front.png",
            "resources/skybox/back.png"
            });

        if (!skybox.isLoaded())
        {
            std::cerr << "Skybox textures failed to load."<< std::endl;
        }
        Orbit mercuryOrbit(2.4f);
        Orbit venusOrbit(3.2f);
        Orbit earthOrbit(5.0f);
        Orbit marsOrbit(8.0f);
        Orbit jupiterOrbit(11.0f);
        Orbit saturnOrbit(15.0f);
        Orbit uranusOrbit(19.0f);
        Orbit neptuneOrbit(23.0f);


        unsigned int sunTexture = loadTexture("resources/textures/sun.jpg");
        unsigned int mercuryTexture = loadTexture("resources/textures/mercury.jpg");
        unsigned int venusTexture = loadTexture("resources/textures/venus.jpg");
        unsigned int earthTexture = loadTexture("resources/textures/earth.jpg");
        unsigned int moonTexture = loadTexture("resources/textures/moon.jpg");
        unsigned int marsTexture = loadTexture("resources/textures/mars.jpg");
        unsigned int jupiterTexture = loadTexture("resources/textures/jupiter.jpg");
        unsigned int saturnTexture = loadTexture("resources/textures/saturn.jpg");
        unsigned int uranusTexture = loadTexture("resources/textures/uranus.jpg");
        unsigned int neptuneTexture = loadTexture("resources/textures/neptune.jpg");
        unsigned int ringTexture = loadRingTexture("resources/textures/saturn_ring.png");
        if (!ringTexture)
        {
            std::cerr << "Saturn ring texture was not loaded." << std::endl;
            return -1;
        }

        if (!earthTexture)
        {
            std::cerr << "Earth texture was not loaded." << std::endl;
        }

        const GLint orbitModelLoc = glGetUniformLocation(orbitShader.ID, "model");
        const GLint orbitViewLoc = glGetUniformLocation(orbitShader.ID, "view");
        const GLint orbitProjectionLoc = glGetUniformLocation(orbitShader.ID, "projection");

        const GLint planetModelLoc = glGetUniformLocation(shader.ID, "model");
        const GLint planetViewLoc = glGetUniformLocation(shader.ID, "view");
        const GLint planetProjectionLoc = glGetUniformLocation(shader.ID, "projection");
        const GLint planetTextureLoc = glGetUniformLocation(shader.ID, "planetTexture");
        const GLint planetUseTextureLoc = glGetUniformLocation(shader.ID, "useTexture");
        const GLint planetColorLoc = glGetUniformLocation(shader.ID, "objectColor");
        const GLint planetIsSunLoc = glGetUniformLocation(shader.ID, "isSun");
        const GLint lightPosition0Loc = glGetUniformLocation(shader.ID, "lightPositions[0]");
        const GLint lightPosition1Loc = glGetUniformLocation(shader.ID, "lightPositions[1]");
        const GLint lightColor0Loc = glGetUniformLocation(shader.ID, "lightColors[0]");
        const GLint lightColor1Loc = glGetUniformLocation(shader.ID, "lightColors[1]");

        const GLint skyboxViewLoc = skyboxShader.ID ? glGetUniformLocation(skyboxShader.ID, "view") : -1;
        const GLint skyboxProjectionLoc = skyboxShader.ID ? glGetUniformLocation(skyboxShader.ID, "projection") : -1;
        const GLint skyboxSamplerLoc = skyboxShader.ID ? glGetUniformLocation(skyboxShader.ID, "skybox") : -1;

        const GLint ringModelLoc = glGetUniformLocation(ringShader.ID, "model");
        const GLint ringViewLoc = glGetUniformLocation(ringShader.ID, "view");
        const GLint ringProjectionLoc = glGetUniformLocation(ringShader.ID, "projection");
        const GLint ringSamplerLoc = glGetUniformLocation(ringShader.ID, "ringTexture");

        float deltaTime = 0.0f;
        float lastFrame = static_cast<float>(glfwGetTime());
        double fpsTimer = glfwGetTime();
        int frameCount = 0;

        while (!glfwWindowShouldClose(window))
        {
            float currentFrame = static_cast<float>(glfwGetTime());
            deltaTime = currentFrame - lastFrame;
            lastFrame = currentFrame;
            frameCount++;
            double elapsedTime = currentFrame - fpsTimer;

            if (elapsedTime >= 1.0)
            {
                double fps = frameCount / elapsedTime;

                std::string title = "Solar System | FPS: " + std::to_string(static_cast<int>(fps));
                glfwSetWindowTitle(window, title.c_str());
                frameCount = 0;
                fpsTimer = currentFrame;
            }

            camera.processKeyboard(window, deltaTime);
            bool tabPressed = glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS;

            if (tabPressed && !tabWasPressed)
            {
                cursorCaptured = !cursorCaptured;
                camera.firstMouse = true;
                glfwSetInputMode(window,GLFW_CURSOR,cursorCaptured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
            }

            tabWasPressed = tabPressed;

            if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
                glfwSetWindowShouldClose(window, true);

            glClearColor(0.02f, 0.02f, 0.08f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            glm::mat4 view = camera.getViewMatrix();

            glfwGetFramebufferSize(window, &width, &height);

            float aspect = static_cast<float>(width) / static_cast<float>(height > 0 ? height : 1);
            glm::mat4 projection = glm::perspective(glm::radians(45.0f),aspect, 0.1f,150.0f);
            float time = static_cast<float>(glfwGetTime());
            orbitShader.use();

            glm::mat4 orbitModel(1.0f);

            glUniformMatrix4fv(orbitModelLoc,1, GL_FALSE, glm::value_ptr(orbitModel));
            glUniformMatrix4fv(orbitViewLoc, 1, GL_FALSE, glm::value_ptr(view));
            glUniformMatrix4fv(orbitProjectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

            mercuryOrbit.draw();
            venusOrbit.draw();
            earthOrbit.draw();
            marsOrbit.draw();
            jupiterOrbit.draw();
            saturnOrbit.draw();
            uranusOrbit.draw();
            neptuneOrbit.draw();

            glEnable(GL_CULL_FACE);
            glCullFace(GL_BACK);
            glFrontFace(GL_CCW);

            shader.use();

            glUniform3f(lightPosition0Loc, 0.0f, 0.0f, 0.0f);
            glUniform3f(lightColor0Loc,1.6f, 1.5f, 1.25f);
            glUniform3f(lightPosition1Loc, 0.0f, 12.0f, 8.0f);
            glUniform3f(lightColor1Loc,0.55f, 0.7f, 1.1f);

            glUniformMatrix4fv(planetViewLoc,1, GL_FALSE, glm::value_ptr(view));
            glUniformMatrix4fv(planetProjectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
            glUniform1i(planetTextureLoc, 0);

            auto bindPlanetTexture = [&](unsigned int texture)
            {
                glActiveTexture(GL_TEXTURE0);
                glBindTexture(GL_TEXTURE_2D, texture);
                glUniform1i(planetUseTextureLoc, texture != 0);
            };

            auto drawPlanet = [&](const glm::vec3& position,
                float rotationSpeed,
                float radius,
                unsigned int texture,
                const glm::vec3& color)
                {
                    glm::mat4 model(1.0f);

                    model = glm::translate(model, position);
                    model = glm::rotate(model,time * rotationSpeed,glm::vec3(0.0f, 1.0f, 0.0f));
                    model = glm::scale(model, glm::vec3(radius));

                    glUniformMatrix4fv(planetModelLoc,1,GL_FALSE,glm::value_ptr(model));
                    glUniform3f(planetColorLoc,color.r, color.g,color.b);

                    bindPlanetTexture(texture);
                    sphere.draw();
                };

            // SUN
            glm::mat4 sunModel(1.0f);
            sunModel = glm::scale(sunModel, glm::vec3(1.7f));

            glUniformMatrix4fv(planetModelLoc, 1, GL_FALSE, glm::value_ptr(sunModel));
            glUniform3f(planetColorLoc, 1.0f, 0.65f, 0.1f);
            glUniform1i(planetIsSunLoc,1);

            bindPlanetTexture(sunTexture);
            sphere.draw();

            glUniform1i(planetIsSunLoc, 0);

            // MERCURY
            glm::vec3 mercuryPosition( 2.4f * cosf(time * 0.5f),0.0f,2.4f * sinf(time * 0.5f));
            drawPlanet(mercuryPosition, 0.3f,0.25f,mercuryTexture,glm::vec3(0.65f, 0.6f, 0.55f));

            // VENUS
            glm::vec3 venusPosition(3.2f * cosf(time * 0.35f), 0.0f,3.2f * sinf(time * 0.35f));
            drawPlanet(venusPosition,0.3f, 0.55f,venusTexture, glm::vec3(0.95f, 0.8f, 0.45f));

            // EARTH
            glm::vec3 earthPosition(5.0f * cosf(time * 0.25f), 0.0f, 5.0f * sinf(time * 0.25f));
            drawPlanet(earthPosition, 0.5f, 0.85f, earthTexture,glm::vec3(0.2f, 0.5f, 0.9f));

            // MOON
            glm::vec3 moonPosition = earthPosition + glm::vec3(1.3f * cosf(time), 0.0f, 1.3f * sinf(time));
            glm::mat4 moonModel(1.0f);
            moonModel = glm::translate(moonModel, moonPosition);
            moonModel = glm::scale(moonModel, glm::vec3(0.25f));

            glUniformMatrix4fv(planetModelLoc, 1, GL_FALSE, glm::value_ptr(moonModel));
            bindPlanetTexture(moonTexture);
            glUniform3f(planetColorLoc, 0.7f, 0.7f, 0.7f);
            sphere.draw();

            // MARS
            glm::vec3 marsPosition(8.0f * cosf(time * 0.18f), 0.0f, 8.0f * sinf(time * 0.18f));
            drawPlanet(marsPosition, 0.4f, 0.65f, marsTexture, glm::vec3(0.85f, 0.3f, 0.15f));

            // JUPITER
            glm::vec3 jupiterPosition(11.0f * cosf(time * 0.12f), 0.0f, 11.0f * sinf(time * 0.12f));
            drawPlanet(jupiterPosition, 0.7f, 1.25f, jupiterTexture, glm::vec3(0.78f, 0.58f, 0.40f));

            // SATURN
            glm::vec3 saturnPosition(15.0f * cosf(time * 0.09f), 0.0f, 15.0f * sinf(time * 0.09f));
            glm::mat4 saturnModel(1.0f);
            saturnModel = glm::translate(saturnModel, saturnPosition);

            saturnModel = glm::rotate(saturnModel, glm::radians(26.73f), glm::vec3(1.0f, 0.0f, 0.0f));
            saturnModel = glm::rotate( saturnModel,time * 0.6f, glm::vec3(0.0f, 1.0f, 0.0f));
            saturnModel = glm::scale(saturnModel, glm::vec3(1.05f));

            glUniformMatrix4fv(planetModelLoc, 1, GL_FALSE, glm::value_ptr(saturnModel));
            bindPlanetTexture(saturnTexture);
            glUniform3f(planetColorLoc, 0.88f, 0.77f, 0.55f);
            sphere.draw();

            // URANUS
            glm::vec3 uranusPosition(19.0f * cosf(time * 0.065f), 0.0f, 19.0f * sinf(time * 0.065f));
            drawPlanet(uranusPosition, 0.45f, 0.8f, uranusTexture, glm::vec3(0.55f, 0.85f, 0.9f));

            // NEPTUNE
            glm::vec3 neptunePosition(23.0f * cosf(time * 0.05f), 0.0f, 23.0f * sinf(time * 0.05f));
            drawPlanet(neptunePosition, 0.4f, 0.75f, neptuneTexture, glm::vec3(0.2f, 0.35f, 0.9f));
            glDisable(GL_CULL_FACE);
            glm::mat4 ringModel(1.0f);

            if (skyboxShader.ID && skybox.isLoaded())
            {
                skyboxShader.use();
                glm::mat4 skyboxView = glm::mat4(glm::mat3(view));
                glUniformMatrix4fv( skyboxViewLoc, 1, GL_FALSE, glm::value_ptr(skyboxView));
                glUniformMatrix4fv(skyboxProjectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
                glUniform1i(skyboxSamplerLoc, 0);
                skybox.draw();
            }

            ringModel = glm::translate(ringModel, saturnPosition);
            ringModel = glm::rotate(ringModel, glm::radians(26.73f), glm::vec3(1.0f, 0.0f, 0.0f));
            glEnable(GL_DEPTH_TEST);
            glDepthFunc(GL_LESS);
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glDepthMask(GL_FALSE);

            ringShader.use();

            glUniformMatrix4fv(ringModelLoc, 1, GL_FALSE, glm::value_ptr(ringModel));
            glUniformMatrix4fv(ringViewLoc, 1, GL_FALSE, glm::value_ptr(view));
            glUniformMatrix4fv(ringProjectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, ringTexture);

            glUniform1i(ringSamplerLoc, 0);

            saturnRing.draw();

            glDepthMask(GL_TRUE);
            glDisable(GL_BLEND);

            glfwSwapBuffers(window);
            glfwPollEvents();
        }
        unsigned int textures[] = {
            sunTexture,
            mercuryTexture,
            venusTexture,
            earthTexture,
            moonTexture,
            marsTexture,
            jupiterTexture,
            saturnTexture,
            uranusTexture,
            neptuneTexture
        };

        glDeleteTextures(10, textures);
        glDeleteTextures(1, &ringTexture);
    }
    return 0;
}
