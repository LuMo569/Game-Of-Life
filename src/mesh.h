#ifndef MESH_H
#define MESH_H

#include <glad/glad.h>
#include <stddef.h>

typedef struct {
      GLuint index;         // the "location" int the shader
      GLuint numComponents; // number of components
      GLenum type;          // data type (usually GL_FLOAT)
      GLboolean normalized;
      GLsizei stride; // space between consecutive attributes
      size_t offset;  // where the attribute starts in the buffer
} VertexAttrib;

typedef struct {
      GLuint VAO;
      GLuint VBO;
      GLuint EBO;
      GLuint indexCount;
} Mesh;

/*
 * vertices:      pointer to float array
 * v_size:        total size in bytes
 * indices:       pointer to unsigned int array
 * i_size:        total size in bytes
 *
 * */
static Mesh create_mesh(float *vertices, size_t v_size, unsigned int *indices, size_t i_size,
                        VertexAttrib *attrs, int attrCount) {
      Mesh mesh;
      mesh.indexCount = i_size / sizeof(unsigned int);

      // generate IDs
      glGenVertexArrays(1, &mesh.VAO);
      glGenBuffers(1, &mesh.VBO);
      glGenBuffers(1, &mesh.EBO);

      // bind the VAO (stat starts recording here)
      glBindVertexArray(mesh.VAO);

      // setup VBO (vertex data)
      glBindBuffer(GL_ARRAY_BUFFER, mesh.VBO);
      glBufferData(GL_ARRAY_BUFFER, v_size, vertices, GL_STATIC_DRAW);

      // setup EBO (index data)
      glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.EBO);
      glBufferData(GL_ELEMENT_ARRAY_BUFFER, i_size, indices, GL_STATIC_DRAW);

      // ----------- LOOP through the atttributes provided ----------
      for (int i = 0; i < attrCount; i++) {
            glVertexAttribPointer(attrs[i].index, attrs[i].numComponents, attrs[i].type,
                                  attrs[i].normalized, attrs[i].stride,
                                  (void *)attrs[i].offset // cast to void pointer
            );
            glEnableVertexAttribArray(attrs[i].index);
      }

      // unbind
      glBindVertexArray(0);
      glBindBuffer(GL_ARRAY_BUFFER, 0);
      glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

      return mesh;
}

static void delete_mesh(Mesh *mesh) {
      glDeleteVertexArrays(1, &mesh->VAO);
      glDeleteBuffers(1, &mesh->VBO);
      glDeleteBuffers(1, &mesh->EBO);
}

#endif // MESH_H
