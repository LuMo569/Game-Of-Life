// clang-format off
#include <glad/glad.h>
#include <GLFW/glfw3.h>
// clang-format on

#include <stdbool.h>
#include <stdio.h>
#include <time.h>

#include "grid.h"
#include "mesh.h"
#include "shaders.h"

// allow user to resize window
void framebuffer_size_callback(GLFWwindow *window, int width, int height);

void processInput(GLFWwindow *window);

int main() {
      glfwInit();
      glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
      glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
      glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

      // needed for MacOS
      glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

      // create the window object holding all windowing data like size and title
      GLFWwindow *window = glfwCreateWindow(1920, 1200, "HELLO_WINDOW", NULL, NULL);
      if (window == NULL) {
            printf("Failed to create Window !\n");
            glfwTerminate();
            return -1;
      }

      glfwMakeContextCurrent(window);

      if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
            printf("Failed to initialize GLAD!\n");
            return -1;
      }

      glViewport(0, 0, 1960, 1200);

      // ---------------------- SETTING UP GRID, MESH and SHADERS -----------------------------
      int width = 1000;
      int height = 750;
      Grid *g = create_grid(width, height);

      if (g == NULL) {
            return -1;
      }

      // Seed the random number generator with the current time
      srand(time(NULL));

      // Fill roughly 20% of the grid with life
      for (int y = 0; y < g->height; y++) {
            for (int x = 0; x < g->width; x++) {
                  if ((rand() % 100) < 20) { // 20% chance
                        g->cells[y * g->width + x] = 1;
                  }
            }
      }

      // 1x1 square
      // clang-format off
      float vertices[] = {
            0.0f,  0.0f,  0.0f,       // Top Left
            1.0f,  0.0f,  0.0f,       // Top Right
            1.0f,  1.0f,  0.0f,       // Bottom Right
            0.0f,  1.0f, 0.0f      // Bottom Left
      };
      unsigned int indices[] = {0, 1, 2, 2, 3, 0};
      // clang-format on

      // define the layout
      //clang-format off
      VertexAttrib attr = {.index = 0, // (layout = 0)
                           .numComponents = 3,
                           .type = GL_FLOAT,
                           .stride = 3 * sizeof(float),
                           .offset = 0};
      //clang-format on

      // create the mesh
      Mesh cellMesh = create_mesh(vertices, sizeof(vertices), indices, sizeof(indices), &attr, 1);

      // load the shaders
      GLuint shaderProgram = create_shader_program("src/default.vert", "src/default.frag");

      // performance optimization: useing a VBO for the positions of the alive cells
      GLuint instanceVBO;
      glGenBuffers(1, &instanceVBO);
      glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);

      // we need to allocate enough memory for the worst case: every cell is alive
      // each offset is 2 floats
      glBufferData(GL_ARRAY_BUFFER, g->width * g->height * 2 * sizeof(float), NULL,
                   GL_DYNAMIC_DRAW);

      glBindVertexArray(cellMesh.VAO);
      glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);

      // enable attribute 1
      glEnableVertexAttribArray(1);
      glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void *)0);

      // 0 means "update every vertex"
      //  1 means "update once per instance"
      glVertexAttribDivisor(1, 1);

      // unbind
      glBindVertexArray(0);

      // on every window resize call the function
      glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

      // we only want to update every 0.1 seconds
      double lastTime = glfwGetTime();
      double timeStep = 0.02;

      GLint gridResLoc = glGetUniformLocation(shaderProgram, "gridSize");
      // temporary array to hold the offsets of alive cells
      float *activeOffsets = malloc(g->width * g->height * 2 * sizeof(float));

      while (!glfwWindowShouldClose(window)) {
            double currentTime = glfwGetTime();
            if (currentTime - lastTime >= timeStep) {
                  update_grid(g);
                  lastTime = currentTime;
            }

            // input
            processInput(window);

            // check for "C" to clear everything
            // TODO: maybe also pause the game?
            if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS) {
                  for (int y = 0; y < g->height; y++) {
                        for (int x = 0; x < g->width; x++) {
                              g->cells[y * g->width + x] = 0;
                        }
                  }
            }

            // rendering
            glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // black background
            glClear(GL_COLOR_BUFFER_BIT);

            int aliveCount = 0;
            // collect only the live cells
            for (int y = 0; y < g->height; y++) {
                  for (int x = 0; x < g->width; x++) {
                        // if the cell if alive
                        if (g->cells[y * g->width + x]) {
                              activeOffsets[aliveCount * 2 + 0] = (float)x;
                              activeOffsets[aliveCount * 2 + 1] = (float)y;
                              aliveCount++;
                        }
                  }
            }

            // upload all offsets at once to the GPU
            glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
            glBufferSubData(GL_ARRAY_BUFFER, 0, aliveCount * 2 * sizeof(float), activeOffsets);

            // draw everything in ONE call
            glUseProgram(shaderProgram);
            glUniform2f(gridResLoc, (float)g->width, (float)g->height);
            glBindVertexArray(cellMesh.VAO);
            glDrawElementsInstanced(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0, aliveCount);

            // check and call events and swap the buffers
            glfwSwapBuffers(window);
            glfwPollEvents();
      }

      // clean-up
      glDeleteBuffers(1, &instanceVBO);
      glDeleteProgram(shaderProgram);
      delete_mesh(&cellMesh);
      destroy_grid(g);
      free(activeOffsets);

      // now as we exit the render loop we can clean/ delete all of GLFW's resources
      glfwTerminate();
      return 0;
}

// for resizing the window
void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
      glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window) {
      if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, true);
      }
}
