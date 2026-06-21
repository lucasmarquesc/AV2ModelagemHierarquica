#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <cmath>
#include <iostream>
#include <vector>

const unsigned int SCR_WIDTH = 900;
const unsigned int SCR_HEIGHT = 700;

const float PI = 3.14159265359f;

struct Vertex {
    glm::vec3 position;
};

const char* vertexShaderSource = R"(
#version 330 core

layout(location = 0) in vec3 aPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
}
)";

const char* fragmentShaderSource = R"(
#version 330 core

out vec4 FragColor;

uniform vec3 objectColor;

void main()
{
    FragColor = vec4(objectColor, 1.0);
}
)";

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

unsigned int compileShader(unsigned int type, const char* source);
unsigned int createShaderProgram();

void createSphere(
    std::vector<Vertex>& vertices,
    std::vector<unsigned int>& indices,
    float radius,
    unsigned int slices,
    unsigned int stacks
);

void drawSphere(
    unsigned int shaderProgram,
    unsigned int VAO,
    unsigned int indexCount,
    const glm::mat4& model,
    const glm::vec3& color
);

int main()
{
    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(
        SCR_WIDTH,
        SCR_HEIGHT,
        "Sistema Solar - Modelagem Hierarquica",
        nullptr,
        nullptr
    );

    if (window == nullptr) {
        std::cerr << "Erro ao criar janela GLFW." << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Erro ao inicializar GLAD." << std::endl;
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    unsigned int shaderProgram = createShaderProgram();

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    createSphere(vertices, indices, 1.0f, 48, 24);

    unsigned int VAO, VBO, EBO;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(Vertex),
        vertices.data(),
        GL_STATIC_DRAW
    );

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        indices.size() * sizeof(unsigned int),
        indices.data(),
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        (void*)0
    );

    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        float time = static_cast<float>(glfwGetTime());

        glClearColor(0.02f, 0.02f, 0.06f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderProgram);

        glm::mat4 view = glm::lookAt(
            glm::vec3(0.0f, 7.0f, 14.0f),
            glm::vec3(0.0f, 0.0f, 0.0f),
            glm::vec3(0.0f, 1.0f, 0.0f)
        );

        glm::mat4 projection = glm::perspective(
            glm::radians(45.0f),
            (float)SCR_WIDTH / (float)SCR_HEIGHT,
            0.1f,
            100.0f
        );

        glUniformMatrix4fv(
            glGetUniformLocation(shaderProgram, "view"),
            1,
            GL_FALSE,
            glm::value_ptr(view)
        );

        glUniformMatrix4fv(
            glGetUniformLocation(shaderProgram, "projection"),
            1,
            GL_FALSE,
            glm::value_ptr(projection)
        );

        glm::mat4 sol = glm::mat4(1.0f);

        glm::mat4 solDraw = sol;
        solDraw = glm::scale(
            solDraw,
            glm::vec3(1.2f)
        );

        drawSphere(
            shaderProgram,
            VAO,
            indices.size(),
            solDraw,
            glm::vec3(1.0f, 0.75f, 0.05f)
        );

        glm::mat4 mercurio = sol;

        mercurio = glm::rotate(
            mercurio,
            time * 1.8f,
            glm::vec3(0.0f, 1.0f, 0.0f)
        );

        mercurio = glm::translate(
            mercurio,
            glm::vec3(2.0f, 0.0f, 0.0f)
        );

        glm::mat4 mercurioDraw = mercurio;
        mercurioDraw = glm::scale(
            mercurioDraw,
            glm::vec3(0.25f)
        );

        drawSphere(
            shaderProgram,
            VAO,
            indices.size(),
            mercurioDraw,
            glm::vec3(0.6f, 0.6f, 0.6f)
        );

        glm::mat4 venus = sol;

        venus = glm::rotate(
            venus,
            time * 1.2f,
            glm::vec3(0.0f, 1.0f, 0.0f)
        );

        venus = glm::translate(
            venus,
            glm::vec3(3.2f, 0.0f, 0.0f)
        );

        glm::mat4 venusDraw = venus;
        venusDraw = glm::scale(
            venusDraw,
            glm::vec3(0.4f)
        );

        drawSphere(
            shaderProgram,
            VAO,
            indices.size(),
            venusDraw,
            glm::vec3(0.9f, 0.6f, 0.25f)
        );

        glm::mat4 terra = sol;

        terra = glm::rotate(
            terra,
            time * 0.8f,
            glm::vec3(0.0f, 1.0f, 0.0f)
        );

        terra = glm::translate(
            terra,
            glm::vec3(4.7f, 0.0f, 0.0f)
        );

        glm::mat4 terraDraw = terra;
        terraDraw = glm::scale(
            terraDraw,
            glm::vec3(0.45f)
        );

        drawSphere(
            shaderProgram,
            VAO,
            indices.size(),
            terraDraw,
            glm::vec3(0.1f, 0.35f, 1.0f)
        );


        glm::mat4 lua = terra;

        lua = glm::rotate(
            lua,
            time * 3.0f,
            glm::vec3(0.0f, 1.0f, 0.0f)
        );

        lua = glm::translate(
            lua,
            glm::vec3(0.9f, 0.0f, 0.0f)
        );

        glm::mat4 luaDraw = lua;
        luaDraw = glm::scale(
            luaDraw,
            glm::vec3(0.15f)
        );

        drawSphere(
            shaderProgram,
            VAO,
            indices.size(),
            luaDraw,
            glm::vec3(0.8f, 0.8f, 0.8f)
        );

        glm::mat4 marte = sol;

        marte = glm::rotate(
            marte,
            time * 0.55f,
            glm::vec3(0.0f, 1.0f, 0.0f)
        );

        marte = glm::translate(
            marte,
            glm::vec3(6.2f, 0.0f, 0.0f)
        );

        glm::mat4 marteDraw = marte;
        marteDraw = glm::scale(
            marteDraw,
            glm::vec3(0.35f)
        );

        drawSphere(
            shaderProgram,
            VAO,
            indices.size(),
            marteDraw,
            glm::vec3(0.9f, 0.25f, 0.1f)
        );

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteProgram(shaderProgram);

    glfwTerminate();

    return 0;
}

void createSphere(
    std::vector<Vertex>& vertices,
    std::vector<unsigned int>& indices,
    float radius,
    unsigned int slices,
    unsigned int stacks
) {
    vertices.clear();
    indices.clear();

    float phiStep = PI / static_cast<float>(stacks);
    float thetaStep = 2.0f * PI / static_cast<float>(slices);

    for (unsigned int i = 0; i <= stacks; ++i) {
        float phi = i * phiStep;

        for (unsigned int j = 0; j <= slices; ++j) {
            float theta = j * thetaStep;

            Vertex vertex;

            vertex.position.x =
                radius * std::sin(phi) * std::cos(theta);

            vertex.position.y =
                radius * std::cos(phi);

            vertex.position.z =
                radius * std::sin(phi) * std::sin(theta);

            vertices.push_back(vertex);
        }
    }

    unsigned int ringVertexCount = slices + 1;

    for (unsigned int i = 0; i < stacks; ++i) {
        for (unsigned int j = 0; j < slices; ++j) {
            unsigned int i0 = i * ringVertexCount + j;
            unsigned int i1 = (i + 1) * ringVertexCount + j;
            unsigned int i2 = (i + 1) * ringVertexCount + (j + 1);
            unsigned int i3 = i * ringVertexCount + (j + 1);

            indices.push_back(i0);
            indices.push_back(i1);
            indices.push_back(i2);

            indices.push_back(i0);
            indices.push_back(i2);
            indices.push_back(i3);
        }
    }
}

void drawSphere(
    unsigned int shaderProgram,
    unsigned int VAO,
    unsigned int indexCount,
    const glm::mat4& model,
    const glm::vec3& color
) {
    glUniformMatrix4fv(
        glGetUniformLocation(shaderProgram, "model"),
        1,
        GL_FALSE,
        glm::value_ptr(model)
    );

    glUniform3fv(
        glGetUniformLocation(shaderProgram, "objectColor"),
        1,
        glm::value_ptr(color)
    );

    glBindVertexArray(VAO);

    glDrawElements(
        GL_TRIANGLES,
        indexCount,
        GL_UNSIGNED_INT,
        0
    );

    glBindVertexArray(0);
}

unsigned int compileShader(unsigned int type, const char* source)
{
    unsigned int shader = glCreateShader(type);

    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    int success;
    char infoLog[512];

    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        std::cerr << "Erro ao compilar shader:\n" << infoLog << std::endl;
    }

    return shader;
}

unsigned int createShaderProgram()
{
    unsigned int vertexShader = compileShader(
        GL_VERTEX_SHADER,
        vertexShaderSource
    );

    unsigned int fragmentShader = compileShader(
        GL_FRAGMENT_SHADER,
        fragmentShaderSource
    );

    unsigned int shaderProgram = glCreateProgram();

    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);

    glLinkProgram(shaderProgram);

    int success;
    char infoLog[512];

    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);

    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, nullptr, infoLog);
        std::cerr << "Erro ao linkar shader program:\n" << infoLog << std::endl;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return shaderProgram;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }
}